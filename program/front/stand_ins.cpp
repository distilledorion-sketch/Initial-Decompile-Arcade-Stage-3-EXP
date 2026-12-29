// Small replacements for parts of the hardware source that need outside libraries these games do not need.
#include "types.h"
#include "archive/archive.h"
#include "imgread/common.h"
#include "input/dreampotato.h"
#include "oslib/i18n.h"
#include "oslib/resources.h"
#include "ui/gui.h"
#include <filesystem>
#include <fstream>
#include <zlib.h>
namespace fs = std::filesystem;

// "naomi2.zip" and "initdexp.zip" are plain folders here (written by setup.py).
struct FolderFile : ArchiveFile {
    std::vector<u8> data; size_t at = 0; std::string name;
    u32 Read(void* b,u32 n) override { n=(u32)std::min<size_t>(n,data.size()-at); memcpy(b,data.data()+at,n); at+=n; return n; }
    size_t length() override { return data.size(); }
    const char* getName() override { return name.c_str(); }
};
struct Folder : Archive {
    fs::path dir;
    static FolderFile* load(const fs::path& p){
        std::ifstream f(p,std::ios::binary); if(!f) return nullptr;
        auto* r=new FolderFile; r->name=p.filename().string();
        r->data.assign(std::istreambuf_iterator<char>(f),{}); return r;
    }
    ArchiveFile* OpenFile(const char* n) override { return load(dir/n); }
    ArchiveFile* OpenFileByCrc(u32) override { return nullptr; } // found by name; setup.py checks the checksums
    bool Open(hostfs::File*) override { return true; }
};
Archive* OpenArchive(const std::string& path){
    fs::path p(path); p.replace_extension(); std::error_code e;
    if(path.empty()||!fs::is_directory(p,e)) return nullptr;
    auto* f=new Folder; f->dir=p; return f;
}
Disc* chd_parse(const char*,std::vector<u8>*){return nullptr;}
Disc* cdi_parse(const char*,std::vector<u8>*){return nullptr;}
Disc* cdio_parse(const char*,std::vector<u8>*){return nullptr;}
namespace dreampotato { void update(){} void term(){} }
namespace resource {
std::unique_ptr<u8[]> load(const std::string&,size_t& n){n=0;return nullptr;}
std::vector<std::string> listDirectory(const std::string&){return {};}
}
namespace i18n {
void init(){} void reloadLanguage(){}
std::string getSystemLocale(){return "en";}
std::string Ts(const std::string& m){return m;}
const char* T(const char* m){return m;}
const char* translateCtx(const std::string&,const char* m){return m;}
const char* translatePlural(const char* a,const char* b,int n){return n==1?a:b;}
}
GuiState gui_state = GuiState::Closed;
void gui_display_osd(){}
// The home console's modem and network card, and online achievements: not part of the cabinets.
namespace net::modbba { bool start(){return false;} void stop(){} void writeModem(u8){} int readModem(){return -1;} int modemAvailable(){return 0;} void receiveEthFrame(const u8*,u32){} }
class Serializer; class Deserializer;
namespace achievements { void serialize(Serializer&){} void deserialize(Deserializer&){} }
bool is_local_address(u32 a){ const u8* p=(const u8*)&a; return p[0]==127||p[0]==10||(p[0]==192&&p[1]==168)||(p[0]==172&&(p[1]&0xf0)==16)||(p[0]==169&&p[1]==254); }
extern "C" char* retro_strdup__(const char* s){ return _strdup(s); }
