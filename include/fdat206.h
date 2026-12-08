#ifndef FDAT206_H
#define FDAT206_H

#include "common.h"
#include "psyq_gte.h"
#include "gte.h"
#include "ac1/fdat201.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */

/* a matched function whose retail jump table ends in a zero pad word is followed by JTBL_PAD() */
#ifndef JTBL_PAD
#define JTBL_PAD() __asm__(".section .rodata\n\t.word 0\n.section .text")
#endif

/* @types */
/* MOA's task object (0xF0 bytes, pools walked by func_80057470/func_800575B8): AC1's Obj8004DEB0 with 4 more
   bytes before 0x1C, so AC1's step pointers 0x70/0x74/0x78 are 0x74/0x78/0x7C here and the per-type data starts
   at 0x80. TASK_HEAD is the common part; each task kind types its own data after it. */
#define TASK_HEAD \
    u8 unk0; \
    u8 unk1; \
    u8 unk2; \
    u8 unk3; \
    u8 unk4; \
    u8 unk5; \
    u8 unk6; \
    u8 _pad7; \
    u16 unk8; \
    u16 unkA; \
    void *unkC; \
    u8 unk10; \
    u8 _pad11[0x3]; \
    s16 unk14; \
    s16 unk16; \
    u8 _pad18[0x4]; \
    void *unk1C; \
    void *unk20; \
    u8 unk24[0x20]; \
    u16 unk44; \
    u16 unk46; \
    u16 unk48; \
    u16 unk4A; \
    s32 unk4C; \
    s32 unk50; \
    s32 unk54; \
    s32 unk58; \
    s32 unk5C; \
    s32 unk60; \
    s32 unk64; \
    s32 unk68; \
    void *unk6C; \
    s32 unk70; \
    void (*unk74)(); \
    void (*unk78)(); \
    void (*unk7C)();

/* A task whose data word is another task (its parent or child). */
typedef struct Task206 {
    TASK_HEAD
    struct Task206 *unk80;
    u8 unk84[0x6C];
} Task206;

/* A task whose data word points at a byte record (a menu cursor, a list entry). */
typedef struct Task206B {
    TASK_HEAD
    u8 *unk80;
    s16 unk84;
    s16 unk86;
} Task206B;

/* A task whose data word points at a signed byte. */
typedef struct Task206S {
    TASK_HEAD
    s8 *unk80;
} Task206S;

/* A task whose data starts with bytes of its own. */
typedef struct Task206C {
    TASK_HEAD
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 unk83;
} Task206C;

/* The tasks func_8005C920 and func_8005CE34 step: a mode byte at 0xAE. */
typedef struct Obj8005C920 {
    TASK_HEAD
    u8 _pad80[0x2E];
    u8 unkAE;
} Obj8005C920;

/* A task whose two data words point at bytes. */
typedef struct Task206BB {
    TASK_HEAD
    u8 *unk80;
    u8 *unk84;
} Task206BB;

/* func_800552C0's task: a child task at 0xA4. */
typedef struct Obj80056528 {
    TASK_HEAD
    u8 _pad80[0x24];
    Task206 *unkA4;
} Obj80056528;

typedef struct Obj8007EEAC {
    TASK_HEAD
    u8 _pad80[0x34];
    u8 unkB4;
    u8 unkB5;
} Obj8007EEAC;

typedef struct Obj800ACED0 {
    TASK_HEAD
    u8 _pad80[0x17];
    u8 unk97;
} Obj800ACED0;

/* A task whose two data words point at signed bytes. */
typedef struct Task206SS {
    TASK_HEAD
    s8 *unk80;
    s8 *unk84;
} Task206SS;

typedef struct Obj800762FC {
    TASK_HEAD
    u8 _pad80[0x50];
    u8 unkD0;
} Obj800762FC;

/* A task that resumes at a step kept at 0x84 once func_80064348's task is gone (func_800C4FB0). */
typedef struct Obj800C4FB0 {
    TASK_HEAD
    u8 _pad80[0x4];
    void (*unk84)();
    u8 _pad88[0x2];
    u8 unk8A;
} Obj800C4FB0;

/* A state block at 0x801B1CB8, cleared by func_80058134. */
typedef struct Blk801B1CB8 {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 _pad12;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u8 unk20;
    u8 _pad21[0x3];
    s32 unk24;
    u8 unk28;
    u8 unk29;
} Blk801B1CB8;

/* A task whose data block at 0x80 is reached through a pointer to it (addiu rX, a0, 0x80). */
typedef struct Sub80091904 {
    u8 _pad0[0x8];
    u8 unk8;
    u8 _pad9[0x33];
    Task206 *unk3C;
    u8 _pad40[0xD];
    u8 unk4D;
    u8 _pad4E[0x2];
    u8 unk50;
    u8 unk51;
    u8 unk52;
    u8 unk53;
} Sub80091904;

typedef struct Obj80091904 {
    TASK_HEAD
    Sub80091904 unk80;
} Obj80091904;

typedef struct Sub80056364 {
    u8 _pad0[0x2C];
    Task206 *unk2C;
    u8 _pad30[0xC];
    s16 unk3C;
    s8 unk3E;
} Sub80056364;

typedef struct Obj80056364 {
    TASK_HEAD
    Sub80056364 unk80;
} Obj80056364;

/* A task holding a child task at 0x84. */
typedef struct Obj800AD1F4 {
    TASK_HEAD
    void *unk80;
    Task206 *unk84;
} Obj800AD1F4;

typedef struct Obj8005D280Sub {
    TASK_HEAD
    u8 unk80;
    u8 unk81;
    u8 _pad82[0x1E];
    u8 unkA0;
    u8 _padA1[0xF];
    u8 unkB0;
} Obj8005D280Sub;

/* A task that hands its parent (0x80) the step kept at 0x84 and ends (func_8005D280). */
typedef struct Obj8005D280 {
    TASK_HEAD
    Obj8005D280Sub *unk80;
    void (*unk84)();
} Obj8005D280;

/* A 0x60-byte slot record: a flag byte at 0, four words at 0x50. */
typedef struct Rec60 {
    u8 unk0;
    u8 _pad1[0x4F];
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
} Rec60;

/* The block at 0x8019F7A8 (an s8 array in the first C, D_8019F7A8_s is its struct view in c_syms):
   a flag at 0x2C, a pointer to its slot records at 0x7A0. */
typedef struct Sub8019F7A8 {
    s8 unk0;
    u8 _pad1[0x5B];
    Rec60 unk5C[1];
} Sub8019F7A8;

/* A row of four signed bytes (func_800942BC's range at 0x50 of 0x8019F7A8). */
typedef struct Row4S8 {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
} Row4S8;

typedef struct Blk8019F7A8 {
    u8 _pad0[0x2];
    s8 unk2;
    u8 _pad3[0x1];
    s8 unk4;
    u8 _pad5[0xF];
    u8 unk14[0x18];
    u8 unk2C;
    u8 _pad2D;
    s8 unk2E;
    u8 _pad2F[0x9];
    s8 unk38[0x18];
    Row4S8 unk50[0x18];
    u8 unkB0[0x10][0x20];
    u8 _pad2B0[0x100];
    s32 unk3B0[0x18];
    s32 unk410[0xE4];
    Sub8019F7A8 *unk7A0;
} Blk8019F7A8;

typedef struct Item801A4F98 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 _pad3[0x13];
    s16 unk16;
} Item801A4F98;

typedef struct Sub801A4F98 {
    s8 unk0;
    u8 _pad1;
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x38];
    Item801A4F98 *unk3C[18];
    Rec60 unk84[5];
    Rec60 unk264[5];
    u8 _pad444[0x3];
    u8 unk447[1][0x22];
} Sub801A4F98;

/* The two frame buffers at 0x801D1500, 0x14458 bytes each, DRAWENVs at 0xD4 (func_8007ED74) and 0x32C
   (func_800BF6A4). */
typedef struct Buf801D1500 {
    u8 _pad0[0xD4];
    DrawEnvPsx draw;
    u8 _pad130[0x32C - 0x130];
    DrawEnvPsx draw2;
    u8 _pad388[0x14458 - 0x388];
} Buf801D1500;

/* main's CD request (CdRq in include/main.h) and the system block's queue, as func_80058864 sees them. */
typedef struct CdRq206 {
    u8 kind;
    u8 state;
    u8 _pad2[0xE];
    u8 *dst;
    u8 _pad14[0x1C];
} CdRq206;

typedef struct Sys80043C70 {
    u8 _pad0[0x78];
    CdRq206 queue[16];
    CdRq206 *w;
    CdRq206 *r;
    u8 _pad380[0x10];
    s32 unk390;
    u8 _pad394[0x8];
    s32 unk39C;
} Sys80043C70;

/* A pair of signed bytes (func_800A2248's copy of 0x801A5028's pairs to 0x801A4FB8). */
typedef struct PairS8 {
    s8 unk0;
    s8 unk1;
} PairS8;

/* 0x801A4F98 as func_800A2248 sees it: pairs at 0x20 refreshed from the pairs read in at 0x90. */
typedef struct Pairs801A4F98 {
    u8 _pad0[0x20];
    PairS8 unk20[0x20];
    u8 _pad60[0x30];
    PairS8 unk90[0x20];
} Pairs801A4F98;

/* The block at 0x801A4F98 (an s8 array in the first C, D_801A4F98_s is its struct view in c_syms):
   flag bytes from 0, a count at 0x60, an order table at 0x70. */
typedef struct Blk801A4F98 {
    u8 unk0[0x60];
    s8 unk60;
    u8 _pad61[0x3];
    u8 unk64;
    u8 _pad65;
    s8 unk66;
    u8 _pad67[0x9];
    s8 unk70[0x20];
    u8 _pad90[0x40];
    u8 unkD0[0x40][0x20];
    Sub801A4F98 *unk8D0;
} Blk801A4F98;

typedef struct Blk801B0978 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} Blk801B0978;

typedef struct Sub800B0F94 {
    u8 unk0;
    u8 _pad1[0x3];
    u8 unk4;
    u8 unk5;
} Sub800B0F94;

typedef struct Obj800B0F94 {
    TASK_HEAD
    Sub800B0F94 unk80;
} Obj800B0F94;

typedef struct Obj80068038 {
    TASK_HEAD
    u8 _pad80[0x3C];
    u8 unkBC;
} Obj80068038;

typedef struct Obj8005A22C {
    TASK_HEAD
    u8 _pad80[0x30];
    s32 unkB0;
} Obj8005A22C;

typedef struct Sub800646E8 {
    u8 _pad0[0xE];
    s16 unkE;
} Sub800646E8;

typedef struct Obj800646E8 {
    TASK_HEAD
    Sub800646E8 unk80;
} Obj800646E8;

typedef struct Obj8007B3F4 {
    TASK_HEAD
    u8 _pad80[0xC];
    u32 *unk8C;
} Obj8007B3F4;

/* func_80076344's task data (AC1's Sub6A2C4, its halfword at 0x4C moved to 0x4E). */
typedef struct Sub80076344 {
    u8 _pad0[0x2C];
    u8 *unk2C;
    u8 _pad30[0x1E];
    u16 unk4E;
} Sub80076344;

typedef struct Obj80076344 {
    TASK_HEAD
    Sub80076344 unk80;
} Obj80076344;

/* A list's presence bits (func_80089E4C): AC1's BitRec with the pointer at 4. */
/* A 16-byte row whose first halfword is a limit (func_80089D90). */
typedef struct LimRow206 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 _pad6[0x6];
    s32 unkC;
} LimRow206;

typedef struct BitRec206 {
    u8 _pad0[0x4];
    u32 *bits;
    LimRow206 *unk8;
    u8 _padC[0x4];
} BitRec206;

/* func_80089E4C's task: AC1's Sub7C2F0 (the list at 0x14, the current entry at 0x2A) at 0x80. */
typedef struct Obj80089E4C {
    TASK_HEAD
    Sub7C2F0 unk80;
} Obj80089E4C;

/* The paint-slider tasks' step (func_8008D21C, func_8008D5BC): AC1's Sub7F9C4 (the part record, the channel) at 0x80. */
typedef struct Obj8008D21C {
    TASK_HEAD
    Sub7F9C4 unk80;
} Obj8008D21C;

/* The memory-card check task's data (func_8005D708): the card results by slot at 0x1C, the slot at 0x28. */
typedef struct Sub8005D708 {
    struct Obj8005D280Sub *unk0;
    s32 unk4;
    u8 _pad8[0x14];
    s32 unk1C[2];
    u8 _pad24[0x2];
    s8 unk26;
    u8 unk27;
    u8 unk28;
    u8 _pad29;
    u8 unk2A;
    u8 _pad2B;
    u8 unk2C;
    u8 unk2D;
} Sub8005D708;

typedef struct Obj8005D708 {
    TASK_HEAD
    Sub8005D708 unk80;
} Obj8005D708;

/* A 0x100-byte block copied whole (func_800808A0: D_80036FEC to D_8003EB20; AC1 copied 0xA0, BlkA0). */
typedef struct Blk100 {
    u8 b[0x100];
} Blk100;

/* The file system's queue (exe, 0x80043C70): read and write cursors at 0x378/0x37C. */
typedef struct Blk80043C70 {
    u8 _pad0[0x378];
    u8 *unk378;
    u8 *unk37C;
} Blk80043C70;

typedef struct Blk8B {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
} Blk8B;

/* func_800B5470's task: the slot byte at 0x85. */
typedef struct Obj800B5470 {
    TASK_HEAD
    u8 _pad80[0x5];
    u8 unk85;
} Obj800B5470;

/* The save-file list at 0x801FC838 (func_800CA4C8): nine entries, a record in D_80045970 and its index (0xFF free). */
typedef struct Ent801FC838 {
    u8 *unk0;
    u8 unk4;
} Ent801FC838;

/* func_800CA4C8's task: the mode byte at 0xB0. */
typedef struct Sub800CA4C8 {
    u8 _pad0[0x26];
    u8 unk26;
    u8 _pad27;
    u8 unk28;
    u8 _pad29[0x7];
    u8 unk30;
} Sub800CA4C8;

typedef struct Obj800CA4C8 {
    TASK_HEAD
    Sub800CA4C8 unk80;
} Obj800CA4C8;

typedef struct Blk80045958 {
    u8 _pad0[0x14];
    u8 unk14;
    u8 unk15;
    u8 _pad16[0x2];
    u8 unk18[9][0x8B4];
    u8 unk4E6C;
    u8 _pad4E6D[0xB];
} Blk80045958;

/* The save block's name ("Custom>" in full-width letters, func_800C566C): copied as a 2-aligned whole. */
typedef union Name206 {
    u8 s[14];
    u16 h;
} Name206;

/* A task whose data block starts with its parent task and the steps to hand it (func_800594F8). */
typedef struct Sub800594F8 {
    Task206 *unk0;
    void (*unk4)();
    void (*unk8)();
    void (*unkC)();
} Sub800594F8;

typedef struct Obj800594F8 {
    TASK_HEAD
    Sub800594F8 unk80;
} Obj800594F8;

typedef struct Blk2C {
    s32 w[11];
} Blk2C;

/* The view func_80054A1C sets up (D_800CB638 points at it). */
typedef struct Obj80054A1C {
    u8 _pad0[0x2C];
    s16 unk2C;
    s16 unk2E;
    u8 _pad30[0x4];
    s16 unk34;
    s16 unk36;
    u8 _pad38[0x4];
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    u8 _pad4E[0x2];
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x8];
    u8 unk60;
} Obj80054A1C;

typedef struct Obj800AF038 {
    TASK_HEAD
    u8 _pad80[0x15];
    u8 unk95;
} Obj800AF038;

/* A task whose data starts with a halfword counter. */
typedef struct Task206H {
    TASK_HEAD
    s16 unk80;
} Task206H;

typedef struct Obj80090DB4 {
    TASK_HEAD
    u8 _pad80[0x1E];
    u8 unk9E;
    u8 unk9F;
} Obj80090DB4;

typedef struct Obj8007EFCC {
    TASK_HEAD
    u8 _pad80[0x4];
    u8 unk84;
} Obj8007EFCC;

/* func_800B8298's pad task: the page task at 0x80, the step to hand back at 0x84, the kind byte at 0x88. */
typedef struct Obj800B83C8 {
    TASK_HEAD
    struct Obj800B7290 *unk80;
    void (*unk84)();
    u8 unk88;
    u8 unk89;
} Obj800B83C8;

/* A task carrying a pointer and a callback (func_80092B44). */
typedef struct Obj80092B44 {
    TASK_HEAD
    void *unk80;
    void (*unk84)();
} Obj80092B44;

/* The window task func_80063B54 creates: a flag at 0x8E. */
typedef struct Obj80063B54 {
    TASK_HEAD
    u8 _pad80[0xE];
    s16 unk8E;
} Obj80063B54;

typedef struct Obj800B79BC {
    TASK_HEAD
    Task206 *unk80;
    void (*unk84)();
    u8 _pad88[0x2A];
    u8 unkB2;
} Obj800B79BC;

typedef struct Obj800AB04C {
    TASK_HEAD
    s32 unk80;
    s32 unk84;
    s16 unk88;
    s16 unk8A;
    u8 _pad8C[0x4];
    Task206 *unk90;
    u8 _pad94[0xF];
    u8 unkA3;
} Obj800AB04C;

/* func_800AB0C8's link wait (AC1 func_800A310C's Sub800A310C, MOA's block at 0x80): the two prompts, a frame count,
   the blink count, the blinking label, the two choices and the cursor, and the mode byte at 0x23. */
typedef struct Sub800AB0C8 {
    Obj8004DEB0 *unk0;
    Obj8004DEB0 *unk4;
    s16 unk8;
    s16 unkA;
    u8 _padC[0x4];
    Obj8004DEB0 *unk10;
    Obj80056EF4 *unk14;
    Obj80056EF4 *unk18;
    Obj80056EF4 *unk1C;
    u8 _pad20[0x3];
    u8 unk23;
} Sub800AB0C8;
typedef struct Obj800AB0C8 {
    TASK_HEAD
    Sub800AB0C8 unk80;
} Obj800AB0C8;
/* func_800AB2FC's yes/no cursor (AC1 func_800A3334's Sub800A3334, MOA's block at 0x80): the cursor task (its y at 0x50)
   and the two choices' labels; a byte at 0x22 func_800AB500 clears. */
typedef struct Sub800AB2FC {
    u8 _pad0[0x14];
    Task206 *unk14;
    Obj80056EF4 *unk18;
    Obj80056EF4 *unk1C;
    u8 _pad20[0x2];
    u8 unk22;
} Sub800AB2FC;
typedef struct Obj800AB2FC {
    TASK_HEAD
    Sub800AB2FC unk80;
} Obj800AB2FC;
/* func_8009A738's buy-list task (AC1 ObjE260): its two arrow tasks at 0x80 and 0x84. */
typedef struct Obj8009A738 {
    TASK_HEAD
    Task206 *unk80;
    Task206 *unk84;
} Obj8009A738;
/* func_800AF590's link handshake task: the waiting flag at 0x96. */
typedef struct Obj800AF590 {
    TASK_HEAD
    u8 _pad80[0x16];
    u8 unk96;
} Obj800AF590;
/* func_800ADEB0's task: two child tasks at 0x88/0x8C and a saved byte at 0x94, read through its block at 0x80. */
typedef struct Sub800ADEB0 {
    u8 _pad0[0x8];
    Task206 *unk8;
    Task206 *unkC;
    u8 _pad10[0x4];
    u8 unk14;
    u8 unk15;
    u8 _pad16;
    s8 unk17;
    u8 unk18;
} Sub800ADEB0;
typedef struct Obj800ADEB0 {
    TASK_HEAD
    Sub800ADEB0 unk80;
} Obj800ADEB0;
/* func_800ABEEC's caption fader: two captions and their two old copies (sprites with colour bytes at 0x18), a frame
   count, the caption fading in (0x14) and out (0x18), and the caption count. */
typedef struct Spr800ABEEC {
    u8 unk0;
    u8 unk1;
    u8 _pad2[0x8];
    s16 unkA;
    u8 _padC[0xC];
    u8 unk18;
    u8 unk19;
    u8 unk1A;
} Spr800ABEEC;
typedef struct Sub800ABEEC {
    Spr800ABEEC *unk0[4];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} Sub800ABEEC;
typedef struct Obj800ABEEC {
    TASK_HEAD
    Sub800ABEEC unk80;
} Obj800ABEEC;
/* func_80093808's garage menu labels at 0x8C-0xB0 of its task and the top row at 0xB4. */
typedef struct Sub80093808 {
    u8 _pad0[0xC];
    Obj80056EF4 *unkC;
    Obj80056EF4 *unk10;
    Obj80056EF4 *unk14;
    Obj80056EF4 *unk18;
    Obj80056EF4 *unk1C;
    Obj80056EF4 *unk20;
    Obj80056EF4 *unk24;
    Obj80056EF4 *unk28;
    Task206 *unk2C;
    Task206 *unk30;
    u8 unk34;
} Sub80093808;
typedef struct Obj80093808 {
    TASK_HEAD
    Sub80093808 unk80;
} Obj80093808;
/* func_800ABEEC's captions: 12-byte records whose halfword at 6 is the width. */
typedef struct Rec800ABEEC {
    u8 _pad0[0x6];
    u16 unk6;
    u8 _pad8[0x4];
} Rec800ABEEC;
/* func_800AB92C's credits captions (func_800ABEEC's twin): two background sprites at 0x88, the captions and their old
   copies at 0x90, a frame count, the caption fading in and out, the caption count and the background's fade mode. */
typedef struct Sub800AB92C {
    u8 _pad0[0x8];
    Spr800ABEEC *unk8[2];
    Spr800ABEEC *unk10[4];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} Sub800AB92C;
typedef struct Obj800AB92C {
    TASK_HEAD
    Sub800AB92C unk80;
} Obj800AB92C;

/* A task waiting for its eight children (0x84) while the one at 0xA4 sits in func_800571C8. */
typedef struct Obj8005623C {
    TASK_HEAD
    u8 _pad80[0x4];
    Task206 *unk84[8];
    Task206 *unkA4;
    Task206 *unkA8;
    Task206 *unkAC;
    Task206 *unkB0;
    Task206 *unkB4;
    u8 _padB8[0x6];
    s8 unkBE;
} Obj8005623C;

typedef struct Obj800ACF10 {
    TASK_HEAD
    u8 _pad80[0x4];
    Obj80056EF4 *unk84;
} Obj800ACF10;

typedef struct Obj8008E680 {
    TASK_HEAD
    u8 _pad80[0x11];
    u8 unk91;
} Obj8008E680;

/* func_8008DFA4's list task (func_8008E680's) through its data block: the caller at 0x80, the two arrows at
   0x88/0x8C, the cursor at 0x90 and the first row shown at 0x91. */
typedef struct Sub8008DFA4 {
    Task206 *unk0;
    void *unk4;
    Task206 *unk8;
    Task206 *unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
} Sub8008DFA4;

typedef struct Obj8008DFA4 {
    TASK_HEAD
    Sub8008DFA4 unk80;
} Obj8008DFA4;

/* func_800919F8's list task (AC1's Sub84474 rearranged): marks at 0x8C, labels at 0xA4, the first slot shown at
   0xCD. */
typedef struct Sub800919F8 {
    u8 _pad0[0xC];
    Obj80056EF4 *unkC[6];
    Obj80056EF4 *unk24[5];
    u8 _pad38[0x15];
    u8 unk4D;
} Sub800919F8;

typedef struct Obj800919F8 {
    TASK_HEAD
    Sub800919F8 unk80;
} Obj800919F8;

/* func_80091B78's data block: two rows of child tasks. */
typedef struct Obj80091B78 {
    u8 _pad0[0xC];
    Task206 *a[6];
    Task206 *b[5];
} Obj80091B78;

typedef struct Obj8007C1F4 {
    TASK_HEAD
    u8 _pad80[0x1C];
    Task206 *unk9C;
} Obj8007C1F4;

typedef struct Obj8007BAD4 {
    TASK_HEAD
    s16 unk80;
    s16 unk82;
    void *unk84;
} Obj8007BAD4;

typedef struct Obj8007B8BC {
    TASK_HEAD
    u8 _pad80[0x2];
    s16 unk82;
    s16 unk84;
    u8 _pad86[0x2];
    void *unk88;
} Obj8007B8BC;

typedef struct Blk64 {
    u8 b[0x64];
} Blk64;

/* A dialog task (func_80065EA8): its parent, a callback and text, and a line count at 0x9E. */
typedef struct Obj80065EA8 {
    TASK_HEAD
    Task206 *unk80;
    u8 _pad84[0x8];
    void (*unk8C)();
    u8 *unk90;
    u8 *unk94;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Obj80065EA8;

/* The save/load list task's data block (func_8005B7C0): a cursor at 0x26, 'S'ave or load at 0x29. */
typedef struct Sub8005B7C0 {
    u8 _pad0[0x26];
    s8 unk26[3];
    u8 unk29;
    u8 _pad2A[0x1];
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
} Sub8005B7C0;

typedef struct Obj8005B7C0 {
    TASK_HEAD
    Sub8005B7C0 unk80;
} Obj8005B7C0;

typedef struct Obj800AE800 {
    TASK_HEAD
    u8 _pad80[0x18];
    u8 unk98;
} Obj800AE800;

typedef struct Obj800B7ABC {
    TASK_HEAD
    u8 _pad80[0x31];
    u8 unkB1;
} Obj800B7ABC;

/* The parts tables (one per category, records of 0x2C-0x60 bytes); func_8009B488 reads the word at 0x24. */
typedef struct Part2C {
    u8 _pad0[0x24];
    s32 unk24;
    u8 _pad28[0x4];
} Part2C;
typedef struct Part30 {
    u8 _pad0[0x24];
    s32 unk24;
    u8 _pad28[0x8];
} Part30;
typedef struct Part34 {
    u8 _pad0[0x24];
    s32 unk24;
    u8 _pad28[0xC];
} Part34;
typedef struct Part38 {
    u8 _pad0[0x24];
    s32 unk24;
    u8 _pad28[0x10];
} Part38;
typedef struct Part3C {
    u8 _pad0[0x24];
    s32 unk24;
    u8 _pad28[0x14];
} Part3C;
typedef struct Part48 {
    u8 _pad0[0x24];
    s32 unk24;
    u8 _pad28[0x20];
} Part48;
typedef struct Part60 {
    u8 _pad0[0x24];
    s32 unk24;
    u8 _pad28[0x38];
} Part60;

/* func_8009AB48's task: two child sprites. */
typedef struct Obj8009AB48 {
    TASK_HEAD
    u8 _pad80[0x10];
    Task206 *unk90;
    Task206 *unk94;
} Obj8009AB48;

typedef struct Obj800AC93C {
    TASK_HEAD
    u8 _pad80[0x20];
    u8 unkA0;
} Obj800AC93C;

/* func_800653F4's dialog task: a flag, two byte pointers and a kind. */
typedef struct Obj800653F4 {
    TASK_HEAD
    u8 _pad80[0xC];
    s16 unk8C;
    u8 _pad8E[0x2];
    u8 *unk90;
    u8 *unk94;
    s16 unk98;
} Obj800653F4;

/* func_80065858's dialog task (func_800B5EF0 too): func_800653F4's with a word and one more byte. */
typedef struct Obj80065858 {
    TASK_HEAD
    u8 _pad80[0xC];
    s16 unk8C;
    u8 _pad8E[0x2];
    s32 unk90;
    u8 *unk94;
    s16 unk98;
    u8 _pad9A[0x1];
    u8 unk9B;
} Obj80065858;

/* The shop-list steps func_8005D2D0 and func_8005C4A8: a mode byte at 0xA7 and a flag at 0xAB. */
typedef struct Obj8005D2D0 {
    TASK_HEAD
    u8 _pad80[0x27];
    u8 unkA7;
    u8 _padA8[0x3];
    u8 unkAB;
} Obj8005D2D0;

/* func_80066834's dialog task: parent, resume step, text, kind, window placement. */
typedef struct Obj80066834 {
    TASK_HEAD
    Task206 *unk80;
    void (*unk84)();
    s16 unk88;
    u8 _pad8A[0x2];
    u8 *unk8C;
    s16 unk90;
    u8 _pad92[0x6];
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s32 unkA0;
} Obj80066834;

/* func_800751AC's task (the emblem editor's menu step): two bytes and a cursor block at 0x94. */
typedef struct Obj800751AC {
    TASK_HEAD
    u8 _pad80[0x10];
    u8 unk90;
    u8 unk91;
    u8 _pad92[0x2];
    u8 unk94[1];
} Obj800751AC;

/* The data block of func_80091610's list task (func_80091904/func_80091B78/func_80091C7C read parts of it):
   parent, resume step, two rows of five tasks, two arrow sprites, state bytes. */
typedef struct Sub80091610 {
    Task206 *unk0;
    void (*unk4)();
    u8 unk8;
    u8 _pad9[0x3];
    Obj80056EF4 *unkC[6];
    Task206 *unk24[5];
    u8 _pad38[0x8];
    Obj80056EF4 *unk40;
    Obj80056EF4 *unk44;
    u8 _pad48[0x4];
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
    u8 unk4F;
    u8 unk50;
    u8 unk51;
} Sub80091610;

typedef struct Obj80091610 {
    TASK_HEAD
    Sub80091610 unk80;
} Obj80091610;

/* func_80088678's data block (a parts-shop entry being set up). */
typedef struct Sub80088678 {
    u8 _pad0[0x14];
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u8 unk1A;
    u8 _pad1B[0xA];
    u8 unk25;
    u8 _pad26[0x4];
    u16 unk2A;
    u16 unk2C;
    u8 _pad2E[0x1];
    u8 unk2F;
    s16 unk30;
} Sub80088678;

typedef struct Obj80088678 {
    TASK_HEAD
    Sub80088678 unk80;
} Obj80088678;

/* The emblem editor's task: the image being edited at 0x8C (func_80079FE8 scrolls it). */
typedef struct Obj80079FE8 {
    TASK_HEAD
    u8 _pad80[0xC];
    u8 *unk8C;
} Obj80079FE8;

/* A request block at 0x801FBEC0 that func_800B6550 turns into a task (kind at 3, step at 0xC). */
typedef struct Blk801FBEC0 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 _pad7;
    void *unk8;
    void (*unkC)();
} Blk801FBEC0;

typedef struct Sub8007FCCC {
    u8 _pad0[0x68];
    u8 unk68;
    u8 unk69;
} Sub8007FCCC;

typedef struct Obj8007FCCC {
    TASK_HEAD
    Sub8007FCCC unk80;
} Obj8007FCCC;

typedef struct Sub80077204 {
    Task206 *unk0;
    void (*unk4)();
    u8 _pad8[0x4];
    u32 *unkC;
} Sub80077204;

typedef struct Obj80077204 {
    TASK_HEAD
    Sub80077204 unk80;
} Obj80077204;

typedef struct Obj800B7874 {
    TASK_HEAD
    u8 _pad80[0x30];
    u8 unkB0;
    u8 _padB1[0x2];
    u8 unkB3;
} Obj800B7874;

typedef struct Obj800AC7BC {
    TASK_HEAD
    u8 _pad80[0x23];
    u8 unkA3;
} Obj800AC7BC;

/* The task func_800CA93C runs: three child sprites (0x80, 0x84, 0x90) whose palettes func_800CAAA0 sets. */
typedef struct Sub800CAAA0 {
    Task206 *unk0;
    Task206 *unk4;
    u8 _pad8[0x8];
    Task206 *unk10;
} Sub800CAAA0;

typedef struct Obj800CAAA0 {
    TASK_HEAD
    Sub800CAAA0 unk80;
} Obj800CAAA0;

typedef struct Sub80079B70 {
    u8 _pad0[0x2];
    u16 unk2;
    s16 unk4;
} Sub80079B70;

typedef struct Obj80079B70C {
    TASK_HEAD
    Sub80079B70 unk80;
} Obj80079B70C;

typedef struct Obj80079B70 {
    TASK_HEAD
    u8 _pad80[0x1C];
    Obj80079B70C *unk9C;
} Obj80079B70;

typedef struct Obj8007BB70C {
    TASK_HEAD
    u8 _pad80[0x8];
    u8 unk88;
} Obj8007BB70C;

typedef struct Sub8007BB70 {
    s16 unk0;
    s16 unk2;
    Obj8007BB70C *unk4;
} Sub8007BB70;

typedef struct Obj8007BB70 {
    TASK_HEAD
    Sub8007BB70 unk80;
} Obj8007BB70;

typedef struct Sub8008F414 {
    u8 _pad0[0x1E];
    u8 unk1E;
    u8 unk1F;
} Sub8008F414;

typedef struct Obj8008F414 {
    TASK_HEAD
    Sub8008F414 unk80;
} Obj8008F414;

typedef struct Sub80076AC0 {
    u8 _pad0[0x4A];
    u8 unk4A;
    u8 _pad4B[0x3];
    u16 unk4E;
} Sub80076AC0;

typedef struct Obj80076AC0 {
    TASK_HEAD
    Sub80076AC0 unk80;
} Obj80076AC0;

/* func_8008A9F4's task: its parent, an argument and a byte copied from D_8003EA73. */
typedef struct Obj8008A9F4 {
    TASK_HEAD
    Task206 *unk80;
    s32 unk84;
    u8 _pad88[0x24];
    u8 unkAC;
} Obj8008A9F4;

/* The same task through its data block (func_8008AC78): the parent at 0x80, its step at 0x84, the row at 0xAC. */
typedef struct Sub8008AC78 {
    Task206 *unk0;
    void (*unk4)();
    u8 _pad8[0x24];
    s8 unk2C;
} Sub8008AC78;

typedef struct Obj8008AC78 {
    TASK_HEAD
    Sub8008AC78 unk80;
} Obj8008AC78;

typedef struct Obj800B5DF0 {
    TASK_HEAD
    u8 *unk80;
    s16 unk84;
    s16 unk86;
    s16 unk88;
} Obj800B5DF0;

typedef struct Obj800B4FF0 {
    TASK_HEAD
    u8 _pad80[0x7];
    u8 unk87;
} Obj800B4FF0;

/* The parts-category list task (func_8008B110): its parent, a value from the caller, a flag at 0xAC. */
typedef struct Obj8008B110 {
    TASK_HEAD
    Task206 *unk80;
    s32 unk84;
    u8 _pad88[0x24];
    u8 unkAC;
} Obj8008B110;

typedef struct Obj8005696C {
    TASK_HEAD
    u8 _pad80[0x2];
    u8 unk82;
} Obj8005696C;

typedef struct Sub800657F8 {
    u8 _pad0[0x14];
    u8 *unk14;
    u8 _pad18[0x2];
    u8 unk1A;
} Sub800657F8;

typedef struct Obj800657F8 {
    TASK_HEAD
    Sub800657F8 unk80;
} Obj800657F8;

typedef struct Sub80091C7C {
    u8 _pad0[0x8];
    u8 unk8;
    u8 _pad9[0x33];
    s32 unk3C;
} Sub80091C7C;

typedef struct Obj80091C7C {
    TASK_HEAD
    Sub80091C7C unk80;
} Obj80091C7C;

typedef struct Obj8005D464 {
    TASK_HEAD
    u8 _pad80[0x27];
    u8 unkA7;
    u8 unkA8;
} Obj8005D464;

typedef struct Obj800B7228 {
    TASK_HEAD
    u8 _pad80[0x30];
    u8 unkB0;
    u8 _padB1[0x2];
    u8 unkB3;
} Obj800B7228;

/* func_80065EA8's dialog task seen through its data block (func_80065F7C): the window sprite at 0x84. */
typedef struct Sub80065F7C {
    Task206 *unk0;
    Obj80056EF4 *unk4;
    Obj80056EF4 *unk8;
    void (*unkC)();
    u8 *unk10;
    u8 *unk14;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Sub80065F7C;

typedef struct Obj80065F7C {
    TASK_HEAD
    Sub80065F7C unk80;
} Obj80065F7C;

/* func_80066834's dialog task seen through its data block (func_80066980): the window sprite at 0x94. */
typedef struct Sub80066980 {
    Task206 *unk0;
    void (*unk4)();
    s16 unk8;
    u8 _padA[0x2];
    u8 *unkC;
    s16 unk10;
    u8 _pad12[0x2];
    Obj80056EF4 *unk14;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s32 unk20;
} Sub80066980;

typedef struct Obj80066980 {
    TASK_HEAD
    Sub80066980 unk80;
} Obj80066980;

/* func_800685F8's task: two loaded files at 0xB4/0xB8, a flag word at 0x90. */
typedef struct Sub800685F8 {
    u8 _pad0[0x10];
    s32 unk10;
    u8 _pad14[0x8];
    Task206 *unk1C;
    Task206 *unk20;
    u8 _pad24[0x4];
    s32 unk28;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
    u32 *unk34;
    u32 *unk38;
    u8 unk3C;
} Sub800685F8;

typedef struct Obj800685F8 {
    TASK_HEAD
    Sub800685F8 unk80;
} Obj800685F8;

/* func_800C4C60's waiting task: its caller, the step to resume and two bytes. */
typedef struct Sub800C4C60 {
    Task206 *unk0;
    void (*unk4)();
    u8 unk8;
    u8 unk9;
    u8 unkA;
} Sub800C4C60;

typedef struct Obj800C4C60 {
    TASK_HEAD
    Sub800C4C60 unk80;
} Obj800C4C60;

/* func_80082AE4's fade task: a byte to clear at the end and a frame counter. */
typedef struct Obj80082B6C {
    TASK_HEAD
    u8 *unk80;
    u8 *unk84;
} Obj80082B6C;

/* func_8009CE00's task: halfwords at 0xC/0xE where other tasks keep a pointer. */
typedef struct Obj8009CE00 {
    u8 _pad0[0x4];
    u8 unk4;
    u8 _pad5[0x5];
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    u8 _pad18[0x2C];
    u16 unk44;
    u16 unk46;
    u16 unk48;
    u8 _pad4A[0x2A];
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 unk83;
    u16 unk84;
    u16 unk86;
} Obj8009CE00;

/* func_8008D918's sprite task: halfwords at 0xC/0xE, a position at 0x4C/0x50/0x54 and words at 0x5C-0x64. */
typedef struct Obj8008D918 {
    u8 _pad0[0x4];
    u8 unk4;
    u8 _pad5[0x5];
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    u8 _pad18[0x2C];
    u16 unk44;
    u16 unk46;
    u16 unk48;
    u8 _pad4A[0x2];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x4];
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    u8 _pad68[0xC];
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
} Obj8008D918;

/* func_800AF888's task: a flag at 0x96 (load the settings read back from the card when clear). */
typedef struct Obj800AF888 {
    TASK_HEAD
    u8 _pad80[0x16];
    u8 unk96;
} Obj800AF888;

/* The records at 0x800CE220 (0x20 bytes): three triples of halfwords. */
typedef struct Rec800CE220 {
    s16 v[3][3];
    u8 _pad12[0xE];
} Rec800CE220;

/* The sound-bank block at 0x801D0B00 (D_801D0B00_s in c_syms): MOA has a fifth load flag at 0x24. */
typedef struct Snd206 {
    s16 vab[2];
    s16 seq[2];
    u32 *head[2];
    u32 *body[2];
    u32 *seqdata[2];
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24;
} Snd206;

/* func_800C9BE4's task: a mode byte at 0xA9. */
typedef struct Obj800C9BE4 {
    TASK_HEAD
    u8 _pad80[0x29];
    u8 unkA9;
} Obj800C9BE4;

/* func_80086260's task: the task it waits on at 0xA0, two halfwords at 0xAA/0xAC. */
typedef struct Sub80086260 {
    u8 _pad0[0x20];
    Task206 *unk20;
    u8 _pad24[0x6];
    u16 unk2A;
    u16 unk2C;
} Sub80086260;

typedef struct Obj80086260 {
    TASK_HEAD
    Sub80086260 unk80;
} Obj80086260;

/* func_800BB6B4's list task: a row of flag bytes at 0xA4, the list top at 0xAE and cursor at 0xAF. */
typedef struct Sub800BB6B4 {
    Task206 *unk0;
    Task206 *unk4;
    u8 _pad8[0xC];
    Task206 *unk14[4];
    u8 unk24[0xA];
    u8 unk2E;
    u8 unk2F;
} Sub800BB6B4;

typedef struct Obj800BB6B4 {
    TASK_HEAD
    Sub800BB6B4 unk80;
} Obj800BB6B4;

/* func_800BDF74's task: the rank's word at 0xDC (its high byte read alone), two counts at 0xE8/0xE9. */
typedef struct Sub800BDF74 {
    u8 _pad0[0x5C];
    union {
        u16 h;
        u8 b[2];
    } unk5C;
    u8 _pad5E[0xA];
    u8 unk68;
    u8 unk69;
} Sub800BDF74;

typedef struct Obj800BDF74 {
    TASK_HEAD
    Sub800BDF74 unk80;
} Obj800BDF74;

/* func_800BF6A4's task: the two arrow sprites at 0xA4/0xA8, a copy of D_8003EA78 at 0xEA. */
typedef struct Sub800BF6A4 {
    u8 _pad0[0x24];
    Task206 *unk24;
    Task206 *unk28;
    u8 _pad2C[0x3E];
    u8 unk6A;
} Sub800BF6A4;

typedef struct Obj800BF6A4 {
    TASK_HEAD
    Sub800BF6A4 unk80;
} Obj800BF6A4;

/* func_800AB7B8's task through its data block: its caller and step, two sprites at 0x88/0x8C, words to 0xB0. */
typedef struct Sub800AB7B8 {
    Task206 *unk0;
    void (*unk4)();
    Obj80056EF4 *unk8;
    Obj80056EF4 *unkC;
    u8 _pad10[0x10];
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
} Sub800AB7B8;

typedef struct Obj800AB7B8 {
    TASK_HEAD
    Sub800AB7B8 unk80;
} Obj800AB7B8;

/* The arena block at 0x8004B5A0 (func_800BA854): three rows of nine halfwords, 0xA7 flags at 0x36, nine bytes
   at 0xDD. */
typedef struct Blk8004B5A0 {
    s16 unk0[9];
    s16 unk12[9];
    s16 unk24[9];
    u8 unk36[0xA7];
    u8 unkDD[9];
    u8 unkE6;
} Blk8004B5A0;

/* func_80089D90's task: its offset at 0x80, a part kind at 0x84, the child at 0x88 and a row at 0x8C; the
   child's block keeps two halfwords at 0x26/0x28. */
typedef struct Sub80089D90C {
    u8 _pad0[0x26];
    s16 unk26;
    s16 unk28;
} Sub80089D90C;

typedef struct Obj80089D90C {
    TASK_HEAD
    Sub80089D90C unk80;
} Obj80089D90C;

typedef struct Sub80089D90 {
    s16 unk0;
    u8 _pad2[0x2];
    u16 unk4;
    u8 _pad6[0x2];
    Obj80089D90C *unk8;
    u16 unkC;
} Sub80089D90;

typedef struct Obj80089D90 {
    TASK_HEAD
    Sub80089D90 unk80;
} Obj80089D90;

/* func_80089CB4's sliding sprite: its speed at 0x82. */
typedef struct Sub80089CB4 {
    s16 unk0;
    s16 unk2;
} Sub80089CB4;

typedef struct Obj80089CB4 {
    TASK_HEAD
    Sub80089CB4 unk80;
} Obj80089CB4;

/* A sprite seen for its flag and colour bytes (func_800AC19C's fade). */
typedef struct SprRgb {
    u8 unk0;
    u8 unk1;
    u8 _pad2[0x16];
    u8 unk18;
    u8 unk19;
    u8 unk1A;
} SprRgb;

/* func_800AC19C's task: four sprites at 0x80 and a frame counter at 0x90. */
typedef struct Sub800AC19C {
    SprRgb *unk0[4];
    s32 unk10;
} Sub800AC19C;

typedef struct Obj800AC19C {
    TASK_HEAD
    Sub800AC19C unk80;
} Obj800AC19C;

void func_800AC254(Task206 *arg0);

/* func_800BC420's task: a table of 8-byte rows (a money amount first) at 0xB8. */
typedef struct Row8 {
    s32 unk0;
    s32 unk4;
} Row8;

typedef struct Obj800BC420 {
    TASK_HEAD
    u8 _pad80[0x38];
    Row8 *unkB8;
} Obj800BC420;

/* The shop task as func_800BC514 sees it: its rows at 0xB8 (a halfword at 4), the shop kind at 0xDD, the row
   chosen at 0xEC. */
typedef struct Row8H {
    s32 unk0;
    u16 unk4;
    u16 _pad6;
} Row8H;

typedef struct Sub800BC514 {
    u8 _pad0[0x38];
    Row8H *unk38;
    u8 _pad3C[0x21];
    u8 unk5D;
    u8 _pad5E[0xE];
    s16 unk6C;
} Sub800BC514;

typedef struct Obj800BC514 {
    TASK_HEAD
    Sub800BC514 unk80;
} Obj800BC514;

/* func_800BC690's task: the shop row at 0xEC. */
typedef struct Obj800BC690 {
    TASK_HEAD
    u8 _pad80[0x6C];
    s16 unkEC;
} Obj800BC690;

/* The task func_800BB93C makes: the list top and cursor it came from at 0xE3/0xE2. */
typedef struct Obj800BB93C {
    TASK_HEAD
    u8 _pad80[0x5D];
    u8 unkDD;
    u8 _padDE;
    u8 unkDF;
    u8 _padE0[0x2];
    u8 unkE2;
    u8 unkE3;
    u8 _padE4[0x2];
    u8 unkE6;
} Obj800BB93C;

/* The shop task (Obj800BB93C) as func_800BC9F0 closes it: child tasks at 0x80-0x90 and 0xAC-0xB4, three buffers at
   0xB8-0xC0. */
typedef struct Sub800BC9F0 {
    Task206 *unk0;
    Task206 *unk4;
    Task206 *unk8;
    Task206 *unkC;
    Task206 *unk10;
    u8 _pad14[0x18];
    Task206 *unk2C;
    Task206 *unk30;
    Task206 *unk34;
    u32 *unk38;
    u32 *unk3C;
    u32 *unk40;
} Sub800BC9F0;

typedef struct Obj800BC9F0 {
    TASK_HEAD
    Sub800BC9F0 unk80;
} Obj800BC9F0;

/* func_800B9CB0's task: the task to resume at 0x84 with its step at 0x88 and two bytes. */
typedef struct Sub800B9CB0 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    Obj800B7228 *unk4;
    void (*unk8)();
} Sub800B9CB0;

typedef struct Obj800B9CB0 {
    TASK_HEAD
    Sub800B9CB0 unk80;
} Obj800B9CB0;

typedef struct Rec0C {
    u8 _pad0[0x8];
    u8 unk8;
    u8 _pad9[0x3];
} Rec0C;

/* func_800C028C's task: a record table at 0xC4, a word at 0xC8, the list top and cursor at 0xE8/0xE9. */
typedef struct Sub800C028C {
    u8 _pad0[0x44];
    Rec0C *unk44;
    s32 unk48;
    u8 *unk4C;
    u8 _pad50[0xD];
    u8 unk5D;
    u8 _pad5E[0x3];
    u8 unk61;
    u8 _pad62[0x6];
    u8 unk68;
    u8 unk69;
} Sub800C028C;

typedef struct Obj800C028C {
    TASK_HEAD
    Sub800C028C unk80;
} Obj800C028C;

/* func_800BAC54's task: two arrow sprites at 0x80/0x84. */
typedef struct Sub800BAC54 {
    Task206 *unk0;
    Task206 *unk4;
} Sub800BAC54;

typedef struct Obj800BAC54 {
    TASK_HEAD
    Sub800BAC54 unk80;
} Obj800BAC54;

/* func_800B7290's task: two arrow sprites at 0x8C/0x90, a row of seven sprites at 0x94, a page byte at 0xB3. */
typedef struct Sub800B7290 {
    u8 _pad0[0xC];
    Task206 *unkC;
    Task206 *unk10;
    Task206 *unk14[7];
    u8 unk30;
    u8 _pad31[0x2];
    u8 unk33;
} Sub800B7290;

typedef struct Obj800B7290 {
    TASK_HEAD
    Sub800B7290 unk80;
} Obj800B7290;

/* func_8008FD74's task: the task to resume at 0x80 and its step at 0x84. */
typedef struct Sub8008FD74 {
    Obj8007EEAC *unk0;
    void (*unk4)();
} Sub8008FD74;

typedef struct Obj8008FD74 {
    TASK_HEAD
    Sub8008FD74 unk80;
} Obj8008FD74;

/* func_800ABE38's task: four words at 0x90-0x9C. */
typedef struct Sub800ABE38 {
    u8 _pad0[0x10];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} Sub800ABE38;

typedef struct Obj800ABE38 {
    TASK_HEAD
    Sub800ABE38 unk80;
} Obj800ABE38;

/* func_80059338's dialog task: its string at 0x88, a palette at 0x8C, the text sprite at 0x90. */
typedef struct Sub80059338 {
    Task206 *unk0;
    void (*unk4)();
    u8 *unk8;
    s16 unkC;
    u8 _padE[0x2];
    Obj80056EF4 *unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
} Sub80059338;

typedef struct Obj80059338 {
    TASK_HEAD
    Sub80059338 unk80;
} Obj80059338;

/* func_8005A854's task: two child tasks at 0xB4/0xB8, a byte at 0xA4. */
typedef struct Sub8005A854 {
    u8 _pad0[0x24];
    u8 unk24;
    u8 _pad25[0xF];
    Task206 *unk34;
    Task206 *unk38;
} Sub8005A854;

typedef struct Obj8005A854 {
    TASK_HEAD
    Sub8005A854 unk80;
} Obj8005A854;

/* func_80056BC8's sprite task: halfwords at 0xC/0xE, its owner at 0x70. */
typedef struct Obj80056BC8 {
    u8 _pad0[0x6];
    u8 unk6;
    u8 _pad7[0x3];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    u8 _pad18[0x2C];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    u8 _pad4A[0x2];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x18];
    struct Obj80056BC8 *unk70;
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
} Obj80056BC8;

/* func_800927E8's sprite task: halfwords at 0xA-0xE and three equal words at 0x5C-0x64. */
typedef struct Obj800927E8 {
    u8 _pad0[0x4];
    u8 unk4;
    u8 _pad5[0x5];
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    u8 _pad18[0x2C];
    u16 unk44;
    u16 unk46;
    u16 unk48;
    u8 _pad4A[0x2];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x4];
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    u8 _pad68[0xC];
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
} Obj800927E8;

/* The 16-byte records D_800D45DC points at (func_800927E8). */
typedef struct Rec800D45DC {
    u8 _pad0[0x4];
    s16 unk4;
    u8 _pad6[0x6];
    s32 unkC;
} Rec800D45DC;

/* func_8009CE00's task seen through its data block (func_8009CD38). */
typedef struct Sub8009CD38 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4;
    u16 unk6;
} Sub8009CD38;

typedef struct Obj8009CD38 {
    TASK_HEAD
    Sub8009CD38 unk80;
} Obj8009CD38;

/* func_800CA280's task: a sprite at 0x94, the cursor at 0xA7. */
typedef struct Sub800CA280 {
    u8 _pad0[0x14];
    Task206 *unk14;
    u8 _pad18[0xF];
    u8 unk27;
    u8 _pad28[0x3];
    u8 unk2B;
} Sub800CA280;

typedef struct Obj800CA280 {
    TASK_HEAD
    Sub800CA280 unk80;
} Obj800CA280;

/* func_800BB12C's task: the cursor sprite at 0x8C, the cursor byte at 0xAE. */
typedef struct Sub800BB12C {
    u8 _pad0[0xC];
    Task206B *unkC;
    u8 _pad10[0x1E];
    u8 unk2E;
} Sub800BB12C;

typedef struct Obj800BB12C {
    TASK_HEAD
    Sub800BB12C unk80;
} Obj800BB12C;

/* func_800C7748's task: a sprite at 0x84, the cursor task at 0x94 and its byte at 0xA6. */
typedef struct Sub800C7748 {
    u8 _pad0[0x4];
    Task206 *unk4;
    u8 _pad8[0xC];
    Task206B *unk14;
    u8 _pad18[0xE];
    u8 unk26;
    u8 _pad27;
    u8 unk28;
} Sub800C7748;

typedef struct Obj800C7748 {
    TASK_HEAD
    Sub800C7748 unk80;
} Obj800C7748;

/* func_800806B0's task: two child tasks at 0xE0/0xE4. */
typedef struct Sub800806B0 {
    u8 _pad0[0x60];
    Task206 *unk60;
    Task206 *unk64;
    u8 unk68;
    u8 unk69;
} Sub800806B0;

typedef struct Obj800806B0 {
    TASK_HEAD
    Sub800806B0 unk80;
} Obj800806B0;

/* func_800C52B8's task: the disc number at 0x88. */
typedef struct Sub800C52B8 {
    u8 _pad0[0x8];
    u8 unk8;
} Sub800C52B8;

typedef struct Obj800C52B8 {
    TASK_HEAD
    Sub800C52B8 unk80;
} Obj800C52B8;

/* func_8005DA2C's task: its caller at 0x80, the step to give it at 0x84, a flag at 0xAF. */
typedef struct Sub8005DA2C {
    Task206 *unk0;
    void (*unk4)();
    u8 _pad8[0x27];
    u8 unk2F;
} Sub8005DA2C;

typedef struct Obj8005DA2C {
    TASK_HEAD
    Sub8005DA2C unk80;
} Obj8005DA2C;

/* func_8005DAD8's task (AC1's Obj80053AB4): the card port at 0xA8, the shop letter at 0xA9. */
typedef struct Sub8005DAD8 {
    u8 _pad0[0x28];
    u8 unk28;
    u8 unk29;
    u8 _pad2A[0x2];
    u8 unk2C;
    u8 unk2D;
} Sub8005DAD8;
typedef struct Obj8005DAD8 {
    TASK_HEAD
    Sub8005DAD8 unk80;
} Obj8005DAD8;

/* func_80080570's task: three rows of seven sprites at 0x88/0xA4/0xC0, one more at 0xDC, a page at 0xE9. */
typedef struct Sub80080570 {
    u8 _pad0[0x8];
    Task206 *unk8[7];
    Task206 *unk24[7];
    Task206 *unk40[7];
    Task206 *unk5C;
    u8 _pad60[0x9];
    u8 unk69;
} Sub80080570;

typedef struct Obj80080570 {
    TASK_HEAD
    Sub80080570 unk80;
} Obj80080570;

/* Four halfwords copied as one (lwl/lwr): a sprite's 0x44-0x4A. */
typedef struct Vec4H {
    s16 v[4];
} Vec4H;

/* The block at 0x8004AC80 (func_8007FAD8 reads bytes of it). */
typedef struct Blk8004AC80 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x5];
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 _padF[0x5];
    u8 unk14;
    u8 _pad15;
    u8 unk16;
    u8 _pad17;
    u8 unk18;
    u8 _pad19[0x3];
    u8 unk1C;
} Blk8004AC80;

/* func_800B6D48's task: its caller at 0x80, a word at 0x84, flag bytes at 0xB0/0xB2/0xB3. */
typedef struct Sub800B6D48 {
    Task206 *unk0;
    s32 unk4;
    u8 _pad8[0x28];
    u8 unk30;
    u8 _pad31;
    u8 unk32;
    u8 unk33;
} Sub800B6D48;

typedef struct Obj800B6D48 {
    TASK_HEAD
    Sub800B6D48 unk80;
} Obj800B6D48;

/* func_800C8AB4's task: sprites at 0x84/0x88/0x8C and 0x94. */
typedef struct Sub800C8AB4 {
    u8 _pad0[0x4];
    Task206 *unk4;
    Task206 *unk8;
    Task206 *unkC;
    u8 _pad10[0x4];
    Task206 *unk14;
} Sub800C8AB4;

typedef struct Obj800C8AB4 {
    TASK_HEAD
    Sub800C8AB4 unk80;
} Obj800C8AB4;

/* func_80076FD8's task: a mode byte at 0xC9. */
typedef struct Obj80076FD8 {
    TASK_HEAD
    u8 _pad80[0x49];
    u8 unkC9;
} Obj80076FD8;

/* func_8007DA68's task: two child tasks at 0x84/0x88, a mode byte at 0xB6. */
typedef struct Obj8007DA68 {
    TASK_HEAD
    u8 _pad80[0x4];
    Task206 *unk84;
    Task206 *unk88;
    u8 _pad8C[0x2A];
    u8 unkB6;
} Obj8007DA68;

/* func_8007DBD8's task: func_8007DA68's with two more children at 0xAC/0xB0, read through its data block. */
typedef struct Sub8007DBD8 {
    u8 _pad0[0x4];
    Task206 *unk4;
    Task206 *unk8;
    u8 _padC[0x20];
    Task206 *unk2C;
    Task206 *unk30;
    u8 _pad34[0x2];
    u8 unk36;
} Sub8007DBD8;

typedef struct Obj8007DBD8 {
    TASK_HEAD
    Sub8007DBD8 unk80;
} Obj8007DBD8;

/* func_8005E8C8's task: a mode byte at 0xA7 and a slot at 0xA8. */
typedef struct Sub8005E8C8 {
    u8 _pad0[0x27];
    u8 unk27;
    u8 unk28;
} Sub8005E8C8;

typedef struct Obj8005E8C8 {
    TASK_HEAD
    Sub8005E8C8 unk80;
} Obj8005E8C8;

/* func_800887E0's task: two flag bytes at 0x88/0x89. */
typedef struct Sub800887E0 {
    u8 _pad0[0x8];
    u8 unk8;
    u8 unk9;
} Sub800887E0;

typedef struct Obj800887E0 {
    TASK_HEAD
    Sub800887E0 unk80;
} Obj800887E0;

/* func_800B8880's dialog task: two bytes, its caller and the step to give it. */
typedef struct Obj800B8880 {
    TASK_HEAD
    u8 unk80;
    u8 unk81;
    u8 _pad82[0x2];
    void *unk84;
    void (*unk88)();
} Obj800B8880;

/* func_800AF450's task: a word at 0x90. */
typedef struct Obj800AF450 {
    TASK_HEAD
    u8 _pad80[0x10];
    s32 unk90;
} Obj800AF450;

/* func_800B6010's dialog task: three sprites at 0x80-0x88, a row at 0x8C, its string at 0x90, a palette at 0x98. */
typedef struct Sub800B6010 {
    Obj80056EF4 *unk0;
    Obj80056EF4 *unk4;
    Obj80056EF4 *unk8;
    s16 unkC;
    u8 _padE[0x2];
    u8 *unk10;
    u8 _pad14[0x4];
    s16 unk18;
    u8 unk1A;
    u8 unk1B;
} Sub800B6010;

typedef struct Obj800B6010 {
    TASK_HEAD
    Sub800B6010 unk80;
} Obj800B6010;

/* func_80065978's dialog task: func_800B6010's, with the second sprite's width picked by the byte at 0x9B. */
typedef struct Sub80065978 {
    Obj80056EF4 *unk0;
    Obj80056EF4 *unk4;
    Obj80056EF4 *unk8;
    s16 unkC;
    u8 _padE[0x2];
    u8 *unk10;
    u8 _pad14[0x4];
    s16 unk18;
    u8 unk1A;
    u8 unk1B;
} Sub80065978;

typedef struct Obj80065978 {
    TASK_HEAD
    Sub80065978 unk80;
} Obj80065978;

/* func_8007C8F4's task (Obj8007EEAC with its data block): the frame task at 0x80, the arrows at 0xAC/0xB0. */
typedef struct Sub8007C8F4 {
    Task206C *unk0;
    Obj80056EF4 *unk4;
    Task206 *unk8;
    u8 _padC[0x20];
    Task206 *unk2C;
    Task206 *unk30;
    u8 unk34;
    u8 unk35;
} Sub8007C8F4;

typedef struct Obj8007C8F4 {
    TASK_HEAD
    Sub8007C8F4 unk80;
} Obj8007C8F4;

/* func_800BFE98's task: a child task at 0x9C. */
typedef struct Obj800BFE98 {
    TASK_HEAD
    u8 _pad80[0x1C];
    Task206 *unk9C;
} Obj800BFE98;

/* func_8005A99C's task: the two slot labels at 0x8C/0x90, two words at 0x9C/0xA0, the slot bytes at 0xA4. */
typedef struct Sub8005A99C {
    u8 _pad0[0xC];
    Obj80056EF4 *unkC;
    Obj80056EF4 *unk10;
    u8 _pad14[0x8];
    s32 unk1C;
    s32 unk20;
    u8 unk24[0x4];
} Sub8005A99C;

typedef struct Obj8005A99C {
    TASK_HEAD
    Sub8005A99C unk80;
} Obj8005A99C;

/* func_800B5AEC's task: a mode byte at 0x82. */
typedef struct Obj800B5AEC {
    TASK_HEAD
    u8 _pad80[0x2];
    u8 unk82;
} Obj800B5AEC;

/* func_800C97DC's task: a word at 0xA0 and bytes at 0xA7-0xAA (func_800C9BE4 reads 0xA9). */
typedef struct Sub800C97DC {
    u8 _pad0[0x20];
    s32 unk20;
    u8 _pad24[0x3];
    u8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
} Sub800C97DC;

typedef struct Obj800C97DC {
    TASK_HEAD
    Sub800C97DC unk80;
} Obj800C97DC;

/* func_8007FDF4's task: its text sprite at 0x80, a cursor byte pointer at 0x84, two bytes at 0x90/0x91. */
typedef struct Sub8007FDF4 {
    Obj80056EF4 *unk0;
    u8 *unk4;
    u8 _pad8[0x8];
    u8 unk10;
    u8 unk11;
} Sub8007FDF4;

typedef struct Obj8007FDF4 {
    TASK_HEAD
    Sub8007FDF4 unk80;
} Obj8007FDF4;

/* func_8008CDF4's task: nine child tasks at 0x88. */
typedef struct Sub8008CDF4 {
    u8 _pad0[0x8];
    Task206 *unk8[9];
} Sub8008CDF4;

typedef struct Obj8008CDF4 {
    TASK_HEAD
    Sub8008CDF4 unk80;
} Obj8008CDF4;

/* func_8008FFAC's task: four arrow sprites at 0x88-0x94, two cursor bytes at 0xA0/0xA1. */
typedef struct Sub8008FFAC {
    u8 _pad0[0x8];
    Task206 *unk8;
    Task206 *unkC;
    Task206 *unk10;
    Task206 *unk14;
    u8 _pad18[0x8];
    u8 unk20;
    u8 unk21;
} Sub8008FFAC;

typedef struct Obj8008FFAC {
    TASK_HEAD
    Sub8008FFAC unk80;
} Obj8008FFAC;

/* A menu state block at 0x8019FFE0 (outside the program image): flag bytes at 0x20-0x22. */
typedef struct Blk8019FFE0 {
    u8 _pad0[0x20];
    u8 unk20;
    u8 unk21;
    s8 unk22;
    s8 unk23;
    u8 _pad24[0x56];
    u16 unk7A;
    u8 _pad7C[0x18];
    s16 unk94;
    u8 _pad96[0x20];
    u16 unkB6[0x13];
    Task206 *unkDC;
    Task206 *unkE0;
    Task206 *unkE4;
    Task206 *unkE8;
    Task206 *unkEC;
    Task206 *unkF0;
    Task206 *unkF4;
    Task206 *unkF8;
    Task206 *unkFC;
    Task206 *unk100;
    Task206 *unk104;
    Task206 *unk108;
    Task206 *unk10C;
    Task206 *unk110;
    Task206 *unk114;
    Task206 *unk118;
    Task206 *unk11C;
    Task206 *unk120;
    Task206 *unk124;
    Task206 *unk128;
    Task206 *unk12C;
    Task206 *unk130;
    Task206 *unk134;
    Task206 *unk138;
    u8 _pad13C[0x100];
    u8 unk23C[0x174];
    u8 unk3B0[0x1301];
} Blk8019FFE0;

/* AC1 task types in MOA's layout (AC1's members at or above 0x18 moved by 4; named after AC1's type) */
struct BlkA1_8004DEB0;
struct BlkA1_8005DAB0;
struct BlkA1_80068A20;
struct BlkA1_8006FC84;
struct BlkA1_800703D0;
struct BlkA1_8007F7B0;
struct BlkA1_8007FB44;
struct BlkA1_8008E70C;
struct BlkA1_800ADB40;
struct BlkA1_Sub8006DCEC;
struct TaskA1_8004DEB0;
struct TaskA1_8005DAB0;
struct TaskA1_80068A20;
struct TaskA1_8006FC84;
struct TaskA1_800703D0;
struct TaskA1_8007F7B0;
struct TaskA1_8007FB44;
struct TaskA1_8008E70C;
struct TaskA1_800ADB40;
struct TaskA1_Sub8006DCEC;

typedef struct BlkA1_8004DEB0 {
    struct TaskA1_8004DEB0 *unk0;
    void (*unk4)();
    u8 unk8;
    u8 unk9;
    u8 _padA[0x2];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF[6];
    u8 unk15;
    u8 _pad16[0x5];
    u8 unk1B;
    struct TaskA1_8004DEB0 *unk1C;
    struct TaskA1_8004DEB0 *unk20;
    u8 _pad24[0x3];
    u8 unk27;
    u8 unk28;
    u8 _pad29[0x1];
    u16 unk2A;
    u16 unk2C;
    u8 unk2E;
    u8 unk2F;
    u8 _pad30[0x2];
    s8 unk32;
    u8 _pad33[0x11];
    s32 unk44;
    s32 unk48;
    u8 _pad4C[0x8];
} BlkA1_8004DEB0;

typedef struct BlkA1_8005DAB0 {
    struct TaskA1_8004DEB0 *unk0;
    struct TaskA1_8004DEB0 *unk4;
    struct TaskA1_8004DEB0 *unk8;
    s16 unkC;
    u8 _padE[0xA];
    s16 unk18;
    u8 unk1A;
    u8 _pad1B[0x1];
} BlkA1_8005DAB0;

typedef struct BlkA1_80068A20 {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 _pad9[0x1];
    u8 unkA;
    u8 _padB[0x1];
    s32 unkC;
    u8 unk10;
    u8 _pad11[0x1];
    u8 unk12;
    u8 unk13;
    u8 _pad14[0x2];
    s16 unk16;
    s16 unk18;
    u8 unk1A;
    u8 _pad1B[0x1];
    struct TaskA1_Sub8006DCEC *unk1C;
    struct TaskA1_8006FC84 *unk20;
    s32 unk24;
    s32 unk28;
    u8 _pad2C[0x1C];
    u8 unk48;
    u8 _pad49[0x5];
    u8 unk4E;
    u8 _pad4F[0x1];
    u8 unk50;
} BlkA1_80068A20;

typedef struct BlkA1_8006FC84 {
    u16 unk0;
    u16 unk2;
    struct TaskA1_80068A20 *unk4;
} BlkA1_8006FC84;

typedef struct BlkA1_800703D0 {
    struct TaskA1_80068A20 *unk0;
} BlkA1_800703D0;

typedef struct BlkA1_8007F7B0 {
    u8 *unk0;
    u8 unk4;
    u8 _pad5[0x3];
} BlkA1_8007F7B0;

typedef struct BlkA1_8007FB44 {
    u8 *unk0;
} BlkA1_8007FB44;

typedef struct BlkA1_8008E70C {
    u8 _pad0[0x10];
    struct TaskA1_8004DEB0 *unk10;
    struct TaskA1_8004DEB0 *unk14;
} BlkA1_8008E70C;

typedef struct BlkA1_800ADB40 {
    u8 *unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 _padA[0x2];
} BlkA1_800ADB40;

typedef struct BlkA1_Sub8006DCEC {
    u8 _pad0[0x2];
    u16 unk2;
    u16 unk4;
    u8 _pad6[0x2];
    struct TaskA1_80068A20 *unk8;
} BlkA1_Sub8006DCEC;

typedef struct TaskA1_8004DEB0 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    u8 _pad18[0x4];
    u8 _pad1C[0x28];
    u16 unk44;
    u16 unk46;
    u16 unk48;
    u8 _pad4A[0x2];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x4];
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    u8 _pad68[0x8];
    s32 unk70;
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
    BlkA1_8004DEB0 unk80;
} TaskA1_8004DEB0;

typedef struct TaskA1_8005DAB0 {
    u8 _pad0[0x78];
    void (*unk78)();
    u8 _pad7C[0x4];
    BlkA1_8005DAB0 unk80;
} TaskA1_8005DAB0;

typedef struct TaskA1_80068A20 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x6A];
    s32 unk70;
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
    BlkA1_80068A20 unk80;
} TaskA1_80068A20;

typedef struct TaskA1_8006FC84 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    struct Elem8006FE38 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x4];
    u8 _pad1C[0x28];
    u16 unk44;
    u16 unk46;
    u16 unk48;
    u8 _pad4A[0x2];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x1C];
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
    BlkA1_8006FC84 unk80;
} TaskA1_8006FC84;

typedef struct TaskA1_800703D0 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 _pad3[0x2];
    u8 unk5;
    u8 _pad6[0xE];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x4];
    u8 _pad1C[0x28];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    u8 _pad4A[0x2];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x1C];
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
    BlkA1_800703D0 unk80;
} TaskA1_800703D0;

typedef struct TaskA1_8007F7B0 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x4];
    u8 _pad1C[0x28];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    u8 _pad4A[0x2];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x1C];
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
    BlkA1_8007F7B0 unk80;
} TaskA1_8007F7B0;

typedef struct TaskA1_8007FB44 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x4];
    u8 _pad1C[0x28];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    u8 _pad4A[0x2];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x1C];
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
    BlkA1_8007FB44 unk80;
} TaskA1_8007FB44;

typedef struct TaskA1_8008E70C {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x6A];
    s32 unk70;
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
    BlkA1_8008E70C unk80;
} TaskA1_8008E70C;

typedef struct TaskA1_800ADB40 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    void *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x4];
    u8 _pad1C[0x28];
    u16 unk44;
    u16 unk46;
    u16 unk48;
    u8 _pad4A[0x2];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x1C];
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
    BlkA1_800ADB40 unk80;
} TaskA1_800ADB40;

typedef struct TaskA1_Sub8006DCEC {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    struct Elem8006FE38 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x4];
    u8 _pad1C[0x28];
    u16 unk44;
    u16 unk46;
    u16 unk48;
    u8 _pad4A[0x2];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x1C];
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
    BlkA1_Sub8006DCEC unk80;
} TaskA1_Sub8006DCEC;
/* end of AC1 task types */













/* @data */
extern u8 D_8003EACB;
extern u32 *D_8019FF48;
extern s16 D_801B1CC8;
extern s32 D_801B1CD0;
extern u32 *D_801A5868;
extern u8 D_800CD24C[][12];
extern s32 D_8003EABC;
extern s32 D_801FAEF8;
extern s32 D_801D0AF8;
extern Blk8019FFE0 D_8019FFE0;
extern s8 D_8019F7A8[];
extern s8 D_801A4F98[];
extern s32 D_801B1CDC;
extern s32 D_8003EA74;
extern u8 D_800E7818[];
extern u32 D_8004B558;
extern Blk801B1CB8 D_801B1CB8;
extern s32 D_800D579C;
extern u8 D_800D57A0;
extern u8 D_8003EA7F;
extern u8 D_8003EA80;
extern u8 D_80044120;
extern Blk801B0978 D_801B0978;
extern u8 D_800CD52C[];
extern u8 D_800D5698;
extern u8 D_8003EA2A;
extern u8 D_800D64B4[];
extern Obj80056EF4 *D_801FC808;
extern s32 D_8019E9E4;
extern s32 D_8019E9E8;
extern s32 D_8019E9EC;
extern s32 D_8019E9F0;
extern Blk80043C70 D_80043C70;
extern u8 D_8003EA7D;
extern Blk801A4F98 D_801A4F98_s;
extern Blk8B D_801FBE80;
extern Blk8B D_801FBE88;
extern s32 D_800D5798;
extern Blk80045958 D_80045958;
extern Blk2C D_8004AC50;
extern Obj80054A1C *D_800CB638;
extern s16 D_801B1A80;
extern u8 D_8003EA81;
extern Task206 D_801B1CE8[];
extern u8 D_8003EB20[];
extern s8 D_800CDE80[];
extern u8 D_800CDF44[];
extern u8 D_800CDF50[];
extern u8 D_800D58B4[];
extern u8 D_800CD5C4[];
extern u8 D_800CD5D0[];
extern u8 D_800CD570[];
extern u8 D_800CD5DC[];
extern u8 D_800CDFE0[];
extern u8 D_800D56CC[];
extern u8 D_800CB9A4[];
extern u8 D_800CD534[];
extern u8 D_800CD558[];
extern u8 D_800CD564[];
extern u8 D_800CDEF0[];
extern u8 D_800CDF08[];
extern u8 D_800CE034[];
extern u8 D_800CE144[];
extern u8 D_800D57BC[];
extern u8 *D_800CD66C[];
extern u8 D_800CB79C[];
extern u8 D_800CB784[];
extern u8 D_800CD79C[];
extern u8 D_800CD850[];
extern u8 D_800D5720[];
extern u8 D_800D57B0[];
extern u8 D_800CD540[];
extern u8 D_800CD5A0[];
extern u8 D_800CD988[];
extern u8 D_800CD57C[];
extern u8 D_800D58C0[];
extern u8 D_800CD964[];
extern u8 D_800D589C[];
extern u8 D_800CD2AC[];
extern u8 D_800CDF5C[];
extern u8 D_8004B688[];
extern u8 D_800D58A8[];
extern u8 D_800CB7C0[];
extern u8 D_800CB7CC[];
extern u8 D_800CB838[];
extern u8 D_800CD390[];
extern u8 D_800CD5E8[];
extern u8 D_800D57A4[];
extern u8 D_800CD844[];
extern u8 D_800D5890[];
extern u8 D_80053D48[];
extern u8 D_80053D50[];
extern u8 D_800D5818[];
extern u8 D_800D580C[];
extern u8 D_800CE660[];
extern u8 D_800CE66C[];
extern u8 D_800D59D8[];
extern u8 D_800CE648[];
extern u8 D_800CE654[];
extern u8 D_801FC880;
extern u8 D_801FC891;
extern Ent801FC838 D_801FC838[];
extern u8 D_80045970[][0x8B4];
void func_800C9178(u8 arg0);
void func_800CA638(Obj800CA4C8 *arg0);
extern Blk8019F7A8 D_8019F7A8_s;
/* The window pointers D_8019FF48 and D_801A5868 as one-element arrays (c_syms): an array element keeps a load
   below the task stores before it, where the plain pointer variable is hoisted above them. */
extern Obj80088334 *D_8019FF48_w[];
extern Obj80088334 *D_801A5868_w[];
extern u8 *D_800CDE8C[];
extern u8 *D_800D595C[];
extern u8 D_80036FB1;
extern s8 D_801A0004;
extern Obj8005D15C D_800CBEC8;
extern Obj8005D15C D_800CBED0;
extern Obj8005D15C D_800CBED8;
extern RECT D_800E7808;
extern u8 D_8003EA72;
extern RECT D_8019E900;
extern RECT D_800CBE2C;
extern RECT D_800CBE34;
extern u16 D_801B1CE4;
extern u8 D_800CD5AC[];
extern Part3C D_800CE690[];
extern Part38 D_800CEAC8[];
extern Part34 D_800CF870[];
extern Part48 D_800CED30[];
extern Part30 D_800D17D0[];
extern Part60 D_800D11D0[];
extern Part2C D_800D1AA0[];
extern Part30 D_800D0F30[];
extern Part34 D_800D01C8[];
extern Part34 D_800D08B0[];
extern Part34 D_800D0DF8[];
extern Part2C D_800CFD50[];
extern u8 D_800CD904[];
extern u8 *D_800CD6AC[][4];
extern GlyphRange D_800CBF38[];
extern u32 D_800CBF98[];
extern u8 D_8004B598;
extern u8 D_8004B59B;
extern u8 D_8004B59C;
extern s8 D_800453ED;
extern u8 D_8003EA29;
extern u8 D_8003EA7B;
extern u8 D_800CDFBC[];
extern u8 D_800CE198[];
extern u8 D_800CDFC8[];
extern u8 D_800CE1A4[];
extern u8 D_8003EA73;
extern u8 D_800CD5F4[];
extern u8 D_800CD600[];
extern u8 D_800CD60C[];
extern u16 D_800CD618[];
extern u8 D_80036FB0;
extern u8 D_800CD630[];
extern u8 D_800CD39C[];
extern u8 D_800512D0[];
extern u8 D_8005131C[];
extern u8 *D_800CD9D0[];
extern u8 D_8004596D;
extern Blk801FBEC0 D_801FBEC0;
extern u8 D_800CE0F4[];
extern u8 D_800D5800[];
extern u8 D_80045198[];
extern u8 D_8003EA94;
extern u8 D_8003EA78;
extern u8 D_800D59F0[][2];
extern s8 D_80044121;
extern u8 D_800D57C8[];
extern s8 D_8003EA7A;
extern u8 D_800CD588[];
extern u8 D_800CD594[];
extern s32 D_80044010;
extern u8 D_800CBFB8[];
extern u8 D_800CDF38[];
extern u8 D_800CE118[];
extern Snd206 D_801D0B00_s;
extern Rec800CE220 D_800CE220[];
extern u8 D_8004B59D;
extern Blk8B D_8003EAC8;
extern Blk8B D_8004A7D0[];
extern Blk30 D_8004B568;
extern Blk30 D_8004B4A8[];
extern u8 D_8003EAD0[];
extern u8 D_80053790[];
extern u8 D_800CE150[];
extern u8 D_800D5AE8[][0x25];
extern u8 D_800D5A20[][0x14];
extern u8 D_800CD970[];
extern u8 D_800CBE70[];
extern Blk3 D_80036FBC_b[4][4];  /* D_80036FBC as an array of rows */
extern Blk3 D_800CBE70_b[4][4];
extern RECT D_800CBEA8;
extern RECT D_800CBEA0;
extern u8 D_800371EC[];
extern u8 D_800CBE4C[];
extern RECT D_800CD3BC;
extern RECT D_800CD3C4;
extern u8 D_800D57D4[];
extern u16 D_8003EAB0[];
extern u8 D_800CD7C0[];
extern u8 D_800520E4[];
extern u8 D_800520EC[];
extern u8 D_80052618[];
extern u8 D_8005418C[];
extern u8 D_800CD868[];
extern u8 D_800D59B4[];
extern u8 D_800D5984[];
extern u8 D_800D646C[];
extern u8 D_800D6460[];
extern Obj80056EF4 *D_801FC7B8[];
extern u8 D_800CDEE4[];
extern u8 D_800CDFF8[];
extern u8 D_800CE01C[];
extern u8 D_800CE138[];
extern u8 D_800D5990[];
extern u8 D_800D599C[];
extern u8 D_800CB6C0[][0xC];
extern u8 D_800CB660[][0xC];
extern u8 D_800CE028[];
extern s8 D_801A0001;
extern u8 D_800CDEFC[];
extern s8 D_8019F7A9;
extern u8 D_8003EA82;
extern u8 D_800D5978[];
extern Task206 *D_801FC808_w[];
extern s16 D_8003EA70;
extern u8 D_800D56B4[];
extern u8 D_800D56C0[];
extern u8 D_800D569C[];
extern u8 D_800D56A8[];
extern u8 D_800D6484[];
extern u8 D_800D64A8[];
extern u8 D_800CE644;
extern u8 D_80052230[];
extern u8 D_800CD97C[];
extern Blk8004AC80 D_8004AC80;
extern u8 D_800371FE[];
void func_8002C0C4();
extern u8 D_8004B599;
extern u8 D_8004B59A;
extern u8 D_800CDFA4[];
extern u8 D_800CDFB0[];
extern u8 D_800CE180[];
extern u8 D_800CE18C[];
extern u8 D_800CD3A8[];
extern u8 D_800D6490[];
extern u8 D_800D59A8[];
extern u8 D_800D5848[];
extern u8 D_800D5854[];
extern u8 D_800CB998[];
extern u8 D_800CB98C[];
extern u8 D_800CB790[];
extern u8 D_800D5714[];
extern u8 D_800CD4DC[];
extern u8 D_800CD4E4[];
extern s8 D_8003EA7E;
extern u8 D_800CD7A8[];
extern u8 D_800CD7B4[];
extern u8 D_800CD880[];
extern u8 D_80052918[];
extern u8 D_800CE684[];
extern u8 D_800CE678[];
extern Elem8006F708 D_8019EA08[];
extern u8 D_800D583C[];
extern s32 D_8004AB60[];
extern s16 D_8004A9E0[];
extern u8 D_800CD54C[];
extern u8 D_800CD2D0[];
extern u8 D_80036FEC[];
extern u8 *D_8019E8F0;
extern s32 D_801B0E7C[];
extern s32 D_801FAEFC[];
extern void (*D_800CB8C8[])(u32 *ot, SVECTOR *normals);
extern u8 *D_8019E8F8;
extern void (*D_800CB934[])(u32 *ot, SVECTOR *normals);
extern Task206 D_801B4E98[];
extern Task206 D_801B7F58[];
extern Task206 D_801BB018[];
extern Task206 D_801BF398[];
extern Task206 D_801C3718[];
extern Task206 D_801C7A98[];
extern Task206 D_801CAB58[];
extern Task206 D_801CC958[];
extern Task206 D_801CE758[];
extern u8 D_80036FBB;
extern u8 D_80036FB3;
extern u8 D_80036FB2;
extern u8 D_80036FB9;
extern u8 D_80036FB8;
extern u8 D_80052310[];
extern u8 D_80052314[];
extern u8 D_8005231C[];
extern u8 D_80052324[];
extern u8 D_80052328[];
extern Task206 D_801B3098[];
extern RECT D_800CBF18;
extern RECT D_800CBF20;
extern RECT D_800CBF30;
extern u32 D_8004B6F0[];
extern RECT D_800CBF28;
extern u32 D_8004ACA8[];
extern u8 D_80036FBC[4][4][3];
extern u8 D_800CD8F8[];
extern u8 D_800CD8EC[];
extern BitRec206 D_800D4544[];
extern s32 D_800CD244;
extern RECT D_800E7810;
extern Elem8006F708 D_800CD1F8[];
extern RECT D_800CD50C;
extern RECT D_800CD514;
extern RECT D_800CD4F4;
extern RECT D_800CD4FC;
extern RECT D_800CD504;
extern Elem8006F708 D_800CD238;
extern u8 D_800CB7D8[][12];
extern u8 D_80051160[];
extern u8 D_80051198[];
extern u8 D_800512FC[];
extern u8 D_8005130C[];
extern RECT D_80050E50;
extern RECT D_80050E58;
extern const char D_80054084[];
extern const char D_800540E8[];
extern const char D_800540F0[];
extern u8 D_80051348[];
extern u8 D_80051358[];
extern u8 D_80052CD0[];
extern s32 D_800CD248;
extern u8 D_800CD51C;
extern s32 D_800CD520;
extern MATRIX D_800CE2A0;
extern u8 D_800CD248_u[];
extern u8 D_800CD244_u[];
extern u8 D_800CD238_u[];
extern MATRIX D_800CE220_m[];
extern RECT D_800CD4EC;
extern RECT D_800CD23C;
extern Elem8006F708 D_8019EA48;
extern RECT D_800CD3DC[];
extern RECT D_800CD45C[];
extern u16 D_8019EA50[4][256];
extern RECT D_800CD9F8[];

/* @funcs */
void func_80057124(Task206 *arg0);
void func_80057330();
void func_80057400(Task206 *arg0);
void func_8005D708(Obj8005D708 *arg0);
void func_8005E704(Obj8005D708 *arg0);
void func_8005EAB4(Obj8005D708 *arg0);
void func_80098C90(void);
void func_80098D68(void);
void func_8009FBB8(Task206 *arg0);
void func_800A5F30(void);
void func_800A6008(void);
void func_800AAF94(Task206 *arg0);
void func_800AAFA4(Task206 *arg0);
void func_800AAFB4(Task206 *arg0);
void func_800AB500(Obj800AB2FC *arg0);
void func_800AF79C(Task206 *arg0);
void func_800AFEDC(Task206 *arg0);
void func_800C5514(Task206 *arg0);
void func_8005C94C(Obj8005D708 *arg0);
void func_8005F460(Obj8005D708 *arg0);
void func_8005F674(Obj8005D708 *arg0);
void func_800779A0();
void func_80074FD4(TaskA1_80068A20 *arg0);
Task206 *func_80057470(void (*arg0)());
void func_800C8D60(Obj800C8AB4 *arg0);
void func_800BDAA8(Obj800BB93C *arg0);
void func_800C185C(void);
void func_800CA428();
void func_800C83C4(Task206 *arg0);
Task206 *func_80095E28(void);
void func_80096234();
void func_800C4C60(Task206 *arg0, void (*arg1)(), u8 arg2);
void func_800943E8(Obj800C4C60 *arg0);
u8 func_800B0AE4(s32 *arg0, s32 *arg1, s32 arg2);
void func_8009CD38(Obj8009CD38 *arg0);
void func_8009ACB4(s32 n, u8 *buf);
void func_800586A0(u16 arg0, u16 arg1);
void func_800AB04C(Obj800AB04C *arg0);
Task206 *func_800BA7B0(s32 arg0);
void func_800BA684(Obj800C4C60 *arg0);
Task206 *func_800552C0(void);
void func_80055548(Obj8005623C *arg0);
void func_8002BDF4(u8 *arg0, s32 arg1);
s16 func_80028A84(s32 arg0);
void func_8006509C(Task206 *arg0);
void func_8007C8F4(Obj8007C8F4 *arg0);
void func_8007C7B0();
Obj80063B54 *func_80063B54(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_800671A4(Task206 *arg0);
Task206 *func_80068A58(void);
void func_800ACAC8(Task206 *arg0);
Obj8004DEB0 *func_80063EF4();
void func_8008B078();
void func_800AD164(Task206 *arg0);
s32 func_80016724(s32 arg0);
void func_80098AA0(void);
void func_80098BD0(void);
void func_80076344(Obj80076344 *arg0);
void func_8009C830(void);
void func_800AB7B8(Task206 *arg0, void (*arg1)());
void func_800AB92C(Obj800AB92C *arg0);
extern u8 D_800D572C[];
extern u8 D_800D5738[];
extern Elem8006F708 D_8003EA44;
void func_800ACB10(Task206 *arg0);
void func_80057C2C(void);
void func_8009CED4(Task206 *arg0);
void func_800A5D40();
void func_800AEF98();
void func_8005737C();
Obj80065858 *func_80065858(s32 arg0, u8 *arg1, s16 arg2, u8 arg3, u8 arg4);
void func_800AD240();
void func_800AD314(Task206 *arg0);
Task206 *func_800575B8(s32 arg0);
void func_800687AC(void);
void func_80057C24(void);
Obj8007EFCC *func_8007EFCC(void);
void func_800563B4(Task206 *arg0);
void func_80018070();
void func_8002A714(s32 arg0);
Task206 *func_800AAE94(u8 arg0);
Task206C *func_800571D0(void);
extern u8 D_8004AC54;
extern u8 D_8004B67D;
extern u8 D_8003EAC9;
void func_80074D10();
void func_80017704(s32 arg0);
s32 func_80074BE0(void);
void func_80074B48(void);
void func_80058644(u16 arg0, u16 arg1, void (*arg2)());
void func_80094150();
void func_80098FF4();
void func_800A2248(u32 *arg0);
void func_80029D44(s32 arg0);
void func_80029D24(s32 arg0, s32 arg1);
void func_80029CE4(s32 arg0, s32 arg1, s32 arg2);
void func_80057A34(s32 arg0, s32 arg1);
void func_800AD7B0(Obj800ADEB0 *arg0);
void func_800B3DDC();
void func_800AD7B0();
void func_800B3DDC(Task206 *arg0);
Obj800C97DC *func_800C97DC(s32 arg0);
Obj800B6D48 *func_800B6D48(Task206 *arg0, s32 arg1);
void func_8005EEA8(Task206 *arg0);
void func_800986B8(Task206 *arg0);
Task206 *func_8008DCC8();
Task206 *func_800982C4(void);
void func_800967C4(Task206 *arg0);
void func_80098528(Task206 *arg0);
void func_8009A370(Task206 *arg0);
void func_8009739C(Task206 *arg0);
void func_80098848(Task206 *arg0);
Task206H *func_80056DBC(void);
void func_8008B0CC(Task206 *arg0);
void func_8001583C(void *arg0, void *arg1, s32 arg2);
void func_800AAA8C(Task206 *arg0);
void func_80067244(s32 arg0);
void func_80083130(void);
void func_800AD120(Task206 *arg0);
void func_800AED40();
void func_800C55D4(Obj800C4C60 *arg0);
void func_8005670C(Task206 *arg0);
void func_80056528(void);
s32 func_8002B454(s32 arg0);
s32 func_8002BE54(s32 arg0);
u8 func_800C5758(void);
void func_800573D4(Task206C *arg0);
void func_800AD380(void *arg0);
void func_800AF590(Obj800AF590 *arg0);
void func_80068DCC(void);
void func_800B1EF0(u8 *arg0);
void func_800C566C();
void func_800C76E8(Task206 *arg0);
void func_800C7748(Obj800C7748 *arg0);
Task206B *func_800C7868(u8 *arg0);
s16 func_80027EF4(u32 *arg0, s32 arg1);
void func_800286B4(u32 *arg0, s16 arg1);
Obj80056EF4 *func_80065330(s16 arg0, u8 *arg1, s16 arg2, s16 arg3, s32 arg4, s16 arg5);
void func_800AE800(Obj800AE800 *arg0);
void func_800AE7A4(Task206 *arg0);
void func_80068E1C(void);
void func_800B1650(void);
void func_800B16B4(Task206 *arg0);
u8 *func_8009B2D0(u8 arg0, u8 arg1);
void func_8009B288(u8 *dst, u8 *src);
void func_80056ED0(Task206H *arg0);
void func_8005B2B0(Obj8005B7C0 *arg0);
void func_800759C0(TaskA1_80068A20 *arg0);
void func_8007BF04(void);
void func_8007C008(s16 arg0, u8 *arg1, s16 arg2, s16 arg3);
void func_8007F038(Task206 *arg0);
void func_8007F0CC(TaskA1_8004DEB0 *arg0);
void func_8007F3B8(Task206 *arg0);
void func_8007F588(Task206 *arg0);
void func_8008A254(Task206 *arg0);
void func_8008A32C(TaskA1_8004DEB0 *arg0);
void func_80090E14(u8 *arg0, u8 *arg1, s16 arg2);
void func_80092BB4(Task206 *arg0);
void func_8009861C(void);
void func_800987AC(void);
void func_8009C5A8(Task206 *arg0);
void func_800A0E0C(Task206 *arg0);
void func_800AEBF4(Task206 *arg0);
void func_800B4F78(Task206 *arg0);
void func_800B8434(Obj800B83C8 *arg0);
void func_800B87C8(u8 *arg0);
void func_800C0AD8(Task206 *arg0);
void func_80098350(void);
void func_800983F0(Task206 *arg0);
void func_800A10E4(Task206 *arg0);
void func_800A1E24(Task206 *arg0);
void func_800A5760(void);
Task206 *func_800ACC34(s32 arg0);
Obj80059338 *func_80059214(Task206 *arg0, void (*arg1)(), u8 *arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7);
void func_800562BC(Obj80056364 *arg0);
void func_800571C8(void);
void func_80056F4C(Task206H *arg0);
void func_80057F74(s32 arg0, s32 arg1);
void func_800919F8(Obj800919F8 *arg0);
void func_800AB0C8(Obj800AB0C8 *arg0);
Task206 *func_800ACCF4(void);
Task206 *func_80064F24(s32 arg0);
void func_800ACF94(Task206 *arg0);
void func_800AD0CC(Task206 *arg0);
Task206 *func_80080C60(s32 arg0);
void func_800B1DC4(void);
void func_800B5A88(Task206 *arg0);
Task206 *func_80064918(void);
void func_80059050(Task206S *arg0);
void func_800591F0(Task206S *arg0);
void func_8007B568(Task206 *arg0);
void func_8007BB70(Obj8007BB70 *arg0);
void func_8007BC74(Task206B *arg0);
void func_8007BE54(Task206B *arg0);
void func_8007C28C(TaskA1_800703D0 *arg0);
void func_8007F6A0(Task206S *arg0);
void func_80080C44(Task206C *arg0);
void func_8008D8F4(Task206S *arg0);
void func_800915EC(Task206B *arg0);
void func_800AC388(Task206S *arg0);
void func_800AFEB8(Task206S *arg0);
void func_800B09E0(Task206B *arg0);
void func_800B8864(Task206B *arg0);
void func_80056E6C(Task206H *arg0);
void func_80090FAC(Task206B *arg0);
void func_800B6D24(Task206B *arg0);
void func_8005913C(Task206S *arg0);
void func_8005ED64(Task206BB *arg0);
void func_80065F7C(Obj80065F7C *arg0);
void func_80066628(Obj80065F7C *arg0);
void func_80076F90(Task206SS *arg0);
void func_8007C0D4(Task206B *arg0);
void func_8008E8A4(Task206B *arg0);
void func_8009893C(void);
void func_800B5664(Task206 *arg0);
void func_800B9DF0(Task206BB *arg0);
Task206S *func_80059074(s8 *arg0, u8 arg1);
void func_8008D864(void *arg0);
void func_800AE8E0(TaskA1_8004DEB0 *arg0);
void func_800B0950(void *arg0);
void func_800B5EC4(Task206B *arg0);
void func_800B6C80(u8 *arg0, s16 arg1);
void func_800B7BA0(TaskA1_8004DEB0 *arg0);
void func_800BA3AC(TaskA1_8004DEB0 *arg0);
void func_800B50E8(TaskA1_8004DEB0 *arg0);
void func_800B5DF0(u8 *arg0, s16 arg1, s16 arg2, s16 arg3);
void func_800B8014(TaskA1_8004DEB0 *arg0);
void func_800B9FBC(TaskA1_8004DEB0 *arg0);
void func_800160C4();
void func_80056414();
void func_800639A4(Task206 *arg0);
void func_80068038(void);
void func_800544A0(s16 arg0, u8 arg1);
void func_800AB014(Task206 *arg0);
void func_800941F4(void);
void func_80099098(void);
void func_800A20D8(void);
void func_800A2318(void);
void func_800BC7EC(Task206 *arg0);
s32 func_8001AE84(s32 arg0);
s32 func_800927E8(s16 arg0);
void func_80091558(void *arg0);
u8 func_80091834(void);
void func_80093B18(void);
void func_8009CFB0(Task206 *arg0);
void func_80094E30(s32 arg0, u8 *arg1);
void func_8005B3B4(Obj8005C920 *arg0);
void func_8005D510(Obj8005D708 *arg0);
void func_8005D620(Task206 *arg0);
s32 func_80074944(u8 arg0);
void func_8007DD6C(Task206 *arg0);
u8 func_80091904(Obj80091904 *arg0);
void func_800227D4();
void func_8005A99C(Obj8005A99C *arg0);
void func_8005C8B4(Task206 *arg0);
void func_8005CDC8(Task206 *arg0);
void func_8005DE08(Obj8005B7C0 *arg0);
void func_8005C5D8(Task206 *arg0);
void func_8005E688(Task206 *arg0);
void func_8005EA38(Task206 *arg0);
void func_80068298(Obj800685F8 *arg0);
void func_8002B434();
void func_80093BC4(void);
void func_80093C20(void);
void func_8007EF7C(Task206 *arg0);
void func_8007F478(Task206S *arg0);
void func_800808A0(Task206 *arg0);
void func_80080A58(Task206 *arg0);
void func_8008A7D8(Task206 *arg0);
void func_8008A8BC(Task206 *arg0);
void func_8008A9A0(Task206 *arg0);
void func_8008AAB0(Task206 *arg0);
void func_8008B890(Task206 *arg0);
void func_8008CFAC(Task206 *arg0);
void func_8008E5CC(Task206 *arg0);
void func_8008F414(Obj8008F414 *arg0);
void func_8008FEA4(Obj8008F414 *arg0);
void func_8008FFAC(Obj8008FFAC *arg0);
void func_80090DB4(Obj80090DB4 *arg0);
void func_800913C4(Task206 *arg0);
void func_80091464(Task206 *arg0);
void func_80091950(void);
void func_80091504(Task206 *arg0);
void func_80092AF0(Task206 *arg0);
void func_80097428(Task206 *arg0);
void func_800985B8(Task206 *arg0);
void func_80098748(Task206 *arg0);
void func_800988D8(Task206 *arg0);
void func_80098C80(Task206 *arg0);
void func_80098D58(Task206 *arg0);
void func_80099524(Task206 *arg0);
void func_8009A52C(Obj8009A738 *arg0);
void func_8009B750(Task206 *arg0);
void func_800A00C8(Task206 *arg0);
void func_800A36D0(Task206 *arg0);
void func_800A5858(Task206 *arg0);
void func_800A59E8(Task206 *arg0);
void func_800A5B78(Task206 *arg0);
void func_800A5E70(void);
void func_800A5F20(Task206 *arg0);
void func_800A5FF8(Task206 *arg0);
void func_800ACA0C(Task206 *arg0);
void func_800AE4CC(Task206 *arg0);
void func_800AE56C(Task206 *arg0);
void func_800AE60C(Task206 *arg0);
void func_800AE724(Task206 *arg0);
void func_800AF450(Obj800AF450 *arg0);
void func_800AFA7C(Task206 *arg0);
void func_800B4B20(Task206 *arg0);
void func_800B4DD8(Task206 *arg0);
void func_800B4E78(Task206 *arg0);
void func_800B4F18(Task206 *arg0);
void func_800B4FF0(Obj800B4FF0 *arg0);
void func_800B7ABC(Obj800B7ABC *arg0);
void func_800B7EF4(Obj800B7ABC *arg0);
void func_800B9EB0(Obj800B7ABC *arg0);
void func_800BDF74(Obj800BDF74 *arg0);
void func_800BE0A0(Obj800C028C *arg0);
extern u8 D_80053E60[];
extern u8 D_801FBF48[];
void func_800C52B8(Obj800C52B8 *arg0);
void func_800CA87C(Task206 *arg0);
void func_8005D3EC(Obj80077204 *arg0);
void func_80065504(Obj800B6010 *arg0);
void func_80065978(Obj80065978 *arg0);
void func_80065A78(TaskA1_8005DAB0 *arg0);
void func_80066980(Obj80066980 *arg0);
void func_8007C0F4(s16 arg0, u8 *arg1, s16 arg2, s16 arg3);
void func_800782C0(Sub80068A20 *arg0, s32 x, s32 y);
void func_800860D8();
void func_80086260(Obj80086260 *arg0);
u8 func_80091874(void);
void func_80091C7C(Obj80091C7C *arg0);
void func_800770B0(Obj80076FD8 *arg0);

void func_80091FB8(Obj80091904 *arg0);
void func_8009AC18(Task206 *arg0);
void func_800AE224(Task206 *arg0);
void func_800AEE74(Task206 *arg0);
void func_800B49BC(Task206 *arg0);
void func_800B5798(TaskA1_8004DEB0 *arg0);
void func_800B6010(Obj800B6010 *arg0);
s32 func_8002B424(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8002B464();
void func_8005C920(Obj8005C920 *arg0);
void func_8005CE34(Obj8005C920 *arg0);
void func_8005D6F8(Task206 *arg0);
void func_8005E6F4(Task206 *arg0);
void func_8005EAA4(Task206 *arg0);
void func_8008E3B4(Task206 *arg0);
Task206C *func_800B8880(void *arg0, void (*arg1)());
s32 func_80058B04(void);
void func_8005D68C(Task206 *arg0);
void func_8007DDD8(Task206 *arg0);
void func_8007C854(u8 arg0);
void func_8007C9E4(Obj8007C8F4 *arg0);
void func_80098EC4();
void func_800B6550(void);
void func_800AFAE0(Task206 *arg0);
void func_800B65B4(Task206 *arg0);
void func_800B78E0(Task206 *arg0);
void func_800C5498(Task206 *arg0);
void func_800C5504(Task206 *arg0);
void func_800C4CE8(Task206 *arg0);
void func_800C6E4C(u16 *arg0);
Task206 *func_800CA93C(void);
s32 func_8002F7CC(s32 arg0, s32 arg1, s32 arg2);
void func_8002B504(s32 arg0, Blk8B *arg1, s32 arg2, s32 arg3);
void func_800CAE94(s32 arg0);
void func_80017AD4(s32 arg0, s32 arg1);
void func_8001B104(u8 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80054AF0(u8 *arg0);
void func_800637A8(void);
void func_8005DAD8(Obj8005DAD8 *arg0);
void func_800781D8();
void func_8007DE4C(Task206 *arg0);
void func_8007DD00(Task206 *arg0);
Task206 *func_8007C6B0(u8 arg0);

void func_8005BEA8(Task206 *arg0);
Obj80066834 *func_80066C08(Task206 *arg0, void (*arg1)(), u8 *arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void func_80058700(s32 arg0);
void func_80064FAC(Task206 *arg0);
void func_8006600C(Obj80065F7C *arg0);
void func_800666B8(Obj80065F7C *arg0);
void func_80066A10(Obj80066980 *arg0);
void func_80068970();
void func_80068AE4(Task206 *arg0);
void func_80068BDC(Task206 *arg0);
void func_8007F500(Task206 *arg0);
void func_80068D7C(void);
void func_80082B6C(Obj80082B6C *arg0);
void func_80082530(void);
void func_8008E43C(Task206 *arg0);
void func_80097D2C(void);
Task206 *func_800990AC(void);
void func_80099BEC(Task206 *arg0);
void func_800A1060(void);
void func_8009CE8C(Task206C *arg0);
void func_800A104C(void);
void func_800A5074(void);
void func_800ACA88(Task206 *arg0);
void func_800AEF20(Task206 *arg0);
void func_800AFD60(Task206 *arg0);
void func_800AFDD8(Task206 *arg0);
void func_800B4BA0(Task206 *arg0);
void func_800BA2C8(Obj800B7ABC *arg0);
void func_800CAAA0(void);
void func_800CA9C0(Obj800CAAA0 *arg0);
Obj800BB93C *func_800BB93C(s32 arg0, u8 arg1);
void func_8007F610(void *arg0);
void func_80083E7C();
void func_800941A4(void);
Task206 *func_80094478(void);
void func_800AD1F4(Obj800AD1F4 *arg0);
void func_800B1658(Task206 *arg0);
void func_800B6A80();
void func_800C030C(Obj800C028C *arg0);
void func_800C0D14(u8 *arg0, u8 arg1);
void func_800C14AC(u8 (*arg0)[4][3]);
void func_800C0E7C(void);
void func_800C8AB4(Obj800C8AB4 *arg0);
void func_800CA280(Obj800CA280 *arg0);
void func_800CAB0C(void);
s32 func_80074840(u8 arg0);
u8 func_800A23F4(void);
void func_80057058(void);
void func_80057060(void);
void func_800593D8(Obj80059338 *arg0);
void func_8005A90C(Task206 *arg0);
void func_8005B348(Task206 *arg0);
void func_8005EE54(Task206 *arg0);
void func_80066DFC(Obj80066980 *arg0);
void func_80066FA4(Obj800594F8 *arg0);
void func_80075918(Task206 *arg0);
void func_8007B7A4(void);
void func_8007B830(void);
void func_80079FE8();
void func_8007F7AC(Obj800806B0 *arg0);
void func_8007FDD0(Task206B *arg0);
void func_800974E0(Task206 *arg0);
void func_80098364(void);
void func_80097E2C(Task206 *arg0);
void func_80063634();
void func_80099EAC(void);
void func_800A0FC4(void);
void func_800A01B4(Task206 *arg0);
void func_800A1D98(void);
void func_800A1380(Task206 *arg0);
void func_800A1748(Task206 *arg0);
void func_800A22C8(void);
Task206 *func_800A280C(void);
void func_800A5174(Task206 *arg0);
void func_800AAF30(Task206 *arg0);
void func_800ABEEC(Obj800ABEEC *arg0);
void func_800A24FC(void);
void func_800AF844(Task206 *arg0);
void func_800B6658(Task206 *arg0);
void func_800B6C5C(Task206B *arg0);
void func_800B7874(Obj800B7874 *arg0);
void func_800B79BC(Obj800B79BC *arg0);
void func_800BA994(Task206B *arg0);
void func_800BB108(Task206B *arg0);
void func_800C5C3C(void);
void func_800C4F0C(Task206 *arg0);
void func_800C4FB0(Obj800C4FB0 *arg0);
void func_800C5224(Task206 *arg0);
void func_800C542C(Task206 *arg0);
void func_800C7908(Task206B *arg0);
void func_80068FAC(void);
void func_80056B10(Task206 *arg0, s16 arg1, s16 arg2, s16 arg3);
void func_800AC3AC(Task206 *arg0);
void func_800AC7BC(Obj800AC7BC *arg0);
void func_800663C0(Obj80065F7C *arg0);
void func_8006904C(void);
void func_8008076C(Task206 *arg0);
void func_8008E53C(Task206 *arg0);
void func_8008FD74(Obj8008FD74 *arg0);
void func_80090ED8(Task206BB *arg0);
void func_80092898(Task206 *arg0);
void func_8009A31C(void);
void func_8009A738(Obj8009A738 *arg0);
void func_800A12DC(void);
void func_8009CE00(void);
void func_800633A4(void);
void func_800ACED0(Obj800ACED0 *arg0);
void func_800ACF10(Obj800ACF10 *arg0);
void func_800B69F8(void);
Task206B *func_800BB068(u8 *arg0);
void func_800BB1F4(Obj800BB6B4 *arg0);
void func_80058AB4(void);
void func_800C537C(Task206 *arg0);
void func_800C9D24(Task206B *arg0);
void func_80056364(Obj80056364 *arg0);
void func_80082464(void);
void func_8001FDB4();
void func_800216B4();
void func_8001FE04();
void func_80023A24();
void func_80023AB4();
void func_80023C94();
void func_80065060(Task206 *arg0);
void func_80080D08(Task206 *arg0);
void func_80080D90(void);
void func_8007C1C8(Task206B *arg0);
void func_80098A58(Task206 *arg0);
void func_80098B88(Task206 *arg0);
void func_800A5CF8(Task206 *arg0);
void func_800A5E28(Task206 *arg0);
void func_8005E49C(Task206 *arg0);
void func_8005E9A4(Task206 *arg0);
Obj800653F4 *func_800653F4(u8 *arg0, u8 *arg1, s16 arg2, u8 arg3);
void func_80068D2C(void);
void func_80077204(Obj80077204 *arg0);
void func_8007DB44(Task206 *arg0);
void func_80082AE4(u8 *arg0, u8 *arg1);
Task206 *func_800574E4(void (*arg0)(), Task206 *arg1);
void func_800AF538(Task206 *arg0);
void func_80068E6C(void);
void func_800B8960(Task206 *arg0);
void func_800655D0(TaskA1_8005DAB0 *arg0);
Task206C *func_80080BB4(s32 arg0);
void func_80093808(Obj80093808 *arg0);
void func_800B60EC(Obj800B6010 *arg0);
void func_80056674(Task206 *arg0);
void func_80058FC0(void *arg0);
void func_8005AAAC(Task206 *arg0);
void func_800662FC(Obj80065F7C *arg0);
void func_80068EBC(void);
void func_80068FFC(void);
void func_80068C8C(void);
void func_8009379C(Task206 *arg0);
void func_800AC2F8(void *arg0);
void func_800AC4B4(TaskA1_8004DEB0 *arg0);
void func_80058098(void);
void func_800B5BF8(u8 *arg0);
void func_800BDC54(Obj800C028C *arg0);
void func_800BFFA8(Obj800BB93C *arg0);
void func_80059338(Obj80059338 *arg0);
void func_800594F8(Obj800594F8 *arg0);
void func_800667D8(Obj800594F8 *arg0);
void func_80091324(Task206 *arg0);
void func_800AE42C(Task206 *arg0);
void func_800B4D38(Task206 *arg0);
void func_80066D5C(Obj80066980 *arg0);
void func_80064E58(u8 *arg0, s16 arg1, s16 arg2);
void func_8008CF1C(Task206 *arg0);
void func_800900E8(Obj8008FFAC *arg0);
Task206 *func_80056CB0(Task206 *arg0, s16 arg1);
void func_80058828(void);
void func_8005883C(void);
void func_80058850(void);
void func_8005F140(Obj8005B7C0 *arg0);
void func_8005EC98(u8 *arg0, u8 *arg1);
void func_8005E5F4(Task206 *arg0);
void func_80029B24();
void func_80029BB4();
s32 func_80074C78(void);
void func_8007B094(TaskA1_80068A20 *arg0);
u8 * func_8007B140();
void func_8007B70C(TaskA1_800ADB40 *arg0);
void func_8007C364(BlkA1_80068A20 *arg0, s16 x, s16 y, s16 z, s32 *col, s32 zoom);
void func_80090FD8();
void func_80090FD8(void);
void func_8008E680(Obj8008E680 *arg0);
Obj8009AB48 *func_8009AB48(void);
Task206 *func_8009CF4C(void);
void func_8009FC70(Task206 *arg0);
void func_8009FCA4(void);
void func_8009FF80(Task206 *arg0);
void func_800A16A4(void);
void func_800A33E4(s32 arg0);
void func_800A3640(Task206 *arg0);
void func_800AE2C0(Task206 *arg0);
void func_800B1E98(Task206 *arg0);
void func_800B83C8(Obj800B83C8 *arg0);
void func_800CA8D4(Task206 *arg0);
void func_8005B7C0(Obj8005B7C0 *arg0);
void func_800556A0(Obj8005623C *arg0);
void func_80055798(Task206 *arg0);
Task206 *func_80056744(s16 arg0, s16 arg1, s8 arg2);
void func_8005C668(Task206 *arg0);
void func_8005C820(Task206 *arg0);
void func_8005CD34(Task206 *arg0);
void func_8006716C(Task206 *arg0);
void func_80074FA4(Task206 *arg0);
void func_80077EAC(u32 *arg0);
Obj8007B8BC *func_8007B8BC(void *arg0);
void func_8007BA50(void);
Obj8007BAD4 *func_8007BAD4(void *arg0);
void func_8007BBE0(void *arg0);
void func_8007BDBC(void *arg0);
void func_8007C1F4(Obj8007C1F4 *arg0);
void func_80079588(TaskA1_80068A20 *arg0);
void func_80079B70(Obj80079B70 *arg0);
s32 func_80079BE0(TaskA1_80068A20 *arg0);
void func_80079E14(TaskA1_80068A20 *arg0);
void func_80079F4C(Obj80079FE8 *arg0);
Task206 *func_8007BC94(s16 arg0);
void func_8008D21C(Obj8008D21C *arg0, s32 arg1, u8 a, u8 b);
void func_8008D5BC(Obj8008D21C *arg0, s32 arg1, u8 a, u8 b);
void func_800956D4(Task206 *arg0);
void func_80097D40(void);
Task206 *func_80098984(void);
Task206 *func_80098AB4(void);
void func_80098BE4(void);
void func_80098CA4(void);
void func_800AD700(void);
void func_800AEB94(Task206 *arg0);
void func_800AEC44(Task206 *arg0);
void func_800AEC98(Task206 *arg0);
void func_80064D8C(u8 *arg0, s16 arg1, s16 arg2);
void func_800B59C8(Task206 *arg0);
void func_800554F4(Task206 *arg0);
Obj800927E8 *func_80056564(s16 arg0, s16 arg1, s16 arg2, u16 arg3, s32 arg4, s32 arg5, s16 arg6);
void func_8005623C(Obj8005623C *arg0);
void func_80056A50(Task206H *arg0);
void func_80056C88(Task206 *arg0);
void func_80056FAC(s8 arg0);
Task206 *func_80057068(s16 arg0);
void func_80057114(Task206 *arg0);
void func_8006354C(void);
void func_800675CC(u8 arg0);
void func_8006778C(u8 arg0);
void func_8006798C(u8 arg0);
void func_80099048(void);
void func_8005B0FC(Task206 *arg0);
void func_8005B18C(Task206 *arg0);
void func_8005B250(Task206 *arg0);
void func_8005D464(Obj8005D464 *arg0);
void func_8005DA2C(Obj8005DA2C *arg0);
void func_8005C4A8(Obj8005D2D0 *arg0);
void func_8005C6AC(TaskA1_8004DEB0 *arg0);
void func_8005CBC0(TaskA1_8004DEB0 *arg0);
void func_8005D2D0(Obj8005D2D0 *arg0);
void func_8005D280(Obj8005D280 *arg0);
u8 func_80073424();
void func_80081E20(void);
void func_800822B0(void);
void func_8005D928(Task206 *arg0);
void func_8005D9AC(Task206 *arg0);
void func_8005BDA0(Task206 *arg0);
void func_8005BE24(Task206 *arg0);
void func_8005DCC4(Task206 *arg0);
void func_8005DD48(Task206 *arg0);
void func_800C1A78(u8 port);
s32 func_800C2C78(u8 port);
void func_8005E3DC(Task206 *arg0);
void func_8005E4E0(TaskA1_8004DEB0 *arg0);
void func_8005E8C8(Obj8005E8C8 *arg0);
u8 func_800C209C();
void func_800657F8(Obj800657F8 *arg0);
void func_80065CA0(Obj800657F8 *arg0);
void func_80066194(Obj800594F8 *arg0);
void func_80066BAC(Obj800594F8 *arg0);
void func_80017714();
void func_80017724();
void func_80075860(Task206 *arg0);
void func_80075960(Obj800AF038 *arg0);
void func_80076FD8(Obj80076FD8 *arg0);
void func_8007B3F4(Obj8007B3F4 *arg0);
void func_8007601C(Task206 *arg0);
void func_80076E34(Task206 *arg0);
void func_80078B44(TaskA1_80068A20 *arg0);
void func_8007B448(void);
void func_8007B4D4(void *arg0);
TaskA1_800ADB40 *func_8007B5F8(TaskA1_80068A20 *arg0, s16 arg1);
void func_80078410(TaskA1_80068A20 *env);
void func_8007A338(TaskA1_80068A20 *arg0, s16 fill);
void func_8007A7BC(TaskA1_80068A20 *arg0, s16 fill);
void func_8007AAD0(TaskA1_80068A20 *arg0, s16 fill);
void func_8007ADD8(TaskA1_80068A20 *arg0, s16 fill);

Task206 *func_80089858(u8 arg0);
void func_80083AA8(void);
Task206 *func_8008996C();
void func_800897E4(Task206 *arg0);
void func_80089CB4(Obj80089CB4 *arg0);
void func_80089D7C(Task206 *arg0);
void func_8008A6D0(Task206 *arg0);
void func_8008A748(Task206 *arg0);
void func_8008A82C(Task206 *arg0);
void func_8008A910(Task206 *arg0);
void func_8008B034(Task206 *arg0);
void func_8008B800(Task206 *arg0);
void func_8008B900(Task206 *arg0);
Task206 *func_8008CB28(Task206 *arg0);
TaskA1_8004DEB0 * func_8008CFFC();
TaskA1_8004DEB0 *func_8008D3AC(u8 *arg0);
void func_8008D918(s16 arg0, s16 arg1, s16 arg2);
Task206 *func_8008DA5C(u16 type, void *arg1, s16 flags);
void func_8008DCB4(Task206 *arg0);
void func_8008E348(Task206 *arg0);
void func_8008E480(Obj8008FD74 *arg0);
void func_8008E70C(void);
void func_8008FF18(Task206 *arg0);
u8 func_80091798(u8 arg0);
u8 func_800917E8(u8 arg0);
u8 func_800918B4(u8 arg0);
void func_80091B78(Task206 *arg0);
void func_80091BF0(Obj80091904 *arg0);
u8 func_80093CC8(void);
void func_80094290(void);
s32 func_800942BC(void);
void func_80094C8C(Task206 *arg0);
void func_80095860(void);
void func_80094B08(void);
void func_80095058(u8 arg0, u8 arg1);
void func_800950C0(u8 arg0, u8 arg1);
void func_80095440(Task206 *arg0);
void func_80095A10(u8 *arg0);
void func_800984D4(void);
void func_80098664(void);
void func_800987F4(void);
void func_8009588C(u8 *buf);
void func_80095AEC(s32 arg0);
void func_800961A4(Task206 *arg0);
void func_80097DE4(u8 *dst, u8 *src);
void func_80098E08(void);
void func_8009C4EC(void);
void func_800A017C(void);
void func_800A0F7C(void);
void func_800A26B8(void);
void func_800A26E4(void);
void func_800A2DA0(Task206 *arg0);
void func_800A333C(Task206 *arg0);
Task206 *func_800A353C();
Task206 *func_800A3E80(void);
void func_800A5088(void);
Task206 *func_800A5C24(void);
Task206 *func_800A5D54(void);
void func_800A5E84(void);
void func_800A5F44(void);
void func_800A3448(Task206 *arg0, u8 *arg1, s32 arg2);
void func_800A3AA0(u8 *arg0);
void func_800A5A94(void);
void func_800A391C(u8 *buf);
void func_800A3B7C(s32 arg0);
void func_800A4238(Task206 *arg0);
void func_800A29C0(void);
void func_800A2CE4(u8 arg0, u8 arg1);
void func_800A2D3C(u8 arg0, u8 arg1);
void func_800A512C(u8 *dst, u8 *src);
void func_800A7B80(void);
void func_800AB2FC(Obj800AB2FC *arg0);
void func_800AB4F0(Task206 *arg0);
void func_800631FC(void);
void func_800ACE14(void);
void func_800B0CB4(void);
void func_800BA854(void);
extern Blk8004B5A0 D_8004B5A0;
extern u8 D_800D5A08[];
extern u8 D_800D5A14[];
extern u8 D_800CE0D0[];
extern u8 D_800CE004[];
extern RECT D_8019E908;
extern s32 D_801FBE40[];
extern s32 D_801FBE20[];
extern RECT D_800CBE3C;
extern RECT D_800CBE44;
extern u8 D_8004B686;
void func_800AC820(Task206 *arg0);
void func_800AC8E8(Task206 *arg0);
void func_800AFE28(void *arg0);
s32 func_800B0A04(void);
void func_800B6430(void);
void func_800B53C8(Task206 *arg0);
void func_800B541C(Task206 *arg0);
void func_800B5604(Task206 *arg0);
void func_800B63D0(Obj800657F8 *arg0);
void func_800B6884(Task206 *arg0);
void func_800B7228(Obj800B7228 *arg0);
void func_800B77C8(Obj800B7290 *arg0);
void func_800B7910(Obj800B7290 *arg0);
void func_800B7A34(Obj800B7ABC *arg0);
void func_800B7E70(Obj800B7ABC *arg0);
Task206 *func_800B8298(u8 arg0, Obj800B7290 *arg1, void (*arg2)());
void func_800B9E2C(Obj800B7ABC *arg0);
void func_800B7E2C(Task206 *arg0);
void func_800B8684(Obj800B83C8 *arg0);
void func_800B8768();
void func_800BA608(Task206 *arg0);
s32 func_8002B524();
s32 func_800C276C();
s32 func_800C413C();
s32 func_800C4970();
u8 func_8007155C();
void func_800664F8();
void func_80029B84(MATRIX *m);

/* @decls (tools/portlib.py) */
void func_80057CB0(s16 arg0, s16 arg1);
u32 *func_800585BC(s16 arg0, s16 arg1);
void func_80057DD0(u32 *addr);
void func_800583F8(u32 *arg0);
void func_8005801C();
void func_80057C34(s32 arg0);
void func_80058294();
extern SndBank D_801D0B00;
void func_80021144(s16 seq);
void func_8001CE60(s16 seq);
void func_80027AF4(s16 vab);
void func_80021A04(s32 mode);
void func_8002B4B4(void);
void func_8002B4C4(void);
void func_8005842C(void);
extern s32 D_801FBB00[];
extern Buf801D1500 D_801D1500_s[2];
void func_80011F94(DrawEnvPsx *env, s32 x, s32 y, s32 w, s32 h);
void func_8007EEAC(Obj8007EEAC *arg0);
TaskA1_80068A20 *func_80074DFC(s32 arg0, s32 arg1);
extern CdRq206 *D_80043FEC[];
extern CdRq206 D_80043CE8[16];
extern Sys80043C70 D_80043C70_s;
extern s32 D_801D0B28[];
s32 func_800584B4(s32 arg0);
s32 func_80019B44(Obj80051138 *arg0, s32 arg1);
s32 func_800583A0(s32 arg0);
void func_8005851C(u8 *arg0, u32 *arg1, s32 arg2);
void func_80015FD0();
s32 func_80017E00(s32 arg0, u8 *arg1, s32 arg2);
s32 func_8001ABB4(s32 arg0, u32 *arg1, s32 arg2);
s32 func_8001AD50(s32 arg0, u8 *arg1);
s32 func_800162A4(s32 arg0, s32 arg1);
void func_80016A58(u16 arg0, u16 arg1, u32 *arg2);
s32 func_800161D0(s32 arg0, s32 arg1, Obj800513F0 *arg2);
void func_80058A34(u32 *arg0);
void func_80058A68(void);
void func_80058DD8(u8 *arg0, s32 arg1);
void func_80058EA8(u8 *arg0, s32 arg1);
extern u8 D_800CBEB0[];
Obj80056EF4 *func_800647B8(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern u8 D_800CBEBC[];
void func_80065244(void);
extern u8 D_800CBEE0[];
void func_8002C634(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80065D00(s16 arg0, s16 arg1, s16 arg2);
extern u8 D_800CBEE8[];
void func_8002C81C(u8 *, s32, s32);
extern u8 D_800CBEF0[];
extern u8 D_800CBEF8[];
void func_80065DD4(s16 arg0, s16 arg1, s16 arg2);
extern u8 D_800CBF00[];
extern u8 D_800CBF08[];
extern u8 D_800CBF10[];
void func_80067EF0(s16 x, s16 kind, s16 dx, s16 dy, s32 ox, s32 oy);
extern u32 D_8019E950[];
void func_8002C7BC(u8 *arg0, u32 *arg1);
void func_8002C75C(RECT *rect, u32 *p);
void func_80069D84(DrawEnv201 *env, SVECTOR *c);
void func_8006A4DC(DrawEnv201 *env, SVECTOR *c);
void func_8006A828(DrawEnv201 *env, SVECTOR *c);
void func_8006AB74(DrawEnv201 *env, SVECTOR *c);
void func_8006B1B0(DrawEnv201 *env, SVECTOR *c);
void func_8006B500(DrawEnv201 *env, SVECTOR *c);
void func_8006B850(DrawEnv201 *env, SVECTOR *c);
void func_8006C748(DrawEnv201 *env, SVECTOR *c);
void func_8006CEAC(DrawEnv201 *env, SVECTOR *c);
void func_8006D1FC(DrawEnv201 *env, SVECTOR *c);
void func_8006D934(DrawEnv201 *env, SVECTOR *c);
void func_80070100(u32 *arg0);
void func_80074994();
s32 func_80070F70(u8 *arg0);
void func_800177F0(void);
void func_800176F4(void);
void func_80074820(u32 *arg0);
void func_80017828(u32 *arg0);
void func_80074DC0(void);
extern u8 D_800CD3B4[];
extern Obj8004DEB0 D_801D0BA0;
void func_8007808C(TaskA1_8004DEB0 *arg0);
s32 func_80078378(Sub80068A20 *arg0, s16 arg1, s16 arg2);
void func_8007B3C0();
extern u8 D_800CD524[];
void func_8007C654(void);
void func_80080D60(Obj8004DEB0 *arg0);
void func_800811AC();
void func_8008118C(u32 *arg0);
void func_80082014(void);
void func_80081E48(void);
void func_800833F0(u8 *arg0, s32 arg1);
void func_800834F8(u8 *arg0, s32 arg1);
s32 func_8008859C(s32 arg0);
extern u32 D_8004B530[];
extern u32 D_8004B518[];
extern u32 D_8004B508[];
extern u32 D_8004B510[];
extern u32 D_8004B560[];
extern u32 D_8004B538[];
extern u32 D_8004B550[];
void func_8008B214(Obj8004DEB0 *arg0);
extern u8 D_800CD838[];
Obj80056EF4 *func_8006527C(s32 arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);
extern u8 D_800CD88C[];
void func_8008D754(void *arg0);
void func_8008DDF4();
extern u8 D_800CD910[];
extern u8 D_800CD91C[];
extern u8 D_800CD928[];
extern u8 D_800CD934[];
extern u8 D_800CD940[];
extern u8 D_800CD94C[];
extern u8 D_800CD958[];
void func_8008E7F8(u8 *arg0);
u8 func_8008EA94(Elem80081260 *arg0);
void func_8008EAC4(void);
extern u8 *D_800CDA50[];
Obj80056EF4 *func_80064868(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8008EB44(void);
extern u8 *D_800CDA64[];
void func_80091CE0(u8 *arg0, s32 arg1);
void func_800928AC(u8 arg0, u8 *arg1, s32 arg2);
void func_8009580C(Obj8004DEB0 *arg0);
void func_80097CA8(void);
void func_800A7BB4(s32 arg0);
void func_80067000(void);
void func_8009590C(u32 *addr, s16 x, s16 y, s16 cx, s16 cy);
void func_80097308(Obj8004DEB0 *arg0);
Obj8004DEB0 *func_80064348(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80097C68(Obj8004DEB0 *arg0);
void func_80097D34(Obj8004DEB0 *arg0);
void func_800982B8(Obj8004DEB0 *arg0);
void func_80098358(Obj8004DEB0 *arg0);
void func_800984C8(Obj8004DEB0 *arg0);
void func_80098624(Obj8004DEB0 *arg0);
void func_800987B4(Obj8004DEB0 *arg0);
void func_80098944(Obj8004DEB0 *arg0);
void func_80098AA8(Obj8004DEB0 *arg0);
void func_80098BD8(Obj8004DEB0 *arg0);
void func_80098C98(Obj8004DEB0 *arg0);
void func_80098D70(Obj8004DEB0 *arg0);
s16 func_800996AC(s8 arg0, s8 arg1);
extern Tab10 D_800530C4;
void func_8009A3FC(u8 arg0, u8 arg1);
void func_80064CC0(u8 *arg0, s32 arg1, s32 arg2);
void func_8009AB08(Obj8004DEB0 *arg0);
void func_8009B61C(u8 arg0, u8 arg1, u8 arg2);
s32 func_8009B488(u8 arg0, u8 arg1);
void func_8009B044(s32 arg0, u8 *arg1);
void func_8009C4AC(Obj8004DEB0 *arg0);
void func_8009C5F4(Obj8004DEB0 *arg0);
void func_8009CF0C(Obj8004DEB0 *arg0);
s16 func_800589DC(void);
void func_80058864(void);
void func_8009D024(s32 arg0, u8 *arg1);
void func_8009FC98(Obj8004DEB0 *arg0);
void func_8009FFA8(Obj8004DEB0 *arg0);
void func_800A0D14(Obj8004DEB0 *arg0);
void func_800A0F84(Obj8004DEB0 *arg0);
void func_800A1054(Obj8004DEB0 *arg0);
void func_800A12D0(Obj8004DEB0 *arg0);
void func_800A1698(Obj8004DEB0 *arg0);
void func_800A1D8C(Obj8004DEB0 *arg0);
void func_800A1EF4(Obj8004DEB0 *arg0);
void func_800A38DC(Obj8004DEB0 *arg0);
void func_800A399C(u32 *addr, s16 x, s16 y, s16 cx, s16 cy);
void func_800A4FAC(Obj8004DEB0 *arg0);
void func_800A507C(Obj8004DEB0 *arg0);
void func_800A56C8(Obj8004DEB0 *arg0);
void func_800A5768(Obj8004DEB0 *arg0);
void func_800A58C4(Obj8004DEB0 *arg0);
void func_800A5A54(Obj8004DEB0 *arg0);
void func_800A5BE4(Obj8004DEB0 *arg0);
void func_800A5D48(Obj8004DEB0 *arg0);
void func_800A5E78(Obj8004DEB0 *arg0);
void func_800A5F38(Obj8004DEB0 *arg0);
void func_800A6010(Obj8004DEB0 *arg0);
void func_800ACDC0();
s32 func_800ACD7C(void);
void func_800ACDEC();
void func_800AD63C(u8 *arg0, u16 arg1);
void func_800AFB74(u32 *arg0);
void func_800AF094(Task206 *arg0);
void func_800AFC18(u32 *arg0);
void func_800AFCBC(u32 *arg0);
void func_800B220C(u8 *arg0, u16 arg1);
void func_800B4804();
void func_80057B28(s32 arg0);
Obj8004DEB0 *func_80057554(s32 arg0);
void func_800B69B8(Obj8004DEB0 *arg0);
s32 func_800BDE88(u16 arg0);
void func_800CABF8(s32 arg0);
void func_8002A924(void);
void func_800CAEB8(s32 arg0);
u32 *func_8002BF04(s32 arg0);
void func_8002C4B0(s32 arg0);
void func_8009FD60(Task206 *arg0);
void func_800A4FEC(void);
void func_800A2770(Obj800C4C60 *arg0);
void func_800B6E14(Obj800B7290 *arg0);
void func_80075354();
void func_8005DF44();
void func_80075354(TaskA1_80068A20 *arg0);
void func_8008AC78(Obj8008AC78 *arg0);
void func_8008DFA4(Obj8008DFA4 *arg0);
void func_8009C5EC(void);
void func_800A3714(Task206 *arg0);
void func_800AF888(Obj800AF888 *arg0);
void func_800AFA00(Task206 *arg0);
void func_800AFB94(Task206 *arg0);
void func_800B16F8(Task206 *arg0);
void func_800B1CE8(TaskA1_8008E70C *arg0);
void func_800B7388(Task206 *arg0);
void func_800BC830(Task206 *arg0);
void func_800BE468(void);
extern u8 D_800D59C0[];
extern u8 D_800D59CC[];
extern u8 D_800D59E4[];
extern u8 D_800D5C7C[];
extern u8 D_800D5C80[];
extern u8 D_800D5C9C[];
extern u8 D_800D5C5C[];
extern u8 D_800D5C68[];
extern u8 D_8003EAD5;
void func_800BC514(Obj800BC514 *arg0);
void func_800BC690();
void func_800BC78C(Task206 *arg0);
void func_800C4D2C(Obj800C4C60 *arg0);
Task206 *func_8007F714(void);
Obj8007EFCC *func_8008A1E8(void);
void func_800AEFE8(Task206 *arg0);
void func_800B5A14(Task206 *arg0);
Obj8008B110 *func_8008B110(Task206 *arg0, s32 arg1);
Obj8008A9F4 *func_8008A9F4(Task206 *arg0, s32 arg1);
void func_80092794(Obj8007EEAC *arg0);
Obj80091610 *func_80091610(Task206 *arg0, void (*arg1)());
Task206 *func_80092B44(void *arg0, void (*arg1)());
void func_8009C540(Task206 *arg0);
void func_8009FCF8(Task206 *arg0);
void func_800A003C(Task206 *arg0);
void func_800A0DA8(Task206 *arg0);
void func_800A42C8(Task206 *arg0);
Task206 *func_800A56D4(void);
void func_800A431C(Task206 *arg0);
void func_800A57C8(Task206 *arg0);
void func_800A5958(Task206 *arg0);
void func_800A5AE8(Task206 *arg0);
void func_800AC93C(Obj800AC93C *arg0);
void func_800AECEC(Task206 *arg0);
void func_800B5470(Obj800B5470 *arg0);
void func_800B5594(Task206 *arg0);
void func_80074D68(void);
extern s32 D_8019E9F4;
extern s32 D_8019E9F8;
extern s32 D_8019E9FC;
extern s32 D_8019EA00;
void func_800B3C10(Task206 *arg0);
void func_800B3C6C(Obj800B5DF0 *arg0);
extern u8 D_800CE15C[];
void func_800A58BC(void);
extern u8 D_800CE168[];
void func_800A5A4C(void);
extern u8 D_800CE174[];
void func_800A5BDC(void);
void func_8008D7E4(Task206B *arg0);
void func_800C0120(Obj800C028C *arg0);
void func_800C028C(Obj800C028C *arg0);
void func_800C0A68(Task206 *arg0);

u32 *func_80055098(void);
void func_800CB2B8(s32 arg0, s32 arg1);
void func_8001B194(s32 arg0);

typedef struct Sub800642B0 {
    s16 _pad0[4];
    s16 unk8;
    s16 unkA;
    u8 _padC[0x2];
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Sub800642B0;

typedef struct Obj800642B0 {
    TASK_HEAD
    Sub800642B0 unk80;
} Obj800642B0;

/* func_80054A1C's block (D_800CB638) as the movie decoder's environment (AC1's DecEnv, rearranged): the VLC
   buffers at 0x1C, the image buffers at 0x24, the two frame origins at 0x2C, the VLC buffer in use at 0x3C, the
   image buffer at 0x40, the origin at 0x44, the slice at 0x48, done at 0x50, the frame number at 0x5A, the
   mode at 0x60 (1: 24-bit). */
typedef struct Dec206 {
    CdLoc4 loc;
    Obj80051138 cd;
    s32 vlcbuf[2];
    s32 imgbuf[2];
    RECT rect[2];
    volatile s32 vlcid;
    volatile s32 imgid;
    volatile s32 rectid;
    RECT slice;
    s32 isdone;
    s32 ring;
    s16 unk58;
    u16 frame;
    s32 unk5C;
    u8 mode;
} Dec206;
extern Dec206 *D_800CB638_d;
s32 func_8001B284(u32 **addr, StHeader **sector);
extern s32 D_800CB640;
extern s32 D_800CB644;
extern s32 D_800E77FC;
extern s16 D_800E7800;
extern s32 D_8004B7BC;
void func_8001B364(void);
void func_800CADD8(s32 arg0, s32 arg1);

/* The key configuration at 0x8004B568: the twelve key words, then six bytes (func_800B69F8). */
typedef struct KeyCfg206 {
    Blk30 keys;
    u8 unk30;
    u8 unk31;
    u8 unk32;
    u8 unk33;
    u8 unk34;
    u8 unk35;
} KeyCfg206;
extern KeyCfg206 D_8004B568_k;
extern Blk30 D_800D5860;
/* main's sound block at 0x800441D8 (main.h's SndBlk800441D8): the volumes at 0x28 and 0x2A. */
typedef struct SndVol206 {
    u8 _pad0[0x28];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
} SndVol206;
extern SndVol206 D_800441D8_m;
extern u8 D_80052408[];
void func_8002C0E4(void *p, s32 c, s32 n);

extern u32 D_8019E910[];

/* The 0x24-byte settings record at 0x890 of a save record (func_800C6730 copies it whole, func_800C6AA0 sets
   the defaults): sixteen bytes, two halfwords, eight byte pairs. */
typedef struct Cfg206 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    s16 unk10;
    s16 unk12;
    u8 unk14[8][2];
} Cfg206;

s32 func_80035C78(s32 arg0);
void func_80033B50(s32 arg0, s32 *arg1, s32 *arg2);
s32 func_80035828(s32 arg0);
s32 func_800356F8(s32 arg0, s32 arg1, s32 arg2);

/* The two frame buffers with the buffer id and the primitive cursor after them (AC1's D_801EF6C8/D_801EF6CC). */
typedef struct Gfx206 {
    Buf801D1500 buf[2];
    u8 id;
    u8 _pad288B1[0x3];
    u8 *cursor;
} Gfx206;
extern Gfx206 D_801D1500_g;
/* A drawing task as AC1's DrawEnv201 in MOA's layout: the depth at 0x14, the two order tables at 0x1C. */
typedef struct Env206 {
    u8 _pad0[0x14];
    u16 depth;
    u8 _pad16[0x6];
    u32 *ot[2];
} Env206;
s32 func_8002D384(DR_MODE *dm, s32 dfe, s32 dtd, s32 tpage, RECT *tw);
void func_8006FE44(Env206 *env);
void func_8006E06C(Env206 *env, SVECTOR *pts, u16 *tex);
s32 func_8002F194(void *p0, void *p1);
extern SVECTOR D_800CE1D4;
extern CVECTOR D_800CBFFC;

extern u8 D_800CB720[];
extern u8 D_80044121_a[];  /* D_80044121 as an array, for retail's order against task stores */
extern u8 D_80036FB0_a[];  /* D_80036FB0 as an array */
extern s32 D_801B1CDC_a[];  /* D_801B1CDC as an array, for retail's order against task stores */

/* func_800ABCD8's task: two sprites at 0x88, four at 0x90, a frame counter at 0xA0 (func_800AC19C's fade). */
typedef struct Sub800ABCD8 {
    u8 _pad0[0x8];
    SprRgb *unk8[2];
    SprRgb *unk10[4];
    s32 unk20;
} Sub800ABCD8;

typedef struct Obj800ABCD8 {
    TASK_HEAD
    Sub800ABCD8 unk80;
} Obj800ABCD8;
void func_800ABDD4(Obj800B79BC *arg0);

extern u8 D_80045940[];
extern u8 D_8003EAD8[];
extern u8 D_8004AB18[];
extern u8 D_8003EAFC[];
extern u8 D_8004AB3C[];
u8 func_8007E164(u8 *arg0, u8 *arg1);
void func_800B2D7C(Task206C *arg0);
void func_800B2E90(Task206C *arg0);

void func_800BA9B8(Obj800BB93C *arg0);
void func_800C5908(void);

extern void (*D_800CB9B0[])();

/* func_8007B964's pointer task (func_8007B8BC's): its position at 0x82/0x84, the task whose grid step it reads
   (byte 0x88) at 0x88. */
typedef struct Grid206 {
    TASK_HEAD
    u8 _pad80[0x8];
    u8 unk88;
} Grid206;

typedef struct Sub8007B964 {
    u8 _pad0[0x2];
    s16 unk2;
    s16 unk4;
    u8 _pad6[0x2];
    Grid206 *unk8;
} Sub8007B964;

typedef struct Obj8007B964 {
    TASK_HEAD
    Sub8007B964 unk80;
} Obj8007B964;
void func_8007B964(Obj8007B964 *arg0);
extern u8 D_800CD2A0[];
extern u8 D_800CD2B8[];
extern u8 D_800CD2C4[];

extern s32 D_8004400C;
s32 func_8002B4F4(s32 fd, void *buf, s32 n);

extern u8 D_8003EAD4;
extern u8 D_8003EA7C;

/* main's pad settings at 0x800453E8 as func_800B6A80 sets them from the key configuration: a flag at bit 21 of
   the first word (vibration), the twelve key codes as halfwords from 0x3E. */
typedef struct Pad206 {
    u32 _b0 : 21;
    u32 unk0_21 : 1;
    u32 _b22 : 10;
    u8 _pad4[0x3A];
    u16 unk3E;
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u16 unk46;
    u16 unk48;
    u16 unk4A;
    u16 unk4C;
    u16 unk4E;
    u16 unk50;
    u16 unk52;
    u16 unk54;
} Pad206;
extern Pad206 D_800453E8_p;
/* The two pad records at 0x800453E8, 0x3A0 bytes apart (func_800B6430 swaps their keys and flag). */
typedef struct PadRec206 {
    Pad206 p;
    u8 _pad58[0x3A0 - 0x58];
} PadRec206;
extern PadRec206 D_800453E8_r[2];
extern u8 D_801D0AFC;
extern u8 D_8003EA93;

void func_800C4E74(Task206 *arg0);
void func_800C4FF8(Task206 *arg0);

/* menu1: the TMD packet drivers (tables D_800CB8C8/D_800CB934, AC1's D_800B6FDC): projected
   positions and depths one word past D_801B0E7C/D_801FAEFC. */
extern s32 D_801B0E80[];
extern s32 D_801FAF00[];
extern CVECTOR D_800CB914;
extern CVECTOR D_800CB918;
extern CVECTOR D_800CB91C;
extern CVECTOR D_800CB920;
extern CVECTOR D_800CB924;
extern CVECTOR D_800CB928;
extern CVECTOR D_800CB92C;
extern CVECTOR D_800CB930;
extern CVECTOR D_800CB980;
extern SVECTOR D_800CB984;
void func_8002C054(s32 code) __attribute__((noreturn)); /* exit */
/* The paint palette's task (func_800787F8): the selected colour at 0x8A, the drawing task at 0x9C. */
typedef struct Obj800787F8 {
    TASK_HEAD
    u8 _pad80[0xA];
    u8 unk8A;
    u8 _pad8B[0x11];
    Env206 *unk9C;
} Obj800787F8;
void func_800787F8(Obj800787F8 *env);
extern u8 D_800D5824[];
extern u8 D_801FBEA8[4][4];
extern Obj80056EF4 *D_801FBEB8;

/* menu4: a memory card's directory as func_800C32A4 reads it (one per port, 0x8A0 bytes): AC1's CardDir201 with a
   word at 8 and 0x10 bytes after the saves. */
typedef struct CardDir800C32A4 {
    u32 used;
    s32 nfiles;
    s32 unk8;
    s32 nsaves;
    CardFile201 files[16];
    CardFile201 saves[16];
    u8 _pad890[0x10];
} CardDir800C32A4;
extern CardDir800C32A4 D_801F9DB8[];
extern const s32 D_80054070[];
extern const s32 D_80054084_w[];
extern const s32 D_800540E8_w[];
extern const s32 D_800540F0_w[];
void *memcpy(void *dst, const void *src, u32 n);
Dir201 *func_8002B6D4(char *pat, Dir201 *dir);
Dir201 *func_8002B534(Dir201 *dir);

/* menu4: a save's title and its byte at 0x198, as func_800C3E3C reads them from the card (0x2C bytes each). */
typedef struct Save800C3E3C {
    u8 title[0x24];
    s16 unk24;
    s16 unk26;
    s32 unk28;
} Save800C3E3C;
extern Save800C3E3C D_801FBB78[];
s32 func_8002C094(void *dst, char *src);
s32 func_8002B4D4(void *name, s32 mode);
void func_8002B514(s32 fd);

extern u8 D_800CBA0C[];
extern s16 D_800CBA18;
extern u8 D_800CBA1C[];
extern u8 D_800CBC1C[];
extern s16 D_800CBC28;
extern u8 D_800CBC2C[];

s16 func_8001D364(u32 *seq, s16 vab); /* SsSeqOpen */
void func_8001F7D4(s16 seq, s32 mode, s32 count); /* SsSeqPlay */
extern u8 D_8004B59A_a[];  /* D_8004B59A as an array, for retail's order against an array store */


extern MATRIX D_800CE2A0;
extern CVECTOR D_800CE1DC;
extern u8 D_801B1CE0;
extern SprDesc201 D_800CBFF0;
void func_80029B84(MATRIX *m); /* SetColorMatrix */
void func_80069B7C(Env206 *env);

/* A HUD element's drawing task (AC1's DrawEnv201 with MOA's layout): the state at 0x08, the sprite at 0x0C, the depth
   at 0x14, the two order tables at 0x1C, the matrix at 0x24, the position at 0x4C, the gauge level at 0x80 (func_8006E5B4), a colour at 0x18. */
typedef struct HudEnv206 {
    u8 _pad0[0x8];
    u16 state;
    u8 _padA[0x2];
    SprDesc201 *desc;
    u8 _pad10[0x4];
    u16 depth;
    u16 mode;
    u8 rgb[3];
    u8 _pad1B;
    u32 *ot[2];
    MATRIX m;
    u8 _pad44[0x8];
    s32 x;
    s32 y;
    u8 _pad54[0x2C];
    union {
        HudView201 view;
        HudWin201 win;
    } u;
} HudEnv206;
/* The two frame buffers' HUD frame layouts (AC1's D_801BCE88), at 0x70 in each 0x14458-byte buffer. */
typedef struct HudBuf206 {
    u8 _pad0[0x70];
    HudFrame201 f[10];
    u8 _pad458[0x14458 - 0x458];
} HudBuf206;
/* D_801D1500 as Gfx206 with the HUD frame layouts: the id and cursor through the same symbol as the layouts. */
typedef struct Hud206 {
    HudBuf206 buf[2];
    u8 id;
    u8 _pad288B1[0x3];
    u8 *cursor;
} Hud206;
extern Hud206 D_801D1500_h;
extern CVECTOR D_800CC008;
extern CVECTOR D_800CC00C;

void func_8002D23C(DR_TWIN *p, RECT *tw); /* SetTexWindow */
void func_8002D274(DR_AREA *p, RECT *r); /* SetDrawArea */
extern CVECTOR D_800CBFC4;
extern RECT D_800CBFC8[2];
extern CVECTOR D_800CBFD8;
extern CVECTOR D_800CBFDC;
extern RECT D_800CBFE0[2];

/* menu1: the HUD window tasks of func_80063B54/func_80063EF4/func_80064348 (AC1's HudWinTask, data at 0x80):
   the rectangle, sprite and palette, the frame layout, a counter, the target rectangle. */
typedef struct WinRect206 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 spr;
    s16 pal;
    s16 idx;
    s16 unkE;
    s16 tx;
    s16 ty;
    s16 tw;
    s16 th;
} WinRect206;
typedef struct WinTask206 {
    TASK_HEAD
    WinRect206 unk80;
} WinTask206;
void func_800642B0(Obj800642B0 *arg0);
void func_800646E8(Obj800646E8 *arg0);

/* D_801D1500's buffers as AC1's HudDb201 in MOA's size: the frame layouts (100 bytes each) at 0x70; buffer 1 and
   the id/cursor after them as in Gfx206 (menu2: func_8006EE14). */
typedef struct HudDb206 {
    DrawEnvPsx draw;
    DispEnvPsx disp;
    HudFrame201 f[10];
    u8 _pad458[0x14458 - 0x458];
} HudDb206;
typedef struct Gfx206F {
    HudDb206 buf[2];
    u8 id;
    u8 _pad288B1[0x3];
    u8 *cursor;
} Gfx206F;
extern Gfx206F D_801D1500_f;
/* A HUD sprite task as AC1's DrawEnv201 in MOA's layout (func_8006EE14): the frame state at 8, the sprite at 0xC,
   the depth at 0x14, the mode at 0x16, the order tables at 0x1C, the position at 0x4C. */
typedef struct HudTask206 {
    u8 _pad0[0x8];
    u16 state;
    u8 _padA[0x2];
    SprDesc201 *desc;
    u8 _pad10[0x4];
    u16 depth;
    u16 mode;
    u8 _pad18[0x4];
    u32 *ot[2];
    u8 _pad24[0x28];
    s32 x;
    s32 y;
} HudTask206;
void func_8006EE14(HudTask206 *env);
void func_8006F3C0(HudTask206 *env, s16 tpage, u16 clut, s16 x, u16 y, u16 u, u16 v);
extern CVECTOR D_800CE1DC;

/* The block at 0x8004B710 as func_80083AA8 reads it (AC1's D_8004AC38-D_8004AC50): three signed words at 0, 0x10
   and 0x14 shown against the halfwords at 0x18, two more words at 4 and 8. */
typedef struct Blk8004B710 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u16 unk18[3];
} Blk8004B710;
extern Blk8004B710 D_8004B710_s;
extern u8 D_8019F280_a[][7];
extern u8 D_8004A7E0[];
extern Blk3 D_8004B730_b[2][4][4];
extern u8 D_80045940_2[2][12];
extern s32 D_8004AB60_2[2][30];
extern s16 D_8004A9E0_2[2][30];
extern u16 D_8003EAC0[];
extern u8 D_8003EAD2[];
extern u8 D_8003EAB8[];

/* func_8008935C's task (AC1 Obj8007B850): from 0x80 the task to resume and the step to resume it at. */
typedef struct Sub8008935C {
    Task206 *unk0;
    void (*unk4)();
} Sub8008935C;
typedef struct Obj8008935C {
    TASK_HEAD
    Sub8008935C unk80;
} Obj8008935C;
void func_8008935C(Obj8008935C *arg0);
void func_80093AC8();
extern s32 D_801D0B2C;
extern s32 D_801D0B30;

/* func_8008CB88's colour swatch (AC1 func_8007F30C): the part task at 0x80, whose block holds the drawing task at 8
   and the two letters that pick the colour at 0x2D/0x2E. */
typedef struct Sub8008CB88 {
    u8 _pad0[0x8];
    Env206 *unk8;
    u8 _padC[0x21];
    u8 unk2D;
    u8 unk2E;
} Sub8008CB88;
typedef struct Obj8008CB88P {
    TASK_HEAD
    Sub8008CB88 unk80;
} Obj8008CB88P;
typedef struct Obj8008CB88 {
    TASK_HEAD
    Obj8008CB88P *unk80;
} Obj8008CB88;
void func_8008CB88(Obj8008CB88 *arg0);

/* menu4: the link menu's cursor task (func_800B38C0): the menu's two item tasks at 0x88/0x8C, the entry saved at 0x86. */
typedef struct Sub800B38C0 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 _pad3[0x3];
    u8 unk6;
    u8 _pad7;
    Obj8004DEB0 *unk8;
    Obj8004DEB0 *unkC;
} Sub800B38C0;
typedef struct Obj800B38C0 {
    TASK_HEAD
    Sub800B38C0 unk80;
} Obj800B38C0;
void func_800B3BA4(void);

/* menu4: a model part task as func_800BE794 makes it (AC1 func_800B3748's Model78AAC): its part index at 0x80. */
typedef struct Obj800BE794 {
    TASK_HEAD
    u16 unk80;
} Obj800BE794;
Obj800BE794 *func_800BE794(s32 kind, void *a, void *b, s32 v, s32 depth);
/* menu1: func_80056744's part-view task (AC1's Obj8004F2CC): two flags at 0x82, the part at 0x84. */
typedef struct Obj80056744 {
    TASK_HEAD
    u8 _pad80[0x2];
    u8 unk82;
    u8 unk83;
    struct Obj80056BC8 *unk84;
} Obj80056744;
void func_8005696C(Obj8005696C *arg0);
Obj80056BC8 *func_80056BC8(s16 arg0, s16 arg1, Obj80056BC8 *arg2);


/* D_8019FFE0 as the shop's lists (func_80099734, func_80099990; AC1 D_8019C0EC/D_8019C11C): the mode (0x21), the
   category (0x22), the rows shown (0x24), the cursor (0x7A), the entry count, the saved cursor (0x7E), the top row
   and its saved copy (0x94), each category's count and first entry, the list's tasks, each entry's category and
   index in it. */
typedef struct Shop8019FFE0 {
    u8 _pad0[0x21];
    s8 unk21;
    s8 unk22;
    s8 unk23;
    s8 unk24;
    u8 _pad25[0x2];
    u8 unk27[0x51];
    s16 unk78;
    u16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80[0xA];
    s16 unk94;
    s16 unk96;
    s16 unk98[0xA];
    u8 unkAC[0xA];
    s16 unkB6[0xA];
    u8 _padCA[0x12];
    Task206 *unkDC;
    Task206 *unkE0;
    Task206 *unkE4[4];
    Task206 *unkF4[3];
    Task206 *unk100[2];
    Task206 *unk108[4];
    Task206 *unk118[3];
    Task206 *unk124[3];
    u8 _pad130[0xC];
    u8 unk13C[0x100];
    u8 unk23C[0x100];
    u8 _pad33C[0x74];
    u8 unk3B0[1];
} Shop8019FFE0;
extern Shop8019FFE0 D_8019FFE0_l;

/* An entry's picture and page numbers (D_801A4F98's table at 0x4D0, D_8019F7A8's at 0x4A0). */
typedef struct Pic4D0 {
    s16 pic[8];
    s16 page[8];
} Pic4D0;
/* D_801A4F98 as the name entry sees it (func_800A30B0, func_800A2B44): each name's flags from 0, a busy flag
   (0x64), the current name (0x65), the top row (0x66), each name's entry (0x70), each entry's pictures (0x4D0),
   the window at 0x8D0. */
typedef struct Name801A4F98 {
    u8 unk0[0x64];
    u8 unk64;
    s8 unk65;
    s8 unk66;
    u8 _pad67[0x9];
    s8 unk70[0x20];
    u8 _pad90[0x440];
    Pic4D0 unk4D0[0x20];
    Obj80088334 *unk8D0;
} Name801A4F98;
extern Name801A4F98 D_801A4F98_n;

/* The option parts' table D_800D1AA0 (0x2C bytes each) and the cores' D_800CEAC8 (0x38) as the slot panel reads them
   (func_80091DB0): the name at 0x12, the slots a part takes at 0x28, a core's slots at 0x36. */
typedef struct Opt2C {
    u8 _pad0[0x12];
    u8 name[0x16];
    u8 slots;
    u8 _pad29[0x3];
} Opt2C;
typedef struct Core38 {
    u8 _pad0[0x36];
    u8 slots;
    u8 _pad37;
} Core38;
extern Opt2C D_800D1AA0_o[];
extern Core38 D_800CEAC8_c[];
extern u8 D_8019F348[];
void func_80091DB0(Obj80091904 *arg0);
extern u8 D_8003EA79;
extern u8 D_800D56D8[];
extern u8 D_800D56E4[];
extern u8 D_800D56F0[];
extern u8 D_800D5708[];

/* D_8019F7A8 as the mission list opens (func_80094478; AC1 D_801F3750_g): the last mission (1), the cheat result (4),
   the flags (0x14), the busy flag (0x2C), the selection (0x2D), the top row (0x2E), the list (0x38), each entry's
   pictures (0x4A0) and the window (0x7A0). */
typedef struct Mis8019F7A8 {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    u8 _pad3;
    s8 unk4;
    s8 unk5;
    u8 _pad6[0x2];
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u8 unk14[0x18];
    u8 unk2C;
    s8 unk2D;
    s8 unk2E;
    u8 _pad2F[0x9];
    s8 unk38[0x18];
    u8 _pad50[0x360];
    s32 unk3B0[0x18];
    s32 unk410[0x18];
    u8 unk470[0x18];
    u8 unk488[0x18];
    Pic4D0 unk4A0[0x18];
    Obj80088334 *unk7A0;
} Mis8019F7A8;
extern Mis8019F7A8 D_8019F7A8_m;
extern s8 D_801A4FF9;
extern u8 D_800D56FC[];
extern Obj80056EF4 *D_801FBE90;
extern u8 D_801FBE10[];
extern u32 *D_800CDE44[];
extern s16 D_800CDE6C[];

/* D_8004B508 as the owned masks' slot words (func_80090FD8): two word pairs at 0x18 and 0x20. */
typedef struct Own8004B508 {
    u32 _pad0[6];
    Pair32 unk18;
    Pair32 unk20;
} Own8004B508;
extern Own8004B508 D_8004B508_o;
extern u8 D_800CDF68[];
extern u8 D_800CDED8[];
extern s32 D_800CDED0;
extern s32 D_800CDED4;
void func_8001589C(void *arg0, s32 arg1, s32 arg2);
extern s32 D_800CE124;
extern s32 D_800CE128;
void func_80098D7C(void);
void func_800A0D54(void);
void func_80068F0C(void);
void func_8009A26C(Task206 *arg0);

/* menu1: func_800552C0's task (AC1's func_8004DCC0): the camera task at 0x80, the arena mode at 0xBE. */
typedef struct Obj800552C0 {
    TASK_HEAD
    Obj800927E8 *unk80;
    u8 _pad84[0x3A];
    u8 unkBE;
} Obj800552C0;

/* menu1: a task as func_800575B8 sets it up (AC1's TaskHead in MOA's 0xF0-byte layout). */
typedef struct TaskHead_m1 {
    u8 unk0, unk1, unk2, unk3, unk4, unk5, unk6;
    u8 _pad7;
    s16 unk8;
    u8 _padA[0x12];
    u8 *unk1C;
    u8 *unk20;
    MATRIX unk24;
    u8 _pad44[0x28];
    u8 *unk6C;
    s32 unk70;
    u8 _pad74[0x7C];
} TaskHead_m1;
extern MATRIX D_800CB74C;
extern u8 D_801A5878[];
extern u8 D_801A8478[];
extern u8 D_801AB078[];
extern u8 D_801ADC78[];
extern u8 D_801B0878[];
extern u8 D_801B0980[];
extern u8 D_801B0A80[];
extern u8 D_801B0B80[];
extern u8 D_801B0C80[];
extern u8 D_801B0D80[];
extern u8 D_801B1A88[];
extern u8 D_801B1AC0[];
extern u8 D_801B1AF8[];
extern u8 D_801B1B30[];
extern u8 D_801B1B68[];
extern u8 D_801B1BA0[];
extern u8 D_801B1BD8[];
extern u8 D_801B1C10[];
extern u8 D_801B1C48[];
extern u8 D_801B1C80[];
extern u8 D_801B2FA8[];
extern u8 D_801B4CB8[];
extern u8 D_801B7D78[];
extern u8 D_801BAE38[];
extern u8 D_801BF1B8[];
extern u8 D_801C3538[];
extern u8 D_801C78B8[];
extern u8 D_801CA978[];
extern u8 D_801CC778[];
extern u8 D_801CE578[];
extern u8 D_801D0378[];

/* menu1: func_8005CE68's task (AC1's Obj800551B0 with Garage7C at 0x80): the owner (its flag at 0xB0), the
   mode word, a result per card port, the slot bytes and the port, the shop letter at 0xAE. */
typedef struct Own8005CE68 {
    TASK_HEAD
    u8 _pad80[0x30];
    u8 unkB0;
} Own8005CE68;
typedef struct Sub8005CE68 {
    Own8005CE68 *unk0;
    s32 unk4;
    u8 _pad8[0x14];
    s32 unk1C[2];
    u8 _pad24[0x2];
    s8 unk26;
    u8 _pad27;
    u8 unk28;
    u8 _pad29;
    u8 unk2A;
    u8 _pad2B[0x3];
    u8 unk2E;
} Sub8005CE68;
typedef struct Obj8005CE68 {
    TASK_HEAD
    Sub8005CE68 unk80;
} Obj8005CE68;
void func_8005CE68(Obj8005CE68 *arg0);
extern RECT D_800CB8B8;
extern RECT D_800CB8C0;

/* menu1: func_8005DF44's task (AC1's Grid7C at 0x80): a mode word, the answer at 0xA7, the port, the shop letter,
   the emblem grid's column (0xAC) and row (0xAD). */
typedef struct Sub8005DF44 {
    u8 _pad0[0x4];
    s32 unk4;
    u8 _pad8[0x1F];
    u8 unk27;
    u8 unk28;
    u8 unk29;
    u8 _pad2A[0x2];
    u8 col;
    u8 row;
} Sub8005DF44;
typedef struct Obj8005DF44 {
    TASK_HEAD
    Sub8005DF44 unk80;
} Obj8005DF44;
void func_8005DF44(Obj8005DF44 *arg0);

/* menu1: func_8005BF38's task (AC1's File7C at 0x80): the caller's step, the two scroll arrows, the cursor (s8),
   the answer, the port, the mode letter, the top row and a 'new entry' flag. */
typedef struct Sub8005BF38 {
    u8 _pad0[0x4];
    void (*unk4)();
    u8 _pad8[0xC];
    Task206 *unk14;
    Task206 *unk18;
    u8 _pad1C[0xA];
    s8 unk26;
    u8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
} Sub8005BF38;
typedef struct Obj8005BF38 {
    TASK_HEAD
    Sub8005BF38 unk80;
} Obj8005BF38;
void func_8005BF38(Obj8005BF38 *arg0);
extern u8 D_800CB8B4;

/* menu1: func_8005AABC's task (AC1's Menu531B8 at 0x80): the owner, a mode word, the box and the two slot labels,
   each slot's card status, the cursor (s8), the slot chosen and the mode letter. */
typedef struct Sub8005AABC {
    Task206 *unk0;
    s32 unk4;
    Task206 *unk8;
    Task206 *unkC;
    Task206 *unk10;
    u8 _pad14[0x8];
    s32 stat[2];
    s8 unk24;
    u8 _pad25[0x3];
    u8 unk28;
    u8 unk29;
} Sub8005AABC;
typedef struct Obj8005AABC {
    TASK_HEAD
    Sub8005AABC unk80;
} Obj8005AABC;
void func_8005AABC(Obj8005AABC *arg0);
extern s32 D_800CB8B0;

/* menu1: func_8006808C's task: the keys it saw at 0x8C/0x90, a task at 0xA4, the loaded file and a buffer at
   0xB4/0xB8, a busy flag and the file's index at 0xBC/0xBD. */
typedef struct Sub8006808C {
    u8 _pad0[0xC];
    s32 unkC;
    s32 unk10;
    u8 _pad14[0x10];
    s32 unk24;
    u8 _pad28[0xC];
    s32 unk34;
    s32 unk38;
    u8 unk3C;
    u8 unk3D;
} Sub8006808C;
typedef struct Obj8006808C {
    TASK_HEAD
    Sub8006808C unk80;
} Obj8006808C;
void func_8006808C(Obj8006808C *arg0);
void func_8006821C(Task206 *arg0);
void func_8006875C(void);

/* menu1: func_800683F8's task (a scrolled list): the keys seen and held at 0x80/0x84, the two arrows and a box at
   0x9C-0xA4, the scroll speed (16.16) at 0xA8, the position, its limit and the last drawn at 0xAC/0xB0/0xB2. */
typedef struct Sub800683F8 {
    s32 unk0;
    s32 unk4;
    u8 _pad8[0x14];
    Task206 *unk1C;
    Task206 *unk20;
    Task206 *unk24;
    u32 unk28;
    s16 unk2C;
    s16 _pad2E;
    s16 unk30;
    s16 unk32;
} Sub800683F8;
typedef struct Obj800683F8 {
    TASK_HEAD
    Sub800683F8 unk80;
} Obj800683F8;
void func_800683F8(Obj800683F8 *arg0);
void func_800685F8(Obj800685F8 *arg0);
void func_80068680(Obj800685F8 *arg0);
/* menu4: the save block's copy from a card file (func_800C4970): its first 0x4E6D bytes, byte aligned. */
typedef struct Blk800C4970 {
    u8 b[0x4E6D];
} Blk800C4970;
extern const s32 D_800540F8_w[];
extern const s32 D_8005410C_w[];

extern u16 D_801FBF50[4][256];
extern RECT D_800D5CC0[];

/* func_8008B9BC's shop part page (AC1 func_8007DFF0): from 0x80 the page's sprites and tasks at 8-0x28, the part
   letter at 0x2D and two more letters at 0x2E/0x2F. */
typedef struct Sub8008B9BC {
    u8 _pad0[0x8];
    Obj80056EF4 *unk8;
    Obj80056EF4 *unkC;
    Obj80056EF4 *unk10;
    Obj80056EF4 *unk14;
    TaskA1_8004DEB0 *unk18;
    TaskA1_8004DEB0 *unk1C;
    TaskA1_8004DEB0 *unk20;
    TaskA1_8004DEB0 *unk24;
    Task206 *unk28;
    u8 _pad2C[0x1];
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
} Sub8008B9BC;
typedef struct Obj8008B9BC {
    TASK_HEAD
    Sub8008B9BC unk80;
} Obj8008B9BC;
void func_8008B9BC(Obj8008B9BC *arg0);
extern u8 D_800CD898[];
extern u8 D_800CD7D8[];
extern u8 D_800CD7E4[];
extern u8 D_800CD8A4[];
extern u8 D_800CD8B0[];
extern u8 D_800CD8BC[];
extern u8 D_800CD8C8[];
extern u8 D_800CD8D4[];
extern u8 D_800CD8E0[];
extern u8 *D_800CD63C;
extern u8 *D_800CD640;
extern u8 *D_800CD644;
extern u8 *D_800CD648;
extern u8 *D_800CDA18;
extern Blk3 D_801D14D0_b[4][4];

/* func_8008996C's model part task (AC1 Model78AAC in MOA's layout): from 0x80 the part, its mirror copy, the kind
   (D_800D4544's row), the owner task and the part index. */
typedef struct Blk8008996C {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 _pad6[0x2];
    Task206 *unk8;
    u16 unkC;
} Blk8008996C;
typedef struct Model8008996C {
    u8 _pad0[0x4];
    u8 unk4;
    u8 _pad5[0x5];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    u8 _pad18[0x2C];
    s16 unk44;
    u16 unk46;
    s16 unk48;
    u8 _pad4A[0x2];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x4];
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    u8 _pad68[0xC];
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
    Blk8008996C unk80;
} Model8008996C;
/* menu4: func_800B7388's view of func_800B7290's task: the owner task at 0x80 (its step at 0x74 tells whether a
   dialog is up). */
typedef struct Sub800B7388 {
    Task206 *unk0;
    u8 _pad4[0x10];
    Obj8004DEB0 *unk14;
    Obj8004DEB0 *unk18;
    Obj8004DEB0 *unk1C;
    Obj8004DEB0 *unk20;
    Obj8004DEB0 *unk24;
    Obj8004DEB0 *unk28;
    Obj8004DEB0 *unk2C;
    u8 unk30;
    u8 _pad31[0x2];
    u8 unk33;
} Sub800B7388;
typedef struct Obj800B7388 {
    TASK_HEAD
    Sub800B7388 unk80;
} Obj800B7388;

void func_800BA240(Obj800B7ABC *arg0);

extern DrawEnv201 *D_801FBED0[];
extern DrawEnv201 *D_801FBF00[];
extern SprDesc201 D_800D58CC[12];

void func_800B9CB0(Obj800B9CB0 *arg0);
void func_800B97E8(Task206 *arg0);

void func_800B9074(Task206 *arg0);

extern u8 D_800D5830[];
extern u8 D_8004A7D0_b[];
void func_800B15D8();

/* menu4: func_800B0FE4's task: the cursor sprite at 0x90. */
typedef struct Obj800B0FE4 {
    TASK_HEAD
    u8 _pad80[0x10];
    Obj80056EF4 *unk90;
} Obj800B0FE4;

extern Blk24 D_8004AB18_v[2];
extern Blk100 D_8004A7E0_v[2];

void func_8009516C(Task206 *arg0);
extern u8 D_800CE1B0[];
extern u8 D_800CE12C[];
void func_800A30B0(Task206 *arg0);

/* menu1: func_8005A6C0's task: the answer of its question at 0xA7. */
typedef struct Obj8005A6C0 {
    TASK_HEAD
    u8 _pad80[0x27];
    u8 unkA7;
} Obj8005A6C0;
extern RECT D_800CB898;
extern RECT D_800CB8A0;
extern RECT D_800CB8A8;
Task206 *func_80063944(void);

/* menu1: the demo recorder func_80068038 starts, as func_800639A4 reads it: recording at 0xBC, the keys it keeps
   at 0x80-0x88 and the held keys to replay at 0x90. */
typedef struct Rec800639A4 {
    TASK_HEAD
    s32 unk80;
    s32 unk84;
    s32 unk88;
    s32 _pad8C;
    s32 unk90;
    u8 _pad94[0x28];
    u8 unkBC;
} Rec800639A4;
extern s32 D_801B1CD4;

s32 func_80017DB8(s32 mode, u8 *result); /* CdSync */
void func_80017D98(s32 a, s32 b);
s32 func_800181DC(void *buf, s32 words); /* CdGetSector */

void func_8005EF2C(Obj8005BF38 *arg0);
void func_800C3B28(u8 port);
void func_800C3E3C(u8 port);

void func_8005F224(Obj8005BF38 *arg0);
extern u8 D_800CB7A8[];
extern u8 D_800CB7B4[];
extern u8 D_800511F0[];
extern u8 D_8019E8D8[];
/* D_80036FB0 as the fitted parts' bytes (func_80099EAC): one byte a slot, 0xFF for none. */
typedef struct Fit80099EAC {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
} Fit80099EAC;
/* The parts page task (func_80082BEC creates it, func_800862DC steps it; AC1 Task744A8/Obj80078AAC in MOA's
   layout): from 0x80 its parent and return step, the page (0x16), the model task (0x20), the slot and part bytes,
   the part's mirror and kind, the saved loadout bytes 0x1C-0x1E. */
typedef struct Sub800862DC {
    void *unk0;
    void (*unk4)();
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    Obj8004DEB0 *unkC;
    u8 _pad10[0x4];
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 _pad1F;
    Model8008996C *unk20;
    u8 unk24;
    u8 unk25;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 _pad2E;
    u8 unk2F;
    u16 unk30;
    u8 unk32;
    u8 _pad33;
    u16 unk34;
} Sub800862DC;
typedef struct Obj800862DC {
    TASK_HEAD
    Sub800862DC unk80;
} Obj800862DC;
void func_800862DC(Obj800862DC *arg0);
/* The block at 0x8019F3D0 (AC1's D_8017EF98 at 0x18: the page's dialog task, &D_801D0BA0 for none). */
typedef struct Blk8019F3D0 {
    u8 _pad0[0x18];
    Obj8004DEB0 *unk18;
} Blk8019F3D0;
extern Blk8019F3D0 D_8019F3D0;
extern Obj8004DEB0 *D_8019F3E8;
extern u8 D_800CD82C[];
extern Obj8004DEB0 *D_8019F3D0_a[7];
extern u8 D_800CD7CC[];
extern u8 D_800CD820[];
extern u8 D_80052310[];
extern u8 D_80052314[];
extern u8 D_8005231C[];
extern u8 D_80052324[];
extern u8 D_80052328[];
Obj800862DC *func_80082BEC(void *arg0, void (*arg1)(), u8 arg2);

/* func_8008B304's view of the parts colour task (Obj8008B9BC): its parent and return step, the row cursor at 0x2C. */
typedef struct Sub8008B304 {
    Task206 *unk0;
    void (*unk4)();
    u8 _pad8[0x24];
    u8 unk2C;
    u8 unk2D;
} Sub8008B304;
typedef struct Obj8008B304 {
    TASK_HEAD
    Sub8008B304 unk80;
} Obj8008B304;
void func_8008B304(Obj8008B304 *arg0);
extern Fit80099EAC D_80036FB0_f;
/* menu4: func_800C8F58's task: four sprites at 0x84-0x90, a word at 0xA4 (its low 11 bits a part's flags) and two
   bytes at 0xA6/0xA8. */
typedef struct Sub800C8F58 {
    u8 _pad0[0x4];
    Task206 *unk4;
    Task206 *unk8;
    Task206 *unkC;
    Task206 *unk10;
    u8 _pad14[0x10];
    u16 unk24;
    u8 unk26;
    u8 _pad27;
    u8 unk28;
} Sub800C8F58;
typedef struct Obj800C8F58 {
    TASK_HEAD
    Sub800C8F58 unk80;
} Obj800C8F58;
/* menu4: D_80045958 as func_800C8F58 clears it: nine flag bytes at 0x4E6D and a count at 0x4E76. */
typedef struct Blk800C8F58 {
    u8 _pad0[0x14];
    u8 unk14;
    u8 _pad15[0x3];
    u8 unk18[9][0x8B4];
    u8 unk4E6C;
    u8 unk4E6D[9];
    u8 unk4E76;
    u8 _pad4E77;
} Blk800C8F58;
extern Blk800C8F58 D_80045958_m4;
void func_800C5FB8(u8 *arg0, u16 *arg1);
void func_800C6B78(u16 *arg0);
void func_800C9114();

/* menu4: the block at 0x8019F7A8 as func_800BC830 reads it: the mode at 2 (also the scalar D_8019F7AA), a flag at 1,
   a level at 5. */
typedef struct Blk800BC830 {
    u8 _pad0;
    s8 unk1;
    s8 unk2;
    u8 _pad3[0x2];
    s8 unk5;
} Blk800BC830;
extern Blk800BC830 D_8019F7A8_m4;
extern s8 D_8019F7AA;
void func_800BD044(Obj800BC9F0 *arg0);

void func_800BC9F0(Obj800BC9F0 *arg0);

extern u8 D_800CE088[][12];
extern u8 D_800CE0AC[][12];
extern u8 D_800CE010[];
void func_8009B674(u8 arg0, u8 arg1, u8 arg2);
void func_8009B6E4(u8 arg0, u8 arg1, u8 arg2);
extern u8 D_800CE040[];
extern u8 D_800CDFD4[];
void func_800A2B44(Task206 *arg0);
void func_800A33B8(void);
extern u8 D_800CE058[];
extern u8 D_800CDFEC[];
extern u8 D_800CE648[];
extern u8 D_800CE654[];
void func_800AF78C(Task206 *arg0);
void func_800AFAF0(Task206 *arg0);
void func_800AFCDC(Task206 *arg0);
void func_800AE0E4(void);

/* A part record's limit halfword at 0x32 (the core's arm load, the legs' weight limit; func_8009632C). */
typedef struct Lim8009632C {
    u8 _pad0[0x32];
    u16 unk32;
} Lim8009632C;
extern Rec800ABEEC D_800D5780[];
void func_800AC19C(Obj800AC19C *arg0);
/* menu4: the shop task as func_800C0878 closes it: three buffers at 0xB8-0xC0, the record table at 0xC4, the
   page byte at 0xDD, the list top and cursor at 0xE8/0xE9. */
typedef struct Sub800C0878 {
    u8 _pad0[0x38];
    u32 *unk38;
    u32 *unk3C;
    u32 *unk40;
    Rec0C *unk44;
    u8 _pad48[0x15];
    u8 unk5D;
    u8 _pad5E[0xA];
    u8 unk68;
    u8 unk69;
} Sub800C0878;
typedef struct Obj800C0878 {
    TASK_HEAD
    Sub800C0878 unk80;
} Obj800C0878;

/* menu4: one 0x8B4-byte save slot of D_80045958, copied whole (func_800C9178), byte aligned. */
typedef struct Blk800C9178 {
    u8 b[0x8B4];
} Blk800C9178;
extern u8 D_801FC888[];
u8 *func_800C93A8(u8 arg0, u8 arg1, u8 arg2);
void func_8002C114(u8 *arg0);

/* func_800B2F9C's task: the link flags at 0x83 and 0x85. */
typedef struct Obj800B2F9C {
    TASK_HEAD
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 unk83;
    u8 unk84;
    u8 unk85;
} Obj800B2F9C;

void func_800B348C(Task206 *arg0);
void func_800B2F9C(Obj800B2F9C *arg0);

s32 func_8002B4E4(s32 fd, s32 off, s32 whence);
extern RECT D_800D5CE0;
extern RECT D_800D5CE8;
extern u8 D_800D5CF0[];
extern s32 D_800D5D70[];
extern s32 D_800D5E30[];
extern s32 D_800D6130[];
extern RECT D_800D6430;
extern RECT D_800D6438;
/* menu4: func_800C413C's icon tables, indexed by the save letter 'P'..'T': each symbol sits 0x50 rows before its data
   (0x800D5D90, 0x800D5EB0, 0x800D61B0), and its title D_800D5D30. */
extern s32 D_800D5390[][8];
extern s32 D_800D36B0[][0x20];
extern s32 D_800D39B0[][0x20];
extern u8 D_800D5D30[];
/* menu4: the save block's first 16 bytes (its name), copied word aligned (func_800C413C). */
typedef struct Blk800C413C {
    s32 w[4];
} Blk800C413C;

/* menu4: func_800BE794's model part task (AC1 Task3748 in MOA's layout): from 0x80 the slot and the owner. */
typedef struct Sub800BE794 {
    u16 unk0;
    u8 _pad2[0x2];
    void *unk4;
} Sub800BE794;
typedef struct Task800BE794 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 _pad3[0x7];
    s16 unkA;
    u16 unkC;
    u16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    u8 _pad18[0x2C];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    u8 _pad4A[0x2];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x18];
    void *unk70;
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
    Sub800BE794 unk80;
} Task800BE794;
/* func_800BE794's part offset table rows (D_800D4544, 0x10 each): the offsets at 0xC. */
typedef struct Tab800BE794 {
    u8 _pad0[0xC];
    Pos8 *pos;
} Tab800BE794;
extern Pos8 D_800D397C[];
extern Pos8 D_800D39D4[][5];
extern Pos8 D_800D3D8C[];
extern Pos8 D_800D3E4C[];
extern Pos8 D_800D42E4[];
extern u8 D_80036FB6;
void func_800BED48(Task206 *arg0);
void func_8005B8A4(Obj8005BF38 *arg0);
extern u8 D_8019E848[];

void func_8005B424(Obj8005BF38 *arg0);
void func_8005B684(Obj8005B7C0 *arg0);

void func_80064A30(Task206H *arg0);
extern Rec800ABEEC D_800D5744[];
void func_800ABCD8(Obj800ABCD8 *arg0);

/* menu3: the link packets in the system block (0x80043C70) as func_800B0AE4 exchanges them: the read and write
   handles at 0x39C/0x3A0, the received packet at 0x3A4 ('R' at 0, a word at 4, 'C' at 9) and the sent one at 0x3B0. */
typedef struct Link800B0AE4 {
    u8 _pad0[0x39C];
    s32 unk39C;
    s32 unk3A0;
    volatile u8 unk3A4;
    u8 _pad3A5[0x3];
    s32 unk3A8;
    u8 _pad3AC;
    volatile u8 unk3AD;
    u8 _pad3AE[0x2];
    volatile u8 unk3B0;
    u8 _pad3B1[0x3];
    volatile s32 unk3B4;
    u8 _pad3B8;
    volatile u8 unk3B9;
} Link800B0AE4;
extern Link800B0AE4 D_80043C70_k;

/* menu3: func_800AAA8C's fade screen: two sprites with their draw modes, and two buffers (draw and display
   environments, a one-entry order table). */
typedef struct Spr800AAA8C {
    DR_MODE mode;
    SPRT sp;
} Spr800AAA8C;
typedef struct Db800AAA8C {
    DrawEnvPsx draw;
    DispEnvPsx disp;
    u32 ot[1];
} Db800AAA8C;
void func_80011FF0(DispEnvPsx *env, s32 x, s32 y, s32 w, s32 h);
void func_8002C8D4(u32 *ot, s32 n);
void func_8002F154(u32 *ot, void *p);
void func_8002CAA4(u32 *ot);
void func_8002CB14(DrawEnvPsx *env);
void func_8002CCE0(DispEnvPsx *env);

extern s32 D_8019FFD8[];
void func_80099498(Task206 *arg0);
void func_8009A314(void);
/* menu1: func_800597E4's task: a mode word at 0x84, a byte at 0xA5, the two arrows at 0xB4/0xB8. */
typedef struct Sub800597E4 {
    u8 _pad0[0x4];
    s32 unk4;
    u8 _pad8[0x1D];
    u8 unk25;
    u8 _pad26[0xE];
    Task206 *unk34;
    Task206 *unk38;
} Sub800597E4;
typedef struct Obj800597E4 {
    TASK_HEAD
    Sub800597E4 unk80;
} Obj800597E4;
void func_800597E4(Obj800597E4 *arg0);
void func_8005A22C();
extern u8 D_800CB778[];
extern u8 D_800CB844[];

/* menu1: the card menu func_80059554 starts: its owner (whose step and mode byte 0xB0 pick the menu), the step
   to resume, a title sprite, three bytes at 0xA4, the mode letters at 0xA9/0xAE, a flag at 0xAF, a word at 0xB0. */
typedef struct Own80059554 {
    TASK_HEAD
    u8 _pad80[0x30];
    u8 unkB0;
} Own80059554;
typedef struct Sub80059554 {
    Own80059554 *unk0;
    void (*unk4)();
    Task206 *unk8;
    u8 _padC[0x18];
    u8 unk24;
    s8 unk25;
    u8 unk26;
    u8 unk27;
    u8 _pad28;
    u8 unk29;
    u8 _pad2A[0x4];
    u8 unk2E;
    u8 unk2F;
    s32 unk30;
    Task206 *unk34;
    Task206 *unk38;
} Sub80059554;
typedef struct Obj80059554 {
    TASK_HEAD
    Sub80059554 unk80;
} Obj80059554;
Obj80059554 *func_80059554(Own80059554 *arg0, void (*arg1)());
extern u8 D_800CB76C[];
void func_80093B68();

void func_8005A280(Obj80059554 *arg0);
void func_8005A6C0(Obj8005A6C0 *arg0);
void func_80059A70(Obj80059554 *arg0, s32 arg1);
void func_8005EDAC(Obj8005A854 *arg0);
void func_8005A854(Obj8005A854 *arg0);

/* menu1: func_8006E230's rectangle data in its HUD task at 0x80 (x/y and w/h, a scale, a second box). */
typedef struct Sub8006E230 {
    u8 _pad0[0x4];
    s16 unk4;
    s16 unk6;
    u8 _pad8[0x6];
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Sub8006E230;
typedef struct Obj8006E230 {
    u8 _pad0[0x14];
    u16 depth;
    u8 _pad16[0x6];
    u32 *ot[2];
    MATRIX m;
    u8 _pad44[0x3C];
    Sub8006E230 unk80;
} Obj8006E230;
extern CVECTOR D_800CC000;
extern CVECTOR D_800CC004;

/* The name entry task (func_8008E8D8 creates it; AC1 Name7C/Obj800810F0 in MOA's layout): from 0x80 its parent and
   return step, the name buffer at 0x18 (its kind 'A'/'P' at 0x19, the length at 0x1A), the cursor column and row. */
typedef struct Sub8008EBC4 {
    Task206 *unk0;
    void (*unk4)();
    u8 _pad8[0x10];
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 _pad1B[0x3];
    u8 unk1E;
    u8 unk1F;
} Sub8008EBC4;
typedef struct Obj8008EBC4 {
    TASK_HEAD
    Sub8008EBC4 unk80;
} Obj8008EBC4;
void func_8008EBC4(Obj8008EBC4 *arg0);
void func_8008FCB4();
void func_8008F380(Task206 *arg0);
void func_8008F488(Obj8008EBC4 *arg0);
void func_8008FBF4();
void func_8008E8D8(Task206 *arg0, void (*arg1)(), u8 arg2);
void func_80090F0C(u8 *arg0);
void func_800B56B4(Task206 *arg0);
void func_800B4C18(Task206 *arg0);
void func_800B4A68(Task206 *arg0);
void func_800B48E4(Task206 *arg0);
void func_800B4408(Task206 *arg0);

void func_800B3584(u8 slot, u8 *arg1);

void func_800B38C0(Obj800B38C0 *arg0);
void func_800B5AEC(Obj800B5AEC *arg0);

extern Pad206 D_80045788;
void func_800B22D0(Obj800B38C0 *arg0);

/* menu1: the title menu's slide (func_80055EEC): eight items at 0x84, each with a label task at 0x84; the selected
   item (0xBE), the direction (0xBF) and the step (0xC0). */
typedef struct Item80055EEC {
    u8 _pad0;
    u8 unk1;
    u8 _pad2[0x14];
    s16 unk16;
    u8 _pad18[0x2C];
    s16 unk44;
    s16 unk46;
    u8 _pad48[0x30];
    void (*unk78)();
    u8 _pad7C[0x4];
    s16 unk80;
    u8 _pad82[0x2];
    struct Item80055EEC *unk84;
} Item80055EEC;
typedef struct Obj80055EEC {
    TASK_HEAD
    u8 _pad80[0x4];
    Item80055EEC *unk84[8];
    Task206 *unkA4;
    Task206 *unkA8;
    Task206 *unkAC;
    Task206 *unkB0;
    Task206 *unkB4;
    u8 _padB8[0x6];
    s8 unkBE;
    s8 unkBF;
    u8 unkC0;
} Obj80055EEC;
extern s16 D_800CB72C[];
void func_80055EEC(Obj80055EEC *arg0);
void func_80055848(Obj80055EEC *arg0);

extern s32 D_8003EC50;
extern u8 D_801A0002;
extern s16 D_801A005A;
extern RECT D_800CD3CC;
extern RECT D_800CD3D4;
void func_800751AC(Obj800751AC *arg0);
void func_80074FD4(TaskA1_80068A20 *arg0);
void func_80077270(TaskA1_80068A20 *arg0);
/* menu1: the report pages' number strings (func_80059A70): the credits at 0x8019E818, six 4-byte numbers after. */
extern u8 D_8019E818[];
extern u8 D_8019E828[6][4];
s32 func_80093C7C(void);

/* menu3: the shop list's task (func_8009BD6C; AC1 Obj8008E70C): the two arrow tasks at 0x90 and 0x94. */
typedef struct Obj8009BD6C {
    TASK_HEAD
    u8 _pad80[0x10];
    Task206 *unk90;
    Task206 *unk94;
} Obj8009BD6C;
void func_8009BD6C(Obj8009BD6C *arg0);

/* menu3: the mission window's three info panels at 0x50 (func_800974E0; AC1 Win8A4BC). */
typedef struct Win800974E0 {
    u8 _pad0[0x50];
    Task206 *panel[3];
} Win800974E0;
/* menu3: D_8003EC48 as the mission start fills it: the AC's value and the mission's deposit. */
typedef struct Blk8003EC48 {
    s32 unk0;
    s32 unk4;
} Blk8003EC48;
extern Blk8003EC48 D_8003EC48;
extern u8 D_8003EA29_a[];  /* D_8003EA29 as an array, for retail's order against struct loads */
/* menu3: the optional parts list's task (func_80092020; AC1 Menu84AE4 + 4): the owner and its next step, the cursor
   (8), the page's picture task (0x3C), the arrows (0x40/0x44), the count (0x4C), the first entry (0x4D), the
   picture flags and slot (0x4E-0x50), the pending sound (0x51-0x53). */
typedef struct Sub80092020 {
    Task206 *unk0;
    void (*unk4)();
    u8 unk8;
    u8 _pad9[0x33];
    Task206 *unk3C;
    Task206 *unk40;
    Task206 *unk44;
    u8 _pad48[0x4];
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
    u8 unk4F;
    u8 unk50;
    u8 unk51;
    u8 unk52;
    u8 unk53;
} Sub80092020;
typedef struct Obj80092020 {
    TASK_HEAD
    Sub80092020 unk80;
} Obj80092020;
extern u8 D_800CDEC0[];
extern u8 D_800CDEC8[];
extern s32 D_801D0B5C;
void func_80068C3C();
void func_80092020(Obj80092020 *arg0);

/* menu3: D_8004B508 as the garage menu checks it (func_800AD7B0): the core words at 0/4, the optional parts' count
   and word at 0x50/0x54. */
typedef struct Blk800AD7B0 {
    s32 unk0;
    s32 unk4;
    u8 _pad8[0x48];
    s32 unk50;
    s32 unk54;
} Blk800AD7B0;
extern Blk800AD7B0 D_8004B508_c;
extern u8 D_8003EC20[];
struct Obj800AF038;
void func_80068BEC(void);
void func_80068CDC(void);
void func_800AE140(Task206 *arg0);
void func_800AE30C(Task206 *arg0);
void func_800AE66C(Task206 *arg0);
void func_800AED9C(Task206 *arg0);
void func_800AF238(Task206 *arg0);
void func_800AF038(struct Obj800AF038 *arg0);
void func_800ADEB0(Obj800ADEB0 *arg0);
void func_800C5180(Task206 *arg0);

/* func_800C6890's record at 0x30 of its buffer: the garage's part bytes, the page halfword and a 0x30-byte block. */
typedef struct Blk800C6890 {
    u8 b[0x30];
} Blk800C6890;
typedef struct Rec800C6890 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u16 unkA;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    Blk800C6890 unk10;
} Rec800C6890;

/* func_800BDC54's view of func_800C028C's record table (0xC each): the two name strings, then the part byte. */
typedef struct Rec800BDC54 {
    u8 *unk0;
    u8 *unk4;
    u8 unk8;
    u8 _pad9[0x3];
} Rec800BDC54;
extern u8 D_801FBF44[];
extern u8 D_80053E68[];
extern u8 D_80053EB8[];

extern RECT D_80054034;
extern RECT D_8005403C;

/* func_800BF43C's view of the arena task's block at 0x80 (func_800C028C's): the record table at 0x44, the win
   counter and result bytes at 0x54/0x58, the state byte at 0x67, the list top and cursor at 0x68/0x69. */
typedef struct Sub800BF43C {
    u8 _pad0[0x20];
    s32 unk20;
    u8 _pad24[0x20];
    Rec0C *unk44;
    u8 _pad48[0xC];
    u8 *unk54;
    u8 *unk58;
    u8 _pad5C[0x8];
    u8 unk64;
    u8 _pad65[0x2];
    u8 unk67;
    u8 unk68;
    u8 unk69;
} Sub800BF43C;
typedef struct Obj800BF43C {
    TASK_HEAD
    Sub800BF43C unk80;
} Obj800BF43C;
void func_800C180C(void);

void func_800BF6A4(Obj800BF6A4 *arg0);
void func_800BFE98(Obj800BFE98 *arg0);

/* func_800BA9B8's view of the arena task's block at 0x80: the label and arrow sprites, the flags at 0x5C-0x5E and
   the list length at 0x5F. */
typedef struct Sub800BA9B8 {
    Obj8004DEB0 *unk0;
    Obj8004DEB0 *unk4;
    Obj8004DEB0 *unk8;
    Obj8004DEB0 *unkC;
    Obj8004DEB0 *unk10;
    u8 _pad14[0x18];
    Obj8004DEB0 *unk2C;
    Obj8004DEB0 *unk30;
    Obj8004DEB0 *unk34;
    u8 _pad38[0x24];
    u8 unk5C;
    u8 unk5D;
    u8 unk5E;
    u8 unk5F;
} Sub800BA9B8;
/* menu1: the movie player (func_800544A0): the movies' files and frame counts, CdMix's volumes, the clear
   rectangle and the display it puts back. */
typedef struct Movie800CB608 {
    u8 *file;
    u16 frames;
} Movie800CB608;
extern Movie800CB608 D_800CB608[];
extern u8 D_800CB63C[];
extern u8 D_800CB648[];
extern u8 D_800E76C8[];
void func_800181BC(u8 *arg0);
void func_8001F974(s32 arg0, s32 arg1, s32 arg2);
void func_800211A4(s32 arg0, s32 arg1, s32 arg2);
s32 func_80054704(u8 *file, u8 arg1, u8 arg2);

/* menu1: the movie player's display: two DISPENVs, two DRAWENVs and the one in use (func_80054704). */
typedef struct Movie800E7718 {
    DispEnvPsx disp[2];
    DrawEnvPsx draw[2];
    s32 id;
} Movie800E7718;
extern Movie800E7718 D_800E7718;
extern s32 D_80043C70_e;  /* the root counter's event, the first word at 0x80043C70 */
extern u8 D_800166A0[];
void func_80054A78(u8 *arg0, s32 arg1);
s32 func_8005500C(void);
s32 func_80054B54(u8 arg0, u8 arg1);
void func_80054E8C(void);
void func_8002B474(s32 arg0);
void func_8002B668(u32 arg0);
void func_8002B638(u32 arg0);
void func_8001AF94(void);
void func_8002CB14(DrawEnvPsx *env);

void func_800CAD5C(s32 arg0, s32 arg1);
s32 func_8001B0A0(u8 *arg0);
extern POLY_FT4 D_800E76E8;

/* menu3: the two RECTs func_800AD7B0 and func_800AFEDC share in rodata (one copy, apart from func_800B2F9C's). */
typedef struct Rect800AD7B0 {
    s16 x, y, w, h;
} Rect800AD7B0;
/* menu3: the link versus packets (func_800AFEDC): this side's at D_801FAEF8, the other side's at D_801D0AF8. */
extern s32 *D_801D0AF8_p;
extern s32 *D_801FAEF8_p;
extern u8 D_801FBE60[];
extern u8 D_801FBE70[];
extern u8 D_8004578D;
extern u8 D_800D57E0[];
extern u8 D_800D57E8[];
extern RECT D_800D57F0;
extern RECT D_800D57F8;
void func_800AFC38(Task206 *arg0);
u8 func_800B0AB0(s32 arg0);
extern s8 D_800453ED_a[];  /* D_800453ED as an array, for retail's order against stores through a pointer */
extern const Rect800AD7B0 D_800536C0;
extern const Rect800AD7B0 D_800536C8;
/* menu3: the part-name list box (func_80090498; AC1 NameList7C + 4): the four arrow tasks (0x88-0x94), the name's
   kind and length (0x99, 0x9A), the line count (0x9B), the last line's width (0x9C), the top line (0x9D, by eights),
   the cursor's column and row (0xA0, 0xA1). */
typedef struct Sub80090498 {
    u8 _pad0[0x8];
    Task206 *unk8;
    Task206 *unkC;
    Task206 *unk10;
    Task206 *unk14;
    u8 _pad18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 _pad1E[0x2];
    u8 unk20;
    u8 unk21;
} Sub80090498;
typedef struct Obj80090498 {
    TASK_HEAD
    Sub80090498 unk80;
} Obj80090498;
/* The part-name list's lines (func_800900E8): 0x26 bytes each. */
typedef struct Line8019F3F0 {
    u8 c[0x26];
} Line8019F3F0;
extern Line8019F3F0 D_8019F3F0[];
void func_80090D20(Task206 *arg0);
void func_80090498(Obj80090498 *arg0);
void func_800BE340(Obj800C028C *arg0);
void func_800B6F4C(Obj800B7388 *arg0);

void func_800B0FE4(Task206 *arg0);
void func_800B0F94(Obj800B0F94 *arg0);

extern u8 D_8019F250;
extern u8 D_80036FB5;
void func_8007E730(void);
void func_8008284C(Obj800862DC *arg0);

/* func_8008DA5C's part model task (AC1 func_80080224's in MOA's layout): kind and flags at 0xE/0xC, the waited-on
   task at 0x70, the position at 0x4C-0x54; D_800D4544's rows with their offset table at 0xC. */
typedef struct Obj8008DA5C {
    u8 _pad0[0xA];
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    u8 _pad18[0x2C];
    u16 unk44;
    u16 unk46;
    u16 unk48;
    u8 _pad4A[0x2];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x18];
    void *unk70;
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
} Obj8008DA5C;
typedef struct Tab8008DA5C {
    u8 _pad0[0xC];
    Pos8 *pos;
} Tab8008DA5C;

/* The HUD text task func_8006F6D4 draws (AC1 DrawEnv201's text in MOA's layout): the string at 0xC, the font
   (4, 6, 8 or 16) at 0x10, the position at 0x4C/0x50. */
typedef struct Txt8006F6D4 {
    u8 _pad0[0x8];
    u16 state;
    u8 _padA[0x2];
    u8 *str;
    u8 kind;
    u8 _pad11[0x3];
    u16 depth;
    u16 mode;
    u8 _pad18[0x4];
    u32 *ot[2];
    u8 _pad24[0x28];
    s32 x;
    s32 y;
} Txt8006F6D4;
void func_8006F6D4(Txt8006F6D4 *env);
void func_8006F938(Txt8006F6D4 *env, s16 x, s16 y, s16 w, s16 h, u16 u, u16 v, s32 col, s32 icon);
/* func_8006F6D4 calls it with int arguments (u unextended). */
typedef void (*Glyph8006F938)(Txt8006F6D4 *, s32, s32, s32, s32, s32, s32, s32, s32);
/* func_800C98FC's view of func_800C97DC's task block (Sub800CA280's): the cursor task at 0x14, the cursor at 0x27,
   the mode at 0x29, the row count at 0x2A and the rows' disabled bits at 0x2B. */
typedef struct Sub800C98FC {
    u8 _pad0[0x14];
    Task206B *unk14;
    u8 _pad18[0xF];
    u8 unk27;
    u8 _pad28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
} Sub800C98FC;
typedef struct Obj800C98FC {
    TASK_HEAD
    Sub800C98FC unk80;
} Obj800C98FC;
extern u8 D_800D649C[];
extern u8 D_800D6478[];
extern u8 D_800D64C0[][13];

void func_800C9BE4(Obj800C9BE4 *arg0);
void func_800C98FC(Obj800C98FC *arg0);

void func_800C849C(Task206 *arg0);
void func_800C8444(Task206 *arg0);

/* menu2: the part tables as func_8008374C reads them: energy, weight and a third value at 0x28/0x2A/0x2C. */
typedef struct Rec3C_m2 {
    u8 _pad0[0x28];
    u16 en;
    u16 wt;
    u16 x2C;
    u8 _pad2E[0xE];
} Rec3C_m2;
typedef struct Rec38_m2 {
    u8 _pad0[0x28];
    u16 en;
    u16 wt;
    u16 x2C;
    u8 _pad2E[0xA];
} Rec38_m2;
typedef struct Rec48_m2 {
    u8 _pad0[0x28];
    u16 en;
    u16 wt;
    u16 x2C;
    u8 _pad2E[0x1A];
} Rec48_m2;
typedef struct Rec34_m2 {
    u8 _pad0[0x28];
    u16 en;
    u16 wt;
    u16 x2C;
    u8 _pad2E[0x6];
} Rec34_m2;
typedef struct Rec2C_m2 {
    u8 _pad0[0x28];
    u16 en;
    u16 wt;
} Rec2C_m2;
typedef struct Rec30_m2 {
    u8 _pad0[0x28];
    u16 en;
    u16 wt;
    u16 x2C;
    u8 _pad2E[0x2];
} Rec30_m2;
typedef struct Rec60_m2 {
    u8 _pad0[0x28];
    u16 en;
    u16 wt;
    u16 x2C;
    u8 _pad2E[0x32];
} Rec60_m2;
extern Rec3C_m2 D_800CE690_r[];
extern Rec38_m2 D_800CEAC8_r[];
extern Rec48_m2 D_800CED30_r[];
extern Rec34_m2 D_800CF870_r[];
extern Rec2C_m2 D_800CFD50_r[];
extern Rec34_m2 D_800D01C8_r[];
extern Rec34_m2 D_800D0DF8_r[];
extern Rec30_m2 D_800D0F30_r[];
extern Rec60_m2 D_800D11D0_r[];
extern Rec30_m2 D_800D17D0_r[];
extern u8 D_800D2774[];
extern u8 D_8019F260[];
u8 func_800911A0(u16 arg0, s8 arg1);
void func_8008374C(Obj800862DC *arg0);

Model8008996C *func_80081248(u32 *arg0);

/* menu3: D_80036FEC as the shop's part counts (func_800A01B4): the stock bytes, then the owned bytes at 0x100. */
typedef struct Cnt800A01B4 {
    u8 stock[0x100];
    u8 owned[0x100];
} Cnt800A01B4;
extern Cnt800A01B4 D_80036FEC_o;
/* func_800C5908: the twelve part bytes copied whole, byte aligned. */
typedef struct Blk800C5908 {
    u8 b[12];
} Blk800C5908;

/* The task func_800BACE8 makes (func_800BB12C's): four sprite slots at 0x94, the rows' flag bytes at 0xA4-0xAC,
   the list top and cursor at 0xAE/0xAF. */
typedef struct Sub800BACE8 {
    u8 _pad0[0x14];
    Task206 *unk14[4];
    u8 unk24[9];
    u8 _pad2D;
    u8 unk2E;
    u8 unk2F;
} Sub800BACE8;
typedef struct Obj800BACE8 {
    TASK_HEAD
    Sub800BACE8 unk80;
} Obj800BACE8;
/* func_800BACE8's view of D_8004B5A0: two halfwords at 0xDE/0xE0. */
typedef struct View8004B5A0 {
    u8 _pad0[0xDE];
    u16 unkDE;
    u16 unkE0;
} View8004B5A0;
void func_800BB12C(Obj800BB12C *arg0);
void func_800BAC54(Obj800BAC54 *arg0);
Obj800BACE8 *func_800BACE8(u8 a, u8 b);

void func_800C0878(Obj800C0878 *arg0);
/* menu5: the shop's stats panel (func_8009D148, AC1 func_80090E88): each category's part table through AC1's
   ShopXXX record views (c_syms aliases), the weapons' 24-byte records, the label lists and the value strings. */
extern ShopHead D_800CE690_m5[];
extern ShopCore D_800CEAC8_m5[];
extern ShopLegs D_800CED30_m5[];
extern ShopRec52 D_800CF870_m5[];
extern ShopRec44 D_800CFD50_m5[];
extern ShopRec52b D_800D01C8_m5[];
extern ShopRec52 D_800D0DF8_m5[];
extern ShopRec48 D_800D0F30_m5[];
extern ShopRec96 D_800D11D0_m5[];
extern ShopRec48 D_800D17D0_m5[];
extern ShopRec44b D_800D1AA0_m5[];
extern ShopWpn D_800D1DE4[];
extern ShopWpn D_800D1F64[];
extern ShopWpn D_800D21D4[];
extern u8 *D_800D279C[];
extern u8 *D_800D27DC[];
extern u8 *D_800D2810[];
extern u8 *D_800D2844[];
extern u8 *D_800D2868[];
extern u8 *D_800D2880[];
extern u8 *D_800D28A4[];
extern u8 *D_800D28C4[];
extern u8 *D_800D28E4[];
extern u8 *D_800D2904[];
extern u8 *D_800D2924[];
extern u8 *D_800D2938[];
extern u8 *D_800D2988[];
extern u8 *D_800D2990[];
extern u8 *D_800D29A0;
extern u8 *D_800D29A4;
extern u8 *D_800D29A8[];
extern u8 *D_800D29BC[];
extern u8 *D_800D29D0[];
extern u8 *D_800D29DC[];
extern u8 D_8019FF50[16][10];
void func_8009D148(s8 arg0, s16 arg1);

extern u8 D_80036FB7;
void func_80089750(Task206 *arg0);

/* A part's name as code ranges (func_800900E8): eight single codes (0xFFFF = none), then a run's first and last. */
typedef struct Name800900E8 {
    u16 w[10];
} Name800900E8;
extern Name800900E8 D_800CDA84[];

/* The frame buffers as the garage preview sees them (func_80088924): a DRAWENV at 0x200. */
typedef struct Buf80088924 {
    u8 _pad0[0x200];
    DrawEnvPsx draw;
    u8 _pad25C[0x14458 - 0x25C];
} Buf80088924;
extern Buf80088924 D_801D1500_pv[2];
extern u8 D_800CD7F0[];
extern u8 D_800CD7FC[];
extern u8 D_800CD808[];
extern u8 D_800CD814[];
extern s32 D_8004B710;
void func_80088924(Obj800862DC *arg0);
/* menu3: func_800967C4 */
extern u8 D_8003EACA;
extern u8 D_800CDF14[];
void func_800C6480(u8 *arg0);
extern RECT D_800CD9AC;
extern RECT D_800CD9A4;

/* menu7: func_8007FF10's slider label task (created by func_8007FDF4): the value pointer at 4, the text at 8, the mode at 0x10. */
typedef struct Sub8007FF10 {
    Obj80056EF4 *unk0;
    u8 *unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 _padE[0x2];
    u8 unk10;
    u8 unk11;
} Sub8007FF10;
typedef struct Obj8007FF10 {
    TASK_HEAD
    Sub8007FF10 unk80;
} Obj8007FF10;
void func_8007FF10(Obj8007FF10 *arg0);

/* menu7: func_8007F8A8's settings page (func_8007F714's task): seven values at 0, their name, gauge and slider tasks
   at 8/0x24/0x40, the caption at 0x5C, the cursor bytes at 0x68/0x69. */
typedef struct Sub8007F8A8 {
    u8 unk0[8];
    Obj80056EF4 *unk8[7];
    Obj80056EF4 *unk24[7];
    Obj8007FDF4 *unk40[7];
    Obj80056EF4 *unk5C;
    Task206 *unk60;
    Task206 *unk64;
    u8 unk68;
    u8 unk69;
} Sub8007F8A8;
typedef struct Obj8007F8A8 {
    TASK_HEAD
    Sub8007F8A8 unk80;
} Obj8007F8A8;
extern u8 D_800CD85C[];
extern u8 D_800CD874[];
void func_8007FAD8(u8 *arg0);
void func_8007FCCC(Obj8007FCCC *arg0);
void func_8007FD34(u8 *arg0);
Obj8007FDF4 *func_8007FDF4(u8 arg0, u8 arg1, u8 *arg2, u8 arg3);

void func_800800DC(Obj8007F8A8 *arg0);
void func_8007F8A8(Obj8007F8A8 *arg0);

/* menu3: the AC's stats screen (func_80092BB4). The parts' stat halfwords: a weapon's power (0x14), the third stat
   (0x2C), the two defences (0x2E, 0x30), the legs' stability and mobility (0x36, 0x38) and stability rating (0x40). */
typedef struct Stat80092BB4 {
    u8 _pad0[0x14];
    u16 unk14;
    u8 _pad16[0x16];
    u16 unk2C;
    u16 unk2E;
    u16 unk30;
    u8 _pad32[0x4];
    u16 unk36;
    u16 unk38;
    u8 _pad3A[0x6];
    u16 unk40;
} Stat80092BB4;
/* The 0x18-byte weapon records (D_800D1DE4, D_800D1F64, D_800D21D4): the power at 0x14. */
typedef struct Wpn80092BB4 {
    u8 _pad0[0x14];
    u16 unk14;
    u8 _pad16[0x2];
} Wpn80092BB4;
/* The generators (D_800D11D0, 0x60 bytes): a byte at 0x2C, a halfword at 0x2E, four rows of six halfwords at 0x30. */
typedef struct Gen80092BB4 {
    u8 _pad0[0x2C];
    u8 unk2C;
    u8 _pad2D;
    u16 unk2E;
    s16 slot[4][6];
} Gen80092BB4;
/* The grade letters' pointers, copied to the stack. */
typedef struct Grade80092BB4 {
    u8 *p[5];
} Grade80092BB4;
extern Wpn80092BB4 D_800D1DE4_w[];
extern Wpn80092BB4 D_800D1F64_w[];
extern Wpn80092BB4 D_800D21D4_w[];
extern Gen80092BB4 D_800D11D0_g[];
extern u8 D_800453E8[];
extern u8 D_8019F350[];
extern u8 D_8019F370[];
extern u8 D_8019F380[];
extern u8 D_80052EDC[];
extern u8 D_80052EE4[];
extern u8 D_80052EE8[];
extern u8 D_80052EF0[];
extern u8 D_80052EF8[];
void func_800936A8(Task206 *arg0);
/* func_800BB93C's view of the arena/shop task's block at 0x80: the two file buffers at 0x38/0x3C, the row tables at
   0x40/0x44, the speed at 0x50, the result and flag bytes at 0x54/0x58, the mode at 0x5D and the counts at 0x5F-0x61. */
typedef struct Sub800BB93C {
    u8 _pad0[0xC];
    Task206 *unkC;
    Task206 *unk10;
    u8 _pad14[0x4];
    void *unk18;
    u8 _pad1C[0x10];
    Task206 *unk2C;
    Task206 *unk30;
    u8 _pad34[0x4];
    u8 *unk38;
    u8 *unk3C;
    u8 *unk40;
    u8 *unk44;
    u8 _pad48[0x8];
    s32 unk50;
    u8 *unk54;
    u8 *unk58;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E;
    u8 unk5F;
    u8 unk60;
    u8 unk61;
    u8 _pad62[0x4];
    u8 unk66;
    u8 _pad67;
    u8 unk68;
    u8 unk69;
} Sub800BB93C;
typedef struct Obj800BB93Cb {
    TASK_HEAD
    Sub800BB93C unk80;
} Obj800BB93Cb;
extern Task206 *D_801FC750[3][6];

void func_800BBDC8(Obj800BB93C *arg0);
void func_800806B0(Obj800806B0 *arg0);
void func_80080570(Obj80080570 *arg0);
void func_80080610(Obj80080570 *arg0);

extern u8 D_800CD9EC[];

/* menu7: func_8007E164's byte-aligned copies of its two messages (12 and 17 bytes), and the core and generator
   records' limits at 0x32 (weight for the core D_800CEAC8, energy for the generator D_800CED30). */
typedef struct Str12_m7 {
    u8 b[12];
} Str12_m7;
typedef struct Str17_m7 {
    u8 b[17];
} Str17_m7;
typedef struct Rec38_m7 {
    u8 _pad0[0x28];
    u16 en;
    u8 _pad2A[0x8];
    u16 x32;
    u8 _pad34[0x4];
} Rec38_m7;
typedef struct Rec48_m7 {
    u8 _pad0[0x28];
    u16 en;
    u8 _pad2A[0x8];
    u16 x32;
    u8 _pad34[0x14];
} Rec48_m7;

/* menu8: func_800C792C's task: the save list's page (0xA8) and its arrow sprites at 0x88/0x8C. */
typedef struct Sub800C792C {
    u8 _pad0[0x8];
    Task206 *unk8;
    Task206 *unkC;
    u8 _pad10[0x18];
    u8 unk28;
} Sub800C792C;

typedef struct Obj800C792C {
    TASK_HEAD
    Sub800C792C unk80;
} Obj800C792C;

extern u8 D_801FC798[];
void func_80058CEC(u8 *arg0, s32 arg1);
void func_800C792C(Obj800C792C *arg0);

/* menu8: func_800C71DC's task as func_800C8B88 sees it: the list sprite at 0x94, the mode byte at 0xAC. */
typedef struct Sub800C8B88 {
    u8 _pad0[0x4];
    Task206 *unk4;
    u8 _pad8[0xC];
    Task206B *unk14;
    u8 _pad18[0xE];
    u8 unk26;
    u8 _pad27[0x5];
    u8 unk2C;
} Sub800C8B88;

typedef struct Obj800C8B88 {
    TASK_HEAD
    Sub800C8B88 unk80;
} Obj800C8B88;

extern u8 *D_800CDA1C;
extern u8 *D_800CDA20;
extern u8 *D_800CDA24;
extern u8 *D_800CDA28[];
void func_8008CDF4(Obj8008CDF4 *arg0);
void func_8008BDF0(Obj8008B9BC *arg0);
void func_800BB730(Obj800BB6B4 *arg0);
void func_800BB8AC(Obj800BB6B4 *arg0);
void func_800BB6B4(Obj800BB6B4 *arg0);
void func_800BB660(Task206 *arg0);
/* menu7: func_80081550's model part task (AC1 func_80072C80's Task3748 in MOA's layout): the slot at 0x80, the parent
   and the second parent at 0x84/0x88; its owner (the parts page task) as func_80081550 reads it. */
typedef struct Sub80081550 {
    u16 unk0;
    u8 _pad2[0x2];
    void *unk4;
    void *unk8;
} Sub80081550;
typedef struct Task80081550 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 _pad3[0x3];
    u8 unk6;
    u8 _pad7[0x3];
    s16 unkA;
    u16 unkC;
    u16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    u8 _pad18[0x2C];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    u8 _pad4A[0x2];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    u8 _pad58[0x18];
    void *unk70;
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
    Sub80081550 unk80;
} Task80081550;
typedef struct Own80081550 {
    u8 _pad0[0x88];
    u8 unk88;
    u8 unk89;
    u8 _pad8A[0x2];
    Task80081550 *unk8C;
    Task80081550 *unk90;
    u8 _pad94[0x4];
    u16 unk98;
} Own80081550;
void func_80081DF8(Task206 *arg0);
Model8008996C *func_80081550(Own80081550 *owner, s32 kind, void *a, void *b, s32 var);
/* menu2: func_800723F4's copy of the twelve key words it remaps (the byte halves swapped bit by bit). */
typedef struct Keys800723F4 {
    s32 v[12];
} Keys800723F4;
void func_800723F4(s32 *arg0);

/* menu2: the save block layout func_800725D4 copies by: each field's start, source offset and length (11), the
   five and two sub-field lengths of fields 8 and 2. */
extern s16 D_800CD1A0[11];
extern s16 D_800CD1B8[11];
extern s16 D_800CD1D0[11];
extern s16 D_800CD1E8[5];
extern s16 D_800CD1F4[2];
/* The two 0x100-byte halves func_800725D4 copies field by field. */
typedef struct Save800725D4 {
    u8 a[0x100];
    u8 b[0x100];
} Save800725D4;
void func_800725D4(Save800725D4 *src, Save800725D4 *dst);
/* menu8: the save list's task as func_800C7B20 sees it: the scroll speed (16.16) at 0xA0, the cursor row 0xA6,
 * the page 0xA8, the mode byte 0xAC and the picked entry 0xAD. */
typedef struct Sub800C7B20 {
    u8 _pad0[0x20];
    u32 unk20;
    u8 _pad24[0x2];
    u8 unk26;
    u8 _pad27;
    u8 unk28;
    u8 _pad29[0x3];
    u8 unk2C;
    u8 unk2D;
} Sub800C7B20;

typedef struct Obj800C7B20 {
    TASK_HEAD
    Sub800C7B20 unk80;
} Obj800C7B20;

void func_800C7F74(Obj800C7748 *arg0);
void func_800C80C4();
void func_800CA32C(void);
void func_800CAB78(void);
void func_800C8F58();
void func_800C84F4(Obj800C7B20 *arg0);
void func_800C7B20(Obj800C7B20 *arg0);

/* menu3: the overlay's main (func_800A69C8; AC1 func_8009B414). MOA's task as the frame loop runs it (0xF0 bytes, AC1's
   Task9B414 four bytes on from 0x18): the kind 0xA and its arguments, the colour set 0x16, the two buffers' packets 0x1C,
   the matrix 0x24, rotation 0x44, translation 0x4C, scale 0x5C, the object record 0x6C, the parent 0x70, the step 0x78
   and the end call 0x7C. */
typedef struct Task800A69C8 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 _pad7[0x3];
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u8 _pad10[0x6];
    u16 unk16;
    u8 _pad18[0x4];
    u8 *unk1C[2];
    MATRIX m;
    SVECTOR rot;
    VECTOR trans;
    VECTOR scale;
    Obj2320 *obj;
    struct Task800A69C8 *parent;
    void (*unk74)();
    void (*unk78)();
    void (*unk7C)();
    u8 _pad80[0x70];
} Task800A69C8;
/* The active task list (D_801D0C90): its end, then the entries. */
typedef struct List800A69C8 {
    Task800A69C8 **end;
    Task800A69C8 *list[1];
} List800A69C8;
typedef struct Rect800A69C8 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect800A69C8;
/* The mission record's bytes the main tests on the way back (D_8004AC50): the mission (0), a flag (4), bits (0x26). */
typedef struct Rec8004AC50 {
    u8 unk0;
    u8 _pad1[0x3];
    s8 unk4;
    u8 _pad5[0x21];
    u8 unk26;
} Rec8004AC50;
extern List800A69C8 D_801D0C90_l;
extern Obj2320 D_801B1A88_o[];
extern Rec8004AC50 D_8004AC50_r;
extern Rect800A69C8 D_801A5870;
extern MATRIX D_800CE1E0[];
extern u8 D_800D45F4[];
extern u8 D_800D45FC[];
extern u8 D_800D4604[];
extern u8 D_800D460C[];
extern u8 D_800D4614[];
extern u8 D_800D461C[];
extern u8 D_800D4624[];
extern u8 D_8004B669;
void func_800122F0();
void func_8002C99C();
void func_80029F94();
void func_800299B4();
void func_80029644();
void func_80029B54();
void func_8006F104();
void func_8002D3D8();
/* menu2: a Save800725D4's second half as a GNU statement expression, a compiler temporary that loop.c hoists out
   of inner loops (func_800725D4, func_800728F4); `p->b[i]` folds 0x100 into the store. m2c's and the permuter's
   C parsers have no statement expressions: the plain member there. */
#if defined(M2CTX) || defined(PERMUTER)
#define SAVE_B_M2(p) ((p)->b)
#else
#define SAVE_B_M2(p) ({ (p)->b; })
#endif
void func_800728F4(u8 *src, Save800725D4 *dst);
/* menu8: the save list's task (func_800C71DC creates it): the title and arrow sprites at 0x84-0x90, the scroll
 * speed at 0xA0 (16.16), the cursor row 0xA6, the page 0xA8, the mode byte 0xAC. */
typedef struct Sub800C71DC {
    u8 _pad0[0x4];
    Task206 *unk4;
    Task206 *unk8;
    Task206 *unkC;
    Task206 *unk10;
    u8 _pad14[0xC];
    u32 unk20;
    u8 _pad24[0x2];
    u8 unk26;
    u8 _pad27;
    u8 unk28;
    u8 _pad29[0x3];
    u8 unk2C;
} Sub800C71DC;

typedef struct Obj800C71DC {
    TASK_HEAD
    Sub800C71DC unk80;
} Obj800C71DC;
Obj800C71DC *func_800C71DC(u8 arg0);

extern u8 D_8004A7C4;
void func_800C57C4(void);

/* menu5: the paint screen's sample picker task (func_80076064, func_8007646C; AC1's Sample7C with the page at
   0x4A, the cell at 0x4B/0x4C, the scroll at 0x4E and the mode at 0x50). */
typedef struct Sub80076064 {
    u8 _pad0[0x2C];
    u8 *unk2C;
    Task206 *unk30;
    Task206 *unk34;
    Task206 *unk38;
    Task206 *unk3C;
    Task206 *unk40;
    Task206 *unk44;
    u8 unk48;
    u8 unk49;
    u8 unk4A;
    s8 unk4B;
    s8 unk4C;
    u8 _pad4D;
    u16 unk4E;
    u8 unk50;
} Sub80076064;
typedef struct Obj80076064 {
    TASK_HEAD
    Sub80076064 unk80;
} Obj80076064;
void func_80076064(Obj80076064 *arg0);
void func_80076EC4(s8 *arg0, s8 *arg1);
void func_800762FC(Obj800762FC *arg0);
/* menu2: the career record func_80072A64 loads (at 0x230 of the save buffer): the loadout, the AC's id bytes and
   colour word, the money, the emblem rows, the part stock block (0xC8, func_800728F4's source), the key
   config. */
typedef struct Blk24_m2 {
    u8 b[0x24];
} Blk24_m2;
typedef struct Rec80072A64 {
    Fit80099EAC fit;
    u8 unkC;
    u8 unkD;
    s16 unkE;
    s32 unk10;
    Blk24_m2 unk14;
    u8 _pad38[0x98 - 0x38];
    Blk800C6890 unk98;
    u8 unkC8[0x200];
    u8 _pad2C8[0xB60 - 0x2C8];
    KeyCfg206 keys;
    u8 _padB98[0xBD8 - 0xB98];
    u8 unkBD8;
    u8 unkBD9;
    u8 unkBDA;
    u8 unkBDB;
    u8 unkBDC;
} Rec80072A64;
void func_80072A64(u8 *arg0);
/* menu7: the part tables as func_8007E730 sums them: price at 0x24, energy 0x28, weight 0x2A, the third value at 0x2C,
   the core's and generator's limit at 0x32 (`_p` aliases in c_syms). */
typedef struct Part3C_m7 {
    u8 _pad0[0x24];
    s32 price;
    u16 en;
    u16 wt;
    u16 x2C;
    u8 _pad2E[0xE];
} Part3C_m7;
typedef struct Part38_m7 {
    u8 _pad0[0x24];
    s32 price;
    u16 en;
    u16 wt;
    u16 x2C;
    u8 _pad2E[0x4];
    u16 x32;
    u8 _pad34[0x4];
} Part38_m7;
typedef struct Part48_m7 {
    u8 _pad0[0x24];
    s32 price;
    u16 en;
    u16 wt;
    u16 x2C;
    u8 _pad2E[0x4];
    u16 x32;
    u8 _pad34[0x14];
} Part48_m7;
typedef struct Part34_m7 {
    u8 _pad0[0x24];
    s32 price;
    u16 en;
    u16 wt;
    u16 x2C;
    u8 _pad2E[0x6];
} Part34_m7;
typedef struct Part2C_m7 {
    u8 _pad0[0x24];
    s32 price;
    u16 en;
    u16 wt;
} Part2C_m7;
typedef struct Part30_m7 {
    u8 _pad0[0x24];
    s32 price;
    u16 en;
    u16 wt;
    u16 x2C;
    u8 _pad2E[0x2];
} Part30_m7;
typedef struct Part60_m7 {
    u8 _pad0[0x24];
    s32 price;
    u16 en;
    u16 wt;
    u16 x2C;
    u8 _pad2E[0x32];
} Part60_m7;
extern Part3C_m7 D_800CE690_p[];
extern Part38_m7 D_800CEAC8_p[];
extern Part48_m7 D_800CED30_p[];
extern Part34_m7 D_800CF870_p[];
extern Part2C_m7 D_800CFD50_p[];
extern Part34_m7 D_800D01C8_p[];
extern Part34_m7 D_800D0DF8_p[];
extern Part30_m7 D_800D0F30_p[];
extern Part60_m7 D_800D11D0_p[];
extern Part30_m7 D_800D17D0_p[];

/* menu7: the garage menu task (func_8007CAC8 steps it; AC1 func_80070A44's in MOA's layout): the cursor task at 0x80
   (its block's byte 0 is the cursor), the preview at 0x88, eight row tasks at 0x8C, the scroll arrows at 0xAC/0xB0,
   the scroll offset at 0xB4, the dialog answer at 0xB6. */
typedef struct Sub8007CAC8 {
    Task206 *unk0;
    u8 _pad4[0x4];
    Task206 *unk8;
    Task206 *unkC[8];
    Task206 *unk2C;
    Task206 *unk30;
    u8 unk34;
    u8 _pad35;
    u8 unk36;
} Sub8007CAC8;
typedef struct Obj8007CAC8 {
    TASK_HEAD
    Sub8007CAC8 unk80;
} Obj8007CAC8;
extern Fit80099EAC D_80045940_f[];
extern RECT D_800CD994;
extern RECT D_800CD99C;
void func_80080AA8();
void func_800807E4();
void func_80092A34();
void func_8007ED74();
void func_800809C8();
void func_8007EEE8();
void func_8007DA68();
void func_8007DBD8();
void func_8007F6C4();
void func_80091204();
void func_8007CAC8(Obj8007CAC8 *arg0);

extern Fit80099EAC D_8004594C_f[];
extern Blk8B D_8004A7D8_b[];
/* menu8: func_800C97DC's task as its step func_800C9D48 sees it: the scroll speed (16.16) at 0xA0, the cursor
 * 0xA7, the mode byte 0xA9, the row count 0xAA and the disabled-row bits 0xAB. */
typedef struct Sub800C9D48 {
    u8 _pad0[0x20];
    u32 unk20;
    u8 _pad24[0x3];
    u8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
} Sub800C9D48;

typedef struct Obj800C9D48 {
    TASK_HEAD
    Sub800C9D48 unk80;
} Obj800C9D48;
void func_800C9D48(Obj800C9D48 *arg0);

void func_800CA4C8(Obj800CA4C8 *arg0);
void func_800CA7BC(Task206 *arg0);
void func_800C8E2C(Obj800C71DC *arg0);
/* menu3: the arena list's task as func_800BF85C sees it: the arrow and label sprites at 0x9C-0xA8, the record
 * table at 0xC4, the stage at 0xDD, the sound key at 0xE4, the list top and cursor at 0xE8/0xE9, the saved
 * D_8003EA78 at 0xEA. */
typedef struct Sub800BF85C {
    u8 _pad0[0x1C];
    Task206 *unk1C;
    Task206 *unk20;
    Task206 *unk24;
    Task206 *unk28;
    u8 _pad2C[0x18];
    Rec0C *unk44;
    u8 _pad48[0x15];
    u8 unk5D;
    u8 _pad5E[0x6];
    u16 unk64;
    u8 _pad66[0x2];
    u8 unk68;
    u8 unk69;
    u8 unk6A;
} Sub800BF85C;

typedef struct Obj800BF85C {
    TASK_HEAD
    Sub800BF85C unk80;
} Obj800BF85C;
extern Blk800C9178 D_80046200[];

void func_800C00B4(Task206 *arg0);
void func_800BFDE8(Task206 *arg0);
void func_800BFE2C(void);
void func_800BF85C(Obj800BF85C *arg0);

void func_8007646C(Obj80076064 *arg0);

void func_80076AC0(Obj80076AC0 *arg0);
void func_80076B34(Obj80076AC0 *arg0);
void func_80076BA8(TaskA1_80068A20 *arg0);
void func_80076E7C(Task206 *arg0);
extern RECT D_800D6440;
extern RECT D_800D6448;
extern RECT D_800D6450;
extern RECT D_800D6458;
extern const s32 D_80054120_w[];
extern const s32 D_80054134_w[];
extern const s32 D_80054148_w[];
extern const s32 D_8005415C_w[];

/* menu5: the older save record func_80072E54 loads (func_80072A64's Rec80072A64 with the part block at 0xC8 in the
   old format, func_800725D4's source, and the key config at 0xAA0). */
typedef struct Rec80072E54 {
    Fit80099EAC fit;
    u8 unkC;
    u8 unkD;
    s16 unkE;
    s32 unk10;
    Blk24_m2 unk14;
    u8 _pad38[0x98 - 0x38];
    Blk800C6890 unk98;
    u8 unkC8[0xAA0 - 0xC8];
    KeyCfg206 keys;
    u8 _padAD8[0xB18 - 0xAD8];
    u8 unkB18;
    u8 unkB19;
    u8 unkB1A;
} Rec80072E54;
void func_80072E54(u8 *arg0);
/* func_800BBEA8: a row of the arena list: the two strings of a record and its index. */
typedef struct Row800BBEA8 {
    u8 *unk0;
    u8 *unk4;
    u8 unk8;
    u8 _pad9[0x3];
} Row800BBEA8;
void func_800BC420();
void func_800BCB4C(Obj800BB93Cb *arg0);

extern u8 D_8004AB2A;
void func_800BBEA8(Obj800BB93Cb *arg0);

extern u8 D_801FBF30[];
extern u8 *D_800D5CB4[];
/* menu6: the AC build func_800A7BB4 (AC1 func_8009C964 with fixed-point math): the AC record at D_800453E8 (0x3A0
   each), its weapon slots (0x3E from 0x88), and the part tables as it reads them. */
typedef struct Back6_800A7BB4 {
    u8 a;
    u8 b;
    u16 c;
    u8 d;
    u8 e;
} Back6_800A7BB4;
typedef struct WBlk800A7BB4 {
    u8 flags;
    u8 x13;
    u16 power;
    s16 x16;
} WBlk800A7BB4;
typedef struct W16_800A7BB4 {
    s16 v[8];
} W16_800A7BB4;
typedef struct Wpn800A7BB4 {
    u8 type;
    u8 x1;
    u8 x2;
    u8 x3;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 x7;
    u8 x8;
    u8 x9;
    u8 xA;
    u8 xB;
    u8 xC;
    u8 _padD;
    u16 xE;
    u16 x10;
    u16 x12;
    s16 x14;
    s16 x16;
    u16 x18;
    u16 x1A;
    u16 x1C;
    u16 x1E;
    s16 x20;
    u8 x22;
    u8 x23;
    WBlk800A7BB4 x24;
    W16_800A7BB4 x2A;
    u8 _pad3A[0x4];
} Wpn800A7BB4;
typedef struct Ac800A7BB4 {
    u32 x0 : 16;
    u32 f16 : 1;
    u32 f17 : 1;
    u32 f18 : 1;
    u32 f19 : 1;
    u32 : 4;
    u32 x3 : 8;
    u8 _pad4[0x2];
    u8 x6;
    u8 x7;
    u8 x8;
    u8 x9;
    u8 xA;
    u8 xB;
    u8 xC;
    u8 xD;
    u8 xE;
    u8 xF;
    u8 x10;
    u8 _pad11;
    u16 x12;
    u16 x14;
    u16 x16;
    u16 x18;
    u16 x1A;
    u16 x1C;
    u16 x1E;
    s16 x20;
    u8 x22;
    u8 x23;
    u8 x24;
    u8 x25;
    u8 x26;
    u8 x27;
    u8 x28;
    u8 x29;
    u8 x2A;
    u8 x2B;
    u8 x2C;
    u8 x2D;
    u8 x2E;
    u8 x2F;
    u8 x30;
    u8 x31;
    u8 x32;
    u8 x33;
    u16 x34;
    u16 x36;
    u16 x38;
    u16 x3A;
    u16 x3C;
    u8 _pad3E[0x18];
    u8 x56[0x10];
    Back6_800A7BB4 x66;
    s16 x6C;
    u8 x6E[0x18];
    u8 x86;
    u8 x87;
    Wpn800A7BB4 wpn[4];
    u8 _pad180[0x220];
} Ac800A7BB4;
/* A weapon's record (0x18): D_800D1DE4 arm weapons from 0xC, D_800D1F64 back units, D_800D21D4 shoulder parts. */
typedef struct WRec800A7BB4 {
    u8 type;
    u8 x1;
    u8 x2;
    s8 x3;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 x7;
    u16 x8;
    u16 xA;
    u16 xC;
    s16 xE;
    u8 x10;
    u8 x11;
    WBlk800A7BB4 x12;
} WRec800A7BB4;
typedef struct GSlot800A7BB4 {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
    u16 e;
    s16 f;
} GSlot800A7BB4;
typedef struct Gen800A7BB4 {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u8 x2C;
    u8 _pad2D;
    GSlot800A7BB4 slot[4];
    u8 _pad5E[0x2];
} Gen800A7BB4;
typedef struct Legs800A7BB4 {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u16 x32;
    u16 x34;
    u8 _pad36[0x2];
    u16 x38;
    u8 x3A;
    u8 _pad3B;
    u16 x3C;
    u16 x3E;
    u16 x40;
    u8 x42;
    u8 _pad43;
    u16 x44;
    u8 _pad46[0x2];
} Legs800A7BB4;
typedef struct Head800A7BB4 {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u8 x32;
    u8 x33;
    u8 x34;
    u8 x35;
    u8 _pad36[0x2];
    u16 x38;
    u8 x3A;
    u8 x3B;
} Head800A7BB4;
typedef struct Core800A7BB4 {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u8 _pad32[0x2];
    u8 x34;
    u8 x35;
    u8 _pad36[0x2];
} Core800A7BB4;
typedef struct Arms800A7BB4 {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u8 _pad32[0x2];
} Arms800A7BB4;
typedef struct Opt800A7BB4 {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
} Opt800A7BB4;
typedef struct Back800A7BB4 {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u16 x2C;
    Back6_800A7BB4 x2E;
} Back800A7BB4;
typedef struct Big800A7BB4 {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u8 _pad2C[0x2];
    u16 x2E;
    u8 x30;
    u8 x31;
    u8 _pad32[0x2];
} Big800A7BB4;
typedef struct Rec30_800A7BB4 {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
} Rec30_800A7BB4;
typedef struct Fit800A7BB4 {
    u8 core;
    u8 _pad1[0x3];
    u8 *arms;
    u8 *legs;
} Fit800A7BB4;
typedef struct Frame800A7BB4 {
    u8 *bytes;
    u8 x4;
    u8 _pad5;
    u16 x6;
    u16 x8;
    u16 xA;
    u16 xC;
    u8 _padE[0x2];
} Frame800A7BB4;
extern Ac800A7BB4 D_800453E8_a7[];
extern Head800A7BB4 D_800CE690_a7[];
extern Core800A7BB4 D_800CEAC8_a7[];
extern Legs800A7BB4 D_800CED30_a7[];
extern Arms800A7BB4 D_800CF870_a7[];
extern Opt800A7BB4 D_800CFD50_a7[];
extern Big800A7BB4 D_800D01C8_a7[];
extern Back800A7BB4 D_800D0DF8_a7[];
extern Rec30_800A7BB4 D_800D0F30_a7[];
extern Gen800A7BB4 D_800D11D0_a7[];
extern Rec30_800A7BB4 D_800D17D0_a7[];
extern WRec800A7BB4 D_800D1DE4_a7[];
extern WRec800A7BB4 D_800D1F64_a7[];
extern WRec800A7BB4 D_800D21D4_a7[];
extern Fit800A7BB4 D_800D4A64[];
extern Frame800A7BB4 D_800D5008[];
extern W16_800A7BB4 D_800D5488[];
extern u8 D_80036FB7;

/* D_800D4544's rows as func_800865B4 reads them: the kind's first sound at 2. */
typedef struct Kind800865B4 {
    u16 unk0;
    u16 unk2;
    u8 _pad4[0xC];
} Kind800865B4;
extern Kind800865B4 D_800D4544_k[];
extern u8 D_80036FB4;
void func_80089514(Task206 *arg0);
void func_80088678(Obj80088678 *arg0);
void func_800887E0(Obj800887E0 *arg0);
void func_80089D90(Obj80089D90 *arg0);
u16 func_80089E4C(Obj80089E4C *arg0, u8 dir);
void func_800865B4(Obj800862DC *arg0);

extern u8 *D_800CD63C_a[];  /* D_800CD63C as the kinds' name table (func_800865B4) */
/* menu2: the HUD kanji font's code ranges (func_8006F104, as AC1's D_800B7470): each range's first Shift-JIS code,
   the page's CLUT and texture x. */
typedef struct Kanji800CC010 {
    u16 code;
    u16 clut;
    u16 x;
} Kanji800CC010;
extern Kanji800CC010 D_800CC010[16];
void func_8006F104(Txt8006F6D4 *env);

extern u8 **D_800D295C[];  /* the garage detail panel's label lists by part kind */
extern u8 D_8019F2C0[16][10];  /* the garage detail panel's value strings */
void func_80083610(s32 arg0, u8 *arg1);
void func_80083DF4(u8 n);
/* func_800B16F8: the four arena counters at D_8003EAB0 as a struct (base register for 2/4/6). */
typedef struct Ctr8003EAB0 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Ctr8003EAB0;
extern Ctr8003EAB0 D_8003EAB0_s;
extern RECT D_801FBE98;
void func_800B1CA4();
/* menu2: func_80070120's search patterns (this game's saves, then two older games'), INCLUDE_RODATA before it. */
extern const s32 D_80051770[];
extern const s32 D_80051784[];
extern const s32 D_80051798[];
extern const s32 D_800517AC[];
extern const s32 D_800517C0[];
extern const s32 D_800517D4[];
void func_80070120(u8 port);
void func_800706FC(u8 port);

/* menu1: the AC ratings func_80070F98 computes from the loadout (func_8007155C's caller passes its record). */
typedef struct Stat80070F98 {
    u16 unk0;  /* defence rating */
    u16 unk2;  /* mobility rating */
    u16 unk4;  /* sum of the head, core, legs and arms' 0x2C values */
    u8 unk6;   /* legs class 1-4 */
    u8 unk7;   /* weapon kind bits */
} Stat80070F98;
/* The part records' common stats as func_80070F98 reads them: weight at 0x28, the 0x2C value, two defences. */
typedef struct Part80070F98 {
    u8 _pad0[0x28];
    u16 wt;
    u16 unk2A;
    u16 unk2C;
    u16 def1;
    u16 def2;
} Part80070F98;
#define PART_70F98(T, k) ((Part80070F98 *)&(T)[k])
/* The legs table D_800CED30 (0x48 bytes) with its stability and mobility. */
typedef struct Legs80070F98 {
    u8 _pad0[0x36];
    u16 stab;
    u16 mob;
    u8 _pad3A[0xE];
} Legs80070F98;
void func_80070F98(Stat80070F98 *arg0);

/* menu5: the save files func_80073424 reads. MOA's own ('N', 0xE80 bytes): the sum at 0x180 over 0xCA8 bytes from
   0x1B0, where the record starts (8 bytes, then Rec80072A64's head, the owned masks, the loadout blocks, the emblem,
   the arena and settings blocks, a flag at 0xCA8). Project Phantasma's ('S', 0xF80) and AC1's (0xE80) records sit at
   0x230 with the sum at 0x200 (Rec80072A64, Rec80072E54). */
typedef struct Blk800_m5 {
    u8 b[0x800];
} Blk800_m5;
typedef struct Blk20_m5 {
    u8 b[0x20];
} Blk20_m5;
typedef struct Blk60_m5 {
    u32 w[0x18];
} Blk60_m5;
typedef struct RecN_m5 {
    u8 _pad0[0x8];
    Fit80099EAC fit;
    u8 unk14;
    u8 unk15;
    u16 unk16;
    s32 unk18;
    Blk24_m2 unk1C;
    Blk60_m5 unk40;
    Blk800C6890 unkA0;
    Blk100 unkD0;
    Blk100 unk1D0;
    Blk800_m5 unk2D0;
    Blk20_m5 unkAD0;
    Blk2C unkAF0;
    KeyCfg206 unkB1C;
    Blk8004B5A0 unkB54;
    Blk8B unkC3C;
    Blk64 unkC44;
    u8 unkCA8;
} RecN_m5;
typedef struct SaveN_m5 {
    u8 _pad0[0x180];
    s32 sum;
    u8 _pad184[0x2C];
    RecN_m5 rec;
} SaveN_m5;
extern const s32 D_8005184C_w[];
extern const s32 D_80051860_w[];
extern RECT D_800CC070;
extern RECT D_800CC078;
extern u8 D_800CC080[];
extern u16 D_8004AC58;
extern s32 D_800CC0C0_t[][8];
extern s32 D_800CC2A0_t[][0x20];
extern s32 D_800CCA20_t[][0x20];
extern u8 D_8019E9D0[];
void func_800A2020();
/* menu6: func_800BED64's view of the arena task's block at 0x80 (the challenge step): the list sprite at 0x1C, the
   rows at 0x44, the opponent's buffer at 0x4C, the flags at 0x5C-0x5E, the player's row 0x61, the card state at
   0x64, the dialog byte 0x67, the list top and cursor at 0x68/0x69. */
typedef struct Sub800BED64 {
    u8 _pad0[0x1C];
    Task206 *unk1C;
    u8 _pad20[0x24];
    Row800BBEA8 *unk44;
    u8 _pad48[0x4];
    u32 *unk4C;
    u8 _pad50[0x4];
    u8 *unk54;
    u8 _pad58[0x4];
    u8 unk5C;
    u8 unk5D;
    u8 unk5E;
    u8 _pad5F[0x2];
    u8 unk61;
    u8 _pad62[0x2];
    u16 unk64;
    u8 _pad66;
    u8 unk67;
    u8 unk68;
    u8 unk69;
} Sub800BED64;
typedef struct Obj800BED64 {
    TASK_HEAD
    Sub800BED64 unk80;
} Obj800BED64;
void func_800BF43C(Obj800BF43C *arg0);
void func_800BED64(Obj800BED64 *arg0);

/* menu6: func_800BD044's view of the arena task's block at 0x80 (the list's pad step): the sprites at 0x0-0x10 and
   0x2C-0x34, the cursor task at 0x1C, the three buffers at 0x38-0x40, the rows at 0x44 (0xB4 further for the
   second list), the opponent's buffer at 0x4C, the scroll speed (16.16) at 0x50, the result bytes at 0x54/0x58,
   the flags at 0x5C-0x61, the card state at 0x64, the list top and cursor at 0x68/0x69. */
typedef struct Sub800BD044 {
    Task206 *unk0;
    Task206 *unk4;
    Task206 *unk8;
    Task206 *unkC;
    Task206 *unk10;
    u8 _pad14[0x8];
    Task206 *unk1C;
    u8 _pad20[0xC];
    Task206 *unk2C;
    Task206 *unk30;
    Task206 *unk34;
    u8 *unk38;
    u8 *unk3C;
    u8 *unk40;
    u8 *unk44;
    u8 _pad48[0x4];
    s32 unk4C;
    u32 unk50;
    u8 *unk54;
    u8 *unk58;
    u8 unk5C;
    u8 unk5D;
    u8 unk5E;
    u8 unk5F;
    u8 unk60;
    u8 unk61;
    u8 _pad62[0x2];
    u16 unk64;
    u8 _pad66[0x2];
    u8 unk68;
    u8 unk69;
} Sub800BD044;
typedef struct Obj800BD044 {
    TASK_HEAD
    Sub800BD044 unk80;
} Obj800BD044;
void func_800BDEE0(Task206 *arg0);
void func_800BDB4C(Task206 *arg0);

void func_800C17BC(void);
extern u8 D_8003EAC9_a[];

#endif /* FDAT206_H */
