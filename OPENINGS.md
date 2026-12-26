# What happens when a part of the game opens and closes

Everything that takes its turn in the game, from the Sega logo to the last page of a race, is an object with four methods: take apart, open, step, close (at Sega: `Init`, `Exec`, `Exit`, see [SEGA_NAMES.md](SEGA_NAMES.md)). The *steps* are where the decisions are; they are written out in
the folders. Opening and closing is long and dull: load these files, make these objects, set these fields. So it was **measured** like [OBJECTS.md](OBJECTS.md): a small program (not included) lets the original open and close
153 of them and writes down what it does. 138 openings and 151 closings ran to the end.

How to read it: one line for each call the method makes itself, in order, with the address of the routine at the end. `this[36]` is the field at offset 36 of the object, `new` and `delete` make and release objects;
`->` is the result, if it is used. An indented line is a file that was read. Class names, file names and routine names with `::` are Sega's, the other names are ours. Offsets are the same as in OBJECTS.md.

**This is one way through each method**: with the program as it is right after switching on, no card, no cabinet, no loaded files, everything zero. Where a method decides something (which course, which car, day or
night) you see only one side. Loading, drawing and hardware are cut out. Arguments are what the method put in the registers just before the call, so now and then there is one too many.


### AAdvertise

**Opens** `0C02C840`

```
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text(0C23B5F0)                                                                             0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text(0C23B608)                                                                             0C055D60
network_mode() -> 1                                                                              0C160160
settings()                                                                                       0C05A300
wait_local_pair(0)                                                                               0C161B00
network_mode() -> 1                                                                              0C160160
memset(106, 0, 6)                                                                                0C226924
memset(116, 0, 52)                                                                               0C226924
memset(196, 0, 168)                                                                              0C226924
memset(364, 0, 168)                                                                              0C226924
network_mode() -> 1                                                                              0C160160
card_reader_enabled()                                                                            0C0B0AE0
gas_stand_set_no_card(this[360])                                                                 0C0D0420
debug_text(0C23B63C)                                                                             0C055D60
advertise_sequence_transition(this, 0)                                                           0C02DF60
program variables: 0C2F4B70 = 64 bytes, 0C2F4BC4 = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0
```

**Closes** `0C02D7A0`, see [attract/README.md](attract/README.md)

```
close_all(this)                                                                                  0C075A60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text(0C23B608)                                                                             0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text(0C23B5F0)                                                                             0C055D60
program variables: 0C2EF22C = 0, 0C2F4B44 = 1
```

### AAdvRanking

**Opens** `0C02EA60`, see [time_attack/ranking_screens.h](time_attack/ranking_screens.h) (measured up to the point where it needs something real)

```
free_bytes(0C2EEF5C)                                                                             0C020460
free_bytes(0C2EEF48)                                                                             0C020460
debug_text(0C23BBBC)                                                                             0C055D60
file_queue_instance()                                                                            0C04DCE0
d3yRanking = new d3yRanking()                                                                    0C1BD080
program variables: 0C2EF2A8 = d3yRanking[8], 0C2F4B44 = 1, 0C37C778 = 8814B759
```

**Closes** `0C02F7A0`

```
file_queue_instance()                                                                            0C04DCE0
free_bytes(0C2EEF5C)                                                                             0C020460
free_bytes(0C2EEF48)                                                                             0C020460
debug_text(0C23BC2C)                                                                             0C055D60
```

### AAdvWait

**Opens** `0C02FC80`

```
free_bytes(0C2EEF5C)                                                                             0C020460
free_bytes(0C2EEF48)                                                                             0C020460
debug_text(0C23C410)                                                                             0C055D60
routine() -> 16838                                                                               0C1F9E60
format_signed_quotient(16838, 3)                                                                 0C2223B8
this[84] = new iSprSpr(local, local)                                                             0C143BA0
    reads P
    reads .tbl
    reads .bin.nz
this[88] = new iSprPol(0C23C430, 0C23C454, 0)                                                    0C145420
    reads /driveA/model/adv_wait/adv_wait, models or pictures
view_data_initialize(this + 96)                                                                  0C1D0940
settings()                                                                                       0C05A300
wait_local_pair(0)                                                                               0C161B00
afterwards: this[92] = 2, this[96] = -32, this[104] = 0D000020, this[112] = 0D000020, this[128] = 00FEEFA0, this[132] = 0D000000, this[136] = local, this[140] = 0D000000, this[144] = local, this[160] = -32, this[168] = 0D000020, this[176] = 0D000020, this[192] = 00FEEFA0, this[196] = 0D000000, this[200] = local, this[204] = 0D000000, this[208] = local, this[228] = 480.0, this[236] = 640.0, this[240] = 0.01, this[244] = 10000.0, this[248] = 8192, this[256] = 80000000, this[260] = 640.0, this[264] = 480.0, this[268] = 1.0, this[272] = 1.0, this[276] = 0.4142136, this[280] = 1.333333, this[284] = 0.75, this[292] = -0.9238795, this[296] = -0.3826834, this[304] = 0.9238795, this[308] = -0.3826834, this[312] = 0.87537, this[320] = -0.4834535, this[324] = -0.87537, this[332] = -0.4834535
program variables: 0C2F4BC4 = 1, 0C37C778 = 24.81184
```

**Closes** `0C030140`, see [sequence/STARTS.md](sequence/STARTS.md)

```
delete this[84] (iSprite)                                                                        0C143EC0
delete this[88] (iSprite)                                                                        0C1456C0
settings()                                                                                       0C05A300
wait_local_pair(0)                                                                               0C161B00
free_bytes(0C2EEF5C)                                                                             0C020460
free_bytes(0C2EEF48)                                                                             0C020460
debug_text(0C23C478)                                                                             0C055D60
afterwards: this[84] = 0, this[88] = 0
```

### AAwaiting

**Opens** `0C030920`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text(0C23C740)                                                                             0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
settings()                                                                                       0C05A300
manager_session_handle(0)                                                                        0C161BE0
session_set_user_timer(0, 599)                                                                   0C1642C0
routine() -> 16838                                                                               0C1F9E60
format_signed_quotient(16838, 3)                                                                 0C2223B8
bundle_format_abi(local, 0C23C754)                                                               0C226980
bundle_format_abi(local, 0C23C77C)                                                               0C226980
this[84] = new iSprSpr(local, local)                                                             0C143BA0
    reads /driveA/sprite/adv_wait/adv_await3_spr.bin.nz
    reads /driveA/sprite/adv_wait/adv_await3_rip.tbl
    reads /driveA/sprite/adv_wait/adv_await3_rip.bin.nz
this[88] = new iSprPol(0C23C7A4, 0C23C7C8, 0)                                                    0C145420
    reads /driveA/model/adv_wait/adv_wait, models or pictures
view_data_initialize(this + 108)                                                                 0C1D0940
this[92] = new iFader()                                                                          0C0C4F60
settings()                                                                                       0C05A300
wait_local_pair(0)                                                                               0C161B00
iSndMgr::ChangeSndSeq(1)                                                                         0C1416A0
    reads /driveA/sound/pack/PACK21.bin.nz
sound_load_current_stream(0) -> 1                                                                0C141EC0
    reads /driveA/sound/pack/TYPE.bin.nz
routine(64 bytes) -> 1                                                                           0C142FC0
debug_text(0C23C7EC) -> 1                                                                        0C055D60
afterwards: this[104] = 2, this[108] = -32, this[116] = 0D000020, this[124] = 0D000020, this[140] = 00FEEFA0, this[144] = 0D000000, this[148] = local, this[152] = 0D000000, this[156] = local, this[172] = -32, this[180] = 0D000020, this[188] = 0D000020, this[204] = 00FEEFA0, this[208] = 0D000000, this[212] = local, this[216] = 0D000000, this[220] = local, this[240] = 480.0, this[248] = 640.0, this[252] = 0.01, this[256] = 10000.0, this[260] = 8192, this[268] = 80000000, this[272] = 640.0, this[276] = 480.0, this[280] = 1.0, this[284] = 1.0, this[288] = 0.4142136, this[292] = 1.333333, this[296] = 0.75, this[304] = -0.9238795, this[308] = -0.3826834, this[316] = 0.9238795, this[320] = -0.3826834, this[324] = 0.87537, this[332] = -0.4834535, this[336] = -0.87537, this[344] = -0.4834535
program variables: 0C2F4BC4 = 1, 0C31DE08 = 64 bytes, 0C31DE0C = 32 bytes, 0C31DE58 = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37C778 = 24.81184, 0C37F144 = 0
```

**Closes** `0C031100`

```
delete this[84] (iSprite)                                                                        0C143EC0
delete this[88] (iSprite)                                                                        0C1456C0
delete this[92]                                                                                  0C0C5180
settings()                                                                                       0C05A300
wait_local_pair(0)                                                                               0C161B00
settings()                                                                                       0C05A300
wait_local_pair(0)                                                                               0C161B00
debug_text(0C23C82C)                                                                             0C055D60
afterwards: this[84] = 0, this[88] = 0, this[92] = 0
```

### ACardClean

**Opens** `0C035760`, see [attract/card_cleaning.h](attract/card_cleaning.h)

```
screen_clear_local_flag(this)                                                                    0C02E5A0
cleaning_due(this)                                                                               0C035960
program variables: 0C2EF2A8 = 182912 bytes, 0C2F4B70 = 64 bytes, 0C2F4BC4 = 1
```

**Closes** `0C035940`, see [attract/README.md](attract/README.md)

### ACarViewer

**Opens** `0C036DE0` (measured up to the point where it needs something real)

```
file_construct(local, 0C23D128) -> local                                                         0C04CE60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
bundle_directory_count(local, 0)                                                                 0C04D0C0
afterwards: this[24] = -2
program variables: 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C037720`, see [cars/README.md](cars/README.md)

```
render_distance_forward(0)                                                                       0C1F7E40
```

### ACaution

**Opens** `0C0398E0`

```
this[332] = new iSprPol(0C23D3DC, 0C23D408, 0)                                                   0C145420
    reads /driveA/model/adv_caution/adv_caution, models or pictures
view_data_initialize(this + 92)                                                                  0C1D0940
sprite_polygon_parameter(this[332], 8192)                                                        0C1458C0
this[336] = new iFader()                                                                         0C0C4F60
screen_set_local_flag(this)                                                                      0C02E560
afterwards: this[92] = -32, this[100] = 0D000020, this[108] = 0D000020, this[124] = 00FEEFA0, this[128] = 0D000000, this[132] = local, this[136] = 0D000000, this[140] = local, this[156] = -32, this[164] = 0D000020, this[172] = 0D000020, this[188] = 00FEEFA0, this[192] = 0D000000, this[196] = local, this[200] = 0D000000, this[204] = local, this[224] = 480.0, this[232] = 640.0, this[236] = 0.01, this[240] = 10000.0, this[244] = 8192, this[252] = 80000000, this[256] = 640.0, this[260] = 480.0, this[264] = 1.0, this[268] = 1.0, this[272] = 0.4142136, this[276] = 1.333333, this[280] = 0.75, this[288] = -0.9238795, this[292] = -0.3826834, this[300] = 0.9238795, this[304] = -0.3826834, this[308] = 0.87537, this[316] = -0.4834535, this[320] = -0.87537, this[328] = -0.4834535
program variables: 0C2F4BC4 = 1
```

**Closes** `0C039D40`

```
delete this[332] (iSprite)                                                                       0C1456C0
delete this[336]                                                                                 0C0C5180
afterwards: this[332] = 0, this[336] = 0
```

### ACheckTA

**Opens** `0C07E2A0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text("[ CHECK (TA) ]\n")                                                                   0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
```

**Closes** `0C07E500`, see [sequence/STARTS.md](sequence/STARTS.md)

```
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
debug_text("[ CHECK END ]\n")                                                                    0C055D60
```

### AContinueEC

**Opens** `0C16AF60`, see [devtools/conditions.h](devtools/conditions.h)

**Closes** `0C16B620`

### AContinueTA

**Opens** `0C07FDA0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text("[ CONTINUE (TA) ]\n") -> 0CB534C4                                                    0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
view_data_initialize(this + 232)                                                                 0C1D0940
this[492] = new krVertexEditHelper(4)                                                            0C1B7F80
this[496] = new krVertexEditHelper(4)                                                            0C1B7F80
set_entry(this[492], 0, -1)                                                                      0C1B81C0
set_entry(this[492], 1, -1) -> 8                                                                 0C1B81C0
set_entry(this[492], 2, -1) -> 16                                                                0C1B81C0
set_entry(this[492], 3, -1) -> 24                                                                0C1B81C0
set_entry(this[496], 0, FFCCCCCC)                                                                0C1B81C0
set_entry(this[496], 1, FFCCCCCC) -> 8                                                           0C1B81C0
set_entry(this[496], 2, FF000000) -> 16                                                          0C1B81C0
set_entry(this[496], 3, FF000000) -> 24                                                          0C1B81C0
this[84] = new iSprSpr("/driveA/sprite/continue/continue_spr", "/driveA/sprite/continue/continue_rip") 0C143BA0
    reads /driveA/sprite/continue/continue_spr.bin.nz
    reads /driveA/sprite/continue/continue_rip.tbl
    reads /driveA/sprite/continue/continue_rip.bin.nz
this[88] = new iSprPol("/driveA/model/v3sK17continue/v3sK17continue_pol", "/driveA/model/v3sK17continue/v3sK17continue_tex", 0) 0C145420
    reads /driveA/model/v3sK17continue/v3sK17continue, models or pictures
this[488] = new iSprPol("/driveA/model/continue/continue_pol", "/driveA/model/continue/continue_tex", 0) 0C145420
    reads /driveA/model/continue/continue, models or pictures
sprite_polygon_position(this[488], 12) -> local                                                  0C1466E0
vector_copy(local, local)                                                                        0C229420
sprite_polygon_set_position(this[488], 12) -> 144                                                0C146720
this[92] = new iBoundSelect2(2, 0)                                                               0C09C200
this[100] = new AFader(0, 0, 1)                                                                  0C04BAE0
three_channel_snapshot(0C2FC494) -> 3                                                            0C0D4260
ask_for(0, 1)                                                                                    0C202B20
continue_credit_snapshot(this + 120) -> 28                                                       0C2029E0
coins_missing(1)                                                                                 0C156C40
number() -> 879                                                                                  0C192900
set_menu_clock(879) -> 879                                                                       0C1346A0
this[476] = new ATenjijo(0)                                                                      0C077C80
    reads /driveA/model/selcrs2/selcrs2, models or pictures
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
this[484] = new iCoinDisp(this[488], 14, 24, 0.3, 0)                                             0C113920
afterwards: this[232] = -32, this[240] = 0D000020, this[248] = 0D000020, this[264] = 00FEEFA0, this[268] = 0D000000, this[272] = local, this[276] = 0D000000, this[280] = local, this[296] = -32, this[304] = 0D000020, this[312] = 0D000020, this[328] = 00FEEFA0, this[332] = 0D000000, this[336] = local, this[340] = 0D000000, this[344] = local, this[364] = 480.0, this[372] = 640.0, this[376] = 0.01, this[380] = 10000.0, this[384] = 8192, this[392] = 80000000, this[396] = 640.0, this[400] = 480.0, this[404] = 1.0, this[408] = 1.0, this[412] = 0.4142136, this[416] = 1.333333, this[420] = 0.75, this[428] = -0.9238795, this[432] = -0.3826834, this[440] = 0.9238795, this[444] = -0.3826834, this[448] = 0.87537, this[456] = -0.4834535, this[460] = -0.87537, this[468] = -0.4834535
program variables: 0C2F4B9C = this[476][4] + 16, 0C2F4BA8 = this[476][8][816] + 16, 0C2F4BC4 = 1, 0C31CE34 = 879, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C081620`

```
delete this[84] (iSprite)                                                                        0C143EC0
delete this[484]                                                                                 0C113E20
delete this[488] (iSprite)                                                                       0C1456C0
delete this[88] (iSprite)                                                                        0C1456C0
delete this[492]                                                                                 0C1B8120
delete this[496]                                                                                 0C1B8120
delete this[92]                                                                                  0C09C4C0
delete this[100]                                                                                 0C04BD60
delete this[476]                                                                                 0C0785A0
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
debug_text("[ CONTINUE ]\n")                                                                     0C055D60
afterwards: this[84] = 0, this[88] = 0, this[92] = 0, this[100] = 0, this[476] = 0, this[484] = 0, this[488] = 0, this[492] = 0, this[496] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### ADemo

**Opens** `0C044B40`

```
    reads /driveA/model/hilight/hilight, models or pictures
program variables: 0C2F4B9C = this[1084][8] + 16, 0C2F4BA8 = this[1084][8] + 16, 0C2FC48C = iFader, 0C31C9A0 = 3, 0C31C9A4 = 1, 0C31C9A8 = 1, 0C31C9B0 = 19, 0C31C9B4 = 11, 0C31C9B8 = 7
```

**Closes** `0C045800`

```
demo_release_loaded_resources(this)                                                              0C0460E0
delete this[1088]                                                                                0C0D35A0
    ... 4 like these ...
delete this[1104]                                                                                0C054F20
afterwards: this[1084] = 0, this[1088] = 0, this[1092] = 0, this[1096] = 0, this[1100] = 0, this[1104] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98, 0C2FC48C = 0
```

### AFirstSync

**Opens** `0C04EAC0`, see [versus/cable.h](versus/cable.h)

```
settings()                                                                                       0C05A300
wait_local_pair(0)                                                                               0C161B00
configuration() -> 64 bytes                                                                      0C04FCC0
network_mode() -> 1                                                                              0C160160
network_mode() -> 1                                                                              0C160160
platform_record_address()                                                                        0C202140
screen_clear_local_flag(this)                                                                    0C02E5A0
program variables: 0C2F4B70 = 64 bytes, 0C2F4BC4 = 1
```

**Closes** `0C04F000`

### AGame

**Opens** `0C04F7A0`, see [startup/program.h](startup/program.h)

```
debug_text("a_game.cc : seq jump A_GSEQ_ADVERTISE") -> this                                      0C055D60
start_child(this, 0)                                                                             0C0759C0
card_reader_enabled()                                                                            0C0B0AE0
iSndMgr::ChangeSndSeq(0)                                                                         0C1416A0
settings()                                                                                       0C05A300
wait_local_pair(0)                                                                               0C161B00
memset(0, 0, 720)                                                                                0C226924
configuration() -> 64 bytes                                                                      0C04FCC0
program variables: 0C2EF22C = 0, 0C2F4B44 = 1, 0C2F4B70 = 64 bytes, 0C2F4BC4 = 1, 0C31DE0C = 32 bytes, 0C31DE58 = 0, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0
```

**Closes** `0C04FAE0`, see [startup/README.md](startup/README.md)

```
mode_release_current(this)                                                                       0C075D80
```

### AGameMain

**Opens** `0C050B60`, see [sequence/session.h](sequence/session.h)

```
settings()                                                                                       0C05A300
wait_local_pair(0)                                                                               0C161B00
peripheral_reset_state()                                                                         0C159F40
peripheral_reset_commands() -> 1                                                                 0C15A400
input_mode(1) -> 1                                                                               0C057700
peripheral_sample() -> 1                                                                         0C15A380
iSndMgr::ChangeSndSeq(1)                                                                         0C1416A0
    reads /driveA/sound/pack/PACK21.bin.nz
selection_reset_records()                                                                        0C133800
selection_flags_reset()                                                                          0C16D600
network_mode() -> 1                                                                              0C160160
configuration() -> 64 bytes                                                                      0C04FCC0
debug_text("a_gamemain.cc : jump seq A_GMSEQ_SINGLE\n")                                          0C055D60
start_child(this, 2)                                                                             0C0759C0
share_player(1)                                                                                  0C16DB80
configuration() -> 64 bytes                                                                      0C04FCC0
program variables: 0C2F4B70 = 64 bytes, 0C2F4B88 = 1, 0C2F4BC4 = 1, 0C31CE38 = 0, 0C31DE08 = 64 bytes, 0C31DE0C = 32 bytes, 0C31DE58 = 1, 0C400894 = 0, 0C4008A8 = 0, 0C4008B8 = 0, 0C4008E8 = 0, 0C400948 = 0
```

**Closes** `0C050FE0` (measured up to the point where it needs something real)

```
peripheral_release() -> 1                                                                        0C15A3C0
input_mode(0) -> 1                                                                               0C057700
settings()                                                                                       0C05A300
manager_session_handle(0)                                                                        0C161BE0
session_is_local_host(0) -> 1                                                                    0C1641E0
settings()                                                                                       0C05A300
manager_session_handle(0)                                                                        0C161BE0
ambSessionIF::CloseHostSession(0)                                                                0C164120
iSndMgr::ChangeSndSeq(0)                                                                         0C1416A0
program variables: 0C2F4B88 = 0, 0C31DE08 = 0
```

### AGameOverTA

**Opens** `0C081D60`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text("[ GAMEOVER (TA) ]\n")                                                                0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
view_data_initialize(this + 88)                                                                  0C1D0940
this[328] = new iGameOver()                                                                      0C0CFC80
    reads /driveA/model/gameover_v3/gameover_v3, models or pictures
afterwards: this[88] = -32, this[96] = 0D000020, this[104] = 0D000020, this[120] = 00FEEFA0, this[124] = 0D000000, this[128] = local, this[132] = 0D000000, this[136] = local, this[152] = -32, this[160] = 0D000020, this[168] = 0D000020, this[184] = 00FEEFA0, this[188] = 0D000000, this[192] = local, this[196] = 0D000000, this[200] = local, this[220] = 480.0, this[228] = 640.0, this[232] = 0.01, this[236] = 10000.0, this[240] = 8192, this[248] = 80000000, this[252] = 640.0, this[256] = 480.0, this[260] = 1.0, this[264] = 1.0, this[268] = 0.4142136, this[272] = 1.333333, this[276] = 0.75, this[284] = -0.9238795, this[288] = -0.3826834, this[296] = 0.9238795, this[300] = -0.3826834, this[304] = 0.87537, this[312] = -0.4834535, this[316] = -0.87537, this[324] = -0.4834535
program variables: 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C081FE0`

```
delete this[328]                                                                                 0C0CFEE0
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
debug_text("[ GAMEOVER ]\n")                                                                     0C055D60
afterwards: this[328] = 0
```

### AHosting

**Opens** `0C051800`

```
debug_text("[hosting init]\n")                                                                   0C055D60
```

**Closes** `0C051840`

```
debug_text("[hosting exit]\n")                                                                   0C055D60
```

### AInit

**Opens** `0C051C20` (measured up to the point where it needs something real)

```
periodic_callback_initialize(this)                                                               0C14A940
program variables: 0C31EE40 = 3, 0C31EE8C = 2343
```

**Closes** `0C051CC0`

### AiRivalScene

**Opens** `0C051CE0`, see [devtools/test_screens.h](devtools/test_screens.h)

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
iSndMgr::ChangeSndSeq(2)                                                                         0C1416A0
    reads /driveA/sound/pack/PACK21.bin.nz
sound_load_current_stream(3) -> 1                                                                0C141EC0
    reads /driveA/sound/pack/ITSUKI.bin.nz
routine(64 bytes) -> 1                                                                           0C142FC0
card_progress_high_nibble(0)                                                                     0C134500
card_progress_low_nibble(0)                                                                      0C134520
this[80] = new iRivalScene()                                                                     0C0F8340
place_of_talk(this[80], 0, 0, 0)                                                                 0C0F8780
    reads /driveA/model/rival_scene/rival_scene, models or pictures
    reads /driveA/model/rival/r_itsuki/rival_itsuki, models or pictures
    reads /driveA/model/rival_bg/bg00/rival_bg00df, models or pictures
program variables: 0C2F4B74 = 0, 0C2F4BC0 = 1, 0C31AC70 = 5.548553, 0C31AC74 = 3.665161, 0C31AC78 = 0.0005, 0C31AC7C = 2.617493, 0C31AC80 = 2.583923, 0C31AC84 = 0.00045, 0C31AC88 = 1.22818, 0C31AC8C = -1.107788, 0C31AC90 = 0.0005, 0C31AC94 = -2.16568, 0C31AC98 = -2.997742, 0C31AC9C = 0.00045, 0C31ACA0 = 4.903564, 0C31ACA4 = -0.8410645, and 595 more up to 0C37F144
```

**Closes** `0C051F80`

```
routine(64 bytes)                                                                                0C143140
result_panel_release_resources(this[80])                                                         0C0FAAC0
delete this[80]                                                                                  0C0F86E0
afterwards: this[80] = 0
```

### ALinkSeq

**Opens** `0C055920`, see [sequence/session.h](sequence/session.h)

```
settings() -> 0CA9B330                                                                           0C05A300
manager_session_handle(0)                                                                        0C161BE0
session_is_local_host(0) -> 1                                                                    0C1641E0
debug_text("a_linkseq.cc : seq jump A_GMSEQ_SELECT1\n") -> 1                                     0C055D60
start_child(this, 5) -> 1                                                                        0C0759C0
settings() -> 0CA9B330                                                                           0C05A300
reached_place(0CA9B330, 0)                                                                       0C05A600
program variables: 0C2F4BC4 = 1, 0C31C99C = 3
```

**Closes** `0C055B40`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text("a_linkseq.cc : Exit Sequence\n")                                                     0C055D60
mode_release_current(this)                                                                       0C075D80
```

### ALoadTACrs

**Opens** `0C07C0A0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text("[ COURSE LOAD (TA) ]\n")                                                             0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
view_data_initialize(this + 100)                                                                 0C1D0940
random_loading_picture(0) -> this[88]                                                            0C16CD20
    reads /driveA/model/loading/load08, models or pictures
sprite_polygon_parameter(this[88], 8192)                                                         0C1458C0
loading_common_sprite() -> this[92]                                                              0C16D020
    reads /driveA/model/loading/loadcmn, models or pictures
sprite_polygon_parameter(this[92], 8192)                                                         0C1458C0
this[96] = new iFader()                                                                          0C0C4F60
afterwards: this[100] = -32, this[108] = 0D000020, this[116] = 0D000020, this[132] = 00FEEFA0, this[136] = 0D000000, this[140] = local, this[144] = 0D000000, this[148] = local, this[164] = -32, this[172] = 0D000020, this[180] = 0D000020, this[196] = 00FEEFA0, this[200] = 0D000000, this[204] = local, this[208] = 0D000000, this[212] = local, this[232] = 480.0, this[240] = 640.0, this[244] = 0.01, this[248] = 10000.0, this[252] = 8192, this[260] = 80000000, this[264] = 640.0, this[268] = 480.0, this[272] = 1.0, this[276] = 1.0, this[280] = 0.4142136, this[284] = 1.333333, this[288] = 0.75, this[296] = -0.9238795, this[300] = -0.3826834, this[308] = 0.9238795, this[312] = -0.3826834, this[316] = 0.87537, this[324] = -0.4834535, this[328] = -0.87537, this[336] = -0.4834535
program variables: 0C320034 = 8, 0C37C74C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37C778 = 24.81184, 0C37F144 = 0
```

**Closes** `0C07C540`

```
delete this[88] (iSprite)                                                                        0C1456C0
delete this[92] (iSprite)                                                                        0C1456C0
delete this[96]                                                                                  0C0C5180
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
debug_text("[ LOAD COURSE END ]\n")                                                              0C055D60
afterwards: this[88] = 0, this[92] = 0, this[96] = 0
```

### ANameEntry

**Opens** `0C059240`, see [sequence/STARTS.md](sequence/STARTS.md)

```
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("[ NENTRYTA appmem 0x%08X ]\n")                                                       0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
this[96] = new iSelObj("/driveA/model/select/select_pol", "/driveA/model/select/select_tex", "/driveA/sprite/select/select_spr") 0C1288A0
    reads /driveA/sprite/select/select_spr.bin.nz
    reads /driveA/sprite/select/select_rip.tbl
    reads /driveA/sprite/select/select_rip.bin.nz
    reads /driveA/model/select/select, models or pictures
this[92] = new iSelObj("/driveA/model/select0302/select0302_pol", "/driveA/model/select0302/select0302_tex", "/driveA/sprite/select03/select03_spr") 0C1288A0
    reads /driveA/sprite/select03/select03_spr.bin.nz
    reads /driveA/sprite/select03/select03_rip.tbl
    reads /driveA/sprite/select03/select03_rip.bin.nz
    reads /driveA/model/select0302/select0302, models or pictures
this[88] = 32 bytes of memory
car_files(0, 0) -> this[88][0]                                                                   0C036060
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
car_base_select(this[88][0], 0) -> 0C297290                                                      0C029000
car_select_fs(this[88][0], 0)                                                                    0C0283C0
car_select_mr(this[88][0], 0)                                                                    0C028400
car_select_bn(this[88][0], 0)                                                                    0C028480
car_select_ss(this[88][0], 0)                                                                    0C0284C0
car_select_rb(this[88][0], 0)                                                                    0C028500
car_select_rw(this[88][0], 0)                                                                    0C028540
car_select_mf(this[88][0], 0)                                                                    0C028580
car_select_ti(this[88][0], 0)                                                                    0C0285C0
car_select_st(this[88][0], 0)                                                                    0C0286C0
car_select_e1(this[88][0], 0)                                                                    0C028720
car_select_e2(this[88][0], 0)                                                                    0C028760
car_select_palette(this[88][0], 0)                                                               0C028660
car_set_phase_word(this[88][0], 0)                                                               0C0286A0
car_refresh(this[88][0]) -> this[88][0]                                                          0C029040
car_texture_reload(this[88][0], 3)                                                               0C029DA0
showroom_car_attributes(this[88][0], 0C31C9C8, 0)                                                0C0365C0
this[84] = new AModel("/driveA/model/s_ground/s_ground_pol", "/driveA/model/s_ground/s_ground_tex", 0) 0C057920
    reads /driveA/model/s_ground/s_ground, models or pictures
this[100] = new iSelName(0, this[96], this[92])                                                  0C1263E0
open_name_entry(this[100]) -> this[100]                                                          0C126C20
    reads /driveA/model/select0302/select0302, models or pictures
iSndMgr::ChangeSndSeq(1)                                                                         0C1416A0
    reads /driveA/sound/pack/PACK21.bin.nz
sound_load_current_stream(2) -> 1                                                                0C141EC0
    reads /driveA/sound/pack/RESULT.bin.nz
routine(64 bytes) -> 1                                                                           0C142FC0
three_channel_snapshot(0C2FC494) -> 3                                                            0C0D4260
program variables: 0C2F4B9C = this[88][0] + 16, 0C2F4BA8 = krSelMgr[264] + 16, 0C2F4BC4 = 1, 0C31CE34 = 4879, 0C31DE08 = 64 bytes, 0C31DE0C = 32 bytes, 0C31DE58 = 1, 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C059C00`, see [sequence/STARTS.md](sequence/STARTS.md)

```
delete this[84]                                                                                  0C058360
delete this[88][0]                                                                               0C026640
release this[88]
delete this[92]                                                                                  0C128B20
delete this[96]                                                                                  0C128B20
name_entry_resources_release(this[100])                                                          0C1287C0
delete this[100]                                                                                 0C126B20
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("[ NENTRYTA appmem 0x%08X ]\n")                                                       0C055D60
afterwards: this[84] = 0, this[88] = 0, this[92] = 0, this[96] = 0, this[100] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98, 0C2F4BC0 = 1
```

### APasswordTA

**Opens** `0C07F860`, see [time_attack/opening.h](time_attack/opening.h)

```
debug_text("[ PASSWORD (TA) ]\n")                                                                0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
time_attack_below_course_threshold(0, 0, 0, local) -> 1                                          0C0DE460
this[84] = new iSelPassword()                                                                    0C12EF60
ta_password_panel_initialize(this[84])                                                           0C12F560
    reads /driveA/sprite/password/password_spr.bin.nz
    reads /driveA/sprite/password/password_rip.tbl
    reads /driveA/sprite/password/password_rip.bin.nz
    reads /driveA/model/v3sT14password/v3sT14password, models or pictures
    reads /driveA/model/v3sS00common/v3sS00common, models or pictures
    reads /driveA/model/password/password, models or pictures
    reads /driveA/model/select/select, models or pictures
    reads /driveA/model/selcrs2/selcrs2, models or pictures
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
program variables: 0C2F4B9C = this[84][456] + 16, 0C2F4BA8 = this[84][460][816] + 16, 0C2F4BC4 = 1, 0C31CE34 = 2479, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C07FAC0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
ta_password_release_scene(this[84])                                                              0C130D40
delete this[84] (ANetworkNode)                                                                   0C12F4A0
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
debug_text("[ PASSWORD ]\n")                                                                     0C055D60
afterwards: this[84] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### ARace

**Opens** `0C05FAE0`, see [cards/cabinet.h](cards/cabinet.h) (measured up to the point where it needs something real)

```
debug_text("^^^^^racestart^^^^^\n")                                                              0C055D60
debug_text("usami a_race.cc ARace::Init courseID = %d\n")                                        0C055D60
race_begin(this)                                                                                 0C061B00
    reads /driveA/model/course/k_ez/ez, models or pictures
    reads /driveA/model/course/k_ez/ez_etc_f, models or pictures
    reads /driveA/binary/k_ez_colli.bin.nz
    reads /driveA/binary/PATH_ezi_0.bin
    reads /driveA/binary/PATH_ezo_0.bin
    reads /driveA/binary/PATH_ezi_1.bin
    reads /driveA/binary/PATH_ezo_1.bin
    reads /driveA/path/k_ez_path.bin
    reads /driveA/path/k_ez_path_l.bin
    reads /driveA/path/k_ez_path_r.bin
    reads /driveA/env/k_ez1_path_env.bin
    reads /driveA/path/k_ez_sdw.bin
    reads /driveA/model/crow/crow, models or pictures
    reads /driveA/path/k_ez1_crow_fly.bin
    reads /driveA/path/k_ez1_crow_grp.bin
    reads /driveA/path/k_ez_path_gal01.bin
    ... 4 like these ...
    reads /driveA/path/k_ez_path_gal09.bin
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
    reads /driveA/model/lightobj/lightobj, models or pictures
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
    reads /driveA/model/lightobj/lightobj, models or pictures
    reads /driveA/envtex/y_eff_env_ez_d_t.bin
    reads /driveA/envtex/y_eff_env_ez_d_b.bin
    reads /driveA/envtex/y_eff_env_ez_d_l.bin
    reads /driveA/envtex/y_eff_env_ez_d_r.bin
    reads /driveA/model/effect/flare/flare, models or pictures
    reads /driveA/sprite/game2d/game2d_spr.bin.nz
    reads /driveA/sprite/game2d/game2d_rip.tbl
    reads /driveA/sprite/game2d/game2d_rip.bin.nz
    reads /driveA/model/game2d/game2d, models or pictures
    reads /driveA/model/levelup/levelup_dr, models or pictures
    reads /driveA/model/interrupt/interrupt02, models or pictures
    reads /driveA/model/face/face_ituk, models or pictures
    reads /driveA/model/navi/navi_ez, models or pictures
    reads /driveA/model/leaf/leaf, models or pictures
afterwards: this[280] = 12288, this[308] = 0.6681786, this[324] = -0.8314697, this[328] = -0.5555702, this[336] = 0.8314697, this[340] = -0.5555702, this[344] = 0.7466614, this[352] = -0.6652043, this[356] = -0.7466614, this[364] = -0.6652043, this[368] = 5, this[372] = 14, this[376] = 1, this[380] = 2, this[388] = 0, this[576] = 32.0, this[580] = 96.0, this[584] = 160.0, this[588] = 480.0, this[600] = 2367, this[608] = 0.7333333, this[612] = 320.0, this[616] = 64.0, this[620] = 0.5, this[624] = 0.1333333, this[628] = 0.1139076, this[632] = -5.0, this[636] = -0.2, this[644] = -0.993575, this[648] = -0.1131757, this[656] = 0.993575, this[660] = -0.1131757, this[664] = 0.9886625, this[672] = -0.1501548, this[676] = -0.9886625, this[684] = -0.1501548, this[688] = 5, this[692] = 14, this[696] = 1, this[700] = 2, this[1008] = 5, this[1012] = 14, this[1016] = 1, this[1020] = 2, this[1028] = 0, this[1192] = 1.0, this[1244] = -1, this[1248] = -1, this[1620] = 0DD80000, this[1624] = 0DD80000, this[1628] = 0DD80000, this[1632] = 0DD80000
program variables: 0C2EEF6C = 0C99A8D4, 0C2F4B9C = this[1036][332] + 16, 0C2F4BA8 = this[1256][8] + 16, 0C2F4BC4 = 1, 0C37C778 = 967EB0E7, 0C37F144 = 0, 0C4004D8 = 0, 0C4007EC = 0, 0C4007F0 = 0, 0C4007F4 = 0, 0C4007F8 = 0, 0C4007FC = 0, 0C400800 = 0, 0C400804 = 0, 0C400808 = 0, 0C40080C = 0, and 34 more up to 0C400948
```

**Closes** `0C0600E0`

```
race_release_event_list(this)                                                                    0C061700
mode_release_current(this)                                                                       0C075D80
delete this[1256]                                                                                0C0D48A0
acourse3_release_models(this[1036])                                                              0C19B0C0
delete this[1036] (ACourse)                                                                      0C19EDE0
delete this[1040]                                                                                0C0A7C60
    ... 5 like these ...
delete this[1404]                                                                                0C0C73A0
race_release_event_list(this)                                                                    0C061700
delete this[1616]                                                                                0C0486A0
release 0DD80000
release 0DD80000
release 0DD80000
release 0DD80000
delete this[1736] (KY_EffectManager)                                                             0C17D5C0
view_mode_bits(0)                                                                                0C1FB320
debug_text("^^^^^raceend^^^^^\n")                                                                0C055D60
afterwards: this[1036] = 0, this[1040] = 0, this[1044] = 0, this[1048] = 0, this[1052] = 0, this[1060] = 0, this[1068] = 0, this[1256] = 0, this[1404] = 0, this[1616] = 0, this[1620] = 0, this[1624] = 0, this[1628] = 0, this[1632] = 0, this[1736] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### ARaceCountdown

**Opens** `0C05BBE0`, see [loading/race.h](loading/race.h)

```
debug_text("aracecountdown::init\n")                                                             0C055D60
settings() -> 0CA9B330                                                                           0C05A300
reached_place(0CA9B330, 'RCTD')                                                                  0C05A600
ACountDown = new ACountDown(0, this + 64)                                                        0C05AC20
race_install_action(0, ACountDown)                                                               0C0616E0
race_configure_primary_view(0)                                                                   0C0647A0
program variables: 0C2F4BC4 = 1
```

**Closes** `0C05BEC0`

### ARaceEffect

**Opens** `0C05D120`, see [display/README.md](display/README.md)

```
display_output_gate(1)                                                                           0C211C80
```

**Closes** `0C05D200`, see [display/README.md](display/README.md)

```
display_output_gate(0)                                                                           0C211C80
```

### ARaceFinish

**Opens** `0C05C280`, see [loading/race.h](loading/race.h)

```
call(0)                                                                                          0C061A80
network_mode() -> 1                                                                              0C160160
this[84] = new ANetSync()                                                                        0C05A0A0
arrive(this[84], 'RFIN')                                                                         0C05A240
share_player(14)                                                                                 0C16DB80
clear(6)                                                                                         0C16D500
program variables: 0C2F4BC4 = 1, 0C2F4DE0 = 1, 0C31DE54 = 256
```

**Closes** `0C05CC60`, see [rules/race_flow.h](rules/race_flow.h)

```
delete this[84]                                                                                  0C05A1E0
race_finish_pair_methods(0)                                                                      0C067160
afterwards: this[84] = 0
```

### ARaceMain

**Opens** `0C05BEE0`, see [loading/race.h](loading/race.h)

```
settings() -> 0CA9B330                                                                           0C05A300
reached_place(0CA9B330, 'RMAI')                                                                  0C05A600
race_mode_has_no_secondary(0)                                                                    0C06BCE0
optional_timer_sound(3, 1)                                                                       0C1420C0
share_player(13)                                                                                 0C16DB80
program variables: 0C2F4BC4 = 1
```

**Closes** `0C05C260`

### ARaceStandby

**Opens** `0C05B680`, see [versus/versus.h](versus/versus.h)

```
view_data_initialize(this + 76)                                                                  0C1D0940
call(0, 8192)                                                                                    0C14B6C0
settings() -> 0CA9B330                                                                           0C05A300
reached_place(0CA9B330, 'RSTB')                                                                  0C05A600
set(6)                                                                                           0C16D440
debug_text("aracestandby::init\n")                                                               0C055D60
afterwards: this[76] = -32, this[84] = 0D000020, this[92] = 0D000020, this[108] = 00FEEFA0, this[112] = 0D000000, this[116] = local, this[120] = 0D000000, this[124] = local, this[140] = -32, this[148] = 0D000020, this[156] = 0D000020, this[172] = 00FEEFA0, this[176] = 0D000000, this[180] = local, this[184] = 0D000000, this[188] = local, this[208] = 480.0, this[216] = 640.0, this[220] = 0.01, this[224] = 10000.0, this[228] = 8192, this[236] = 80000000, this[240] = 640.0, this[244] = 480.0, this[248] = 1.0, this[252] = 1.0, this[256] = 0.4142136, this[260] = 1.333333, this[264] = 0.75, this[272] = -0.9238795, this[276] = -0.3826834, this[284] = 0.9238795, this[288] = -0.3826834, this[292] = 0.87537, this[300] = -0.4834535, this[304] = -0.87537, this[312] = -0.4834535
program variables: 0C2F4BC4 = 1, 0C320038 = 64
```

**Closes** `0C05BBC0`

### ARaceTA

**Opens** `0C07CA40`, see [sequence/race_part.h](sequence/race_part.h) (measured up to the point where it needs something real)

```
debug_text("[ RACE (TA) ]\n") -> this                                                            0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
debug_text("CRS = %d\n")                                                                         0C055D60
debug_text("DIR = %d\n")                                                                         0C055D60
debug_text("TIME = %d\n")                                                                        0C055D60
debug_text("MDL = %d\n")                                                                         0C055D60
ta_race_prepare(this) -> 64                                                                      0C07C8A0
ARace::Init(this[92])                                                                            0C05FAE0
    reads /driveA/model/course/k_ez/ez, models or pictures
    reads /driveA/model/course/k_ez/ez_etc_f, models or pictures
    reads /driveA/binary/k_ez_colli.bin.nz
    reads /driveA/binary/PATH_ezi_0.bin
    reads /driveA/binary/PATH_ezo_0.bin
    reads /driveA/binary/PATH_ezi_1.bin
    reads /driveA/binary/PATH_ezo_1.bin
    reads /driveA/path/k_ez_path.bin
    reads /driveA/path/k_ez_path_l.bin
    reads /driveA/path/k_ez_path_r.bin
    reads /driveA/env/k_ez1_path_env.bin
    reads /driveA/path/k_ez_sdw.bin
    reads /driveA/model/crow/crow, models or pictures
    reads /driveA/path/k_ez1_crow_fly.bin
    reads /driveA/path/k_ez1_crow_grp.bin
    reads /driveA/path/k_ez_path_gal01.bin
    ... 4 like these ...
    reads /driveA/path/k_ez_path_gal09.bin
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
    reads /driveA/model/lightobj/lightobj, models or pictures
    reads /driveA/envtex/y_eff_env_ez_d_t.bin
    reads /driveA/envtex/y_eff_env_ez_d_b.bin
    reads /driveA/envtex/y_eff_env_ez_d_l.bin
    reads /driveA/envtex/y_eff_env_ez_d_r.bin
    reads /driveA/model/effect/flare/flare, models or pictures
    reads /driveA/sprite/game2d/game2d_spr.bin.nz
    reads /driveA/sprite/game2d/game2d_rip.tbl
    reads /driveA/sprite/game2d/game2d_rip.bin.nz
    reads /driveA/model/game2d/game2d, models or pictures
    reads /driveA/model/levelup/levelup_dr, models or pictures
    reads /driveA/model/interrupt/interrupt02, models or pictures
    reads /driveA/model/game2d/game2d_ta, models or pictures
    reads /driveA/model/navi/navi_ez, models or pictures
    reads /driveA/model/leaf/leaf, models or pictures
program variables: 0C2EEF6C = 0C99A8D4, 0C2EF2A8 = 182912 bytes, 0C2F4B9C = this[92][1036][332] + 16, 0C2F4BA8 = this[92][1256][8] + 16, 0C2F4BC4 = 1, 0C37C778 = 967EB0E7, 0C37F144 = 0, 0C4004D8 = 0, 0C4007EC = 0, 0C4007F0 = 0, 0C4007F4 = 0, 0C4007F8 = 0, 0C4007FC = 0, 0C400800 = 0, 0C400804 = 0, 0C400808 = 0, and 35 more up to 0C400948
```

**Closes** `0C07CB60`, see [sequence/race_part.h](sequence/race_part.h)

```
race_resource_release(this[92])                                                                  0C0600E0
delete this[92] (ANetworkNode)                                                                   0C05F900
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
debug_text("[ RACE END ]\n")                                                                     0C055D60
afterwards: this[92] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### ARankinTA

**Opens** `0C07EE00`, see [time_attack/opening.h](time_attack/opening.h) (measured up to the point where it needs something real)

```
debug_text("[ RANKING (TA) ]\n")                                                                 0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
view_data_initialize(this + 84)                                                                  0C1D0940
card_worker_singleton() -> d3yRanking[8]                                                         0C031560
d3yRanking = new d3yRanking()                                                                    0C1BD080
afterwards: this[84] = -32, this[92] = 0D000020, this[100] = 0D000020, this[116] = 00FEEFA0, this[120] = 0D000000, this[124] = local, this[128] = 0D000000, this[132] = local, this[148] = -32, this[156] = 0D000020, this[164] = 0D000020, this[180] = 00FEEFA0, this[184] = 0D000000, this[188] = local, this[192] = 0D000000, this[196] = local, this[216] = 480.0, this[224] = 640.0, this[228] = 0.01, this[232] = 10000.0, this[236] = 8192, this[244] = 80000000, this[248] = 640.0, this[252] = 480.0, this[256] = 1.0, this[260] = 1.0, this[264] = 0.4142136, this[268] = 1.333333, this[272] = 0.75, this[280] = -0.9238795, this[284] = -0.3826834, this[292] = 0.9238795, this[296] = -0.3826834, this[300] = 0.87537, this[308] = -0.4834535, this[312] = -0.87537, this[320] = -0.4834535
program variables: 0C2EF2A8 = d3yRanking[8], 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37C778 = 8814B759, 0C37F144 = 0
```

**Closes** `0C07F520`, see [sequence/STARTS.md](sequence/STARTS.md)

```
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
debug_text("[ RANKING ]\n")                                                                      0C055D60
```

### ARegistTA

**Opens** `0C07E780`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text("[ REGISTER BACKUP (TA) ]\n")                                                         0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
```

**Closes** `0C07EB80`, see [sequence/STARTS.md](sequence/STARTS.md)

```
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
debug_text("[ REGISTER BACKUP ]\n")                                                              0C055D60
```

### ARelay

**Opens** `0C06E1A0`, see [attract/relay.h](attract/relay.h)

**Closes** `0C06EDA0`

```
relay_release_scene(this)                                                                        0C06F520
attract_release(this)                                                                            0C0E4740
```

### AReplay

**Opens** `0C046980`

```
this[88] = new iSprPol(0C23F014, 0C23F03C, 0)                                                    0C145420
    reads /driveA/model/adv_replay/adv_replay, models or pictures
view_data_initialize(this + 92)                                                                  0C1D0940
sprite_polygon_parameter(this[88], 8192)                                                         0C1458C0
replay_scene_setup(this[84]) -> this[84]                                                         0C0E8C00
    reads /driveA/model/course/k_ez/ez, models or pictures
    reads /driveA/model/course/k_ez/ez_etc_f, models or pictures
    reads /driveA/binary/k_ez_colli.bin.nz
    reads /driveA/binary/PATH_ezi_0.bin
    reads /driveA/binary/PATH_ezo_0.bin
    reads /driveA/binary/PATH_ezi_1.bin
    reads /driveA/binary/PATH_ezo_1.bin
    reads /driveA/path/k_ez_path.bin
    reads /driveA/path/k_ez_path_l.bin
    reads /driveA/path/k_ez_path_r.bin
    reads /driveA/env/k_ez1_path_env.bin
    reads /driveA/path/k_ez_sdw.bin
    reads /driveA/model/crow/crow, models or pictures
    reads /driveA/path/k_ez1_crow_fly.bin
    reads /driveA/path/k_ez1_crow_grp.bin
    reads /driveA/path/k_ez_path_gal01.bin
    ... 4 like these ...
    reads /driveA/path/k_ez_path_gal09.bin
    reads /driveA/envtex/y_eff_env_ez_d_t.bin
    reads /driveA/envtex/y_eff_env_ez_d_b.bin
    reads /driveA/envtex/y_eff_env_ez_d_l.bin
    reads /driveA/envtex/y_eff_env_ez_d_r.bin
    reads /driveA/binary/y_camdata_00.bin.nz
    reads /driveA/model/hilight/hilight, models or pictures
    reads /driveA/model/leaf/leaf, models or pictures
    reads /driveA/model/effect/flare/flare, models or pictures
afterwards: this[224] = 480.0, this[232] = 640.0, this[236] = 0.01, this[240] = 10000.0, this[244] = 8192, this[252] = 80000000, this[256] = 640.0, this[260] = 480.0, this[264] = 1.0, this[268] = 1.0, this[272] = 0.4142136, this[276] = 1.333333, this[280] = 0.75, this[288] = -0.9238795, this[292] = -0.3826834, this[300] = 0.9238795, this[304] = -0.3826834, this[308] = 0.87537, this[316] = -0.4834535, this[320] = -0.87537, this[328] = -0.4834535
program variables: 0C2EEF6C = 0C99A8D4, 0C2F4B9C = this[84][228][332] + 16, 0C2F4BA8 = KY_EffectManager[0][4][16] + 16, 0C37F144 = 0
```

**Closes** `0C046BC0`

```
forward(this[84])                                                                                0C0E9200
delete this[88] (iSprite)                                                                        0C1456C0
afterwards: this[88] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### AResultExTA

**Opens** `0C0822C0`

```
debug_text("[ RESULT SP (TA) ]\n") -> 256                                                        0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
view_data_initialize(this + 92)                                                                  0C1D0940
this[404] = new iResult2DAll()                                                                   0C0EF020
    reads /driveA/model/result/result, models or pictures
this[408] = new AFader(0, 0, 1)                                                                  0C04BAE0
this[412] = new ATenjijo(0)                                                                      0C077C80
    reads /driveA/model/selcrs2/selcrs2, models or pictures
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
iSndMgr::ChangeSndSeq(1)                                                                         0C1416A0
    reads /driveA/sound/pack/PACK21.bin.nz
sound_load_current_stream(2) -> 1                                                                0C141EC0
    reads /driveA/sound/pack/RESULT.bin.nz
routine(64 bytes) -> 1                                                                           0C142FC0
get(0)                                                                                           0C07B180
get(0)                                                                                           0C07B180
this[420] = new iSprPol("/driveA/model/differase/differase_pol", "/driveA/model/differase/differase_tex", 0) 0C145420
    reads /driveA/model/differase/differase, models or pictures
afterwards: this[92] = -32, this[100] = 0D000020, this[108] = 0D000020, this[124] = 00FEEFA0, this[128] = 0D000000, this[132] = local, this[136] = 0D000000, this[140] = local, this[156] = -32, this[164] = 0D000020, this[172] = 0D000020, this[188] = 00FEEFA0, this[192] = 0D000000, this[196] = local, this[200] = 0D000000, this[204] = local, this[224] = 480.0, this[232] = 640.0, this[236] = 0.01, this[240] = 10000.0, this[244] = 8192, this[252] = 80000000, this[256] = 640.0, this[260] = 480.0, this[264] = 1.0, this[268] = 1.0, this[272] = 0.4142136, this[276] = 1.333333, this[280] = 0.75, this[288] = -0.9238795, this[292] = -0.3826834, this[300] = 0.9238795, this[304] = -0.3826834, this[308] = 0.87537, this[316] = -0.4834535, this[320] = -0.87537, this[328] = -0.4834535, this[336] = -1
program variables: 0C2F4B9C = this[412][4] + 16, 0C2F4BA8 = this[412][8][816] + 16, 0C2F4BC4 = 1, 0C31DE08 = 64 bytes, 0C31DE0C = 32 bytes, 0C31DE58 = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C082BA0`

```
delete this[404]                                                                                 0C0EF1C0
delete this[408]                                                                                 0C04BD60
delete this[412]                                                                                 0C0785A0
delete this[420] (iSprite)                                                                       0C1456C0
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
debug_text("[ RESULT EX ]\n")                                                                    0C055D60
afterwards: this[404] = 0, this[408] = 0, this[412] = 0, this[420] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### AResultTA

**Opens** `0C07D5C0`, see [time_attack/time_attack.h](time_attack/time_attack.h)

```
choose_offer(this)                                                                               0C06FA00
    reads /driveA/model/result/result, models or pictures
    reads /driveA/model/selcrs2/selcrs2, models or pictures
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
    reads /driveA/sound/pack/PACK21.bin.nz
    reads /driveA/sound/pack/RESULT.bin.nz
this[396] = new iSprPol("/driveA/model/v3sT00differase/v3sT00differase_pol", "/driveA/model/v3sT00differase/v3sT00differase_tex", 0) 0C145420
    reads /driveA/model/v3sT00differase/v3sT00differase, models or pictures
selection_grid_index_alias(0, 0, 0)                                                              0C22B2E0
debug_text("AResultTA::Init)\n")                                                                 0C055D60
debug_text(0C247478)                                                                             0C055D60
debug_text(0C247488)                                                                             0C055D60
debug_text("NoCard: %d\n")                                                                       0C055D60
afterwards: this[8] = 3500, this[12] = -32, this[20] = 0D000020, this[28] = 0D000020, this[44] = 00FEEFA0, this[48] = 0D000000, this[52] = local, this[56] = 0D000000, this[60] = local, this[76] = -32, this[84] = 0D000020, this[92] = 0D000020, this[108] = 00FEEFA0, this[112] = 0D000000, this[116] = local, this[120] = 0D000000, this[124] = local, this[144] = 480.0, this[152] = 640.0, this[156] = 0.01, this[160] = 10000.0, this[164] = 8192, this[172] = 80000000, this[176] = 640.0, this[180] = 480.0, this[184] = 1.0, this[188] = 1.0, this[192] = 0.4142136, this[196] = 1.333333, this[200] = 0.75, this[208] = -0.9238795, this[212] = -0.3826834, this[220] = 0.9238795, this[224] = -0.3826834, this[228] = 0.87537, this[236] = -0.4834535, this[240] = -0.87537, this[248] = -0.4834535, this[284] = 7FFFFFFF, this[392] = 3
program variables: 0C2EF2A8 = 182912 bytes, 0C2F4B9C = this[264][4] + 16, 0C2F4BA8 = this[268][816] + 16, 0C2F4BC4 = 1, 0C31C9E4 = 3500, 0C31CA34 = 262144, 0C31DE08 = 64 bytes, 0C31DE0C = 32 bytes, 0C31DE58 = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37C778 = 24.81184, 0C37F144 = 0
```

**Closes** `0C07DB20`

```
delete this[396] (iSprite)                                                                       0C1456C0
visit_result_release(this)                                                                       0C070FA0
afterwards: this[252] = 0, this[256] = 0, this[260] = 0, this[264] = 0, this[396] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### ARivalRace

**Opens** `0C090960`, see [sequence/race_part.h](sequence/race_part.h) (measured up to the point where it needs something real)

```
race_mode(this) -> 64                                                                            0C0907E0
ARace::Init(this[88])                                                                            0C05FAE0
    reads /driveA/model/course/k_ez/ez, models or pictures
    reads /driveA/model/course/k_ez/ez_etc_f, models or pictures
    reads /driveA/binary/k_ez_colli.bin.nz
    reads /driveA/binary/PATH_ezi_0.bin
    reads /driveA/binary/PATH_ezo_0.bin
    reads /driveA/binary/PATH_ezi_1.bin
    reads /driveA/binary/PATH_ezo_1.bin
    reads /driveA/path/k_ez_path.bin
    reads /driveA/path/k_ez_path_l.bin
    reads /driveA/path/k_ez_path_r.bin
    reads /driveA/env/k_ez1_path_env.bin
    reads /driveA/path/k_ez_sdw.bin
    reads /driveA/model/crow/crow, models or pictures
    reads /driveA/path/k_ez1_crow_fly.bin
    reads /driveA/path/k_ez1_crow_grp.bin
    reads /driveA/path/k_ez_path_gal01.bin
    ... 4 like these ...
    reads /driveA/path/k_ez_path_gal09.bin
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
    reads /driveA/model/lightobj/lightobj, models or pictures
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
    reads /driveA/model/lightobj/lightobj, models or pictures
    reads /driveA/envtex/y_eff_env_ez_d_t.bin
    reads /driveA/envtex/y_eff_env_ez_d_b.bin
    reads /driveA/envtex/y_eff_env_ez_d_l.bin
    reads /driveA/envtex/y_eff_env_ez_d_r.bin
    reads /driveA/model/effect/flare/flare, models or pictures
    reads /driveA/sprite/game2d/game2d_spr.bin.nz
    reads /driveA/sprite/game2d/game2d_rip.tbl
    reads /driveA/sprite/game2d/game2d_rip.bin.nz
    reads /driveA/model/game2d/game2d, models or pictures
    reads /driveA/model/levelup/levelup_dr, models or pictures
    reads /driveA/model/interrupt/interrupt02, models or pictures
    reads /driveA/model/face/face_ituk, models or pictures
    reads /driveA/model/navi/navi_ez, models or pictures
    reads /driveA/model/leaf/leaf, models or pictures
program variables: 0C2EEF6C = 0C99A8D4, 0C2F4B9C = this[88][1036][332] + 16, 0C2F4BA8 = this[88][1256][8] + 16, 0C2F4BC4 = 1, 0C37C778 = 967EB0E7, 0C37F144 = 0, 0C4004D8 = 0, 0C4007EC = 0, 0C4007F0 = 0, 0C4007F4 = 0, 0C4007F8 = 0, 0C4007FC = 0, 0C400800 = 0, 0C400804 = 0, 0C400808 = 0, 0C40080C = 0, and 34 more up to 0C400948
```

**Closes** `0C090A00`, see [sequence/race_part.h](sequence/race_part.h)

```
race_resource_release(this[88])                                                                  0C0600E0
delete this[88] (ANetworkNode)                                                                   0C05F900
afterwards: this[88] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### ARossoLogo

**Opens** `0C073660`

```
render_distance_forward(-1, -1, -1)                                                              0C1F7E40
view_data_initialize(this + 100)                                                                 0C1D0940
this[92] = new iSprPol("/driveA/model/segarosso2d/segarosso2d_pol", "/driveA/model/segarosso2d/segarosso2d_tex", 0) 0C145420
    reads /driveA/model/segarosso2d/segarosso2d, models or pictures
this[96] = new iFader()                                                                          0C0C4F60
screen_set_local_flag(this)                                                                      0C02E560
afterwards: this[100] = -32, this[108] = 0D000020, this[116] = 0D000020, this[132] = 00FEEFA0, this[136] = 0D000000, this[140] = local, this[144] = 0D000000, this[148] = local, this[164] = -32, this[172] = 0D000020, this[180] = 0D000020, this[196] = 00FEEFA0, this[200] = 0D000000, this[204] = local, this[208] = 0D000000, this[212] = local, this[232] = 480.0, this[240] = 640.0, this[244] = 0.01, this[248] = 10000.0, this[252] = 8192, this[260] = 80000000, this[264] = 640.0, this[268] = 480.0, this[272] = 1.0, this[276] = 1.0, this[280] = 0.4142136, this[284] = 1.333333, this[288] = 0.75, this[296] = -0.9238795, this[300] = -0.3826834, this[308] = 0.9238795, this[312] = -0.3826834, this[316] = 0.87537, this[324] = -0.4834535, this[328] = -0.87537, this[336] = -0.4834535
program variables: 0C2F4BC4 = 1, 0C37C758 = -1, 0C37C75C = -1, 0C37C760 = -1
```

**Closes** `0C073B00`

```
call_if_global(this)                                                                             0C141D80
render_distance_forward(0, 0, 0)                                                                 0C1F7E40
delete this[92] (iSprite)                                                                        0C1456C0
delete this[96]                                                                                  0C0C5180
rosso_animation_release(this)                                                                    0C073D60
afterwards: this[92] = 0, this[96] = 0
program variables: 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0
```

### ASegaLogo

**Opens** `0C0743A0`

```
credit_resources_refresh(0)                                                                      0C02D860
    reads /driveA/sprite/credit/credit_spr.bin.nz
    reads /driveA/sprite/credit/credit_rip.tbl
    reads /driveA/sprite/credit/credit_rip.bin.nz
    reads /driveA/model/carderror/carderror, models or pictures
    reads /driveA/model/adv_intr/adv_intr, models or pictures
this[328] = new iSprPol("/driveA/model/segalogo/segalogo_pol", "/driveA/model/segalogo/segalogo_tex", 0) 0C145420
    reads /driveA/model/segalogo/segalogo, models or pictures
view_data_initialize(this + 88)                                                                  0C1D0940
sprite_polygon_parameter(this[328], 8192)                                                        0C1458C0
this[332] = new iFader()                                                                         0C0C4F60
settings() -> 0CA9B330                                                                           0C05A300
reached_place(0CA9B330, 'SLST')                                                                  0C05A600
afterwards: this[220] = 480.0, this[228] = 640.0, this[232] = 0.01, this[236] = 10000.0, this[240] = 8192, this[248] = 80000000, this[252] = 640.0, this[256] = 480.0, this[260] = 1.0, this[264] = 1.0, this[268] = 0.4142136, this[272] = 1.333333, this[276] = 0.75, this[284] = -0.9238795, this[288] = -0.3826834, this[296] = 0.9238795, this[300] = -0.3826834, this[304] = 0.87537, this[312] = -0.4834535, this[316] = -0.87537, this[324] = -0.4834535
program variables: 0C2F4BBC = 1, 0C2F4BC4 = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C0748E0`

```
delete this[328] (iSprite)                                                                       0C1456C0
delete this[332]                                                                                 0C0C5180
settings() -> 0CA9B330                                                                           0C05A300
reached_place(0CA9B330, 'SLED')                                                                  0C05A600
afterwards: this[328] = 0, this[332] = 0
program variables: 0C2F4BC0 = 1
```

### ASelectTACrs

**Opens** `0C07B7E0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text("[SELECT COURSE (TA) ]\n")                                                            0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
card_worker_singleton() -> 182912 bytes                                                          0C031560
debug_text(0C247250) -> 182912 bytes                                                             0C055D60
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 0, 0, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 88, 0, 0, -26)                                                                  0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 0, 0, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 376, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 664, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 0, 0, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 96, 0, 0, -26)                                                                  0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 0, 0, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 384, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 672, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 0, 1, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 104, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 0, 1, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 392, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 680, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 0, 1, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 112, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 0, 1, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 400, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 688, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 1, 0, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 120, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 1, 0, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 408, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 696, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 1, 0, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 128, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 1, 0, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 416, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 704, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 1, 1, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 136, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 1, 1, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 424, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 712, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 1, 1, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 144, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 1, 1, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 432, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 720, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 2, 0, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 152, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 2, 0, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 440, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 728, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 2, 0, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 160, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 2, 0, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 448, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 736, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 2, 1, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 168, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 2, 1, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 456, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 744, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 2, 1, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 176, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 2, 1, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 464, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 752, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 3, 0, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 184, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 3, 0, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 472, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 760, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 3, 0, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 192, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 3, 0, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 480, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 768, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 3, 1, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 200, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 3, 1, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 488, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 776, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 3, 1, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 208, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 3, 1, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 496, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 784, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 4, 0, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 216, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 4, 0, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 504, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 792, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 4, 0, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 224, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 4, 0, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 512, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 800, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 4, 1, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 232, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 4, 1, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 520, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 808, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 4, 1, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 240, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 4, 1, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 528, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 816, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 5, 0, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 248, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 5, 0, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 536, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 824, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 5, 0, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 256, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 5, 0, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 544, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 832, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 5, 1, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 264, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 5, 1, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 552, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 840, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 5, 1, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 272, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 5, 1, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 560, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 848, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 6, 0, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 280, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 6, 0, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 568, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 856, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 6, 0, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 288, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 6, 0, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 576, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 864, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 6, 1, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 296, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 6, 1, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 584, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 872, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 6, 1, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 304, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 6, 1, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 592, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 880, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 7, 0, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 312, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 7, 0, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 600, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 888, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 7, 0, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 320, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 7, 0, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 608, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 896, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 7, 1, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 328, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 7, 1, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 616, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 904, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 7, 1, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 336, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 7, 1, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 624, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 912, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 8, 0, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 344, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 8, 0, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 632, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 920, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 8, 0, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 352, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 8, 0, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 640, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 928, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 8, 1, 0)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 360, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 8, 1, 0)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 648, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 936, 0, 0, 0C134AC0)                                                            0C134AC0
debug_text("\n CrsId:%d DirId:%d Weather:%d ")                                                   0C055D60
record_ranked_address(182912 bytes, 8, 1, 1)                                                     0C032680
clock_digits(0)                                                                                  0C1568A0
set_place(this + 368, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("total:%s ")                                                                          0C055D60
record_indexed_address(182912 bytes, 8, 1, 1)                                                    0C0326C0
clock_digits(0)                                                                                  0C1568A0
set_place(this + 656, 0, 0, -26)                                                                 0C134AC0
clock_digits(0)                                                                                  0C1568A0
time_text(local, 0)                                                                              0C156A40
debug_text("car:%s ")                                                                            0C055D60
set_place(this + 944, 0, 0, 0C134AC0)                                                            0C134AC0
this[84] = new iSelTACrs(this + 88, 0, 2)                                                        0C134C80
ta_course_screen_initialize(this[84])                                                            0C135300
    reads /driveA/sound/pack/SELECT.bin.nz
program variables: 0C2EF2A8 = 182912 bytes, 0C31CE34 = 1679, 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C07BDC0`

```
forward(this[84])                                                                                0C135880
delete this[84]                                                                                  0C135280
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
debug_text("[ SELECT COURSE END ]\n")                                                            0C055D60
afterwards: this[84] = 0
```

### ASingleSeq

**Opens** `0C076980`, see [sequence/session.h](sequence/session.h)

```
debug_text("a_singleseq.cc : seq jump A_GMSEQ_SELECT1.\n")                                       0C055D60
start_child(this, 5)                                                                             0C0759C0
```

**Closes** `0C076B40`

```
mode_release_current(this)                                                                       0C075D80
```

### ASsnClose

**Opens** `0C077860`

**Closes** `0C0778C0`

### ASSNCloseTA

**Opens** `0C07D0E0`, see [leftovers/README.md](leftovers/README.md)

```
debug_text("[ SESSION CLOSE (TA) ]\n")                                                           0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
```

**Closes** `0C07D1A0`, see [leftovers/README.md](leftovers/README.md)

```
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
debug_text("[ SSN CLOSE END ]\n")                                                                0C055D60
```

### ATestMenu

**Opens** `0C078F00`, see [devtools/window_menu.h](devtools/window_menu.h)

```
back_to_root(this + 104)                                                                         0C0563E0
open(this + 104) -> 2                                                                            0C056260
afterwards: this[152] = 2
```

**Closes** `0C079060`

### ATimeAttack

**Opens** `0C07A9C0`

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
debug_text("[TA START]\n")                                                                       0C055D60
this[80] = 64 bytes of memory
call(this) -> 8                                                                                  0C07B0A0
debug_text("a_timeattack.cc : jump seq A_TA_SELECT \n")                                          0C055D60
start_child(this, 0)                                                                             0C0759C0
set(1)                                                                                           0C16D440
afterwards: this[100] = 2
program variables: 0C320038 = 2, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C07B020`

```
routine(this[80])                                                                                0C22B2A0
close_all(this)                                                                                  0C075A60
debug_text("[TA END]\n")                                                                         0C055D60
afterwards: this[80] = 0
```

### ATitle1

**Opens** `0C083000`

```
credit_resources_refresh(0)                                                                      0C02D860
    reads /driveA/sprite/credit/credit_spr.bin.nz
    reads /driveA/sprite/credit/credit_rip.tbl
    reads /driveA/sprite/credit/credit_rip.bin.nz
    reads /driveA/model/carderror/carderror, models or pictures
    reads /driveA/model/adv_intr/adv_intr, models or pictures
render_distance_forward(0, 0, 0)                                                                 0C1F7E40
view_data_initialize(this + 92)                                                                  0C1D0940
this[332] = new iSprPol("/driveA/model/adv_title/adv_title_pol", "/driveA/model/adv_title/adv_title_tex", 0) 0C145420
    reads /driveA/model/adv_title/adv_title, models or pictures
sprite_polygon_parameter(this[332], 8192)                                                        0C1458C0
this[336] = new iFader()                                                                         0C0C4F60
screen_set_local_flag(this)                                                                      0C02E560
afterwards: this[224] = 480.0, this[232] = 640.0, this[236] = 0.01, this[240] = 10000.0, this[244] = 8192, this[252] = 80000000, this[256] = 640.0, this[260] = 480.0, this[264] = 1.0, this[268] = 1.0, this[272] = 0.4142136, this[276] = 1.333333, this[280] = 0.75, this[288] = -0.9238795, this[292] = -0.3826834, this[300] = 0.9238795, this[304] = -0.3826834, this[308] = 0.87537, this[316] = -0.4834535, this[320] = -0.87537, this[328] = -0.4834535
program variables: 0C2F4BBC = 1, 0C2F4BC4 = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C083680`

```
delete this[332] (iSprite)                                                                       0C1456C0
delete this[336]                                                                                 0C0C5180
afterwards: this[332] = 0, this[336] = 0
program variables: 0C2F4BC0 = 1
```

### ATitleMain

**Opens** `0C0838E0`

```
free_bytes(0C2EEF5C)                                                                             0C020460
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("[ADV TITLEMAIN INIT: sys(%x) app(%x)]\n")                                            0C055D60
render_distance_forward(0, 0, 0)                                                                 0C1F7E40
view_data_initialize(this + 88)                                                                  0C1D0940
this[328] = new iSprPol("/driveA/model/adv_newtitle/adv_newtitle_pol", "/driveA/model/adv_newtitle/adv_newtitle_tex", 0) 0C145420
    reads /driveA/model/adv_newtitle/adv_newtitle, models or pictures
this[332] = new iSprPol("/driveA/model/adv2d/adv2d_v3_pol", "/driveA/model/adv2d/adv2d_v3_tex", 0) 0C145420
    reads /driveA/model/adv2d/adv2d_v3, models or pictures
start_palette_select(1, 0)                                                                       0C191A40
this[336] = new iFader()                                                                         0C0C4F60
screen_set_local_flag(this)                                                                      0C02E560
afterwards: this[220] = 480.0, this[228] = 640.0, this[232] = 0.01, this[236] = 10000.0, this[240] = 8192, this[248] = 80000000, this[252] = 640.0, this[256] = 480.0, this[260] = 1.0, this[264] = 1.0, this[268] = 0.4142136, this[272] = 1.333333, this[276] = 0.75, this[284] = -0.9238795, this[288] = -0.3826834, this[296] = 0.9238795, this[300] = -0.3826834, this[304] = 0.87537, this[312] = -0.4834535, this[316] = -0.87537, this[324] = -0.4834535
program variables: 0C2F4BC4 = 1, 0C37C74C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0
```

**Closes** `0C083EA0`

```
delete this[332] (iSprite)                                                                       0C1456C0
delete this[328] (iSprite)                                                                       0C1456C0
delete this[336]                                                                                 0C0C5180
free_bytes(0C2EEF5C)                                                                             0C020460
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("[ADV TITLEMAIN EXIT: sys(%x) app(%x)]\n")                                            0C055D60
afterwards: this[328] = 0, this[332] = 0, this[336] = 0
```

### AUserSeq

**Opens** `0C087860`, see [leftovers/README.md](leftovers/README.md)

```
change_part(this + 28)                                                                           0C023500
```

**Closes** `0C087980`, see [leftovers/README.md](leftovers/README.md)

```
list_release_current(this + 28)                                                                  0C023560
```

### AVersus

**Opens** `0C088F60`, see [versus/versus.h](versus/versus.h)

```
this[88] = 64 bytes of memory
clear(1)                                                                                         0C16D500
settings()                                                                                       0C05A300
manager_session_handle(0)                                                                        0C161BE0
session_is_local_host(0) -> 1                                                                    0C1641E0
debug_text("a_versus.cc : seq jump A_VERSUS_SELECT\n") -> 1                                      0C055D60
start_child(this, 0) -> 1                                                                        0C0759C0
program variables: 0C2F4BC4 = 1
```

**Closes** `0C089520`

```
routine(this[88])                                                                                0C22B2A0
debug_text("a_versus.cc : ExitAllSequence()\n")                                                  0C055D60
close_all(this)                                                                                  0C075A60
afterwards: this[88] = 0
```

### AVersusConfirm

**Opens** `0C08A8A0`, see [versus/versus.h](versus/versus.h)

```
debug_text("[ CONFIRM (VERSUS) ]\n")                                                             0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
settings()                                                                                       0C05A300
manager_session_handle(0)                                                                        0C161BE0
session_is_local_host(0) -> 1                                                                    0C1641E0
wait_local_pair(0)                                                                               0C161B00
routine() -> 16838                                                                               0C1F9E60
format_signed_quotient(16838, 12)                                                                0C2223B8
wait_local_pair(0)                                                                               0C161B00
this[84] = new iSelVsConfirm()                                                                   0C138D80
versus_confirm_panel_initialize(this[84])                                                        0C1391A0
this[92] = new ANetSync()                                                                        0C05A0A0
arrive(this[92], 'CNFM')                                                                         0C05A240
settings()                                                                                       0C05A300
manager_session_handle(0)                                                                        0C161BE0
number() -> 180                                                                                  0C192640
session_set_user_timer(0, 180)                                                                   0C1642C0
program variables: 0C2F4BC4 = 1, 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37C778 = 24.81184, 0C37F144 = 0
```

**Closes** `0C08ADE0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
delete this[84]                                                                                  0C139100
delete this[92]                                                                                  0C05A1E0
afterwards: this[84] = 0, this[92] = 0
```

### AVersusCourseLoading

**Opens** `0C08B0E0`, see [sequence/STARTS.md](sequence/STARTS.md) (measured up to the point where it needs something real)

```
debug_text("[ COURSE LOAD (VERSUS) ]\n")                                                         0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
view_data_initialize(this + 100)                                                                 0C1D0940
settings()                                                                                       0C05A300
manager_session_handle(0)                                                                        0C161BE0
session_host_index(0)                                                                            0C164240
wait_indexed_pair(0, 0)                                                                          0C161B20
afterwards: this[100] = -32, this[108] = 0D000020, this[116] = 0D000020, this[132] = 00FEEFA0, this[136] = 0D000000, this[140] = local, this[144] = 0D000000, this[148] = local, this[164] = -32, this[172] = 0D000020, this[180] = 0D000020, this[196] = 00FEEFA0, this[200] = 0D000000, this[204] = local, this[208] = 0D000000, this[212] = local, this[232] = 480.0, this[240] = 640.0, this[244] = 0.01, this[248] = 10000.0, this[252] = 8192, this[260] = 80000000, this[264] = 640.0, this[268] = 480.0, this[272] = 1.0, this[276] = 1.0, this[280] = 0.4142136, this[284] = 1.333333, this[288] = 0.75, this[296] = -0.9238795, this[300] = -0.3826834, this[308] = 0.9238795, this[312] = -0.3826834, this[316] = 0.87537, this[324] = -0.4834535, this[328] = -0.87537, this[336] = -0.4834535
program variables: 0C2F4BC4 = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C08B940`

### AVersusEnemyInfo

**Opens** `0C08A380`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text("[ ENEMY INFO (VERSUS) ]\n")                                                          0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
view_data_initialize(this + 108)                                                                 0C1D0940
this[104] = new iSelVsWait()                                                                     0C139AE0
routine()                                                                                        0C1F9E60
store_field(this[104], 2) -> 188                                                                 0C139E20
open_waiting_page(this[104])                                                                     0C139E80
    reads /driveA/model/selcrs2/selcrs2, models or pictures
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
    reads /driveA/model/selvswait/selvswait, models or pictures
    reads /driveA/model/select/select, models or pictures
    reads /driveA/model/cardcheck/cardcheck, models or pictures
    reads /driveA/model/cardcheck_car/cardcheck_car, models or pictures
    reads /driveA/model/cardcheck/cardfont_k, models or pictures
    reads /driveA/model/cardcheck/cardfont, models or pictures
    reads /driveA/model/cardcheck/cardfont_h, models or pictures
    reads /driveA/model/cardcheck/cardfont_a, models or pictures
settings() -> 0CA9B330                                                                           0C05A300
reached_place(0CA9B330, 'ENIN')                                                                  0C05A600
afterwards: this[108] = -32, this[116] = 0D000020, this[124] = 0D000020, this[140] = 00FEEFA0, this[144] = 0D000000, this[148] = local, this[152] = 0D000000, this[156] = local, this[172] = -32, this[180] = 0D000020, this[188] = 0D000020, this[204] = 00FEEFA0, this[208] = 0D000000, this[212] = local, this[216] = 0D000000, this[220] = local, this[240] = 480.0, this[248] = 640.0, this[252] = 0.01, this[256] = 10000.0, this[260] = 8192, this[268] = 80000000, this[272] = 640.0, this[276] = 480.0, this[280] = 1.0, this[284] = 1.0, this[288] = 0.4142136, this[292] = 1.333333, this[296] = 0.75, this[304] = -0.9238795, this[308] = -0.3826834, this[316] = 0.9238795, this[320] = -0.3826834, this[324] = 0.87537, this[332] = -0.4834535, this[336] = -0.87537, this[344] = -0.4834535
program variables: 0C2F4B9C = this[104][224][4] + 16, 0C2F4BA8 = this[104][228][816] + 16, 0C2F4BC4 = 1, 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37C778 = 24.81184, 0C37F144 = 0
```

**Closes** `0C08A620`, see [sequence/STARTS.md](sequence/STARTS.md)

```
delete this[104]                                                                                 0C139D80
afterwards: this[104] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### AVersusGameOver

**Opens** `0C08C980`, see [sequence/STARTS.md](sequence/STARTS.md)

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
view_data_initialize(this + 88)                                                                  0C1D0940
this[332] = new iGameOver()                                                                      0C0CFC80
    reads /driveA/model/gameover_v3/gameover_v3, models or pictures
afterwards: this[88] = -32, this[96] = 0D000020, this[104] = 0D000020, this[120] = 00FEEFA0, this[124] = 0D000000, this[128] = local, this[132] = 0D000000, this[136] = local, this[152] = -32, this[160] = 0D000020, this[168] = 0D000020, this[184] = 00FEEFA0, this[188] = 0D000000, this[192] = local, this[196] = 0D000000, this[200] = local, this[220] = 480.0, this[228] = 640.0, this[232] = 0.01, this[236] = 10000.0, this[240] = 8192, this[248] = 80000000, this[252] = 640.0, this[256] = 480.0, this[260] = 1.0, this[264] = 1.0, this[268] = 0.4142136, this[272] = 1.333333, this[276] = 0.75, this[284] = -0.9238795, this[288] = -0.3826834, this[296] = 0.9238795, this[300] = -0.3826834, this[304] = 0.87537, this[312] = -0.4834535, this[316] = -0.87537, this[324] = -0.4834535
program variables: 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C08CC20`, see [sequence/STARTS.md](sequence/STARTS.md)

```
delete this[332]                                                                                 0C0CFEE0
afterwards: this[332] = 0
```

### AVersusRace

**Opens** `0C08BE20`, see [sequence/race_part.h](sequence/race_part.h) (measured up to the point where it needs something real)

```
debug_text("[ RACE (VERSUS) ]\n") -> this                                                        0C055D60
versus_race_create_race(this)                                                                    0C08BCA0
ARace::Init(this[92])                                                                            0C05FAE0
program variables: 0C2F4BC4 = 1, 0C4004D8 = 0
```

**Closes** `0C08BEE0`, see [sequence/race_part.h](sequence/race_part.h)

```
race_resource_release(this[92])                                                                  0C0600E0
delete this[92] (ANetworkNode)                                                                   0C05F900
afterwards: this[92] = 0
```

### AVersusSelect

**Opens** `0C0899A0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text("[ SELECT COURSE (VERSUS) ]\n")                                                       0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
this[84] = new iSelVsCrs()                                                                       0C136760
open_course_screen(this[84]) -> 1                                                                0C1375E0
    reads /driveA/sound/pack/SELECT.bin.nz
settings() -> 0CA9B330                                                                           0C05A300
reached_place(0CA9B330, 'SLCT')                                                                  0C05A600
program variables: 0C2F4BC4 = 1, 0C31CE34 = 1679, 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C089BC0`

```
delete this[84]                                                                                  0C137500
afterwards: this[84] = 0
```

### AVersusSSNClose

**Opens** `0C08C280`, see [hardware/README.md](hardware/README.md)

```
this[88] = new ANetSync()                                                                        0C05A0A0
arrive(this[88], 'SSNC')                                                                         0C05A240
program variables: 0C2F4BC4 = 1
```

**Closes** `0C08C4A0`

```
delete this[88]                                                                                  0C05A1E0
afterwards: this[88] = 0
```

### AVersusWaiting

**Opens** `0C089E40`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text("[ WAITING (VERSUS) ]\n")                                                             0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
this[84] = new iSelVsWait()                                                                      0C139AE0
routine()                                                                                        0C1F9E60
store_field(this[84], 2) -> 188                                                                  0C139E20
open_waiting_page(this[84])                                                                      0C139E80
    reads /driveA/model/selcrs2/selcrs2, models or pictures
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
    reads /driveA/model/selvswait/selvswait, models or pictures
    reads /driveA/model/select/select, models or pictures
    reads /driveA/model/cardcheck/cardcheck, models or pictures
    reads /driveA/model/cardcheck_car/cardcheck_car, models or pictures
    reads /driveA/model/cardcheck/cardfont_k, models or pictures
    reads /driveA/model/cardcheck/cardfont, models or pictures
    reads /driveA/model/cardcheck/cardfont_h, models or pictures
    reads /driveA/model/cardcheck/cardfont_a, models or pictures
settings() -> 0CA9B330                                                                           0C05A300
reached_place(0CA9B330, 'WAIT')                                                                  0C05A600
program variables: 0C2F4B9C = this[84][224][4] + 16, 0C2F4BA8 = this[84][228][816] + 16, 0C2F4BC4 = 1, 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37C778 = 24.81184, 0C37F144 = 0
```

**Closes** `0C08A100`, see [sequence/STARTS.md](sequence/STARTS.md)

```
delete this[84]                                                                                  0C139D80
afterwards: this[84] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### AVisit

**Opens** `0C08E1C0`, see [sequence/session.h](sequence/session.h)

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
debug_text("[VISIT START]\n")                                                                    0C055D60
this[88] = 64 bytes of memory
debug_text("(((((((()))))))) SWITCH %d\n")                                                       0C055D60
debug_text("(((((((()))))))) A_VISIT_SELECT\n")                                                  0C055D60
start_child(this, 0)                                                                             0C0759C0
set(1)                                                                                           0C16D440
program variables: 0C320038 = 2, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C08E900`, see [sequence/STARTS.md](sequence/STARTS.md)

```
routine(this[88])                                                                                0C22B2A0
close_all(this)                                                                                  0C075A60
debug_text("[VISIT END]\n")                                                                      0C055D60
afterwards: this[88] = 0
```

### AVisitActionSelect

**Opens** `0C0945E0`

```
afterwards: this[80] = 1, this[84] = 300
```

**Closes** `0C094720`

### AVisitBuyCard

**Opens** `0C094F60`

**Closes** `0C095000`

### AVisitConquestPass

**Opens** `0C092A00`

**Closes** `0C092AA0`

### AVisitContinue

**Opens** `0C092E60`

```
afterwards: this[80] = 1, this[84] = 600
```

**Closes** `0C092FA0`

### AVisitCourseLoading

**Opens** `0C08FE00`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text("[ COURSE LOAD (VISIT) ]\n")                                                          0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
view_data_initialize(this + 96)                                                                  0C1D0940
random_loading_picture(0) -> this[84]                                                            0C16CD20
    reads /driveA/model/loading/load08, models or pictures
sprite_polygon_parameter(this[84], 8192)                                                         0C1458C0
loading_common_sprite() -> this[88]                                                              0C16D020
    reads /driveA/model/loading/loadcmn, models or pictures
sprite_polygon_parameter(this[88], 8192)                                                         0C1458C0
this[92] = new iFader()                                                                          0C0C4F60
debug_text("this ptr=%8x\n")                                                                     0C055D60
afterwards: this[96] = -32, this[104] = 0D000020, this[112] = 0D000020, this[128] = 00FEEFA0, this[132] = 0D000000, this[136] = local, this[140] = 0D000000, this[144] = local, this[160] = -32, this[168] = 0D000020, this[176] = 0D000020, this[192] = 00FEEFA0, this[196] = 0D000000, this[200] = local, this[204] = 0D000000, this[208] = local, this[228] = 480.0, this[236] = 640.0, this[240] = 0.01, this[244] = 10000.0, this[248] = 8192, this[256] = 80000000, this[260] = 640.0, this[264] = 480.0, this[268] = 1.0, this[272] = 1.0, this[276] = 0.4142136, this[280] = 1.333333, this[284] = 0.75, this[292] = -0.9238795, this[296] = -0.3826834, this[304] = 0.9238795, this[308] = -0.3826834, this[312] = 0.87537, this[320] = -0.4834535, this[324] = -0.87537, this[332] = -0.4834535
program variables: 0C320034 = 8, 0C37C74C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37C778 = 24.81184, 0C37F144 = 0
```

**Closes** `0C090300`

```
delete this[84] (iSprite)                                                                        0C1456C0
delete this[88] (iSprite)                                                                        0C1456C0
delete this[92]                                                                                  0C0C5180
afterwards: this[84] = 0, this[88] = 0, this[92] = 0
```

### AVisitEjectCard

**Opens** `0C095020` (measured up to the point where it needs something real)

```
debug_text("[ EJECT CARD (1P) ]\n")                                                              0C055D60
AEjectCard = new AEjectCard()                                                                    0C047600
    reads /driveA/sprite/select/select_spr.bin.nz
    reads /driveA/sprite/select/select_rip.tbl
    reads /driveA/sprite/select/select_rip.bin.nz
    reads /driveA/model/select/select, models or pictures
    reads /driveA/model/ejectcard/ejectcard, models or pictures
program variables: 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37C8A8 = 1.034219, 0C37C8AC = 1.306563, 0C37C8B0 = 661.9, 0C37F144 = 0
```

**Closes** `0C0951C0`

### AVisitEnding

**Opens** `0C094AE0`

**Closes** `0C094B80`

### AVisitGameOver

**Opens** `0C0955E0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
view_data_initialize(this + 84)                                                                  0C1D0940
this[324] = new iGameOver()                                                                      0C0CFC80
    reads /driveA/model/gameover_v3/gameover_v3, models or pictures
afterwards: this[84] = -32, this[92] = 0D000020, this[100] = 0D000020, this[116] = 00FEEFA0, this[120] = 0D000000, this[124] = local, this[128] = 0D000000, this[132] = local, this[148] = -32, this[156] = 0D000020, this[164] = 0D000020, this[180] = 00FEEFA0, this[184] = 0D000000, this[188] = local, this[192] = 0D000000, this[196] = local, this[216] = 480.0, this[224] = 640.0, this[228] = 0.01, this[232] = 10000.0, this[236] = 8192, this[244] = 80000000, this[248] = 640.0, this[252] = 480.0, this[256] = 1.0, this[260] = 1.0, this[264] = 0.4142136, this[268] = 1.333333, this[272] = 0.75, this[280] = -0.9238795, this[284] = -0.3826834, this[292] = 0.9238795, this[296] = -0.3826834, this[300] = 0.87537, this[308] = -0.4834535, this[312] = -0.87537, this[320] = -0.4834535
program variables: 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C095820`

```
delete this[324]                                                                                 0C0CFEE0
afterwards: this[324] = 0
```

### AVisitResult

**Opens** `0C0958E0`

```
afterwards: this[28] = 1
```

**Closes** `0C091460`

```
iResult2DVisit = new iResult2DVisit()                                                            0C0EE600
    reads /driveA/model/result/result, models or pictures
```

### AVisitRivalAppear

**Opens** `0C08F5A0`

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
this[84] = new AModel("/driveA/model/charascene/charascene_pol", "/driveA/model/charascene/charascene_tex", 0) 0C057920
    reads /driveA/model/charascene/charascene, models or pictures
view_data_initialize(this + 88)                                                                  0C1D0940
view_services_reset()                                                                            0C1CEFE0
afterwards: this[88] = -32, this[96] = 0D000020, this[104] = 0D000020, this[120] = 00FEEFA0, this[124] = 0D000000, this[128] = local, this[132] = 0D000000, this[136] = local, this[152] = -32, this[160] = 0D000020, this[168] = 0D000020, this[184] = 00FEEFA0, this[188] = 0D000000, this[192] = local, this[196] = 0D000000, this[200] = local, this[220] = 480.0, this[228] = 640.0, this[232] = 0.01, this[236] = 10000.0, this[240] = 8192, this[248] = 80000000, this[252] = 640.0, this[256] = 480.0, this[260] = 1.0, this[264] = 1.0, this[268] = 0.4142136, this[272] = 1.333333, this[276] = 0.75, this[284] = -0.9238795, this[288] = -0.3826834, this[296] = 0.9238795, this[300] = -0.3826834, this[304] = 0.87537, this[312] = -0.4834535, this[316] = -0.87537, this[324] = -0.4834535
program variables: 0C2F4B9C = this[84] + 16, 0C2F4BA8 = this[84] + 16, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C08F8C0`

```
delete this[84]                                                                                  0C058360
afterwards: this[84] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### AVisitRivalChallenge1

**Opens** `0C093360`

**Closes** `0C093400`

### AVisitRivalChallenge2

**Opens** `0C0937E0`

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
this[84] = new AModel("/driveA/model/charascene/charascene_pol", "/driveA/model/charascene/charascene_tex", 0) 0C057920
    reads /driveA/model/charascene/charascene, models or pictures
view_data_initialize(this + 88)                                                                  0C1D0940
view_services_reset()                                                                            0C1CEFE0
afterwards: this[88] = -32, this[96] = 0D000020, this[104] = 0D000020, this[120] = 00FEEFA0, this[124] = 0D000000, this[128] = local, this[132] = 0D000000, this[136] = local, this[152] = -32, this[160] = 0D000020, this[168] = 0D000020, this[184] = 00FEEFA0, this[188] = 0D000000, this[192] = local, this[196] = 0D000000, this[200] = local, this[220] = 480.0, this[228] = 640.0, this[232] = 0.01, this[236] = 10000.0, this[240] = 8192, this[248] = 80000000, this[252] = 640.0, this[256] = 480.0, this[260] = 1.0, this[264] = 1.0, this[268] = 0.4142136, this[272] = 1.333333, this[276] = 0.75, this[284] = -0.9238795, this[288] = -0.3826834, this[296] = 0.9238795, this[300] = -0.3826834, this[304] = 0.87537, this[312] = -0.4834535, this[316] = -0.87537, this[324] = -0.4834535
program variables: 0C2F4B9C = this[84] + 16, 0C2F4BA8 = this[84] + 16, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C093AC0`

```
delete this[84]                                                                                  0C058360
afterwards: this[84] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### AVisitRivalChallenge3

**Opens** `0C093EE0`

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
this[84] = new AModel("/driveA/model/charascene/charascene_pol", "/driveA/model/charascene/charascene_tex", 0) 0C057920
    reads /driveA/model/charascene/charascene, models or pictures
view_data_initialize(this + 88)                                                                  0C1D0940
view_services_reset()                                                                            0C1CEFE0
afterwards: this[88] = -32, this[96] = 0D000020, this[104] = 0D000020, this[120] = 00FEEFA0, this[124] = 0D000000, this[128] = local, this[132] = 0D000000, this[136] = local, this[152] = -32, this[160] = 0D000020, this[168] = 0D000020, this[184] = 00FEEFA0, this[188] = 0D000000, this[192] = local, this[196] = 0D000000, this[200] = local, this[220] = 480.0, this[228] = 640.0, this[232] = 0.01, this[236] = 10000.0, this[240] = 8192, this[248] = 80000000, this[252] = 640.0, this[256] = 480.0, this[260] = 1.0, this[264] = 1.0, this[268] = 0.4142136, this[272] = 1.333333, this[276] = 0.75, this[284] = -0.9238795, this[288] = -0.3826834, this[296] = 0.9238795, this[300] = -0.3826834, this[304] = 0.87537, this[312] = -0.4834535, this[316] = -0.87537, this[324] = -0.4834535
program variables: 0C2F4B9C = this[84] + 16, 0C2F4BA8 = this[84] + 16, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C0941E0`

```
delete this[84]                                                                                  0C058360
afterwards: this[84] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### AVisitRivalLost

**Opens** `0C092300`

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
view_data_initialize(this + 84)                                                                  0C1D0940
view_services_reset()                                                                            0C1CEFE0
this[324] = new iRivalScene()                                                                    0C0F8340
place_of_talk(this[324], 0, 3, 0)                                                                0C0F8780
    reads /driveA/model/rival_scene/rival_scene, models or pictures
    reads /driveA/model/rival/r_itsuki/rival_itsuki, models or pictures
    reads /driveA/model/rival_bg/bg00/rival_bg00df, models or pictures
iSndMgr::ChangeSndSeq(2)                                                                         0C1416A0
    reads /driveA/sound/pack/PACK21.bin.nz
sound_load_current_stream(34) -> 1                                                               0C141EC0
    reads /driveA/sound/pack/AFTER_L.bin.nz
routine(64 bytes) -> 1                                                                           0C142FC0
afterwards: this[84] = -32, this[92] = 0D000020, this[100] = 0D000020, this[116] = 00FEEFA0, this[120] = 0D000000, this[124] = local, this[128] = 0D000000, this[132] = local, this[148] = -32, this[156] = 0D000020, this[164] = 0D000020, this[180] = 00FEEFA0, this[184] = 0D000000, this[188] = local, this[192] = 0D000000, this[196] = local, this[216] = 480.0, this[224] = 640.0, this[228] = 0.01, this[232] = 10000.0, this[236] = 8192, this[244] = 80000000, this[248] = 640.0, this[252] = 480.0, this[256] = 1.0, this[260] = 1.0, this[264] = 0.4142136, this[268] = 1.333333, this[272] = 0.75, this[280] = -0.9238795, this[284] = -0.3826834, this[292] = 0.9238795, this[296] = -0.3826834, this[300] = 0.87537, this[308] = -0.4834535, this[312] = -0.87537, this[320] = -0.4834535
program variables: 0C2F4BC0 = 1, 0C31AC6C = 7, 0C31AC70 = 5.548553, 0C31AC74 = 3.665161, 0C31AC78 = 0.0005, 0C31AC7C = 2.617493, 0C31AC80 = 2.583923, 0C31AC84 = 0.00045, 0C31AC88 = 1.22818, 0C31AC8C = -1.107788, 0C31AC90 = 0.0005, 0C31AC94 = -2.16568, 0C31AC98 = -2.997742, 0C31AC9C = 0.00045, 0C31ACA0 = 4.903564, 0C31ACA4 = -0.8410645, and 595 more up to 0C37F144
```

**Closes** `0C092600`

```
delete this[324]                                                                                 0C0F86E0
afterwards: this[324] = 0
```

### AVisitRivalWon

**Opens** `0C091C00`

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
view_data_initialize(this + 84)                                                                  0C1D0940
view_services_reset()                                                                            0C1CEFE0
this[324] = new iRivalScene()                                                                    0C0F8340
place_of_talk(this[324], 0, 4, 0)                                                                0C0F8780
    reads /driveA/model/rival_scene/rival_scene, models or pictures
    reads /driveA/model/rival/r_itsuki/rival_itsuki, models or pictures
    reads /driveA/model/rival_bg/bg00/rival_bg00df, models or pictures
iSndMgr::ChangeSndSeq(2)                                                                         0C1416A0
    reads /driveA/sound/pack/PACK21.bin.nz
sound_load_current_stream(35) -> 1                                                               0C141EC0
    reads /driveA/sound/pack/AFTER_W.bin.nz
routine(64 bytes) -> 1                                                                           0C142FC0
afterwards: this[84] = -32, this[92] = 0D000020, this[100] = 0D000020, this[116] = 00FEEFA0, this[120] = 0D000000, this[124] = local, this[128] = 0D000000, this[132] = local, this[148] = -32, this[156] = 0D000020, this[164] = 0D000020, this[180] = 00FEEFA0, this[184] = 0D000000, this[188] = local, this[192] = 0D000000, this[196] = local, this[216] = 480.0, this[224] = 640.0, this[228] = 0.01, this[232] = 10000.0, this[236] = 8192, this[244] = 80000000, this[248] = 640.0, this[252] = 480.0, this[256] = 1.0, this[260] = 1.0, this[264] = 0.4142136, this[268] = 1.333333, this[272] = 0.75, this[280] = -0.9238795, this[284] = -0.3826834, this[292] = 0.9238795, this[296] = -0.3826834, this[300] = 0.87537, this[308] = -0.4834535, this[312] = -0.87537, this[320] = -0.4834535
program variables: 0C2F4BC0 = 1, 0C31AC6C = 5, 0C31AC70 = 5.548553, 0C31AC74 = 3.665161, 0C31AC78 = 0.0005, 0C31AC7C = 2.617493, 0C31AC80 = 2.583923, 0C31AC84 = 0.00045, 0C31AC88 = 1.22818, 0C31AC8C = -1.107788, 0C31AC90 = 0.0005, 0C31AC94 = -2.16568, 0C31AC98 = -2.997742, 0C31AC9C = 0.00045, 0C31ACA0 = 4.903564, 0C31ACA4 = -0.8410645, and 595 more up to 0C37F144
```

**Closes** `0C091EE0`

```
delete this[324]                                                                                 0C0F86E0
afterwards: this[324] = 0
```

### AVisitSelect

**Opens** `0C08EF60`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text("[SELECT COURSE START]\n")                                                            0C055D60
this[80] = new iSelMain02()                                                                      0C11A2C0
selection_main02_enter(this[80]) -> iSelSub05 + 44                                               0C11A4A0
program variables: 0C340008 = krSelMgr, 0C34000C = 1
```

**Closes** `0C08F160`

```
selection_main_exit(this[80])                                                                    0C119040
delete this[80]                                                                                  0C11A420
debug_text("[SELECT COURSE END]\n")                                                              0C055D60
afterwards: this[80] = 0
program variables: 0C340008 = 0, 0C34000C = 0
```

### AVisitSSNClose

**Opens** `0C090EC0`

**Closes** `0C090F40`

### AWarningSeq

**Opens** `0C095D40`

```
number(this) -> 600                                                                              0C192540
screen_clear_local_flag(this)                                                                    0C02E5A0
afterwards: this[88] = 600
program variables: 0C2F4BC4 = 1
```

**Closes** `0C095E60`

### BuntaScene

**Opens** `0C182C00`, see [bunta/bunta.h](bunta/bunta.h)

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
iSndMgr::ChangeSndSeq(2)                                                                         0C1416A0
    reads /driveA/sound/pack/PACK21.bin.nz
sound_load_current_stream(33) -> 1                                                               0C141EC0
    reads /driveA/sound/pack/BUNTA.bin.nz
routine(64 bytes) -> 1                                                                           0C142FC0
this[80] = new iRivalScene()                                                                     0C0F8340
debug_text("crsID %d BuntaLevel %d\n")                                                           0C055D60
place_of_bunta_talk(this[80], 0, 0, 0)                                                           0C0F88C0
    reads /driveA/model/rival/r_bunta_challenge/rival_bunta_challenge, models or pictures
    reads /driveA/model/rival_bg/bg00/rival_bg00nf, models or pictures
    reads /driveA/model/rival_scene/rival_scene, models or pictures
program variables: 0C2F4BC0 = 1, 0C31AC6C = 5, 0C31AC70 = 6.472778, 0C31AC74 = 3.699036, 0C31AC78 = 0.0005, 0C31AC7C = 5.497742, 0C31AC80 = 1.744995, 0C31AC84 = 0.00045, 0C31AC88 = 3.875885, 0C31AC8C = 0.8187866, 0C31AC90 = 0.0005, 0C31AC94 = -1.661682, 0C31AC98 = -1.443787, 0C31AC9C = 0.00045, 0C31ACA0 = -4.496613, 0C31ACA4 = 3.269043, and 593 more up to 0C37F144
```

**Closes** `0C182EC0`

```
routine(64 bytes)                                                                                0C143140
result_panel_release_resources(this[80])                                                         0C0FAAC0
delete this[80]                                                                                  0C0F86E0
afterwards: this[80] = 0
```

### CSpriteViewer

**Opens** `0C146E20`, see [devtools/README.md](devtools/README.md)

```
view_data_initialize(this + 632)                                                                 0C1D0940
this[28] = new CAMenu(" Scene ", local, local)                                                   0C025100
this[32] = new AMenuWindow(5, 10, this[28])                                                      0C056000
call(16, this + 40) -> this[32][12]                                                              0C021F00
change_folder(this + 40, 0, this[32], this[32])                                                  0C04D040
bundle_directory_count(this + 40, 0)                                                             0C04D0C0
draw_set_scale(2.0)                                                                              0C1F44E0
set()                                                                                            0C1F5420
afterwards: this[764] = 480.0, this[772] = 640.0, this[776] = 0.01, this[780] = 10000.0, this[784] = 8192, this[792] = 80000000, this[796] = 640.0, this[800] = 480.0, this[804] = 1.0, this[808] = 1.0, this[812] = 0.4142136, this[816] = 1.333333, this[820] = 0.75, this[828] = -0.9238795, this[832] = -0.3826834, this[840] = 0.9238795, this[844] = -0.3826834, this[848] = 0.87537, this[856] = -0.4834535, this[860] = -0.87537, this[868] = -0.4834535
program variables: 0C37C60C = 2.0
```

**Closes** `0C147BE0`, see [devtools/README.md](devtools/README.md) (measured up to the point where it needs something real)

### D2S_EnemyInfo

**Opens** `0C1685A0`, see [versus/pages.h](versus/pages.h)

```
sel_check_initialize(this)                                                                       0C108AE0
    reads /driveA/model/cardcheck/cardfont_k, models or pictures
    reads /driveA/model/cardcheck/cardfont, models or pictures
    reads /driveA/model/cardcheck/cardfont_h, models or pictures
    reads /driveA/model/cardcheck/cardfont_a, models or pictures
number() -> 1279                                                                                 0C1929C0
set_menu_clock(1279)                                                                             0C1346A0
challenge_build_number_displays(this)                                                            0C168600
challenge_build_timer_grid(this)                                                                 0C1690A0
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[460] = 1, this[464] = 15, this[484] = 18, this[488] = 0C31C9C8, this[524] = 1, this[1604] = 3.36, this[1608] = -2.08, this[1616] = 3.36, this[1620] = -2.9, this[1632] = -1.46
```

**Closes** `0C169800`

```
sel_check_release(this) -> this                                                                  0C1096E0
delete this[528]                                                                                 0C0DCA60
    ... 66 like these ...
delete this[820]                                                                                 0C2322A0
delete this[1640]                                                                                0C0DBA80
    ... 3 like these ...
delete this[1656]                                                                                0C0DBA80
debug_text("SUGI CHALLENGE FREE---------------------\n")                                         0C055D60
afterwards: this[456] = 0, this[500] = 0, this[504] = 0, this[508] = 0, this[528] = 0, this[532] = 0, this[536] = 0, this[540] = 0, this[544] = 0, this[548] = 0, this[552] = 0, this[556] = 0, this[560] = 0, this[564] = 0, this[568] = 0, this[572] = 0, this[576] = 0, this[580] = 0, this[584] = 0, this[588] = 0, this[592] = 0, this[596] = 0, this[600] = 0, this[604] = 0, this[608] = 0, this[612] = 0, this[616] = 0, this[620] = 0, this[624] = 0, this[628] = 0, this[632] = 0, this[636] = 0, this[640] = 0, this[644] = 0, this[648] = 0, this[652] = 0, this[660] = 0, this[668] = 0, this[680] = 0, this[684] = 0, this[688] = 0, this[692] = 0, this[696] = 0, this[700] = 0, this[704] = 0, this[708] = 0, this[712] = 0, this[716] = 0, this[720] = 0, this[724] = 0, this[728] = 0, this[732] = 0, this[736] = 0, this[740] = 0, this[744] = 0, this[748] = 0, this[752] = 0, this[756] = 0, this[760] = 0, this[764] = 0, and 17 more
```

### D2S_EquipCar

**Opens** `0C16A740`, see [devtools/README.md](devtools/README.md)

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
this[36] = new AContinueEC(this)                                                                 0C16AD40
add_last(this + 32, this[36]) -> this[36]                                                        0C0233E0
AResultTA = new AResultTA(this)                                                                  0C07D200
add_last(this + 32, AResultTA + 308) -> AResultTA + 308                                          0C0233E0
this[48] = new AContinueEC(this)                                                                 0C16AD40
add_last(this + 32, this[48]) -> this[48]                                                        0C0233E0
start_child(this, 0)                                                                             0C0759C0
program variables: 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C16AD20`

### D2S_Interrupt

**Opens** `0C16C4A0`, see [hardware/README.md](hardware/README.md) (measured up to the point where it needs something real)

```
debug_text("[INTERRUPT START]\n")                                                                0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
bundle_format_abi(local, "/driveA/model/interrupt/interrupt%02d_pol")                            0C226980
bundle_format_abi(local, "/driveA/model/interrupt/interrupt%02d_tex")                            0C226980
this[80] = new iSprPol(local, local, 0)                                                          0C145420
    reads /driveA/model/interrupt/interrupt02, models or pictures
format_signed_quotient(2, 6)                                                                     0C2223B8
interrupt_capture_texture(this)                                                                  0C16C720
afterwards: this[84] = 7F5A5A5A, this[92] = 2, this[336] = 1
program variables: 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C16C8C0`, see [hardware/README.md](hardware/README.md)

```
delete this[80] (iSprite)                                                                        0C1456C0
sprite_texture_release(0)                                                                        0C1F5520
afterwards: this[80] = 0
program variables: 0C2F4BC0 = 1
```

### D2S_SelChallenge

**Opens** `0C16F2E0`, see [versus/opening.h](versus/opening.h)

```
challenge_base_initialize(this)                                                                  0C1685A0
    reads /driveA/model/cardcheck/cardfont_k, models or pictures
    reads /driveA/model/cardcheck/cardfont, models or pictures
    reads /driveA/model/cardcheck/cardfont_h, models or pictures
    reads /driveA/model/cardcheck/cardfont_a, models or pictures
this[1724] = new iBoundSelect2(2, 0)                                                             0C09C200
this[1728] = new iSelRemain(0, 1)                                                                0C110580
configuration() -> 64 bytes                                                                      0C04FCC0
number() -> 1279                                                                                 0C1929C0
set_menu_clock(1279)                                                                             0C1346A0
set(8)                                                                                           0C16D440
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[460] = 1, this[464] = 15, this[484] = 18, this[488] = 0C31C9C8, this[524] = 1, this[1604] = 3.36, this[1608] = -2.08, this[1616] = 3.36, this[1620] = -2.9, this[1632] = -1.46
program variables: 0C2F4B70 = 64 bytes, 0C320038 = 256
```

**Closes** `0C16F9E0`

```
challenge_base_release(this)                                                                     0C169800
delete this[1724]                                                                                0C09C4C0
delete this[1728]                                                                                0C110F40
debug_text("SUGI CHALLENGE FREE---------------------\n")                                         0C055D60
afterwards: this[456] = 0, this[500] = 0, this[504] = 0, this[508] = 0, this[528] = 0, this[532] = 0, this[536] = 0, this[540] = 0, this[544] = 0, this[548] = 0, this[552] = 0, this[556] = 0, this[560] = 0, this[564] = 0, this[568] = 0, this[572] = 0, this[576] = 0, this[580] = 0, this[584] = 0, this[588] = 0, this[592] = 0, this[596] = 0, this[600] = 0, this[604] = 0, this[608] = 0, this[612] = 0, this[616] = 0, this[620] = 0, this[624] = 0, this[628] = 0, this[632] = 0, this[636] = 0, this[640] = 0, this[644] = 0, this[648] = 0, this[652] = 0, this[660] = 0, this[668] = 0, this[680] = 0, this[684] = 0, this[688] = 0, this[692] = 0, this[696] = 0, this[700] = 0, this[704] = 0, this[708] = 0, this[712] = 0, this[716] = 0, this[720] = 0, this[724] = 0, this[728] = 0, this[732] = 0, this[736] = 0, this[740] = 0, this[744] = 0, this[748] = 0, this[752] = 0, this[756] = 0, this[760] = 0, this[764] = 0, and 19 more
```

### D2S_SelColor

**Opens** `0C1703C0`, see [story/opening.h](story/opening.h)

```
selection_screen_view_initialize(this + 96)                                                      0C112BA0
debug_text("D2S_SelColor:Init\n")                                                                0C055D60
number()                                                                                         0C1926A0
set_menu_clock(3279)                                                                             0C1346A0
view_provider_clear(this[428])                                                                   0C0A7D00
camera_manager_initialize(this[428], this + 148, local)                                          0C0A8580
this[456] = new iSelShiftLever(200.0, -300.0, -2.45, 0.345)                                      0C112FA0
    reads /driveA/model/shift/shift, models or pictures
number() -> 15                                                                                   0C192560
this[480] = new iFader()                                                                         0C0C4F60
this[492] = new iBoundSelect2(2, 0)                                                              0C09C200
model_table_select(0, 3)                                                                         0C05A8E0
this[452] = new iSelDispCar(1, 0, 0, 32.0)                                                       0C10F220
this[536] = new iSelRemain(0, 1)                                                                 0C110580
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[468] = 15, this[472] = 1, this[532] = 1
program variables: 0C2F4B9C = this[456][0] + 16, 0C2F4BA8 = this[456][0] + 16, 0C31CE34 = 3279
```

**Closes** `0C171300`

```
delete this[536]                                                                                 0C110F40
delete this[452]                                                                                 0C10F3A0
delete this[456] (iSelShiftLever)                                                                0C113620
delete this[492]                                                                                 0C09C4C0
delete this[480]                                                                                 0C0C5180
debug_text("D2S_SelColor:Exit\n")                                                                0C055D60
afterwards: this[452] = 0, this[456] = 0, this[480] = 0, this[492] = 0, this[536] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### D2S_SelPreWait

**Opens** `0C175B60`

```
selection_screen_view_initialize(this + 96)                                                      0C112BA0
set_menu_clock(1800)                                                                             0C1346A0
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0
program variables: 0C31CE34 = 1800
```

**Closes** `0C175DA0`

### D2S_SelReceive

**Opens** `0C171E20`, see [versus/opening.h](versus/opening.h)

```
selection_screen_view_initialize(this + 96)                                                      0C112BA0
configuration() -> 64 bytes                                                                      0C04FCC0
number() -> 1279                                                                                 0C1929E0
set_menu_clock(1279)                                                                             0C1346A0
view_provider_clear(this[428])                                                                   0C0A7D00
camera_manager_initialize(this[428], this + 148, local)                                          0C0A8580
node_initialize(iSelCell[0][4][0]) -> iSelCell[0][4][0]                                          0C021D00
resource_member_construct(iSelCell[0][4][0] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[0][4][0], 43, 1) -> iSelCell[0][4][0]                                    0C1291C0
node_initialize(iSelCell[4][0][4]) -> iSelCell[4][0][4]                                          0C021D00
resource_member_construct(iSelCell[4][0][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][0][4], 44, 1) -> iSelCell[4][0][4]                                    0C1291C0
number() -> 15                                                                                   0C192560
this[464] = new iFader()                                                                         0C0C4F60
this[476] = new iBoundSelect2(2, 0)                                                              0C09C200
this[488] = new iSelRemain(0, 1)                                                                 0C110A60
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[452] = 15, this[456] = 1
program variables: 0C2F4B70 = 64 bytes
```

**Closes** `0C172D80`

```
delete this[488]                                                                                 0C110F40
delete this[476]                                                                                 0C09C4C0
delete this[464]                                                                                 0C0C5180
afterwards: this[464] = 0, this[476] = 0, this[488] = 0
```

### D2S_SelSubChallenge

**Opens** `0C173D20`, see [devtools/README.md](devtools/README.md)

```
selection_sub_initialize(this)                                                                   0C11B560
    reads /driveA/sprite/select/select_spr.bin.nz
    reads /driveA/sprite/select/select_rip.tbl
    reads /driveA/sprite/select/select_rip.bin.nz
    reads /driveA/model/select/select, models or pictures
this[116] = new iSprPol("/driveA/model/cardcheck/cardcheck_pol", "/driveA/model/cardcheck/cardcheck_tex", 0) 0C145420
    reads /driveA/model/cardcheck/cardcheck, models or pictures
this[128] = new iSprPol("/driveA/model/cardcheck_car/cardcheck_car_pol", "/driveA/model/cardcheck_car/cardcheck_car_tex", 0) 0C145420
    reads /driveA/model/cardcheck_car/cardcheck_car, models or pictures
this[120] = new iSprPol("/driveA/model/selchallenge/selchallenge_pol", "/driveA/model/selchallenge/selchallenge_tex", 0) 0C145420
    reads /driveA/model/selchallenge/selchallenge, models or pictures
this[124] = new iSprPol("/driveA/model/interrupt/intr_end_pol", "/driveA/model/interrupt/intr_end_tex", 0) 0C145420
    reads /driveA/model/interrupt/intr_end, models or pictures
D2S_SelChallenge = new D2S_SelChallenge(0, this[104][44], this[116])                             0C16EC80
card_reader_enabled()                                                                            0C0B0AE0
add_last(this, D2S_SelChallenge + 44) -> D2S_SelChallenge + 44                                   0C0233E0
selection_sub_jump_check(this)                                                                   0C11BB20
sound_load_current_stream(0)                                                                     0C141EC0
afterwards: this[4] = D2S_SelChallenge + 44, this[16] = D2S_SelChallenge + 44, this[36] = D2S_SelChallenge + 44, this[96] = 0, this[112] = 0
program variables: 0C2F4B70 = 64 bytes, 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C174520`, see [devtools/README.md](devtools/README.md)

```
delete this[116] (iSprite)                                                                       0C1456C0
delete this[128] (iSprite)                                                                       0C1456C0
delete this[120] (iSprite)                                                                       0C1456C0
delete this[124] (iSprite)                                                                       0C1456C0
selection_sub_base_exit(this)                                                                    0C11BA00
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1, this[100] = 0, this[104] = 0, this[112] = 1, this[116] = 0, this[120] = 0, this[124] = 0, this[128] = 0
```

### D2S_SelSubReceive

**Opens** `0C1749A0`, see [devtools/README.md](devtools/README.md)

```
selection_sub_initialize(this)                                                                   0C11B560
    reads /driveA/sprite/select/select_spr.bin.nz
    reads /driveA/sprite/select/select_rip.tbl
    reads /driveA/sprite/select/select_rip.bin.nz
    reads /driveA/model/select/select, models or pictures
this[116] = new iSprPol("/driveA/model/selreceive/selreceive_pol", "/driveA/model/selreceive/selreceive_tex", 0) 0C145420
    reads /driveA/model/selreceive/selreceive, models or pictures
D2S_SelReceive = new D2S_SelReceive(1, this[104], this[116])                                     0C171460
card_reader_enabled()                                                                            0C0B0AE0
add_last(this, D2S_SelReceive + 44) -> D2S_SelReceive + 44                                       0C0233E0
selection_sub_jump_check(this)                                                                   0C11BB20
sound_load_current_stream(0)                                                                     0C141EC0
afterwards: this[4] = D2S_SelReceive + 44, this[16] = D2S_SelReceive + 44, this[36] = D2S_SelReceive + 44, this[96] = 0, this[112] = 0
program variables: 0C2F4B70 = 64 bytes, 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C174D20`, see [devtools/README.md](devtools/README.md)

```
delete this[116] (iSprite)                                                                       0C1456C0
selection_sub_base_exit(this)                                                                    0C11BA00
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1, this[100] = 0, this[104] = 0, this[112] = 1, this[116] = 0
```

### D2S_SelSubWait

**Opens** `0C1735E0`, see [devtools/README.md](devtools/README.md)

```
selection_sub_initialize(this)                                                                   0C11B560
    reads /driveA/sprite/select/select_spr.bin.nz
    reads /driveA/sprite/select/select_rip.tbl
    reads /driveA/sprite/select/select_rip.bin.nz
    reads /driveA/model/select/select, models or pictures
D2S_SelPreWait = new D2S_SelPreWait(0)                                                           0C175580
add_last(this, D2S_SelPreWait + 44) -> D2S_SelPreWait + 44                                       0C0233E0
D2S_SelWait = new D2S_SelWait(1, this[104][44])                                                  0C175DC0
add_last(this, D2S_SelWait + 44) -> D2S_SelWait + 44                                             0C0233E0
selection_sub_jump_check(this)                                                                   0C11BB20
sound_load_current_stream(0)                                                                     0C141EC0
afterwards: this[4] = D2S_SelPreWait + 44, this[16] = D2S_SelWait + 44, this[36] = D2S_SelPreWait + 44, this[96] = 0, this[112] = 0
program variables: 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C173980`, see [devtools/README.md](devtools/README.md)

```
selection_sub_base_exit(this)                                                                    0C11BA00
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1, this[100] = 0, this[104] = 0, this[112] = 1
```

### D2S_SelWait

**Opens** `0C1763A0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text("D2S_SelWait::Init()\n")                                                              0C055D60
selection_screen_view_initialize(this + 96)                                                      0C112BA0
view_provider_clear(this[428])                                                                   0C0A7D00
camera_manager_initialize(this[428], this + 148, local)                                          0C0A8580
this[472] = new iFader()                                                                         0C0C4F60
loading_picture(7) -> this[440]                                                                  0C16CD80
    reads /driveA/model/loading/load07, models or pictures
this[444] = new iSprPol("/driveA/model/loading/loadwait_pol", "/driveA/model/loading/loadwait_tex", 0) 0C145420
    reads /driveA/model/loading/loadwait, models or pictures
loading_common_sprite() -> this[448]                                                             0C16D020
    reads /driveA/model/loading/loadcmn, models or pictures
view_data_initialize(this + 484)                                                                 0C1D0940
debug_text("D2S_SelWait::Init() : spr1 = %p, spr2 = %p\n") -> this                               0C055D60
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[460] = 15, this[464] = 1, this[484] = -32, this[492] = 0D000020, this[500] = 0D000020, this[516] = 00FEEFA0, this[520] = 0D000000, this[524] = local, this[528] = 0D000000, this[532] = local, this[548] = -32, this[556] = 0D000020, this[564] = 0D000020, this[580] = 00FEEFA0, this[584] = 0D000000, this[588] = local, this[592] = 0D000000, this[596] = local, this[616] = 480.0, this[624] = 640.0, this[628] = 0.01, this[632] = 10000.0, this[636] = 8192, this[644] = 80000000, this[648] = 640.0, this[652] = 480.0, this[656] = 1.0, this[660] = 1.0, this[664] = 0.4142136, this[668] = 1.333333, this[672] = 0.75, this[680] = -0.9238795, this[684] = -0.3826834, this[692] = 0.9238795, this[696] = -0.3826834, this[700] = 0.87537, this[708] = -0.4834535, this[712] = -0.87537, this[720] = -0.4834535
program variables: 0C320034 = 7, 0C37C74C = 1
```

**Closes** `0C176AA0`

```
delete this[472]                                                                                 0C0C5180
delete this[440] (iSprite)                                                                       0C1456C0
delete this[444] (iSprite)                                                                       0C1456C0
delete this[448] (iSprite)                                                                       0C1456C0
afterwards: this[440] = 0, this[444] = 0, this[448] = 0, this[472] = 0
```

### D2S_VersusContinue

**Opens** `0C178360`, see [versus/opening.h](versus/opening.h)

```
debug_text("[ CONTINUE (TA) ]\n")                                                                0C055D60
sequence_noop(this) -> 520                                                                       0C023700
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
view_data_initialize(this + 252)                                                                 0C1D0940
this[92] = new iSprSpr("/driveA/sprite/continue/continue_spr", "/driveA/sprite/continue/continue_rip") 0C143BA0
    reads /driveA/sprite/continue/continue_spr.bin.nz
    reads /driveA/sprite/continue/continue_rip.tbl
    reads /driveA/sprite/continue/continue_rip.bin.nz
this[96] = new iSprPol("/driveA/model/continue/continue_pol", "/driveA/model/continue/continue_tex", 0) 0C145420
    reads /driveA/model/continue/continue, models or pictures
this[100] = new iSprPol("/driveA/model/loading/loadwait_pol", "/driveA/model/loading/loadwait_tex", 0) 0C145420
    reads /driveA/model/loading/loadwait, models or pictures
this[104] = new iSprPol("/driveA/model/interrupt/intr_end_pol", "/driveA/model/interrupt/intr_end_tex", 0) 0C145420
    reads /driveA/model/interrupt/intr_end, models or pictures
this[108] = new iSprPol("/driveA/model/select/select_pol", "/driveA/model/select/select_tex", 0) 0C145420
    reads /driveA/model/select/select, models or pictures
this[112] = new krBoundSelect(2, 0, 0)                                                           0C1B3800
this[120] = new AFader(0, 0, 1)                                                                  0C04BAE0
sprite_polygon_position(this[96], 12) -> local                                                   0C1466E0
vector_copy(local, local)                                                                        0C229420
sprite_polygon_set_position(this[96], 12) -> 144                                                 0C146720
this[116] = new iSelRemain(this[108], 1)                                                         0C110580
three_channel_snapshot(0C2FC494) -> 3                                                            0C0D4260
ask_for(0, 1)                                                                                    0C202B20
continue_credit_snapshot(this + 140) -> 28                                                       0C2029E0
coins_missing(1)                                                                                 0C156C40
number() -> 879                                                                                  0C192900
set_menu_clock(879) -> 879                                                                       0C1346A0
this[496] = new ATenjijo(0)                                                                      0C077C80
    reads /driveA/model/selcrs2/selcrs2, models or pictures
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
this[504] = new iCoinDisp(this[96], 14, 24, 0.3, 0)                                              0C113920
on(4)                                                                                            0C16D1E0
afterwards: this[252] = -32, this[260] = 0D000020, this[268] = 0D000020, this[284] = 00FEEFA0, this[288] = 0D000000, this[292] = local, this[296] = 0D000000, this[300] = local, this[316] = -32, this[324] = 0D000020, this[332] = 0D000020, this[348] = 00FEEFA0, this[352] = 0D000000, this[356] = local, this[360] = 0D000000, this[364] = local, this[384] = 480.0, this[392] = 640.0, this[396] = 0.01, this[400] = 10000.0, this[404] = 8192, this[412] = 80000000, this[416] = 640.0, this[420] = 480.0, this[424] = 1.0, this[428] = 1.0, this[432] = 0.4142136, this[436] = 1.333333, this[440] = 0.75, this[448] = -0.9238795, this[452] = -0.3826834, this[460] = 0.9238795, this[464] = -0.3826834, this[468] = 0.87537, this[476] = -0.4834535, this[480] = -0.87537, this[488] = -0.4834535, this[516] = 0
program variables: 0C2F4B9C = this[496][4] + 16, 0C2F4BA8 = this[496][8][816] + 16, 0C2F4BC4 = 1, 0C31CE34 = 879, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C179CE0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
delete this[504]                                                                                 0C113E20
delete this[92] (iSprite)                                                                        0C143EC0
delete this[96] (iSprite)                                                                        0C1456C0
delete this[100] (iSprite)                                                                       0C1456C0
delete this[104] (iSprite)                                                                       0C1456C0
delete this[108] (iSprite)                                                                       0C1456C0
delete this[112]                                                                                 0C1B3960
delete this[120]                                                                                 0C04BD60
delete this[116]                                                                                 0C110F40
delete this[496]                                                                                 0C0785A0
sequence_noop(this)                                                                              0C023740
debug_text("[ CONTINUE ]\n")                                                                     0C055D60
afterwards: this[92] = 0, this[96] = 0, this[100] = 0, this[104] = 0, this[108] = 0, this[112] = 0, this[116] = 0, this[120] = 0, this[496] = 0, this[504] = 0, this[516] = 1
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### D2S_VersusEnemyInfo

**Opens** `0C17ABA0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
challenge_base_initialize(this + 84)                                                             0C1685A0
    reads /driveA/model/cardcheck/cardfont_k, models or pictures
    reads /driveA/model/cardcheck/cardfont, models or pictures
    reads /driveA/model/cardcheck/cardfont_h, models or pictures
    reads /driveA/model/cardcheck/cardfont_a, models or pictures
number() -> 1279                                                                                 0C1929C0
set_menu_clock(1279)                                                                             0C1346A0
afterwards: this[384] = 12288, this[412] = 0.6681786, this[428] = -0.8314697, this[432] = -0.5555702, this[440] = 0.8314697, this[444] = -0.5555702, this[448] = 0.7466614, this[456] = -0.6652043, this[460] = -0.7466614, this[468] = -0.6652043, this[472] = 5, this[476] = 14, this[480] = 1, this[484] = 2, this[492] = 0, this[544] = 1, this[548] = 15, this[568] = 18, this[572] = 0C31C9C8, this[608] = 1, this[1680] = 0.8, this[1684] = 0.001, this[1688] = 3.36, this[1692] = -1.28, this[1700] = 3.36, this[1704] = -1.3, this[1716] = -1.46
```

**Closes** `0C17AD00`, see [sequence/STARTS.md](sequence/STARTS.md)

```
challenge_base_release(this + 84)                                                                0C169800
debug_text("SUGI VersusEnemyInfo FREE---------------------\n")                                   0C055D60
afterwards: this[540] = 0, this[584] = 0, this[588] = 0, this[592] = 0, this[612] = 0, this[616] = 0, this[620] = 0, this[624] = 0, this[628] = 0, this[632] = 0, this[636] = 0, this[640] = 0, this[644] = 0, this[648] = 0, this[652] = 0, this[656] = 0, this[660] = 0, this[664] = 0, this[668] = 0, this[672] = 0, this[676] = 0, this[680] = 0, this[684] = 0, this[688] = 0, this[692] = 0, this[696] = 0, this[700] = 0, this[704] = 0, this[708] = 0, this[712] = 0, this[716] = 0, this[720] = 0, this[724] = 0, this[728] = 0, this[732] = 0, this[736] = 0, this[744] = 0, this[752] = 0, this[764] = 0, this[768] = 0, this[772] = 0, this[776] = 0, this[780] = 0, this[784] = 0, this[788] = 0, this[792] = 0, this[796] = 0, this[800] = 0, this[804] = 0, this[808] = 0, this[812] = 0, this[816] = 0, this[820] = 0, this[824] = 0, this[828] = 0, this[832] = 0, this[836] = 0, this[840] = 0, this[844] = 0, this[848] = 0, and 17 more
```

### D2S_VersusLoserWait

**Opens** `0C17A1A0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
debug_text("[ LOSER WAIT (TA) ]\n")                                                              0C055D60
sequence_noop(this)                                                                              0C023700
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
view_data_initialize(this + 124)                                                                 0C1D0940
loading_picture(4) -> this[84]                                                                   0C16CD80
    reads /driveA/model/loading/load04, models or pictures
this[88] = new iSprPol("/driveA/model/loading/loadwait_pol", "/driveA/model/loading/loadwait_tex", 0) 0C145420
    reads /driveA/model/loading/loadwait, models or pictures
loading_common_sprite() -> this[92]                                                              0C16D020
    reads /driveA/model/loading/loadcmn, models or pictures
this[116] = new iFader()                                                                         0C0C4F60
view_data_initialize(this + 124)                                                                 0C1D0940
afterwards: this[104] = 15, this[108] = 1, this[256] = 480.0, this[264] = 640.0, this[268] = 0.01, this[272] = 10000.0, this[276] = 8192, this[284] = 80000000, this[288] = 640.0, this[292] = 480.0, this[296] = 1.0, this[300] = 1.0, this[304] = 0.4142136, this[308] = 1.333333, this[312] = 0.75, this[320] = -0.9238795, this[324] = -0.3826834, this[332] = 0.9238795, this[336] = -0.3826834, this[340] = 0.87537, this[348] = -0.4834535, this[352] = -0.87537, this[360] = -0.4834535
program variables: 0C320034 = 4, 0C37C74C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C17A6A0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
delete this[84] (iSprite)                                                                        0C1456C0
delete this[88] (iSprite)                                                                        0C1456C0
delete this[92] (iSprite)                                                                        0C1456C0
delete this[116]                                                                                 0C0C5180
sequence_noop(this)                                                                              0C023740
afterwards: this[84] = 0, this[88] = 0, this[92] = 0, this[116] = 0
```

### D2S_VersusResult

**Opens** `0C17AD80`

```
afterwards: this[28] = 1
```

**Closes** `0C177900`

```
iResult2DVisit = new iResult2DVisit()                                                            0C0EE600
    reads /driveA/model/result/result, models or pictures
```

### HBunta

**Opens** `0C185B00`

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
start_child(this, 0)                                                                             0C0759C0
debug_text("[BUNTA START]\n")                                                                    0C055D60
this[88] = 64 bytes of memory
set(1)                                                                                           0C16D440
program variables: 0C320038 = 2, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C185F60`

```
routine(this[88])                                                                                0C22B2A0
close_all(this)                                                                                  0C075A60
debug_text("[BUNTA END]\n")                                                                      0C055D60
afterwards: this[88] = 0
```

### hBuntaLost

**Opens** `0C182A60`, see [bunta/bunta.h](bunta/bunta.h)

```
visit_result_setup(this)                                                                         0C0EF620
    reads /driveA/sound/pack/PACK21.bin.nz
    reads /driveA/sprite/continue/continue_spr.bin.nz
    reads /driveA/sprite/continue/continue_rip.tbl
    reads /driveA/sprite/continue/continue_rip.bin.nz
    reads /driveA/model/v3sK17continue/v3sK17continue, models or pictures
    reads /driveA/model/continue/continue, models or pictures
place_of_bunta_talk(this[80], 32, 0, 0)                                                          0C0F88C0
    reads /driveA/model/rival/r_bunta_challenge/rival_bunta_challenge, models or pictures
    reads /driveA/model/rival_bg/bg00/rival_bg00nf, models or pictures
    reads /driveA/model/rival_scene/rival_scene, models or pictures
debug_text("bunta sceneid : %d blv %d\n")                                                        0C055D60
sound_load_current_stream(35) -> 1                                                               0C141EC0
    reads /driveA/sound/pack/AFTER_W.bin.nz
routine(64 bytes) -> 1                                                                           0C142FC0
afterwards: this[252] = -32, this[260] = 0D000020, this[268] = 0D000020, this[284] = 00FEEFA0, this[288] = 0D000000, this[292] = local, this[296] = 0D000000, this[300] = local, this[316] = -32, this[324] = 0D000020, this[332] = 0D000020, this[348] = 00FEEFA0, this[352] = 0D000000, this[356] = local, this[360] = 0D000000, this[364] = local, this[384] = 480.0, this[392] = 640.0, this[396] = 0.01, this[400] = 10000.0, this[404] = 8192, this[412] = 80000000, this[416] = 640.0, this[420] = 480.0, this[424] = 1.0, this[428] = 1.0, this[432] = 0.4142136, this[436] = 1.333333, this[440] = 0.75, this[448] = -0.9238795, this[452] = -0.3826834, this[460] = 0.9238795, this[464] = -0.3826834, this[468] = 0.87537, this[476] = -0.4834535, this[480] = -0.87537, this[488] = -0.4834535
program variables: 0C2F4BC0 = 1, 0C31AC6C = 4, 0C31AC70 = 6.472778, 0C31AC74 = 3.699036, 0C31AC78 = 0.0005, 0C31AC7C = 5.497742, 0C31AC80 = 1.744995, 0C31AC84 = 0.00045, 0C31AC88 = 3.875885, 0C31AC8C = 0.8187866, 0C31AC90 = 0.0005, 0C31AC94 = -1.661682, 0C31AC98 = -1.443787, 0C31AC9C = 0.00045, 0C31ACA0 = -4.496613, 0C31ACA4 = 3.269043, and 594 more up to 0C37F144
```

**Closes** `0C0F07C0`

```
delete this[496]                                                                                 0C113E20
delete this[84]                                                                                  0C09C4C0
delete this[100]                                                                                 0C0C5180
delete this[92] (iSprite)                                                                        0C143EC0
delete this[96] (iSprite)                                                                        0C1456C0
delete this[516] (iSprite)                                                                       0C1456C0
delete this[508]                                                                                 0C1B8120
delete this[512]                                                                                 0C1B8120
delete this[80]                                                                                  0C0F86E0
afterwards: this[80] = 0, this[84] = 0, this[92] = 0, this[96] = 0, this[100] = 0, this[496] = 0, this[508] = 0, this[512] = 0, this[516] = 0
```

### HBuntaSelCrs

**Opens** `0C183CE0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
ui_list_initialize_once(this[500])                                                               0C1BBC00
selection_screen_view_initialize(this + 96)                                                      0C112BA0
this[452] = new iFader()                                                                         0C0C4F60
number() -> 8                                                                                    0C1347A0
this[476] = new krBoundSelect(8, 0, 1)                                                           0C1B3800
number() -> 1679                                                                                 0C192860
set_menu_clock(1679) -> 1679                                                                     0C1346A0
bunta_menu_course(0, 0)                                                                          0C1347C0
course_sound_selection(0, 1)                                                                     0C191D60
routine(this[472], 0, 0) -> this[472]                                                            0C113F60
three_channel_snapshot(0C2FC494) -> 3                                                            0C0D4260
iSndMgr::ChangeSndSeq(1)                                                                         0C1416A0
    reads /driveA/sound/pack/PACK21.bin.nz
sound_load_current_stream(1) -> 1                                                                0C141EC0
    reads /driveA/sound/pack/SELECT.bin.nz
routine(64 bytes) -> 1                                                                           0C142FC0
debug_text("usami d2h_buntaselcrs.cc HBuntaSelCrs::Init crsmdlid = %d\n") -> 1                   0C055D60
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[440] = 8, this[456] = 15, this[460] = 1
program variables: 0C31CE34 = 1679, 0C31DE08 = 64 bytes, 0C31DE0C = 32 bytes, 0C31DE58 = 1
```

**Closes** `0C184780`, see [panels3d/README.md](panels3d/README.md)

```
debug_text("moromoroobj clear.\n") -> 1                                                          0C055D60
delete this[500]                                                                                 0C1BBB80
delete this[476]                                                                                 0C1B3960
delete this[452]                                                                                 0C0C5180
release_only(this[472], 3)                                                                       0C113FE0
afterwards: this[452] = 0, this[472] = 0, this[476] = 0, this[500] = 0
```

### hBuntaWon

**Opens** `0C182760`, see [bunta/bunta.h](bunta/bunta.h)

```
visit_result_setup(this)                                                                         0C0EF620
    reads /driveA/sound/pack/PACK21.bin.nz
    reads /driveA/sprite/continue/continue_spr.bin.nz
    reads /driveA/sprite/continue/continue_rip.tbl
    reads /driveA/sprite/continue/continue_rip.bin.nz
    reads /driveA/model/v3sK17continue/v3sK17continue, models or pictures
    reads /driveA/model/continue/continue, models or pictures
place_of_bunta_talk(this[80], 16, 0, 0)                                                          0C0F88C0
    reads /driveA/model/rival/r_bunta_challenge/rival_bunta_challenge, models or pictures
    reads /driveA/model/rival_bg/bg00/rival_bg00nf, models or pictures
    reads /driveA/model/rival_scene/rival_scene, models or pictures
debug_text("bunta level %d\n")                                                                   0C055D60
sound_load_current_stream(34) -> 1                                                               0C141EC0
    reads /driveA/sound/pack/AFTER_L.bin.nz
routine(64 bytes) -> 1                                                                           0C142FC0
afterwards: this[252] = -32, this[260] = 0D000020, this[268] = 0D000020, this[284] = 00FEEFA0, this[288] = 0D000000, this[292] = local, this[296] = 0D000000, this[300] = local, this[316] = -32, this[324] = 0D000020, this[332] = 0D000020, this[348] = 00FEEFA0, this[352] = 0D000000, this[356] = local, this[360] = 0D000000, this[364] = local, this[384] = 480.0, this[392] = 640.0, this[396] = 0.01, this[400] = 10000.0, this[404] = 8192, this[412] = 80000000, this[416] = 640.0, this[420] = 480.0, this[424] = 1.0, this[428] = 1.0, this[432] = 0.4142136, this[436] = 1.333333, this[440] = 0.75, this[448] = -0.9238795, this[452] = -0.3826834, this[460] = 0.9238795, this[464] = -0.3826834, this[468] = 0.87537, this[476] = -0.4834535, this[480] = -0.87537, this[488] = -0.4834535
program variables: 0C2F4BC0 = 1, 0C31AC6C = 2, 0C31AC70 = 6.472778, 0C31AC74 = 3.699036, 0C31AC78 = 0.0005, 0C31AC7C = 5.497742, 0C31AC80 = 1.744995, 0C31AC84 = 0.00045, 0C31AC88 = 3.875885, 0C31AC8C = 0.8187866, 0C31AC90 = 0.0005, 0C31AC94 = -1.661682, 0C31AC98 = -1.443787, 0C31AC9C = 0.00045, 0C31ACA0 = -4.496613, 0C31ACA4 = 3.269043, and 594 more up to 0C37F144
```

**Closes** `0C0F07C0`

```
delete this[496]                                                                                 0C113E20
delete this[84]                                                                                  0C09C4C0
delete this[100]                                                                                 0C0C5180
delete this[92] (iSprite)                                                                        0C143EC0
delete this[96] (iSprite)                                                                        0C1456C0
delete this[516] (iSprite)                                                                       0C1456C0
delete this[508]                                                                                 0C1B8120
delete this[512]                                                                                 0C1B8120
delete this[80]                                                                                  0C0F86E0
afterwards: this[80] = 0, this[84] = 0, this[92] = 0, this[96] = 0, this[100] = 0, this[496] = 0, this[508] = 0, this[512] = 0, this[516] = 0
```

### HLecture

**Opens** `0C18ACE0`, see [time_attack/opening.h](time_attack/opening.h)

```
debug_text("[ LECTURE SEQ START ]\n")                                                            0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
three_channel_snapshot(0C2FC494) -> 3                                                            0C0D4260
view_data_initialize(this + 160)                                                                 0C1D0940
view_apply(this + 160)                                                                           0C1D0880
this[92] = new iSprPol("/driveA/model/lecture/lecture_pol", "/driveA/model/lecture/lecture_tex", 0) 0C145420
    reads /driveA/model/lecture/lecture, models or pictures
bundle_format_abi(local, "/driveA/model/lecmap/%s_pol")                                          0C226980
bundle_format_abi(local, "/driveA/model/lecmap/%s_tex")                                          0C226980
this[96] = new iSprPol(local, local, 0)                                                          0C145420
    reads /driveA/model/lecmap/lecmap_myogi, models or pictures
this[84] = new iSelObj("/driveA/model/select/select_pol", "/driveA/model/select/select_tex", "/driveA/sprite/select/select_spr") 0C1288A0
    reads /driveA/sprite/select/select_spr.bin.nz
    reads /driveA/sprite/select/select_rip.tbl
    reads /driveA/sprite/select/select_rip.bin.nz
    reads /driveA/model/select/select, models or pictures
forward_field_44(this[84], 8192)                                                                 0C128EC0
sprite_grid_from_selection(this[88], this[84], 45) -> this[88]                                   0C112DC0
this[128] = new iFader()                                                                         0C0C4F60
this[100] = new iSelRemain(this[84], 1)                                                          0C110A60
lecture_initialize(this)                                                                         0C18B760
mark_mistakes(this)                                                                              0C18D140
lesson_kind(this, 0)                                                                             0C18BB80
number() -> 1679                                                                                 0C192A20
set_menu_clock(1679) -> 1679                                                                     0C1346A0
lay_out_value(this, 0)                                                                           0C18BBE0
lecture_first_percentage(this, 0)                                                                0C18BD80
lecture_second_percentage(this, 0)                                                               0C18BDC0
draw_driven_lines(this)                                                                          0C18D6A0
lecture_point_count(this, 0)                                                                     0C18BFE0
lecture_last_count(this, 0)                                                                      0C18C020
marked_as_faster(this)                                                                           0C18C1E0
lecture_standalone_time(this)                                                                    0C18C560
lay_out_times(this)                                                                              0C18C940
choose_lesson(this)                                                                              0C18CA60
    reads /driveA/font/alphabet/alphabet_spr.bin.nz
iSndMgr::ChangeSndSeq(1)                                                                         0C1416A0
    reads /driveA/sound/pack/PACK21.bin.nz
sound_load_current_stream(2) -> 1                                                                0C141EC0
    reads /driveA/sound/pack/RESULT.bin.nz
routine(64 bytes) -> 1                                                                           0C142FC0
afterwards: this[108] = "NOT BAD.", this[112] = "GUESS I HAVE TO ADD A NEW CHAPTER", this[116] = "TO MY STREET RACING ANALYSIS.", this[120] = 2, this[132] = 15, this[136] = 1, this[160] = -32, this[168] = 0D000020, this[176] = 0D000020, this[192] = 00FEEFA0, this[196] = 0D000000, this[200] = local, this[204] = 0D000000, this[208] = local, this[224] = 1.81066, this[244] = 2.414213, this[264] = -1.000002, this[280] = -0.02000006, this[284] = 1.0, this[292] = 480.0, this[300] = 640.0, this[304] = 0.01, this[308] = 10000.0, this[312] = 8192, this[320] = 80000000, this[324] = 640.0, this[328] = 480.0, this[332] = 1.0, this[336] = 1.0, this[340] = 0.4142136, this[344] = 1.333333, this[348] = 0.75, this[356] = -0.9238795, this[360] = -0.3826834, this[368] = 0.9238795, this[372] = -0.3826834, this[376] = 0.87537, this[384] = -0.4834535, this[388] = -0.87537, this[396] = -0.4834535, this[404] = 0.4142136, this[408] = -0.02416246, this[412] = 2.62, this[416] = 0.43, this[424] = 3, this[440] = -1, this[456] = -1, this[460] = 2.8, this[464] = 0.28, this[472] = 3, this[476] = 2.72, this[480] = 0.28, this[488] = 3, this[492] = 2.69, this[496] = 0.28, this[504] = 23, this[508] = 2.61, this[512] = 0.28, this[520] = 3, this[536] = -1, and 333 more
program variables: 0C31CE34 = 1679, 0C31DE08 = 64 bytes, 0C31DE0C = 32 bytes, 0C31DE58 = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37C778 = 24.81184, 0C37C8A8 = 1.034219, 0C37C8AC = 1.306563, 0C37C8B0 = 661.9, 0C37F144 = 0
```

**Closes** `0C18FBE0`

```
debug_text("[ LECTURE SEQ END ]\n") -> 1                                                         0C055D60
delete this[92] (iSprite)                                                                        0C1456C0
delete this[96] (iSprite)                                                                        0C1456C0
delete this[84]                                                                                  0C128B20
release_only(this[88], 3)                                                                        0C112E40
delete this[128]                                                                                 0C0C5180
delete this[100]                                                                                 0C110F40
delete this[104]                                                                                 0C1CB4E0
afterwards: this[84] = 0, this[88] = 0, this[92] = 0, this[96] = 0, this[100] = 0, this[104] = 0, this[128] = 0
```

### HResultBunta

**Opens** `0C18A760`, see [hardware/README.md](hardware/README.md)

```
choose_offer(this)                                                                               0C06FA00
    reads /driveA/model/result/result, models or pictures
    reads /driveA/model/selcrs2/selcrs2, models or pictures
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
    reads /driveA/sound/pack/PACK21.bin.nz
    reads /driveA/sound/pack/RESULT.bin.nz
afterwards: this[8] = 3000, this[12] = -32, this[20] = 0D000020, this[28] = 0D000020, this[44] = 00FEEFA0, this[48] = 0D000000, this[52] = local, this[56] = 0D000000, this[60] = local, this[76] = -32, this[84] = 0D000020, this[92] = 0D000020, this[108] = 00FEEFA0, this[112] = 0D000000, this[116] = local, this[120] = 0D000000, this[124] = local, this[144] = 480.0, this[152] = 640.0, this[156] = 0.01, this[160] = 10000.0, this[164] = 8192, this[172] = 80000000, this[176] = 640.0, this[180] = 480.0, this[184] = 1.0, this[188] = 1.0, this[192] = 0.4142136, this[196] = 1.333333, this[200] = 0.75, this[208] = -0.9238795, this[212] = -0.3826834, this[220] = 0.9238795, this[224] = -0.3826834, this[228] = 0.87537, this[236] = -0.4834535, this[240] = -0.87537, this[248] = -0.4834535, this[284] = 7FFFFFFF
program variables: 0C2F4B9C = this[264][4] + 16, 0C2F4BA8 = this[268][816] + 16, 0C2F4BC4 = 1, 0C31C9E4 = 3000, 0C31CA34 = 262144, 0C31DE08 = 64 bytes, 0C31DE0C = 32 bytes, 0C31DE58 = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37C778 = 24.81184, 0C37F144 = 0
```

**Closes** `0C18A7A0`, see [hardware/README.md](hardware/README.md)

```
visit_result_release(this)                                                                       0C070FA0
afterwards: this[252] = 0, this[256] = 0, this[260] = 0, this[264] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### HSelectBuntaCrs

**Opens** `0C186400`, see [panels3d/README.md](panels3d/README.md)

```
debug_text("[SELECT COURSE (BUNTA) ]\n")                                                         0C055D60
debug_text("usami_0 d2h_buntasubseq.cc HSelectBuntaCrs::Init\n")                                 0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
debug_text("usami_1 d2h_buntasubseq.cc HSelectBuntaCrs::Init\n")                                 0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
debug_text("usami_2 d2h_buntasubseq.cc HSelectBuntaCrs::Init\n")                                 0C055D60
this[92] = new HBuntaSelCrs(0, 0, 0)                                                             0C1832A0
debug_text("usami_3 d2h_buntasubseq.cc HSelectBuntaCrs::Init\n")                                 0C055D60
HBuntaSelCrs::Init(this[92]) -> 1                                                                0C183CE0
    reads /driveA/sound/pack/PACK21.bin.nz
    reads /driveA/sound/pack/SELECT.bin.nz
debug_text("usami_4 d2h_buntasubseq.cc HSelectBuntaCrs::Init\n") -> 1                            0C055D60
program variables: 0C31CE34 = 1679, 0C31DE08 = 64 bytes, 0C31DE0C = 32 bytes, 0C31DE58 = 1, 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C186680`, see [panels3d/README.md](panels3d/README.md)

```
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("--- appmem %08X\n")                                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("--- sysmem %08X\n")                                                                  0C055D60
bunta_course_child_close(this[92])                                                               0C184780
delete this[92]                                                                                  0C183C20
debug_text("[ SELECT COURSE END ( BUNTA )]\n")                                                   0C055D60
afterwards: this[92] = 0
```

### iADemo

**Opens** `0C0E2560`, see [effects/LIGHT_TRAILS.md](effects/LIGHT_TRAILS.md) (measured up to the point where it needs something real)

```
scene_initialize(this)                                                                           0C0E2240
    reads /driveA/model/course/k_ez/ez, models or pictures
    reads /driveA/model/course/k_ez/ez_etc_f, models or pictures
    reads /driveA/binary/k_ez_colli.bin.nz
    reads /driveA/binary/PATH_ezi_0.bin
    reads /driveA/binary/PATH_ezo_0.bin
    reads /driveA/binary/PATH_ezi_1.bin
    reads /driveA/binary/PATH_ezo_1.bin
    reads /driveA/path/k_ez_path.bin
    reads /driveA/path/k_ez_path_l.bin
    reads /driveA/path/k_ez_path_r.bin
    reads /driveA/env/k_ez1_path_env.bin
    reads /driveA/path/k_ez_sdw.bin
    reads /driveA/model/crow/crow, models or pictures
    reads /driveA/path/k_ez1_crow_fly.bin
    reads /driveA/path/k_ez1_crow_grp.bin
    reads /driveA/path/k_ez_path_gal01.bin
    ... 4 like these ...
    reads /driveA/path/k_ez_path_gal09.bin
    reads /driveA/envtex/y_eff_env_ez_d_t.bin
    reads /driveA/envtex/y_eff_env_ez_d_b.bin
    reads /driveA/envtex/y_eff_env_ez_d_l.bin
    reads /driveA/envtex/y_eff_env_ez_d_r.bin
forward(this, 2, this + 680, local)                                                              0C2223A0
afterwards: this[636] = 1
program variables: 0C2EEF6C = 0C99A8D4, 0C2F4B9C = this[228][332] + 16, 0C2F4BA8 = this[228][1280][8] + 16, 0C37F144 = 0
```

**Closes** `0C0E4740`

```
attract_scene_release(this)                                                                      0C0E4DE0
afterwards: this[228] = 0, this[636] = 0, this[1028] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### iCamAplMgr

**Opens** `0C0B4260`, see [devtools/README.md](devtools/README.md)

```
iSndMgr::ChangeSndSeq(0)                                                                         0C1416A0
program variables: 0C31DE0C = 32 bytes, 0C31DE58 = 0
```

**Closes** `0C0B44E0`, see [devtools/README.md](devtools/README.md)

### iEndingScene

**Opens** `0C0EA9C0`, see [loading/README.md](loading/README.md) (measured up to the point where it needs something real)

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
routine() -> 1                                                                                   0C200B40
iSndMgr::ChangeSndSeq(5)                                                                         0C1416A0
movstr_even_words(local, 0C764968, 18, 0C222372)                                                 0C222372
routine(local, local, 18)                                                                        7F5A5A5A
program variables: 0C31DE0C = 32 bytes, 0C31DE58 = 5, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C0EBDA0`

```
attract_base_member_release(this)                                                                0C0E56E0
```

### iGasStand

**Opens** `0C0D0440`, see [attract/petrol_station.h](attract/petrol_station.h)

```
view_data_initialize(this + 120)                                                                 0C1D0940
this[96] = new iFader()                                                                          0C0C4F60
this[364] = new iSprPol("/driveA/model/gasstand/gasstand_pol", "/driveA/model/gasstand/gasstand_tex", 0) 0C145420
    reads /driveA/model/gasstand/gasstand, models or pictures
sprite_polygon_parameter(this[364], 8192)                                                        0C1458C0
this[368] = new iSprPol("/driveA/model/v3sA00etc/v3sA00etc_pol", "/driveA/model/v3sA00etc/v3sA00etc_tex", 0) 0C145420
    reads /driveA/model/v3sA00etc/v3sA00etc, models or pictures
sprite_polygon_parameter(this[368], 8192)                                                        0C1458C0
sprite_grid_from_sprite(this[376], this[364], 57) -> this[376]                                   0C112E00
this[360] = new enSprite()                                                                       0C1CADC0
    reads /driveA/font/alphabet/alphabet_spr.bin.nz
font_set_fallback_spacing(this[360], 0.5)                                                        0C1CB4C0
afterwards: this[100] = 1, this[104] = 15, this[108] = 0, this[120] = -32, this[128] = 0D000020, this[136] = 0D000020, this[152] = 00FEEFA0, this[156] = 0D000000, this[160] = local, this[164] = 0D000000, this[168] = local, this[184] = -32, this[192] = 0D000020, this[200] = 0D000020, this[216] = 00FEEFA0, this[220] = 0D000000, this[224] = local, this[228] = 0D000000, this[232] = local, this[252] = 480.0, this[260] = 640.0, this[264] = 0.01, this[268] = 10000.0, this[272] = 8192, this[280] = 80000000, this[284] = 640.0, this[288] = 480.0, this[292] = 1.0, this[296] = 1.0, this[300] = 0.4142136, this[304] = 1.333333, this[308] = 0.75, this[316] = -0.9238795, this[320] = -0.3826834, this[328] = 0.9238795, this[332] = -0.3826834, this[336] = 0.87537, this[344] = -0.4834535, this[348] = -0.87537, this[356] = -0.4834535, this[372] = 0C2FBBA4, this[384] = 6.4
```

**Closes** `0C0D0BE0`

```
delete this[360]                                                                                 0C1CB4E0
delete this[364] (iSprite)                                                                       0C1456C0
delete this[368] (iSprite)                                                                       0C1456C0
release_only(this[376], 3)                                                                       0C112E40
delete this[96]                                                                                  0C0C5180
afterwards: this[96] = 0, this[360] = 0, this[364] = 0, this[368] = 0, this[376] = 0
```

### iReplayScene

**Opens** `0C0E8C00`, see [attract/SHOW.md](attract/SHOW.md) (measured up to the point where it needs something real)

```
movstr_even_words(local, 0C63D37C, 18, 0C222372)                                                 0C222372
routine(local, local, 18)                                                                        7F5A5A5A
```

**Closes** `0C0E9200`

```
attract_base_member_release(this)                                                                0C0E56E0
```

### iRivalAfter

**Opens** `0C0EF620`, see [story/screens.cpp](story/screens.cpp)

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
iSndMgr::ChangeSndSeq(2)                                                                         0C1416A0
    reads /driveA/sound/pack/PACK21.bin.nz
this[80] = new iRivalScene()                                                                     0C0F8340
this[508] = new krVertexEditHelper(4)                                                            0C1B7F80
this[512] = new krVertexEditHelper(4)                                                            0C1B7F80
this[92] = new iSprSpr("/driveA/sprite/continue/continue_spr", "/driveA/sprite/continue/continue_rip") 0C143BA0
    reads /driveA/sprite/continue/continue_spr.bin.nz
    reads /driveA/sprite/continue/continue_rip.tbl
    reads /driveA/sprite/continue/continue_rip.bin.nz
this[96] = new iSprPol("/driveA/model/v3sK17continue/v3sK17continue_pol", "/driveA/model/v3sK17continue/v3sK17continue_tex", 0) 0C145420
    reads /driveA/model/v3sK17continue/v3sK17continue, models or pictures
this[516] = new iSprPol("/driveA/model/continue/continue_pol", "/driveA/model/continue/continue_tex", 0) 0C145420
    reads /driveA/model/continue/continue, models or pictures
sprite_polygon_position(this[516], 12) -> local                                                  0C1466E0
vector_copy(local, local)                                                                        0C229420
sprite_polygon_set_position(this[516], 12)                                                       0C146720
this[84] = new iBoundSelect2(2, 0)                                                               0C09C200
this[100] = new iFader()                                                                         0C0C4F60
number() -> 879                                                                                  0C192900
set_menu_clock(879) -> 879                                                                       0C1346A0
three_channel_snapshot(0C2FC494) -> 3                                                            0C0D4260
ask_for(0, 1)                                                                                    0C202B20
coins_missing(1)                                                                                 0C156C40
this[496] = new iCoinDisp(this[516], 14, 24, 0.3, 0)                                             0C113920
movstr_even_words(this + 252, this[80] + 80, 29, 0C222372) -> -0.4834535                         0C222372
set_entry(this[508], 0, -1)                                                                      0C1B81C0
set_entry(this[508], 1, -1)                                                                      0C1B81C0
set_entry(this[508], 2, -1) -> 16                                                                0C1B81C0
set_entry(this[508], 3, -1) -> 24                                                                0C1B81C0
set_entry(this[512], 0, FFCCCCCC)                                                                0C1B81C0
set_entry(this[512], 1, FFCCCCCC)                                                                0C1B81C0
set_entry(this[512], 2, FF000000) -> 16                                                          0C1B81C0
set_entry(this[512], 3, FF000000) -> 24                                                          0C1B81C0
afterwards: this[252] = -32, this[260] = 0D000020, this[268] = 0D000020, this[284] = 00FEEFA0, this[288] = 0D000000, this[292] = local, this[296] = 0D000000, this[300] = local, this[316] = -32, this[324] = 0D000020, this[332] = 0D000020, this[348] = 00FEEFA0, this[352] = 0D000000, this[356] = local, this[360] = 0D000000, this[364] = local, this[384] = 480.0, this[392] = 640.0, this[396] = 0.01, this[400] = 10000.0, this[404] = 8192, this[412] = 80000000, this[416] = 640.0, this[420] = 480.0, this[424] = 1.0, this[428] = 1.0, this[432] = 0.4142136, this[436] = 1.333333, this[440] = 0.75, this[448] = -0.9238795, this[452] = -0.3826834, this[460] = 0.9238795, this[464] = -0.3826834, this[468] = 0.87537, this[476] = -0.4834535, this[480] = -0.87537, this[488] = -0.4834535
program variables: 0C31AC6C = -1, 0C31CE34 = 879, 0C31DE08 = 64 bytes, 0C31DE58 = 2, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C0F07C0`

```
delete this[496]                                                                                 0C113E20
delete this[84]                                                                                  0C09C4C0
delete this[100]                                                                                 0C0C5180
delete this[92] (iSprite)                                                                        0C143EC0
delete this[96] (iSprite)                                                                        0C1456C0
delete this[516] (iSprite)                                                                       0C1456C0
delete this[508]                                                                                 0C1B8120
delete this[512]                                                                                 0C1B8120
delete this[80]                                                                                  0C0F86E0
afterwards: this[80] = 0, this[84] = 0, this[92] = 0, this[96] = 0, this[100] = 0, this[496] = 0, this[508] = 0, this[512] = 0, this[516] = 0
```

### iRivalLost

**Opens** `0C0F1A40`, see [story/screens.h](story/screens.h)

```
visit_result_setup(this)                                                                         0C0EF620
    reads /driveA/sound/pack/PACK21.bin.nz
    reads /driveA/sprite/continue/continue_spr.bin.nz
    reads /driveA/sprite/continue/continue_rip.tbl
    reads /driveA/sprite/continue/continue_rip.bin.nz
    reads /driveA/model/v3sK17continue/v3sK17continue, models or pictures
    reads /driveA/model/continue/continue, models or pictures
card_progress_high_nibble(0)                                                                     0C134500
place_of_talk(this[80], 0, 17, 0)                                                                0C0F8780
    reads /driveA/model/rival_scene/rival_scene, models or pictures
    reads /driveA/model/rival/r_itsuki/rival_itsuki, models or pictures
    reads /driveA/model/rival_bg/bg00/rival_bg00df, models or pictures
sound_load_current_stream(34) -> 1                                                               0C141EC0
    reads /driveA/sound/pack/AFTER_L.bin.nz
routine(64 bytes) -> 1                                                                           0C142FC0
course_was_cleared_before(0, 0)                                                                  0C1342C0
opponent_at(0, 0)                                                                                0C133B40
card_progress_high_nibble(0)                                                                     0C134500
opponent_at(1, 0) -> 3                                                                           0C133B40
card_progress_high_nibble(3)                                                                     0C134500
opponent_at(2, 0) -> 6                                                                           0C133B40
card_progress_high_nibble(6)                                                                     0C134500
opponent_at(3, 0) -> 9                                                                           0C133B40
card_progress_high_nibble(9)                                                                     0C134500
opponent_at(4, 0) -> 18                                                                          0C133B40
card_progress_high_nibble(18)                                                                    0C134500
opponent_at(5, 0) -> 14                                                                          0C133B40
card_progress_high_nibble(14)                                                                    0C134500
course_cleared(0)                                                                                0C134200
afterwards: this[108] = 200, this[252] = -32, this[260] = 0D000020, this[268] = 0D000020, this[284] = 00FEEFA0, this[288] = 0D000000, this[292] = local, this[296] = 0D000000, this[300] = local, this[316] = -32, this[324] = 0D000020, this[332] = 0D000020, this[348] = 00FEEFA0, this[352] = 0D000000, this[356] = local, this[360] = 0D000000, this[364] = local, this[384] = 480.0, this[392] = 640.0, this[396] = 0.01, this[400] = 10000.0, this[404] = 8192, this[412] = 80000000, this[416] = 640.0, this[420] = 480.0, this[424] = 1.0, this[428] = 1.0, this[432] = 0.4142136, this[436] = 1.333333, this[440] = 0.75, this[448] = -0.9238795, this[452] = -0.3826834, this[460] = 0.9238795, this[464] = -0.3826834, this[468] = 0.87537, this[476] = -0.4834535, this[480] = -0.87537, this[488] = -0.4834535
program variables: 0C2F4BC0 = 1, 0C31AC6C = 3, 0C31AC70 = 5.548553, 0C31AC74 = 3.665161, 0C31AC78 = 0.0005, 0C31AC7C = 2.617493, 0C31AC80 = 2.583923, 0C31AC84 = 0.00045, 0C31AC88 = 1.22818, 0C31AC8C = -1.107788, 0C31AC90 = 0.0005, 0C31AC94 = -2.16568, 0C31AC98 = -2.997742, 0C31AC9C = 0.00045, 0C31ACA0 = 4.903564, 0C31ACA4 = -0.8410645, and 596 more up to 0C37F144
```

**Closes** `0C0F07C0`

```
delete this[496]                                                                                 0C113E20
delete this[84]                                                                                  0C09C4C0
delete this[100]                                                                                 0C0C5180
delete this[92] (iSprite)                                                                        0C143EC0
delete this[96] (iSprite)                                                                        0C1456C0
delete this[516] (iSprite)                                                                       0C1456C0
delete this[508]                                                                                 0C1B8120
delete this[512]                                                                                 0C1B8120
delete this[80]                                                                                  0C0F86E0
afterwards: this[80] = 0, this[84] = 0, this[92] = 0, this[96] = 0, this[100] = 0, this[496] = 0, this[508] = 0, this[512] = 0, this[516] = 0
```

### iRivalScene

**Opens** `0C0F8B00`, see [panels/talk_files.h](panels/talk_files.h)

```
this[404] = new iSprPol("/driveA/model/rival_scene/rival_scene_pol", "/driveA/model/rival_scene/rival_scene_tex", 0) 0C145420
    reads /driveA/model/rival_scene/rival_scene, models or pictures
show_picture(this[404], 19)                                                                      0C145920
rival_result_id(0)                                                                               0C1345C0
bundle_format_abi(local, "/driveA/model/rival/r_%s/rival_%s_")                                   0C226980
debug_text("/driveA/model/rival/r_%s/rival_%s_")                                                 0C055D60
strcpy(local, local) -> local                                                                    0C226AA0
string_append(local, "pol") -> local                                                             0C226A00
strcpy(local, local) -> local                                                                    0C226AA0
string_append(local, "tex") -> local                                                             0C226A00
this[392] = new iSprPolDelayed(local, local)                                                     0C145FE0
    reads /driveA/model/rival/r_itsuki/rival_itsuki, models or pictures
get(this[392])                                                                                   0C146760
bundle_format_abi(local, "/driveA/model/rival_bg/bg%02d/rival_bg%02d%c%c_")                      0C226980
strcpy(local, local) -> local                                                                    0C226AA0
string_append(local, "pol") -> local                                                             0C226A00
strcpy(local, local) -> local                                                                    0C226AA0
string_append(local, "tex") -> local                                                             0C226A00
this[400] = new iSprPolDelayed(local, local)                                                     0C145FE0
    reads /driveA/model/rival_bg/bg00/rival_bg00df, models or pictures
routine() -> 16838                                                                               0C1F9E60
format_signed_quotient(16838, 7)                                                                 0C2223B8
debug_text("RVLDAT_CHEER: %d\n") -> 3                                                            0C055D60
bundle_format_abi(local, "/driveA/model/rival/rf%02d/rival_f%02d_")                              0C226980
strcpy(local, local) -> local                                                                    0C226AA0
string_append(local, "pol")                                                                      0C226A00
strcpy(local, local) -> local                                                                    0C226AA0
string_append(local, "tex")                                                                      0C226A00
rival_result_name(0) -> 0C298858                                                                 0C191920
string_append(this + 440, 0C298858) -> this + 440                                                0C226A00
96 bytes = new font_factory_construct("/driveA/font/namekana/namekana_spr", "/driveA/font/namekana/namekana_font", this + 440, 48.0, 48.0, 48.0, 48.0) 0C0C5420
card_error_notice_factory(0) -> this[436]                                                        0C0C5EE0
ifont_set_depth(this[436], -0.1354)                                                              0C0C6540
this[424] = new iRMList(this[392], 0, this[400])                                                 0C0F4660
this[492] = new iTalkObj(0, 0, this[404])                                                        0C0F5F40
visit_presentation_find_first_picture(this[492])                                                 0C0F8160
rival_list_set_picture_number(this[424], 0)                                                      0C0F4B40
rival_list_switch_textures(this[424])                                                            0C0F4BC0
start_palette_select(15, 0)                                                                      0C191A40
afterwards: this[440] = F0C9D0C2, this[444] = F9BCE2C6, this[464] = 2.0, this[468] = 0.2, this[484] = -2.0
program variables: 0C2F4BC0 = 1, 0C31AC6C = 0, 0C31CE44 = 768, 0C37C74C = 1, 0C37C778 = 24.81184
```

**Closes** `0C0FAAC0`

```
debug_text("rival scene exit start\n")                                                           0C055D60
delete this[492]                                                                                 0C0F6740
delete this[436]                                                                                 0C0C6440
delete this[424]                                                                                 0C0F4AA0
delete this[404] (iSprite)                                                                       0C1456C0
delete this[400] (iSprite)                                                                       0C146140
delete this[392] (iSprite)                                                                       0C146140
debug_text("rival scene exit end\n")                                                             0C055D60
afterwards: this[392] = 0, this[400] = 0, this[404] = 0, this[424] = 0, this[436] = 0, this[492] = 0
```

### iRivalWon

**Opens** `0C0F0B40`, see [story/screens.h](story/screens.h)

```
visit_result_setup(this)                                                                         0C0EF620
    reads /driveA/sound/pack/PACK21.bin.nz
    reads /driveA/sprite/continue/continue_spr.bin.nz
    reads /driveA/sprite/continue/continue_rip.tbl
    reads /driveA/sprite/continue/continue_rip.bin.nz
    reads /driveA/model/v3sK17continue/v3sK17continue, models or pictures
    reads /driveA/model/continue/continue, models or pictures
card_progress_high_nibble(0)                                                                     0C134500
card_progress_low_nibble(0)                                                                      0C134520
place_of_talk(this[80], 0, 11, 0)                                                                0C0F8780
    reads /driveA/model/rival_scene/rival_scene, models or pictures
    reads /driveA/model/rival/r_itsuki/rival_itsuki, models or pictures
    reads /driveA/model/rival_bg/bg00/rival_bg00df, models or pictures
sound_load_current_stream(36) -> 1                                                               0C141EC0
    reads /driveA/sound/pack/AFTER_W2.bin.nz
routine(64 bytes) -> 1                                                                           0C142FC0
afterwards: this[108] = 100, this[252] = -32, this[260] = 0D000020, this[268] = 0D000020, this[284] = 00FEEFA0, this[288] = 0D000000, this[292] = local, this[296] = 0D000000, this[300] = local, this[316] = -32, this[324] = 0D000020, this[332] = 0D000020, this[348] = 00FEEFA0, this[352] = 0D000000, this[356] = local, this[360] = 0D000000, this[364] = local, this[384] = 480.0, this[392] = 640.0, this[396] = 0.01, this[400] = 10000.0, this[404] = 8192, this[412] = 80000000, this[416] = 640.0, this[420] = 480.0, this[424] = 1.0, this[428] = 1.0, this[432] = 0.4142136, this[436] = 1.333333, this[440] = 0.75, this[448] = -0.9238795, this[452] = -0.3826834, this[460] = 0.9238795, this[464] = -0.3826834, this[468] = 0.87537, this[476] = -0.4834535, this[480] = -0.87537, this[488] = -0.4834535
program variables: 0C2F4BC0 = 1, 0C31AC6C = 5, 0C31AC70 = 5.548553, 0C31AC74 = 3.665161, 0C31AC78 = 0.0005, 0C31AC7C = 2.617493, 0C31AC80 = 2.583923, 0C31AC84 = 0.00045, 0C31AC88 = 1.22818, 0C31AC8C = -1.107788, 0C31AC90 = 0.0005, 0C31AC94 = -2.16568, 0C31AC98 = -2.997742, 0C31AC9C = 0.00045, 0C31ACA0 = 4.903564, 0C31ACA4 = -0.8410645, and 596 more up to 0C37F144
```

**Closes** `0C0F07C0`

```
delete this[496]                                                                                 0C113E20
delete this[84]                                                                                  0C09C4C0
delete this[100]                                                                                 0C0C5180
delete this[92] (iSprite)                                                                        0C143EC0
delete this[96] (iSprite)                                                                        0C1456C0
delete this[516] (iSprite)                                                                       0C1456C0
delete this[508]                                                                                 0C1B8120
delete this[512]                                                                                 0C1B8120
delete this[80]                                                                                  0C0F86E0
afterwards: this[80] = 0, this[84] = 0, this[92] = 0, this[96] = 0, this[100] = 0, this[496] = 0, this[508] = 0, this[512] = 0, this[516] = 0
```

### iSelCar

**Opens** `0C12DC60`, see [story/selection.h](story/selection.h)

```
ui_list_initialize_once(this[688])                                                               0C1BBC00
selection_screen_view_initialize(this + 96)                                                      0C112BA0
this[460] = new iFader()                                                                         0C0C4F60
number() -> 15                                                                                   0C192560
number() -> 15                                                                                   0C192560
get(0, 0)                                                                                        0C133AA0
view_provider_clear(this[428])                                                                   0C0A7D00
camera_manager_initialize_fixed(this[428], this + 148, 1, 0)                                     0C0A8240
this[500] = new krBoundSelect(1, 0, 0)                                                           0C1B3800
model_table_select(0, 4)                                                                         0C05A8E0
this[444] = new iSelDispCar(1, 0, 0, 32.0)                                                       0C10F040
matrix_stack_reset()                                                                             0C1FCC60
matrix_translate_vector(this + 520)                                                              0C1FD060
matrix_store_current(this + 544)                                                                 0C1FBD60
matrix_stack_pop(1)                                                                              0C1F65C0
matrix_stack_reset()                                                                             0C1FCC60
matrix_translate_vector(this + 532)                                                              0C1FD060
matrix_store_current(this + 608)                                                                 0C1FBD60
matrix_stack_pop(1)                                                                              0C1F65C0
this[676] = 32 bytes of memory
this[680] = 32 bytes of memory
get(0, 0)                                                                                        0C133AA0
forward(0, 0) -> 3                                                                               0C133B00
car_preview_apply_palette(this, 0, 0, 0C12E4A0)                                                  0C12E4A0
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[464] = 7, this[468] = 7, this[472] = 1, this[488] = 1, this[520] = 2.76, this[524] = -0.12, this[528] = -0.15, this[532] = -2.76, this[536] = -0.12, this[540] = -0.15, this[544] = -32, this[552] = 0D000020, this[560] = 0D000020, this[576] = 00FEEFA0, this[580] = 0D000000, this[584] = local, this[588] = 0D000000, this[592] = -32, this[596] = 8B99999A, this[600] = 0D8A666E, this[604] = 8B99999A, this[608] = -32, this[616] = 0D000020, this[624] = 0D000020, this[640] = 00FEEFA0, this[644] = 0D000000, this[648] = local, this[652] = 0D000000, this[656] = -32, this[660] = 8B99999A, this[664] = 8DD6E198, this[668] = 8B99999A
program variables: 0C2F4BC4 = 1
```

**Closes** `0C12EE00`, see [sequence/STARTS.md](sequence/STARTS.md)

```
delete this[688]                                                                                 0C1BBB80
release this[676]
release this[680]
delete this[444]                                                                                 0C10F3A0
delete this[500]                                                                                 0C1B3960
delete this[460]                                                                                 0C0C5180
afterwards: this[444] = 0, this[460] = 0, this[500] = 0, this[676] = 0, this[680] = 0, this[688] = 0
```

### iSelCardBuy

**Opens** `0C100420`, see [panels/card.h](panels/card.h)

```
selection_screen_view_initialize(this + 96)                                                      0C112BA0
node_initialize(iSelCell[0][4][0]) -> iSelCell[0][4][0]                                          0C021D00
resource_member_construct(iSelCell[0][4][0] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[0][4][0], 56, 1) -> iSelCell[0][4][0]                                    0C1291C0
continue_mode_one()                                                                              0C156B00
node_initialize(iSelCell[4][0][4]) -> iSelCell[4][0][4]                                          0C021D00
resource_member_construct(iSelCell[4][0][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][0][4], 59, 1) -> iSelCell[4][0][4]                                    0C1291C0
node_initialize(iSelCell[0][4][4]) -> iSelCell[0][4][4]                                          0C021D00
resource_member_construct(iSelCell[0][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[0][4][4], 60, 1) -> iSelCell[0][4][4]                                    0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 26, 1) -> iSelCell[4][4][4]                                    0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 0, 0) -> iSelCell[4][4][4]                                     0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 1, 0) -> iSelCell[4][4][4]                                     0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 2, 0) -> iSelCell[4][4][4]                                     0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 3, 0) -> iSelCell[4][4][4]                                     0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 26, 1) -> iSelCell[4][4][4]                                    0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 27, 1) -> iSelCell[4][4][4]                                    0C1291C0
node_initialize(this[488]) -> this[488]                                                          0C021D00
resource_member_construct(this[488] + 16)                                                        0C0219A0
add_to_menu(0, this[488], 0, 1) -> this[488]                                                     0C1291C0
node_initialize(this[492]) -> this[492]                                                          0C021D00
resource_member_construct(this[492] + 16)                                                        0C0219A0
add_to_menu(0, this[492], 61, 1) -> this[492]                                                    0C1291C0
this[452] = new iFader()                                                                         0C0C4F60
number() -> 1679                                                                                 0C192700
set_menu_clock(1679) -> 1679                                                                     0C1346A0
this[496] = new iSelRemain(0, 1)                                                                 0C110A60
card_cleaning_begin()                                                                            0C0B0B20
this[508] = new iCoinDisp(0, 46, 57, 0.3, -0.16)                                                 0C113920
peripheral_release() -> 1                                                                        0C15A3C0
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[456] = 1, this[460] = 15, this[464] = 3, this[472] = 3, this[504] = 1
program variables: 0C2F4B70 = 64 bytes, 0C31CE34 = 1679, 0C4019A0 = 0
```

**Closes** `0C1030A0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
peripheral_sample() -> 1                                                                         0C15A380
delete this[508]                                                                                 0C113E20
delete this[496]                                                                                 0C110F40
delete this[452]                                                                                 0C0C5180
afterwards: this[452] = 0, this[496] = 0, this[504] = 0, this[508] = 0
```

### iSelCardCheck

**Opens** `0C109A40`, see [sequence/STARTS.md](sequence/STARTS.md)

```
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::loadModel(krSelMgr, 8, 1)                                                              0C1BB720
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::loadModel(krSelMgr, 15, 1)                                                             0C1BB720
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::loadModel(krSelMgr, 18, 1)                                                             0C1BB720
sel_check_initialize(this)                                                                       0C108AE0
    reads /driveA/model/cardcheck/cardfont_k, models or pictures
    reads /driveA/model/cardcheck/cardfont, models or pictures
    reads /driveA/model/cardcheck/cardfont_h, models or pictures
    reads /driveA/model/cardcheck/cardfont_a, models or pictures
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
get(krSelMgr, 8) -> krSelMgr[168]                                                                0C1BB6E0
    reads /driveA/model/v3sS00common/v3sS00common, models or pictures
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
get(krSelMgr, 15) -> krSelMgr[196]                                                               0C1BB6E0
    reads /driveA/model/v3sS07tune/v3sS07tune, models or pictures
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
get(krSelMgr, 18) -> krSelMgr[208]                                                               0C1BB6E0
    reads /driveA/model/v3sS10conf/v3sS10conf, models or pictures
sel_card_check_initialize_rows(this, -0.32)                                                      0C109FA0
sel_card_check_scan_categories(this, -0.32)                                                      0C10A580
sel_card_check_initialize_records(this, -0.32) -> 9                                              0C10A8E0
versus_statistics(this, -0.32) -> 524                                                            0C10B000
sel_card_check_initialize_codes(this, -0.32) -> 2                                                0C10BC80
    reads /driveA/model/cardcheck/cardcheck2, models or pictures
sel_card_check_initialize_selector(this, -0.32) -> 160                                           0C10C0C0
    reads /driveA/model/shift/shift, models or pictures
this[528] = new iSelRemain(0, 1)                                                                 0C110580
number() -> 2479                                                                                 0C1926E0
set_menu_clock(2479) -> 2479                                                                     0C1346A0
memcpy(local, 0C2651E0, 631) -> local                                                            0C22688C
memset(local, 0, 7561)                                                                           0C226924
bundle_format_abi(local, "/driveA/font/m_s10_font/m_s10_font_spr")                               0C226980
bundle_format_abi(local, "/driveA/font/m_s10_font/m_s10_font_font")                              0C226980
96 bytes = new font_factory_construct(local, local, local, 16.0, 16.0, 16.0, 16.0)               0C0C5420
card_error_notice_factory(0) -> this[4712]                                                       0C0C5EE0
set(this[4712], 0)                                                                               0C0C6DC0
set(this[4712], 0)                                                                               0C0C6DA0
empty_text(this[4712])                                                                           0C0C64C0
ifont_set_depth(this[4712], 1e-05)                                                               0C0C6540
place_text(this[4712], 100.0, 350.0)                                                             0C0C6C20
ifont_restore_origin(this[4712])                                                                 0C0C6CA0
view_data_initialize(this + 4472)                                                                0C1D0940
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[460] = 1, this[464] = 15, this[484] = 18, this[488] = 0C31C9C8, this[524] = 1, this[1044] = 1, this[1064] = 2, this[1068] = 2, this[1072] = 2, this[1076] = 2, this[1080] = 2, this[1084] = 2, this[1088] = 2, this[1092] = 2, this[1096] = 2, this[1100] = 2, this[1104] = 2, this[1108] = 2, this[1112] = 2, this[1116] = 2, this[1120] = 2, this[1124] = 2, this[1128] = 2, this[1132] = 2, this[1136] = 2, this[1140] = 2, this[1148] = 2, this[1156] = 2, this[1160] = 2, this[1164] = 2, this[1168] = 2, this[1172] = 2, this[1176] = 2, this[1180] = 2, this[1184] = 2, this[1188] = 2, this[1192] = 2, this[1196] = 2, this[1200] = 2, this[1204] = 2, this[1464] = 0C10BEB2, this[1468] = -0.32, this[1472] = 0CB534D8, this[1476] = 0C10BEB2, this[1480] = -0.66, and 113 more
program variables: 0C2EF2A8 = 182912 bytes, 0C2F4B9C = krSelMgr[168] + 16, 0C2F4BA8 = this[4444][0] + 16, 0C31CE34 = 2479
```

**Closes** `0C10CA40`

```
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::unloadModel(krSelMgr, 18)                                                              0C1BB780
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::unloadModel(krSelMgr, 15)                                                              0C1BB780
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::unloadModel(krSelMgr, 8)                                                               0C1BB780
sel_check_release(this) -> this                                                                  0C1096E0
delete this[1056]                                                                                0C0DBA80
delete this[1052]                                                                                0C0DBA80
delete this[536]                                                                                 0C0DBEE0
    ... 5 like these ...
delete this[556]                                                                                 0C0DBEE0
delete this[4712]                                                                                0C0C6440
delete this[884]                                                                                 0C2322A0
    ... 25 like these ...
delete this[996]                                                                                 0C2322A0
delete this[1000]                                                                                0C2322A0
    ... 5 like these ...
delete this[1024]                                                                                0C2322A0
delete this[528]                                                                                 0C110F40
delete this[1360] (iSprite)                                                                      0C1456C0
delete this[1432]                                                                                0C09BB80
    ... 3 like these ...
delete this[1448]                                                                                0C09BB80
delete this[4444] (iSelShiftLever)                                                               0C113620
afterwards: this[456] = 0, this[500] = 0, this[504] = 0, this[508] = 0, this[528] = 0, this[532] = 0, this[536] = 0, this[540] = 0, this[544] = 0, this[548] = 0, this[552] = 0, this[556] = 0, this[884] = 0, this[888] = 0, this[892] = 0, this[896] = 0, this[900] = 0, this[904] = 0, this[908] = 0, this[912] = 0, this[916] = 0, this[920] = 0, this[924] = 0, this[928] = 0, this[932] = 0, this[936] = 0, this[940] = 0, this[944] = 0, this[948] = 0, this[952] = 0, this[956] = 0, this[960] = 0, this[968] = 0, this[976] = 0, this[980] = 0, this[984] = 0, this[988] = 0, this[992] = 0, this[996] = 0, this[1000] = 0, this[1004] = 0, this[1008] = 0, this[1012] = 0, this[1016] = 0, this[1020] = 0, this[1024] = 0, this[1052] = 0, this[1056] = 0, this[1360] = 0, this[1432] = 0, this[1436] = 0, this[1440] = 0, this[1444] = 0, this[1448] = 0, this[4444] = 0, this[4712] = 0
program variables: 0C2F4BA8 = krSelMgr[208] + 16
```

### iSelCardIn

**Opens** `0C0FC140`

```
selection_screen_view_initialize(this + 96)                                                      0C112BA0
node_initialize(iSelCell[0][4][0]) -> iSelCell[0][4][0]                                          0C021D00
resource_member_construct(iSelCell[0][4][0] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[0][4][0], 39, 1) -> iSelCell[0][4][0]                                    0C1291C0
node_initialize(iSelCell[4][0][4]) -> iSelCell[4][0][4]                                          0C021D00
resource_member_construct(iSelCell[4][0][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][0][4], 40, 1) -> iSelCell[4][0][4]                                    0C1291C0
node_initialize(iSelCell[0][4][4]) -> iSelCell[0][4][4]                                          0C021D00
resource_member_construct(iSelCell[0][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[0][4][4], 42, 1) -> iSelCell[0][4][4]                                    0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 43, 1) -> iSelCell[4][4][4]                                    0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 24, 1) -> iSelCell[4][4][4]                                    0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 23, 1) -> iSelCell[4][4][4]                                    0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 0, 0) -> iSelCell[4][4][4]                                     0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 1, 0) -> iSelCell[4][4][4]                                     0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 2, 0) -> iSelCell[4][4][4]                                     0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 3, 0) -> iSelCell[4][4][4]                                     0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 26, 1) -> iSelCell[4][4][4]                                    0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 27, 1) -> iSelCell[4][4][4]                                    0C1291C0
node_initialize(this[460]) -> this[460]                                                          0C021D00
resource_member_construct(this[460] + 16)                                                        0C0219A0
add_to_menu(0, this[460], 0, 1) -> this[460]                                                     0C1291C0
name_collection_position(0, 1, 0) -> local                                                       0C128FC0
collection_set_item_position(0, 1, 0)                                                            0C129000
this[468] = new iFader()                                                                         0C0C4F60
number() -> 1279                                                                                 0C1926C0
set_menu_clock(1279)                                                                             0C1346A0
this[484] = new iSelRemain(0, 1)                                                                 0C110A60
rtc_calendar_read(local)                                                                         0C203120
configuration() -> 64 bytes                                                                      0C04FCC0
card_cleaning_begin()                                                                            0C0B0B20
call()                                                                                           0C133840
peripheral_release() -> 1                                                                        0C15A3C0
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[472] = 1, this[476] = 15, this[1732] = 1
program variables: 0C2F4B70 = 64 bytes, 0C4019A0 = 0
```

**Closes** `0C0FF040`

```
peripheral_sample() -> 1                                                                         0C15A380
delete this[484]                                                                                 0C110F40
delete this[468]                                                                                 0C0C5180
afterwards: this[468] = 0, this[484] = 0, this[1732] = 0
```

### iSelCardInfo

**Opens** `0C0FF6E0`

**Closes** `0C0FF740`

### iSelCardRenew

**Opens** `0C1037E0`, see [panels/card.h](panels/card.h)

```
selection_screen_view_initialize(this + 96)                                                      0C112BA0
node_initialize(iSelCell[0][4][0]) -> iSelCell[0][4][0]                                          0C021D00
resource_member_construct(iSelCell[0][4][0] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[0][4][0], 0, 0) -> iSelCell[0][4][0]                                     0C1291C0
node_initialize(iSelCell[4][0][4]) -> iSelCell[4][0][4]                                          0C021D00
resource_member_construct(iSelCell[4][0][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][0][4], 1, 0) -> iSelCell[4][0][4]                                     0C1291C0
node_initialize(iSelCell[0][4][4]) -> iSelCell[0][4][4]                                          0C021D00
resource_member_construct(iSelCell[0][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[0][4][4], 2, 0) -> iSelCell[0][4][4]                                     0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 3, 0) -> iSelCell[4][4][4]                                     0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 26, 1) -> iSelCell[4][4][4]                                    0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 27, 1) -> iSelCell[4][4][4]                                    0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 62, 1) -> iSelCell[4][4][4]                                    0C1291C0
this[456] = new iFader()                                                                         0C0C4F60
number() -> 1679                                                                                 0C192720
set_menu_clock(1679) -> 1679                                                                     0C1346A0
this[476] = new iSelRemain(0, 1)                                                                 0C110A60
this[484] = new iCoinDisp(0, 46, 57, 0.3, -0.16)                                                 0C113920
card_cleaning_begin()                                                                            0C0B0B20
peripheral_release() -> 1                                                                        0C15A3C0
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[460] = 1, this[464] = 15, this[480] = 1, this[488] = -1
program variables: 0C2F4B70 = 64 bytes, 0C31CE34 = 1679, 0C4019A0 = 0
```

**Closes** `0C1057E0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
peripheral_sample() -> 1                                                                         0C15A380
delete this[484]                                                                                 0C113E20
delete this[476]                                                                                 0C110F40
delete this[456]                                                                                 0C0C5180
afterwards: this[456] = 0, this[476] = 0, this[480] = 0, this[484] = 0
```

### iSelCardSucceed

**Opens** `0C105F20`, see [panels/card.h](panels/card.h)

```
selection_screen_view_initialize(this + 96)                                                      0C112BA0
node_initialize(iSelCell[0][4][0]) -> iSelCell[0][4][0]                                          0C021D00
resource_member_construct(iSelCell[0][4][0] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[0][4][0], 0, 0) -> iSelCell[0][4][0]                                     0C1291C0
node_initialize(iSelCell[4][0][4]) -> iSelCell[4][0][4]                                          0C021D00
resource_member_construct(iSelCell[4][0][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][0][4], 1, 0) -> iSelCell[4][0][4]                                     0C1291C0
node_initialize(iSelCell[0][4][4]) -> iSelCell[0][4][4]                                          0C021D00
resource_member_construct(iSelCell[0][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[0][4][4], 2, 0) -> iSelCell[0][4][4]                                     0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 3, 0) -> iSelCell[4][4][4]                                     0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 26, 1) -> iSelCell[4][4][4]                                    0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 27, 1) -> iSelCell[4][4][4]                                    0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 18, 1) -> iSelCell[4][4][4]                                    0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 26, 1) -> iSelCell[4][4][4]                                    0C1291C0
node_initialize(iSelCell[4][4][4]) -> iSelCell[4][4][4]                                          0C021D00
resource_member_construct(iSelCell[4][4][4] + 16)                                                0C0219A0
add_to_menu(0, iSelCell[4][4][4], 60, 1) -> iSelCell[4][4][4]                                    0C1291C0
this[456] = new iFader()                                                                         0C0C4F60
number() -> 1679                                                                                 0C192740
set_menu_clock(1679) -> 1679                                                                     0C1346A0
this[476] = new iSelRemain(0, 1)                                                                 0C110A60
this[484] = new iCoinDisp(0, 46, 57, 0.3, -0.16)                                                 0C113920
card_cleaning_begin()                                                                            0C0B0B20
peripheral_release() -> 1                                                                        0C15A3C0
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[460] = 1, this[464] = 15, this[480] = 1, this[488] = -1
program variables: 0C2F4B70 = 64 bytes, 0C31CE34 = 1679, 0C4019A0 = 0
```

**Closes** `0C108340`

```
peripheral_sample() -> 1                                                                         0C15A380
delete this[484]                                                                                 0C113E20
delete this[476]                                                                                 0C110F40
delete this[456]                                                                                 0C0C5180
afterwards: this[456] = 0, this[476] = 0, this[480] = 0, this[484] = 0
```

### iSelCheck

**Opens** `0C108AE0`

```
selection_screen_view_initialize(this + 96)                                                      0C112BA0
selection_maker_value(0)                                                                         0C1339A0
model_color_lookup(0, 0) -> 18                                                                   0C0DDB60
this[456] = new iFader()                                                                         0C0C4F60
number() -> 15                                                                                   0C192560
this[500] = new iSprPol("/driveA/model/cardcheck/cardfont_k_pol", "/driveA/model/cardcheck/cardfont_tex", 0) 0C145420
    reads /driveA/model/cardcheck/cardfont_k, models or pictures
    reads /driveA/model/cardcheck/cardfont, models or pictures
model_texture_context(0)                                                                         0C1F6F80
this[504] = new iSprPol("/driveA/model/cardcheck/cardfont_h_pol", "/driveA/model/cardcheck/cardfont_tex", 0) 0C145420
    reads /driveA/model/cardcheck/cardfont_h, models or pictures
    reads /driveA/model/cardcheck/cardfont, models or pictures
model_texture_context(0) -> this                                                                 0C1F6F80
this[508] = new iSprPol("/driveA/model/cardcheck/cardfont_a_pol", "/driveA/model/cardcheck/cardfont_tex", 0) 0C145420
    reads /driveA/model/cardcheck/cardfont_a, models or pictures
    reads /driveA/model/cardcheck/cardfont, models or pictures
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[460] = 1, this[464] = 15, this[484] = 18, this[488] = 0C31C9C8, this[524] = 1
```

**Closes** `0C1096E0`

```
delete this[456]                                                                                 0C0C5180
delete this[500] (iSprite)                                                                       0C1456C0
delete this[504] (iSprite)                                                                       0C1456C0
delete this[508] (iSprite)                                                                       0C1456C0
afterwards: this[456] = 0, this[500] = 0, this[504] = 0, this[508] = 0
```

### iSelCrs

**Opens** `0C114B20`, see [story/opening.h](story/opening.h)

```
ui_list_initialize_once(this[532])                                                               0C1BBC00
selection_screen_view_initialize(this + 96)                                                      0C112BA0
this[460] = new iFader()                                                                         0C0C4F60
number() -> 15                                                                                   0C192560
number_of_courses() -> 9                                                                         0C134760
this[472] = new krBoundSelect(9, 0, 1)                                                           0C1B3800
number() -> 1679                                                                                 0C192860
set_menu_clock(1679) -> 1679                                                                     0C1346A0
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[448] = 9, this[464] = 15, this[468] = 1
program variables: 0C31CE34 = 1679
```

**Closes** `0C1152C0`

```
delete this[532]                                                                                 0C1BBB80
delete this[472]                                                                                 0C1B3960
delete this[460]                                                                                 0C0C5180
afterwards: this[460] = 0, this[472] = 0, this[532] = 0
```

### iSelEnd

**Opens** `0C123A60`

**Closes** `0C123AC0`

### iSelGameMode

**Opens** `0C1259C0`, see [story/opening.h](story/opening.h)

```
ui_list_initialize_once(this[576])                                                               0C1BBC00
selection_screen_view_initialize(this + 96)                                                      0C112BA0
number() -> 15                                                                                   0C192560
this[464] = new iFader()                                                                         0C0C4F60
this[548] = new iBoundSelect2(3, 0)                                                              0C09C200
selection_grid_index_alias(0, 0, 0)                                                              0C22B2E0
selection_grid_index_alias(0, 1, 0) -> 1                                                         0C22B2E0
    ... 6 like these ...
selection_grid_index_alias(4, 0, 0) -> 8                                                         0C22B2E0
selection_grid_index_alias(4, 1, 0)                                                              0C22B2E0
    ... 3 like these ...
selection_grid_index_alias(6, 1, 0)                                                              0C22B2E0
selection_grid_index_alias(7, 0, 0) -> 14                                                        0C22B2E0
selection_grid_index_alias(7, 1, 0) -> 15                                                        0C22B2E0
selection_grid_index_alias(8, 0, 0) -> 16                                                        0C22B2E0
selection_grid_index_alias(8, 1, 0)                                                              0C22B2E0
    ... 5 like these ...
selection_grid_index_alias(2, 1, 1)                                                              0C22B2E0
selection_grid_index_alias(3, 0, 1) -> 24                                                        0C22B2E0
selection_grid_index_alias(3, 1, 1)                                                              0C22B2E0
    ... 4 like these ...
selection_grid_index_alias(6, 0, 1)                                                              0C22B2E0
selection_grid_index_alias(6, 1, 1) -> 31                                                        0C22B2E0
selection_grid_index_alias(7, 0, 1)                                                              0C22B2E0
selection_grid_index_alias(7, 1, 1)                                                              0C22B2E0
selection_grid_index_alias(8, 0, 1)                                                              0C22B2E0
selection_grid_index_alias(8, 1, 1)                                                              0C22B2E0
number() -> 1279                                                                                 0C192820
set_menu_clock(1279)                                                                             0C1346A0
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[448] = 15, this[456] = 1, this[540] = 1000
```

**Closes** `0C1262C0`

```
delete this[548]                                                                                 0C09C4C0
delete this[464]                                                                                 0C0C5180
delete this[440] (iSprite)                                                                       0C1456C0
afterwards: this[440] = 0, this[464] = 0, this[548] = 0
```

### iSelMain

**Opens** `0C118F20`

```
debug_text("YYYYYYYYYYYY sel main init YYYYYYYYYYY\n") -> this                                   0C055D60
three_channel_snapshot(0C2FC494)                                                                 0C0D4260
afterwards: this[96] = 0
```

**Closes** `0C119040`

```
list_release_current(this)                                                                       0C023560
linked_container_clear(this)                                                                     0C022440
debug_text("yyyyyyyyyyyy sel main exit yyyyyyyyyyy\n")                                           0C055D60
afterwards: this[36] = 0, this[96] = 1
```

### iSelMain01

**Opens** `0C1192E0`, see [sequence/selection_flow.h](sequence/selection_flow.h)

```
network_mode() -> 1                                                                              0C160160
call(this) -> 3                                                                                  0C118F20
network_mode() -> 1                                                                              0C160160
D2S_SelSubWait = new D2S_SelSubWait(0)                                                           0C173400
add_last(this, D2S_SelSubWait + 44) -> D2S_SelSubWait + 44                                       0C0233E0
D2S_SelSubChallenge = new D2S_SelSubChallenge(1)                                                 0C173B20
add_last(this, D2S_SelSubChallenge + 44) -> D2S_SelSubChallenge + 44                             0C0233E0
D2S_SelSubReceive = new D2S_SelSubReceive(2)                                                     0C1747A0
add_last(this, D2S_SelSubReceive + 44) -> D2S_SelSubReceive + 44                                 0C0233E0
card_reader_enabled()                                                                            0C0B0AE0
number() -> 2479                                                                                 0C192780
set_menu_clock(2479) -> 2479                                                                     0C1346A0
iSelSub02 = new iSelSub02(4)                                                                     0C11CDE0
add_last(this, iSelSub02 + 44) -> iSelSub02 + 44                                                 0C0233E0
iSelSub03 = new iSelSub03(5)                                                                     0C11D520
add_last(this, iSelSub03 + 44) -> iSelSub03 + 44                                                 0C0233E0
iSelSub0302 = new iSelSub0302(6)                                                                 0C11E060
add_last(this, iSelSub0302 + 44) -> iSelSub0302 + 44                                             0C0233E0
iSelSub0303 = new iSelSub0303(7)                                                                 0C11F200
add_last(this, iSelSub0303 + 44) -> iSelSub0303 + 44                                             0C0233E0
iSelSub04 = new iSelSub04(8)                                                                     0C11FE80
add_last(this, iSelSub04 + 44) -> iSelSub04 + 44                                                 0C0233E0
afterwards: this[4] = D2S_SelSubWait + 44, this[16] = iSelSub04 + 44, this[36] = D2S_SelSubWait + 44, this[96] = 0
program variables: 0C2F4B70 = 64 bytes, 0C31CE34 = 2479
```

**Closes** `0C119040`

```
list_release_current(this)                                                                       0C023560
linked_container_clear(this)                                                                     0C022440
debug_text("yyyyyyyyyyyy sel main exit yyyyyyyyyyy\n")                                           0C055D60
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1
```

### iSelMain0102

**Opens** `0C11A140`, see [sequence/selection_flow.h](sequence/selection_flow.h)

```
call(this)                                                                                       0C118F20
share_player(10)                                                                                 0C16DB80
iSelSub0402 = new iSelSub0402(9)                                                                 0C120E40
add_last(this, iSelSub0402 + 44) -> iSelSub0402 + 44                                             0C0233E0
afterwards: this[4] = iSelSub0402 + 44, this[16] = iSelSub0402 + 44, this[36] = iSelSub0402 + 44, this[96] = 0
program variables: 0C2F4BC4 = 1
```

**Closes** `0C119040`

```
list_release_current(this)                                                                       0C023560
linked_container_clear(this)                                                                     0C022440
debug_text("yyyyyyyyyyyy sel main exit yyyyyyyyyyy\n")                                           0C055D60
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1
```

### iSelMain02

**Opens** `0C11A4A0`, see [sequence/selection_flow.h](sequence/selection_flow.h)

```
call(this) -> 3                                                                                  0C118F20
iSelSub05 = new iSelSub05(10)                                                                    0C121700
add_last(this, iSelSub05 + 44) -> iSelSub05 + 44                                                 0C0233E0
afterwards: this[4] = iSelSub05 + 44, this[16] = iSelSub05 + 44, this[36] = iSelSub05 + 44, this[96] = 0
```

**Closes** `0C119040`

```
list_release_current(this)                                                                       0C023560
linked_container_clear(this)                                                                     0C022440
debug_text("yyyyyyyyyyyy sel main exit yyyyyyyyyyy\n")                                           0C055D60
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1
```

### iSelMaker

**Opens** `0C12C800`, see [story/opening.h](story/opening.h)

```
ui_list_initialize_once(this[496])                                                               0C1BBC00
selection_screen_view_initialize(this + 96)                                                      0C112BA0
this[452] = new iFader()                                                                         0C0C4F60
number()                                                                                         0C192560
this[464] = new krBoundSelect(7, 3, 0)                                                           0C1B3800
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[440] = 3, this[456] = 7, this[460] = 1, this[488] = 1
```

**Closes** `0C12D100`, see [sequence/STARTS.md](sequence/STARTS.md)

```
delete this[496]                                                                                 0C1BBB80
delete this[452]                                                                                 0C0C5180
delete this[464]                                                                                 0C1B3960
afterwards: this[452] = 0, this[464] = 0, this[496] = 0
```

### iSelMission

**Opens** `0C124440`, see [story/opening.h](story/opening.h)

```
ui_list_initialize_once(this[520])                                                               0C1BBC00
selection_screen_view_initialize(this + 96)                                                      0C112BA0
number() -> 879                                                                                  0C1927C0
set_menu_clock(879) -> 879                                                                       0C1346A0
view_provider_clear(this[428])                                                                   0C0A7D00
camera_manager_initialize(this[428], this + 148, local)                                          0C0A8580
number() -> 15                                                                                   0C192560
this[472] = new iFader()                                                                         0C0C4F60
this[484] = new krBoundSelect(2, 0, 0)                                                           0C1B3800
model_table_select(0, 3)                                                                         0C05A8E0
this[444] = new iSelDispCar(1, 0, 0, 32.0)                                                       0C10F220
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[460] = 15, this[464] = 1
program variables: 0C31CE34 = 879
```

**Closes** `0C124E60`

```
delete this[520]                                                                                 0C1BBB80
delete this[444]                                                                                 0C10F3A0
delete this[484]                                                                                 0C1B3960
delete this[472]                                                                                 0C0C5180
afterwards: this[444] = 0, this[472] = 0, this[484] = 0, this[520] = 0
```

### iSelName

**Opens** `0C126C20`, see [story/opening.h](story/opening.h)

```
this[612] = new d3t_NameEntryDisp()                                                              0C1B0AE0
    reads /driveA/model/select0302/select0302, models or pictures
put_last(this[608] + 8, this[612] + 340, this, local) -> this[612] + 340                         0C022380
this[616] = new d3t_NameEntryDisp2()                                                             0C1B1920
put_last(this[608] + 8, this[616] + 340, this, local) -> this[616] + 340                         0C022380
ui_list_initialize_once(this[608])                                                               0C1BBC00
selection_screen_view_initialize(this + 96)                                                      0C112BA0
number() -> 4879                                                                                 0C1927E0
set_menu_clock(4879) -> 4879                                                                     0C1346A0
view_provider_clear(this[428])                                                                   0C0A7D00
camera_manager_initialize(this[428], this + 148, local)                                          0C0A8580
this[464] = new iBoundSelect(53, 0, 0C31CE18)                                                    0C09BD80
selection_position_define(this[464], 0, 0.21, -3.38)                                             0C09C0C0
selection_position_define(this[464], 1, 0.46, -3.38) -> 8                                        0C09C0C0
selection_position_define(this[464], 2, 0.71, -3.38) -> 16                                       0C09C0C0
selection_position_define(this[464], 3, 0.96, -3.38) -> 24                                       0C09C0C0
selection_position_define(this[464], 4, 1.21, -3.38) -> 32                                       0C09C0C0
selection_position_define(this[464], 5, 1.75, -3.38) -> 40                                       0C09C0C0
selection_position_define(this[464], 6, 2.0, -3.38) -> 48                                        0C09C0C0
selection_position_define(this[464], 7, 2.25, -3.38)                                             0C09C0C0
selection_position_define(this[464], 8, 2.5, -3.38)                                              0C09C0C0
selection_position_define(this[464], 9, 2.75, -3.38)                                             0C09C0C0
selection_position_define(this[464], 10, 3.29, -3.38)                                            0C09C0C0
    ... 8 like these ...
selection_position_define(this[464], 19, 5.83, -3.38)                                            0C09C0C0
selection_position_define(this[464], 20, 0.21, -3.68) -> 160                                     0C09C0C0
selection_position_define(this[464], 21, 0.46, -3.68)                                            0C09C0C0
    ... 3 like these ...
selection_position_define(this[464], 25, 1.75, -3.68)                                            0C09C0C0
selection_position_define(this[464], 26, 2.0, -3.68)                                             0C09C0C0
selection_position_define(this[464], 27, 2.25, -3.68)                                            0C09C0C0
selection_position_define(this[464], 28, 2.5, -3.68)                                             0C09C0C0
selection_position_define(this[464], 29, 2.75, -3.68)                                            0C09C0C0
selection_position_define(this[464], 30, 3.29, -3.68)                                            0C09C0C0
selection_position_define(this[464], 31, 3.54, -3.68)                                            0C09C0C0
selection_position_define(this[464], 32, 3.79, -3.68) -> 256                                     0C09C0C0
selection_position_define(this[464], 33, 4.04, -3.68)                                            0C09C0C0
    ... 7 like these ...
selection_position_define(this[464], 41, 1.75, -3.98)                                            0C09C0C0
selection_position_define(this[464], 42, 2.0, -3.98)                                             0C09C0C0
selection_position_define(this[464], 43, 2.25, -3.98)                                            0C09C0C0
selection_position_define(this[464], 44, 2.5, -3.98)                                             0C09C0C0
selection_position_define(this[464], 45, 2.75, -3.98)                                            0C09C0C0
    ... 6 like these ...
selection_position_define(this[464], 52, 5.08, -3.98)                                            0C09C0C0
this[580] = new iFader()                                                                         0C0C4F60
model_table_select(0, 4)                                                                         0C05A8E0
this[448] = new iSelDispCar(1, 0, 0, 32.0)                                                       0C10F220
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[452] = 0.21, this[456] = -3.38, this[468] = -1, this[576] = 15, this[596] = 1, this[600] = 2
program variables: 0C2F4B9C = krSelMgr[264] + 16, 0C2F4BA8 = krSelMgr[264] + 16, 0C31CE34 = 4879, 0C340008 = krSelMgr, 0C34000C = 1
```

**Closes** `0C1287C0`

```
delete this[448]                                                                                 0C10F3A0
delete this[580]                                                                                 0C0C5180
delete this[464]                                                                                 0C09C020
afterwards: this[448] = 0, this[464] = 0, this[580] = 0
```

### iSelOptCrs

**Opens** `0C129CC0`, see [story/opening.h](story/opening.h)

```
ui_list_initialize_once(this[1048])                                                              0C1BBC00
selection_screen_view_initialize(this + 96)                                                      0C112BA0
number() -> 1679                                                                                 0C192840
set_menu_clock(1679) -> 1679                                                                     0C1346A0
view_provider_clear(this[428])                                                                   0C0A7D00
camera_manager_initialize(this[428], this + 148, local)                                          0C0A8580
this[468] = new iFader()                                                                         0C0C4F60
car_preview_mapped_row(0, 0, local, 0CB534C4) -> 13                                              0C134580
car_course_count(0) -> 5                                                                         0C0DDA80
d3t_PartsCrsDisp::InitPosCursor(this[1052], 5) -> 16                                             0C1B0800
this[600] = new krBoundSelect(5, 0, 0)                                                           0C1B3800
model_table_select(0, 4)                                                                         0C05A8E0
this[452] = new iSelDispCar(1, 0, 0, 32.0)                                                       0C10F220
car_tuning_count(0, 0, 0C0DDAA0, this + 752, 1.52, 0.98, -0.54) -> 10                            0C0DDAA0
course_option_summarize_records(this, 0, 0, 0C12A820) -> 5                                       0C12A820
option_course_apply_tuning(this)                                                                 0C12B520
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[456] = 13, this[472] = 7, this[476] = 7, this[480] = 1, this[500] = -1, this[504] = 5, this[508] = 5, this[512] = 10, this[620] = 4, this[624] = 0.3, this[688] = 0.98, this[700] = 2.5, this[712] = 4.02, this[724] = 5.54, this[736] = -0.54
program variables: 0C2F4BC4 = 1, 0C31CE34 = 1679
```

**Closes** `0C12BC80`

```
delete this[1048]                                                                                0C1BBB80
delete this[452]                                                                                 0C10F3A0
delete this[600]                                                                                 0C1B3960
delete this[468]                                                                                 0C0C5180
afterwards: this[452] = 0, this[468] = 0, this[600] = 0, this[1048] = 0
```

### iSelPassword

**Opens** `0C12F560`, see [sequence/STARTS.md](sequence/STARTS.md)

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
selection_screen_view_initialize(this + 76)                                                      0C112BA0
this[432] = new iSprSpr("/driveA/sprite/password/password_spr", "/driveA/sprite/password/password_rip") 0C143BA0
    reads /driveA/sprite/password/password_spr.bin.nz
    reads /driveA/sprite/password/password_rip.tbl
    reads /driveA/sprite/password/password_rip.bin.nz
this[420] = new iSprPol("/driveA/model/v3sT14password/v3sT14password_pol", "/driveA/model/v3sT14password/v3sT14password_tex", 0) 0C145420
    reads /driveA/model/v3sT14password/v3sT14password, models or pictures
this[424] = new iSprPol("/driveA/model/v3sS00common/v3sS00common_pol", "/driveA/model/v3sS00common/v3sS00common_tex", 0) 0C145420
    reads /driveA/model/v3sS00common/v3sS00common, models or pictures
this[436] = new iSprPol("/driveA/model/password/password_pol", "/driveA/model/password/password_tex", 0) 0C145420
    reads /driveA/model/password/password, models or pictures
this[440] = new iSprPol("/driveA/model/select/select_pol", "/driveA/model/select/select_tex", 0) 0C145420
    reads /driveA/model/select/select, models or pictures
this[456] = new AModel("/driveA/model/selcrs2/selcrs2_pol", "/driveA/model/selcrs2/selcrs2_tex", 0) 0C057920
    reads /driveA/model/selcrs2/selcrs2, models or pictures
this[444] = new iFader()                                                                         0C0C4F60
this[448] = new iSelRemain(this[440], 1)                                                         0C110580
this[452] = new iGridUVObj(64, 0, 8, -1.0, -1.0)                                                 0C0D2300
car_files(0, 0) -> this[460]                                                                     0C036060
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
car_base_select(this[460], 0) -> 0C297290                                                        0C029000
car_select_fs(this[460], 0)                                                                      0C0283C0
car_select_mr(this[460], 0)                                                                      0C028400
car_select_bn(this[460], 0)                                                                      0C028480
car_select_ss(this[460], 0)                                                                      0C0284C0
car_select_rb(this[460], 0)                                                                      0C028500
car_select_rw(this[460], 0)                                                                      0C028540
car_select_mf(this[460], 0)                                                                      0C028580
car_select_ti(this[460], 0)                                                                      0C0285C0
car_select_palette(this[460], 0)                                                                 0C028660
car_select_st(this[460], 0)                                                                      0C0286C0
car_select_e1(this[460], 0)                                                                      0C028720
car_select_e2(this[460], 0)                                                                      0C028760
car_set_phase_word(this[460], 0)                                                                 0C0286A0
car_texture_reload(this[460], 3)                                                                 0C029DA0
car_refresh(this[460]) -> this[460]                                                              0C029040
showroom_car_attributes(this[460], 0C31C9C8, 0)                                                  0C0365C0
model_table_select(this[456], 3)                                                                 0C05A8E0
this[468] = new iSelDispCar(1, this + 464, 0, 0)                                                 0C10F220
view_provider_clear(this[408])                                                                   0C0A7D00
camera_manager_initialize(this[408], this + 128, local)                                          0C0A8580
number() -> 2479                                                                                 0C1928A0
set_menu_clock(2479) -> 2479                                                                     0C1346A0
this[428] = new iMdlEdit(0)                                                                      0C0D7BC0
scene_shadow_enable_record(this[428])                                                            0C0D7E20
make_password()                                                                                  0C0DE100
afterwards: this[280] = 12288, this[308] = 0.6681786, this[324] = -0.8314697, this[328] = -0.5555702, this[336] = 0.8314697, this[340] = -0.5555702, this[344] = 0.7466614, this[352] = -0.6652043, this[356] = -0.7466614, this[364] = -0.6652043, this[368] = 5, this[372] = 14, this[376] = 1, this[380] = 2, this[388] = 0, this[480] = 15, this[484] = 1, this[492] = 3, this[500] = 1, this[504] = 11, this[508] = 8, this[512] = 1, this[516] = 1, this[520] = 8, this[528] = 2, this[532] = 5, this[536] = 5, this[540] = 9
program variables: 0C2F4B9C = this[456] + 16, 0C2F4BA8 = this[460][816] + 16, 0C2F4BC4 = 1, 0C31CE34 = 2479, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C130D40`

```
delete this[468]                                                                                 0C10F3A0
    ... 4 like these ...
delete this[456]                                                                                 0C058360
delete this[440] (iSprite)                                                                       0C1456C0
    ... 3 like these ...
delete this[420] (iSprite)                                                                       0C1456C0
delete this[428]                                                                                 0C0D7D00
afterwards: this[420] = 0, this[424] = 0, this[428] = 0, this[432] = 0, this[436] = 0, this[440] = 0, this[444] = 0, this[448] = 0, this[452] = 0, this[456] = 0, this[460] = 0, this[468] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### iSelRenewCardCheck

**Opens** `0C10EBC0`, see [sequence/STARTS.md](sequence/STARTS.md)

```
number() -> 879                                                                                  0C192800
set_menu_clock(879) -> 879                                                                       0C1346A0
sel_check_initialize(this)                                                                       0C108AE0
    reads /driveA/model/cardcheck/cardfont_k, models or pictures
    reads /driveA/model/cardcheck/cardfont, models or pictures
    reads /driveA/model/cardcheck/cardfont_h, models or pictures
    reads /driveA/model/cardcheck/cardfont_a, models or pictures
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::loadModel(krSelMgr, 8, 1)                                                              0C1BB720
car_course_count(0) -> 5                                                                         0C0DDA80
card_cleaning_begin()                                                                            0C0B0B20
peripheral_release() -> 1                                                                        0C15A3C0
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[460] = 1, this[464] = 15, this[484] = 18, this[488] = 0C31C9C8, this[524] = 1, this[528] = 5, this[540] = 1
program variables: 0C2F4B70 = 64 bytes, 0C31CE34 = 879, 0C4019A0 = 0
```

**Closes** `0C10EC60`

```
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::unloadModel(krSelMgr, 8)                                                               0C1BB780
sel_check_release(this) -> this                                                                  0C1096E0
peripheral_sample() -> 1                                                                         0C15A380
afterwards: this[456] = 0, this[500] = 0, this[504] = 0, this[508] = 0, this[540] = 0
```

### iSelRival

**Opens** `0C131AE0`, see [story/selection.h](story/selection.h)

```
selection_screen_view_initialize(this + 96)                                                      0C112BA0
rival_opponent_prepare_pane(this)                                                                0C131AC0
this[480] = new iFader()                                                                         0C0C4F60
opponent_at(0, 0)                                                                                0C133B40
set_up_rival(0)                                                                                  0C133CA0
selection_group(0)                                                                               0C191DA0
routine(this[468], 0, 0) -> this[468]                                                            0C113F60
this[492] = new krBoundSelect(3, 0, 0)                                                           0C1B3800
number() -> 1279                                                                                 0C192880
set_menu_clock(1279)                                                                             0C1346A0
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[456] = 3, this[484] = 7, this[488] = 1
program variables: 0C31C9B0 = 2
```

**Closes** `0C1324C0`

```
delete this[556]                                                                                 0C1BBB80
release_only(this[468], 3)                                                                       0C113FE0
delete this[492]                                                                                 0C1B3960
delete this[480]                                                                                 0C0C5180
afterwards: this[468] = 0, this[480] = 0, this[492] = 0, this[556] = 0
```

### iSelSave

**Opens** `0C132C20`, see [story/opening.h](story/opening.h)

```
selection_screen_view_initialize(this + 96)                                                      0C112BA0
this[456] = new iFader()                                                                         0C0C4F60
get()                                                                                            0C134680
number()                                                                                         0C192800
this[468] = new iSelRemain(0, 1)                                                                 0C110A60
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[448] = 15, this[452] = 1
```

**Closes** `0C133180`, see [sequence/STARTS.md](sequence/STARTS.md)

```
delete this[468]                                                                                 0C110F40
delete this[456]                                                                                 0C0C5180
afterwards: this[456] = 0, this[468] = 0
```

### iSelSaveCheck

**Opens** `0C10E700`, see [sequence/STARTS.md](sequence/STARTS.md)

```
number() -> 879                                                                                  0C192800
set_menu_clock(879) -> 879                                                                       0C1346A0
sel_check_initialize(this)                                                                       0C108AE0
    reads /driveA/model/cardcheck/cardfont_k, models or pictures
    reads /driveA/model/cardcheck/cardfont, models or pictures
    reads /driveA/model/cardcheck/cardfont_h, models or pictures
    reads /driveA/model/cardcheck/cardfont_a, models or pictures
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::loadModel(krSelMgr, 8, 1)                                                              0C1BB720
car_course_count(0) -> 5                                                                         0C0DDA80
afterwards: this[300] = 12288, this[328] = 0.6681786, this[344] = -0.8314697, this[348] = -0.5555702, this[356] = 0.8314697, this[360] = -0.5555702, this[364] = 0.7466614, this[372] = -0.6652043, this[376] = -0.7466614, this[384] = -0.6652043, this[388] = 5, this[392] = 14, this[396] = 1, this[400] = 2, this[408] = 0, this[460] = 1, this[464] = 15, this[484] = 18, this[488] = 0C31C9C8, this[524] = 1, this[528] = 5
program variables: 0C31CE34 = 879
```

**Closes** `0C10E7C0`

```
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::unloadModel(krSelMgr, 8)                                                               0C1BB780
sel_check_release(this) -> this                                                                  0C1096E0
afterwards: this[456] = 0, this[500] = 0, this[504] = 0, this[508] = 0
```

### iSelSub

**Opens** `0C11B560`

```
selection_sub_sequence_id(this) -> 0C38968C                                                      0C11BB00
debug_text("iSelSub(SeqID=%d)::Init\n") -> 0C38968C                                              0C055D60
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
debug_text("sel-sub in---------------------\n")                                                  0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("sys mem %8x\n")                                                                      0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("apl mem %8x\n")                                                                      0C055D60
this[104] = new iSelObj("/driveA/model/select/select_pol", "/driveA/model/select/select_tex", "/driveA/sprite/select/select_spr") 0C1288A0
    reads /driveA/sprite/select/select_spr.bin.nz
    reads /driveA/sprite/select/select_rip.tbl
    reads /driveA/sprite/select/select_rip.bin.nz
    reads /driveA/model/select/select, models or pictures
sprite_grid_from_selection(this[100], this[104], 45) -> this[100]                                0C112DC0
afterwards: this[96] = 0
program variables: 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C11BA00`

```
selection_sub_sequence_id(this) -> 0C38968C                                                      0C11BB00
debug_text("iSelSub(SeqID=%d)::Exit\n") -> 0C38968C                                              0C055D60
linked_container_clear(this) -> 0C38968C                                                         0C022440
release_only(this[100], 3)                                                                       0C112E40
delete this[104]                                                                                 0C128B20
debug_text("sel-sub out---------------------\n")                                                 0C055D60
free_bytes(0C2EEF5C)                                                                             0C020460
debug_text("sys mem %8x\n")                                                                      0C055D60
free_bytes(0C2EEF48)                                                                             0C020460
debug_text("apl mem %8x\n")                                                                      0C055D60
afterwards: this[96] = 1, this[100] = 0, this[104] = 0
```

### iSelSub01

**Opens** `0C11BF20`

```
selection_sub_initialize(this)                                                                   0C11B560
    reads /driveA/sprite/select/select_spr.bin.nz
    reads /driveA/sprite/select/select_rip.tbl
    reads /driveA/sprite/select/select_rip.bin.nz
    reads /driveA/model/select/select, models or pictures
this[116] = new iSelObj("/driveA/model/select01/select01_pol", "/driveA/model/select01/select01_tex", "/driveA/sprite/select01/select01_spr") 0C1288A0
    reads /driveA/sprite/select01/select01_spr.bin.nz
    reads /driveA/sprite/select01/select01_rip.tbl
    reads /driveA/sprite/select01/select01_rip.bin.nz
    reads /driveA/model/select01/select01, models or pictures
card_reader_initialize()                                                                         0C0AEFC0
iSelCardIn = new iSelCardIn(0, this[104], this[116])                                             0C0FBB20
add_last(this, iSelCardIn + 44) -> iSelCardIn + 44                                               0C0233E0
debug_text("iSelCardIn:SetFlag(%08x),%08x\n")                                                    0C055D60
iSelCardBuy = new iSelCardBuy(1, this[104], this[116])                                           0C0FFDE0
add_last(this, iSelCardBuy + 44) -> iSelCardBuy + 44                                             0C0233E0
iSelCardRenew = new iSelCardRenew(2, this[104], this[116])                                       0C1031C0
add_last(this, iSelCardRenew + 44) -> iSelCardRenew + 44                                         0C0233E0
iSelCardSucceed = new iSelCardSucceed(3, this[104], this[116])                                   0C105900
add_last(this, iSelCardSucceed + 44) -> iSelCardSucceed + 44                                     0C0233E0
selection_sub_jump_check(this)                                                                   0C11BB20
sound_load_current_stream(0)                                                                     0C141EC0
afterwards: this[4] = iSelCardIn + 44, this[16] = iSelCardSucceed + 44, this[36] = iSelCardIn + 44, this[96] = 0, this[112] = 0
program variables: 0C2FAEA8 = iFont, 0C2FAEB0 = iFader, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C11CC00`, see [sequence/STARTS.md](sequence/STARTS.md)

```
selection_sub_base_exit(this)                                                                    0C11BA00
delete this[116]                                                                                 0C128B20
card_reader_resources_release()                                                                  0C0AF320
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1, this[100] = 0, this[104] = 0, this[112] = 1, this[116] = 0
program variables: 0C2FAEA8 = 0, 0C2FAEB0 = 0
```

### iSelSub02

**Opens** `0C11CFE0`

```
selection_sub_initialize(this)                                                                   0C11B560
    reads /driveA/sprite/select/select_spr.bin.nz
    reads /driveA/sprite/select/select_rip.tbl
    reads /driveA/sprite/select/select_rip.bin.nz
    reads /driveA/model/select/select, models or pictures
iSelMaker = new iSelMaker(0, this[104], 0)                                                       0C12BDA0
add_last(this, iSelMaker + 44) -> iSelMaker + 44                                                 0C0233E0
selection_sub_jump_check(this)                                                                   0C11BB20
sound_load_current_stream(0)                                                                     0C141EC0
afterwards: this[4] = iSelMaker + 44, this[16] = iSelMaker + 44, this[36] = iSelMaker + 44, this[96] = 0, this[112] = 0
program variables: 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C11D360`

```
selection_sub_base_exit(this)                                                                    0C11BA00
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1, this[100] = 0, this[104] = 0, this[112] = 1
```

### iSelSub03

**Opens** `0C11D720`

```
selection_sub_initialize(this) -> 96                                                             0C11B560
this[124] = 32 bytes of memory
get(0, 0)                                                                                        0C133AA0
car_files(0, 0) -> this[124][0]                                                                  0C036060
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
car_base_select(this[124][0], 0) -> 0C297290                                                     0C029000
car_select_palette(this[124][0], 0)                                                              0C028660
car_set_phase_word(this[124][0], 1)                                                              0C0286A0
car_texture_reload(this[124][0], 1)                                                              0C029DA0
car_refresh(this[124][0]) -> this[124][0]                                                        0C029040
this[120] = new AModel("/driveA/model/selcrs/selcrs_pol", "/driveA/model/selcrs/selcrs_tex", 0)  0C057920
    reads /driveA/model/selcrs/selcrs, models or pictures
iSelCar = new iSelCar(0, 0, 0)                                                                   0C12D1E0
add_last(this, iSelCar + 44) -> iSelCar + 44                                                     0C0233E0
selection_sub_jump_check(this)                                                                   0C11BB20
sound_load_current_stream(0)                                                                     0C141EC0
afterwards: this[4] = iSelCar + 44, this[16] = iSelCar + 44, this[36] = iSelCar + 44, this[96] = 0, this[112] = 1, this[116] = 0
program variables: 0C2F4B9C = this[124][0] + 16, 0C2F4BA8 = this[120] + 16, 0C2F4BC4 = 1, 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C11DDC0`

```
selection_sub_base_exit(this)                                                                    0C11BA00
delete this[120]                                                                                 0C058360
delete this[124][0]                                                                              0C026640
release this[124]
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1, this[116] = 1, this[120] = 0, this[124] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### iSelSub0302

**Opens** `0C11E260`

```
selection_sub_initialize(this) -> 96                                                             0C11B560
    reads /driveA/sprite/select/select_spr.bin.nz
    reads /driveA/sprite/select/select_rip.tbl
    reads /driveA/sprite/select/select_rip.bin.nz
    reads /driveA/model/select/select, models or pictures
this[132] = 32 bytes of memory
get(0, 0)                                                                                        0C133AA0
car_files(0, 0) -> this[132][0]                                                                  0C036060
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
car_base_select(this[132][0], 0) -> 0C297290                                                     0C029000
car_select_palette(this[132][0], 0)                                                              0C028660
car_select_fs(this[132][0], 0)                                                                   0C0283C0
car_select_mr(this[132][0], 0)                                                                   0C028400
car_select_bn(this[132][0], 0)                                                                   0C028480
car_select_ss(this[132][0], 0)                                                                   0C0284C0
car_select_rb(this[132][0], 0)                                                                   0C028500
car_select_rw(this[132][0], 0)                                                                   0C028540
car_select_mf(this[132][0], 0)                                                                   0C028580
car_select_ti(this[132][0], 0)                                                                   0C0285C0
car_select_st(this[132][0], 0)                                                                   0C0286C0
car_select_e1(this[132][0], 0)                                                                   0C028720
car_select_e2(this[132][0], 0)                                                                   0C028760
car_set_phase_word(this[132][0], 0)                                                              0C0286A0
car_texture_reload(this[132][0], 3)                                                              0C029DA0
car_refresh(this[132][0]) -> this[132][0]                                                        0C029040
this[128] = new AModel("/driveA/model/s_ground/s_ground_pol", "/driveA/model/s_ground/s_ground_tex", 0) 0C057920
    reads /driveA/model/s_ground/s_ground, models or pictures
iSelMission = new iSelMission(0, this[104], 0)                                                   0C123B60
add_last(this, iSelMission + 44) -> iSelMission + 44                                             0C0233E0
iSelOptCrs = new iSelOptCrs(1, this[104], 0)                                                     0C129240
add_last(this, iSelOptCrs + 44) -> iSelOptCrs + 44                                               0C0233E0
iSelName = new iSelName(2, this[104], 0)                                                         0C1263E0
add_last(this, iSelName + 44) -> iSelName + 44                                                   0C0233E0
selection_sub_jump_check(this)                                                                   0C11BB20
sound_load_current_stream(0)                                                                     0C141EC0
afterwards: this[4] = iSelMission + 44, this[16] = iSelName + 44, this[36] = iSelMission + 44, this[96] = 0, this[112] = 1, this[116] = 0
program variables: 0C2F4B9C = this[132][0] + 16, 0C2F4BA8 = this[128] + 16, 0C2F4BC4 = 1, 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C11EF00`

```
selection_sub_base_exit(this)                                                                    0C11BA00
delete this[128]                                                                                 0C058360
delete this[132][0]                                                                              0C026640
release this[132]
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1, this[100] = 0, this[104] = 0, this[116] = 1, this[128] = 0, this[132] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### iSelSub0303

**Opens** `0C11F400`

```
selection_sub_initialize(this) -> 96                                                             0C11B560
    reads /driveA/sprite/select/select_spr.bin.nz
    reads /driveA/sprite/select/select_rip.tbl
    reads /driveA/sprite/select/select_rip.bin.nz
    reads /driveA/model/select/select, models or pictures
this[136] = new iSprPol("/driveA/model/dc2color/dc2color_pol", "/driveA/model/dc2color/dc2color_tex", 0) 0C145420
    reads /driveA/model/dc2color/dc2color, models or pictures
this[132] = 32 bytes of memory
car_files(0, 0) -> this[132][0]                                                                  0C036060
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
car_base_select(this[132][0], 0) -> 0C297290                                                     0C029000
car_select_palette(this[132][0], 0)                                                              0C028660
car_select_fs(this[132][0], 0)                                                                   0C0283C0
car_select_mr(this[132][0], 0)                                                                   0C028400
car_select_bn(this[132][0], 0)                                                                   0C028480
car_select_ss(this[132][0], 0)                                                                   0C0284C0
car_select_rb(this[132][0], 0)                                                                   0C028500
car_select_rw(this[132][0], 0)                                                                   0C028540
car_select_mf(this[132][0], 0)                                                                   0C028580
car_select_ti(this[132][0], 0)                                                                   0C0285C0
car_select_st(this[132][0], 0)                                                                   0C0286C0
car_select_e1(this[132][0], 0)                                                                   0C028720
car_select_e2(this[132][0], 0)                                                                   0C028760
car_set_phase_word(this[132][0], 0)                                                              0C0286A0
car_texture_reload(this[132][0], 3)                                                              0C029DA0
car_refresh(this[132][0]) -> this[132][0]                                                        0C029040
this[128] = new AModel("/driveA/model/s_ground/s_ground_pol", "/driveA/model/s_ground/s_ground_tex", 0) 0C057920
    reads /driveA/model/s_ground/s_ground, models or pictures
D2S_SelColor = new D2S_SelColor(0, this[104][44], this[136])                                     0C16FD80
add_last(this, D2S_SelColor + 44) -> D2S_SelColor + 44                                           0C0233E0
selection_sub_jump_check(this)                                                                   0C11BB20
sound_load_current_stream(0)                                                                     0C141EC0
afterwards: this[4] = D2S_SelColor + 44, this[16] = D2S_SelColor + 44, this[36] = D2S_SelColor + 44, this[96] = 0, this[112] = 1, this[116] = 0
program variables: 0C2F4B9C = this[132][0] + 16, 0C2F4BA8 = this[128] + 16, 0C2F4BC4 = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C11FB80`

```
selection_sub_base_exit(this)                                                                    0C11BA00
delete this[136] (iSprite)                                                                       0C1456C0
delete this[128]                                                                                 0C058360
delete this[132][0]                                                                              0C026640
release this[132]
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1, this[100] = 0, this[104] = 0, this[116] = 1, this[128] = 0, this[132] = 0, this[136] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### iSelSub04

**Opens** `0C120080`, see [versus/link.cpp](versus/link.cpp)

```
selection_sub_initialize(this)                                                                   0C11B560
    reads /driveA/sprite/select/select_spr.bin.nz
    reads /driveA/sprite/select/select_rip.tbl
    reads /driveA/sprite/select/select_rip.bin.nz
    reads /driveA/model/select/select, models or pictures
this[116] = new iSprPol("/driveA/model/cardcheck/cardcheck_pol", "/driveA/model/cardcheck/cardcheck_tex", 0) 0C145420
    reads /driveA/model/cardcheck/cardcheck, models or pictures
this[120] = new iSprPol("/driveA/model/cardcheck_car/cardcheck_car_pol", "/driveA/model/cardcheck_car/cardcheck_car_tex", 0) 0C145420
    reads /driveA/model/cardcheck_car/cardcheck_car, models or pictures
share_player(10)                                                                                 0C16DB80
iSelCardCheck = new iSelCardCheck(0, this[104][44], this[116])                                   0C1097E0
add_last(this, iSelCardCheck + 44) -> iSelCardCheck + 44                                         0C0233E0
iSelSaveCheck = new iSelSaveCheck(1, this[104][44], this[116])                                   0C10E500
add_last(this, iSelSaveCheck + 44) -> iSelSaveCheck + 44                                         0C0233E0
iSelRenewCardCheck = new iSelRenewCardCheck(2, this[104][44], this[116])                         0C10E9C0
add_last(this, iSelRenewCardCheck + 44) -> iSelRenewCardCheck + 44                               0C0233E0
selection_sub_jump_check(this)                                                                   0C11BB20
sound_load_current_stream(0)                                                                     0C141EC0
afterwards: this[4] = iSelCardCheck + 44, this[16] = iSelRenewCardCheck + 44, this[36] = iSelCardCheck + 44, this[96] = 0, this[112] = 0
program variables: 0C2F4BC4 = 1, 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C120C40`, see [sequence/STARTS.md](sequence/STARTS.md)

```
selection_sub_base_exit(this)                                                                    0C11BA00
delete this[116] (iSprite)                                                                       0C1456C0
delete this[120] (iSprite)                                                                       0C1456C0
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1, this[100] = 0, this[104] = 0, this[112] = 1, this[116] = 0, this[120] = 0
```

### iSelSub0402

**Opens** `0C121040`

```
selection_sub_initialize(this) -> 96                                                             0C11B560
    reads /driveA/sprite/select/select_spr.bin.nz
    reads /driveA/sprite/select/select_rip.tbl
    reads /driveA/sprite/select/select_rip.bin.nz
    reads /driveA/model/select/select, models or pictures
this[116] = new iSelObj("/driveA/model/select0402/select0402_pol", "/driveA/model/select0402/select0402_tex", "/driveA/sprite/select0402/select0402_spr") 0C1288A0
    reads /driveA/sprite/select0402/select0402_spr.bin.nz
    reads /driveA/sprite/select0402/select0402_rip.tbl
    reads /driveA/sprite/select0402/select0402_rip.bin.nz
    reads /driveA/model/select0402/select0402, models or pictures
iSelGameMode = new iSelGameMode(0, this[104], this[116])                                         0C124FA0
    reads /driveA/model/mode_bunta/mode_bunta, models or pictures
add_last(this, iSelGameMode + 44) -> iSelGameMode + 44                                           0C0233E0
iSelEnd = new iSelEnd(3)                                                                         0C1235A0
add_last(this, iSelEnd + 44) -> iSelEnd + 44                                                     0C0233E0
selection_sub_jump_check(this)                                                                   0C11BB20
sound_load_current_stream(1) -> 1                                                                0C141EC0
    reads /driveA/sound/pack/SELECT.bin.nz
afterwards: this[4] = iSelGameMode + 44, this[16] = iSelEnd + 44, this[36] = iSelGameMode + 44, this[96] = 0, this[112] = 0
program variables: 0C31CE40 = 01000000, 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C121520`, see [sequence/STARTS.md](sequence/STARTS.md)

```
selection_sub_base_exit(this)                                                                    0C11BA00
delete this[116]                                                                                 0C128B20
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1, this[100] = 0, this[104] = 0, this[112] = 1, this[116] = 0
```

### iSelSub05

**Opens** `0C121900`

```
selection_sub_initialize(this) -> 96                                                             0C11B560
iSndMgr::ChangeSndSeq(1)                                                                         0C1416A0
    reads /driveA/sound/pack/PACK21.bin.nz
iSelCrs = new iSelCrs(0, 0, 0)                                                                   0C114200
add_last(this, iSelCrs + 44) -> iSelCrs + 44                                                     0C0233E0
iSelRival = new iSelRival(1, 0, 0)                                                               0C131020
add_last(this, iSelRival + 44) -> iSelRival + 44                                                 0C0233E0
iSelEnd = new iSelEnd(3)                                                                         0C1235A0
add_last(this, iSelEnd + 44) -> iSelEnd + 44                                                     0C0233E0
selection_sub_jump_check(this)                                                                   0C11BB20
sound_load_current_stream(1) -> 1                                                                0C141EC0
    reads /driveA/sound/pack/SELECT.bin.nz
routine(64 bytes) -> 1                                                                           0C142FC0
afterwards: this[4] = iSelCrs + 44, this[16] = iSelEnd + 44, this[36] = iSelCrs + 44, this[96] = 0, this[112] = 0
program variables: 0C31DE08 = 64 bytes, 0C31DE0C = 32 bytes, 0C31DE58 = 1, 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C121FA0`

```
selection_sub_base_exit(this)                                                                    0C11BA00
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1, this[112] = 1
```

### iSelSub10

**Opens** `0C122360`

```
selection_sub_initialize(this) -> 96                                                             0C11B560
    reads /driveA/sprite/select/select_spr.bin.nz
    reads /driveA/sprite/select/select_rip.tbl
    reads /driveA/sprite/select/select_rip.bin.nz
    reads /driveA/model/select/select, models or pictures
this[120] = new iSelObj("/driveA/model/select01/select01_pol", "/driveA/model/select01/select01_tex", "/driveA/sprite/select01/select01_spr") 0C1288A0
    reads /driveA/sprite/select01/select01_spr.bin.nz
    reads /driveA/sprite/select01/select01_rip.tbl
    reads /driveA/sprite/select01/select01_rip.bin.nz
    reads /driveA/model/select01/select01, models or pictures
this[124] = new iSelObj("/driveA/model/select0302/select0302_pol", "/driveA/model/select0302/select0302_tex", "/driveA/sprite/select0302/select0302_spr") 0C1288A0
    reads /driveA/sprite/select0302/select0302_spr.bin.nz
    reads /driveA/sprite/select0302/select0302_rip.tbl
    reads /driveA/sprite/select0302/select0302_rip.bin.nz
    reads /driveA/model/select0302/select0302, models or pictures
this[128] = new iSelObj("/driveA/model/select04/select04_pol", "/driveA/model/select04/select04_tex", "/driveA/sprite/select04/select04_spr") 0C1288A0
    reads /driveA/sprite/select04/select04_spr.bin.nz
    reads /driveA/sprite/select04/select04_rip.tbl
    reads /driveA/sprite/select04/select04_rip.bin.nz
    reads /driveA/model/select04/select04, models or pictures
this[112] = 32 bytes of memory
get(0, 0)                                                                                        0C133AA0
car_files(0, 0) -> this[112][0]                                                                  0C036060
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
car_set_phase_word(this[112][0], 0)                                                              0C0286A0
car_refresh(this[112][0]) -> this[112][0]                                                        0C029040
this[116] = new AModel("/driveA/model/selcrs/selcrs_pol", "/driveA/model/selcrs/selcrs_tex", 0)  0C057920
    reads /driveA/model/selcrs/selcrs, models or pictures
number() -> 1679                                                                                 0C1928E0
set_menu_clock(1679) -> 1679                                                                     0C1346A0
iSelCardInfo = new iSelCardInfo(0, this[104], this[120])                                         0C0FF120
add_last(this, iSelCardInfo + 44) -> iSelCardInfo + 44                                           0C0233E0
iSelCardBuy = new iSelCardBuy(1, this[104], this[120])                                           0C0FFDE0
add_last(this, iSelCardBuy + 44) -> iSelCardBuy + 44                                             0C0233E0
iSelName = new iSelName(2, this[104], this[124])                                                 0C1263E0
add_last(this, iSelName + 44) -> iSelName + 44                                                   0C0233E0
iSelSave = new iSelSave(4, this[104], this[128])                                                 0C132600
add_last(this, iSelSave + 44) -> iSelSave + 44                                                   0C0233E0
iSelEnd = new iSelEnd(5)                                                                         0C1235A0
add_last(this, iSelEnd + 44) -> iSelEnd + 44                                                     0C0233E0
sound_load_current_stream(0)                                                                     0C141EC0
afterwards: this[4] = iSelCardInfo + 44, this[16] = iSelEnd + 44, this[36] = iSelCardInfo + 44, this[96] = 0, this[132] = 1, this[136] = 0
program variables: 0C2F4B9C = this[112][0] + 16, 0C2F4BA8 = this[116] + 16, 0C2F4BC4 = 1, 0C31CE34 = 1679, 0C31CE38 = 160, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C123400`, see [sequence/STARTS.md](sequence/STARTS.md)

```
selection_sub_base_exit(this)                                                                    0C11BA00
delete this[120]                                                                                 0C128B20
delete this[124]                                                                                 0C128B20
delete this[128]                                                                                 0C128B20
delete this[116]                                                                                 0C058360
delete this[112][0]                                                                              0C026640
release this[112]
afterwards: this[4] = this + 16, this[16] = this, this[36] = this + 16, this[96] = 1, this[100] = 0, this[104] = 0, this[112] = 0, this[116] = 0, this[120] = 0, this[124] = 0, this[128] = 0, this[136] = 1
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### iSelTACrs

**Opens** `0C135300`

```
open_course_screen(this) -> 1                                                                    0C1375E0
    reads /driveA/sound/pack/SELECT.bin.nz
number_of_courses() -> 9                                                                         0C134760
delete 32 bytes                                                                                  0C1B3960
this[488] = new krBoundSelect(9, 0, 1)                                                           0C1B3800
sound_load_current_stream(1)                                                                     0C141EC0
afterwards: this[208] = 12288, this[236] = 0.6681786, this[252] = -0.8314697, this[256] = -0.5555702, this[264] = 0.8314697, this[268] = -0.5555702, this[272] = 0.7466614, this[280] = -0.6652043, this[284] = -0.7466614, this[292] = -0.6652043, this[296] = 5, this[300] = 14, this[304] = 1, this[308] = 2, this[316] = 0, this[440] = 15, this[444] = 1, this[460] = 30, this[476] = 1, this[480] = 9
program variables: 0C31CE34 = 1679
```

**Closes** `0C135880`, see [hardware/README.md](hardware/README.md)

```
vs_course_screen_release(this)                                                                   0C138C80
afterwards: this[448] = 0, this[488] = 0, this[660] = 0, this[676] = 0
```

### iSelVsConfirm

**Opens** `0C1391A0`

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
number() -> 15                                                                                   0C192560
this[396] = new iFader()                                                                         0C0C4F60
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::loadModel(krSelMgr, 8, 1)                                                              0C1BB720
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::loadModel(krSelMgr, 30, 1)                                                             0C1BB720
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::loadModel(krSelMgr, 2, 1)                                                              0C1BB720
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::loadModel(krSelMgr, 5, 1)                                                              0C1BB720
afterwards: this[388] = 15, this[392] = 1
program variables: 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C1399A0`

```
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::unloadModel(krSelMgr, 8)                                                               0C1BB780
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::unloadModel(krSelMgr, 30)                                                              0C1BB780
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::unloadModel(krSelMgr, 2)                                                               0C1BB780
slot_manager_get() -> krSelMgr                                                                   0C1BAF40
krSelMgr::unloadModel(krSelMgr, 5)                                                               0C1BB780
delete this[396]                                                                                 0C0C5180
afterwards: this[396] = 0
```

### iSelVsCrs

**Opens** `0C1375E0`, see [time_attack/opening.h](time_attack/opening.h)

```
ui_list_initialize_once(this[676])                                                               0C1BBC00
selection_screen_view_initialize(this + 4)                                                       0C112BA0
number_of_courses() -> 9                                                                         0C134760
number() -> 30                                                                                   0C1925E0
number() -> 15                                                                                   0C192560
this[448] = new iFader()                                                                         0C0C4F60
debug_text("RecC: %d\n")                                                                         0C055D60
debug_text("RecD: %d\n")                                                                         0C055D60
debug_text("RecT: %d\n") -> 160                                                                  0C055D60
debug_text("RecW: %d\n")                                                                         0C055D60
course_in_menu(0)                                                                                0C134780
this[488] = new krBoundSelect(9, 0, 1)                                                           0C1B3800
number() -> 1679                                                                                 0C192940
set_menu_clock(1679) -> 1679                                                                     0C1346A0
course_in_menu(0)                                                                                0C134780
course_sound_selection(0, 0)                                                                     0C191D60
this[660] = new course_sound_setup_construct(0, 0, local)                                        0C113FA0
three_channel_snapshot(0C2FC494) -> 3                                                            0C0D4260
sound_load_current_stream(1) -> 1                                                                0C141EC0
    reads /driveA/sound/pack/SELECT.bin.nz
afterwards: this[208] = 12288, this[236] = 0.6681786, this[252] = -0.8314697, this[256] = -0.5555702, this[264] = 0.8314697, this[268] = -0.5555702, this[272] = 0.7466614, this[280] = -0.6652043, this[284] = -0.7466614, this[292] = -0.6652043, this[296] = 5, this[300] = 14, this[304] = 1, this[308] = 2, this[316] = 0, this[440] = 15, this[444] = 1, this[460] = 30, this[476] = 1, this[480] = 9
program variables: 0C31CE34 = 1679
```

**Closes** `0C138C80`, see [hardware/README.md](hardware/README.md)

```
release_only(this[660])                                                                          0C113FE0
delete this[676]                                                                                 0C1BBB80
delete this[488]                                                                                 0C1B3960
delete this[448]                                                                                 0C0C5180
afterwards: this[448] = 0, this[488] = 0, this[660] = 0, this[676] = 0
```

### iSelVsWait

**Opens** `0C139E80`, see [versus/opening.h](versus/opening.h)

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
this[224] = new ATenjijo(0)                                                                      0C077C80
    reads /driveA/model/selcrs2/selcrs2, models or pictures
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
this[32] = new iSprPol("/driveA/model/selvswait/selvswait_pol", "/driveA/model/selvswait/selvswait_tex", 0) 0C145420
    reads /driveA/model/selvswait/selvswait, models or pictures
this[264] = new iSprPol("/driveA/model/select/select_pol", "/driveA/model/select/select_tex", 0) 0C145420
    reads /driveA/model/select/select, models or pictures
this[256] = new iSprPol("/driveA/model/cardcheck/cardcheck_pol", "/driveA/model/cardcheck/cardcheck_tex", 0) 0C145420
    reads /driveA/model/cardcheck/cardcheck, models or pictures
this[260] = new iSprPol("/driveA/model/cardcheck_car/cardcheck_car_pol", "/driveA/model/cardcheck_car/cardcheck_car_tex", 0) 0C145420
    reads /driveA/model/cardcheck_car/cardcheck_car, models or pictures
vs_wait_prepare_glyphs(this)                                                                     0C13B180
    reads /driveA/model/cardcheck/cardfont_k, models or pictures
    reads /driveA/model/cardcheck/cardfont, models or pictures
    reads /driveA/model/cardcheck/cardfont_h, models or pictures
    reads /driveA/model/cardcheck/cardfont_a, models or pictures
sprite_polygon_position(this[32], 3)                                                             0C1466E0
number() -> 15                                                                                   0C192560
this[56] = new iFader()                                                                          0C0C4F60
showroom_advance_heading(this[224], 252, 248, 0C92F0E2) -> 44                                    0C078680
number() -> 1279                                                                                 0C1929C0
set_menu_clock(1279)                                                                             0C1346A0
card_places(this)                                                                                0C13B6A0
card_time_places(this)                                                                           0C13C180
afterwards: this[48] = 15, this[52] = 1, this[196] = 1, this[204] = 13, this[232] = -6.283185, this[236] = -6.283185, this[240] = 0.04908739, this[244] = 0.04908739, this[248] = -6.0, this[252] = -6.0, this[312] = 1, this[1392] = 1.2, this[1400] = 3.36, this[1404] = -0.8799999, this[1412] = 3.36, this[1416] = -0.4999998, this[1428] = -1.46
program variables: 0C2F4B9C = this[224][4] + 16, 0C2F4BA8 = this[228][816] + 16, 0C2F4BC4 = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C13AD60`

```
delete this[256] (iSprite)                                                                       0C1456C0
delete this[264] (iSprite)                                                                       0C1456C0
delete this[260] (iSprite)                                                                       0C1456C0
delete this[56]                                                                                  0C0C5180
delete this[32] (iSprite)                                                                        0C1456C0
delete this[224]                                                                                 0C0785A0
afterwards: this[32] = 0, this[56] = 0, this[224] = 0, this[256] = 0, this[260] = 0, this[264] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98
```

### iTestRun

**Opens** `0C14F220`, see [devtools/manga.h](devtools/manga.h) (measured up to the point where it needs something real)

```
this[52] = new ARace(this + 48, 0, local)                                                        0C05D240
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
ARace::Init(this[52])                                                                            0C05FAE0
    reads /driveA/model/course/k_df2/df2_pol_a.tbl
    reads /driveA/model/course/k_df2/df2_pol_a.bin.nz
    reads /driveA/model/course/k_df/df, models or pictures
    reads /driveA/model/course/k_df2/df2_pol_b.tbl
    reads /driveA/model/course/k_df2/df2_pol_b.bin.nz
    reads /driveA/model/course/k_df2/df2_pol_c.tbl
    reads /driveA/model/course/k_df2/df2_pol_c.bin.nz
    reads /driveA/model/course/k_df/df, models or pictures
    reads /driveA/model/course/k_df2/df2_etc_f, models or pictures
    reads /driveA/binary/k_df_colli_0.bin.nz
    reads /driveA/binary/PATH_dfi_0.bin
    reads /driveA/binary/PATH_dfo_0.bin
    reads /driveA/binary/PATH_dfi_1.bin
    reads /driveA/binary/PATH_dfo_1.bin
    reads /driveA/path/k_df_path.bin
    reads /driveA/path/k_df_path_l.bin
    reads /driveA/path/k_df_path_r.bin
    reads /driveA/env/k_df1_path_env.bin
    reads /driveA/path/k_df_sdw.bin
    reads /driveA/path/k_df_path_gal01.bin
    ... 26 like these ...
    reads /driveA/path/k_df_path_gal28.bin
    reads /driveA/tree/k_df_path_tree_lg_l.bin
    reads /driveA/tree/k_df_path_tree_lg_r.bin
    reads /driveA/tree/k_df_path_tree_md_l.bin
    reads /driveA/tree/k_df_path_tree_md_r.bin
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
    reads /driveA/model/lightobj/lightobj, models or pictures
    reads /driveA/model/car/toyota_ae86t/toyota_ae86t, models or pictures
    reads /driveA/parts/toyota_ae86t.bin
    reads /driveA/model/shadow/sdwtoy_ae86t/sdwtoy_ae86t, models or pictures
    reads /driveA/model/numberplate/numberplate, models or pictures
    reads /driveA/model/lightobj/lightobj, models or pictures
    reads /driveA/envtex/y_eff_env_df_n_t.bin
    reads /driveA/envtex/y_eff_env_df_n_b.bin
    reads /driveA/envtex/y_eff_env_df_n_l.bin
    reads /driveA/envtex/y_eff_env_df_n_r.bin
    reads /driveA/model/effect/taillight/taillight, models or pictures
    reads /driveA/sprite/game2d/game2d_spr.bin.nz
    reads /driveA/sprite/game2d/game2d_rip.tbl
    reads /driveA/sprite/game2d/game2d_rip.bin.nz
    reads /driveA/model/game2d/game2d, models or pictures
    reads /driveA/model/levelup/levelup_dr, models or pictures
    reads /driveA/model/interrupt/interrupt02, models or pictures
    reads /driveA/model/face/face_ituk, models or pictures
    reads /driveA/model/navi/navi_df, models or pictures
    reads /driveA/model/leaf/leaf, models or pictures
program variables: 0C2EEF6C = 0C99A8D4, 0C2F4B94 = 2, 0C2F4B9C = this[52][1036][332] + 16, 0C2F4BA8 = this[52][1256][8] + 16, 0C2F4BC4 = 1, 0C31C9A0 = 3, 0C31C9A4 = 1, 0C31C9B8 = 7, 0C37C74C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37C778 = 967EB0E7, 0C37F144 = 0, 0C4004D8 = 0, 0C4007EC = 0, and 42 more up to 0C400948
```

**Closes** `0C14FBC0`, see [devtools/README.md](devtools/README.md)

```
race_resource_release(this[52])                                                                  0C0600E0
delete this[52] (ANetworkNode)                                                                   0C05F900
iSndMgr::ChangeSndSeq(0)                                                                         0C1416A0
afterwards: this[52] = 0
program variables: 0C2F4B9C = 0C2F4BA8, 0C2F4BA8 = 0C2F4B98, 0C31DE0C = 32 bytes, 0C31DE58 = 0
```

### iUserTestF

**Opens** `0C153C40`, see [devtools/README.md](devtools/README.md)

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
write_global(0)                                                                                  0C1F9EE0
remove_children(this)                                                                            0C075DA0
this[36] = new SelectCondition()                                                                 0C228E80
add_last(this + 32, this[36]) -> this[36]                                                        0C0233E0
this[36][4] = new AiRivalScene()                                                                 0C228E80
add_last(this + 32, this[36][4]) -> this[36][4]                                                  0C0233E0
this[36][4][4] = new SelectCondition()                                                           0C228E80
add_last(this + 32, this[36][4][4]) -> this[36][4][4]                                            0C0233E0
AiRivalScene[4][4][4] = new ARivalRace(this, 0CB534C8, 1)                                        0C0903C0
this[36][4][4][4] = new AVisitCourseLoading(this, AiRivalScene[4][4][4], local)                  0C08F920
add_last(this + 32, this[36][4][4][4]) -> this[36][4][4][4]                                      0C0233E0
add_last(this + 32, AiRivalScene[4][4][4]) -> AiRivalScene[4][4][4]                              0C0233E0
this[48] = new AiRivalScene()                                                                    0C228E80
add_last(this + 32, this[48]) -> this[48]                                                        0C0233E0
start_child(this, 0)                                                                             0C0759C0
program variables: 0C31F854 = 1, 0C31F858 = 1, 0C31F85C = 1, 0C31F860 = 1, 0C31F864 = 1, 0C31F868 = 1, 0C31F86C = 1, 0C31F870 = 1, 0C31F874 = 1, 0C31F878 = 1, 0C31F87C = 1, 0C31F880 = 1, 0C31F884 = 1, 0C31F888 = 1, 0C31F88C = 1, 0C31F890 = 1, and 51 more up to 0C37F144
```

**Closes** `0C154F00`

### krModeSelectMain

**Opens** `0C1BC7E0`, see [devtools/README.md](devtools/README.md)

```
debug_text("krModeSelectMain::Init()\n") -> this                                                 0C055D60
network_mode() -> 1                                                                              0C160160
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
call(this)                                                                                       0C118F20
krSelMgr::createInstance() -> krSelMgr                                                           0C1BAD40
change_part(this, 0) -> krSelMgr                                                                 0C023500
sound_load_current_stream(0)                                                                     0C141EC0
afterwards: this[96] = 0, this[104] = 1
program variables: 0C340008 = krSelMgr, 0C34000C = 1, 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37F144 = 0
```

**Closes** `0C1BC8C0`, see [devtools/README.md](devtools/README.md)

```
debug_text("krModeSelectMain::Exit()\n")                                                         0C055D60
selection_main_exit(this)                                                                        0C119040
krSelMgr::releaseInstance()                                                                      0C1BAEC0
afterwards: this[36] = 0, this[96] = 1, this[104] = 0
program variables: 0C340008 = 0, 0C34000C = 0
```

### mBuntaChallengeTest

**Opens** `0C1B1FE0`, see [devtools/README.md](devtools/README.md)

```
ANaomi::Reset(0C2F4B94)                                                                          0C059F80
write_global(0)                                                                                  0C1F9EE0
remove_children(this)                                                                            0C075DA0
this[36] = new mBuntaSelectCondition()                                                           0C228E80
add_last(this + 32, this[36]) -> this[36]                                                        0C0233E0
this[36][4] = new BuntaScene()                                                                   0C228E80
add_last(this + 32, this[36][4]) -> this[36][4]                                                  0C0233E0
this[36][4][4] = new mBuntaSelectCondition()                                                     0C228E80
add_last(this + 32, this[36][4][4]) -> this[36][4][4]                                            0C0233E0
this[36][4][4][4] = new hBuntaWon(this, 0C182620, 0CB534C4)                                      0C182620
add_last(this + 32, this[36][4][4][4]) -> this[36][4][4][4]                                      0C0233E0
this[48] = new hBuntaLost(this, 0CB534C8)                                                        0C182920
add_last(this + 32, this[48]) -> this[48]                                                        0C0233E0
start_child(this, 0)                                                                             0C0759C0
program variables: 0C37C758 = 0, 0C37C75C = 0, 0C37C760 = 0, 0C37C778 = 0, 0C37F144 = 0
```

**Closes** `0C1B2F40`

### mBuntaSelectCondition

**Opens** `0C1B2FC0`, see [devtools/conditions.h](devtools/conditions.h)

**Closes** `0C1B35A0`

### SelectCondition

**Opens** `0C154F80`, see [devtools/conditions.h](devtools/conditions.h)

**Closes** `0C155FA0`

### yEngineTest

**Opens** `0C1BCB60`, see [devtools/README.md](devtools/README.md)

```
afterwards: this[432] = 22
```

**Closes** `0C1BCFE0`, see [devtools/README.md](devtools/README.md)

```
missing_object(0)                                                                                00000000
iSndMgr::ChangeSndSeq(0)                                                                         0C1416A0
program variables: 0C31DE0C = 32 bytes, 0C31DE58 = 0
```
