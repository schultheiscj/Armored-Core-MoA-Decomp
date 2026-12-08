#ifndef MAIN_H
#define MAIN_H

/* The exe unit's own declarations (src/main/main.c). Not included by the other units: each declares the
 * exe functions it calls in its own header. */

#include "common.h"
#include "ac1/main.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "psyq_gpu.h"

/* @types */
/* libgpu's DISPENV (the exe keeps its own SetDefDispEnv, func_80011FF0) */
typedef struct DISPENV {
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0;
    u8 pad1;
} DISPENV;

typedef struct Sub8003EAA0 {
    u8 _pad0[0x250];
    u32 unk250_0 : 16;
    u32 unk250_16 : 1;
    u32 unk250_17 : 1;
    u32 unk250_18 : 1;
    u32 unk250_19 : 1;
    u32 unk250_20 : 1;
    u32 unk250_21 : 1;     /* the port's pad has actuators (func_800174E4) */
    u32 unk250_22 : 10;
} Sub8003EAA0;

/* libgpu's DRAWENV (the exe keeps its own SetDefDrawEnv, func_80011F94) */
typedef struct DRAWENV {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u32 dr_env[16];
} DRAWENV;

/* A CdlLOC copied as bytes (the requests keep it at an odd halfword: lwl/lwr) */
typedef struct CdLoc4 {
    u8 b[4];
} CdLoc4;

/* A CD request in the queue (func_800160C4 queues, the CD callbacks func_80015CB4/func_80015B88 run it) */
typedef struct CdRq {
    u8 kind;               /* 0 free; 0x10 a checked read; 0x30, 0x40 reads; 0x60 ... */
    u8 state;              /* 0 seeking, 1 reading */
    CdLoc4 pos;            /* 0x2: the read's position */
    CdLoc4 loc;            /* 0x6: the request's start */
    u8 _padA[2];
    u8 *cur;               /* 0xC: where the next sector goes */
    u8 *dst;               /* 0x10 */
    s32 left;              /* 0x14: sectors still to read; -1 after a disc error */
    s32 sectors;           /* 0x18 */
    void (*cb)();          /* 0x1C */
    u8 _pad20[0x10];
} CdRq;

/* A disc directory: its sector table, position and size (func_80016AE8) */
typedef struct CdDir {
    u16 *tbl;
    CdLoc4 pos;
    s32 size;
} CdDir;

/* The queue's cursors */
typedef struct CdCur {
    CdRq *w;
    CdRq *r;
} CdCur;

/* The system block the VSync callback (func_800166A0) updates */
typedef struct Sub80043C70 {
    s32 unk0;
    s32 unk4;              /* frame counter */
    void (*unk8)(void);    /* per-frame callback */
    s32 unkC;
    s32 unk10;             /* timer (func_800122F0 waits for 0x140; the loading sprite's phase) */
    POLY_FT4 unk14;        /* the loading sprite (func_80012030) */
    u8 _pad3C[0x64 - 0x3C];
    s32 unk64;
    u8 _pad68[0x78 - 0x68];
    CdRq queue[16];       /* 0x78: the CD request queue */
    CdRq *w;              /* 0x378: write cursor */
    CdRq *r;              /* 0x37C: read cursor */
    u8 _pad380[0x390 - 0x380];
    s32 unk390;            /* event handles (func_80016C10) */
    s32 unk394;
    s32 _pad398;
    s32 unk39C;            /* file handles */
    s32 unk3A0;
    u8 _pad3A4[0x3BC - 0x3A4];
    CdDir dirs[20];        /* 0x3BC: the disc directories (D_8004402C) */
    u16 *alloc;            /* 0x4AC: where the next directory's sector table goes */
} Sub80043C70;

typedef struct Elem80044428 {
    s16 unk0;
    s8 unk2;
    u8 _pad3[0xD];
} Elem80044428;

typedef struct Sub800135DC {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Sub800135DC;

/* A TIM image block: length, then the frame buffer rect, then the pixels */
typedef struct TimBlk {
    s32 len;
    u16 x, y, w, h;
} TimBlk;

/* The pad buffers, 0x22 bytes per port */
typedef struct PadBuf {
    u8 status;
    u8 type;
    u16 buttons;
    u8 _pad4[0x1E];
} PadBuf;

/* The pad buffers and each port's actuator buffer (4 bytes, handed to libpad by func_80017430) */
typedef struct PadArea {
    PadBuf port[2];
    volatile u8 act[2][4];
} PadArea;

/* @data */
extern volatile Sub80043C70 D_80043C70;
extern Sub80043C70 D_80043C70_s;  /* the same block, not volatile (c_syms) */
extern CdRq *D_80043FEC[];  /* D_80043C70.r by its own name (an array: main is -G8) */
extern CdCur D_80043FE8[];   /* D_80043C70's cursors by their own name */
extern CdRq D_80043CE8[16]; /* D_80043C70.queue by its own name */
extern u16 *D_80044038[];    /* D_80043C70.dirs[1].tbl (RTIM.T's sector table) by its own name */
extern u32 *D_800112F0;      /* the fixed picture buffer (a lw macro at -G8: the assembler expands it) */
extern RECT D_8003EA2C[];
extern char D_8003EA68[];    /* a device name (absolute: an array at -G8) */
extern u16 D_8003EC70[];     /* the sector tables' storage */
extern u8 D_80044120[];      /* a flag just past the system block */
extern RECT D_8003EA34[];    /* the screen rect cleared at start-up */
extern u32 *D_800112F8;      /* the end of the fixed buffer (a lw macro at -G8) */
extern u8 D_800A0DB0[];      /* the battle program's stage index (in the program's bss) */
extern s32 D_8003EC50;
extern u8 D_8003EAC9;
extern s32 (*D_80050DDC)(void);  /* the loaded program's entry (its header's second word) */
extern u8 D_8003EA2A, D_8003EA91, D_8003EA92, D_8003EA94, D_8003EA96;  /* gp: defined in main.c */    /* the screen rect ClearImage clears (absolute: an array at -G8) */  /* updated in the VSync interrupt */
extern u8 D_80045198[];
extern Elem80044428 D_80044428[];
extern u8 D_80045928[];
extern u8 D_80045934[];
extern u8 D_80045928_b[];  /* D_80045928 under another name (c_syms) */
extern PadArea D_800458D8;
extern s32 D_8003EA90[];   /* the start of .bss that main() clears (an array: main is -G8) */
extern char D_8003EA5C[] __attribute__((aligned(4)));  /* the path prefix (reached by address, not $gp: an array of unknown size at -G8) */
extern char D_8003EA64[];  /* the path suffix ";1" */

/* @funcs */
void func_8002C134(s32 arg0);   /* ResetGraph */
void func_80028DEC(void);        /* InitGeom */
void func_800A69C8(void);        /* program 206's entry */
void func_80016DB8(void);
void func_80016AE8(u16 arg0, char *name);
void func_80016C10(void);
void func_80012348(s32 arg0, s32 arg1);
s32 func_8002B424(u32 desc, s32 spec, s32 mode, void (*func)());  /* OpenEvent */
s32 func_8002B464(s32 ev);                    /* EnableEvent */
s32 func_8002B564(u32 spec, s32 target, s32 mode);  /* SetRCnt */
s32 func_8002B638(u32 spec);                  /* StartRCnt */
s32 func_8002B4D4(char *name, s32 flag);      /* open */
void func_8002F1D4(void);
void func_800166A0(void);
void func_800158E4(void);
void func_8002C418(s32 arg0);                 /* SetDispMask */
void func_8002C634(RECT *r, s32 r0, s32 g0, s32 b0);  /* ClearImage */
void func_8002CB14(DRAWENV *env);             /* PutDrawEnv */
void func_8002CCE0(DISPENV *env);             /* PutDispEnv */
void func_80011F28(u32 *tim);
void func_80011FF0(DISPENV *env, s16 x, s16 y, s16 w, s16 h);
void func_80011F94(DRAWENV *env, s32 x, s32 y, s32 w, s32 h);
void func_80012030(void);
s32 func_8002C124(const char *fmt, ...);  /* printf */
void func_80017DD8(void (*cb)());   /* CdSyncCallback */
void func_80017DEC(void (*cb)());   /* CdReadyCallback */
s32 func_80017F3C(s32 com, s32 arg);
s32 func_800181DC(u8 *buf, s32 words);  /* CdGetSector */
void func_8002B4B4(void);
void func_80015CB4(u8 intr);
void func_80015B88(u8 intr);
void func_80015A90(void);
void func_800158EC(CdRq *e);
void func_8002CA48(void *p);  /* DrawPrim */
void func_800327C4(PadBuf *arg0, PadBuf *arg1);
void func_80030790(s32 port, volatile u8 *act, s32 n);
void func_80030344(void);
u8 func_80030594(s32 port, s32 arg1, s32 arg2);
s32 func_80030710(s32 port, u8 *arg1);
void func_800172F8(s32 arg0);
void func_800171B4(s32 arg0);
void *memcpy(void *dst, const void *src, u32 n);
char *func_8002C094(char *dst, char *src);  /* strcat */
void func_800162E8(s32 arg0);               /* the disc error handler: empty in this build */
s32 func_80017E00(s32 com, u8 *param, u8 *result);  /* CdControl */
s32 func_8001ABB4(s32 sectors, u32 *buf, s32 mode);  /* CdRead */
s32 func_8001AD50(s32 mode, u8 *result);             /* CdReadSync */
void func_80015FD0(void);
void func_80011D7C(void);
u8 *func_80011EC8(TimBlk *arg0);
void func_80017B04(void);
void func_80017784(s32 arg0);
void func_800177F0(void);
void func_800176F4(void);
void func_800333B4(void);
void func_80017430(void);
void func_8002B544(s32 arg0);
void func_8002B4C4(void);
void func_800124B0(void);
void func_80029444(Obj80013A88 *arg0, Obj80013A88 *arg1, Obj80013A88 *arg2);
u8 func_800303D0(s32 arg0);
void func_80012134(void);
void func_80017118(void);
void func_80017240(s32 arg0);
void func_80017340(void);
void func_8002C75C(RECT *arg0, void *arg1, s32 arg2, s32 arg3);
s32 func_8001761C(s32 arg0);
void func_800299E4(s32 arg0, VECTOR *arg1);

/* @decls (tools/portlib.py) */
void func_8001FDB4(s32 arg0, s32 arg1);
void func_800170B0(void);
void func_8001CEB4(void);
s32 func_80028E74(s32 arg0);
void func_80016594(void *arg0);
s32 func_80015138(s32 n);
s32 *func_8001589C(s32 *arg0, s32 arg1, s32 arg2);
s32 func_80016710(void);
s32 func_8002C0F4(void);
extern u8 D_80036FEC[];
extern SVECTOR D_800441D8;
void func_80029F64(SVECTOR *v0, VECTOR *v1, long *flag);
s32 func_800128F4(char *buf, s32 n);
void func_80028FD4(SVECTOR *v0, SVECTOR *v1);
s32 func_8002A4B4(s32 arg0, s32 arg1);
void func_80012990(u8 *arg0, s32 arg1, s32 arg2);
s32 func_800129F8(SVECTOR *from, s32 range, s32 limit, SVECTOR *to);
s32 func_80013270(SVECTOR *p, SVECTOR *d, SVECTOR *out, SVECTOR *c, s32 r, s32 h);
s32 func_80012E90(s32 x, s32 z, s32 dx, s32 dz, s32 r2, s32 *ox, s32 *oz);
void func_8001362C(s32 arg0, s32 *arg1, s32 *arg2);
void func_80013668(s32 arg0, s32 *arg1, s32 arg2, s32 *arg3);
void func_8001368C(s32 arg0, s32 *arg1, s32 arg2, s32 *arg3);
s32 func_800136B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s16 func_800136E0(s16 a, s16 b, s32 step);
s32 func_800137A8(s32 arg0, s32 arg1, s32 arg2);
s32 func_80013810(s32 arg0, s32 arg1);
s32 func_80013924(s32 a, s32 b, s32 v, s32 acc, s32 dec);
s32 func_80014C98(s32 arg0, s32 arg1, s16 arg2);
s32 func_80014CD4(s32 arg0, s32 arg1);
void func_800139F8(MATRIX *src, MATRIX *dst, s32 rot);
void func_80013C18(SVECTOR *src, SVECTOR *dst, s32 rot, s32 arg3);
void func_80013DA8(VECTOR *src, VECTOR *dst, s32 rot, s32 arg3);
void func_800148D0(MATRIX *m, SVECTOR *ang);
void func_800149B4(SVECTOR *v, s32 scale);
s32 func_80014D08(s32 arg0, s32 arg1);
s32 func_80014D40(s32 arg0, s32 arg1, s32 arg2);
s32 func_80014D8C(SVECTOR *a, SVECTOR *b);
s32 func_80014E20(SVECTOR *v);
s32 func_80014FC0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_800150F4(s32 arg0);
s32 func_80015168(s32 arg0);
s32 func_800151B4(s32 n, u8 *w, s32 stride);
s32 func_80015274(s32 arg0, s32 arg1, s32 arg2);
u16 func_8001528C(s16 arg0, s16 arg1, s32 arg2);
s32 func_8001532C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5, s32 *arg6);
s32 func_800154EC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s16 *arg9, s16 *arg10, s16 *arg11);
s32 func_80028C34(s32 arg0);
s32 func_80028B64(s32 arg0);
s32 *func_8001583C(s32 *arg0, s32 *arg1, s32 arg2);
u16 *func_8001586C(u16 *arg0, u16 *arg1, s32 arg2);
s16 *func_800158C0(s16 *p, s32 v, s32 n);
s32 func_80015E00(u8 arg0);
s32 func_80015E20(u8 arg0);
s32 func_80016070(u32 *arg0, s32 arg1);
u32 *func_800165F0(s32 arg0);
u32 *func_8002BE54(s32 arg0);
u32 *func_80016610(s32 arg0);
u32 *func_80016638(s32 arg0);
u32 *func_8002BF04(s32 arg0);
u32 *func_80016658(s32 arg0);
void func_80016678(void);
void func_8002C4B0(s32 arg0);
s32 func_8002A714(s32 arg0);
s32 func_80016724(s32 arg0);
s32 func_8002B600(s32 arg0);
void func_80016BE8(void);
s32 func_80013848(Obj80013430 *arg0, Obj80013430 *arg1, s32 arg2, Obj800138F0 *arg3);
void func_80013CF8(Obj800138F0 *arg0, Obj800138F0 *arg1, s32 arg2);
void func_80013E88(s16 arg0, Obj80013A88 *arg1);
void func_80013EF8(s16 arg0, Obj80013A88 *arg1);
void func_80013F68(s16 arg0, Obj80013A88 *arg1);
void func_800144A4(Obj80013A88 *arg0, Obj80013A88 *arg1);
void func_8001467C(Obj80013A88 *m);
void func_80014714(Obj80013430 *arg0, s32 arg1, Obj800138F0 *arg2);
s32 func_80014790(Obj800138F0 *arg0, s32 arg1, s32 arg2, Obj800138F0 *arg3);
void func_80014A3C(Obj800138F0 *arg0, Obj800138F0 *arg1, Obj800138F0 *arg2, Obj800138F0 *arg3);
void func_80014AE8(s32 arg0, Obj800138F0 *arg1);
void func_80014B30(Obj800138F0 *arg0, Obj800138F0 *arg1);
void func_80014BBC(Obj800138F0 *arg0, Obj800138F0 *arg1, Obj800138F0 *arg2);
void func_80013FD8(Obj800138F0 *arg0, Obj80013A88 *arg1);
void func_80029954(Obj80013A88 *arg0, Obj800138F0 *arg1, Obj800138F0 *arg2);
void func_80014C00(s32 arg0, Obj800138F0 *arg1);
void func_80014C4C(s32 arg0, Obj800138F0 *arg1);
void func_80014E9C(s32 x, s32 y, s32 z, Obj800138F0 *rot);
void func_80014F28(Obj800138F0 *arg0, Obj800138F0 *arg1, Obj800138F0 *arg2);
s32 func_800155DC(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, SVECTOR *arg3, SVECTOR *arg4, SVECTOR *arg5, SVECTOR *arg6, s32 n);
s32 func_80015E5C(Obj800158C8 *arg0);
void func_80015EDC(Obj800158C8 *arg0, u32 arg1);
void func_80015F94(Obj800158C8 *arg0, s32 arg1, Obj800158C8 *arg2);
s32 func_800161D0(u16 arg0, u16 arg1, u8 *arg2);
extern Elem80015D80 D_8004402C[];
void func_80016250(u16 arg0, u16 arg1, s32 arg2, s32 arg3);
CdRq *func_800160C4(s32 kind, CdLoc4 *loc, s32 size, u8 *dst, void (*cb)());
void func_800162F0(Obj80015E48 *arg0);
void func_8001636C(Obj80015E48 *arg0);
Obj80015E48 *func_8001638C(Obj80015E48 *arg0, s32 arg1);
Obj80015E48 *func_800164EC(Obj80015E48 *arg0, s32 arg1, s32 *arg2, s32 arg3);
void func_800165B4(Obj80015E48 *arg0, u8 arg1);
u8 func_800165BC(Obj80015E48 *arg0);
void func_800165C8(Obj80015E48 *arg0, u8 arg1);
u8 func_800165D0(Obj80015E48 *arg0);
void func_800165DC(Obj80015E48 *arg0, u16 arg1);
u16 func_800165E4(Obj80015E48 *arg0);
void func_80016764(CdlLOCm *loc, char *name);
CdlFILEm *func_80019B44(CdlFILEm *fp, char *name);
u32 *func_800169C4(Obj8001654C *arg0);
void func_800167A0(Obj8001654C *arg0, u32 *arg1, s32 arg2);
void func_80016A1C(u32 *arg0, Obj8001654C *arg1, s32 arg2);
void func_80016A58(u16 arg0, u16 arg1, u32 *arg2);
void func_80021A04(s32 arg0);
extern Elem8004C840 D_80044218[];
void func_80027AF4(s16 arg0);

/* the sound block at 0x800441D8 (the battle programs' Sub800441D8): volumes at 0x28, the track at 0x2E */
typedef struct SndBlk800441D8 {
    u8 _pad0[0x28];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u16 unk2E;
    u8 unk30;
} SndBlk800441D8;
extern SndBlk800441D8 D_800441D8_s;  /* D_800441D8 as the whole block (c_syms) */
extern XaTrack D_80036C94[];         /* the XA files' positions */
extern u8 D_80044128[];              /* the sound library's table (SsSetTableSize) */
extern Elem80042A86 D_80045158[];    /* the sound requests */
void func_8001D054(void);
void func_800212B4(u8 *table, s32 a, s32 b);
void func_800214D4(s32 mode);
void func_80020164(void);
void func_80023AB4(s32 arg0);
void func_80023C94(void);
void func_80023A24(s32 arg0, s32 arg1);
void func_8001F974(s32 arg0, s32 arg1, s32 arg2);
void func_800211A4(s32 arg0, s32 arg1, s32 arg2);

#endif /* MAIN_H */
