// needs: panels/sprites.cpp
// Compares both kinds of picture sheet and the numbers made of sprites with panels/sprites.cpp: where, how large and with which texture everything is drawn, and how a sheet is loaded.
//   panels_sprites_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../panels/sprites.h"
using namespace verify;using idas3::SpritePicture;
namespace {
constexpr u32 kSheet=0x0d010000,kTable=0x0d010100,kTags=0x0d010200,kPool=0x0d011000,kPoolSize=0x4000,kEntries=0x0d016000,kCorners=0x0d017000,kNumber=0x0d018000,kPictures=0x0d019000,kPlaces=0x0d01a000,kBy=0x0d01b000,kPlaceOf=0x0d0f0000,
    kModel=0x0c1d7120,kSprite=0x0c1e7e80,kAllocate=0x0c021960,kLoad=0x0c04e480,kTextures=0x0c2f4b94,kPath=0x0d01b100;
idas3::Spot place_of(int n){return {float(n)*0.03f-1,1.5f-float(n%7)*0.4f,-0.1f-float(n%5)*0.21f};}
struct Screen final:idas3::ModelScreen,idas3::SpriteScreen{
    CallLog& calls;explicit Screen(CallLog& c):calls(c){}
    idas3::Spot place_of(int n)override{return ::place_of(n);}u32 model_of(int n)override{return 0x1000+u32(n);}
    void model(u32 k,idas3::SheetView p,float w,float h)override{calls.made(kModel,k,as_bits(p.size),as_bits(p.x),as_bits(p.y),as_bits(p.z),as_bits(w),as_bits(h));}
    void sprite(const SpritePicture& p)override{CallLog::Call c{kSprite};c.resize(21);std::memcpy(&c[1],&p,80);calls.readable.push_back(c);}
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: panels_sprites_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):100000;t.rng.seed(argc>3?std::strtoul(argv[3],nullptr,10):1);
    t.regions={{kSheet,84,"sheet"},{kPool,kPoolSize,"pictures"},{kNumber,48,"number"},{kPictures,2000,"sprites"},{kTextures,4,"textures used"}};t.scratch={{kPath,64,"name"},{0x0c380780,0x100,"exception records"},{0x0cb53400,0x400,"exception records"}};t.prepare();
    CallLog calls{t.cpu};auto& r=t.cpu.r;auto& fr=t.cpu.fr;const auto on=[&](u32 a,std::function<void(Cpu&)> f){t.cpu.watches.push_back({a,f});};
    // One picture is one chain of matrix calls: size, place, and for some another size.
    float size[2]{1,1},own[2]{1,1};idas3::Spot at{};bool placed=false;const auto fresh=[&]{size[0]=size[1]=own[0]=own[1]=1;at={};placed=false;};
    calls.replace({0x0c1fcc60,0x0c1f65c0,0x0c1f69d0,0x0c1f6ac0,0x0c1fd060,kModel,kSprite,kPlaceOf,0x0c1fa9e0},-1);
    on(0x0c1fcc60,[&](Cpu&){fresh();});on(0x0c1f69d0,[&](Cpu& c){float* s=placed?own:size;s[0]*=as_float(c.fr[4]);s[1]*=as_float(c.fr[5]);});
    on(0x0c1f6ac0,[&](Cpu& c){at={at.x+as_float(c.fr[4]),at.y+as_float(c.fr[5]),at.z+as_float(c.fr[6])};placed=true;});on(0x0c1fd060,[&](Cpu& c){at={at.x+m.rf(c.r[4]),at.y+m.rf(c.r[4]+4),at.z+m.rf(c.r[4]+8)};placed=true;});
    on(kModel,[&](Cpu& c){if(size[0]!=size[1])throw Fault("uneven");calls.original.push_back({kModel,c.r[4],as_bits(size[0]),as_bits(at.x),as_bits(at.y),as_bits(at.z),as_bits(own[0]),as_bits(own[1])});});
    on(kPlaceOf,[&](Cpu& c){const auto p=place_of(s32(c.r[5]));m.wf(c.r[2],p.x);m.wf(c.r[2]+4,p.y);m.wf(c.r[2]+8,p.z);});
    on(kSprite,[&](Cpu& c){CallLog::Call k{kSprite};for(u32 i=0;i<20;++i)k.push_back(m.r32(c.r[4]+4*i));calls.original.push_back(k);});
    m.w16(kTable+72,0);m.w32(kTable+76,kPlaceOf);for(u32 k=0;k<64;++k)m.w32(kTags+4*k,0x1000+k);
    // loading
    u32 pool=kPool;std::vector<u32> made;calls.replace(kAllocate,-1);calls.replace({0x0c021980,0x0c04ce60,0x0c04cec0,0x0c1436c0,0x0c055d60,0x0c1e7940,0x0c1f6f80,0x0c212960},-1);calls.replace(0x0c04c860,-1,1);calls.replace(kLoad,-1);
    on(kAllocate,[&](Cpu& c){calls.returns(kAllocate,pool);made.push_back(pool);pool+=c.r[5]+4;});u32 loads=0,entries_size=0;on(kLoad,[&](Cpu& c){if(loads++==0){m.w32(c.r[5],entries_size);calls.returns(kLoad,kEntries);}else calls.returns(kLoad,kCorners);});
    Screen screen{calls};const auto picture=[&](u32 i)->SpritePicture&{return overlay<SpritePicture>(m,kPictures+80*i);};
    const auto start=std::chrono::steady_clock::now();
    try{for(u64 i=0;i<cases;++i){
        const char* what="";bool same=true;const u32 kind=u32(i%14);
        if(kind<5){
            const int pictures=t.integer(0,20),n=t.pick({-1,0,pictures-1,pictures,t.integer(-2,22)});const float tangent=t.pick({0.4142136f,1.0f,t.real(0.1f,2)});
            for(u32 k=0;k<84;k+=4)m.w32(kSheet+k,t.rng());auto& sheet=overlay<idas3::SheetInMemory>(m,kSheet);sheet.methods=kTable;sheet.files.count=pictures;sheet.shown_models=kTags;sheet.tangent=tangent;const idas3::ShownSize shown{t.real(0,2),t.real(0,2)};
            const idas3::Spot by{t.real(-1,1),t.real(-1,1),t.real(-0.1f,0.1f)};m.wf(kBy,by.x);m.wf(kBy+4,by.y);m.wf(kBy+8,by.z);const u32 other=t.chance(40)?0x7777:0;
            // where the sheet keeps the number of pictures and the last size
            const auto run=[&](u32 routine,u32 a,u32 b=0,u32 c=0){return [&,routine,a,b,c]{fresh();r[4]=kSheet;r[5]=a;r[6]=b;r[7]=c;t.cpu.call(routine,kStack);return 0u;};};
            sheet.size=shown;
            if(kind==0)same=t.compare(what="a picture",i,run(0x0c145920,u32(n)),[&]{idas3::show_picture(n,pictures,tangent,screen);return 0u;});
            else if(kind==1)same=t.compare(what="a moved picture",i,run(0x0c145ec0,u32(std::max(n,0)),kBy,other),[&]{idas3::show_picture_moved(std::max(n,0),by,other,shown,tangent,screen);return 0u;});
            else if(kind==2)same=t.compare(what="another model",i,run(0x0c145b00,0x7777,u32(n)),[&]{idas3::show_model_in_place_of(n,0x7777,tangent,screen);return 0u;});
            else if(kind==3)same=t.compare(what="a whole sheet",i,run(0x0c145dc0,0),[&]{idas3::show_whole_sheet(pictures,tangent,screen);return 0u;});
            else{const int p=std::max(n,0);same=t.compare(what="beside a picture",i,[&]{fresh();r[4]=kSheet;r[5]=u32(p);t.cpu.call(0x0c145a00,kStack);calls.original.push_back({kModel,0x5555,as_bits(size[0]),as_bits(at.x),as_bits(at.y),as_bits(at.z),as_bits(own[0]),as_bits(own[1])});return 0u;},
                [&]{screen.model(0x5555,idas3::stand_at(p,tangent,screen),1,1);return 0u;});}
        }else if(kind==5){
            const u32 pictures=u32(t.integer(1,4)),first=u32(t.integer(0,900));u32 used=0;for(u32 k=0;k<44;k+=4)m.w32(kSheet+k,0);entries_size=pictures*16;loads=0;pool=kPool;made.clear();
            for(u32 k=0;k<pictures;++k){auto& e=overlay<idas3::SpriteFileEntry>(m,kEntries+16*k);e={u32(t.integer(0,40)),t.integer(1,6),1,2};if(t.chance(60))e.corners=4;const float x=t.real(0,600),y=t.real(0,440),w=t.real(1,60),h=t.real(1,60);
                for(int c=0;c<e.corners;++c){auto& v=overlay<idas3::SpriteCorner>(m,kCorners+28*used++);v={x+(c&1?w:0)+t.real(-0.2f,0.2f),y+(c&2?h:0)+t.real(-0.2f,0.2f),t.real(0,9),float(c),2,3,4};}}
            auto& sheet=overlay<idas3::SpriteSheetInMemory>(m,kSheet);sheet.textures=t.integer(1,9);m.w32(kTextures,first);const u32 own_textures=u32(sheet.textures);
            same=t.compare(what="loading a sheet",i,[&]{r[4]=kSheet;r[5]=kPath;r[6]=kPath;t.cpu.call(0x0c143f40,kStack);return 0u;},[&]{
                sheet.pictures.at=made.back();sheet.picture_count=s32(pictures);sheet.first_texture=s32(first);sheet.entries.at=kEntries;sheet.entry_count=s32(pictures);sheet.corners=made[0];m.w32(kTextures,first+own_textures);
                const auto* corner=&overlay<idas3::SpriteCorner>(m,kCorners);
                for(u32 k=0;k<pictures;++k){const auto& e=overlay<idas3::SpriteFileEntry>(m,kEntries+16*k);auto* mine=&overlay<idas3::SpriteCorner>(m,made[1+k]);m.w32(made[0]+4*k,made[1+k]);
                    for(int c=0;c<e.corners;++c){mine[c]=*corner++;idas3::tidy_corner(mine[c]);}
                    overlay<SpritePicture>(m,made.back()+80*k)=idas3::picture_from_corners(e,mine,first);}
                return 0u;});
        }else{
            for(u32 k=0;k<2000;k+=4)m.w32(kPictures+k,u32(t.integer(0,400)));for(u32 k=0;k<25;++k){auto& p=picture(k);p.x=t.real(0,640);p.y=t.real(0,480);p.z=t.real(0,1);}
            for(u32 k=0;k<48;k+=4)m.w32(kNumber+k,0);const u32 dash=t.chance(80)?kPictures+80:0,point=t.chance(70)?kPictures+160:0;const int digits=t.integer(0,8),all=t.integer(1,8),decimals=t.integer(0,4);const float down=t.pick({0.0f,t.real(-50,50)});
            const u32 packed=t.chance(20)?0:u32(t.rng())>>t.integer(0,31);
            auto& number=overlay<idas3::SpriteRealNumberInMemory>(m,kNumber);number.number={0,{kPictures},{dash},{kPictures+80*8},digits,down};
            idas3::SpriteNumber n{&picture(0),dash?&picture(1):nullptr,&picture(8),digits,down};const idas3::SpriteRealNumber real{all,decimals,point?&picture(2):nullptr};
            const auto run=[&](u32 routine){return [&,routine]{r[4]=kNumber;r[5]=packed;t.cpu.call(routine,kStack);return 0u;};};const auto keep=[&]{number.number.digits=n.digits;return 0u;};
            if(kind==6)same=t.compare(what="number",i,run(0x0c0daca0),[&]{idas3::draw_sprite_number(n,packed,screen);return 0u;});
            else if(kind==7)same=t.compare(what="dashes",i,run(0x0c0dad20),[&]{idas3::draw_sprite_dashes(n,screen);return 0u;});
            else if(kind<11){
                number.all_digits=all;number.decimals=decimals;number.point.at=point;auto& with_sign=overlay<idas3::SpriteSignedInMemory>(m,kNumber);with_sign.plus.at=kPictures+80*3;with_sign.minus.at=kPictures+80*4;
                if(kind==8)same=t.compare(what="number with a point",i,run(0x0c0db160),[&]{idas3::draw_sprite_real_number(n,real,packed,screen);return keep();});
                else if(kind==9)same=t.compare(what="number with a sign",i,run(0x0c0db6c0),[&]{idas3::draw_sprite_signed(n,real,picture(3),picture(4),packed,screen);return keep();});
                else same=t.compare(what="dashes with a point",i,run(0x0c0db120),[&]{idas3::draw_sprite_real_dashes(n,real,screen);return keep();});
            }else if(kind<13){
                auto& as_time=overlay<idas3::SpriteTimeInMemory>(m,kNumber);for(u32 k=0;k<3;++k)as_time.marks[k].at=kPictures+80*(3+k);const SpritePicture* const marks[3]={&picture(3),&picture(4),&picture(5)};
                if(kind==11)same=t.compare(what="time",i,run(0x0c0db480),[&]{idas3::draw_sprite_time(n,marks,packed,screen);return 0u;});
                else same=t.compare(what="no time",i,run(0x0c0db440),[&]{idas3::draw_sprite_no_time(n,marks,screen);return 0u;});
            }else{
                const u32 a=u32(t.integer(0,20)),b=u32(t.integer(0,20));overlay<idas3::SpriteSheetInMemory>(m,kSheet).pictures.at=kPictures;overlay<idas3::SpriteSheetInMemory>(m,kSheet).picture_count=s32(a);const idas3::Spot p{t.real(0,640),t.real(0,480),t.pick({0.0f,-0.0f,t.real(0,1)})};
                const int which=t.integer(0,3);
                if(which==0)same=t.compare(what="another texture",i,[&]{r[4]=kSheet;r[5]=a;r[6]=b;t.cpu.call(0x0c1444a0,kStack);return 0u;},[&]{screen.sprite(idas3::with_texture_of(picture(a),picture(b)));return 0u;});
                else if(which==1)same=t.compare(what="placing",i,[&]{r[4]=kSheet;r[5]=a;fr[4]=as_bits(p.x);fr[5]=as_bits(p.y);fr[6]=as_bits(p.z);t.cpu.call(0x0c144600,kStack);return 0u;},[&]{idas3::put_sprite(picture(a),p.x,p.y,p.z);return 0u;});
                else if(which==2)same=t.compare(what="all sprites",i,[&]{r[4]=kSheet;t.cpu.call(0x0c144540,kStack);return 0u;},[&]{for(u32 k=0;k<a;++k)screen.sprite(picture(k));return 0u;});
                else same=t.compare(what="one sprite",i,[&]{r[4]=kSheet;r[5]=a;t.cpu.call(0x0c144480,kStack);return 0u;},[&]{screen.sprite(picture(a));return 0u;});
            }
        }
        if(!same||!calls.same(what,i))return 1;
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu pictures, numbers and sheets",(unsigned long long)cases);t.report(0x0c143f40,0x0c146780,summary,start);
}
