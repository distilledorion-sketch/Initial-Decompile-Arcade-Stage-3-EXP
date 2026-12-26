#include "files.h"
#include <algorithm>
#include <cstring>

namespace idas3 {

// ---- Names ------------------------------------------------------------------------------------------------------------------------------

PathKind find_drive(const Mounted* drives,int count,const char* path,char* found){
    if(!std::strcmp(path,"/")){std::strcpy(found,path);return PathKind::ListOfDrives;}
    ++path;                                                 // whatever the first character is
    const std::size_t length=std::strcspn(path,"/");
    for(int i=0;i<count;++i)if(std::strlen(drives[i].name)==length&&!std::memcmp(drives[i].name,path,length)){
        const char* rest=path+length;
        found[0]=drives[i].letter;found[1]=':';std::strcpy(found+2,*rest?rest:"/");
        return PathKind::OnDrive;
    }
    return PathKind::Unknown;
}

void full_path(const FileFinder& f,char* full,const char* path){
    if(path&&path[0]=='/'){std::strcpy(full,path);return;}
    std::strcpy(full,f.folder);
    if(!path)return;
    if(f.folder[1])std::strcat(full,"/");                   // the folder is not just "/"
    std::strcat(full,path);
}

bool change_folder(FileFinder& f,const char* path,Disc& disc){
    if(!path){std::strcpy(f.folder,f.first_folder);return false;}
    char full[256];
    full_path(f,full,path);
    if(!disc.folder_exists(full))return false;
    std::strcpy(f.folder,full);
    return true;
}

bool name_matches(const char* a,const char* b){
    for(;;++a,++b){
        if(*a=='*')for(++a;*b;++b)if(name_matches(a,b))return true;
        if(*b=='*')for(++b;*a;++a)if(name_matches(a,b))return true;
        if(*a!=*b&&*a!='?'&&*b!='?')return false;
        if(!*a||!*b)return !*a&&!*b;
    }
}

// Every part of the path may contain wildcards. If a folder matches but the rest is not in it, the next matching folder is tried, but see below.
bool match_parts(const FileFinder& f,const char* rest,char* found,Disc& disc){
    if(!*rest)return !f.wants_folder||disc.folder_exists(found);
    char part[32],name[32];                                 // not checked: a longer part would overwrite the stack
    const std::size_t length=std::strcspn(rest,"/");
    std::memcpy(part,rest,length);part[length]=0;rest+=length;
    if(*rest=='/')++rest;
    std::strcat(found,"/");
    for(int i=0;i<disc.entries(found);++i){
        disc.entry_name(name,found,i);
        if(!std::strcmp(name,".")||!std::strcmp(name,"..")||!name_matches(name,part))continue;
        std::strcat(found,name);
        if(match_parts(f,rest,found,disc))return true;
        // Takes the "/" off as well, so the next name is stuck to that of the folder, and every further miss eats one more letter of it. Only the first
        // match in a folder has a chance.
        found[static_cast<std::ptrdiff_t>(std::strlen(found))-static_cast<std::ptrdiff_t>(std::strlen(name))-1]=0;
    }
    return false;
}

bool find_matching(FileFinder& f,char* found,const char* pattern,Disc& disc){
    char full[256],room[32+256]="",*match=room+32;          // after enough misses match_parts() writes in front of `match`. The original has nothing there but its stack
    full_path(f,full,pattern);
    const std::size_t length=std::strlen(full);
    f.wants_folder=length&&full[length-1]=='/';
    if(f.wants_folder)full[length-1]=0;
    if(!match_parts(f,full+1,match,disc))return false;
    std::strcpy(found,match);
    if(f.wants_folder)std::strcat(found,"/");
    return true;
}

// ---- Loading at once ----------------------------------------------------------------------------------------------------------------------

namespace {
std::uint32_t load(const char* path,std::uint32_t bytes,std::uint32_t& errors,LoadHelp& help){
    const std::uint32_t buffer=help.allocate((bytes+31)&~31u);
    if(!buffer){errors|=kNoMemory;return 0;}
    help.wait_for_board();
    if(help.read(buffer,path))return buffer;
    help.release(buffer);
    errors|=kReadError;return 0;
}
}   // namespace

bool is_packed(const char* path){return !std::strcmp(path+std::strlen(path)-3,".nz");}

// A missing file is no error here: the caller gets nothing and a size of 0. A packed file that cannot be unpacked turns the background red, and the game goes on without it.
std::uint32_t load_file(const char* path,std::uint32_t* size,std::uint32_t& errors,LoadHelp& help){
    help.wait_for_board();
    std::uint32_t bytes=help.size(path),buffer=0;
    if(!bytes){if(size)*size=0;return 0;}
    if(is_packed(path)){
        for(int tries=0;tries<2&&!buffer;++tries)buffer=help.unpack(path,bytes);
        if(!buffer)help.breakpoint();
        if(size)*size=bytes;
        return buffer;
    }
    if(size)*size=bytes;                                    // also if it fails afterwards
    return load(path,bytes,errors,help);
}

std::uint32_t load_to_second_heap(const char* path,std::uint32_t* size,std::uint32_t& errors,LoadHelp& help){
    help.wait_for_board();
    const std::uint32_t bytes=help.size(path);
    if(size)*size=bytes;
    return bytes?load(path,bytes,errors,help):0;
}

// ---- Loading while the game runs ----------------------------------------------------------------------------------------------------------

// The room for a whole file is taken at once. From here on somebody has to ask for the state once in a while.
void begin_file(QueuedFile& f,const char* path,NewFileHelp& help){
    constexpr std::uint32_t kMethods=0x0c38246c,kListMark=0x43454c4c,kHeader=32;       // "CELL"
    const auto failed=[&]{help.breakpoint();f.state=JobState::Failed;};
    f.previous=f.next=0;f.magic=kListMark;f.methods=kMethods;
    if(!help.exists(path)){f.state=JobState::NotFound;return;}
    f.state=JobState::Loading;f.done=0;
    const std::uint32_t source=help.address(path);
    f.on_board=(source&kOnBoard)!=0;f.source=source&~kOnBoard;
    f.bytes=help.size(path);
    if(!f.bytes)f.bytes=1;                                  // so an empty file still gets a buffer
    f.packed=is_packed(path);
    if(f.packed&&f.bytes>1){
        f.buffer=0;
        if(help.packed_size(f.source,f.unpacked)){f.room=(f.unpacked+1023)&~1023u;f.source+=kHeader;f.buffer=help.allocate(f.room);}
        else help.breakpoint();
        f.unpacker={};
        if(!help.begin_unpacker(f)){failed();if(f.buffer)help.release(f.buffer);f.buffer=0;}
        f.unpacker.output=f.buffer;f.unpacker.output_room=f.room;
    }else{
        f.buffer=help.allocate(f.bytes);
        f.unpacked=f.bytes;
    }
    if(!f.buffer)failed();
    else if(f.bytes<=1)f.state=JobState::Loaded;            // and its one byte is never read
    else help.enqueue(f);
}

bool load_part(QueuedFile& j,std::uint32_t bytes,QueueHelp& help){
    const bool last=j.done+bytes>=j.bytes;
    if(last)bytes=j.bytes-j.done;
    const std::uint32_t to=j.buffer+j.done;
    if(j.on_board)help.read(j.source,to,(bytes+31)&~31u,bytes+31+(to&31));
    else help.copy(j.source,to,bytes);
    j.source+=bytes;j.done+=bytes;
    return last;
}

JobState load_packed_part(QueuedFile& j,std::uint32_t bytes,std::uint32_t input,QueueHelp& help){
    constexpr std::uint32_t kPiece=1024;
    bytes=std::min(bytes,j.bytes-j.done);
    JobState state=JobState::Loading;
    for(std::uint32_t pieces=(bytes+kPiece-1)/kPiece;pieces&&state==JobState::Loading;--pieces){
        if(j.on_board){
            j.unpacker.input=input;j.unpacker.input_bytes=kPiece;
            help.wait_for_board();
            help.read(j.source,input,kPiece,kPiece);
        }else help.copy(j.source,input,kPiece);             // and forgets to tell the unpacker, so this would never end. No packed file is in main memory
        j.source+=kPiece;
        while(j.unpacker.input_bytes&&state==JobState::Loading)switch(help.unpack(j)){
            case Unpacked::End:state=help.end_unpacker(j)?JobState::Loaded:JobState::Failed;break;
            case Unpacked::Error:help.breakpoint();state=JobState::Failed;break;
            case Unpacked::More:if(!j.unpacker.output_room){help.breakpoint();state=JobState::Failed;}break;        // more came out than the file said
        }
    }
    j.done+=bytes;
    return state;
}

// All waiting files share 64 KB per update, 3.75 MB a second. A packed file gets an eighth of its share, because unpacking takes time: about 8 KB if it is alone.
// There are no priorities. The first files in the queue only get what is left over by the division.
void update_files(FileQueue& q,std::uint32_t input,QueueHelp& help){
    int budget=q.kilobytes;
    const int share=q.jobs>0?budget/q.jobs:0;
    int left_over=q.jobs>0?budget%q.jobs:0;
    help.wait_for_board();
    for(QueuedFile* j=help.first();j&&budget>0;){
        int kilobytes=share;
        if(left_over){++kilobytes;--left_over;}
        JobState state;
        if(j->packed)state=load_packed_part(*j,static_cast<std::uint32_t>(std::max(kilobytes/8,1))*1024,input,help);
        else state=load_part(*j,static_cast<std::uint32_t>(kilobytes)*1024,help)?JobState::Loaded:JobState::Loading;
        budget-=kilobytes;
        QueuedFile* next=help.after(*j);
        if(state!=JobState::Loading){
            if(state==JobState::Failed&&j->buffer){help.release(j->buffer);j->buffer=0;}
            j->state=state;
            help.remove(*j);
        }
        j=next;
    }
}
}   // namespace idas3
