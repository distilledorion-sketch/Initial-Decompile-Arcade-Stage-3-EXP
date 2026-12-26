// needs: hardware/card_reader.cpp
// Compares the serial protocol of the card reader and its jobs with hardware/card_reader.cpp. The other end of the line is a made-up reader that
// answers, hesitates, makes mistakes and falls silent.
//   hardware_card_reader_test <idas3_main_0C020000.bin> [cases] [seed]
#include "calls.h"
#include "compare.h"
#include "../hardware/card_reader.h"
#include <deque>
using namespace verify;
using namespace idas3;
namespace {
constexpr u32 kUnit=0x0c2f9b94,kStripe=0x0c40180c,kError=0x0c2fae7c,kTypes=0x0c26d810,kText=0x0d010000,kReady=0x0c14a6c0,kReopen=0x0c14a200;
struct Line final:ReaderLine{
    CallLog& calls;bool ready=true;explicit Line(CallLog& c):calls(c){}
    bool ready_to_receive()override{calls.made(kReady,kUnit);return ready;}
    void reopen()override{calls.made(kReopen,kUnit);}
};
// The machine at the other end. It works on the queues in memory, between two updates.
struct Machine{
    Harness& t;SerialPort& port;std::deque<u8> heard,saying;int opcode=0,mood=0;
    void listen(){
        while(port.out_waiting){heard.push_back(port.out[(port.out_next-port.out_waiting)%1024]);--port.out_waiting;}
        while(!heard.empty()){
            if(heard[0]==5){heard.pop_front();if(!t.chance(mood))answer();continue;}
            if(heard[0]!=2){heard.pop_front();continue;}
            if(heard.size()<2||heard.size()<std::size_t(heard[1])+2)break;
            opcode=heard[2];heard.erase(heard.begin(),heard.begin()+heard[1]+2);
            if(!t.chance(mood))saying.push_back(t.chance(mood)?21:t.chance(mood)?u8(t.integer(0,255)):6);
        }
    }
    void answer(){
        std::vector<u8> a;const int data=opcode==0x33?207:t.pick({0,0,0,1,3});a.push_back(u8(6+data));a.push_back(u8(opcode));
        const int place=t.pick({0,0,1,24,24,24,2,t.integer(0,31)});a.push_back(u8(place|t.integer(0,1)<<5|t.integer(0,3)<<6));
        const char* faults="01235QRSTUV`x\xff";a.push_back(t.chance(80)?'0':u8(faults[t.integer(0,13)]));const char* answers="023459";a.push_back(t.chance(75)?'0':u8(answers[t.integer(0,5)]));
        for(int i=0;i<data;++i)a.push_back(u8(t.rng()));a.push_back(3);u8 sum=0;for(u8 b:a)sum^=b;if(t.chance(mood))a[u32(t.integer(1,int(a.size())-1))]^=u8(1<<t.integer(0,7));
        if(t.chance(mood))a.resize(u32(t.integer(1,int(a.size()))));else a.push_back(sum);
        if(t.chance(mood))saying.push_back(21);
        saying.push_back(2);for(u8 b:a)saying.push_back(b);
    }
    void talk(){
        for(int n=t.pick({0,1,1,2,16,64,300});n>0&&!saying.empty()&&port.in_waiting<1000;--n){port.in[port.in_next]=saying.front();port.in_next=(port.in_next+1)%1024;++port.in_waiting;saying.pop_front();}
    }
};
}
int main(int argc,char** argv){
    if(argc<2){std::puts("usage: hardware_card_reader_test <idas3_main_0C020000.bin> [cases] [seed]");return 2;}
    use_sh4_float_mode();static Harness t;Memory& m=t.m;if(!m.load_image(argv[1])){std::puts("cannot read the program image");return 2;}
    const u64 cases=argc>2?std::strtoull(argv[2],nullptr,10):20000;t.rng.seed(argc>3?u32(std::strtoul(argv[3],nullptr,10)):1);
    t.regions={{kUnit,sizeof(ReaderUnit),"reader"},{kStripe,208,"stripe"},{kError,4,"error"}};t.prepare();
    CallLog calls{t.cpu};calls.replace({kReady,kReopen},1);Line line(calls);
    auto& d=overlay<ReaderUnit>(m,kUnit);auto& types=overlay<ReaderPacket[13]>(m,kTypes);auto& stripe=overlay<u8[207]>(m,kStripe);auto& error=overlay<u32>(m,kError);
    const auto noise=[&](u32 at,u32 bytes){for(u32 i=0;i<bytes;++i)m.w8(at+i,u8(t.rng()));};
    Machine machine{t,d.port,{},{}};int job=0,number=0,length=0;bool flag=false;const auto run=[&](u32 address){return t.cpu.call(address,kStack);};
    struct Request{const char* name;u32 address;int arguments;std::function<u32()> readable;};      // arguments: how many besides the reader itself; -1: none at all
    const std::vector<Request> requests={
        {"load",0x0c1492e0,0,[&]{request(d,ReaderJob::Load);return 1u;}},{"eject",0x0c149480,0,[&]{request(d,ReaderJob::Eject);return 1u;}},{"clean",0x0c149940,0,[&]{request(d,ReaderJob::Cleaning);return 1u;}},
        {"look",0x0c149a00,0,[&]{request(d,ReaderJob::Sensor);return 1u;}},{"set print",0x0c149e20,0,[&]{request(d,ReaderJob::SetPrint);return 1u;}},{"cancel",0x0c149860,0,[&]{cancel(d);return 0u;}},
        {"read",0x0c149600,1,[&]{read_stripe(d,flag?kStripe:0);return 1u;}},{"write",0x0c149740,2,[&]{write_stripe(d,overlay<u8[207]>(m,kText));return 1u;}},
        {"print",0x0c149ac0,3,[&]{print_text(d,&overlay<char>(m,kText),length,flag,number);return 1u;}},{"letter",0x0c149bc0,4,[&]{load_letter(d,overlay<u8[72]>(m,kText),number);return 1u;}},
        {"open",0x0c149ce0,0,[&]{move_shutter(d,true);return 0u;}},{"close",0x0c149d20,0,[&]{move_shutter(d,false);return 0u;}},{"believe",0x0c1481a0,0,[&]{believe_shutter(d);return 0u;}},
        {"forget",0x0c148160,0,[&]{forget_fault(d);return 0u;}},{"any job",0x0c148820,5,[&]{request(d,ReaderJob(job));return 0u;}},{"start",0x0c147f40,6,[&]{start_unit(d,flag);return 0u;}},
        {"empty?",0x0c0b09c0,-1,[&]{return u32(reader_empty(d));}},{"ready?",0x0c0b0a20,-1,[&]{return u32(card_ready(d));}},{"ask open",0x0c0af9a0,-1,[&]{return u32(ask_open_shutter(d,error));}},
        {"ask close",0x0c0afa20,-1,[&]{return u32(ask_close_shutter(d,error));}},{"ask take in",0x0c0afaa0,-1,[&]{return u32(ask_take_in(d,error));}},{"ask new",0x0c0af900,-1,[&]{return u32(ask_new_card(d,error));}},
        {"ask eject",0x0c0af960,-1,[&]{return u32(ask_eject(d));}}};
    const auto ask=[&](std::size_t which,u64 i){
        const Request& q=requests[which];flag=t.chance(50);number=t.integer(0,255);length=t.pick({0,1,80,248,t.integer(0,248)});job=t.integer(0,14);m.w32(kStack,flag);
        const bool ok=t.compare(q.name,i,[&]{
            auto& r=t.cpu.r;r[4]=kUnit;
            switch(q.arguments){case 1:r[5]=flag?kStripe:0;break;case 2:r[5]=kText;break;case 3:r[5]=kText;r[6]=u32(length);r[7]=u32(number);break;case 4:r[5]=kText;r[6]=u32(number);break;case 5:r[5]=u32(job);break;case 6:r[5]=flag;break;}
            const u32 result=run(q.address);return which<10&&which!=5?result:q.arguments<0?u32(result!=0):0u;},q.readable);
        return ok&&calls.same(q.name,i);
    };
    const auto update=[&](u64 i){line.ready=t.chance(machine.mood==0?100:70);calls.returns(kReady,line.ready);
        return t.compare("update",i,[&]{t.cpu.r[4]=kUnit;run(0x0c148860);return 0u;},[&]{update_reader(d,types,line,stripe);return 0u;})&&calls.same("update",i);};
    const auto start=std::chrono::steady_clock::now();u64 finished=0,failed=0;noise(kUnit,sizeof(ReaderUnit));
    try{for(u64 i=0;i<cases;++i){
        if(i%4==0){     // any state at all
            static std::vector<u8> kept(sizeof(ReaderUnit));std::memcpy(kept.data(),&d,kept.size());
            noise(kUnit+0x10,0x840);d.port.out_next=t.rng()%1024;d.port.in_next=t.rng()%1024;d.port.out_waiting=u32(t.pick({0,0,3,900,1010,1020,1023,1024}));d.port.in_waiting=u32(t.pick({0,1,2,40,1024}));d.port.errors&=7;
            d.exchange=Exchange(t.pick({0,0,0,1,2,3,4,5,6,7,8}));d.status=ReaderStatus(t.integer(0,3));d.job=ReaderJob(t.integer(0,15));d.step=t.integer(0,t.chance(80)?4:13);d.cancel_first=t.chance(15);d.return_card_first=t.chance(50);
            for(auto* clock:{&d.ready_time,&d.not_ready_time,&d.time})*clock=t.pick({0,180,184,185,190,199,200,1483,1484,1485,2383,2384,2385,1983,1984,1985,t.integer(0,3000)});d.patience=t.pick({100,1483,2000,6000});d.unknown_2136=5;
            for(auto* tries:{&d.send_tries,&d.answer_tries,&d.cancel_tries})*tries=t.integer(0,6);d.last_packet=PacketType(t.integer(0,12));d.last_extra=t.pick({0,0,77});
            noise(kUnit+0xc70,0x400);d.reply_bytes=t.integer(0,255);d.reply_missing=t.pick({0,1,2,t.integer(0,200)});d.reply[4]=u8("0234509"[t.integer(0,6)]);if(t.chance(50))d.reply[3]=u8("01235QRSTUV`"[t.integer(0,11)]);
            if(t.chance(60)&&d.port.in_waiting){const u32 next=(d.port.in_next-d.port.in_waiting)%1024;d.port.in[next]=t.chance(50)?u8(t.pick({2,6,21,5})):packet_check(d.reply,d.reply_bytes);}
            d.place=CardPlace(t.integer(0,4));d.fault=t.chance(70)?ReaderFault::Ok:ReaderFault(t.integer(0,12));d.answer=t.chance(70)?ReaderAnswer::Ok:ReaderAnswer(t.integer(0,5));d.shutter=Shutter(t.integer(0,3));
            d.box_empty=u8(t.pick({0,1,2}));d.shutter_opened=t.chance(50);d.shutter_closed=t.chance(50);d.shutter_wanted=t.integer(0,1);d.read_to=t.chance(50)?kStripe:0;d.print_bytes=t.integer(0,248);d.retries=t.integer(0,9);
            if(t.chance(3)){d.job=ReaderJob::Load;d.step=1;d.exchange=Exchange::Idle;d.answer=ReaderAnswer::NoCardInBox;d.cancel_first=0;}
            noise(kText,256);if(!(t.chance(70)?update(i):ask(u32(t.integer(0,int(requests.size())-1)),i)))return 1;
            std::memcpy(&d,kept.data(),kept.size());
        }
        // a long conversation
        if(i%20000==0){noise(kText,256);d.port.out_waiting=d.port.in_waiting=d.port.out_next=d.port.in_next=0;machine.heard.clear();machine.saying.clear();if(!ask(15,i))return 1;}
        if(d.status==ReaderStatus::Error&&d.job==ReaderJob::Idle){++failed;machine.saying.clear();if(!ask(13,i))return 1;}
        else if(d.status==ReaderStatus::Error&&d.job==ReaderJob::Shut&&t.chance(20)){if(!ask(13,i))return 1;}
        else if(d.status==ReaderStatus::Idle&&t.chance(60)){++finished;machine.mood=t.pick({0,0,0,3,10,40});if(!ask(u32(t.integer(0,int(requests.size())-1)),i))return 1;}
        machine.listen();machine.talk();if(!update(i))return 1;
        if(t.chance(2)){noise(kText,256);machine.mood=t.pick({0,0,3,10,40,100});}
    }}catch(const Fault& f){std::printf("original code stopped at %08X: %s\n",t.cpu.where,f.what());return 1;}
    char summary[120];std::snprintf(summary,sizeof summary,"%llu updates, %llu jobs begun, %llu given up",(unsigned long long)cases,(unsigned long long)finished,(unsigned long long)failed);t.report(0x0c147f40,0x0c14a700,summary,start);
}
