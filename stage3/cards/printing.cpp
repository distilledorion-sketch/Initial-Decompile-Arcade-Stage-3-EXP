#include "printing.h"

namespace idas3 {
namespace {
constexpr int kCourseOrder[9]={0,1,2,3,5,8,4,6,7};          // as printed, from left to right
const std::string kMargin(8,' '),kNewLine="\r",kNothing="  ",kOneSet(6,' ');
constexpr int kStarsInPicture=4;

// After the whole story has been finished once, all nine names stay on the card.
bool earned(const PlayerData& p,int course){return course_cleared(RivalRecords{const_cast<std::uint8_t*>(p.rivals)},course);}
}   // namespace

bool print_front(PlayerData& p,const Card& c,const CardTexts& t,CardPrinter& printer){
    const std::string large="\x1bs21",normal="\x14";
    std::string s=kMargin+large;
    for(int i=0;i<5;++i)s+=i<p.name_length?t.letters[c.name[i]]:kNothing;
    s+=normal+"   "+t.number_sign+t.digits[p.player_number/100]+t.digits[p.player_number/10%10]+t.digits[p.player_number%10]+kNewLine;
    PlayerData maker{};choose_maker(maker,c.car);
    s+=kMargin+t.makers[maker.maker]+kNewLine+kMargin+t.cars[c.car]+kNewLine+kMargin;
    for(int i=0;i<9;++i){
        const int course=kCourseOrder[i];
        if(p.round>0||earned(p,course)){p.course_printed[course]=1;s+=t.courses[i];}
        else s+=kNothing;
    }
    if(!printer.ready())return false;
    printer.print(s+kNewLine);
    return true;
}

bool print_courses(PlayerData& p,const CardTexts& t,CardPrinter& printer){
    std::string s=kNewLine+kNewLine+kNewLine+kNewLine+kMargin;
    bool any=false;
    for(int i=0;i<9;++i){
        const int course=kCourseOrder[i];
        if(!p.course_printed[course]&&earned(p,course)){p.course_printed[course]=1;s+=t.courses[i];any=true;}
        else s+=kNothing;                                   // leaves alone what is there
    }
    if(!any)return true;
    if(!printer.ready())return false;           // too late: these courses now count as printed
    printer.print(s);
    return true;
}

bool print_stars(const CardDesk& d,PlayerData& p,const CardTexts& t,CardPrinter& printer){
    if(!p.printing_star)return true;
    std::string s=kNewLine+kNewLine+kNewLine+kNewLine+kNewLine+kMargin;
    for(int i=0;i<d.print_row;++i)s+=kOneSet;
    for(int i=0;i<d.print_column/kStarsInPicture;++i)s+=kNothing;
    for(int i=0;i<d.star_slot;++i)s+=t.star_slots[i];
    if(!printer.ready())return false;
    p.stars_printed+=d.stars_at_once;
    printer.print(s);
    return true;
}

bool prepare_star(CardDesk& d,PlayerData& p,int stars,CardPrinter& printer){
    if(d.star_step==0){
        if(printer.busy())return false;
        const int have=p.stars_printed;
        if(have>=stars){p.printing_star=p.more_stars=0;d.star_step=2;return false;}
        d.star_row=have/10;d.star_column=have%10;
        // A picture replaces what is under it, so stars that belong to one picture are printed together where possible.
        d.stars_at_once=1;
        StarChoice c{d.star_column==9?StarPicture::LastOfTen:StarPicture::OneOfFour,d.star_column==9?d.star_row:d.star_column%kStarsInPicture};
        if((d.star_column==0||d.star_column==4)&&stars>=have+4){d.stars_at_once=4;c={StarPicture::Four,0};}
        else if(d.star_column==8&&stars>=have+2){d.stars_at_once=2;c={StarPicture::LastTwo,d.star_row};}
        p.more_stars=have+d.stars_at_once!=stars;
        d.single_star=d.stars_at_once==1;
        p.printing_star=1;d.star_step=1;
        printer.draw(d.star_slot,c);
        return false;
    }
    if(d.star_step==1){
        if(printer.busy())return false;
        printer.load(d.star_slot);
        ++d.star_slot;d.star_step=2;
        return false;
    }
    return d.star_step==2&&!printer.busy();
}
}   // namespace idas3
