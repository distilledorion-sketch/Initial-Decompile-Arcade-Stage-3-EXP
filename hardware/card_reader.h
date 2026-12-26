// The magnetic card reader: how the program talks to it over a serial line. What the game does with cards is in cards/session.h.
//
// The reader is a machine of its own: it moves the card, reads and writes the stripe and prints on the front. The program sends it one request
// at a time, asks until the answer is ready, and carries on with the game meanwhile. Everything here is called once per update.
//
// The names of jobs, states and results are Sega's. They come from a page of diagnostics that is still in the program (0C148C60).
#pragma once
#include "../cards/session.h"

namespace idas3 {

// ---- The line ---------------------------------------------------------------------------------------------------------------------------
// A timer interrupt moves the bytes between these two queues and the serial port (0C149F40), so nothing here waits for the hardware.
enum SerialError : std::uint32_t {kLineError=1,kInFull=2,kOutFull=4};
struct SerialPort {                     // 2,096 bytes
    std::uint8_t open,unknown_1[3];
    struct{std::uint8_t data_bits,stop_bits,parity,odd;std::int32_t baud;std::uint8_t flow_control,by_timer,unknown_10[2];} settings;       // 4
    std::uint8_t out[1024],in[1024];    // 16
    std::uint32_t out_next,in_next,out_waiting,in_waiting;                      // 2064  next: where the next byte is stored
    std::uint32_t in_group,out_group;   // 2080  bytes the port takes at a time
    std::uint32_t errors;               // 2088
    std::uint8_t out_busy,in_busy,unknown_2094[2];                              // 2092  keep the timer interrupt off the queue
};
static_assert(sizeof(SerialPort)==2096);
struct ReaderLine {
    virtual bool ready_to_receive()=0;  // 0C14A6C0  a wire from the reader ("cts")
    virtual void reopen()=0;            // 0C14A200  sets the port up again and empties the queues
protected:
    ~ReaderLine()=default;
};
int next_byte(SerialPort& p);                               // 0C14A660  -1: nothing there
void send(SerialPort& p,int byte);                          // 0C14A4C0
void send(SerialPort& p,const std::uint8_t* data,std::uint32_t bytes);      // 0C14A520
void throw_away_input(SerialPort& p);                       // 0C1480A0

// ---- Packets ----------------------------------------------------------------------------------------------------------------------------
// Sixteen bytes per type, from a table of the original (0C26D810). The README lists what they are for.
struct ReaderPacket {std::uint8_t opcode,unknown_1[3];std::int32_t bytes,patience,patience_more;};         // patience in milliseconds; the last is always 0
enum class PacketType : std::int32_t {Initialize=0,Status,Read,Cancel,Write,PrintSettings,Letter,Print,Eject,Clean,NewCard,Retries,Shutter};

enum class ReaderStatus : std::int32_t {Idle=0,Busy=1,WaitEject=2,Error=3};                    // "STATUS"
enum class ReaderJob : std::int32_t {Init=0,Idle,Load,Read,Write,Eject,Cancel,Cleaning,Sensor,Print,Letter,Shut,SetRetry,SetPrint,Stop};        // "EXE STATE"
enum class Exchange : std::int32_t {Idle=0,WaitAck,WaitStart,Length,Data,Check,Busy,Error};    // "CMD STATE"  WAIT_ACK, WAIT_STX, RECEIVE_LEN, RECEIVE_DATA, CHECK_BCC
enum class ReaderAnswer : std::int32_t {Ok=0,Disable,Busy,CardWait,NoCardInBox,Unknown};       // "RESULT3". RESULT1 is CardPlace, RESULT2 is ReaderFault

struct ReaderUnit {                     // 4,808 bytes at 0C2F9B94
    SerialPort port;
    std::uint8_t started,return_card_first,unknown_2098[2];                     // 2096
    ReaderStatus status;                // 2100
    std::int32_t ready_time,not_ready_time,time,patience,unknown_2120;          // 2104  milliseconds, as counted by adding 16 per update
    ReaderJob job,failed_job;           // 2124
    std::int32_t step,unknown_2136;     // 2132
    std::int32_t send_tries,answer_tries,cancel_tries;                          // 2140
    PacketType last_packet;             // 2152
    std::uint8_t last_data[1024];       //       and what was in it, to send it again
    std::int32_t last_extra;            // 3180
    std::uint8_t reply[1024];           // 3184  length, opcode, three results, data, end mark
    std::int32_t reply_bytes,reply_length,reply_missing;                        // 4208
    std::uint8_t write_data[210];       // 4220  three letters and the stripe
    std::uint8_t letter[73];            // 4430  a number and a picture of 24 x 24 dots
    std::uint8_t card_inside;           // 4503
    Exchange exchange;                  // 4504
    std::uint8_t cancel_first,place_byte,unknown_4510[2];                       // 4508
    CardPlace place;                    // 4512
    ReaderFault fault;                  // 4516
    ReaderAnswer answer;                // 4520
    Shutter shutter;                    // 4524
    std::int32_t cards_in_box;          // 4528  "STOCKER": 0 NO, 1 OK
    std::uint32_t read_to;              // 4532  where the stripe goes; 0: only take the card in
    std::uint8_t box_empty,print_data[251];                                     // 4536
    std::int32_t print_bytes,unknown_4792;                                      // 4788
    std::int32_t shutter_wanted;        // 4796  1 open, 0 closed
    std::uint8_t shutter_opened,shutter_closed,unknown_4802[2];                 // 4800
    std::int32_t retries;               // 4804
};
static_assert(sizeof(ReaderUnit)==4808&&offsetof(ReaderUnit,status)==0x834&&offsetof(ReaderUnit,job)==0x84c&&offsetof(ReaderUnit,last_packet)==0x868&&offsetof(ReaderUnit,reply)==0xc70&&
    offsetof(ReaderUnit,write_data)==0x107c&&offsetof(ReaderUnit,letter)==0x114e&&offsetof(ReaderUnit,exchange)==0x1198&&offsetof(ReaderUnit,read_to)==0x11b4&&
    offsetof(ReaderUnit,print_bytes)==0x12b4&&offsetof(ReaderUnit,shutter_opened)==0x12c0);

std::uint8_t packet_check(const std::uint8_t* data,int bytes);                      // 0C1481E0
void send_packet(ReaderUnit& d,const ReaderPacket* types,PacketType type,const std::uint8_t* data=nullptr,int extra=0);        // 0C148B40
void update_exchange(ReaderUnit& d,const ReaderPacket* types,ReaderLine& line); // 0C148340  sends again, collects and checks the answer
void take_status(ReaderUnit& d);                                                // 0C148220, 0C1482A0, 0C1482E0  the three results in an answer

// ---- Jobs -------------------------------------------------------------------------------------------------------------------------------
void request(ReaderUnit& d,ReaderJob job);                                      // 0C148820
void update_reader(ReaderUnit& d,const ReaderPacket* types,ReaderLine& line,std::uint8_t* stripe);                      // 0C148860  stripe: where read_to points
void start_unit(ReaderUnit& d,bool return_card_first);                          // 0C147F40
void cancel(ReaderUnit& d);                                                     // 0C149860
void read_stripe(ReaderUnit& d,std::uint32_t to);                               // 0C149600
void write_stripe(ReaderUnit& d,const std::uint8_t (&stripe)[207]);             // 0C149740
void print_text(ReaderUnit& d,const char* text,int bytes,bool flag,int line);   // 0C149AC0  all five callers (0C0AFFE0 to 0C0B0900) give flag 1 and line 0. In the original the flag comes fifth, on the stack
void load_letter(ReaderUnit& d,const std::uint8_t (&dots)[72],int number);      // 0C149BC0
void move_shutter(ReaderUnit& d,bool open);                                     // 0C149CE0, 0C149D20
void believe_shutter(ReaderUnit& d);                                            // 0C1481A0
void forget_fault(ReaderUnit& d);                                               // 0C148160
// Load 0C1492E0, Eject 0C149480, Cleaning 0C149940, Sensor 0C149A00 and SetPrint 0C149E20 only call request().

// ---- What the card desk asks for -----------------------------------------------------------------------------------------------------------
// The checks before a job. `error` collects CardDesk::error, which ends in a message on the screen.
bool reader_empty(const ReaderUnit& d);                                         // 0C0B09C0
bool card_ready(const ReaderUnit& d);                                           // 0C0B0A20
bool ask_open_shutter(ReaderUnit& d,std::uint32_t& error);                      // 0C0AF9A0
bool ask_close_shutter(ReaderUnit& d,std::uint32_t& error);                     // 0C0AFA20
bool ask_take_in(ReaderUnit& d,std::uint32_t& error);                           // 0C0AFAA0
bool ask_new_card(ReaderUnit& d,std::uint32_t& error);                          // 0C0AF900
bool ask_eject(ReaderUnit& d);                                                  // 0C0AF960
}   // namespace idas3
