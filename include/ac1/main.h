/* AC1's main.h, types and macros only (tools/ac1_types.py; generated, do not edit). */
#ifndef AC1_MAIN_H
#define AC1_MAIN_H

#include "common.h"

/* @types */
typedef struct Obj800138F0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Obj800138F0;

typedef struct Obj80013A88 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 _pad12[0xE];
} Obj80013A88;

typedef struct Elem80015580 {
    u8 unk0;
    u8 unk1;
    u8 unk2[4];
    u8 _pad6[0x22];
} Elem80015580;

typedef struct Obj800158C8 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} Obj800158C8;

typedef struct Obj80015E48 {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    s32 unk4;
    s32 *unk8;
    s32 unkC;
} Obj80015E48;

typedef struct Obj8001654C {
    Obj800158C8 unk0;
    u8 _pad3[0x1];
    s32 unk4;
} Obj8001654C;

typedef struct Obj80016A3C {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 _pad4[4];
} Obj80016A3C;

typedef struct Obj80077854 {
    u8 _pad0[0xE];
    s16 unkE;
} Obj80077854;

typedef struct Obj80013430 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Obj80013430;

typedef struct Elem80015D80 {
    u16 *unk0;
    Obj800158C8 unk4;
    u8 _pad7[5];
} Elem80015D80;

typedef struct Elem80016D64 {
    s16 unk0;
    s8 unk2;
    u8 _pad3[7];
} Elem80016D64;

typedef struct Elem8004C840 {
    s16 unk0;
    u8 _pad2[0x2];
    u32 *unk4;
} Elem8004C840;

typedef struct Obj800121AC {
    u8 _pad0[0x14];
} Obj800121AC;

typedef struct Sub800121AC {
    u8 _pad0[0x5C];
} Sub800121AC;

typedef struct Obj800131D0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Obj800131D0;

/* @externs */

/* fork */
/* libgpu's TIM_IMAGE (ReadTIM's out-record): mode, then the CLUT's and the pixels' rects and data. */
typedef struct MainTim {
    u32 mode;
    void *crect;
    u32 *caddr;
    void *prect;
    u32 *paddr;
} MainTim;
/* fork: libgpu's POLY_FT4 */
typedef struct MainPolyFT4 {
    u8 addr[3];
    u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} MainPolyFT4;
/* fork: the loading screen's pulse (D_80049FA0 as a block): its phase and the textured quad it draws. */
typedef struct MainLoadPulse {
    s32 phase;
    MainPolyFT4 quad;
} MainLoadPulse;

/* fork */
/* The CD request queue's cursors as one block: where the next request is written, and the one being read (func_80015A48). */
typedef struct CdQueue {
    Elem80015580 *w;
    Elem80015580 *r;
} CdQueue;
/* Four bytes copied as one block (lwl/lwr pairs: func_80015B78). */
typedef struct Blk4 {
    u8 b[4];
} Blk4;
/* A CD request queue entry (Elem80015580) as func_80015B78 fills it, word-aligned: the command, the state, the position
 * twice, the destination, the length in sectors and the callback. */
typedef struct CdReq {
    u8 cmd;
    u8 state;
    u8 pos[4];
    u8 pos2[4];
    u8 _padA[2];
    s32 dst;
    u32 len;
    s32 cb;
    u8 _pad18[0x10];
} CdReq;

/* fork */
typedef struct CdlLOCm {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} CdlLOCm;

/* fork */
typedef struct CdlFILEm {
    CdlLOCm pos;
    u32 size;
    char name[16];
} CdlFILEm;

/* fork */
typedef struct XaTrack {
    CdlLOCm loc;
    u8 _pad4[0x20];
} XaTrack;

/* fork */
typedef struct Elem80042A86 {
    s16 id;
    u8 _pad2[6];
} Elem80042A86;

/* fork: a player's record (0x39C bytes; the two at D_80040FA0, the current one at D_80039D18) */
typedef struct Obj80039D18 {
    u8 _pad0[0x254];
    u32 unk254;
    u8 _pad258[0x144];
} Obj80039D18;

/* fork: D_8004A2A4's records as func_80016678 fills them (the file's position and size after the table pointer) */
typedef struct Elem80015D80b {
    u16 *tbl;
    CdlLOCm loc;
    s32 size;
} Elem80015D80b;

/* fork */
/* The serial port's registers (the link cable), reached through D_80039BD4 (0x1F801050): data, status at 0x4, mode,
   control at 0xA, baud divisor at 0xE. The pointer variable itself is not volatile. */
typedef struct SioPort {
    u8 data;    /* 0x0 */
    u8 pad1[3];
    u16 stat;   /* 0x4 */
    u16 pad6;
    u16 mode;   /* 0x8 */
    u16 ctrl;   /* 0xA */
    u16 padC;
    u16 baud;   /* 0xE */
} SioPort;
/* The send transfer as one block (D_8004080C_s, the same address): busy, buffer, bytes left, the DSR level last seen. */
typedef struct LinkXfer {
    s32 busy;   /* 0x0 */
    u8 *buf;    /* 0x4 */
    s32 len;    /* 0x8 */
    s32 dsr;    /* 0xC */
} LinkXfer;
typedef struct Pad80039BEC {
    s32 now;    /* 0x0 */
    s32 mask;   /* 0x4 */
} Pad80039BEC;

/* A file request as the kernel hands it to a device driver (Psy-Q's iob): flags, buffer, length, error code. */
typedef struct Iob800314A0 {
    s32 flags;    /* 0x00: 0x8000 for a non-blocking request */
    s32 unit;     /* 0x04 */
    s32 buf;      /* 0x08 */
    s32 size;     /* 0x0C */
    s32 head;     /* 0x10 */
    s32 fd;       /* 0x14 */
    s32 err;      /* 0x18 */
} Iob800314A0;
#define JTBL_PAD() __asm__(".section .rodata\n\t.word 0\n.section .text")

#endif /* AC1_MAIN_H */
