# What every object starts with

Creating objects is a quarter of the program and explains nothing by itself: ask for memory, call the parent's constructor, set the table of methods, set some fields. So nobody wrote it out by hand. This list was
**measured**: a small program (not included) runs 498 constructors of the original in the test processor, in memory full of a pattern, and looks at what changed. 480 ran to the end. Loading, drawing and hardware are cut out, so
a field that comes from a file is missing or zero here. Where a constructor needs something that is not there (another object, a chip), it got zeros.

How to read an entry: numbers in front are offsets in bytes. *Inside* are objects that are part of this one, *made with it* are others it asked memory for, with their names if they have one. *Starts with* are the fields
that are not zero. `itself` pointers, which only mean "empty list", are left out. Class names are Sega's ([CLASSES.md](CLASSES.md)). What the fields mean is said in the folder of the subject, if we know.


### A2DView

At least 320 bytes. Made by `0C06AD00`, a copy nothing calls. Built on `LView`.

Inside: 28 `LN2Cell`, 44 `LN2Cell`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 316.

### AAdvertise

384 bytes. Made by `0C02ABC0`. Built on `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Made with it: 36 `AWarningSeq`, 48 `AAdvWait`, 68 `AWarningSeq`, 80 a block of 64 bytes, 344 `AReplay`, 356 `iAdvScene`, 360 `iGasStand`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 92 = -1.

Zero: 0 to 4, 16 to 20, 88, 336 to 340.

Taken apart by `0C02C7E0`, which was not measured to the end.

### AAdvRanking

192 bytes. Made by `0C02E8A0`. Built on `AAdvSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 0 (byte).

Zero: 0 to 4, 16 to 20, 84 to 88, 120, 132 to 140.

Taken apart by `0C02EA20`, which was not measured to the end.

### AAdvSubSeq

At least 84 bytes. Made by `0C02E120`. Built on `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 0 (byte).

Zero: 0 to 4, 16 to 20.

Taken apart by `0C02E440`, which was not measured to the end.

### AAdvWait

352 bytes. Made by `0C02FAE0`. Built on `AAdvSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 0 (byte).

Zero: 0 to 4, 16 to 20, 84 to 88.

Taken apart by `0C02FC40`, which was not measured to the end.

### AApplication

At least 64 bytes. Made by `0C0302A0`, measured up to the point where it needs something real. Built on `ambNetworkIF`, `LApplication`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 56 = 0 (two bytes).

Zero: 44 to 48.

### AAwaiting

384 bytes. Made by `0C030780`. Built on `AGameSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 84 to 92.

Taken apart by `0C0308E0`.

### ABackView

At least 320 bytes. Made by `0C06AC60`, a copy nothing calls. Built on `LView`.

Inside: 28 `LN2Cell`, 44 `LN2Cell`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 316.

### ACardClean

96 bytes. Made by `0C0355C0`. Built on `AAdvSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 0 (byte), 88 = 1 (byte).

Zero: 0 to 4, 16 to 20.

Taken apart by `0C035720`, which was not measured to the end.

### ACarViewer

832 bytes. Made by `0C036640`. Built on `LSeqNode`.

Inside: 232 `CSampleCamera`, 480 `ALightManager`, 496 `LN2Cell`, 512 `LN2Cell`, 516 `LN2List`, 532 `CAVector`, 552 `AParallelLight`, 556 `AParallelLight`, 596 `CAVector`, 612 `AParallelLight`, 616 `AParallelLight`, 656 `CAVector`, 672 `AParallelLight`, 676 `AParallelLight`, 716 `CAVector`.

Starts with: 8 = 'SEQN', 140 = -32, 148 = `0D000020`, 156 = `0D000020`, 172 = 00FEEFA0, 176 = `0D000000`, 180 = `0DFEEFE0`, 184 = `0D000000`, 188 = `0DFEEFE0`, 204 = 128, 220 = 1, 492 = 'CELL', 508 = 'CELL', 520 = 0.2, 524 = 0.2, 528 = 0.2, 536 = 1.0, 548 = 'CELL', 564 = A5010101, 572 = 1.0, 576 = 1.0, 580 = 1.0, 588 = -1.0, 608 = 'CELL', 624 = A5010101, 632 = 1.0, 636 = 1.0, 640 = 1.0, 648 = -1.0, 668 = 'CELL', 684 = A5010101, 692 = 1.0, 696 = 1.0, 700 = 1.0, 708 = -1.0, 736 = 51, 740 = 127, 744 = 63, 748 = 153.

Zero: 0 to 4, 16 to 20, 28, 144, 152, 160 to 168, 192 to 200, 208 to 216, 228, 476, 540 to 544, 560, 568, 584, 592, 600 to 604, 620, 628, 644, 652, 660 to 664, 680, 688, 704, 712, 720 to 732, 752 to 804.

Taken apart by `0C036D40`.

### ACaution

352 bytes. Made by `0C039740`. Built on `AAdvSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 0 (byte).

Zero: 0 to 4, 16 to 20, 332 to 336.

Taken apart by `0C0398A0`, which was not measured to the end.

### ACheckTA

96 bytes. Made by `0C07E080`. Built on `AGameSubSeq`, `ATimeAttackSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80.

Taken apart by `0C07E260`.

### AContinueEC

At least 84 bytes. Made by `0C16AD40`. Built on `AGameSubSeq`, `ATimeAttackSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80.

Taken apart by `0C16AF20`.

### AContinueTA

512 bytes. Made by `0C07FB80`. Built on `AGameSubSeq`, `ATimeAttackSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 100, 476, 484 to 496.

Taken apart by `0C07FD60`.

### ACountDown

At least 28 bytes. Made by `0C05AC20`. Built on `LEvent`, `AEvent`.

Starts with: 8 = 'EVNT', 16 = 0 (byte), 20 = 240.

Zero: 0 to 4, 24.

### ACounter

16 bytes. Made by `0C039DE0`.

Zero: 4 to 12.

Taken apart by `0C039F00`.

### ACourse

At least 108 bytes. Made by `0C03A0A0`. Built on `ACheckLdBG_IF`, `AObjPutIF`, `ALightIF`.

Made with it: 60 `ALightManagerArray`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 0 (byte).

Zero: 24 to 56, 64 to 68, 80, 100 to 104.

Taken apart by `0C03A260`, which releases everything made with it.

### ACourse3

At least 332 bytes. Made by `0C19ACC0`. Built on `ACourse`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 60 `ALightManagerArray`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 0 (byte).

Zero: 24 to 56, 64 to 68, 80, 100 to 104, 112 to 132, 140 to 156, 176 to 188.

Taken apart by `0C19AF20`, which releases everything made with it.

### ACourse_DF

At least 132 bytes. Made by `0C03ED40`, a copy nothing calls. Built on `ACourseL`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`, 116 `AModel`, 120 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 128 = 1 (byte).

Zero: 36 to 56, 64 to 68, 80, 100, 124.

### ACourse_DF2

At least 132 bytes. Made by `0C03F0C0`, a copy nothing calls. Built on `ACourseL`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`, 116 `AModel`, 120 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 128 = 1 (byte).

Zero: 36 to 56, 64 to 68, 80, 100, 124.

### ACourse_DF2_21

At least 1388 bytes. Made by `0C19DDC0`. Built on `ACourseL21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`, 340 `AModel`, 344 `AModel`, 1252 `ATreePath`, 1256 `ATreePath`, 1260 `ATreePath`, 1264 `ATreePath`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29EE58`, 96 = 1 (byte), 352 = 1 (byte).

Zero: 48 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 348, 1380 to 1384.

Taken apart by `0C19E2C0`, which releases everything made with it.

### ACourse_DF_21

At least 1388 bytes. Made by `0C19D1A0`. Built on `ACourseL21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`, 340 `AModel`, 344 `AModel`, 1252 `ATreePath`, 1256 `ATreePath`, 1260 `ATreePath`, 1264 `ATreePath`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29EE58`, 96 = 1 (byte), 352 = 1 (byte).

Zero: 48 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 348, 1380 to 1384.

Taken apart by `0C19D6A0`, which releases everything made with it.

### ACourse_DFA

At least 132 bytes. Made by `0C03F440`. Built on `ACourseL`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`, 116 `AModel`, 120 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29EE58`, 96 = 1 (byte), 128 = 1 (byte).

Zero: 48 to 56, 64 to 68, 80, 100, 124.

Taken apart by `0C03FB60`, which releases everything made with it.

### ACourse_EZ

At least 124 bytes. Made by `0C03D860`, a copy nothing calls. Built on `ACourseM`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 120 = 1.

Zero: 36 to 56, 64 to 68, 80, 100, 116.

### ACourse_EZ2

At least 124 bytes. Made by `0C03DC00`, a copy nothing calls. Built on `ACourseM`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 120 = 1.

Zero: 36 to 56, 64 to 68, 80, 100, 116.

### ACourse_EZ2_21

1280 bytes. Made by `0C19F4C0`. Built on `ACourseM21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29ED94`, 96 = 1 (byte), 344 = 1.

Zero: 44 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 340, 1260 to 1264, 1272.

Taken apart by `0C19F700`, which releases everything made with it.

### ACourse_EZ_21

1312 bytes. Made by `0C19EA40`. Built on `ACourseM21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`, 1280 `ACrows`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29ED94`, 96 = 1 (byte), 344 = 1.

Zero: 48 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 340, 1260 to 1264, 1272.

Taken apart by `0C19EDE0`, which releases everything made with it.

### ACourse_HD

At least 132 bytes. Made by `0C03E640`, a copy nothing calls. Built on `ACourseL`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`, 116 `AModel`, 120 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 128 = 1 (byte).

Zero: 36 to 56, 64 to 68, 80, 100, 124.

### ACourse_HD2

At least 132 bytes. Made by `0C03E9C0`, a copy nothing calls. Built on `ACourseL`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`, 116 `AModel`, 120 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 128 = 1 (byte).

Zero: 36 to 56, 64 to 68, 80, 100, 124.

### ACourse_HD21

At least 1392 bytes. Made by `0C19FDE0`. Built on `ACourseL21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`, 340 `AModel`, 344 `AModel`, 1252 `ATreePath`, 1256 `ATreePath`, 1260 `ATreePath`, 1264 `ATreePath`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29EDE0`, 96 = 1 (byte), 352 = 1 (byte).

Zero: 48 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 348, 1388.

Taken apart by `0C1A02C0`, which releases everything made with it.

### ACourse_HD2_21

At least 1392 bytes. Made by `0C1A0A80`. Built on `ACourseL21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`, 340 `AModel`, 344 `AModel`, 1252 `ATreePath`, 1256 `ATreePath`, 1260 `ATreePath`, 1264 `ATreePath`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29EDE0`, 96 = 1 (byte), 352 = 1 (byte), 1388 = 16838.

Zero: 48 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 348.

Taken apart by `0C1A1040`, which releases everything made with it.

### ACourse_NM

At least 124 bytes. Made by `0C03DF60`, a copy nothing calls. Built on `ACourseM`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 120 = 1.

Zero: 36 to 56, 64 to 68, 80, 100, 116.

### ACourse_NM2

At least 124 bytes. Made by `0C03E2C0`, a copy nothing calls. Built on `ACourseM`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 120 = 1.

Zero: 36 to 56, 64 to 68, 80, 100, 116.

### ACourse_NM2_3

At least 1280 bytes. Made by `0C1A2160`. Built on `ACourseM21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29EDBC`, 96 = 1 (byte), 344 = 1.

Zero: 44 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 340.

Taken apart by `0C1A23C0`, which releases everything made with it.

### ACourse_NM_3

At least 1276 bytes. Made by `0C1A18C0`. Built on `ACourseM21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29EDBC`, 96 = 1 (byte), 344 = 1.

Zero: 48 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 340.

Taken apart by `0C1A1B20`, which releases everything made with it.

### ACourse_SY2_3

At least 1396 bytes. Made by `0C1A36E0`. Built on `ACourseL21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`, 340 `AModel`, 344 `AModel`, 1252 `ATreePath`, 1256 `ATreePath`, 1260 `ATreePath`, 1264 `ATreePath`, 1268 `ATreePath`, 1272 `ATreePath`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29EFBC`, 96 = 1 (byte), 352 = 1 (byte).

Zero: 44 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 348.

Taken apart by `0C1A3C40`, which releases everything made with it.

### ACourse_SY_3

At least 1396 bytes. Made by `0C1A2B80`. Built on `ACourseL21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`, 340 `AModel`, 344 `AModel`, 1252 `ATreePath`, 1256 `ATreePath`, 1260 `ATreePath`, 1264 `ATreePath`, 1268 `ATreePath`, 1272 `ATreePath`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29EFBC`, 96 = 1 (byte), 352 = 1 (byte).

Zero: 48 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 348.

Taken apart by `0C1A3080`, which releases everything made with it.

### ACourse_TU2_3

At least 1388 bytes. Made by `0C1A6E40`. Built on `ACourseL21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`, 340 `AModel`, 344 `AModel`, 1252 `ATreePath`, 1256 `ATreePath`, 1380 a block of 32 bytes.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29F038`, 96 = 1 (byte), 352 = 1 (byte), 1384 = 1.

Zero: 44 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 348.

Taken apart by `0C1A7360`, which releases everything made with it.

### ACourse_TU_3

At least 1388 bytes. Made by `0C1A6180`. Built on `ACourseL21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`, 340 `AModel`, 344 `AModel`, 1252 `ATreePath`, 1256 `ATreePath`, 1380 a block of 32 bytes.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29F038`, 96 = 1 (byte), 352 = 1 (byte), 1384 = 1.

Zero: 48 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 348.

Taken apart by `0C1A66A0`, which releases everything made with it.

### ACourse_UH

At least 132 bytes. Made by `0C040060`, a copy nothing calls. Built on `ACourseL`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`, 116 `AModel`, 120 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 128 = 1 (byte).

Zero: 36 to 56, 64 to 68, 80, 100, 124.

### ACourse_UH2

At least 132 bytes. Made by `0C0403E0`, a copy nothing calls. Built on `ACourseL`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`, 116 `AModel`, 120 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 128 = 1 (byte).

Zero: 36 to 56, 64 to 68, 80, 100, 124.

### ACourse_UH2_21

At least 1388 bytes. Made by `0C1A50A0`. Built on `ACourseL21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`, 340 `AModel`, 344 `AModel`, 1252 `ATreePath`, 1256 `ATreePath`, 1260 `ATreePath`, 1264 `ATreePath`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29EF48`, 96 = 1 (byte), 352 = 1 (byte).

Zero: 48 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 348.

Taken apart by `0C1A58C0`, which releases everything made with it.

### ACourse_UH_21

At least 1384 bytes. Made by `0C1A4480`. Built on `ACourseL21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`, 340 `AModel`, 344 `AModel`, 1252 `ATreePath`, 1256 `ATreePath`, 1260 `ATreePath`, 1264 `ATreePath`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29EF48`, 96 = 1 (byte), 352 = 1 (byte).

Zero: 48 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 348.

Taken apart by `0C1A4960`, which releases everything made with it.

### ACourse_UHA

At least 132 bytes. Made by `0C040760`, a copy nothing calls. Built on `ACourseL`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`, 116 `AModel`, 120 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 128 = 1 (byte).

Zero: 36 to 56, 64 to 68, 80, 100, 124.

### ACourse_VH

At least 1196 bytes. Made by `0C040AE0`. Built on `ACourseL`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`, 116 `AModel`, 120 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29EED0`, 96 = 1 (byte), 128 = 1 (byte).

Zero: 44 to 56, 64 to 68, 80, 100, 124.

Taken apart by `0C041640`, which releases everything made with it.

### ACourse_VH_3

At least 1380 bytes. Made by `0C1A7C40`, a copy nothing calls. Built on `ACourseL21`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`, 340 `AModel`, 344 `AModel`, 1376 `APointLight`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 36 = `0C29EED0`, 96 = 1 (byte), 352 = 1 (byte).

Zero: 44 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 348.

Taken apart by `0C1A8400`, which releases everything made with it.

### ACourseL

At least 132 bytes. Made by `0C03B4E0`. Built on `ACourse`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`, 116 `AModel`, 120 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 128 = 1 (byte).

Zero: 36 to 56, 64 to 68, 80, 100, 124.

Taken apart by `0C03B720`, which releases everything made with it.

### ACourseL21

At least 356 bytes. Made by `0C19BC80`. Built on `ACourse`, `ACourse3`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`, 340 `AModel`, 344 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 352 = 1 (byte).

Zero: 36 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 348.

Taken apart by `0C19BEE0`, which releases everything made with it.

### ACourseM

At least 124 bytes. Made by `0C03AB80`, a copy nothing calls. Built on `ACourse`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 108 `AModel`, 112 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 120 = 1.

Zero: 36 to 56, 64 to 68, 80, 100, 116.

Taken apart by `0C03ADA0`, which releases everything made with it.

### ACourseM21

At least 348 bytes. Made by `0C19B2E0`. Built on `ACourse`, `ACourse3`.

Inside: 136 `CAVector`, 328 `d21_crscmnext`.

Made with it: 24 `CAIniDCourse`, 28 `ADrivePath`, 60 `ALightManagerArray`, 332 `AModel`, 336 `AModel`.

Starts with: 12 = 0.3, 16 = 0.3, 20 = 0.3, 96 = 1 (byte), 344 = 1.

Zero: 36 to 56, 64 to 68, 80, 100, 112 to 132, 140 to 156, 176 to 188, 340.

Taken apart by `0C19B540`, which releases everything made with it.

### ACrows

40 bytes. Made by `0C041D20`. Built on `ACheckLdBG_IF`.

Made with it: 8 `AModel`, 36 a block of 32 bytes.

Starts with: 28 = 1 (byte).

Zero: 20 to 24, 32.

Taken apart by `0C0422E0`, which releases everything made with it.

### ADemo

At least 1108 bytes. Made by `0C0445A0`, a copy nothing calls. Built on `AAdvSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`, 1056 `CAVector`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 0 (byte), 1060 = 0 (byte).

Zero: 0 to 4, 16 to 20, 324 to 336, 344 to 352, 1028 to 1052, 1064, 1072 to 1104.

Taken apart by `0C044860`, which was not measured to the end.

### ADifferent

At least 28 bytes. Made by `0C05B140`. Built on `LEvent`, `AEvent`.

Starts with: 8 = 'EVNT', 16 = 0 (byte), 24 = 120.

Zero: 0 to 4, 20.

### ADrivePath

48 bytes. Made by `0C046D60`. Built on `ACheckLdBG_IF`.

Starts with: 28 = 1 (byte).

Zero: 24, 32 to 44.

Taken apart by `0C046EE0`.

### AEjectCard

284 bytes. Made by `0C047600`, measured up to the point where it needs something real.

Made with it: 8 `iSprPol`, 16 `iSelObj`, 20 a block of 32 bytes.

Starts with: 24 = -32, 32 = `0D000020`, 40 = `0D000020`, 56 = 00FEEFA0, 60 = `0D000000`, 64 = `0DFEEFE0`, 68 = `0D000000`, 72 = `0DFEEFE0`, 88 = 1.81066, 108 = 2.414213, 128 = -1.000002, 144 = -0.02000006, 148 = 1.0, 156 = 480.0, 164 = 640.0, 168 = 0.01, 172 = 10000.0, 176 = 8192, 184 = 80000000, 188 = 640.0, 192 = 480.0, 196 = 1.0, 200 = 1.0, 204 = 0.4142136, 208 = 1.333333, 212 = 0.75, 220 = -0.9238795, 224 = -0.3826834, 232 = 0.9238795, 236 = -0.3826834, 240 = 0.87537, 248 = -0.4834535, 252 = -0.87537, 260 = -0.4834535, 264 = 0 (byte).

Zero: 4, 12, 28, 36, 44 to 52, 76 to 84, 92 to 104, 112 to 124, 132 to 140, 152, 160, 180, 216, 228, 244, 256.

Taken apart by `0C047DA0`.

### AEnvFake

108 bytes. Made by `0C048500`.

Made with it: 12 a block of 32 bytes, 32 a block of 32 bytes, 36 a block of 32 bytes.

Zero: 4 to 8, 16 to 28, 40 to 104.

Taken apart by `0C0486A0`, which releases everything made with it.

### AEnvMgr

At least 64 bytes. Made by `0C049560`. Built on `ACheckLdBG_IF`.

Made with it: 4 `AEnvFake`.

Starts with: 32 = 1, 56 = 1 (byte).

Zero: 8 to 28, 52, 60.

Taken apart by `0C049640`, which releases everything made with it.

### AFader

36 bytes. Made by `0C04BAE0`.

Made with it: 4 `iFader`.

Zero: 8 to 24.

Taken apart by `0C04BD60`, which releases everything made with it.

### AFileSystem

At least 52 bytes. Made by `0C04C320`.

Inside: 20 `LN2Cell`, 36 `LN2Cell`, 40 `LN2List`.

Made with it: 4 a block of 1048576 bytes.

Starts with: 16 = 'CELL', 32 = 'CELL'.

Zero: 0, 44.

Taken apart by `0C04C4A0`, which releases everything made with it.

### AFirstSync

96 bytes. Made by `0C04E940`. Built on `AAdvSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 0 (byte).

Zero: 0 to 4, 16 to 20.

Taken apart by `0C04EA80`, which was not measured to the end.

### AGame

At least 76 bytes. Made by `0C04F060`. Built on `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Made with it: 36 `AAdvertise`, 48 `ASsnClose`, 68 `AAdvertise`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20.

Taken apart by `0C04F740`, which was not measured to the end.

### AGameMain

96 bytes. Made by `0C0501A0`. Built on `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Made with it: 36 `AHosting`, 48 `D2S_Interrupt`, 68 `AHosting`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20.

Taken apart by `0C050B00`, which releases everything made with it.

### AGameOverTA

352 bytes. Made by `0C081B40`. Built on `AGameSubSeq`, `ATimeAttackSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80, 328.

Taken apart by `0C081D20`.

### AGameSubSeq

At least 76 bytes. Made by `0C0510A0`. Built on `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20.

Taken apart by `0C0513C0`.

### AHosting

96 bytes. Made by `0C051680`. Built on `AGameSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20.

Taken apart by `0C0517C0`.

### AInit

At least 76 bytes. Made by `0C0518A0`, a copy nothing calls. Built on `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20.

Taken apart by `0C051BC0`.

### AiRivalScene

96 bytes. Made by `0C052000`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76 to 80.

Taken apart by `0C052240`.

### ALight

At least 44 bytes. Made by `0C053A20`. Built on `LN2Cell`.

Starts with: 8 = 'CELL', 24 = A5010101.

Zero: 0 to 4, 28 to 40.

Taken apart by `0C053CE0`.

### ALightManager

60 bytes. Made by `0C0530A0`.

Inside: 16 `LN2Cell`, 32 `LN2Cell`, 36 `LN2List`, 52 `CAVector`.

Starts with: 12 = 'CELL', 28 = 'CELL', 40 = 0.2, 44 = 0.2, 48 = 0.2, 56 = 1.0.

Taken apart by `0C053420`.

### ALightManagerArray

92 bytes. Made by `0C0535C0`.

Inside: 84 `CAVector`.

Starts with: 72 = 0.2, 76 = 0.2, 80 = 0.2, 88 = 1.0.

Zero: 68.

Taken apart by `0C053840`.

### ALinkSeq

96 bytes. Made by `0C055500`. Built on `AGameSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Made with it: 36 `AiSelVsMain`, 48 `AVersus`, 68 `AiSelVsMain`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20.

Taken apart by `0C0558E0`, which releases everything made with it.

### ALoadTACrs

352 bytes. Made by `0C07BE80`. Built on `AGameSubSeq`, `ATimeAttackSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 96.

Taken apart by `0C07C060`.

### ambSessionAdvertise

At least 4 bytes. Made by `0C162300`. Built on `ambSession`.

### ambSessionGame

At least 4 bytes. Made by `0C162360`. Built on `ambSession`.

### ambSessionNull

At least 4 bytes. Made by `0C1622A0`. Built on `ambSession`.

### ambssGuestJoin

At least 4 bytes. Made by `0C164A20`, a copy nothing calls. Built on `ambGuestState`.

### ambssGuestNull

At least 4 bytes. Made by `0C1648E0`, a copy nothing calls. Built on `ambGuestState`.

### ambssGuestSession

At least 4 bytes. Made by `0C164AC0`, a copy nothing calls. Built on `ambGuestState`.

### ambssGuestWait

At least 4 bytes. Made by `0C164980`, a copy nothing calls. Built on `ambGuestState`.

### ambssHostBroadcast

At least 4 bytes. Made by `0C1645E0`, a copy nothing calls. Built on `ambHostState`.

### ambssHostCandidate

At least 4 bytes. Made by `0C164540`, a copy nothing calls. Built on `ambHostState`.

### ambssHostClose

At least 4 bytes. Made by `0C1647C0`, a copy nothing calls. Built on `ambHostState`.

### ambssHostNull

At least 4 bytes. Made by `0C1644A0`, a copy nothing calls. Built on `ambHostState`.

### ambssHostReady

At least 4 bytes. Made by `0C164680`, a copy nothing calls. Built on `ambHostState`.

### ambssHostSession

At least 4 bytes. Made by `0C164720`, a copy nothing calls. Built on `ambHostState`.

### AMiddleSeq

128 bytes. Made by `0C0566C0`, measured up to the point where it needs something real. Built on `ambNetworkIF`, `LSeqNode`, `ANetworkNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN'.

Zero: 44 to 48, 60 to 64, 72 to 80, 92.

Taken apart by `0C0569C0`.

### AModel

76 bytes. Made by `0C057920`. Built on `ACheckLdBG_IF`, `LN2Cell`, `ATexCorrector`, `AObjTag`.

Made with it: 4 a block of 32 bytes.

Starts with: 16 = `0C2F4B98`, 20 = `0C2F4BA8`, 24 = 'CELL', 64 = 1 (byte).

Zero: 8 to 12, 36 to 60, 68 to 72.

Taken apart by `0C058360`, which releases everything made with it.

### ANameEntry

128 bytes. Made by `0C059020`. Built on `AGameSubSeq`, `ATimeAttackSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 100.

Taken apart by `0C059200`.

### ANetSync

12 bytes. Made by `0C05A0A0`.

Starts with: 8 = 12345678.

Zero: 4.

Taken apart by `0C05A1E0`.

### AObjTag

At least 16 bytes. Made by `0C05A740`.

Zero: 4 to 12.

Taken apart by `0C05A860`.

### AParallelLight

64 bytes. Made by `0C053D40`. Built on `LN2Cell`, `ALight`.

Inside: 56 `CAVector`.

Starts with: 8 = 'CELL', 24 = A5010101, 32 = 1.0, 36 = 1.0, 40 = 1.0, 48 = -1.0.

Zero: 0 to 4, 20, 28, 44, 52.

Taken apart by `0C054320`.

### APasswordTA

96 bytes. Made by `0C07F640`. Built on `AGameSubSeq`, `ATimeAttackSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 84.

Taken apart by `0C07F820`.

### APathArea

At least 16 bytes. Made by `0C05A940`, a copy nothing calls. Built on `CAArea`.

Starts with: 0 = 00515485.

Taken apart by `0C05ABA0`.

### APointLight

96 bytes. Made by `0C0543E0`. Built on `LN2Cell`, `ALight`.

Inside: 56 `CAVector`.

Starts with: 8 = 'CELL', 20 = 1, 24 = A5010101, 32 = 1.0, 36 = 1.0, 40 = 1.0, 60 = 10.0, 64 = 50.0.

Zero: 0 to 4, 28, 44 to 52.

Taken apart by `0C054920`.

### ARace

1760 bytes. Made by `0C05D240`. Built on `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`, 88 `AView`, 104 `LN2Cell`, 120 `LN2Cell`, 124 `AView`, 408 `ABackView`, 424 `LN2Cell`, 440 `LN2Cell`, 444 `ABackView`, 728 `A2DView`, 744 `LN2Cell`, 760 `LN2Cell`, 764 `A2DView`, 1168 `CSampleCamera`, 1420 `CAPathPos`, 1432 `CAPathPos`, 1444 `CAPathPos`, 1456 `CAPathPos`, 1468 `CAPathPos`, 1480 `CAPathPos`, 1492 `CAPathPos`, 1504 `CAPathPos`, 1520 `CAVector`, 1536 `CAVector`.

Made with it: 36 `ARaceStandby`, 48 `ARaceEffect`, 68 `ARaceStandby`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 84 = 'VIEW', 100 = 'CELL', 116 = 'CELL', 128 = -32, 136 = `0D000020`, 144 = `0D000020`, 160 = 00FEEFA0, 164 = `0D000000`, 168 = `0DFEEFE0`, 172 = `0D000000`, 176 = `0DFEEFE0`, 192 = -32, 200 = `0D000020`, 208 = `0D000020`, 224 = 00FEEFA0, 228 = `0D000000`, 232 = `0DFEEFE0`, 236 = `0D000000`, 240 = `0DFEEFE0`, 260 = 480.0, 268 = 640.0, 272 = 0.01, 276 = 10000.0, 280 = 8192, 288 = 80000000, 292 = 640.0, 296 = 480.0, 300 = 1.0, 304 = 1.0, 308 = 0.4142136, 312 = 1.333333, 316 = 0.75, 324 = -0.9238795, 328 = -0.3826834, 336 = 0.9238795, 340 = -0.3826834, 344 = 0.87537, 352 = -0.4834535, 356 = -0.87537, 364 = -0.4834535, 372 = 19, 380 = 14, 384 = 31, 388 = 2, 404 = 'VIEW', 420 = 'CELL', 436 = 'CELL', 448 = -32, 456 = `0D000020`, 464 = `0D000020`, 480 = 00FEEFA0, 484 = `0D000000`, 488 = `0DFEEFE0`, 492 = `0D000000`, 496 = `0DFEEFE0`, 512 = -32, 520 = `0D000020`, 528 = `0D000020`, 544 = 00FEEFA0, 548 = `0D000000`, 552 = `0DFEEFE0`, 556 = `0D000000`, 560 = `0DFEEFE0`, 580 = 480.0, 588 = 640.0, 592 = 0.01, 596 = 10000.0, 600 = 8192, 608 = 80000000, 612 = 640.0, 616 = 480.0, 620 = 1.0, 624 = 1.0, 628 = 0.4142136, 632 = 1.333333, 636 = 0.75, 644 = -0.9238795, 648 = -0.3826834, 656 = 0.9238795, 660 = -0.3826834, 664 = 0.87537, 672 = -0.4834535, 676 = -0.87537, 684 = -0.4834535, 692 = 19, 700 = 14, 704 = 31, 708 = 2, 724 = 'VIEW', 740 = 'CELL', 756 = 'CELL', 768 = -32, 776 = `0D000020`, 784 = `0D000020`, 800 = 00FEEFA0, 804 = `0D000000`, 808 = `0DFEEFE0`, 812 = `0D000000`, 816 = `0DFEEFE0`, 832 = -32, 840 = `0D000020`, 848 = `0D000020`, 864 = 00FEEFA0, 868 = `0D000000`, 872 = `0DFEEFE0`, 876 = `0D000000`, 880 = `0DFEEFE0`, 900 = 480.0, 908 = 640.0, 912 = 0.01, 916 = 10000.0, 920 = 8192, 928 = 80000000, 932 = 640.0, 936 = 480.0, 940 = 1.0, 944 = 1.0, 948 = 0.4142136, 952 = 1.333333, 956 = 0.75, 964 = -0.9238795, 968 = -0.3826834, 976 = 0.9238795, 980 = -0.3826834, 984 = 0.87537, 992 = -0.4834535, 996 = -0.87537, 1004 = -0.4834535, 1012 = 19, 1020 = 14, 1024 = 31, 1028 = 2, 1076 = -32, 1084 = `0D000020`, 1092 = `0D000020`, 1108 = 00FEEFA0, 1112 = `0D000000`, 1116 = `0DFEEFE0`, 1120 = `0D000000`, 1124 = `0DFEEFE0`, 1140 = 128, 1612 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76 to 80, 132, 140, 148 to 156, 180 to 188, 196, 204, 212 to 220, 244 to 256, 264, 284, 320, 332, 348, 360, 368, 376, 396 to 400, 452, 460, 468 to 476, 500 to 508, 516, 524, 532 to 540, 564 to 576, 584, 604, 640, 652, 668, 680, 688, 696, 716 to 720, 772, 780, 788 to 796, 820 to 828, 836, 844, 852 to 860, 884 to 896, 904, 924, 960, 972, 988, 1000, 1008, 1016, 1036 to 1060, 1068 to 1072, 1080, 1088, 1096 to 1104, 1128 to 1136, 1144 to 1156, 1164, 1176 to 1184, 1252 to 1256, 1268 to 1336, 1344 to 1388, 1404, 1412 to 1416, 1424 to 1428, 1436 to 1440, 1448 to 1452, 1460 to 1464, 1472 to 1476, 1484 to 1488, 1496 to 1500, 1508 to 1516, 1524 to 1532, 1576, 1596 to 1608, 1616 to 1640, 1648, 1672 to 1700, 1708 to 1716, 1736 to 1744.

Taken apart by `0C05F900`, which releases everything made with it.

### ARaceCountdown

96 bytes. Made by `0C06B120`, a copy nothing calls. Built on `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76.

Taken apart by `0C06B320`.

### ARaceEffect

96 bytes. Made by `0C06B8E0`, a copy nothing calls. Built on `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80.

Taken apart by `0C06BAE0`.

### ARaceFinish

128 bytes. Made by `0C06B5E0`, a copy nothing calls. Built on `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 84.

Taken apart by `0C06B7E0`.

### ARaceMain

96 bytes. Made by `0C06B380`, a copy nothing calls. Built on `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76.

Taken apart by `0C06B580`.

### ARaceStandby

448 bytes. Made by `0C06ADA0`, a copy nothing calls. Built on `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`, 416 `CSampleCamera`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 324 = -32, 332 = `0D000020`, 340 = `0D000020`, 356 = 00FEEFA0, 360 = `0D000000`, 364 = `0DFEEFE0`, 368 = `0D000000`, 372 = `0DFEEFE0`, 388 = 128.

Zero: 0 to 4, 16 to 20, 328, 336, 344 to 352, 376 to 384, 392 to 404, 412, 420.

Taken apart by `0C06B0A0`.

### ARaceTA

96 bytes. Made by `0C07C640`. Built on `ARaceResultCatchIF`, `ALoadIF`, `AGameSubSeq`, `ATimeAttackSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80, 92.

Taken apart by `0C07C840`.

### ARamModel

52 bytes. Made by `0C06BF20`. Built on `ACheckLdBG_IF`.

Starts with: 32 = 1 (byte).

Zero: 8, 20, 36 to 48.

Taken apart by `0C06C0C0`.

### ARanking

At least 300 bytes. Made by `0C06CB60`, a copy nothing calls, measured up to the point where it needs something real.

Made with it: 8 a block of 182912 bytes.

Starts with: 60 = -32, 68 = `0D000020`, 76 = `0D000020`, 92 = 00FEEFA0, 96 = `0D000000`, 100 = `0DFEEFE0`, 104 = `0D000000`, 108 = `0DFEEFE0`, 124 = -32, 132 = `0D000020`, 140 = `0D000020`, 156 = 00FEEFA0, 160 = `0D000000`, 164 = `0DFEEFE0`, 168 = `0D000000`, 172 = `0DFEEFE0`, 192 = 480.0, 200 = 640.0, 204 = 0.01, 208 = 10000.0, 212 = 8192, 220 = 80000000, 224 = 640.0, 228 = 480.0, 232 = 1.0, 236 = 1.0, 240 = 0.4142136, 244 = 1.333333, 248 = 0.75, 256 = -0.9238795, 260 = -0.3826834, 268 = 0.9238795, 272 = -0.3826834, 276 = 0.87537, 284 = -0.4834535, 288 = -0.87537, 296 = -0.4834535.

Zero: 12 to 56, 64, 72, 80 to 88, 112 to 120, 128, 136, 144 to 152, 176 to 188, 196, 216, 252, 264, 280, 292.

Taken apart by `0C06D2E0`.

### ARankinTA

352 bytes. Made by `0C07EBE0`. Built on `AGameSubSeq`, `ATimeAttackSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80, 324 to 328, 344.

Taken apart by `0C07EDC0`.

### ARegistTA

96 bytes. Made by `0C07E560`. Built on `AGameSubSeq`, `ATimeAttackSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80.

Taken apart by `0C07E740`.

### ARelay

1404 bytes. Made by `0C06DF00`. Built on `AAdvSubSeq`, `iADemo`.

Inside: 44 `CAVector`, 1092 `LN2Cell`, 1108 `LN2Cell`, 1112 `LSeqList`.

Starts with: 8 = 'SEQN', 636 = 0 (byte), 1056 = 'SEQN', 1076 = 0 (byte), 1088 = 'CELL', 1104 = 'CELL', 1120 = 0 (byte), 1128 = 0 (byte).

Zero: 0 to 4, 16 to 20, 32 to 40, 48, 80 to 108, 120 to 188, 196 to 228, 624 to 632, 640 to 676, 1016, 1028 to 1052, 1064 to 1068, 1132 to 1136, 1380 to 1396.

Taken apart by `0C22B940`, which was not measured to the end.

### AReplay

352 bytes. Made by `0C046680`. Built on `AAdvSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Made with it: 84 `iReplayScene`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 0 (byte).

Zero: 0 to 4, 16 to 20, 88.

Taken apart by `0C046900`, which was not measured to the end.

### AResultExTA

448 bytes. Made by `0C082080`. Built on `AGameSubSeq`, `ATimeAttackSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 364 = 1, 388 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80, 332 to 360, 368 to 384, 392 to 420.

Taken apart by `0C082280`.

### AResultTA

416 bytes. Made by `0C07D200`. Built on `AGameSubSeq`, `ATimeAttackSub`, `AResultBase`.

Inside: 352 `LN2Cell`, 368 `LN2Cell`, 372 `LSeqList`.

Starts with: 316 = 'SEQN', 336 = 0 (byte), 348 = 'CELL', 364 = 'CELL', 380 = 0 (byte).

Zero: 252 to 264, 272, 308 to 312, 324 to 328, 388 to 396.

Taken apart by `0C07D540`.

### ARivalRace

96 bytes. Made by `0C0903C0`. Built on `ARaceResultCatchIF`, `ALoadIF`, `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76, 88.

Taken apart by `0C090760`.

### ARoadPath

At least 48 bytes. Made by `0C071B00`, a copy nothing calls.

Zero: 4 to 44.

Taken apart by `0C071CA0`.

### ARossoLogo

352 bytes. Made by `0C0734C0`. Built on `AAdvSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 0 (byte).

Zero: 0 to 4, 16 to 20, 88 to 96.

Taken apart by `0C073620`, which was not measured to the end.

### ASegaLogo

384 bytes. Made by `0C073DC0`. Built on `AAdvSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 0 (byte).

Zero: 0 to 4, 16 to 20, 328 to 332, 352.

Taken apart by `0C073F20`, which was not measured to the end.

### ASelect

At least 172 bytes. Made by `0C0754C0`, a copy nothing calls. Built on `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`, 88 `LN2Cell`, 104 `LN2Cell`, 108 `LSeqList`, 132 `LSeqList`, 168 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 84 = 'CELL', 100 = 'CELL', 116 = 0 (byte), 128 = 'SEQN'.

Zero: 0 to 4, 16 to 20, 120 to 124, 136 to 140.

Taken apart by `0C0758A0`.

### ASelectTACrs

960 bytes. Made by `0C07B5C0`. Built on `AGameSubSeq`, `ATimeAttackSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 948.

Taken apart by `0C07B7A0`.

### AShell

At least 520 bytes. Made by `0C04CE60`.

Starts with: 0 = 47 (two bytes), 256 = 47 (two bytes).

Taken apart by `0C04CEC0`.

### ASingleSeq

96 bytes. Made by `0C076160`. Built on `AGameSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Made with it: 36 `AiSelMain01`, 48 `HBunta`, 68 `AiSelMain01`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20.

Taken apart by `0C076940`, which releases everything made with it.

### ASpotLight

92 bytes. Made by `0C0549E0`. Built on `LN2Cell`, `ALight`, `APointLight`.

Inside: 56 `CAVector`, 80 `CAVector`.

Starts with: 8 = 'CELL', 20 = 2, 24 = A5010101, 32 = 1.0, 36 = 1.0, 40 = 1.0, 60 = 10.0, 64 = 50.0, 72 = -1.0, 84 = 8192, 88 = 8192.

Zero: 0 to 4, 28, 44 to 52, 68, 76.

Taken apart by `0C054F20`.

### ASprite

At least 28 bytes. Made by `0C076DA0`, a copy nothing calls. Built on `LN2Cell`, `ATexCorrector`.

Starts with: 0 = `0C2F4B98`, 4 = `0C2F4BA8`, 8 = 'CELL'.

Zero: 20 to 24.

Taken apart by `0C077180`.

### ASsnClose

96 bytes. Made by `0C0774E0`. Built on `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20.

Taken apart by `0C077800`.

### ASSNCloseTA

96 bytes. Made by `0C07CEC0`. Built on `AGameSubSeq`, `ATimeAttackSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80.

Taken apart by `0C07D0A0`.

### ATenjijo

28 bytes. Made by `0C077C80`, measured up to the point where it needs something real.

Made with it: 4 `AModel`, 8 `GACar`, 12 `ALightManager`, 16 `AParallelLight`.

Starts with: 20 = 8192.

Taken apart by `0C0785A0`.

### ATestMenu

192 bytes. Made by `0C078A60`. Built on `CAObserver`, `LSeqNode`.

Inside: 52 `CAMenu`, 80 `CAMenuLeaf`, 164 `AMenuWindow`.

Made with it: 116 a block of 32 bytes.

Starts with: 8 = 'SEQN', 76 = 1, 100 = 1 (byte), 104 = 0 (byte), 108 = 1, 112 = 4, 128 = 5, 132 = 10, 144 = 8.

Zero: 0 to 4, 16 to 20, 28 to 48, 56 to 72, 84, 96, 136 to 140, 148 to 160.

Taken apart by `0C078EA0`, which releases everything made with it.

### ATimeAttack

608 bytes. Made by `0C079160`. Built on `AGameSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`, 148 `CARecord`, 196 `CARecord`, 244 `CARecord`, 292 `CARecord`, 340 `CARecord`, 388 `CARecord`, 436 `CARecord`, 484 `CARecord`, 532 `CARecord`.

Made with it: 36 `ASelectTACrs`, 48 `AResultExTA`, 68 `ASelectTACrs`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 84 = 0 (byte), 144 = -1, 192 = -1, 240 = -1, 288 = -1, 336 = -1, 384 = -1, 432 = -1, 480 = -1, 528 = -1.

Zero: 0 to 4, 16 to 20, 80, 88, 96, 120, 140, 168, 188, 216, 236, 264, 284, 312, 332, 360, 380, 408, 428, 456, 476, 504, 524.

Taken apart by `0C07A940`, which releases everything made with it.

### ATimeExtension

At least 28 bytes. Made by `0C05AEE0`. Built on `LEvent`, `AEvent`.

Starts with: 8 = 'EVNT', 16 = 0 (byte).

Zero: 0 to 4, 20 to 24.

### ATitle1

352 bytes. Made by `0C082E60`. Built on `AAdvSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 0 (byte).

Zero: 0 to 4, 16 to 20, 332 to 336.

Taken apart by `0C082FC0`, which was not measured to the end.

### ATitleMain

352 bytes. Made by `0C083740`. Built on `AAdvSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 0 (byte).

Zero: 0 to 4, 16 to 20, 328 to 336.

Taken apart by `0C0838A0`, which was not measured to the end.

### ATreePath

312 bytes. Made by `0C083FC0`.

Inside: 304 `CAVector`.

Made with it: 280 a block of 32 bytes, 284 a block of 64 bytes, 288 `CAVector` + 4.

Starts with: 172 = -32, 188 = -32, 204 = -32, 220 = -32, 252 = FFC00000, 256 = FFC00000, 260 = 7FFFFFFF, 264 = 7FFFFFFF, 268 = 80000001, 272 = 80000001, 276 = 1.0.

Zero: 4, 16 to 156, 164, 176 to 184, 192 to 200, 208 to 216, 224 to 248, 292 to 300.

Taken apart by `0C084280`, which releases everything made with it.

### AUserSeq

At least 80 bytes. Made by `0C085760`. Built on `LSeqList`, `ambNetworkIF`, `LSeqNode`, `ANetworkNode`.

Inside: 40 `LN2Cell`, 56 `LN2Cell`.

Made with it: 32 `ATestMenu`, 44 `mBuntaChallengeTest`, 64 `ATestMenu`, 72 `ATestMenu`.

Starts with: 8 = 'SEQN', 36 = 'CELL', 52 = 'CELL', 68 = 0 (byte), 76 = 20.

Zero: 0 to 4, 16 to 20.

Taken apart by `0C087800`, which was not measured to the end.

### AVersus

96 bytes. Made by `0C087D60`. Built on `AGameSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Made with it: 36 `AVersusSelect`, 48 `AVersusGameOver`, 68 `AVersusSelect`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 3, 92 = 1 (byte).

Zero: 0 to 4, 16 to 20, 88.

Taken apart by `0C088F20`, which releases everything made with it.

### AVersusConfirm

96 bytes. Made by `0C08A680`. Built on `AGameSubSeq`, `AVersusSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 84, 92.

Taken apart by `0C08A860`.

### AVersusCourseLoading

352 bytes. Made by `0C08AE80`. Built on `AGameSubSeq`, `AVersusSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 96, 348.

Taken apart by `0C08B080`.

### AVersusEnemyInfo

352 bytes. Made by `0C08A160`. Built on `AGameSubSeq`, `AVersusSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 84, 96 to 104.

Taken apart by `0C08A340`.

### AVersusGameOver

352 bytes. Made by `0C08C760`. Built on `AGameSubSeq`, `AVersusSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80, 328 to 332.

Taken apart by `0C08C940`.

### AVersusRace

96 bytes. Made by `0C08BA40`. Built on `ARaceResultCatchIF`, `ALoadIF`, `AGameSubSeq`, `AVersusSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80, 92.

Taken apart by `0C08BC40`.

### AVersusSelect

96 bytes. Made by `0C089780`. Built on `AGameSubSeq`, `AVersusSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 84.

Taken apart by `0C089960`.

### AVersusSSNClose

96 bytes. Made by `0C08C060`. Built on `AGameSubSeq`, `AVersusSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80, 88.

Taken apart by `0C08C240`.

### AVersusWaiting

96 bytes. Made by `0C089C20`. Built on `AGameSubSeq`, `AVersusSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 84.

Taken apart by `0C089E00`.

### AView

At least 320 bytes. Made by `0C06ABC0`, a copy nothing calls. Built on `LView`.

Inside: 28 `LN2Cell`, 44 `LN2Cell`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 316.

### AVisit

128 bytes. Made by `0C08CE00`. Built on `AGameSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Made with it: 36 `AVisitSelect`, 48 `AVisitGameOver`, 68 `AVisitSelect`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 3, 92 = 1 (byte).

Zero: 0 to 4, 16 to 20, 88, 96.

Taken apart by `0C08E180`, which releases everything made with it.

### AVisitActionSelect

At least 80 bytes. Made by `0C094240`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76.

Taken apart by `0C094580`.

### AVisitBuyCard

At least 88 bytes. Made by `0C094BA0`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76, 84.

Taken apart by `0C094F00`.

### AVisitConquestPass

At least 80 bytes. Made by `0C092660`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76.

Taken apart by `0C0929A0`.

### AVisitContinue

At least 80 bytes. Made by `0C092AC0`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76.

Taken apart by `0C092E00`.

### AVisitCourseLoading

448 bytes. Made by `0C08F920`. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`, 436 `CSampleCamera`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 344 = -32, 352 = `0D000020`, 360 = `0D000020`, 376 = 00FEEFA0, 380 = `0D000000`, 384 = `0DFEEFE0`, 388 = `0D000000`, 392 = `0DFEEFE0`, 408 = 128.

Zero: 0 to 4, 16 to 20, 76 to 92, 348, 356, 364 to 372, 396 to 404, 412 to 424, 432.

Taken apart by `0C08FD80`.

### AVisitEjectCard

96 bytes. Made by `0C095920`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76 to 80.

Taken apart by `0C095B60`.

### AVisitEnding

At least 80 bytes. Made by `0C094740`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76.

Taken apart by `0C094A80`.

### AVisitGameOver

352 bytes. Made by `0C095220`. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76, 324.

Taken apart by `0C095580`.

### AVisitResult

416 bytes. Made by `0C090F60`. Built on `AResultBase`, `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76, 332 to 344, 352.

Taken apart by `0C0913E0`.

### AVisitRivalAppear

At least 88 bytes. Made by `0C08F1E0`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76, 84.

Taken apart by `0C08F540`.

### AVisitRivalChallenge1

At least 80 bytes. Made by `0C092FC0`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76.

Taken apart by `0C093300`.

### AVisitRivalChallenge2

At least 88 bytes. Made by `0C093420`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76, 84.

Taken apart by `0C093780`.

### AVisitRivalChallenge3

At least 88 bytes. Made by `0C093B20`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76, 84.

Taken apart by `0C093E80`.

### AVisitRivalLost

At least 328 bytes. Made by `0C091F40`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76, 324.

Taken apart by `0C0922A0`.

### AVisitRivalWon

At least 328 bytes. Made by `0C091840`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76, 324.

Taken apart by `0C091BA0`.

### AVisitSelect

96 bytes. Made by `0C08EBA0`. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76 to 80.

Taken apart by `0C08EF00`.

### AVisitSSNClose

96 bytes. Made by `0C090B20`. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76.

Taken apart by `0C090E60`.

### AWarningSeq

96 bytes. Made by `0C095BC0`. Built on `AAdvSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 0 (byte).

Zero: 0 to 4, 16 to 20.

Taken apart by `0C095D00`, which was not measured to the end.

### BuntaScene

96 bytes. Made by `0C182F40`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76 to 80.

Taken apart by `0C183180`.

### CAdvCamMgr

356 bytes. Made by `0C0AD160`. Built on `CCamMgr`.

Inside: 20 `LN2Cell`, 36 `LN2Cell`, 40 `LN2List`, 52 `CCamera`, 68 `CCamera`, 324 `LN2Cell`, 340 `LN2Cell`, 344 `LN2List`.

Starts with: 16 = 'CELL', 32 = 'CELL', 64 = 'CELL', 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 180 = -10.0, 212 = 1.0, 216 = 1.0, 220 = 0.7853982, 224 = 1.0, 288 = 1, 320 = 'CELL', 336 = 'CELL', 352 = 0 (byte).

Zero: 4, 44 to 48, 56 to 60, 72, 80 to 104, 124, 132 to 156, 176, 184 to 208, 228 to 272, 280 to 284, 292 to 308, 348.

Taken apart by `0C0AD3A0`.

### CAIniDCourse

36 bytes. Made by `0C095E80`. Built on `ACheckLdBG_IF`, `CACourse`.

Made with it: 12 `CAIniDPath`, 16 `CAIniDPath`, 20 `CAIniDPath`.

Starts with: 32 = 0 (two bytes).

Zero: 24 to 28.

Taken apart by `0C0960E0`, which releases everything made with it.

### CAIniDPath

32 bytes. Made by `0C09B0E0`. Built on `ACheckLdBG_IF`, `CAPath`.

Starts with: 0 = 15555554, 8 = 1 (byte), 24 = 0 (byte).

Zero: 28.

Taken apart by `0C09B4C0`.

### CAMenu

At least 76 bytes. Made by `0C025100`. Built on `CAMenuNode`.

Inside: 52 `CAMenuLeaf`.

Starts with: 48 = 1, 72 = 1 (byte).

Zero: 0 to 20, 28 to 44, 56, 68.

### CarSmokeDisp

84 bytes. Made by `0C1409E0`. Built on `CEvent`, `SmokeDisp`.

Starts with: 12 = 'CEVT'.

Zero: 4 to 8.

Taken apart by `0C140B20`, which was not measured to the end.

### CarSmokeEvt

304 bytes. Made by `0C1404C0`. Built on `CEvent`, `SmokeEvt`.

Inside: 48 `LN2Cell`, 64 `LN2Cell`, 68 `iList`, 196 `LN2Cell`, 212 `LN2Cell`, 216 `iList`.

Starts with: 12 = 'CEVT', 44 = 'CELL', 60 = 'CELL', 192 = 'CELL', 208 = 'CELL'.

Zero: 4 to 8.

Taken apart by `0C140600`.

### CCamera

288 bytes. Made by `0C09CBC0`. Built on `LN2Cell`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 244.

Taken apart by `0C0A3640`.

### CCamMgr

312 bytes. Made by `0C0A78A0`.

Inside: 20 `LN2Cell`, 36 `LN2Cell`, 40 `LN2List`, 52 `CCamera`, 68 `CCamera`.

Made with it: 4 `iRaceCamera`, 12 `iRaceCamera` + 4, 24 `iRaceCamera` + 4.

Starts with: 16 = 'CELL', 32 = 'CELL', 64 = 'CELL', 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 180 = -10.0, 212 = 1.0, 216 = 1.0, 220 = 0.7853982, 224 = 1.0, 288 = 1, 300 = 167 (byte), 304 = 1.

Zero: 56 to 60, 72, 80 to 104, 124, 132 to 156, 176, 184 to 208, 228 to 272, 280 to 284, 292 to 296.

Taken apart by `0C0A7C60`, which releases everything made with it.

### CEffLeaves

56 bytes. Made by `0C020740`.

Made with it: 4 a block of 32 bytes.

Starts with: 28 = 1.0.

Zero: 12 to 24, 32 to 40.

Taken apart by `0C0208E0`, which releases everything made with it.

### CLiveCamMgr

360 bytes. Made by `0C0AC080`. Built on `CCamMgr`.

Inside: 20 `LN2Cell`, 36 `LN2Cell`, 40 `LN2List`, 52 `CCamera`, 68 `CCamera`, 324 `LN2Cell`, 340 `LN2Cell`, 344 `LN2List`.

Starts with: 16 = 'CELL', 32 = 'CELL', 64 = 'CELL', 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 180 = -10.0, 212 = 1.0, 216 = 1.0, 220 = 0.7853982, 224 = 1.0, 288 = 1, 320 = 'CELL', 336 = 'CELL', 356 = 0 (two bytes).

Zero: 4, 44 to 48, 56 to 60, 72, 80 to 104, 124, 132 to 156, 176, 184 to 208, 228 to 272, 280 to 284, 292 to 308, 348 to 352.

Taken apart by `0C0AC2C0`.

### CSample5

At least 28 bytes. Made by `0C0FB700`, a copy nothing calls. Built on `LEvent`.

Made with it: 16 a block of 27520 bytes, 20 a block of 27520 bytes + 27240.

Starts with: 8 = 'EVNT'.

Zero: 0 to 4, 24.

### CSampleCamera

At least 96 bytes. Made by `0C033160`.

Starts with: 0 = -32, 8 = `0D000020`, 16 = `0D000020`, 32 = 00FEEFA0, 36 = `0D000000`, 40 = `0DFEEFE0`, 44 = `0D000000`, 48 = `0DFEEFE0`, 64 = 128.

Zero: 4, 12, 20 to 28, 52 to 60, 68 to 80, 88.

Taken apart by `0C0331C0`.

### CSpriteViewer

896 bytes. Made by `0C1467C0`. Built on `CAObserver`, `LSeqNode`.

Inside: 556 `AShell`.

Starts with: 8 = 'SEQN', 40 = 47 (two bytes), 296 = 47 (two bytes), 588 = 74736574, 592 = 0 (byte).

Zero: 0 to 4, 16 to 20, 28, 564 to 584, 620.

Taken apart by `0C146A40`.

### d21_snowMgr

At least 76 bytes. Made by `0C1AD820`. Built on `LN2Cell`, `KY_Base`.

Made with it: 16 `AModel`, 20 a block of 14080 bytes, 24 a block of 15360 bytes, 28 a block of 41184 bytes.

Starts with: 8 = 'CELL'.

Zero: 0 to 4, 32 to 40, 68 to 72.

### D2S_EnemyInfo

At least 1716 bytes. Made by `0C168320`. Built on `iSelCheck`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2, 1712 = A5000000.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 444, 456, 500 to 508, 528 to 828, 1592 to 1600, 1640 to 1656.

Taken apart by `0C168500`, which releases everything made with it.

### D2S_EquipCar

608 bytes. Made by `0C16A5A0`. Built on `ATimeAttack`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`, 148 `CARecord`, 196 `CARecord`, 244 `CARecord`, 292 `CARecord`, 340 `CARecord`, 388 `CARecord`, 436 `CARecord`, 484 `CARecord`, 532 `CARecord`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 84 = 0 (byte), 144 = -1, 192 = -1, 240 = -1, 288 = -1, 336 = -1, 384 = -1, 432 = -1, 480 = -1, 528 = -1.

Zero: 0 to 4, 16 to 20, 80, 88, 96, 120, 140, 168, 188, 216, 236, 264, 284, 312, 332, 360, 380, 408, 428, 456, 476, 504, 524.

Taken apart by `0C16A700`.

### D2S_Interrupt

352 bytes. Made by `0C16C300`. Built on `AGameSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 96 = -32, 104 = `0D000020`, 112 = `0D000020`, 128 = 00FEEFA0, 132 = `0D000000`, 136 = `0DFEEFE0`, 140 = `0D000000`, 144 = `0DFEEFE0`, 160 = -32, 168 = `0D000020`, 176 = `0D000020`, 192 = 00FEEFA0, 196 = `0D000000`, 200 = `0DFEEFE0`, 204 = `0D000000`, 208 = `0DFEEFE0`, 228 = 480.0, 236 = 640.0, 240 = 0.01, 244 = 10000.0, 248 = 8192, 256 = 80000000, 260 = 640.0, 264 = 480.0, 268 = 1.0, 272 = 1.0, 276 = 0.4142136, 280 = 1.333333, 284 = 0.75, 292 = -0.9238795, 296 = -0.3826834, 304 = 0.9238795, 308 = -0.3826834, 312 = 0.87537, 320 = -0.4834535, 324 = -0.87537, 332 = -0.4834535, 336 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 92, 100, 108, 116 to 124, 148 to 156, 164, 172, 180 to 188, 212 to 224, 232, 252, 288, 300, 316, 328.

Taken apart by `0C16C460`.

### D2S_SelChallenge

1752 bytes. Made by `0C16EC80`. Built on `D2S_EnemyInfo`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`, 1744 `krVertexEditHelper`, 1748 `krVertexEditHelper`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2, 1712 = A5000000.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 444, 456, 500 to 508, 528 to 828, 1592 to 1600, 1640 to 1656, 1716 to 1728.

Taken apart by `0C16F1C0`, which releases everything made with it.

### D2S_SelColor

540 bytes. Made by `0C16FD80`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 456, 480, 492, 536.

Taken apart by `0C170300`, which releases everything made with it.

### D2S_SelPreWait

440 bytes. Made by `0C175580`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396.

Taken apart by `0C175AA0`, which releases everything made with it.

### D2S_SelReceive

500 bytes. Made by `0C171460`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`, 492 `krVertexEditHelper`, 496 `krVertexEditHelper`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 440, 464, 476, 488.

Taken apart by `0C171CE0`, which releases everything made with it.

### D2S_SelSubChallenge

132 bytes. Made by `0C173B20`. Built on `iSelSub`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte), 108 = 257 (two bytes), 112 = 1 (byte).

Zero: 44 to 48, 60 to 64, 104, 116 to 124.

Taken apart by `0C173CA0`.

### D2S_SelSubReceive

120 bytes. Made by `0C1747A0`. Built on `iSelSub`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte), 108 = 257 (two bytes), 112 = 1 (byte).

Zero: 44 to 48, 60 to 64, 104, 116.

Taken apart by `0C174920`.

### D2S_SelSubWait

116 bytes. Made by `0C173400`. Built on `iSelSub`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte), 108 = 257 (two bytes), 112 = 1 (byte).

Zero: 44 to 48, 60 to 64, 104.

Taken apart by `0C173560`.

### D2S_SelWait

724 bytes. Made by `0C175DC0`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 448, 472.

Taken apart by `0C1762E0`, which releases everything made with it.

### D2S_VersusContinue

544 bytes. Made by `0C177CE0`. Built on `AGameSubSeq`, `AVersusSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Made with it: 508 `krVertexEditHelper`, 512 `krVertexEditHelper`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 516 = 1 (byte).

Zero: 0 to 4, 16 to 20, 80, 92 to 120, 496, 504.

Taken apart by `0C178260`, which releases everything made with it.

### D2S_VersusEnemyInfo

At least 1800 bytes. Made by `0C17A7A0`, a copy nothing calls. Built on `D2S_EnemyInfo`, `AGameSubSeq`, `AVersusSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`, 96 `LN2Cell`, 112 `LN2Cell`, 192 `iSelView`, 208 `LN2Cell`, 224 `LN2Cell`, 228 `iSelView`.

Made with it: 500 `ALightManager`, 504 `ASpotLight`, 508 `AParallelLight`, 512 `CCamMgr`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 92 = 'CELL', 108 = 'CELL', 124 = 0 (byte), 136 = 'SEQN', 152 = 1, 156 = -1, 188 = 'VIEW', 204 = 'CELL', 220 = 'CELL', 232 = -32, 240 = `0D000020`, 248 = `0D000020`, 264 = 00FEEFA0, 268 = `0D000000`, 272 = `0DFEEFE0`, 276 = `0D000000`, 280 = `0DFEEFE0`, 296 = -32, 304 = `0D000020`, 312 = `0D000020`, 328 = 00FEEFA0, 332 = `0D000000`, 336 = `0DFEEFE0`, 340 = `0D000000`, 344 = `0DFEEFE0`, 364 = 480.0, 372 = 640.0, 376 = 0.01, 380 = 10000.0, 384 = 8192, 392 = 80000000, 396 = 640.0, 400 = 480.0, 404 = 1.0, 408 = 1.0, 412 = 0.4142136, 416 = 1.333333, 420 = 0.75, 428 = -0.9238795, 432 = -0.3826834, 440 = 0.9238795, 444 = -0.3826834, 448 = 0.87537, 456 = -0.4834535, 460 = -0.87537, 468 = -0.4834535, 476 = 19, 484 = 14, 488 = 31, 492 = 2, 1796 = A5000000.

Zero: 0 to 4, 16 to 20, 80, 128 to 132, 144 to 148, 180 to 184, 236, 244, 252 to 260, 284 to 292, 300, 308, 316 to 324, 348 to 360, 368, 388, 424, 436, 452, 464, 472, 480, 520 to 528, 540, 584 to 592, 612 to 912, 1676 to 1684, 1724 to 1740.

Taken apart by `0C17AAE0`, which releases everything made with it.

### D2S_VersusLoserWait

384 bytes. Made by `0C179F80`. Built on `AGameSubSeq`, `AVersusSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 92, 116.

Taken apart by `0C17A160`.

### D2S_VersusResult

416 bytes. Made by `0C177540`. Built on `AResultBase`, `AGameSubSeq`, `AVersusSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80, 336 to 348, 356.

Taken apart by `0C177840`.

### d3h_BGMListDisp

416 bytes. Made by `0C19A040`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 396 `krCameraLookAt`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404, 412.

Taken apart by `0C19A1A0`, which releases everything made with it.

### d3h_CourseListDisp

412 bytes. Made by `0C199D40`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 396 `krCameraLookAt`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404.

Taken apart by `0C199EC0`, which releases everything made with it.

### d3h_CourseSelectBuntaDisp

444 bytes. Made by `0C19A3A0`. Built on `d3h_CourseSelectCmnDisp`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelDigit`, 376 `d3h_CourseSelectCmnDispCourseList`, 396 `krCameraLookAt`, 412 `krSelDigit`, 416 `d3h_CourseSelectCmnDispStatic`, 420 `d3h_CourseSelectCmnDispCourseList`, 428 `krVertexEditHelper`, 432 `krVertexEditHelper`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1, 424 = 2.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404, 436 to 440.

Taken apart by `0C19A840`, which releases everything made with it.

### d3h_CourseSelectCmnDisp

At least 428 bytes. Made by `0C193B80`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelDigit`, 376 `d3h_CourseSelectCmnDispCourseList`, 396 `krCameraLookAt`, 412 `krSelDigit`, 416 `d3h_CourseSelectCmnDispStatic`, 420 `d3h_CourseSelectCmnDispCourseList`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1, 424 = 2.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404.

Taken apart by `0C194880`, which releases everything made with it.

### d3h_CourseSelectCmnDispCourseList

60 bytes. Made by `0C1942E0`. Built on `LN2Cell`, `krSelMisc`.

Made with it: 48 `krVertexEditHelper`, 52 `krVertexEditHelper`.

Starts with: 8 = 'CELL', 28 = 2.

Zero: 0 to 4, 20 to 24, 32 to 44, 56.

Taken apart by `0C194920`, which releases everything made with it.

### d3h_CourseSelectKSDisp

436 bytes. Made by `0C195220`. Built on `d3h_CourseSelectCmnDisp`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelDigit`, 376 `d3h_CourseSelectCmnDispCourseList`, 396 `krCameraLookAt`, 412 `krSelDigit`, 416 `d3h_CourseSelectCmnDispStatic`, 420 `d3h_CourseSelectCmnDispCourseList`, 428 `krVertexEditHelper`, 432 `krVertexEditHelper`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1, 424 = 2.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404.

Taken apart by `0C195680`, which releases everything made with it.

### d3h_CourseSelectTADisp

428 bytes. Made by `0C195AE0`. Built on `d3h_CourseSelectCmnDisp`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelDigit`, 376 `d3h_CourseSelectCmnDispCourseList`, 396 `krCameraLookAt`, 412 `krSelDigit`, 416 `d3h_CourseSelectCmnDispStatic`, 420 `d3h_CourseSelectCmnDispCourseList`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1, 424 = 2.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404.

Taken apart by `0C195C40`, which releases everything made with it.

### d3h_KS_RivalSelectDisp

424 bytes. Made by `0C195CC0`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelDigit`, 376 `d3h_KS_RivalSelectDispRivalList`, 396 `krCameraLookAt`, 412 `krSelDigit`, 416 `d3h_KS_RivalSelectDispStatic`, 420 `d3h_KS_RivalSelectDispRivalList`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404.

Taken apart by `0C1969E0`, which releases everything made with it.

### d3h_KS_RivalSelectDispRivalList

40 bytes. Made by `0C196420`. Built on `LN2Cell`, `krSelMisc`.

Made with it: 20 `krVertexEditHelper`, 24 `krVertexEditHelper`.

Starts with: 8 = 'CELL'.

Zero: 0 to 4, 28 to 36.

Taken apart by `0C196A80`, which releases everything made with it.

### d3h_ModeSelectDisp

468 bytes. Made by `0C192A40`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelDigit`, 376 `krSelDigit`, 396 `krCameraLookAt`, 412 `krSelDigit`, 416 `krVertexEditHelper`, 420 `krVertexEditHelper`, 424 `krVertexEditHelper`, 428 `krPolygonEditHelper`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404, 432 to 440.

Taken apart by `0C193320`, which releases everything made with it.

### d3h_TA_BestTimeDisp

424 bytes. Made by `0C1995C0`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 396 `krCameraLookAt`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404, 412 to 420.

Taken apart by `0C199740`, which releases everything made with it.

### d3h_TA_RouteSelectDisp

436 bytes. Made by `0C197680`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelDigit`, 376 `krSelDigit`, 396 `krCameraLookAt`, 412 `krSelDigit`, 428 `krVertexEditHelper`, 432 `krVertexEditHelper`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404, 416 to 424.

Taken apart by `0C197CE0`, which releases everything made with it.

### d3h_TA_TimeZoneSelectDisp

436 bytes. Made by `0C198B40`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelDigit`, 376 `krSelDigit`, 396 `krCameraLookAt`, 412 `krSelDigit`, 428 `krVertexEditHelper`, 432 `krVertexEditHelper`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404, 416 to 424.

Taken apart by `0C1991C0`, which releases everything made with it.

### d3h_TA_WeatherSelectDisp

436 bytes. Made by `0C1980E0`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelDigit`, 376 `krSelDigit`, 396 `krCameraLookAt`, 412 `krSelDigit`, 428 `krVertexEditHelper`, 432 `krVertexEditHelper`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404, 416 to 424.

Taken apart by `0C198760`, which releases everything made with it.

### d3t_NameEntryDisp

512 bytes. Made by `0C1B0AE0`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 396 `krCameraLookAt`, 420 `GridObj`, 424 `GridInfo`, 428 `iMdlEdit`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1, 444 = -1, 448 = -1, 452 = -1, 456 = -1, 460 = -1, 468 = -2.0, 472 = 0.25, 476 = 0.4, 480 = 0.4, 488 = -2.0, 492 = 0.25, 496 = -1.08, 500 = -1.08, 508 = 1.0.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404, 412 to 416, 432 to 440, 464, 484, 504.

Taken apart by `0C1B11A0`, which releases everything made with it.

### d3t_NameEntryDisp2

416 bytes. Made by `0C1B1920`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelDigit`, 376 `krSelDigit`, 396 `krCameraLookAt`, 412 `krSelDigit`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404.

Taken apart by `0C1B1C00`, which releases everything made with it.

### d3t_PartsCrsDisp

488 bytes. Made by `0C1AE7E0`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelCursor2`, 376 `krSelCursor2`, 396 `krCameraLookAt`, 464 `krVertexEditHelper`, 484 `krSelCursor2`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1, 416 = 80000000, 424 = 4, 432 = -1, 436 = -1, 440 = -1, 480 = 00A50000.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404, 412, 420, 428, 444 to 460, 468 to 476.

Taken apart by `0C1AF420`, which releases everything made with it.

### d3t_PartsCrsDisp2

416 bytes. Made by `0C1B03E0`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelDigit`, 376 `krSelDigit`, 396 `krCameraLookAt`, 412 `krSelDigit`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404.

Taken apart by `0C1B06C0`, which releases everything made with it.

### d3y_inspectSign

At least 16 bytes. Made by `0C1BE2E0`.

Made with it: 8 `krVertexEditHelper`.

Starts with: 0 = 524341.

Zero: 4.

Taken apart by `0C1BE4A0`, which releases everything made with it.

### d3yRanking

268 bytes. Made by `0C1BD080`, measured up to the point where it needs something real.

Made with it: 8 a block of 182912 bytes.

Starts with: 28 = -32, 36 = `0D000020`, 44 = `0D000020`, 60 = 00FEEFA0, 64 = `0D000000`, 68 = `0DFEEFE0`, 72 = `0D000000`, 76 = `0DFEEFE0`, 92 = -32, 100 = `0D000020`, 108 = `0D000020`, 124 = 00FEEFA0, 128 = `0D000000`, 132 = `0DFEEFE0`, 136 = `0D000000`, 140 = `0DFEEFE0`, 160 = 480.0, 168 = 640.0, 172 = 0.01, 176 = 10000.0, 180 = 8192, 188 = 80000000, 192 = 640.0, 196 = 480.0, 200 = 1.0, 204 = 1.0, 208 = 0.4142136, 212 = 1.333333, 216 = 0.75, 224 = -0.9238795, 228 = -0.3826834, 236 = 0.9238795, 240 = -0.3826834, 244 = 0.87537, 252 = -0.4834535, 256 = -0.87537, 264 = -0.4834535.

Zero: 12 to 24, 32, 40, 48 to 56, 80 to 88, 96, 104, 112 to 120, 144 to 156, 164, 184, 220, 232, 248, 260.

Taken apart by `0C1BD7A0`.

### GACar

2388 bytes. Made by `0C026360`. Built on `Drawable`, `AModel`.

Made with it: 4 a block of 32 bytes, 20 `AModel` + 16, 812 `ARamModel`, 816 `AModel`.

Starts with: 16 = `0C2F4B98`, 24 = 'CELL', 64 = 1 (byte), 80 = 0 (two bytes), 212 = 257 (two bytes), 224 = 3, 228 = 3, 732 = 1, 736 = 2, 740 = 3, 744 = 4, 748 = 5, 804 = -1.0, 848 = -1, 852 = `0C297290`, 860 = 1, 864 = 2, 868 = 3, 872 = 4, 876 = 5, 880 = 6, 884 = 7, 888 = 8, 892 = 9, 896 = 10, 900 = 11, 904 = 12, 908 = 13, 912 = 14, 916 = 15, 920 = 16, 924 = 17, 928 = 18, 932 = 19, 936 = 20, 940 = 21, 944 = 22, 948 = 23, 952 = 24, 956 = 25, 960 = 26, 964 = 27, 968 = 28, 972 = 29, 976 = 30, 980 = 31, 984 = 32, 988 = 33, 992 = 34, 996 = 35, 1000 = 36, 1004 = 37, 1008 = 38, 1012 = 39, 1016 = 40, 1020 = 41, 1024 = 42, 1028 = 43, 1032 = 44, 1036 = 45, 1040 = 46, 1044 = 47, 1048 = 48, 1052 = 49, 1056 = 50, 1060 = 51, 1064 = 52, 1068 = 53, 1072 = 54, 1076 = 55, 1080 = 56, 1084 = 57, 1088 = 58, 1092 = 59, 1096 = 60, 1100 = 61, 1104 = 62, 1108 = 63, 1112 = 64, 1116 = 65, 1120 = 66, 1124 = 67, 1128 = 68, 1132 = 69, 1136 = 70, 1140 = 71, 1144 = 72, 1148 = 73, 1152 = 74, 1156 = 75, 1160 = 76, 1164 = 77, 1168 = 78, 1172 = 79, 1176 = 80, 1180 = 81, 1184 = 82, 1188 = 83, 1192 = 84, 1196 = 85, 1200 = 86, 1204 = 87, 1208 = 88, 1212 = 89, 1216 = 90, 1220 = 91, 1224 = 92, 1228 = 93, 1232 = 94, 1236 = 95, 1240 = 96, 1244 = 97, 1248 = 98, 1252 = 99, 1256 = 100, 1260 = 101, 1264 = 102, 1268 = 103, 1272 = 104, 1276 = 105, 1280 = 106, 1284 = 107, 1288 = 108, 1292 = 109, 1296 = 110, 1300 = 111, 1304 = 112, 1308 = 113, 1312 = 114, 1316 = 115, 1320 = 116, 1324 = 117, 1328 = 118, 1332 = 119, 1336 = 120, 1340 = 121, 1344 = 122, 1348 = 123, 1352 = 124, 1356 = 125, 1360 = 126, 1364 = 127, 1368 = 128, 1372 = 129, 1376 = 130, 1380 = 131, 1384 = 132, 1388 = 133, 1392 = 134, 1396 = 135, 1400 = 136, 1404 = 137, 1408 = 138, 1412 = 139, 1416 = 140, 1420 = 141, 1424 = 142, 1428 = 143, 1432 = 144, 1436 = 145, 1440 = 146, 1444 = 147, 1448 = 148, 1452 = 149, 1456 = 150, 1460 = 151, 1464 = 152, 1468 = 153, 1472 = 154, 1476 = 155, 1480 = 156, 1484 = 157, 1488 = 158, 1492 = 159, 1496 = 160, 1500 = 161, 1504 = 162, 1508 = 163, 1512 = 164, 1516 = 165, 1520 = 166, 1524 = 167, 1528 = 168, 1532 = 169, 1536 = 170, 1540 = 171, 1544 = 172, 1548 = 173, 1552 = 174, 1556 = 175, 1560 = 176, 1564 = 177, 1568 = 178, 1572 = 179, 1576 = 180, 1580 = 181, 1584 = 182, 1588 = 183, 1592 = 184, 1596 = 185, 1600 = 186, 1604 = 187, 1608 = 188, 1612 = 189, 1616 = 190, 1620 = 191, 1624 = 192, 1628 = 193, 1632 = 194, 1636 = 195, 1640 = 196, 1644 = 197, 1648 = 198, 1652 = 199, 1656 = 200, 1660 = 201, 1664 = 202, 1668 = 203, 1672 = 204, 1676 = 205, 1680 = 206, 1684 = 207, 1688 = 208, 1692 = 209, 1696 = 210, 1700 = 211, 1708 = -1, 1712 = -1, 1716 = 08070605, 1720 = 9 (two bytes), 1728 = 1 (byte), 1736 = -1, 1740 = 40.

Zero: 8 to 12, 36 to 60, 68 to 72, 216 to 220, 660 to 728, 756 to 800, 808, 820, 828 to 840, 856, 1704, 1724, 1732, 1744 to 1756, 2160 to 2164, 2180, 2200 to 2212, 2224 to 2228, 2236 to 2256, 2264, 2276 to 2300, 2308 to 2312, 2320 to 2336, 2344 to 2384.

Taken apart by `0C026640`, which releases everything made with it.

### GridInfo

28 bytes. Made by `0C0D1E60`.

Made with it: 4 a block of 32 bytes, 8 a block of 32 bytes.

Zero: 12 to 16, 24.

Taken apart by `0C0D2260`, which releases everything made with it.

### GridObj

32 bytes. Made by `0C0D1640`.

Starts with: 12 = 1.

Zero: 4 to 8, 16 to 28.

Taken apart by `0C0D1840`.

### HBunta

128 bytes. Made by `0C1848C0`. Built on `AGameSubSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Made with it: 36 `HSelectBuntaCrs`, 48 `AVisitGameOver`, 68 `HSelectBuntaCrs`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 88.

Taken apart by `0C185AC0`, which releases everything made with it.

### hBuntaLost

544 bytes. Made by `0C182920`. Built on `iRivalAfter`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76 to 100, 496, 508 to 516.

Taken apart by `0C2382C0`.

### HBuntaSelCrs

512 bytes. Made by `0C1832A0`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`, 500 `krPane`, 504 `iSelView`, 508 `iSelView`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 452, 476.

Taken apart by `0C183C20`, which was not measured to the end.

### hBuntaWon

544 bytes. Made by `0C182620`. Built on `iRivalAfter`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76 to 100, 496, 508 to 516.

Taken apart by `0C238220`.

### HLecture

124768 bytes. Made by `0C18AAC0`. Built on `AGameSubSeq`, `ATimeAttackSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 104, 128.

Taken apart by `0C18ACA0`.

### HResultBunta

416 bytes. Made by `0C187A80`. Built on `AGameSubSeq`, `HBuntaSub`, `AResultBase`.

Inside: 352 `LN2Cell`, 368 `LN2Cell`, 372 `LSeqList`.

Starts with: 316 = 'SEQN', 336 = 0 (byte), 348 = 'CELL', 364 = 'CELL', 380 = 0 (byte).

Zero: 252 to 264, 272, 308 to 312, 324 to 328, 388.

Taken apart by `0C187DC0`.

### HSelectBuntaCrs

512 bytes. Made by `0C1861E0`. Built on `AGameSubSeq`, `HBuntaSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 80 to 500.

Taken apart by `0C1863C0`.

### iADemo

At least 1048 bytes. Made by `0C0E18E0`. Built on `LSeqNode`.

Inside: 44 `CAVector`.

Starts with: 8 = 'SEQN', 636 = 0 (byte).

Zero: 0 to 4, 16 to 20, 32 to 40, 48, 80 to 108, 120 to 188, 196 to 228, 624 to 632, 640 to 676, 1016, 1028 to 1044.

Taken apart by `0C0E1D80`.

### iAdvScene

1224 bytes. Made by `0C0E5740`. Built on `AAdvSubSeq`, `LSeqNode`, `iADemo`, `iRecordScene`.

Inside: 44 `CAVector`, 1104 `LN2Cell`, 1120 `LN2Cell`, 1124 `LSeqList`.

Starts with: 8 = 'SEQN', 232 = 3, 236 = 20, 240 = 1, 256 = 13, 260 = 29, 264 = 8, 268 = 12, 272 = 10, 276 = 30, 280 = 6, 292 = 22, 296 = 24, 300 = 7, 304 = 29, 308 = 65537, 312 = 01000000, 316 = 1, 320 = 01010001, 324 = 01000000, 328 = 1, 332 = 65536, 336 = 01010000, 340 = 1, 344 = 65793, 348 = 01000000, 352 = 1, 356 = 65537, 360 = 01000000, 364 = 1, 368 = 65536, 380 = 1, 636 = 0 (byte), 1068 = 'SEQN', 1088 = 0 (byte), 1100 = 'CELL', 1116 = 'CELL', 1132 = 0 (byte), 1140 = 0 (byte), 1200 = 206.

Zero: 0 to 4, 16 to 20, 32 to 40, 48, 80 to 108, 120 to 188, 196 to 228, 244 to 252, 284 to 288, 372 to 376, 624 to 632, 640 to 676, 1016, 1028 to 1064, 1076 to 1080, 1144 to 1156, 1192, 1204 to 1220.

### iAreaNode

28 bytes. Made by `0C0ACDE0`. Built on `LN2Cell`.

Starts with: 8 = 'CELL'.

Zero: 0 to 4, 20 to 24.

Taken apart by `0C0AD040`.

### iBound

52 bytes. Made by `0C09B9E0`.

Starts with: 12 = 0.2, 16 = 0.06, 20 = 0.4, 28 = 0.2, 32 = 0.00162, 44 = -1, 48 = 1 (byte).

Zero: 4 to 8, 36 to 40.

Taken apart by `0C09BB80`.

### iBoundSelect

36 bytes. Made by `0C09BD80`.

Made with it: 4 `iBound`, 8 a block of 32 bytes.

Zero: 12, 24 to 32.

Taken apart by `0C09C020`, which releases everything made with it.

### iBoundSelect2

36 bytes. Made by `0C09C200`.

Made with it: 28 a block of 32 bytes, 32 a block of 32 bytes.

Starts with: 8 = -1.0, 12 = 1.0, 24 = 7F800000.

Zero: 4, 16 to 20.

Taken apart by `0C09C4C0`, which releases everything made with it.

### iBoundSelect3

At least 28 bytes. Made by `0C09C5C0`, a copy nothing calls.

Starts with: 20 = 0.2.

Zero: 4 to 16, 24.

Taken apart by `0C09C740`.

### iCamAplMgr

96 bytes. Made by `0C0B37C0`. Built on `LSeqNode`.

Inside: 40 `LN2Cell`, 56 `LN2Cell`, 60 `LN2List`.

Made with it: 32 `iMenuNode`, 44 `iMenuNode`.

Starts with: 8 = 'SEQN', 36 = 'CELL', 52 = 'CELL', 68 = 3.

Zero: 0 to 4, 16 to 24, 64, 72 to 80.

Taken apart by `0C0B4200`, which releases everything made with it.

### iCamAplMode

At least 56 bytes. Made by `0C0B4540`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 32 `LN2List`.

Starts with: 8 = 'CELL', 24 = 'CELL'.

Zero: 36 to 48.

Taken apart by `0C0B4660`.

### iCamAplModeCarVTR

At least 456 bytes. Made by `0C0B4DA0`. Built on `iCamAplMode`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 32 `LN2List`, 444 `CAPathPos`.

Made with it: 4 `iMenuNode`, 16 `iMenuNode`, 56 `iRaceCamera`, 424 `iMenuNode`, 428 `iMenuNode`, 448 a block of 1209600 bytes, 452 a block of 32 bytes.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 3.

Zero: 36, 44 to 48, 76, 436 to 440.

Taken apart by `0C0B5B20`, which was not measured to the end.

### iCamAplModeCtrCam

At least 64 bytes. Made by `0C0B47C0`, a copy nothing calls. Built on `iCamAplMode`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 32 `LN2List`.

Starts with: 8 = 'CELL', 24 = 'CELL'.

Zero: 36 to 48, 56 to 60.

Taken apart by `0C0B4B40`.

### iCamAplModeParam

At least 80 bytes. Made by `0C0B91A0`. Built on `iCamAplMode`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 32 `LN2List`.

Made with it: 4 `iMenuNodeS`, 16 `iMenuNode`, 56 a block of 128 bytes, 60 a block of 128 bytes, 72 a block of 192 bytes.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 15, 64 = 175, 68 = 1, 76 = 0 (byte).

Zero: 36, 44 to 48.

Taken apart by `0C0BBB00`, which releases everything made with it.

### iCamAplView

At least 320 bytes. Made by `0C0B9100`, a copy nothing calls. Built on `LView`.

Inside: 28 `LN2Cell`, 44 `LN2Cell`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 316.

### iCAMPAdv

At least 492 bytes. Made by `0C0BE1C0`, a copy nothing calls. Built on `iCamAplMode`, `iCamAplModeParam`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 32 `LN2List`.

Made with it: 4 `iMenuNodeS`, 16 `iMenuNode`, 56 a block of 128 bytes, 60 a block of 128 bytes, 72 a block of 192 bytes, 88 `iMenuNode`, 92 `iMenuNode`, 96 `iMenuNodeOnOff`, 100 `iVtr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 15, 64 = 175, 68 = 1, 76 = 0 (byte), 448 = 0 (byte).

Zero: 36, 44 to 48, 104 to 436, 452 to 476.

Taken apart by `0C0BEF60`, which leaves 100 in memory.

### iCAMPRelay

At least 520 bytes. Made by `0C0BCBA0`. Built on `iCamAplMode`, `iCamAplModeParam`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 32 `LN2List`, 492 `CAPathPos`, 504 `CAPathPos`, 516 `CAPathPos`.

Made with it: 4 `iMenuNodeS`, 16 `iMenuNode`, 56 a block of 128 bytes, 60 a block of 128 bytes, 72 a block of 192 bytes, 88 `iMenuNode`, 92 `iMenuNodeOnOff`, 96 `iMenuNode`, 112 `iVtr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 15, 64 = 175, 68 = 1, 76 = 0 (byte), 108 = 0 (byte), 468 = 3600, 480 = 0 (byte).

Zero: 36, 44 to 48, 464, 484 to 488, 496 to 500, 508 to 512.

Taken apart by `0C0BDB80`, which leaves 112 in memory.

### iCGBuf

At least 16 bytes. Made by `0C0DF2A0`.

Zero: 4 to 12.

Taken apart by `0C0DF3C0`.

### iCGBufAdv

16 bytes. Made by `0C0DF7C0`, a copy nothing calls. Built on `iCGBuf`.

Starts with: 8 = 10800, 12 = `0C4823D8`.

Zero: 4.

Taken apart by `0C0DF900`.

### iCGBufEnd

16 bytes. Made by `0C0DF620`. Built on `iCGBuf`.

Starts with: 8 = 10000, 12 = `0C764A0C`.

Zero: 4.

Taken apart by `0C0DF760`.

### iCGBufRep

16 bytes. Made by `0C0DF480`. Built on `iCGBuf`.

Starts with: 8 = 7200, 12 = `0C63D438`.

Zero: 4.

Taken apart by `0C0DF5C0`.

### iClossFade

28 bytes. Made by `0C0B3380`, a copy nothing calls. Built on `iMdlEdit`.

Made with it: 16 a block of 288 bytes.

Starts with: 20 = 10923.

Zero: 4.

Taken apart by `0C0B3600`, which releases everything made with it.

### iCoinDisp

36 bytes. Made by `0C113920`.

Made with it: 8 `iPolNum`, 12 `iPolNum`.

Zero: 4, 16 to 32.

Taken apart by `0C113E20`, which releases everything made with it.

### iConquer

128 bytes. Made by `0C0C1960`.

Made with it: 4 `iSprPol`.

Starts with: 8 = 30, 12 = 8, 92 = -1.0, 96 = -1.0, 100 = -1.0, 104 = -1.0, 108 = 1.0, 112 = 1.0, 116 = 1.0, 120 = 1.0.

Zero: 16 to 88, 124.

Taken apart by `0C0C1D20`, which releases everything made with it.

### iCrsNameObj

12 bytes. Made by `0C0DA2C0`.

Zero: 4 to 8.

Taken apart by `0C0DA3E0`.

### iCrsNavi

80 bytes. Made by `0C0C1FC0`, measured up to the point where it needs something real.

Made with it: 4 `GridInfo`, 8 `GridObj`, 12 `ARamModel`, 16 `AModel`, 24 `iPath`.

Zero: 20.

Taken apart by `0C0C2D60`.

### iDiskBrake

At least 20 bytes. Made by `0C0C37A0`, a copy nothing calls. Built on `iMdlEdit`.

Starts with: 16 = 5.0.

Zero: 4, 12.

Taken apart by `0C0C3A60`.

### iEndingScene

1240 bytes. Made by `0C0E9220`. Built on `ASysSeq`, `AVisitSub`, `LSeqNode`, `iADemo`, `iRecordScene`.

Inside: 44 `CAVector`, 1104 `LN2Cell`, 1120 `LN2Cell`, 1124 `LSeqList`, 1200 `CAPathPos`, 1212 `CAPathPos`, 1224 `CAPathPos`, 1236 `CAPathPos`.

Starts with: 8 = 'SEQN', 636 = 0 (byte), 1068 = 'SEQN', 1088 = 0 (byte), 1100 = 'CELL', 1116 = 'CELL', 1132 = 0 (byte).

Zero: 0 to 4, 16 to 20, 32 to 40, 48, 80 to 108, 120 to 188, 196 to 228, 624 to 632, 640 to 676, 1016, 1028 to 1064, 1076 to 1080, 1136 to 1140, 1176, 1188 to 1196, 1204 to 1208, 1216 to 1220, 1228 to 1232.

Taken apart by `0C232A00`.

### iFader

12 bytes. Made by `0C0C4F60`.

Made with it: 4 a block of 288 bytes, 8 a block of 288 bytes.

Taken apart by `0C0C5180`, which releases everything made with it.

### iFont

100 bytes. Made by `0C0C62C0`.

Starts with: 24 = 1.0.

Zero: 28 to 52, 68, 88, 96.

Taken apart by `0C0C6440`.

### iFontTalk

488 bytes. Made by `0C0C6DE0`. Built on `iFont`.

Starts with: 24 = 1.0, 100 = 10, 104 = 15.

Zero: 28 to 52, 68, 88, 96, 108, 352 to 356, 480 to 484.

Taken apart by `0C0C6F40`.

### iGame2D

At least 220 bytes. Made by `0C0C7400`.

Made with it: 4 `iPolTime`, 8 `iPolTime`, 12 `iPolTime`, 16 `iPolTime`, 20 `iPolTime`, 28 `iSprRealNum`, 100 `iSprSpr`, 104 `iSprPol`, 112 a block of 64 bytes.

Starts with: 64 = -1, 68 = -1, 72 = -1, 76 = -1, 92 = 1.0, 124 = 2.65, 128 = -7.5, 132 = 5.85, 136 = 0.25, 140 = 3.0, 144 = 3.0, 148 = 3.0, 152 = 3.0, 164 = -2.0, 168 = 0.25, 172 = 3.0, 176 = 3.0, 184 = -59.0, 188 = 0.01639344, 192 = 1.0, 196 = 1.0, 208 = 3.0, 212 = 3.0, 216 = 1.0.

Zero: 96, 116 to 120, 160, 180, 200 to 204.

Taken apart by `0C0C8880`, which releases everything made with it.

### iGame2DData

168 bytes. Made by `0C0C71E0`.

Starts with: 8 = 1, 36 = -1, 40 = -1, 44 = -1, 76 = 1, 80 = 1, 104 = 001FFFFF, 124 = 0 (byte).

Zero: 4, 12 to 32, 48 to 72, 84 to 100, 108 to 120, 128 to 164.

Taken apart by `0C0C73A0`.

### iGame2DTA

At least 288 bytes. Made by `0C0CB4C0`. Built on `iGame2D`.

Made with it: 4 `iPolTime`, 8 `iPolTime`, 12 `iPolTime`, 16 `iPolTime`, 20 `iPolTime`, 28 `iSprRealNum`, 100 `iSprSpr`, 104 `iSprPol`, 112 a block of 64 bytes, 220 `iSprPol`, 224 `iPolTime`, 228 `iPolTime`, 232 `iPolTime`, 236 `iPolTimeBar`, 240 `iPolTimeBar`, 244 `iPolTime`, 248 `iPolTime`, 256 `iPolTimeBar`, 260 `iPolTime`, 264 `iPolTime`, 272 `iPolTimeBar`, 276 a block of 64 bytes.

Starts with: 64 = -1, 68 = -1, 72 = -1, 76 = -1, 92 = 1.0, 124 = 2.65, 128 = -7.5, 132 = 5.85, 136 = 0.25, 140 = 3.0, 144 = 3.0, 148 = 3.0, 152 = 3.0, 164 = -2.0, 168 = 0.25, 172 = 3.0, 176 = 3.0, 184 = -59.0, 188 = 0.01639344, 192 = 1.0, 196 = 1.0, 208 = 3.0, 212 = 3.0, 216 = 1.0.

Zero: 96, 108, 116 to 120, 160, 180, 200 to 204, 280 to 284.

Taken apart by `0C0CDD20`, which releases everything made with it.

### iGame2DVisit

768 bytes. Made by `0C0C9F20`. Built on `iGame2D`.

Made with it: 4 `iPolTime`, 8 `iPolTime`, 12 `iPolTime`, 16 `iPolTime`, 20 `iPolTime`, 28 `iSprRealNum`, 100 `iSprSpr`, 104 `iSprPol`, 112 a block of 64 bytes, 228 `iSprPol`, 232 a block of 64 bytes, 236 a block of 64 bytes.

Starts with: 64 = -1, 68 = -1, 72 = -1, 76 = -1, 92 = 1.0, 124 = 2.65, 128 = -7.5, 132 = 5.85, 136 = 0.25, 140 = 3.0, 144 = 3.0, 148 = 3.0, 152 = 3.0, 164 = -2.0, 168 = 0.25, 172 = 3.0, 176 = 3.0, 184 = -59.0, 188 = 0.01639344, 192 = 1.0, 196 = 1.0, 208 = 3.0, 212 = 3.0, 216 = 1.0.

Zero: 96, 108, 116 to 120, 160, 180, 200 to 204.

Taken apart by `0C0CAD20`, which releases everything made with it.

### iGameOver

24 bytes. Made by `0C0CFC80`.

Made with it: 12 `iSprPol`.

Starts with: 8 = 10.

Zero: 4.

Taken apart by `0C0CFEE0`, which releases everything made with it.

### iGarageCam

304 bytes. Made by `0C0A24E0`, a copy nothing calls. Built on `LN2Cell`, `CCamera`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 244.

Taken apart by `0C0A6CA0`.

### iGasStand

412 bytes. Made by `0C0D00A0`. Built on `AAdvSubSeq`.

Inside: 48 `LN2Cell`, 64 `LN2Cell`, 68 `LSeqList`.

Starts with: 12 = 'SEQN', 32 = 0 (byte), 44 = 'CELL', 60 = 'CELL', 76 = 0 (byte), 84 = 0 (byte), 108 = 2, 372 = `0C2FBDD4`, 408 = 0 (two bytes).

Zero: 4 to 8, 20 to 24, 96, 112 to 116, 360 to 368, 376, 404.

Taken apart by `0C0D0340`, which was not measured to the end.

### iGridUVObj

36 bytes. Made by `0C0D2300`.

Made with it: 4 a block of 32 bytes, 12 `GridInfo`, 24 `GridObj`.

Starts with: 28 = 7F800000, 32 = 7F800000.

Zero: 8, 16 to 20.

Taken apart by `0C0D27E0`, which releases everything made with it.

### iHiLight

104 bytes. Made by `0C0D31E0`. Built on `LN2List`.

Inside: 16 `LN2Cell`, 32 `LN2Cell`.

Starts with: 12 = 'CELL', 28 = 'CELL'.

Taken apart by `0C0D35A0`.

### iHLLeaf

124 bytes. Made by `0C0D3BE0`. Built on `LN2Cell`.

Made with it: 24 `iMdlEdit`.

Starts with: 12 = 'CELL', 64 = 1.0, 116 = -1, 120 = -1.

Zero: 4 to 8, 20, 40 to 48, 60, 68, 84.

Taken apart by `0C0D3FC0`, which releases everything made with it.

### iLCCar2Car

At least 304 bytes. Made by `0C0A4FA0`, a copy nothing calls. Built on `LN2Cell`, `CCamera`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 244, 288 to 300.

Taken apart by `0C0A50C0`.

### iLCCarAround

At least 256 bytes. Made by `0C0A4CE0`, a copy nothing calls. Built on `LN2Cell`, `CCamera`, `iRaceCamera`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 252.

Taken apart by `0C0A4D80`.

### iLCCntChange

At least 248 bytes. Made by `0C0A52E0`, a copy nothing calls. Built on `LN2Cell`, `CCamera`, `iLCFixed`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 244.

Taken apart by `0C0A53E0`.

### iLCFixed

288 bytes. Made by `0C0A3BC0`, a copy nothing calls. Built on `LN2Cell`, `CCamera`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 244.

Taken apart by `0C0A3C60`.

### iLCFixedShake

At least 428 bytes. Made by `0C0A6400`, a copy nothing calls. Built on `LN2Cell`, `CCamera`, `iLCFixed`.

Inside: 396 `CAVector`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 244, 384 to 392, 412 to 424.

Taken apart by `0C0A65C0`.

### iLCHomingCar

At least 552 bytes. Made by `0C0A57C0`, a copy nothing calls. Built on `iLCSizeFix`.

Inside: 516 `CCarCamChain`, 540 `CCarCamChain`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1, 324 = 728, 512 = 'CELL', 536 = 'CELL'.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 252, 504 to 508, 520 to 532, 544 to 548.

Taken apart by `0C0A5BA0`.

### iLCLating

432 bytes. Made by `0C09E5C0`. Built on `LN2Cell`, `CCamera`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1, 324 = 728.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 252.

Taken apart by `0C09E800`.

### iLCLoadCar

436 bytes. Made by `0C0A31E0`. Built on `LN2Cell`, `CCamera`, `iLCLating`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1, 324 = 728.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 252.

Taken apart by `0C0A7300`.

### iLCOneFrame

At least 556 bytes. Made by `0C0A5DE0`, a copy nothing calls. Built on `iLCSizeFix`.

Inside: 520 `CCarCamChain`, 544 `CCarCamChain`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1, 324 = 728, 516 = 'CELL', 540 = 'CELL'.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 252, 508 to 512, 524 to 536, 548 to 552.

Taken apart by `0C0A61C0`.

### iLCRailCam

At least 328 bytes. Made by `0C0A67E0`, a copy nothing calls. Built on `LN2Cell`, `CCamera`, `iLCLating`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1, 324 = 728.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 252.

Taken apart by `0C0A6880`.

### iLCRailCam2

At least 248 bytes. Made by `0C0A6B40`, a copy nothing calls. Built on `LN2Cell`, `CCamera`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 244.

Taken apart by `0C0A6BE0`.

### iLCSizeFix

448 bytes. Made by `0C0A4A20`, a copy nothing calls. Built on `LN2Cell`, `CCamera`, `iLCLating`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1, 324 = 728.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 252.

Taken apart by `0C0A4AC0`.

### iLCZoom

At least 260 bytes. Made by `0C0A4340`, a copy nothing calls. Built on `LN2Cell`, `CCamera`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1, 256 = 1.0.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 252.

Taken apart by `0C0A4460`.

### iLCZoomSize

At least 260 bytes. Made by `0C0A46A0`, a copy nothing calls. Built on `LN2Cell`, `CCamera`, `iLCZoom`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1, 256 = 1.0.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 252.

Taken apart by `0C0A4800`.

### iLeafMgr

16 bytes. Made by `0C0D44C0`.

Made with it: 4 `CEffLeaves`, 8 `AModel`.

Starts with: 12 = 80.

Taken apart by `0C0D48A0`, which releases everything made with it.

### iLightObj

At least 136 bytes. Made by `0C0D4EA0`, a copy nothing calls. Built on `iMdlEditVtx`.

Starts with: 40 = 5.0, 44 = 1.5, 48 = 16384, 116 = 8.0, 120 = 7.0, 124 = 1.0, 128 = 15.0.

Zero: 4, 36, 132.

Taken apart by `0C0D5020`, which was not measured to the end.

### iLightObjWall

At least 136 bytes. Made by `0C0D5380`, a copy nothing calls, measured up to the point where it needs something real. Built on `iMdlEditVtx`, `iLightObj`.

Starts with: 16 = -1, 40 = 0.7, 44 = -3.0, 48 = 512, 116 = 16.7, 120 = 8.0, 124 = 5.6, 128 = 1.0.

Zero: 4 to 12, 20 to 24, 32 to 36, 132.

Taken apart by `0C0D55A0`.

### iList

At least 36 bytes. Made by `0C0D5920`. Built on `LN2List`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL'.

Taken apart by `0C0D5A40`.

### iMaintenance

112 bytes. Made by `0C116A20`. Built on `iResultEquip`, `iPartsEquip`.

Made with it: 4 `iSprPol`, 8 `iSprPol`.

Starts with: 24 = 5, 36 = 1, 56 = 58, 76 = `0C30C7EC`, 88 = 1.

Zero: 12 to 20, 28 to 32, 48 to 52, 80.

Taken apart by `0C234060`, which was not measured to the end.

### iMangaSmoke

64 bytes. Made by `0C0D5AC0`.

Starts with: 8 = -0.6, 16 = -2.0, 20 = 0.6, 28 = -2.0, 32 = -0.6, 40 = 2.0, 44 = 0.6, 52 = 2.0.

Zero: 4, 12, 24, 36, 48.

Taken apart by `0C0D5D60`.

### iMdlEdit

12 bytes. Made by `0C0D7AA0`.

Zero: 4.

Taken apart by `0C0D7D00`.

### iMdlEditVtx

At least 8 bytes. Made by `0C0D7EE0`. Built on `iMdlEdit`.

Zero: 4.

Taken apart by `0C0D8180`, which was not measured to the end.

### iMenuNode

64 bytes. Made by `0C14DE80`. Built on `LN2Cell`.

Starts with: 8 = 'CELL'.

Zero: 0 to 4, 16 to 44.

Taken apart by `0C14E040`.

### iMenuNodeOnOff

64 bytes. Made by `0C14E520`. Built on `LN2Cell`, `iMenuNode`, `iMenuNodeS`.

Made with it: 48 a block of 32 bytes.

Starts with: 8 = 'CELL', 52 = 2.

Zero: 0 to 4, 16 to 44.

### iMenuNodeS

64 bytes. Made by `0C14E220`. Built on `LN2Cell`, `iMenuNode`.

Starts with: 8 = 'CELL'.

Zero: 0 to 4, 16 to 44.

Taken apart by `0C14E380`, which was not measured to the end.

### iModel

At least 40 bytes. Made by `0C0D87A0`. Built on `AObjTag`.

Zero: 4 to 12, 32 to 36.

Taken apart by `0C0D8A20`, which was not measured to the end.

### iMValueF

32 bytes. Made by `0C0D9020`. Built on `iMValue`.

Made with it: 8 a block of 32 bytes.

Zero: 0.

Taken apart by `0C0D9180`, which releases everything made with it.

### iMValueI

32 bytes. Made by `0C0D96E0`. Built on `iMValue`.

Made with it: 8 a block of 32 bytes.

Zero: 0.

Taken apart by `0C0D9840`, which releases everything made with it.

### iMValueU

32 bytes. Made by `0C0D9380`. Built on `iMValue`.

Made with it: 8 a block of 32 bytes.

Zero: 0.

Taken apart by `0C0D94E0`, which releases everything made with it.

### iNameObj

At least 32 bytes. Made by `0C0D9A40`, a copy nothing calls.

Made with it: 12 a block of 32 bytes, 16 a block of 32 bytes, 20 a block of 32 bytes, 28 a block of 32 bytes.

Zero: 4 to 8, 24.

Taken apart by `0C0D9C00`, which releases everything made with it.

### iPartsEquip

At least 92 bytes. Made by `0C115A20`. Built on `iResultEquip`.

Made with it: 4 `iSprPol`, 8 `iSprPol`.

Starts with: 24 = 5, 36 = 1, 56 = 10, 88 = 1.

Zero: 12 to 20, 28 to 32, 48 to 52, 76 to 80.

Taken apart by `0C115E00`, which was not measured to the end.

### iPath

20 bytes. Made by `0C0DE9A0`.

Made with it: 16 a block of 32 bytes.

Starts with: 4 = 166 (byte).

Taken apart by `0C0DED80`, which releases everything made with it.

### iPolBar

At least 40 bytes. Made by `0C0DD1E0`, a copy nothing calls. Built on `iPolNum`.

Zero: 4 to 32.

Taken apart by `0C232200`.

### iPolNum

64 bytes. Made by `0C0DB740`.

Zero: 4, 12 to 16, 28 to 32.

Taken apart by `0C0DBA80`.

### iPolNumSel

64 bytes. Made by `0C110260`, a copy nothing calls. Built on `iPolNum`.

Zero: 4, 12 to 16, 28 to 36.

Taken apart by `0C110500`.

### iPolPlusMinus

At least 96 bytes. Made by `0C0DCBE0`, a copy nothing calls. Built on `iPolNum`.

Made with it: 12 a block of 32 bytes.

Starts with: 20 = 1.0, 24 = 1.0, 68 = 5.86, 72 = -0.81, 76 = `0C059E00`.

Zero: 4 to 8, 16, 28 to 64, 80 to 92.

Taken apart by `0C0DCE00`, which releases everything made with it.

### iPolRealNum

48 bytes. Made by `0C0DBCE0`. Built on `iPolNum`.

Made with it: 24 a block of 32 bytes.

Starts with: 32 = 1.0, 36 = 1.0.

Zero: 4 to 8, 16 to 20, 28, 40 to 44.

Taken apart by `0C0DBEE0`, which releases everything made with it.

### iPolTime

96 bytes. Made by `0C0DC940`. Built on `iPolNum`.

Zero: 4, 12 to 16, 28 to 32.

Taken apart by `0C0DCA60`.

### iPolTimeBar

80 bytes. Made by `0C0DD380`. Built on `iPolNum`, `iPolTime`.

Made with it: 12 a block of 32 bytes.

Starts with: 4 = 1, 20 = 1.0, 24 = 1.0, 72 = 1.0, 76 = 1.0.

Zero: 28 to 32, 44 to 52.

Taken apart by `0C2322A0`, which releases everything made with it.

### iPtcl

60 bytes. Made by `0C13D5C0`. Built on `CEvent`.

Starts with: 12 = 'CEVT', 56 = 41989 (two bytes).

Zero: 4 to 8.

Taken apart by `0C13D720`.

### iRaceCamera

300 bytes. Made by `0C09D3A0`. Built on `LN2Cell`, `CCamera`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 252.

Taken apart by `0C0A3980`.

### iRampoly

At least 8 bytes. Made by `0C0DEE40`, a copy nothing calls.

Zero: 4.

Taken apart by `0C0DF120`.

### iRecCut

At least 20 bytes. Made by `0C0DF960`.

Zero: 4 to 16.

Taken apart by `0C0DFAC0`.

### iRecCutAdv

36 bytes. Made by `0C0E0080`, a copy nothing calls. Built on `iRecCut`.

Starts with: 20 = 450, 24 = 5400, 28 = 12, 32 = `0C4822B8`.

Zero: 4 to 16.

Taken apart by `0C0E0220`.

### iRecCutEnd

36 bytes. Made by `0C0DFE80`. Built on `iRecCut`.

Starts with: 20 = 5000, 24 = 5000, 28 = 1, 32 = `0C764938`.

Zero: 4 to 16.

Taken apart by `0C0E0020`.

### iRecCutRep

36 bytes. Made by `0C0DFC80`. Built on `iRecCut`.

Starts with: 20 = 3600, 24 = 3600, 28 = 1, 32 = `0C63D364`.

Zero: 4 to 16.

Taken apart by `0C0DFE20`.

### iRecMgr

At least 4 bytes. Made by `0C0E0560`.

Taken apart by `0C0E0680`.

### iRecMgrAdv

At least 16 bytes. Made by `0C0E1340`, a copy nothing calls. Built on `iRecMgr`.

Made with it: 4 `iCGBufAdv`, 8 `iRecCutAdv`.

Zero: 12.

Taken apart by `0C0E1700`, which releases everything made with it.

### iRecMgrEnd

24 bytes. Made by `0C0E0D40`. Built on `iRecMgr`.

Made with it: 4 `iCGBufEnd`, 8 `iRecCutEnd`.

Taken apart by `0C0E1100`, which releases everything made with it.

### iRecMgrRep

12 bytes. Made by `0C0E07C0`. Built on `iRecMgr`.

Made with it: 4 `iCGBufRep`, 8 `iRecCutRep`.

Taken apart by `0C0E0B80`, which releases everything made with it.

### iRecordScene

At least 1060 bytes. Made by `0C0E52E0`. Built on `LSeqNode`, `iADemo`.

Inside: 44 `CAVector`.

Starts with: 8 = 'SEQN', 636 = 0 (byte).

Zero: 0 to 4, 16 to 20, 32 to 40, 48, 80 to 108, 120 to 188, 196 to 228, 624 to 632, 640 to 676, 1016, 1028 to 1056.

### iReplayScene

1164 bytes. Made by `0C0E8300`. Built on `AAdvSubSeq`, `LSeqNode`, `iADemo`, `iRecordScene`.

Inside: 44 `CAVector`, 1104 `LN2Cell`, 1120 `LN2Cell`, 1124 `LSeqList`, 1152 `CAPathPos`.

Made with it: 1156 `iFader`.

Starts with: 8 = 'SEQN', 636 = 0 (byte), 1068 = 'SEQN', 1088 = 0 (byte), 1100 = 'CELL', 1116 = 'CELL', 1132 = 0 (byte), 1140 = 0 (byte).

Zero: 0 to 4, 16 to 20, 32 to 40, 48, 80 to 108, 120 to 188, 196 to 228, 624 to 632, 640 to 676, 1016, 1028 to 1064, 1076 to 1080, 1144 to 1148.

Taken apart by `0C0E8820`, which was not measured to the end.

### iResult2D

At least 20 bytes. Made by `0C0EC1A0`.

Made with it: 16 `iSprPol`.

Zero: 4 to 12.

Taken apart by `0C0ECC00`, which was not measured to the end.

### iResult2DAll

192 bytes. Made by `0C0EF020`. Built on `iResult2D`.

Made with it: 16 `iSprPol`, 20 `iPolTime`, 24 `iPolTime`, 28 `iPolTime`, 32 `iPolTime`, 36 `iPolTime`, 40 `iPolTimeBar`, 44 `iPolTimeBar`, 48 `iPolTimeBar`, 52 `iPolTimeBar`, 56 `iPolTimeBar`.

Starts with: 60 = 5.05, 64 = -3.42, 72 = 4.89, 76 = -3.14, 84 = 4.73, 88 = -3.14, 96 = 4.48, 100 = -3.14, 108 = 4.320001, 112 = -3.14, 120 = 4.080001, 124 = -3.14, 132 = 3.920001, 136 = -3.14, 168 = 3.1, 172 = -2.3, 180 = 5.05, 184 = -3.7.

Zero: 4 to 12, 68, 80, 92, 104, 116, 128, 140, 176, 188.

Taken apart by `0C0EF1C0`, which releases everything made with it.

### iResult2DPnt

At least 192 bytes. Made by `0C0ECDC0`. Built on `iResult2D`.

Made with it: 16 `iSprPol`, 20 `iPolTime`, 24 `iPolTime`, 28 `iPolTime`, 32 `iPolTime`, 36 `iPolTime`, 40 `iPolTimeBar`, 44 `iPolTimeBar`, 48 `iPolTimeBar`, 52 `iPolTimeBar`, 56 `iPolTimeBar`.

Starts with: 60 = 5.05, 64 = -2.45, 72 = 4.89, 76 = -2.17, 84 = 4.73, 88 = -2.17, 96 = 4.48, 100 = -2.17, 108 = 4.320001, 112 = -2.17, 120 = 4.080001, 124 = -2.17, 132 = 3.920001, 136 = -2.17, 168 = 3.1, 172 = -1.33, 180 = 5.05, 184 = -2.73.

Zero: 4 to 12, 68, 80, 92, 104, 116, 128, 140, 176, 188.

Taken apart by `0C0EDD80`, which was not measured to the end.

### iResult2DTA

304 bytes. Made by `0C0EEDA0`. Built on `iResult2D`, `iResult2DPnt`.

Made with it: 16 `iSprPol`, 20 `iPolTime`, 24 `iPolTime`, 28 `iPolTime`, 32 `iPolTime`, 36 `iPolTime`, 40 `iPolTimeBar`, 44 `iPolTimeBar`, 48 `iPolTimeBar`, 52 `iPolTimeBar`, 56 `iPolTimeBar`, 192 `iPolNum`, 196 `iPolNum`, 200 `iPolNum`, 204 `iPolNum`, 208 `iPolNum`, 212 `iPolNum`, 216 `iPolNum`, 220 `iPolNum`, 224 `iPolNum`, 228 `iPolNum`, 232 `iPolNum`, 236 `iPolNum`, 240 `iPolNum`, 244 `iPolNum`, 296 a block of 32 bytes, 300 `iMdlEdit`.

Starts with: 60 = 4.65, 64 = -4.04, 72 = 4.49, 76 = -4.04, 84 = 4.33, 88 = -4.04, 96 = 4.170001, 100 = -4.04, 108 = 4.010001, 112 = -4.04, 120 = 3.850001, 124 = -4.04, 132 = 3.690001, 136 = -4.04, 144 = 3.53, 148 = -4.04, 156 = 3.37, 160 = -4.04, 168 = 3.1, 172 = -1.33, 180 = 5.05, 184 = -2.73, 252 = 4.79, 256 = -4.05, 268 = 10.0, 272 = 0.02.

Zero: 4 to 12, 68, 80, 92, 104, 116, 128, 140, 152, 164, 176, 188, 248, 260 to 264, 276 to 292.

Taken apart by `0C0EEF60`, which releases everything made with it.

### iResult2DVisit

312 bytes. Made by `0C0EE600`. Built on `iResult2D`, `iResult2DPnt`.

Made with it: 16 `iSprPol`, 20 `iPolTime`, 24 `iPolTime`, 28 `iPolTime`, 32 `iPolTime`, 36 `iPolTime`, 40 `iPolTimeBar`, 44 `iPolTimeBar`, 48 `iPolTimeBar`, 52 `iPolTimeBar`, 56 `iPolTimeBar`, 192 `iPolNum`, 196 `iPolNum`, 200 `iPolNum`, 204 `iPolNum`, 208 `iPolNum`, 212 `iPolNum`, 216 `iPolNum`, 220 `iPolNum`, 224 `iPolNum`, 228 `iPolNum`, 232 `iPolNum`, 236 `iPolNum`, 240 `iPolNum`, 244 `iPolNum`, 296 a block of 32 bytes, 300 `iMdlEdit`, 304 `iPolRealNum`, 308 `iPolTimeBar`.

Starts with: 60 = 4.87, 64 = -2.51, 72 = 4.64, 76 = -2.51, 84 = 4.48, 88 = -2.51, 96 = 4.32, 100 = -2.51, 108 = 4.16, 112 = -2.51, 120 = 4.0, 124 = -2.51, 132 = 3.84, 136 = -2.51, 144 = 3.53, 148 = -4.38, 156 = 3.37, 160 = -4.38, 168 = 3.1, 172 = -1.33, 180 = 5.05, 184 = -2.73, 252 = 4.79, 256 = -4.39, 268 = 10.0, 272 = 0.02.

Zero: 4 to 12, 68, 80, 92, 104, 116, 128, 140, 152, 164, 176, 188, 248, 260 to 264, 276 to 292.

Taken apart by `0C0EEBA0`, which releases everything made with it.

### iResultEquip

At least 56 bytes. Made by `0C115500`.

Made with it: 4 `iSprPol`, 8 `iSprPol`.

Starts with: 24 = 5, 36 = 1.

Zero: 12 to 20, 28, 48 to 52.

Taken apart by `0C115940`, which releases everything made with it.

### iRivalAfter

At least 520 bytes. Made by `0C0EF240`. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76 to 100, 496, 508 to 516.

Taken apart by `0C0EF5C0`.

### iRivalLost

544 bytes. Made by `0C0F1900`. Built on `ASysSeq`, `AVisitSub`, `iRivalAfter`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76 to 100, 496, 508 to 516.

Taken apart by `0C2332E0`.

### iRivalMove

128 bytes. Made by `0C0F4D20`. Built on `LN2Cell`.

Starts with: 8 = 'CELL', 16 = 1, 52 = -0.2, 96 = 200, 100 = 2, 104 = 0.001, 108 = -0.0005.

Zero: 0 to 4, 20 to 48, 56 to 92.

Taken apart by `0C0F5280`.

### iRivalName

40 bytes. Made by `0C0F3280`.

Starts with: 4 = -1, 8 = -1, 12 = 119.

Zero: 16 to 36.

Taken apart by `0C0F4320`.

### iRivalScene

512 bytes. Made by `0C0F8340`. Built on `iSelCmn`, `LSeqNode`.

Inside: 40 `iSelView`, 56 `LN2Cell`, 72 `LN2Cell`, 76 `iSelView`.

Made with it: 348 `ALightManager`, 352 `ASpotLight`, 356 `AParallelLight`, 360 `CCamMgr`.

Starts with: 8 = 'SEQN', 36 = 'VIEW', 52 = 'CELL', 68 = 'CELL', 80 = -32, 88 = `0D000020`, 96 = `0D000020`, 112 = 00FEEFA0, 116 = `0D000000`, 120 = `0DFEEFE0`, 124 = `0D000000`, 128 = `0DFEEFE0`, 144 = -32, 152 = `0D000020`, 160 = `0D000020`, 176 = 00FEEFA0, 180 = `0D000000`, 184 = `0DFEEFE0`, 188 = `0D000000`, 192 = `0DFEEFE0`, 212 = 480.0, 220 = 640.0, 224 = 0.01, 228 = 10000.0, 232 = 8192, 240 = 80000000, 244 = 640.0, 248 = 480.0, 252 = 1.0, 256 = 1.0, 260 = 0.4142136, 264 = 1.333333, 268 = 0.75, 276 = -0.9238795, 280 = -0.3826834, 288 = 0.9238795, 292 = -0.3826834, 296 = 0.87537, 304 = -0.4834535, 308 = -0.87537, 316 = -0.4834535, 324 = 19, 332 = 14, 336 = 31, 340 = 2.

Zero: 0 to 4, 16 to 20, 28 to 32, 84, 92, 100 to 108, 132 to 140, 148, 156, 164 to 172, 196 to 208, 216, 236, 272, 284, 300, 312, 320, 328, 368 to 404, 416, 424, 432 to 436, 492 to 496, 504.

Taken apart by `0C0F86E0`, which releases everything made with it.

### iRivalScroll

100 bytes. Made by `0C0F5720`.

Starts with: 24 = 20.0, 48 = 14.0, 64 = -14.0, 76 = -14.0, 80 = 14.0, 92 = 14.0.

Zero: 4 to 20, 28 to 44, 52 to 60, 68 to 72, 84 to 88, 96.

Taken apart by `0C0F58E0`.

### iRivalWon

544 bytes. Made by `0C0F0A00`. Built on `ASysSeq`, `AVisitSub`, `iRivalAfter`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76 to 100, 496, 508 to 516.

Taken apart by `0C2332A0`.

### iRMList

64 bytes. Made by `0C0F4660`.

Inside: 16 `LN2Cell`, 32 `LN2Cell`, 36 `LN2List`.

Made with it: 8 `iRivalMove`, 20 `iRivalMove`, 40 `iRivalMove`.

Starts with: 12 = 'CELL', 28 = 'CELL'.

Taken apart by `0C0F4AA0`, which releases everything made with it.

### iRotateCam

304 bytes. Made by `0C0A2AA0`. Built on `LN2Cell`, `CCamera`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 244.

Taken apart by `0C0A6EC0`.

### iSelAllFace

At least 96 bytes. Made by `0C111340`, a copy nothing calls.

Made with it: 4 `iSelCrsFace`, 8 `iSelCrsFace`, 12 `iSelCrsFace`, 16 `iSelCrsFace`, 20 `iSelCrsFace`.

Starts with: 92 = `0DFEFEA0`.

Zero: 24 to 72, 80 to 88.

Taken apart by `0C111C60`, which releases everything made with it.

### iSelCar

700 bytes. Made by `0C12D1E0`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`, 688 `krPane`, 692 `iSelView`, 696 `iSelView`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 448, 460, 500, 676 to 680.

Taken apart by `0C12DB60`, which releases everything made with it.

### iSelCardBuy

512 bytes. Made by `0C0FFDE0`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2, 504 = 0 (byte).

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 440, 452, 496, 508.

Taken apart by `0C100360`, which releases everything made with it.

### iSelCardCheck

4720 bytes. Made by `0C1097E0`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelCheck`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 444, 456, 500 to 508, 528 to 556, 732 to 1024, 1052 to 1056, 1360, 1432 to 1448, 4444, 4712.

Taken apart by `0C1099C0`, which releases everything made with it.

### iSelCardIn

1748 bytes. Made by `0C0FBB20`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2, 1732 = 0 (byte).

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 440, 468, 484.

Taken apart by `0C0FC080`, which releases everything made with it.

### iSelCardInfo

476 bytes. Made by `0C0FF120`, a copy nothing calls. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 456.

Taken apart by `0C0FF640`, which releases everything made with it.

### iSelCardRenew

492 bytes. Made by `0C1031C0`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2, 480 = 0 (byte).

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 440, 448, 456, 476, 484.

Taken apart by `0C103720`, which releases everything made with it.

### iSelCardSucceed

492 bytes. Made by `0C105900`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2, 480 = 0 (byte).

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 440, 448, 456, 476, 484.

Taken apart by `0C105E60`, which releases everything made with it.

### iSelCarName

At least 28 bytes. Made by `0C10FCA0`, a copy nothing calls.

Made with it: 16 a block of 32 bytes, 20 `GridInfo`, 24 `GridObj`.

Starts with: 12 = 0.0625.

Zero: 4.

Taken apart by `0C1100E0`, which releases everything made with it.

### iSelCheck

At least 512 bytes. Made by `0C108460`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 444, 456, 500 to 508.

Taken apart by `0C108A20`, which releases everything made with it.

### iSelCrs

At least 540 bytes. Made by `0C114200`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`, 532 `krPane`, 536 `iSelView`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 440, 460, 472, 496 to 528.

Taken apart by `0C114A20`, which releases everything made with it.

### iSelCrsFace

40 bytes. Made by `0C111080`, a copy nothing calls. Built on `iGridUVObj`.

Made with it: 4 a block of 32 bytes, 12 `GridInfo`, 24 `GridObj`.

Starts with: 8 = 18, 16 = 5, 28 = 0.2, 32 = 7F800000.

Zero: 20, 36.

Taken apart by `0C1111C0`, which releases everything made with it.

### iSelDispCar

At least 20 bytes. Made by `0C10F040`.

Made with it: 12 a block of 32 bytes.

Zero: 4 to 8, 16.

Taken apart by `0C10F3A0`, which releases everything made with it.

### iSelEnd

96 bytes. Made by `0C1235A0`. Built on `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1.

Zero: 44 to 48, 60 to 64.

Taken apart by `0C1239C0`.

### iSelGameMode

584 bytes. Made by `0C124FA0`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`, 440 `iSprPol`, 576 `krPane`, 580 `iSelView`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436, 464, 548.

Taken apart by `0C1258C0`, which releases everything made with it.

### iSelMain

At least 100 bytes. Made by `0C118A60`. Built on `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte).

Zero: 44 to 48, 60 to 64.

Taken apart by `0C118E80`.

### iSelMain01

At least 100 bytes. Made by `0C119100`. Built on `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelMain`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte).

Zero: 44 to 48, 60 to 64.

Taken apart by `0C119260`.

### iSelMain0102

At least 100 bytes. Made by `0C119F60`. Built on `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelMain`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 60 = 1, 68 = 2, 96 = 1 (byte).

Zero: 44 to 48, 64, 72.

Taken apart by `0C11A0C0`.

### iSelMain02

100 bytes. Made by `0C11A2C0`. Built on `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelMain`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 60 = 2, 68 = 3, 72 = 1, 96 = 1 (byte).

Zero: 44 to 48, 64.

Taken apart by `0C11A420`.

### iSelMaker

508 bytes. Made by `0C12BDA0`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`, 496 `krPane`, 500 `iSelView`, 504 `iSelView`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436, 452, 464.

Taken apart by `0C12C700`, which releases everything made with it.

### iSelMission

528 bytes. Made by `0C123B60`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`, 520 `krPane`, 524 `iSelView`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 448, 472, 484.

Taken apart by `0C124340`, which releases everything made with it.

### iSelName

620 bytes. Made by `0C1263E0`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`, 608 `krPane`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 448, 464, 580, 612 to 616.

Taken apart by `0C126B20`, which releases everything made with it.

### iSelObj

64 bytes. Made by `0C1288A0`. Built on `LN2List`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Made with it: 40 `iSprSpr`, 44 `iSprPol`.

Starts with: 8 = 'CELL', 24 = 'CELL'.

Taken apart by `0C128B20`, which releases everything made with it.

### iSelOptCrs

1060 bytes. Made by `0C129240`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`, 1048 `krPane`, 1052 `iSelView`, 1056 `iSelView`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 452, 468, 600.

Taken apart by `0C129BC0`, which releases everything made with it.

### iSelPassword

556 bytes. Made by `0C12EF60`. Built on `iSelCmn`, `ASysSeq`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`, 88 `iSelView`, 104 `LN2Cell`, 120 `LN2Cell`, 124 `iSelView`.

Made with it: 396 `ALightManager`, 400 `ASpotLight`, 404 `AParallelLight`, 408 `CCamMgr`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 84 = 'VIEW', 100 = 'CELL', 116 = 'CELL', 128 = -32, 136 = `0D000020`, 144 = `0D000020`, 160 = 00FEEFA0, 164 = `0D000000`, 168 = `0DFEEFE0`, 172 = `0D000000`, 176 = `0DFEEFE0`, 192 = -32, 200 = `0D000020`, 208 = `0D000020`, 224 = 00FEEFA0, 228 = `0D000000`, 232 = `0DFEEFE0`, 236 = `0D000000`, 240 = `0DFEEFE0`, 260 = 480.0, 268 = 640.0, 272 = 0.01, 276 = 10000.0, 280 = 8192, 288 = 80000000, 292 = 640.0, 296 = 480.0, 300 = 1.0, 304 = 1.0, 308 = 0.4142136, 312 = 1.333333, 316 = 0.75, 324 = -0.9238795, 328 = -0.3826834, 336 = 0.9238795, 340 = -0.3826834, 344 = 0.87537, 352 = -0.4834535, 356 = -0.87537, 364 = -0.4834535, 372 = 19, 380 = 14, 384 = 31, 388 = 2.

Zero: 0 to 4, 16 to 20, 76 to 80, 132, 140, 148 to 156, 180 to 188, 196, 204, 212 to 220, 244 to 256, 264, 284, 320, 332, 348, 360, 368, 376.

Taken apart by `0C12F4A0`, which releases everything made with it.

### iSelRemain

12 bytes. Made by `0C110580`.

Made with it: 4 `iPolNum`, 8 `iPolNum`.

Taken apart by `0C110F40`, which releases everything made with it.

### iSelRenewCardCheck

544 bytes. Made by `0C10E9C0`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelCheck`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2, 540 = 0 (byte).

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 444, 456, 500 to 508.

Taken apart by `0C10EB40`, which releases everything made with it.

### iSelRival

568 bytes. Made by `0C131020`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`, 556 `krPane`, 560 `iSelView`, 564 `iSelView`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 440, 468, 480, 492, 516 to 548.

Taken apart by `0C1319C0`, which releases everything made with it.

### iSelSave

472 bytes. Made by `0C132600`, a copy nothing calls. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 440, 456, 468.

Taken apart by `0C132B60`, which releases everything made with it.

### iSelSaveCheck

532 bytes. Made by `0C10E500`. Built on `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelCheck`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`, 108 `iSelView`, 124 `LN2Cell`, 140 `LN2Cell`, 144 `iSelView`.

Made with it: 416 `ALightManager`, 420 `ASpotLight`, 424 `AParallelLight`, 428 `CCamMgr`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 104 = 'VIEW', 120 = 'CELL', 136 = 'CELL', 148 = -32, 156 = `0D000020`, 164 = `0D000020`, 180 = 00FEEFA0, 184 = `0D000000`, 188 = `0DFEEFE0`, 192 = `0D000000`, 196 = `0DFEEFE0`, 212 = -32, 220 = `0D000020`, 228 = `0D000020`, 244 = 00FEEFA0, 248 = `0D000000`, 252 = `0DFEEFE0`, 256 = `0D000000`, 260 = `0DFEEFE0`, 280 = 480.0, 288 = 640.0, 292 = 0.01, 296 = 10000.0, 300 = 8192, 308 = 80000000, 312 = 640.0, 316 = 480.0, 320 = 1.0, 324 = 1.0, 328 = 0.4142136, 332 = 1.333333, 336 = 0.75, 344 = -0.9238795, 348 = -0.3826834, 356 = 0.9238795, 360 = -0.3826834, 364 = 0.87537, 372 = -0.4834535, 376 = -0.87537, 384 = -0.4834535, 392 = 19, 400 = 14, 404 = 31, 408 = 2.

Zero: 44 to 48, 60 to 64, 96 to 100, 152, 160, 168 to 176, 200 to 208, 216, 224, 232 to 240, 264 to 276, 284, 304, 340, 352, 368, 380, 388, 396, 436 to 444, 456, 500 to 508.

Taken apart by `0C10E680`, which releases everything made with it.

### iSelShiftLever

At least 36 bytes. Made by `0C112FA0`.

Made with it: 0 `AModel`, 4 `ALightManager`, 8 `ASpotLight`.

Starts with: 16 = -3.2, 20 = 2.4.

Zero: 12, 24 to 28.

Taken apart by `0C113620`, which releases everything made with it.

### iSelSub

At least 112 bytes. Made by `0C11A900`. Built on `LSeqNode`, `iSeqNode`, `LSeqList`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 96 = 1 (byte), 108 = 257 (two bytes).

Zero: 44 to 48, 60 to 64, 104.

Taken apart by `0C11B1A0`.

### iSelSub01

120 bytes. Made by `0C11BD20`. Built on `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte), 108 = 257 (two bytes), 112 = 1 (byte).

Zero: 44 to 48, 60 to 64, 104, 116.

Taken apart by `0C11BEA0`.

### iSelSub02

120 bytes. Made by `0C11CDE0`. Built on `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte), 108 = 257 (two bytes), 112 = 1 (byte).

Zero: 44 to 48, 60 to 64, 104, 116.

Taken apart by `0C11CF60`.

### iSelSub03

132 bytes. Made by `0C11D520`. Built on `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte), 108 = 256 (two bytes), 116 = 1 (byte).

Zero: 44 to 48, 60 to 64, 104, 120 to 128.

Taken apart by `0C11D6A0`.

### iSelSub0302

140 bytes. Made by `0C11E060`. Built on `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte), 108 = 257 (two bytes), 116 = 1 (byte).

Zero: 44 to 48, 60 to 64, 104, 120 to 136.

Taken apart by `0C11E1E0`.

### iSelSub0303

140 bytes. Made by `0C11F200`. Built on `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte), 108 = 257 (two bytes), 116 = 1 (byte).

Zero: 44 to 48, 60 to 64, 104, 120 to 136.

Taken apart by `0C11F380`.

### iSelSub04

124 bytes. Made by `0C11FE80`. Built on `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte), 108 = 257 (two bytes), 112 = 1 (byte).

Zero: 44 to 48, 60 to 64, 104, 116.

Taken apart by `0C120000`.

### iSelSub0402

120 bytes. Made by `0C120E40`. Built on `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte), 108 = 257 (two bytes), 112 = 1 (byte).

Zero: 44 to 48, 60 to 64, 104, 116.

Taken apart by `0C120FC0`.

### iSelSub05

120 bytes. Made by `0C121700`. Built on `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte), 108 = 256 (two bytes), 112 = 1 (byte).

Zero: 44 to 48, 60 to 64, 104, 116.

Taken apart by `0C121880`.

### iSelSub10

144 bytes. Made by `0C122160`, a copy nothing calls. Built on `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte), 108 = 257 (two bytes), 136 = 1 (byte).

Zero: 44 to 48, 60 to 64, 104, 112 to 128.

Taken apart by `0C1222E0`.

### iSelTACrs

1588 bytes. Made by `0C134C80`. Built on `iSelVsCrs`.

Inside: 16 `iSelView`, 32 `LN2Cell`, 48 `LN2Cell`, 52 `iSelView`, 388 `LN2Cell`, 404 `LN2Cell`, 408 `LSeqList`.

Made with it: 324 `ALightManager`, 328 `ASpotLight`, 332 `AParallelLight`, 336 `CCamMgr`, 676 `krPane`, 680 `iSelView`, 684 `iSelView`, 688 `iSelView`, 692 `iSelView`, 696 `iSelView`, 700 `iSelView`, 1584 `iSelView`.

Starts with: 12 = 'VIEW', 28 = 'CELL', 44 = 'CELL', 56 = -32, 64 = `0D000020`, 72 = `0D000020`, 88 = 00FEEFA0, 92 = `0D000000`, 96 = `0DFEEFE0`, 100 = `0D000000`, 104 = `0DFEEFE0`, 120 = -32, 128 = `0D000020`, 136 = `0D000020`, 152 = 00FEEFA0, 156 = `0D000000`, 160 = `0DFEEFE0`, 164 = `0D000000`, 168 = `0DFEEFE0`, 188 = 480.0, 196 = 640.0, 200 = 0.01, 204 = 10000.0, 208 = 8192, 216 = 80000000, 220 = 640.0, 224 = 480.0, 228 = 1.0, 232 = 1.0, 236 = 0.4142136, 240 = 1.333333, 244 = 0.75, 252 = -0.9238795, 256 = -0.3826834, 264 = 0.9238795, 268 = -0.3826834, 272 = 0.87537, 280 = -0.4834535, 284 = -0.87537, 292 = -0.4834535, 300 = 19, 308 = 14, 312 = 31, 316 = 2, 352 = 'SEQN', 372 = 0 (byte), 384 = 'CELL', 400 = 'CELL', 416 = 0 (byte), 668 = 0 (byte), 1580 = 0 (two bytes).

Zero: 4 to 8, 60, 68, 76 to 84, 108 to 116, 124, 132, 140 to 148, 172 to 184, 192, 212, 248, 260, 276, 288, 296, 304, 344 to 348, 360 to 364, 448, 488, 496 to 512, 660 to 664, 704 to 1564.

Taken apart by `0C135280`, which releases everything made with it.

### iSelView

448 bytes. Made by `0C114120`, a copy nothing calls. Built on `LView`.

Inside: 28 `LN2Cell`, 44 `LN2Cell`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 316.

### iSelVsConfirm

532 bytes. Made by `0C138D80`. Built on `iSelCmn`, `LSeqNode`.

Inside: 40 `iSelView`, 56 `LN2Cell`, 72 `LN2Cell`, 76 `iSelView`.

Made with it: 348 `ALightManager`, 352 `ASpotLight`, 356 `AParallelLight`, 360 `CCamMgr`.

Starts with: 8 = 'SEQN', 36 = 'VIEW', 52 = 'CELL', 68 = 'CELL', 80 = -32, 88 = `0D000020`, 96 = `0D000020`, 112 = 00FEEFA0, 116 = `0D000000`, 120 = `0DFEEFE0`, 124 = `0D000000`, 128 = `0DFEEFE0`, 144 = -32, 152 = `0D000020`, 160 = `0D000020`, 176 = 00FEEFA0, 180 = `0D000000`, 184 = `0DFEEFE0`, 188 = `0D000000`, 192 = `0DFEEFE0`, 212 = 480.0, 220 = 640.0, 224 = 0.01, 228 = 10000.0, 232 = 8192, 240 = 80000000, 244 = 640.0, 248 = 480.0, 252 = 1.0, 256 = 1.0, 260 = 0.4142136, 264 = 1.333333, 268 = 0.75, 276 = -0.9238795, 280 = -0.3826834, 288 = 0.9238795, 292 = -0.3826834, 296 = 0.87537, 304 = -0.4834535, 308 = -0.87537, 316 = -0.4834535, 324 = 19, 332 = 14, 336 = 31, 340 = 2.

Zero: 0 to 4, 16 to 20, 28 to 32, 84, 92, 100 to 108, 132 to 140, 148, 156, 164 to 172, 196 to 208, 216, 236, 272, 284, 300, 312, 320, 328, 368 to 376, 396 to 400.

Taken apart by `0C139100`, which releases everything made with it.

### iSelVsCrs

704 bytes. Made by `0C136760`. Built on `AGameSubSeq`, `iSelCmn`.

Inside: 16 `iSelView`, 32 `LN2Cell`, 48 `LN2Cell`, 52 `iSelView`, 388 `LN2Cell`, 404 `LN2Cell`, 408 `LSeqList`.

Made with it: 324 `ALightManager`, 328 `ASpotLight`, 332 `AParallelLight`, 336 `CCamMgr`, 676 `krPane`, 680 `iSelView`, 684 `iSelView`, 688 `iSelView`, 692 `iSelView`, 696 `iSelView`, 700 `iSelView`.

Starts with: 12 = 'VIEW', 28 = 'CELL', 44 = 'CELL', 56 = -32, 64 = `0D000020`, 72 = `0D000020`, 88 = 00FEEFA0, 92 = `0D000000`, 96 = `0DFEEFE0`, 100 = `0D000000`, 104 = `0DFEEFE0`, 120 = -32, 128 = `0D000020`, 136 = `0D000020`, 152 = 00FEEFA0, 156 = `0D000000`, 160 = `0DFEEFE0`, 164 = `0D000000`, 168 = `0DFEEFE0`, 188 = 480.0, 196 = 640.0, 200 = 0.01, 204 = 10000.0, 208 = 8192, 216 = 80000000, 220 = 640.0, 224 = 480.0, 228 = 1.0, 232 = 1.0, 236 = 0.4142136, 240 = 1.333333, 244 = 0.75, 252 = -0.9238795, 256 = -0.3826834, 264 = 0.9238795, 268 = -0.3826834, 272 = 0.87537, 280 = -0.4834535, 284 = -0.87537, 292 = -0.4834535, 300 = 19, 308 = 14, 312 = 31, 316 = 2, 352 = 'SEQN', 372 = 0 (byte), 384 = 'CELL', 400 = 'CELL', 416 = 0 (byte), 668 = 0 (byte).

Zero: 4 to 8, 60, 68, 76 to 84, 108 to 116, 124, 132, 140 to 148, 172 to 184, 192, 212, 248, 260, 276, 288, 296, 304, 344 to 348, 360 to 364, 448, 488, 496 to 512, 660 to 664.

Taken apart by `0C137500`, which releases everything made with it.

### iSelVsMain

At least 100 bytes. Made by `0C1358A0`. Built on `iSelMain`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte).

Zero: 44 to 48, 60 to 64.

### iSelVsSub04

124 bytes. Made by `0C1364A0`. Built on `iSelSub04`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte), 108 = 257 (two bytes), 112 = 1 (byte).

Zero: 44 to 48, 60 to 64, 104, 116.

### iSelVsWait

1516 bytes. Made by `0C139AE0`. Built on `LSeqNode`.

Starts with: 8 = 'SEQN'.

Zero: 0 to 4, 16 to 20, 28 to 36, 56, 188, 224 to 228, 256 to 264.

Taken apart by `0C139D80`, which was not measured to the end.

### iSprNum

At least 20 bytes. Made by `0C0DA960`.

Zero: 4 to 16.

Taken apart by `0C0DAC40`.

### iSprPol

84 bytes. Made by `0C145420`. Built on `ARamModel`, `iSprite`.

Starts with: 36 = 1 (byte).

Zero: 12, 24, 40 to 60.

Taken apart by `0C1456C0`.

### iSprPolDelayed

88 bytes. Made by `0C145FE0`. Built on `ARamModel`, `iSprite`, `iSprPol`.

Made with it: 56 a block of 32 bytes, 60 a block of 32 bytes.

Starts with: 36 = 1 (byte), 64 = 8192, 72 = 1.0, 76 = 1.0, 80 = 0.4142136.

Zero: 12, 24, 40 to 52.

Taken apart by `0C146140`, which releases everything made with it.

### iSprRealNum

64 bytes. Made by `0C0DADC0`, a copy nothing calls. Built on `iSprNum`.

Zero: 4 to 16.

Taken apart by `0C0DB060`.

### iSprSpr

44 bytes. Made by `0C143BA0`. Built on `iSprite`.

Made with it: 12 a block of 32 bytes, 20 a block of 32 bytes, 40 a block of 32 bytes.

Zero: 8, 16, 24 to 28, 36.

Taken apart by `0C143EC0`, which releases everything made with it.

### iSprStr

At least 32 bytes. Made by `0C144640`, a copy nothing calls. Built on `iSprite`.

Zero: 12 to 28.

Taken apart by `0C144C80`.

### iStart2D

At least 164 bytes. Made by `0C14AAE0`.

Made with it: 4 `iCrsNameObj`, 36 `iSprPol`, 40 `iRivalName`.

Starts with: 16 = 0.65, 44 = 00FFFFFF, 48 = 00FFFFFF, 60 = 720.0, 72 = -720.0, 76 = 80000000, 148 = -1, 160 = `0C31EE90`.

Zero: 8 to 12, 24 to 32, 52, 64, 144, 152 to 156.

Taken apart by `0C14B5A0`, which releases everything made with it.

### iStart2D1P

164 bytes. Made by `0C14B880`. Built on `iStart2D`.

Made with it: 4 `iCrsNameObj`, 28 `iFont`, 32 `iFont`, 36 `iSprPol`, 40 `iRivalName`.

Starts with: 16 = 0.65, 44 = 00FFFFFF, 48 = 00FFFFFF, 60 = 720.0, 72 = -720.0, 76 = 80000000, 84 = -8.588623e+07, 88 = D9A3C1A3, 92 = D2A3C5A3, 96 = 0 (byte), 100 = E2C6F0C9, 104 = A500F9BC, 132 = 6, 136 = 3, 148 = -1, 160 = `0C31EE90`.

Zero: 8 to 12, 24, 52, 64, 140 to 144, 152 to 156.

Taken apart by `0C14C120`, which releases everything made with it.

### iStart2DTA

164 bytes. Made by `0C14D760`. Built on `iStart2D`.

Made with it: 4 `iCrsNameObj`, 36 `iSprPol`, 40 `iRivalName`.

Starts with: 16 = 0.65, 44 = 00FFFFFF, 48 = 00FFFFFF, 60 = 720.0, 72 = -720.0, 76 = 80000000, 148 = -1, 160 = `0C31EE90`.

Zero: 8 to 12, 24 to 32, 52, 64, 144, 152 to 156.

Taken apart by `0C14D880`, which releases everything made with it.

### iStart2DVS

264 bytes. Made by `0C14C4C0`. Built on `iStart2D`, `iStart2D1P`.

Made with it: 4 `iCrsNameObj`, 28 `iFont`, 32 `iFont`, 36 `iSprPol`, 40 `iRivalName`, 188 `iPolRealNum`, 192 `iPolRealNum`, 196 `iPolRealNum`, 200 `iPolRealNum`, 204 `iPolRealNum`, 208 `iPolRealNum`, 212 `iMdlEdit`, 216 `iMdlEdit`, 220 `iMdlEdit`, 224 `iMdlEdit`, 228 `iMdlEdit`, 232 `iMdlEdit`, 236 `iMdlEdit`, 240 `iMdlEdit`, 244 `iMdlEdit`, 248 `iMdlEdit`, 252 `iMdlEdit`.

Starts with: 16 = 0.65, 44 = 00FFFFFF, 48 = 00FFFFFF, 60 = 720.0, 72 = -720.0, 76 = 80000000, 84 = -8.588623e+07, 88 = D9A3C1A3, 92 = D2A3C5A3, 96 = 0 (byte), 100 = E2C6F0C9, 104 = A500F9BC, 132 = 6, 136 = 3, 148 = -1, 160 = `0C31EE90`, 256 = 00FFFFFF.

Zero: 8 to 12, 24, 52, 64, 140 to 144, 152 to 156, 164 to 184, 260.

Taken apart by `0C14D3C0`, which releases everything made with it.

### iTalkObj

604 bytes. Made by `0C0F5F40`.

Made with it: 4 `iRivalScroll`, 8 `iRivalScroll`, 12 `iRivalScroll`, 16 `iRivalScroll`, 20 `iRivalScroll`, 24 `iRivalScroll`, 28 `iRivalScroll`, 32 `iRivalScroll`, 36 `iRivalScroll`, 40 `iRivalScroll`, 52 `iFontTalk`, 56 `iFont`.

Starts with: 44 = `0C345648`, 60 = `0C31BA18`, 80 = 0 (byte), 556 = 1.0.

Zero: 48, 64 to 76, 84, 332 to 368, 376 to 472.

Taken apart by `0C0F6740`, which releases everything made with it.

### iTestRun

448 bytes. Made by `0C14EEC0`. Built on `ARaceResultCatchIF`, `LSeqNode`, `iSeqNode`.

Made with it: 52 `ARace`.

Starts with: 8 = 'SEQN'.

Zero: 0 to 4, 16 to 20.

Taken apart by `0C14F1A0`, which releases everything made with it.

### iTimeNode

72 bytes. Made by `0C0AE0E0`. Built on `LN2Cell`.

Inside: 56 `CAPathPos`, 68 `CAPathPos`.

Starts with: 8 = 'CELL'.

Zero: 0 to 4, 20 to 52, 60 to 64.

Taken apart by `0C0AE5E0`.

### iTreadEnvlp

100 bytes. Made by `0C14FE20`. Built on `LN2Cell`.

Made with it: 20 a block of 864 bytes, 28 a block of 1536 bytes, 32 a block of 1536 bytes + 1392, 56 a block of 32 bytes.

Starts with: 12 = 'CELL', 36 = 2, 40 = 10, 48 = 5, 52 = 0.1, 60 = FF7FFFFF, 68 = FF7FFFFF, 72 = 7F7FFFFF, 80 = 7F7FFFFF.

Zero: 4 to 8, 24, 44.

Taken apart by `0C1501C0`, which releases everything made with it.

### iTreadMgr

44 bytes. Made by `0C151200`.

Inside: 16 `LN2Cell`, 32 `LN2Cell`, 36 `LN2List`.

Starts with: 12 = 'CELL', 28 = 'CELL'.

Zero: 40.

Taken apart by `0C151460`.

### iTreadNode

108 bytes. Made by `0C150720`. Built on `LN2Cell`.

Inside: 52 `LN2List`.

Starts with: 12 = 'CELL', 28 = 'CELL', 44 = 'CELL', 96 = 0 (two bytes), 100 = 80.0, 104 = 20.

Zero: 4 to 8, 56.

Taken apart by `0C150AA0`.

### iUpDownCam

At least 248 bytes. Made by `0C0A2E20`, a copy nothing calls. Built on `LN2Cell`, `CCamera`.

Starts with: 12 = 'CELL', 24 = -10.0, 56 = 1.0, 60 = 1.0, 64 = 0.7853982, 68 = 1.0, 76 = -10.0, 108 = 1.0, 112 = 1.0, 116 = 0.7853982, 120 = 1.0, 128 = -10.0, 160 = 1.0, 164 = 1.0, 168 = 0.7853982, 172 = 1.0, 236 = 1.

Zero: 4 to 8, 20, 28 to 52, 72, 80 to 104, 124, 132 to 156, 176 to 220, 228 to 232, 240 to 244.

Taken apart by `0C0A70E0`.

### iUserTestE

32 bytes. Made by `0C153580`. Built on `LSeqNode`.

Starts with: 8 = 'SEQN'.

Zero: 0 to 4, 16 to 20.

### iUserTestF

128 bytes. Made by `0C153AC0`. Built on `AVisit`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Made with it: 36 `AVisitSelect`, 48 `AVisitGameOver`, 68 `AVisitSelect`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 3, 92 = 1 (byte).

Zero: 0 to 4, 16 to 20, 88, 96.

Taken apart by `0C153C00`, which releases everything made with it.

### iVtr

32 bytes. Made by `0C1573A0`.

Zero: 4 to 8.

Taken apart by `0C1574C0`.

### iWheelEquip

92 bytes. Made by `0C1175A0`. Built on `iResultEquip`.

Made with it: 4 `iSprPol`, 8 `iSprPol`, 56 `iSprPol`, 60 `iSprPol`, 64 `iBoundSelect2`.

Starts with: 24 = 5, 36 = 1, 80 = -1.

Zero: 12 to 20, 28, 48 to 52, 72, 84.

Taken apart by `0C117E20`, which was not measured to the end.

### krBodyColorChips

32 bytes. Made by `0C1B41C0`. Built on `LN2Cell`, `krSelMisc`.

Made with it: 28 `krPolygonEditHelper`.

Starts with: 8 = 'CELL'.

Zero: 0 to 4, 20 to 24.

Taken apart by `0C1B45A0`, which releases everything made with it.

### krBoundSelect

24 bytes. Made by `0C1B3800`.

Zero: 4 to 20.

Taken apart by `0C1B3960`.

### krCarSelectDisp

412 bytes. Made by `0C1B4800`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 396 `krCameraLookAt`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404.

Taken apart by `0C1B4960`, which releases everything made with it.

### krCarSelectDisp2

476 bytes. Made by `0C1B4A40`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelDigit`, 376 `krBodyColorChips`, 396 `krCameraLookAt`, 412 `krSelDigit`, 416 `krSelCursor2`, 420 `krBodyColorChips`, 424 `krVertexEditHelper`, 428 `krVertexEditHelper`, 432 `krVertexEditHelper`, 436 `krPolygonEditHelper`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1, 448 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404, 440 to 444, 452 to 472.

Taken apart by `0C1B56E0`, which releases everything made with it.

### krEmblemListDisp

440 bytes. Made by `0C1B62A0`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 396 `krCameraLookAt`, 432 `krVertexEditHelper`, 436 `krVertexEditHelper`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1, 412 = 3, 416 = 0 (byte).

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404, 420 to 428.

Taken apart by `0C1B6780`, which releases everything made with it.

### krMakerSelectDisp

420 bytes. Made by `0C1B6C00`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelDigit`, 376 `krSelCursor2`, 396 `krCameraLookAt`, 412 `krSelDigit`, 416 `krSelCursor2`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404.

Taken apart by `0C1B7060`, which releases everything made with it.

### krMissionSelectDisp

444 bytes. Made by `0C1B7200`. Built on `krSelCmn`.

Inside: 12 `iSelView`, 28 `LN2Cell`, 44 `LN2Cell`, 48 `iSelView`, 372 `LN2Cell`, 388 `LN2Cell`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 364 `krSelDigit`, 376 `krSelCursor2`, 396 `krCameraLookAt`, 412 `krSelDigit`, 416 `krSelCursor2`, 432 `krVertexEditHelper`, 436 `krVertexEditHelper`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404, 420 to 428, 440.

Taken apart by `0C1B7B60`, which releases everything made with it.

### krModeSelectMain

108 bytes. Made by `0C1BC620`. Built on `iSelMain`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte), 52 = 'SEQN', 68 = 1, 72 = -1, 96 = 1 (byte), 104 = 0 (byte).

Zero: 44 to 48, 60 to 64.

Taken apart by `0C1BC780`.

### krPane

44 bytes. Made by `0C1BB920`.

Inside: 20 `LN2Cell`, 36 `LN2Cell`, 40 `LN2List`.

Starts with: 4 = 0 (byte), 16 = 'CELL', 32 = 'CELL'.

Taken apart by `0C1BBB80`.

### krPolygonEditHelper

24 bytes. Made by `0C1B83A0`.

Starts with: 4 = -1, 8 = -1, 12 = -1, 16 = -1.

Taken apart by `0C1B84E0`.

### krSelCmn

At least 412 bytes. Made by `0C1B8700`. Built on `LN2Cell`, `iSelCmn`.

Inside: 12 `iSelView`, 48 `iSelView`, 392 `LN2List`.

Made with it: 320 `ALightManager`, 324 `ASpotLight`, 328 `AParallelLight`, 332 `CCamMgr`, 396 `krCameraLookAt`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 348 = 'CELL', 368 = 'CELL', 384 = 'CELL', 400 = 1 (byte), 408 = 1.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 340 to 344, 404.

Taken apart by `0C1B8E40`, which releases everything made with it.

### krSelCursor2

60 bytes. Made by `0C1B9A60`. Built on `LN2Cell`, `krSelMisc`.

Starts with: 8 = 'CELL', 24 = -1.68, 44 = 0.5, 48 = 0.5, 56 = 1.0.

Zero: 0 to 4, 20, 28 to 40, 52.

Taken apart by `0C1BA0E0`.

### krSelDigit

36 bytes. Made by `0C1BA4E0`. Built on `LN2Cell`, `krSelMisc`.

Starts with: 8 = 'CELL', 20 = 5.2, 24 = -0.16.

Zero: 0 to 4, 28 to 32.

Taken apart by `0C1BAB20`.

### krSelMgr

272 bytes. Made by `0C1BAF80`.

Made with it: 268 `krCameraLookAt`.

Zero: 4 to 264.

Taken apart by `0C1BB3A0`, which releases everything made with it.

### krVertexEditHelper

16 bytes. Made by `0C1B7F80`.

Made with it: 8 a block of 32 bytes, 12 a block of 32 bytes.

Zero: 4.

Taken apart by `0C1B8120`, which releases everything made with it.

### KY_AuraEffect

At least 224 bytes. Made by `0C17AE00`, measured up to the point where it needs something real. Built on `LN2Cell`, `KY_Base`.

Made with it: 16 `AModel`, 164 a block of 224 bytes, 168 a block of 128 bytes, 172 a block of 128 bytes.

Starts with: 8 = 'CELL', 192 = 0.738, 196 = 2.155.

Zero: 0 to 4, 20 to 28, 160, 176, 184, 208 to 220.

### KY_Effect

At least 280 bytes. Made by `0C17E0E0`. Built on `LN2Cell`, `KY_Base`.

Made with it: 16 `AModel`, 24 a block of 2304 bytes, 28 a block of 1216 bytes, 32 a block of 3424 bytes, 40 a block of 224 bytes, 48 a block of 2592 bytes.

Starts with: 8 = 'CELL', 120 = `0C2F4BA8`, 124 = `0C059DD2`, 144 = `0DFEFF48`, 172 = `0CB534D8`, 180 = `0DFEFF48`.

Zero: 0 to 4, 36, 44, 52 to 56, 64 to 68, 128 to 140, 148 to 168, 176, 248 to 276.

### KY_EffectManager

At least 104 bytes. Made by `0C17D560`.

Made with it: 0 `LN2Cell`.

Taken apart by `0C17D5C0`, which releases everything made with it.

### KY_FireEffect

At least 52 bytes. Made by `0C17BCC0`. Built on `LN2Cell`, `KY_Base`.

Made with it: 16 `AModel`, 48 `ALightManager`.

Starts with: 8 = 'CELL', 32 = 0 (two bytes).

Zero: 0 to 4, 24 to 28, 36 to 44.

### KY_FlareEffect

At least 216 bytes. Made by `0C180520`. Built on `LN2Cell`, `KY_Base`.

Made with it: 16 `AModel`.

Starts with: 8 = 'CELL', 40 = `0CB534C4`, 44 = `0CB534C8`, 48 = `0C2F4BA8`, 52 = `0C059DD2`, 72 = `0DFEFF48`, 100 = `0CB534D8`, 168 = 844.0, 172 = 800.0, 176 = -582.0, 200 = -3.2, 204 = 4.1, 208 = -0.3, 212 = 0.0517767.

Zero: 0 to 4, 32 to 36, 56 to 68, 76 to 96, 192 to 196.

### KY_LightEffect21

At least 288 bytes. Made by `0C1A8AE0`. Built on `LN2Cell`, `KY_Base`.

Made with it: 16 `AModel`, 264 a block of 800 bytes, 268 a block of 800 bytes.

Starts with: 8 = 'CELL', 244 = -1, 248 = -1, 252 = -1, 256 = -1.

Zero: 0 to 4, 20 to 40, 272 to 284.

### LEvent

At least 16 bytes. Made by `0C021140`. Built on `LN2Cell`.

Starts with: 8 = 'EVNT'.

Zero: 0 to 4.

### LHeap

At least 16 bytes. Made by `0C020180`.

Zero: 0 to 8.

Taken apart by `0C0201C0`.

### LN2Base

32 bytes. Made by `0C0219A0`.

Taken apart by `0C0219C0`.

### LN2List

At least 36 bytes. Made by `0C0220A0`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL'.

Taken apart by `0C022300`.

### LRTexView

At least 324 bytes. Made by `0C022F60`. Built on `LView`.

Inside: 28 `LN2Cell`, 44 `LN2Cell`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2, 316 = 7.

Zero: 0 to 4, 52 to 180, 188, 208, 244, 256, 272, 284, 292, 300, 320.

Taken apart by `0C023120`.

### LSeqList

At least 44 bytes. Made by `0C023220`. Built on `LSeqNode`, `iSeqNode`.

Inside: 12 `LN2Cell`, 28 `LN2Cell`.

Starts with: 8 = 'CELL', 24 = 'CELL', 40 = 0 (byte).

Taken apart by `0C023360`.

### LView

At least 316 bytes. Made by `0C023E20`. Built on `LN2List`, `LN2Cell`.

Starts with: 8 = 'VIEW', 24 = 'CELL', 40 = 'CELL', 52 = -32, 60 = `0D000020`, 68 = `0D000020`, 84 = 00FEEFA0, 88 = `0D000000`, 92 = `0DFEEFE0`, 96 = `0D000000`, 100 = `0DFEEFE0`, 116 = -32, 124 = `0D000020`, 132 = `0D000020`, 148 = 00FEEFA0, 152 = `0D000000`, 156 = `0DFEEFE0`, 160 = `0D000000`, 164 = `0DFEEFE0`, 184 = 480.0, 192 = 640.0, 196 = 0.01, 200 = 10000.0, 204 = 8192, 212 = 80000000, 216 = 640.0, 220 = 480.0, 224 = 1.0, 228 = 1.0, 232 = 0.4142136, 236 = 1.333333, 240 = 0.75, 248 = -0.9238795, 252 = -0.3826834, 260 = 0.9238795, 264 = -0.3826834, 268 = 0.87537, 276 = -0.4834535, 280 = -0.87537, 288 = -0.4834535, 296 = 19, 304 = 14, 308 = 31, 312 = 2.

Zero: 0 to 4, 56, 64, 72 to 80, 104 to 112, 120, 128, 136 to 144, 168 to 180, 188, 208, 244, 256, 272, 284, 292, 300.

Taken apart by `0C0240A0`.

### mBuntaChallengeTest

128 bytes. Made by `0C1B1E60`. Built on `AVisit`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Made with it: 36 `AVisitSelect`, 48 `AVisitGameOver`, 68 `AVisitSelect`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte), 80 = 3, 92 = 1 (byte).

Zero: 0 to 4, 16 to 20, 88, 96.

Taken apart by `0C1B1FA0`, which releases everything made with it.

### mBuntaSelectCondition

At least 80 bytes. Made by `0C1B35C0`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76.

Taken apart by `0C1B2F60`.

### SelectCondition

At least 80 bytes. Made by `0C155FC0`, a copy nothing calls. Built on `ASysSeq`, `AVisitSub`.

Inside: 44 `LN2Cell`, 60 `LN2Cell`, 64 `LSeqList`.

Starts with: 8 = 'SEQN', 28 = 0 (byte), 40 = 'CELL', 56 = 'CELL', 72 = 0 (byte).

Zero: 0 to 4, 16 to 20, 76.

Taken apart by `0C154F20`.

### SmokeDisp

68 bytes. Made by `0C13F800`. Built on `CEvent`.

Starts with: 12 = 'CEVT'.

Zero: 4 to 8.

Taken apart by `0C13F940`, which was not measured to the end.

### SmokeEvt

224 bytes. Made by `0C13DA20`. Built on `CEvent`.

Inside: 48 `LN2Cell`, 64 `LN2Cell`, 68 `iList`, 196 `LN2Cell`, 212 `LN2Cell`, 216 `iList`.

Starts with: 12 = 'CEVT', 44 = 'CELL', 60 = 'CELL', 192 = 'CELL', 208 = 'CELL'.

Zero: 4 to 8.

Taken apart by `0C13DDA0`.

### TestUserSeq

32 bytes. Made by `0C176BA0`. Built on `LSeqNode`.

Starts with: 8 = 'SEQN'.

Zero: 0 to 4, 16 to 20.

### yEngineTest

448 bytes. Made by `0C1BC920`. Built on `ARaceResultCatchIF`, `LSeqNode`, `iSeqNode`.

Starts with: 8 = 'SEQN'.

Zero: 0 to 4, 16 to 20.

Taken apart by `0C1BCAE0`, which was not measured to the end.
