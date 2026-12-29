// Files from the disc: how a name is found, and how files are loaded at once or little by little while the game runs.
// Classes of the original: AFileSystem and AFileISO9660 (drives), AShell (FileFinder), AFileLoader (QueuedFile).
//
// The game never waits for the disc. When the cabinet is switched on, the system copies the disc into the memory of the drive board (?). 8 MB after the beginning of that
// memory an ordinary ISO 9660 disc image starts, and that is what the game calls "driveA". Reading a file means copying it from there.
#pragma once
#include <cstddef>
#include <cstdint>

namespace idas3 {

// ---- Names ------------------------------------------------------------------------------------------------------------------------------
struct Mounted {char letter;const char* name;};             // up to four: 'a' to 'd'. This game has one, 'a' = "driveA" (0C04C620)
enum class PathKind {Unknown=0,ListOfDrives=1,OnDrive=2};
// "/driveA/binary/x" becomes "a:/binary/x". The name of the drive is compared exactly. 0C04C500
PathKind find_drive(const Mounted* drives,int count,const char* path,char* found);

constexpr std::uint32_t kOnBoard=0x80000000;                // in an address: the memory of the drive board, not the main memory
struct FileEntry {                      // 80 bytes, what the ISO 9660 library (0C1D2720) tells about a name
    std::uint32_t unknown_0,address,bytes,is_folder;
    char name[64];
};
struct Disc {
    virtual bool find(const char* path,FileEntry& entry)=0;                     // 0C1D2720, with a path from find_drive()
    virtual bool folder_exists(const char* path)=0;         // 0C04C980  "/" exists too
    virtual int entries(const char* folder)=0;              // 0C04CAC0
    virtual void entry_name(char* name,const char* folder,int index)=0;         // 0C04CBA0
protected:
    ~Disc()=default;
};

struct FileFinder {                     // AShell, 0C04CE60  remembers a folder, so that names without a leading "/" can be used
    char first_folder[256];
    char folder[256];                   // 256
    std::uint32_t wants_folder,methods; // 512
};
void full_path(const FileFinder& f,char* full,const char* path);                // 0C04CF00
bool change_folder(FileFinder& f,const char* path,Disc& disc);                  // 0C04D040  nullptr: back to the first one
bool name_matches(const char* a,const char* b);                                 // 0C087CA0  "*" and "?" in either of them
bool match_parts(const FileFinder& f,const char* rest,char* found,Disc& disc);           // 0C04D1A0  adds to `found`
bool find_matching(FileFinder& f,char* found,const char* pattern,Disc& disc);   // 0C04D340  the first file whose folders and name match

// ---- Loading at once ----------------------------------------------------------------------------------------------------------------------
enum LoadError : std::uint32_t {kNoMemory=1,kReadError=2};  // 0C2F4B48. Collected and never looked at: only the three places in the loaders that set a bit hold this address
struct LoadHelp {                       // buffers are addresses in the memory of the game
    virtual void wait_for_board()=0;    // 0C200B40
    virtual std::uint32_t size(const char* path)=0;         // 0C04D4A0  0: no such file
    virtual bool read(std::uint32_t to,const char* path)=0;                     // 0C04D460
    virtual std::uint32_t allocate(std::uint32_t bytes)=0;  // 0C021A60, or 0C021E80 for the second heap
    virtual void release(std::uint32_t buffer)=0;
    virtual std::uint32_t unpack(const char* path,std::uint32_t& bytes)=0;      // 0C04E220  see files/README.md
    virtual void breakpoint()=0;        // 0C1F82E0, 0C030760  red background. The second one was the developers' stop ("BREAK"); it is empty in this program
protected:
    ~LoadHelp()=default;
};
std::uint32_t load_file(const char* path,std::uint32_t* bytes,std::uint32_t& errors,LoadHelp& help);        // 0C04E480
std::uint32_t load_to_second_heap(const char* path,std::uint32_t* bytes,std::uint32_t& errors,LoadHelp& help);      // 0C04E760  never unpacks. Only the sound uses it

// ---- Loading while the game runs ----------------------------------------------------------------------------------------------------------
enum class JobState : std::int32_t {Loading=0,Loaded=1,NotFound=2,Failed=3};
struct QueuedFile {                        // AFileLoader, 104 bytes. The owner looks at the state once per update, and keeps the buffer afterwards
    std::uint32_t previous,next,magic,methods;
    JobState state;                     // 16
    std::uint32_t bytes,done;           // 20   on the disc
    std::uint32_t source;               // 28   where the next byte comes from
    std::uint32_t unpacked,room;        // 32   room: rounded up to whole kilobytes
    std::uint8_t packed,on_board,unknown_42[2];             // 40
    struct{std::uint32_t input,input_bytes,input_total,output,output_room,rest[9];} unpacker;                 // 44   z_stream of zlib 1.1.3
    std::uint32_t buffer;               // 100
};
static_assert(sizeof(QueuedFile)==104&&offsetof(QueuedFile,packed)==40&&offsetof(QueuedFile,buffer)==100);
struct FileQueue {                      // 0C99AAF4
    std::int32_t kilobytes;             // per update, for all files together: 64
    std::int32_t jobs;
    // then the list of jobs, and at 2092 the address of a buffer of 1 KB for packed data
};
enum class Unpacked {More,End,Error};
struct QueueHelp {
    virtual void wait_for_board()=0;    // 0C200B40
    virtual void read(std::uint32_t source,std::uint32_t to,std::uint32_t bytes,std::uint32_t space)=0;       // 0C1E8810, 0C200A60  from the drive board; space: how much of `to` it may touch
    virtual void copy(std::uint32_t source,std::uint32_t to,std::uint32_t bytes)=0;                           // 0C22688C  from main memory
    virtual Unpacked unpack(QueuedFile& j)=0;                  // 0C21E580  zlib's inflate()
    virtual bool end_unpacker(QueuedFile& j)=0;                // 0C21E3C0
    virtual void breakpoint()=0;        // 0C030760  empty in this program
    virtual void release(std::uint32_t buffer)=0;           // 0C021AA0
    virtual QueuedFile* first()=0;
    virtual QueuedFile* after(QueuedFile& j)=0;                   // nullptr: that was the last one
    virtual void remove(QueuedFile& j)=0;                      // 0C04E140
protected:
    ~QueueHelp()=default;
};
bool is_packed(const char* path);       // 0C04D960  ends in ".nz"
struct NewFileHelp {
    virtual bool exists(const char* path)=0;                // 0C04C860
    virtual std::uint32_t address(const char* path)=0;      // 0C04CE00  with kOnBoard
    virtual std::uint32_t size(const char* path)=0;         // 0C04CDA0
    virtual std::uint32_t allocate(std::uint32_t bytes)=0;  // 0C021A60
    virtual void release(std::uint32_t buffer)=0;           // 0C021AA0
    virtual bool packed_size(std::uint32_t source,std::uint32_t& bytes)=0;      // reads the 32 bytes in front of the data (0C021E80, 0C200A60). false: no memory for them
    virtual bool begin_unpacker(QueuedFile& f)=0;           // 0C21E420  zlib's inflateInit2()
    virtual void breakpoint()=0;        // 0C030760  empty in this program
    virtual void enqueue(QueuedFile& f)=0;                  // 0C04E100  at the end
protected:
    ~NewFileHelp()=default;
};
void begin_file(QueuedFile& f,const char* path,NewFileHelp& help);              // 0C04D600, 0C04D9C0  AFileLoader::AFileLoader
bool load_part(QueuedFile& j,std::uint32_t bytes,QueueHelp& help);                 // 0C04DEE0  true: complete
JobState load_packed_part(QueuedFile& j,std::uint32_t bytes,std::uint32_t input_buffer,QueueHelp& help);         // 0C04DD40
void update_files(FileQueue& q,std::uint32_t input_buffer,QueueHelp& help);     // 0C04DF80
}   // namespace idas3
