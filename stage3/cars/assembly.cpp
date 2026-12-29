#include "assembly.h"
#include <cstring>

namespace idas3 {

// ---- Files ----------------------------------------------------------------------------------------------------------------------------

CarFiles car_files(const CarName& name){
    if(name.car[0]==0)return car_files({"toyota_ae86t","sdwtoy_ae86t"});     // a car without files is a Trueno
    const std::string car=name.car,shadow=name.shadow,model="/driveA/model/car/"+car+"/"+car;
    return {model+"_pol",model+"_tex","/driveA/parts/"+car+".bin","/driveA/model/shadow/"+shadow+"/"+shadow};
}

// ---- What is fitted -------------------------------------------------------------------------------------------------------------------

void standard_order(int car,VersionOrder& order){
    for(int i=0;i<6;++i)order[i]=i;
    if(car==RX7TypeR){order[2]=4;order[3]=2;order[4]=3;}
}

namespace {constexpr int kBit[kChoices]={0,3,7,10,13,16,19,22,25,28,30,31};}                 // bit 6 belongs to nothing: one routine can set it (0C028440), nothing calls that, and nothing reads the bit
int version(std::uint32_t fitted,Choice what){return static_cast<int>(fitted>>kBit[what]&(what<ST?7u:what==ST?3u:1u));}

void fit(std::uint32_t& fitted,Choice what,int choice,const VersionOrder& order,int car){
    std::uint32_t mask=7;
    if(what<=TI){
        static constexpr int kEvoIII[7]={0,1,2,6,3,4,5},kImprezaVI[7]={0,1,2,5,3,4,6};         // the wheels of these two are in another order, and have 7 versions
        if(what==TI&&car==EvoIII)choice=kEvoIII[choice];
        if(what==TI&&car==ImprezaVI)choice=kImprezaVI[choice];
        if(choice<=5)choice=order[choice];
    }
    if(what==E1||what==E2)mask=1;
    if(what==ST){                                            // two stickers, which can be there together. 1 and 2 add one, 0 takes both off
        mask=3;
        if(choice==1||choice==2)choice|=static_cast<int>(fitted>>28);
    }
    fitted=(fitted&~(mask<<kBit[what]))|(static_cast<std::uint32_t>(choice)&mask)<<kBit[what];
}

void fit_like_rival(std::uint32_t& fitted,PlateDigits& plate,const RivalCar& parts,const RivalPlate& number,const VersionOrder& order,int car){
    static constexpr struct {std::uint8_t at;Choice what;} kList[11]={{0,FS},{1,MR},{3,BN},{4,SS},{5,RB},{6,RW},{7,MF},{8,TI},{9,kColour},{10,E1},{11,E2}};
    for(const auto& l:kList)fit(fitted,l.what,parts.fitted[l.at],order,car);
    for(int i=0;i<5;++i)plate.digit[i]=static_cast<std::uint8_t>(number.digits[i]);
}

PlateDigits plate_from_name(const std::int32_t (&letters)[5]){
    static constexpr struct {std::int32_t times,plus;} kLetter[5]={{63152,17706},{31673,54961},{83427,83315},{72941,1507},{98125,65447}};
    std::int32_t number=0;PlateDigits plate;
    for(int i=0;i<5;++i)number+=letters[i]*kLetter[i].times+kLetter[i].plus;
    number%=100000;
    for(int i=4;i>=0;--i,number/=10)plate.digit[i]=static_cast<std::uint8_t>(number%10);
    return plate;
}

void choose_places(std::int32_t (&places)[kPlaces],std::uint32_t fitted,int car,int rival,bool& pop_up_lights){
    for(int i=0;i<kPlaces;++i)places[i]=i;
    const bool rivals_car=rival>=0,extra=version(fitted,E1),sticker=version(fitted,ST)&1,other_sticker=version(fitted,ST)&2;
    const int nose=version(fitted,FS),bonnet=version(fitted,BN),skirts=version(fitted,SS),bumper=version(fitted,RB),colour=version(fitted,kColour);
    const auto show=[&](int place){places[place]=kDrawAnyway;};
    const auto hide=[&](int place){places[place]=kNothing;};
    const auto replace=[&](int place,int by){places[place]=by;};
    const auto lettering=[&](bool first){show(first?kOwnPart:kOwnPart2);};
    switch(car){
    case TruenoAE86:
        if(rival==Takumi1||rival==Takumi2)show(kRivalsPart);      // the name of the tofu shop on the door. A player's sticker is place 26
        if(nose==1)show(kNose);                              // this spoiler goes under the standard nose instead of replacing it
        if(bonnet==1){replace(kPopUpShut,202);replace(kPopUpMoving,202);}               // the covers of the lamps are black like the tuned bonnet
        if(colour<=2)lettering(colour==0);
        break;
    case LevinAE86:
        if(nose==1)show(kNose);
        if(colour<=2)lettering(colour==0);
        if(rivals_car)show(kRivalsPart);
        if(extra){hide(kGrille);show(205);}
        break;
    case LevinAE85:
        if(colour<=2)lettering(colour!=1);
        if(rivals_car||sticker)show(kRivalsPart);
        break;
    case MRS:case RoadsterNB:if(extra)show(kOwnPart);break;
    case Altezza:case CelicaGTFour:if(nose>=1&&nose<=3)hide(kGrille);break;
    case GTR_R32:case EvoIII:case EvoV:case RX8:if(rivals_car)show(kRivalsPart);break;
    case SilviaKsS13:
        if(nose==2||nose==3)hide(kGrille);
        if(colour<=1){                                     // painted in two colours: the body and the parts that go with it are other models
            const int two=kTwoTone+colour*6;
            replace(kBody,two);
            if(nose<=1)replace(kNose+nose,two+1+nose);
            if(skirts<=1)replace(kSkirts+skirts,two+3+skirts);
            if(bumper==0)replace(kBumper,two+5);
        }
        if(rivals_car)show(kRivalsPart);
        break;
    case SilviaQsS14:
        if(nose>=1&&nose<=3)hide(kGrille);
        if(rivals_car||sticker)show(kOwnPart);
        if(rivals_car||other_sticker)show(kRivalsPart);
        break;
    case SilviaKsS14:if(nose==3)hide(kGrille);break;
    case SilviaS15:if(rivals_car)show(kOwnPart);break;       // two people, black outlines
    case Nissan180SX:
        if(version(fitted,RW)==1){show(kWing);show(kReflectedWing);}  // the standard wing stays, also in the reflections
        if(rivals_car||sticker)show(kRivalsPart);
        break;
    case Sileighty:if(nose==3)hide(kGrille);if(rivals_car)show(kRivalsPart);break;      // somebody in the passenger seat
    case CivicEK9:if(nose==4)hide(kGrille);break;
    case CivicEG6:if(nose==4)hide(kGrille);if(rivals_car)show(kRivalsPart);break;
    case IntegraDC2:if(nose!=0)hide(kGrille);break;
    case S2000:
        if(bumper==1){replace(kMuffler+version(fitted,MF),kMuffler+1);hide(kMuffler);}              // the bumper brings its own muffler; a tuned one becomes the first
        if(extra)show(kOwnPart);
        break;
    case EvoIV:                                              // in the first colour the standard mirrors are the first tuned ones
        if(colour==0){replace(kMirrors,kMirrors+1);replace(kReflectedMirrors,kReflectedMirrors+1);replace(kTunnelMirrors,kTunnelMirrors+1);
            replace(kMirrorGlass,kMirrorGlass+1);}
        if(rivals_car)show(kRivalsPart);
        break;
    case RX7TypeR:
        if(extra)show(kOwnPart);
        if(nose==2){                                         // a nose with lamps of its own: no pop-up lights any more
            for(int place:{+kPopUpShut,+kPopUpMoving,+kReflectedLamps,kReflectedLamps+1})hide(place);
            pop_up_lights=false;
        }
        if(rival==Keisuke1)show(kRivalsPart);
        if(rival==Keisuke2){hide(kRivalsPart);hide(kOwnPart);}
        if(rival==Kenta)show(kOwnPart);
        break;
    case RX7FC3S:
        if(rival==Ryosuke1)show(kSticker1);
        if(bumper==4)replace(kSticker1,210);                 // the same sticker, a little larger and further out
        break;
    case RoadsterNA:
        hide(kReflectedBonnet);                              // its bonnets are reflected from two places of their own, 111 and 112
        if(bonnet==1)hide(kReflectedBonnet+1);
        if(extra)show(kOwnPart);
        break;
    case ImprezaVI:if(nose==2)hide(kGrille);break;
    case ImprezaGDB:if(nose==2||nose==3)hide(kGrille);break;
    case Cappuccino:if(extra||rivals_car)show(kOwnPart);break;
    case Skyline25GT:if(rivals_car||sticker)show(kRivalsPart);break;
    case EvoVI:
        if(rivals_car)show(kRivalsPart);
        if(colour!=1)show(kOwnPart);
        else{                                                // one colour has large stripes, which are on every standard part separately
            show(kOwnPart2);replace(kPopUpShut,191);replace(kPopUpMoving,192);
            if(bonnet==0)show(207);
            if(nose==0)show(208);
            if(bumper==0)show(198);
        }
        if(bumper!=2)show(colour<=2?205:206);
        break;
    }
}

Track wider_track(std::uint32_t fitted,int car,const Track* const* by_version){
    int front=version(fitted,FS),rear=version(fitted,RB);
    if(car<=LevinAE85)front=rear=version(fitted,SS);         // the parts that make room for wide wheels
    else if(car==RX7TypeR||car==RX7TypeA)rear=front;
    const auto row=[](int v){return v>5?0:v-1;};
    return {front?by_version[car][row(front)].front:0,rear?by_version[car][row(rear)].rear:0};
}

// ---- Models of a car ------------------------------------------------------------------------------------------------------------------

Model* CarModels::at(int place)const{
    if(place>=kFirstTunnel&&place<=kLastTunnel)return tunnel[place-kFirstTunnel];
    return numbers[place]<0?nullptr:file[numbers[place]];
}

namespace {
constexpr std::uint32_t kWhite=0xffffff;
void no_strip(Strip&){}
void no_material(Material&){}
// The artists left everything white that takes the car's colour.
bool is_paint(const Material& m){return (m.colour&kWhite)==kWhite&&m.picture[0].texture==-1;}

// Materials of the body and its parts, counted. The marks stop after 256.
template<class F>void each_body_material(const CarModels& car,F f){
    int number=0;
    for(int place=0;place<kFirstReflection;++place){
        Model* m=car.at(place);
        if(!m||(place>=kWheel&&place<kWheel+7))continue;
        each_packet(*m,[&](Material& material){if(number<256)f(material,number);++number;},no_strip);
        if(number>=256)return;
    }
}
int first_picture(Model& m){
    int texture=-1;bool found=false;
    each_packet(m,[&](Material& material){if(!found)texture=material.picture[0].texture;found=true;},no_strip);
    return texture;
}
}

void prepare_car(CarModels& car,CarPaint& paint,int first_texture,CarLoading& loading){
    if(Model* m=car.at(kFirstReflection))paint.reflections=first_picture(*m)+first_texture;
    for(int i=0;i<=kLastTunnel-kFirstTunnel;++i){            // the tunnel's set is a copy of the reflections' set, without the mirrors' glass
        Model* m=car.at(kFirstReflection+i+(i>=kMirrorGlass-kFirstReflection?12:0));
        car.tunnel[i]=m?loading.copy(*m):nullptr;
        if(m)loading.prepare_textures(*car.tunnel[i]);
    }
    for(int place=kFirstReflection;place<kLastReflection;++place)if(Model* m=car.at(place))each_packet(*m,no_material,[](Strip& s){
        s.texturing[0].control=(s.texturing[0].control&~0x3fu)|3u<<3|2u;    // the reflections are a picture of 64 by 32 points, 5+6+5 bits, row by row
        s.texturing[0].place=(s.texturing[0].place&~(7u<<27))|1u<<27|1u<<26;
    });
    for(int place=kFirstReflection;place<=kLastTunnel;++place)if(Model* m=car.at(place)){
        bool first=true;const bool glass=place>=kMirrorGlass&&place<kMirrorGlass+12;
        each_packet(*m,[&](Material& material){
            if(!first)return;
            first=false;paint.layer[place-kFirstReflection]=&material;material.colour=(material.colour&kWhite)|0x3fu<<24;
        },[&](Strip& s){if(!glass)s.texturing[0].control=(s.texturing[0].control&0xe3f7ffffu)|1u<<26;});    // light is added to the paint below; nothing gets darker
    }
    each_body_material(car,[&](Material& material,int number){if(is_paint(material))paint.takes_colour[number/32]|=1u<<(number%32);});
    if(Model* m=car.at(kPopUpShut))each_packet(*m,[](Material& material){material.lighting&=~0x600u;},
        [](Strip& s){s.texturing[0].control&=~(3u<<22);});    // with fog: 0 in these two bits takes the chip's table of fog
    paint.count=0;paint.gloss=0;
    for(int place=0;place<kPlaces;++place)if(Model* m=car.at(place))each_packet(*m,[&](Material& material){
        if(paint.count==100||!is_paint(material))return;
        paint.same[paint.count++]=&material;
        if(paint.gloss==0){paint.gloss=material.gloss;paint.highlight=static_cast<std::int32_t>(material.highlight&255u);}
    },no_strip);
    if(Model* m=car.at(kFirstTunnel))paint.tunnel_light=first_picture(*m)+first_texture;
}

void set_colour(const CarModels& car,CarPaint& paint,std::uint32_t rgb){
    paint.red=rgb>>16&255;paint.green=rgb>>8&255;paint.blue=rgb&255;
    each_body_material(car,[&](Material& m,int number){if(paint.takes_colour[number/32]>>(number%32)&1)m.colour=(m.colour&~kWhite)|(rgb&kWhite);});
}
void set_highlight(const CarModels& car,CarPaint& paint,std::uint32_t brightness){
    paint.highlight=static_cast<std::int32_t>(brightness&255u);
    each_body_material(car,[&](Material& m,int number){if(paint.takes_colour[number/32]>>(number%32)&1)m.highlight=(m.highlight&~kWhite)|(brightness&255u)*0x010101u;});
}

namespace {
void set_strength(const CarModels& car,CarPaint& paint,int first,int last,float strength){
    for(int place=first;place<=last;++place)if(car.at(place)){
        Material& m=*paint.layer[place-kFirstReflection];
        m.colour=(m.colour&kWhite)|static_cast<std::uint32_t>(static_cast<int>(strength*255.0f))<<24;
    }
}
}
void set_reflection(const CarModels& car,CarPaint& paint,int place,float strength){
    if(place<kFirstReflection||place>kLastReflection){set_strength(car,paint,kFirstReflection,kLastReflection,strength);return;}
    set_strength(car,paint,place,place,strength);
    if(place==kReflectedWindows&&car.number==RoadsterNA)set_strength(car,paint,111,112,strength);          // its bonnets, oddly, go with the windows
}
void set_tunnel_light(const CarModels& car,CarPaint& paint,int place,float strength){
    if(place<kFirstTunnel||place>kLastTunnel)set_strength(car,paint,kFirstTunnel,kLastTunnel,strength);
    else set_strength(car,paint,place,place,strength);
}

std::uint32_t gloss_code(float sharpness){
    float rest=sharpness/10.0f,octave=1.0f;std::uint32_t code=0;
    for(;code<8&&rest>octave;++code)octave*=2.0f;
    rest=rest/(octave/2.0f)-1.0f;
    return code<<5|static_cast<std::uint32_t>(rest*32.0f);
}

void refresh_car(const Appearance& a,const AppearanceTables& t,const CarModels& car,CarPaint& paint,AppearanceResult& out){
    out.pop_up_lights=t.pop_up_angle[car.number]>0;
    choose_places(out.places,a.fitted,car.number,a.rival,out.pop_up_lights);
    if(paint.colour_changed){
        const std::uint8_t* c=t.colours[car.number][version(a.fitted,kColour)];
        set_colour(car,paint,static_cast<std::uint32_t>(c[0]<<16|c[1]<<8|c[2]));paint.colour_changed=false;
    }
    const bool other=a.scene%8>3;                            // Akagi, Akina, Shomaru and Tsuchisaka: less on the paint, more on the glass
    set_reflection(car,paint,-1,other?0.28f:0.35f);
    set_reflection(car,paint,kReflectedWindows,other?0.4f:0.35f);
    for(int place=kMirrorGlass;place<kMirrorGlass+12;++place)set_reflection(car,paint,place,0.7f);
    set_tunnel_light(car,paint,-1,0.65f);
    out.strength[0]=0.35f;out.strength[1]=0.35f;out.strength[2]=0.16f;out.strength[3]=0.32f;              // only the developers' screens read these
    set_highlight(car,paint,51);                             // a fifth of full brightness
    paint.gloss=gloss_code(a.wet?230.0f:250.0f);
    for(int i=0;i<paint.count;++i)paint.same[i]->gloss=paint.gloss<<8|paint.gloss;
    out.wider=wider_track(a.fitted,car.number,t.wider);
}
}   // namespace idas3
