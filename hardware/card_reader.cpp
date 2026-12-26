#include "card_reader.h"
#include <algorithm>
#include <cstring>

namespace idas3 {
namespace {
enum Control : int {kStart=2,kEnd=3,kEnquiry=5,kAcknowledge=6,kRefused=21,kNothing=-1};        // the usual control characters STX, ETX, ENQ, ACK, NAK
constexpr std::uint32_t kQueue=1024;
constexpr int kUpdate=16,kTries=5;                          // an update is counted as 16 ms, so all times are really 4% longer
}   // namespace

// ---- The line ---------------------------------------------------------------------------------------------------------------------------

int next_byte(SerialPort& p){
    p.in_busy=1;
    int byte=kNothing;
    if(p.in_waiting){byte=p.in[(p.in_next-p.in_waiting)%kQueue];--p.in_waiting;}
    p.in_busy=0;
    return byte;
}

void send(SerialPort& p,int byte){
    const std::uint8_t data=static_cast<std::uint8_t>(byte);
    send(p,&data,1);
}

void send(SerialPort& p,const std::uint8_t* data,std::uint32_t bytes){          // all or nothing
    if(p.out_waiting+bytes>kQueue){p.errors|=kOutFull;return;}
    p.out_busy=1;
    for(std::uint32_t i=0;i<bytes;++i){p.out[p.out_next]=data[i];p.out_next=(p.out_next+1)%kQueue;++p.out_waiting;}
    p.out_busy=0;
}

void throw_away_input(SerialPort& p){
    next_byte(p);
    while(next_byte(p)!=kNothing){}
}

// ---- Packets ----------------------------------------------------------------------------------------------------------------------------

std::uint8_t packet_check(const std::uint8_t* data,int bytes){
    std::uint8_t sum=0;
    for(int i=0;i<bytes;++i)sum^=data[i];
    return sum;
}

// Start mark, length, opcode, three zeros (the answer has its results there), data, end mark, checksum. The length counts itself and the end mark.
void send_packet(ReaderUnit& d,const ReaderPacket* types,PacketType type,const std::uint8_t* data,int extra){
    const ReaderPacket& t=types[static_cast<int>(type)];
    const int bytes=t.bytes+extra,length=bytes+6;
    send(d.port,kStart);send(d.port,length);send(d.port,t.opcode);
    for(int i=0;i<3;++i)send(d.port,0);
    std::uint8_t sum=static_cast<std::uint8_t>(length^t.opcode^kEnd);
    if(data){
        if(data!=d.last_data)std::copy_n(data,bytes,d.last_data);
        sum^=packet_check(d.last_data,bytes);
        send(d.port,d.last_data,static_cast<std::uint32_t>(bytes));
    }
    send(d.port,kEnd);send(d.port,sum);
    d.patience=t.patience+t.patience_more*d.unknown_2136;
    d.time=d.ready_time=d.not_ready_time=d.unknown_2120=0;
    d.last_packet=type;d.last_extra=extra;
    d.exchange=Exchange::WaitAck;
}

void take_status(ReaderUnit& d){
    d.place_byte=d.reply[2];
    d.shutter=static_cast<Shutter>(d.place_byte>>6);
    d.cards_in_box=d.place_byte>>5&1;d.box_empty=!d.cards_in_box;
    switch(d.place_byte&31){case 0:d.place=CardPlace::None;break;case 1:d.place=CardPlace::AtSlot;break;case 24:d.place=CardPlace::Inside;break;default:d.place=CardPlace::Other;}
    const auto position=[](const char* list,int entries,int letter){const char* at=std::find(list,list+entries,static_cast<char>(letter));return static_cast<int>(at-list);};
    d.fault=static_cast<ReaderFault>(position("01235QRSTUV`",12,d.reply[3]));
    d.answer=static_cast<ReaderAnswer>(position("02345",5,d.reply[4]));
}

// One request and its answer: packet, "acknowledged", "go ahead", answer. Every step has its own patience, and up to five further tries.
void update_exchange(ReaderUnit& d,const ReaderPacket* types,ReaderLine& line){
    constexpr int kNoAcknowledge=1500,kNoStart=2400,kSilence=200,kAskBusyAgain=200;
    const auto give_up=[&]{d.exchange=Exchange::Error;d.failed_job=d.job;d.status=ReaderStatus::Error;line.reopen();};      // 0C1480E0
    const auto go_ahead=[&]{send(d.port,kEnquiry);d.exchange=Exchange::WaitStart;d.time=0;};
    const auto ask_again=[&]{if(++d.answer_tries>kTries)give_up();else go_ahead();};
    const auto silence=[&]{d.time+=kUpdate;if(d.time>kSilence)ask_again();};
    // Two clocks: one limits the reader while it is ready to listen, the other while it is not. Whichever runs out starts from zero again.
    const auto waited=[&](bool clock,std::int32_t& own,int limit){
        (clock?own:d.time)+=kUpdate;
        return [&,limit]{if(own>limit){own=0;return true;}if(d.time>d.patience){d.time=0;return true;}return false;};
    };
    switch(d.exchange){
    case Exchange::Idle:break;
    case Exchange::WaitAck:{
        const int byte=next_byte(d.port);
        const auto too_long=waited(line.ready_to_receive(),d.ready_time,kNoAcknowledge);
        if(byte==kAcknowledge){d.send_tries=0;d.ready_time=0;go_ahead();break;}
        if(byte!=kRefused&&!too_long())break;
        if(++d.send_tries>kTries){give_up();break;}
        throw_away_input(d.port);
        send_packet(d,types,d.last_packet,d.last_data,d.last_extra);            // 0C148AE0
        break;
    }
    case Exchange::WaitStart:{
        const int byte=next_byte(d.port);
        const auto too_long=waited(!line.ready_to_receive(),d.not_ready_time,kNoStart);        // the other way round than above
        if(byte==kStart){
            d.exchange=Exchange::Length;d.reply_bytes=0;d.not_ready_time=d.time=d.answer_tries=0;
            std::fill_n(d.reply,sizeof d.reply,std::uint8_t{0});
        }else if(byte==kRefused||too_long()){if(++d.answer_tries>kTries)give_up();else send(d.port,kEnquiry);}
        break;
    }
    case Exchange::Length:{
        const int byte=next_byte(d.port);
        if(byte==kNothing){silence();break;}
        d.time=0;d.reply[d.reply_bytes++]=static_cast<std::uint8_t>(byte);
        d.reply_length=byte;d.reply_missing=byte-1;d.exchange=Exchange::Data;   // a length of 0 is not caught: everything that follows would be stored
        break;
    }
    case Exchange::Data:
        while(d.reply_missing){
            const int byte=next_byte(d.port);
            if(byte==kNothing){silence();if(d.exchange==Exchange::Error)d.time=0;break;}
            d.time=0;d.answer_tries=0;d.reply[d.reply_bytes++]=static_cast<std::uint8_t>(byte);--d.reply_missing;
        }
        if(!d.reply_missing)d.exchange=Exchange::Check;
        break;
    case Exchange::Check:{
        const int byte=next_byte(d.port);
        if(byte==kNothing){silence();break;}
        d.time=0;
        if(byte!=packet_check(d.reply,d.reply_bytes)){ask_again();break;}
        take_status(d);d.answer_tries=0;
        // "Busy" and "waiting for a card" are not the end of a job: the same question is asked again five times a second until it is.
        d.exchange=d.reply[4]=='3'||d.reply[4]=='4'?Exchange::Busy:Exchange::Idle;
        break;
    }
    case Exchange::Busy:if(d.time>=kAskBusyAgain)go_ahead();d.time+=kUpdate;break;
    case Exchange::Error:d.answer_tries=0;break;
    }
}

// ---- Jobs -------------------------------------------------------------------------------------------------------------------------------

namespace {
bool card_in(const ReaderUnit& d){return d.place==CardPlace::Inside||d.place==CardPlace::Other;}
bool fine(const ReaderUnit& d){return d.fault==ReaderFault::Ok&&d.answer==ReaderAnswer::Ok;}
void job_failed(ReaderUnit& d){d.exchange=Exchange::Error;d.failed_job=d.job;d.status=ReaderStatus::Error;}         // 0C148120

struct Working {
    ReaderUnit& d;const ReaderPacket* types;std::uint8_t* stripe;
    bool answered()const{return d.exchange==Exchange::Idle;}
    bool lost()const{return d.exchange==Exchange::Error;}
    void ask(PacketType type,const std::uint8_t* data=nullptr,int extra=0){send_packet(d,types,type,data,extra);++d.step;}

    // Most jobs: one packet, then wait. Step 2 comes an update later. Whoever wants to know whether it worked looks at the results.
    bool plain(PacketType type,const std::uint8_t* data=nullptr,int extra=0){
        if(d.step==0)ask(type,data,extra);
        else if(d.step==1){if(answered())d.step=2;else return lost();}
        else return d.step==2;
        return false;
    }
    // These notice an error themselves. good: the card is where it should be.
    bool careful(PacketType type,const std::uint8_t* data,bool good){
        if(d.step!=1||!answered())return plain(type,data);
        if(fine(d)&&good)++d.step;else job_failed(d);
        return false;
    }

    // Switching on: wait two seconds, open the shutter and let the reader return a card that was left inside.
    bool initialize(){
        constexpr int kTwoSeconds=2000;
        enum Step {kWait,kLook,kOpen,kOpened,kReset,kResetAnswer,kCancelIt,kCancelled,kLookAgain,kAskPlace,kPlace,kReady};
        const std::uint8_t one='1',zero='0';
        const auto go=[&](int step){d.step=step;};
        switch(d.step){
        case kWait:
            throw_away_input(d.port);d.time+=kUpdate;
            if(d.time>kTwoSeconds)go(d.return_card_first?kLook:kReset);
            break;
        case kLook:if(answered())ask(PacketType::Status);break;
        case kOpen:
            if(!answered())break;
            if(d.shutter==Shutter::Open)go(kReset);else ask(PacketType::Shutter,&one);
            d.shutter_opened=1;d.shutter_closed=0;break;
        case kOpened:if(answered())go(kReset);break;
        case kReset:ask(PacketType::Initialize,d.return_card_first?&one:&zero);break;
        case kResetAnswer:
            if(lost())go(kCancelIt);
            else if(answered()){if(!fine(d)){job_failed(d);return true;}go(d.return_card_first?kLookAgain:kReady);}
            break;
        case kCancelIt:ask(PacketType::Cancel);break;
        case kCancelled:if(answered())go(kWait);else return lost();break;       // and all over again
        case kLookAgain:if(answered())go(kAskPlace);else return lost();break;
        case kAskPlace:d.status=ReaderStatus::WaitEject;ask(PacketType::Status);break;     // PLEASE GET CARD
        case kPlace:
            if(!answered())return lost();
            if(fine(d)&&d.place==CardPlace::None){d.card_inside=0;go(kReady);}else go(kAskPlace);
            break;
        default:return true;
        }
        return false;
    }
    // Three tries, and then it is taken as done, whatever the reader says.
    bool cancel(){
        if(d.step==0){throw_away_input(d.port);ask(PacketType::Cancel);}
        else if(d.step==1){if(answered())d.step=2;else if(lost())d.step=++d.cancel_tries>2?2:0;}
        else{d.step=0;return true;}
        return false;
    }
    bool load(){                        // a new card from the box
        const std::uint8_t one='1';
        const bool waiting=d.step==1&&answered();
        const bool done=careful(PacketType::NewCard,&one,card_in(d));
        if(waiting&&d.answer==ReaderAnswer::NoCardInBox)d.box_empty=1;
        if(done&&d.step==2)d.card_inside=1;
        return done;
    }
    bool read(){                        // or, with nowhere to put the data, only take the card in
        const std::uint8_t how[3]={std::uint8_t(d.read_to?'0':'2'),'1','6'};    // (?) 1: all eight bits of a byte, 6: all three tracks
        const bool done=careful(PacketType::Read,how,card_in(d));
        if(done&&d.step==2){d.card_inside=1;if(d.read_to)std::copy_n(d.reply+5,207,stripe);}
        return done;
    }
    bool write(){
        const bool done=careful(PacketType::Write,d.write_data,card_in(d));
        if(done&&d.step==2)d.card_inside=1;
        return done;
    }
    bool eject(){                       // done only when the card is out of the slot
        switch(d.step){
        case 0:case 1:return careful(PacketType::Eject,nullptr,true);
        case 2:d.status=ReaderStatus::WaitEject;ask(PacketType::Status);break;
        case 3:if(answered())d.step+=fine(d)&&d.place==CardPlace::None?1:-1;else return lost();break;
        case 4:d.card_inside=0;return true;
        }
        return false;
    }
    bool move_shutter(){
        const std::uint8_t how=static_cast<std::uint8_t>('0'+d.shutter_wanted);
        if(d.step==1&&lost())return false;                  // never ends by itself. forget_fault() gets out of it
        const bool done=careful(PacketType::Shutter,&how,true);
        if(done){d.shutter_opened=d.shutter_wanted==1;d.shutter_closed=!d.shutter_opened;}
        return done;
    }
    bool clean(){
        const bool done=plain(PacketType::Clean);
        if(done&&d.step==2)d.card_inside=0;
        return done;
    }
    bool run(){
        const std::uint8_t tries=static_cast<std::uint8_t>('1'+d.retries),print_settings[6]={'3','1','0','0','0','0'};      // (?) what they set
        switch(d.job){
        case ReaderJob::Init:return initialize();
        case ReaderJob::Load:return load();
        case ReaderJob::Read:return read();
        case ReaderJob::Write:return write();
        case ReaderJob::Eject:return eject();
        case ReaderJob::Cancel:return cancel();
        case ReaderJob::Cleaning:return clean();
        case ReaderJob::Sensor:return plain(PacketType::Status);
        case ReaderJob::Print:return plain(PacketType::Print,d.print_data,d.print_bytes);
        case ReaderJob::Letter:return plain(PacketType::Letter,d.letter);
        case ReaderJob::Shut:return move_shutter();
        case ReaderJob::SetRetry:return plain(PacketType::Retries,&tries);                 // 0C149EE0 would ask for this, but nothing calls it
        case ReaderJob::SetPrint:return plain(PacketType::PrintSettings,print_settings);
        default:return false;
        }
    }
};
}   // namespace

// Whatever the reader was doing is cancelled before a new job begins. A fault stays until somebody has taken notice of it.
void request(ReaderUnit& d,ReaderJob job){
    d.job=job;d.step=0;d.cancel_tries=0;
    if(job!=ReaderJob::Idle){d.status=ReaderStatus::Busy;d.cancel_first=1;}
    else if(d.status!=ReaderStatus::Error)d.status=ReaderStatus::Idle;
}

void update_reader(ReaderUnit& d,const ReaderPacket* types,ReaderLine& line,std::uint8_t* stripe){
    update_exchange(d,types,line);
    Working now{d,types,stripe};
    if(d.cancel_first){if(now.cancel())d.cancel_first=0;}
    else if(now.run())request(d,ReaderJob::Idle);
}

void start_unit(ReaderUnit& d,bool return_card_first){
    d.started=0;d.ready_time=d.not_ready_time=d.time=d.unknown_2120=0;d.unknown_2136=5;
    d.send_tries=d.answer_tries=d.last_extra=0;d.last_packet=PacketType::Initialize;
    d.exchange=Exchange::Idle;d.place=CardPlace::None;d.fault=ReaderFault::Ok;d.answer=ReaderAnswer::Ok;
    d.read_to=0;d.card_inside=0;d.box_empty=0;
    d.return_card_first=return_card_first;d.shutter_wanted=0;d.retries=5;
    request(d,ReaderJob::Init);
}

void cancel(ReaderUnit& d){request(d,ReaderJob::Cancel);d.cancel_first=0;}
void read_stripe(ReaderUnit& d,std::uint32_t to){d.read_to=to;request(d,ReaderJob::Read);}
void write_stripe(ReaderUnit& d,const std::uint8_t (&stripe)[207]){
    d.write_data[0]='0';d.write_data[1]='1';d.write_data[2]='6';                // the same three letters as for reading
    std::copy_n(stripe,207,d.write_data+3);
    request(d,ReaderJob::Write);
}
void print_text(ReaderUnit& d,const char* text,int bytes,bool flag,int line){   // the length is not checked; there is room for 248
    d.print_bytes=bytes;
    d.print_data[0]=flag?'0':'1';d.print_data[1]='0';d.print_data[2]=static_cast<std::uint8_t>(line);
    std::copy_n(text,bytes,d.print_data+3);
    request(d,ReaderJob::Print);
}
void load_letter(ReaderUnit& d,const std::uint8_t (&dots)[72],int number){
    d.letter[0]=static_cast<std::uint8_t>(number);std::copy_n(dots,72,d.letter+1);
    request(d,ReaderJob::Letter);
}
void move_shutter(ReaderUnit& d,bool open){request(d,ReaderJob::Shut);d.shutter_wanted=open;}
void believe_shutter(ReaderUnit& d){
    if(d.shutter!=Shutter::Closed&&d.shutter!=Shutter::Open)return;
    d.shutter_opened=d.shutter==Shutter::Open;d.shutter_closed=!d.shutter_opened;
}
void forget_fault(ReaderUnit& d){
    d.exchange=Exchange::Idle;d.job=ReaderJob::Idle;d.cancel_first=0;d.status=ReaderStatus::Idle;
    d.fault=ReaderFault::Ok;d.answer=ReaderAnswer::Ok;
    throw_away_input(d.port);
}

// ---- What the card desk asks for -----------------------------------------------------------------------------------------------------------

bool reader_empty(const ReaderUnit& d){return fine(d)&&d.place==CardPlace::None;}
bool card_ready(const ReaderUnit& d){return fine(d)&&card_in(d);}

// The shutter is only moved if where it is agrees with where it was put last. Otherwise somebody has forced it, and that is an error.
bool ask_open_shutter(ReaderUnit& d,std::uint32_t& error){
    if(d.shutter_closed&&(d.shutter==Shutter::Closed||d.shutter==Shutter::Moving)){move_shutter(d,true);return true;}
    if(d.shutter_opened&&d.shutter==Shutter::Open)return true;
    error=kShutterOpen;return false;
}
bool ask_close_shutter(ReaderUnit& d,std::uint32_t& error){
    if(d.shutter_opened&&(d.shutter==Shutter::Open||d.shutter==Shutter::Moving)){move_shutter(d,false);return true;}
    if(d.shutter_closed&&d.shutter==Shutter::Closed)return true;
    error=kShutterOpen;return false;
}
bool ask_take_in(ReaderUnit& d,std::uint32_t& error){
    if(card_in(d)){error=kNoCard;return false;}             // there is one already; the message says "card jam"
    read_stripe(d,0);return true;
}
bool ask_new_card(ReaderUnit& d,std::uint32_t& error){
    if(d.box_empty==1){error=kWrongCard;return false;}      // an empty box is reported as "this card cannot be used"
    if(d.place!=CardPlace::None){error=kNoCard;return false;}
    request(d,ReaderJob::Load);return true;
}
bool ask_eject(ReaderUnit& d){
    if(reader_empty(d))return false;
    request(d,ReaderJob::Eject);return true;
}
}   // namespace idas3
