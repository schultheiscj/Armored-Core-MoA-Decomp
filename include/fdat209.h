#ifndef FDAT209_H
#define FDAT209_H

#include "common.h"
#include "psyq_gte.h"
#include "gte.h"
#include "ac1/fdat202.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */

/* A sequence track (AC1 SeqTrack, 0xC bytes longer after unk8). */
typedef struct BSeqTrack {
    u8 *pos;           /* 0x00: its stream */
    s32 unk4;
    s32 unk8;
    u8 _padC[0xC];
    u16 type;          /* 0x18: picks the work area's size */
    u16 unk1A;
    u16 unk1C;         /* AC1 unk10 */
    u16 unk1E;
    void *buf;         /* 0x20: its work area */
} BSeqTrack;

typedef struct Sub801F8E70 {
    u8 unk0;
    u8 _pad1;
    s16 unk2;
    u8 _pad4[0x8];
    u8 unkC;           /* 0x0C: the song playing (0xFF: none; func_800936D0) */
    u8 unkD;           /* 0x0D: its track count */
    u16 unkE;          /* 0x0E: its tempo */
    u8 _pad10[0x4];
    s32 unk14;         /* 0x14: the tracks (BSeqTrack[]) */
    s32 unk18;         /* 0x18: the next free byte of the work heap after them (func_800936AC) */
    struct BSeqTrack *unk1C; /* 0x1C: the first track */
    u8 *unk20;         /* 0x20: the song data: a u16 offset per song, then the songs */
    s32 unk24;
    s32 unk28;
} Sub801F8E70;

typedef struct Sub80095568 {
    u8 _pad0[0x8];
    s16 unk8;
    u8 _padA[0x8];
    s16 unk12;
} Sub80095568;

/* The battle engine's actor: AC1's Actor (Obj8007618C), 8 bytes longer before 0x3A. */
typedef struct BGoal {
    u8 kind;            
    u8 _pad1[0x3];
    void *link;
    SVECTOR pos;
} BGoal;

typedef struct BActor {
    void *rec;          
    void *def;          
    Sub8004DE88 unk8;   
    Sub8004DE88 unk10;  
    s16 unk18;          
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;          /* the def's unk4 (AC1 unk18.pad) */
    SVECTOR prev;       /* 0x20: unk8 before this frame's update */
    u16 width;          
    u16 height;         
    s16 unk2C;          
    s16 unk2E;          
    s16 unk30;          
    u16 unk32;          
    u8 _pad34[0x2];
    u16 unk36;          
    u16 unk38;          
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    u8 _pad40[0x2];
    u8 unk42;
    u8 side;            
    u8 _pad44;
    u8 unk45;           
    u8 unk46;           
    u8 unk47;
    u8 unk48;
    u8 unk49;           
    u8 mode;            
    u8 _pad4B[0x5];
    void *link;         
    s32 unk54;          
    void (*unk58)(struct BActor *, u8);      
    void (*unk5C)(struct BActor *, s32, s32);  
    void (*unk60)();
    void (*unk64)();
    void *model;        
    Sub8007618C unk6C;  
    u8 _padBC[0x18];
    s16 unkD4;          
    s16 unkD6;
    s16 unkD8;
    s16 timer;          
    u8 _padDC[0x8];
    BGoal aim;          
    BGoal goal;         
    Half5 unk104;       /* from its spawn record (AC1 unkFC) */
    u8 _pad10E[0x2];
    s16 unk110;         
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s32 unk118;         /* AC1 unk110 */
    u8 _pad11C[0x34];
    u16 unk150;         
    u8 unk152;          
    u8 unk153;
    u8 unk154;
    u8 _pad155;
    u8 unk156;          /* 0x156-0x158: a gun's muzzle flash colour (the gun's tick) */
    u8 unk157;
    u8 unk158;
    u8 _pad159[0xB];
    s32 unk164;         
    u16 hp;             
    u16 unk16A;
    u16 unk16C;
    u8 unk16E;
    u8 _pad16F[0x9];
} BActor;

typedef struct Obj8008B564 {
    u8 _pad0[0x10];
    u8 kind;           /* 0x10 */
    u8 _pad11[0x5];
    s16 unk16;         /* 0x16: life */
    void (*tick)();    /* 0x18 */
    u16 unk1C;
    u16 unk1E;
    s16 unk20;
    u8 _pad22[0x9A];
    s16 unkBC;
    u16 unkBE;
    s16 unkC0;
} Obj8008B564;

/* The area table D_801CFAB0 with the bump allocator after it (func_8007927C). */
typedef struct AreaTab {
    Elem800730DC area[0x400];
    s32 *alloc;         
    s32 count;          
    s32 nwords;
    BoxHit hit;        /* 0x1000C: the segment query's hit (D_801CDFDC[0]; func_80074FA4) */
} AreaTab;

typedef struct Sub801EAA28 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 _pad3;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 _pad12[0x2];
    s32 unk14;
    s32 unk18;
    u8 _pad1C[0x10];
    SVECTOR unk2C;
} Sub801EAA28;

/* The program's state block (fdat207 D_800A0DB0; fdat208 D_80098E20). */
typedef struct Sub800A0DB0 {
    u8 unk0;
    u8 _pad1[0x3];
    void (**unk4)();   /* 0x04: the current handler (func_80091390) */
    u8 *unk8;          /* 0x08: the load buffer's next free byte (func_80055214) */
    s32 unkC;
    u16 unk10;         /* 0x10: counts down from 30 (func_8007E47C) */
    u16 unk12;
    u16 unk14;         /* 0x14: the round's time (the longer build's unk250 x 22; func_800558C0) */
    u16 unk16;
    u16 unk18;
    u16 unk1A;
} Sub800A0DB0;

/* A voice of the camera block (Sub800441D8.voices, D_80044428): what it plays and with which program. */
typedef struct Elem80053690 {
    u16 unk0;
    s8 unk2;
    u8 _pad3[0x3];
    u8 unk6;           /* 0x06: its program (Sub800441D8.progs) */
    u8 _pad7[0x5];
    s32 unkC;          /* 0x0C: when its key went to state 3 (func_80016710's clock; func_80052FBC) */
} Elem80053690;

/* A sound program (Sub800441D8.progs, 10 bytes): the VAB it plays from. */
typedef struct BSndProg {
    s16 vab;
    u8 _pad2[0x6];
    u16 prio;          /* 0x08: a voice playing it is taken over by a sound of lower prio (func_800531F0) */
} BSndProg;

/* The exe's camera block at 0x800441D8 (its first SVECTORs are D_800441D8 in the AC1 ports). */
typedef struct Sub800441D8 {
    SVECTOR unk0;
    SVECTOR unk8;
    s32 unk10;
    u8 _pad14[0x14];
    u8 unk28;
    u8 _pad29;
    u8 unk2A;
    u8 unk2B;
    u8 _pad2C;
    u8 unk2D;
    u16 unk2E;         /* 0x2E: the music track playing (0xFFFF: none; func_80053B28) */
    u8 unk30;          /* 0x30: playing (D_80044208) */
    u8 unk31;          /* 0x31: bit 0: fade it out at its end instead of looping */
    volatile u8 unk32; /* 0x32: 0xFF while func_80053CA0's seek runs; func_80053BBC bumps it (AC1 CdState) */
    u8 _pad33;
    s32 unk34;         /* 0x34: when it ends (func_80016710's clock) */
    u8 unk38;
    u8 unk39;
    u8 unk3A;
    u8 unk3B;
    u8 unk3C;
    u8 unk3D;
    u8 unk3E;
    u8 _pad3F;
    Elem8004C7A8 vabs[0x42]; /* 0x40: the VABs (D_80044218) */
    Elem80053690 voices[23]; /* 0x250: the voices (D_80044428) */
    Reverb reverbs[0x40]; /* 0x3C0: by room (func_80053E6C; AC1's D_80041EC6) */
    BSndProg progs[0x100]; /* 0x580: the sound programs (D_80044758) */
    u8 _padF80[0x20];
    u32 played[8];      /* 0xFA0: the sounds started this frame, a bit each (func_80053320) */
} Sub800441D8;

typedef struct EObj8008B9B8 {
    u8 _pad0[0x10];
    u8 unk10;
    u8 _pad11[0xAB];
    SVECTOR unkBC;
    s16 unkC4;
    s16 unkC6;
    s16 unkC8;
    s16 unkCA;
    s16 unkCC;
    u8 _padCE[0x12];
    s32 unkE0;
} EObj8008B9B8;

typedef struct Obj8008DBC0 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 _pad6[0x16];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8 _pad2A[0x2];
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 _pad2F[0x8D];
    u8 unkBC;
    u8 unkBD;
    u8 unkBE;
    u8 _padBF[0x3];
    u16 unkC2;
} Obj8008DBC0;

/* An effect slot of the pool D_801EAA64 (0x100 of 0xE4 bytes). */
typedef struct Elem801EAA64 {
    u8 _pad0[0x6];
    s16 unk6;          /* 0x06: -1 = free */
    s32 unk8;          /* 0x08: the owner */
    u8 _padC[0x5];
    u8 unk11;          /* 0x11: bit 0: boxes hit it (func_8008E3C0) */
    u8 unk12;
    u8 unk13;          /* 0x13, 0x14: its half sizes for the hit tests */
    u8 unk14;
    u8 unk15;          /* 0x15: set when hit */
    s16 unk16;         /* 0x16: life */
    void (*tick)();    /* 0x18 */
    u8 _pad1C[0xC8];
} Elem801EAA64;

/* A row of the player's table (Sub80045198.rows, 0x3E bytes: AC1's PlayerRow + 2). */
typedef struct BPlayerRow {
    u8 unk0;           /* 0x00: the HUD's kind: 0 one marker, 1 eight, 2 the lock marker (func_800683B8) */
    u8 _pad1[0x6];
    u8 unk7;           /* 0x07-0x09: func_800835A0 scales unk210 / 212 / 214 from these */
    u8 unk8;
    u8 unk9;
    u8 _padA[0x2];
    u8 unkC;           /* 0x0C: bit 2 hides kind 0's marker */
    u8 _padD;
    u16 unkE;
    u16 unk10;
    u8 _pad12[0xA];
    s16 unk1C;         /* 0x1C, 0x1E: the aim box's half height and width angles (func_80058560) */
    s16 unk1E;
    u8 _pad20[0x1C];
    u16 unk3C;
} BPlayerRow;

/* What the player block's 0x44 points at (AC1 Sub800787B0): byte 0x11 is a sound. */
typedef struct BPlayerDef {
    u8 unk0;            
    u8 unk1;            
    u8 _pad2[0x2];
    u8 unk4;
    u8 _pad5[0xC];
    u8 unk11;           
} BPlayerDef;

/* The block a player's camera and target are tracked in (Sub80045198.unk39C; AC1 FDAT_204's TargetBlk). */
typedef struct BTargetBlk {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    void *unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s32 unk14;
    s32 unk18;
    s16 unk1C[0x8];     
    SVECTOR unk2C;
    s32 unk34;          
} BTargetBlk;

/* The pad and player block at 0x80045198 in the exe (fdat208's D_8003EAA0 points at it). AC1's
   Player80039D18 with 8 bytes fewer before 0x20C and 2 fewer from 0x26E. */
typedef struct Sub80045198 {
    u16 unk0;          /* the pad: held */
    u16 unk2;          /* held last frame */
    u16 unk4;          /* held, cleared while D_80097EAC bit 10 is set */
    u16 unk6;          /* unk4 last frame */
    u16 unk8;          /* 0x08: flags (bits 4-5 set by func_8007E47C) */
    s16 unkA;            /* 0x0A: the boost's countdown (func_80085180); cleared when no move is held (func_80086D48; AC1 unk12) */
    u8 _padC[0x4];
    u8 unk10;          /* 0x10: its row of rows[] (AC1 unk18) */
    u8 unk11;
    u8 unk12;            /* 0x12: the motion its boost runs (AC1 unk1A) */
    u8 _pad13[0x3];
    u16 unk16;         /* 0x16: what func_80081ADC charges from (AC1 unk1E) */
    u16 unk18;         /* 0x18: bit 0: held over from the fire button; bit 0 locks the charge (AC1 unk20) */
    u16 unk1A;
    void *unk1C;       /* 0x1C: AC1 unk24, a shot it tracks */
    SVECTOR aim;       /* 0x20: AC1 0x28 */
    SVECTOR aimAt;      /* 0x28: the point the aim marker is drawn at (func_800580EC; AC1 0x30) */
    SVECTOR seg[2];    /* 0x30: the segment func_8007F76C swept last (AC1 0x38) */
    u8 _pad40[0x4];
    BPlayerDef *unk44; /* 0x44: AC1 unk4C */
    u8 _pad48[0x30];
    void *unk78;       /* 0x78: the marker with the most locks (AC1 unk80) */
    s32 unk7C;         /* 0x7C: the HUD markers (Marker[8], AC1 0x84) start here */
    u8 _pad80[0x12];
    u16 unk92;
    u8 _pad94[0x168];
    u32 unk1FC;        /* 0x1FC: unk26E squared (func_8008342C; AC1 unk204) */
    u16 unk200;        /* 0x200: the boost's lift (func_8007FBAC; AC1 unk208) */
    u16 unk202;        /* 0x202: and its fall cap */
    u16 unk204;        /* 0x204: the boost's acceleration (AC1 unk20C) */
    u16 unk206;        /* 0x206: and its top speed */
    u16 unk208;        /* 0x208: its walking acceleration (func_8008053C; AC1 unk210) */
    u16 unk20A;        /* 0x20A: and its top speed */
    u16 unk20C;        /* 0x20C: AC1 unk214 */
    u16 unk20E;        /* 0x20E: AC1 unk216, the turn speed's cap */
    u16 unk210;        /* 0x210-0x214: from its row (func_800835A0), AC1 unk218-21C */
    u16 unk212;
    u16 unk214;
    u16 unk216;        /* 0x216: unk25E x 4 (AC1 unk21E) */
    s16 unk218;        /* 0x218: AC1 unk220, the turn rate */
    s16 unk21A;
    s16 unk21C;        /* the aim reset's countdown (func_8007D61C) */
    SVECTOR unk21E[4]; /* 0x21E: two boxes as corner pairs, drawn on the radar (func_80056268; AC1 unk226) */
    u8 _pad23E[0x6];
    s16 unk244;        /* 0x244: the energy warning's countdown (AC1 unk246) */
    s16 unk246;        /* 0x246: the energy bar's length last frame (AC1 unk248) */
    s16 unk248;        /* 0x248: the area warning's countdown, reset from the distance to the boxes (AC1 unk24A) */
    s16 unk24A;        /* 0x24A: and the count it blinks below (AC1 unk24C) */
    s16 unk24C;        /* 0x24C: set to 0x28 when the other player's shot hits it (func_80089554) */
    s16 unk24E;          /* 0x24E: set to 0x28 when its actor is hit (AC1 unk250) */
    u32 unk250;        /* 0x250: a word; its byte 0x253 is the weight class (4 and up, 6 and up: AC1 unk257) */
    u8 _pad254;
    u8 unk255;           /* 0x255: its arena (func_800558C0) */
    u8 unk256;         /* 0x256-0x25E: the build's bytes its stats are scaled from (func_8008342C; AC1 0x259-0x261) */
    u8 unk257;
    u8 unk258;
    u8 unk259;
    u8 unk25A;
    u8 unk25B;
    u8 unk25C;
    u8 unk25D;
    u8 unk25E;         /* 0x25E: AC1 unk261, the turn rate's damping (func_8007ED40) */
    u8 unk25F;         /* 0x25F: the interceptor's chance in 128 (AC1 unk262) */
    u8 unk260;         /* 0x260: and its cone, x 4 (AC1 unk263) */
    u8 _pad261;
    u16 unk262;        /* 0x262: AC1 unk264 */
    u16 unk264;
    u16 unk266;
    u16 unk268;        /* 0x268: the energy bar's second mark (AC1 unk26A) */
    u16 unk26A;
    u16 unk26C;        /* 0x26C: the blade's charge cost (AC1 unk26E) */
    u16 unk26E;        /* 0x26E: AC1 unk270 */
    u16 unk270;        /* 0x270: its hit points (AC1 unk272) */
    u8 unk272;         /* 0x272: func_80079D94's scale (/ 64) for kind 1 (AC1 unk274) */
    u8 unk273;         /* 0x273: and for kind 2 */
    u8 unk274;         /* 0x274: AC1 unk276 */
    u8 unk275[3];      /* 0x275: bit 0 of [0] marks the shots on the radar; [2]: the radar's sprite (AC1 unk277) */
    u8 unk278;         /* 0x278: its leg type (AC1 unk27A) */
    u8 unk279;         /* 0x279: its row of D_80091340 (AC1 unk27B) */
    u8 _pad27A;
    u8 unk27B[8];      /* 0x27B: the parts it wears, 0xFF none (func_80055214; AC1 unk27D) */
    u8 unk283;         /* 0x283: its arms' kind: 4 throws a wave on the blade's frame 6 (func_8007F264; AC1 unk285) */
    u16 unk284;        /* 0x284: AC1 unk286 */
    u16 unk286;        /* 0x286: AC1 unk288 */
    u16 unk288;
    u16 unk28A;
    u16 unk28C;
    u16 unk28E;
    u16 unk290;
    u16 unk292;        /* pad masks */
    u16 unk294;
    u16 unk296;        /* 0x296: the weapon change mask (AC1 unk298) */
    u16 unk298;        /* 0x298: the boost mask (AC1 unk29A) */
    u16 unk29A;         /* the missile fire mask */
    u16 unk29C;        /* 0x29C: the blade mask (AC1 unk29E) */
    u16 unk29E;
    u16 unk2A0;        /* the aim up/down masks */
    u16 unk2A2;
    u16 unk2A4;
    u8 unk2A6;         /* 0x2A6, 0x2A7: the interceptor's parts (AC1 0x2A8) */
    u8 unk2A7;
    u8 unk2A8;         /* 0x2A8, 0x2A9: the parts func_8007F76C's segment runs between (AC1 0x2AA) */
    u8 unk2A9;
    u8 unk2AA;         /* 0x2AA: AC1 unk2AC */
    u8 unk2AB;
    u8 unk2AC;
    u8 unk2AD;
    u8 parts[4][2];    /* 0x2AE: pairs of parts (func_8007EBD0's shots; AC1 0x2B0) */
    Vec3s blade;       /* 0x2B6: AC1 0x2B8 */
    u16 unk2BC;        /* 0x2BC: the bits func_8007F2C0 toggles (AC1 unk2BE) */
    s16 unk2BE[0xC];   /* 0x2BE: AC1 unk2C0 */
    u8 unk2D6;         /* 0x2D6: how many rows (AC1 unk2D8) */
    u8 unk2D7;
    BPlayerRow rows[1]; /* 0x2D8 */
    u8 _pad316[0x7E];
    u8 unk394;         /* 0x394: the rounds it won, a bit each (func_80051F4C) */
    u8 _pad395[0x3];
    struct BActor *unk398; /* 0x398: its actor (AC1 0x394) */
    BTargetBlk *unk39C; /* 0x39C: its camera and target block (AC1 FDAT_204 0x398) */
    u16 unk3A0;        /* player 2's unk0 */
    u16 unk3A2;
    u16 unk3A4;
    u16 unk3A6;
    u16 unk3A8;
    s16 unk3AA;
    u8 _pad3AC[0x4];
    u8 unk3B0;          /* player 2's unk10 (its current row) */
    u8 _pad3B1[0x5];
    u16 unk3B6;
    u8 _pad3B8[0x238];
    u32 unk5F0;        /* player 2's unk250 */
    u8 _pad5F4;
    u8 unk5F5;           /* 0x5F5: player 2's unk255 */
    u8 _pad5F6[0xC];
    u16 unk602;
    u8 _pad604[0x14];
    u8 unk618;
    u8 _pad619[0x3F];
    u16 unk658;
    u8 _pad65A[0x1D];
    u8 unk677;          /* player 2's unk2D7 (its row count) */
    BPlayerRow rows2[1];  /* player 2's rows */
    u8 _pad6B6[0x7E];
    u8 unk734;          /* player 2's unk394 */
    u8 _pad735[0x3];
    struct BActor *unk738; /* player 2's unk398 (its actor) */
    BTargetBlk *unk73C;   /* player 2's unk39C */
} Sub80045198;

/* The render global (AC1's RenderGlobal, laid out anew; fdat209's has its TMD table 0x178 later). */
typedef struct BDrawEnv {
    s16 clip[4];
    s16 ofs[2];
    s16 tw[4];
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u32 dr_env[16];
} BDrawEnv;

typedef struct BDispEnv {
    s16 disp[4];
    s16 screen[4];
    u8 isinter;
    u8 isrgb24;
    u8 pad0;
    u8 pad1;
} BDispEnv;

/* One of the render global's two draw buffers (MRender.buf, 0x13C bytes): two ordering tables, three draw
   environments (the two halves of the split screen and the whole), a display environment, its packet area. */
typedef struct MDrawBuf9 {
    u8 _pad0[0x4];
    u32 *ot0;          /* 0x04 */
    u32 *ot1;          /* 0x08 */
    BDrawEnv env[3];   /* 0x0C, 0x68, 0xC4 */
    BDispEnv disp;     /* 0x120 */
    u8 *pkt;           /* 0x134: its packet area */
    u8 *pktEnd;        /* 0x138 */
} MDrawBuf9;

/* One half of the split screen (MRender.views): the area its camera is in and the camera. */
typedef struct MView {
    s32 area;
    CamPose pose;
} MView;

typedef struct MRender {
    MDrawBuf9 buf[2];  /* 0x000 */
    u8 _pad278[0x4];
    u32 **cur;         /* 0x27C: the buffer being drawn; its first word the OT (AC1 FDAT_204 D_801ADCC4[0]) */
    u8 *pktBase;       /* 0x280 */
    DrawBuf *draw;     /* 0x284: the buffer's packet area, unk8 its next free packet (AC1 D_801ADCCC[0]) */
    u32 *ot;           /* 0x288 */
    u8 *tmds[1];       /* 0x28C: indexed by model set */
    u8 *tmd;           /* 0x290: the current TMD */
    u8 *files[1];      /* 0x294: the TMD files by model set */
    u8 _pad298[0x60C];
    SVECTOR *vtxSrc;   /* 0x8A4: the rtps loops' source vertices */
    u8 _pad8A8[0x50];
    ProjVtx vtx[0x5DC];    /* 0x8F8 */
    u8 _pad66B8[0x4];
    s32 unk66BC;
    s32 rcnt;              /* 0x66C0: the root counter when the last frame went up (func_8005C050) */
    s32 unk66C4;
    s32 unk66C8;
    u32 frame;             /* 0x66CC */
    u32 unkFrame[0x10];    /* 0x66D0: bitset by area, the areas drawn this frame; cleared each frame (func_800670C8) */
    u32 visible[0x42];     /* 0x6710: bitset by object id */
    Material areas[32];    /* 0x6818: lighting per area (func_800665BC) */
    s32 depthCue;          /* 0x7518: nonzero = the rtps loops store IR0 in vtx[].p */
    MView views[2];        /* 0x751C: the split screen's two cameras and their areas (func_80067404) */
    struct Area *room;     /* 0x7544: the area the camera is in (func_80067004; AC1 D_801AD668) */
    CamPose cam;           /* 0x7548: the camera's position and angles */
    MATRIX view;           /* 0x7558: the camera: rotation, and its position in t */
    VECTOR viewTrans;      /* 0x7578 */
    MATRIX viewQ;          /* 0x7588: view's rotation / 4 */
    MATRIX mats[11];       /* 0x75A8: rotation matrices by a part's matrix index */
    SprEntry spr[0x400];   /* 0x7708: the billboard sprites */
    VolLight vlight[16];   /* 0xB708 */
    VolLight *vlnext;      /* 0xBA08: the next free light */
    s32 nvlight;
} MRender;

typedef struct Elem8005CB58 {
    SVECTOR unk0;
    u16 unk8;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 _padE[0x2];
} Elem8005CB58;

typedef struct EObj80089A08 {
    u8 unk0[0x6];
    s16 unk6;
    s32 unk8;
    u8 unkC[0xA];
    s16 life;           
    void (*tick)();     
    Vec3s pos;          
    u8 every;           
    u8 kind;            
    u8 last;            
    u8 count;           
} EObj80089A08;

typedef struct Grow80098C94 {
    u16 life;
    s16 size;
    s16 grow;
    s16 accel;
} Grow80098C94;

/* The effect object: AC1's with 4 bytes more at 0x12 (life 0x16, tick 0x18). Views per kind, as AC1's. */
typedef struct EObj8008B4F8 {
    u8 unk0[0x16];
    s16 life;          /* 0x16: 0 ends the effect */
    void (*tick)();    /* 0x18 */
    u8 unk1C;
    u8 row;            /* 0x1D: its row of the growth table */
    s16 size;          /* 0x1E */
    s16 grow;          /* 0x20: added to size per frame */
    u16 scale;         /* 0x22: 4.12 */
    u8 unk24[0x98];
    s16 unkBC;
    s16 unkBE;         /* 0xBE: size * scale */
    s16 unkC0;
} EObj8008B4F8;

typedef struct EObj8008B5A0 {
    u8 unk0[0x10];
    u8 kind;           /* 0x10 */
    u8 unk11[0x5];
    s16 life;          /* 0x16 */
    void (*tick)();    /* 0x18 */
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 unk26[0x96];
    s16 unkBC;
    s16 unkBE;
    s16 unkC0;
    s16 unkC2;
} EObj8008B5A0;

typedef struct Obj8008B6D4 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 _pad6[0x16];
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u8 _pad22[0x2];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u8 _pad2A[0xA0];
    u16 unkCA;
    u16 unkCC;
    u16 unkCE;
} Obj8008B6D4;

/* An effect object's head: AC1's EffHead with life and tick 4 bytes later. */
typedef struct EffHead8008B934 {
    SVECTOR pos;       /* 0x00: pos.pad is the slot's state */
    s32 unk8;          /* 0x08 */
    s16 unkC;          /* 0x0C */
    s16 area;          /* 0x0E: from func_8007438C unless given */
    u8 kind;           /* 0x10 */
    u8 unk11;
    u8 unk12;          /* 0x12: AC1 unk11 */
    u8 unk13;
    u8 unk14;
    u8 unk15;          /* 0x15: 1 = ends this tick (func_8008E4AC) */
    s16 life;          /* 0x16 */
    void (*tick)();    /* 0x18 */
} EffHead8008B934;

typedef struct EObj8008B9F8 {
    u8 unk0[0x10];
    u8 kind;            
    u8 unk11[0xAB];
    s16 unkBC;
    s16 unkBE;
    SVECTOR unkC0;
    SVECTOR unkC8;
    CVECTOR unkD0;
} EObj8008B9F8;

typedef struct Obj8008B374 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 _pad6[0x16];
    u8 unk1C;
    u8 unk1D;
    u8 unk1E;
    u8 _pad1F;
    u16 unk20;
    u16 unk22;
    u16 unk24;
    u8 _pad26[0x2];
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 _pad2E[0x8E];
    u16 unkBC;
    u16 unkBE;
    u16 unkC0;
    u8 _padC2[0x2];
    u8 unkC4;
    u8 unkC5;
    u8 unkC6;
} Obj8008B374;

typedef struct EObj8008BA68 {
    u8 unk0[0x10];
    u8 kind;            
    u8 _pad11[0x7];
    void (*tick)();     
    u8 _pad1C[0xA0];
    s16 unkBC;
    s16 unkBE;
    s16 unkC0;
} EObj8008BA68;

typedef struct Obj800905AC {
    s16 unk0[3];
    u8 _pad6[0x8];
    s16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    u8 _pad18[0x10];
    s16 unk28[3];
    s16 unk2E;
    u8 _pad30[0x8C];
    u8 unkBC[3];
    u8 _padBF[0x3];
    u16 unkC2;
} Obj800905AC;

typedef struct Sub80053FEC {
    u8 _pad0[0x20];
    u16 unk20;
    u8 _pad22[0x6];
    u16 unk28;
    u8 _pad2A[0x6];
    u16 unk30;
} Sub80053FEC;

typedef struct Hit80088644 {
    u8 _pad0[0xE];
    s16 unkE;
} Hit80088644;

typedef struct Spark8008B408 {
    EffHead8008B934 h;  
    u8 kind;            
    u8 step;            
    u8 frame;           
    u8 col;             
    u8 delay;           
    u8 unk21[0x9B];
    s16 unkBC;          
    s16 unkBE;          
    s16 unkC0;
} Spark8008B408;

typedef struct EObj8008BB08 {
    u8 unk0[0x10];
    u8 kind;            
    u8 _pad11[0x7];
    void (*tick)();     
    u8 _pad1C[0xA0];
    CVECTOR col;        
    s16 unkC0;
    s16 unkC2;
    s16 unkC4;
} EObj8008BB08;

typedef struct EObj8008BBC8 {
    u8 unk0[0x10];
    u8 kind;            
    u8 _pad11[0x7];
    void (*tick)();     
    u8 _pad1C[0xA0];
    SVECTOR unkBC;
    Vec2s unkC4;
    s16 unkC8;
    s16 unkCA;
} EObj8008BBC8;

typedef struct EObj8008C780 {
    EffHead8008B934 h;  
    Vec3s pos;          
    SVECTOR dir;        
    SVECTOR unk2A;      
    u8 unk32[0x2];
    s32 unk34;          
    s32 unk38;          
    s32 unk3C;          
    u8 unk40[0x80];
    u16 unkC0;          
    s16 unkC2;          
    u8 unkC4[0x6];
    u16 blink;          
} EObj8008C780;

typedef struct TrailSeg8008C8C4 {
    EffHead8008B934 h;  
    CVECTOR col;        
    SVECTOR vel;        
    SVECTOR unk28;      
    u8 unk30[0x8C];
    SVECTOR unkBC;      
    CVECTOR col2;       
    s16 unkC8;
    s16 unkCA;
} TrailSeg8008C8C4;

typedef struct EObj8008D0C4 {
    EffHead8008B934 h;  
    SVECTOR vel;        
    SVECTOR acc;        
    CVECTOR dcol;       
    u8 unk30[0x8C];
    CVECTOR col;        
    s16 unkC0;
    s16 angle;          
    s16 unkC4;
} EObj8008D0C4;

typedef struct EObj8008D200 {
    EffHead8008B934 h;  
    SVECTOR vel;        
    SVECTOR spin;       
    u8 unk2C[0x90];
    Blk14 unkBC;        
    SVECTOR rot;        
    s16 unkD2;          
} EObj8008D200;

typedef struct EObj80089A7C {
    EffHead8008B934 h;  
    Vec3s pos;          
    s16 unk22;          
    SVECTOR vel;        
    Vec3s unk2C;        
    s16 unk32;          
    s32 unk34;          
    s32 unk38;          
    s32 unk3C;          
    u8 unk40[0x7C];
    SVECTOR unkBC;      
    CVECTOR col;        
    s16 unkC8;
    s16 unkCA;
} EObj80089A7C;

typedef struct EObj80089D9C {
    EffHead8008B934 h;  
    Vec3s pos;          
    s16 unk22;          
    SVECTOR vel;        
    Vec3s unk2C;        
    s16 unk32;          
    s32 unk34;          
    s32 unk38;          
    s32 unk3C;          
    u8 unk40[0x7C];
    u16 unkBC;          
    s16 unkBE;          
    s16 unkC0;          
} EObj80089D9C;

typedef struct EObj8008ECD4 {
    EffHead8008B934 h;  
    Vec3s pos;          
    SVECTOR vel;        
    SVECTOR unk2A;      
    u8 unk32[0x2];
    s32 unk34;          
    s32 unk38;          
    s32 unk3C;          
    u8 unk40[0x7C];
    SVECTOR unkBC;      
    CVECTOR col;        
    u16 unkC8;          
    u16 unkCA;          
} EObj8008ECD4;

/* The block at 0x801E65E8; its visibility bitset by object id sits at +0x4400 (AC1's D_801A5DD8). */
typedef struct Blk801E65E8 {
    ActorDef defs[72]; /* 0x0000: by kind (func_8007EB00) */
    BActor actors[16]; /* 0x0C60: D_801E7248 */
    u8 _pad23E0[0x2000];
    void *unk43E0;     /* 0x43E0: the heap after the actors (AC1 D_801A5DB8; func_800797C8, func_800796D8) */
    u8 _pad43E4[0x4];
    u8 *unk43E8;       /* 0x43E8: the effects' texture heap (BActBlk.unk23A8; func_80086D3C) */
    s32 unk43EC;       /* 0x43EC: AC1 D_801A5DC4, counted up by func_8007F6A4 */
    s32 unk43F0;       /* 0x43F0: D_801EA9D8 */
    s32 unk43F4;       /* 0x43F4: 1: a move that hits stops dead (func_8007A580; BActBlk.unk23B4) */
    s32 unk43F8;       /* 0x43F8: nonzero: note a target of kind 2-3 the move hits in unk43FC */
    Target *unk43FC;
    u32 visible[1];
} Blk801E65E8;

typedef struct EObj800903B4 {
    EffHead8008B934 h;
    u8 _pad1C[0x2];
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 _pad26[0x2];
    Vec3s unk28;        
    s16 unk2E;          
} EObj800903B4;

/* The map's records, objects and drawn-object list from 0x801E46D8 (D_801E46D8_s, c_syms). */
typedef struct BMapBlk {
    Elem8007334C recs[0x20];   /* 0x0000: D_801E46D8 */
    Elem800736AC objs[0x80];   /* 0x0300: D_801E49D8 */
    Elem800736AC *list[0x80];  /* 0x1D00: the objects in use (func_80078D70) */
    u16 count;                 /* 0x1F00 */
} BMapBlk;

/* The exe's system block at 0x80043C70 as the battle programs poll it (CD state bytes). */
typedef struct BSys80043C70 {
    u8 _pad0[0x3A4];
    u8 unk3A4;          
    u8 _pad3A5[0x6];
    u8 unk3AB;          
} BSys80043C70;

typedef struct BActBlk {
    ActorDef defs[4];   /* the actor kinds (func_800780DC loads their clips) */
    BActor actors[2];
    u8 _pad3A0[0x2000];
    void *unk23A0;
    BActor *unk23A4;    /* the actor being ticked (func_8007CE84) */
    u8 *unk23A8;        /* the effects' texture heap (AC1 D_801ADA30) */
    s32 unk23AC;        /* the frame count (AC1 D_801ADA34) */
    s32 unk23B0;
    s32 unk23B4;        /* 1: a move that hits stops dead (func_80078C4C) */
    s32 unk23B8;        /* nonzero: note a target of kind 2-3 the move hits in unk23BC */
    Target *unk23BC;
} BActBlk;

/* The pad recorder (D_801D6ED0 and one at 0x801F8000, 0x10): the pad word as (low, high, repeats) byte
   triples, 0xFF 0xFF 0 at the end, in a 0x3000-byte buffer. */
typedef struct BRec {
    u8 *base;
    u8 *cur;
    s32 count;          /* 0x08: repeats of val so far (-1: recording not started) */
    s32 val;            /* 0x0C: the pad word being repeated */
} BRec;

typedef struct BMusicRow {
    u16 len[16];
    u8 loc[4];
} BMusicRow;

typedef struct BCurReverb {
    u8 _pad0[0x38];
    Reverb cur;
} BCurReverb;

typedef struct DivScratchRgb {
    u8 _pad0[0x2C];
    u32 rgbc;
} DivScratchRgb;

typedef struct EObj800901B8 {
    EffHead8008B934 h;
    u8 _pad1C[0x2];
    s16 unk1E;          
    s16 unk20;          
    s16 unk22;          
    u8 _pad24[0x4];
    SVECTOR unk28;      
    u8 _pad30[0x8C];
    CVECTOR col;        
    s16 unkC0;
    s16 unkC2;
    s16 unkC4;
} EObj800901B8;

typedef struct BSndSlot {
    u16 unk0;           
    s8 voice;           
    u8 sub;             
    u8 unk4[0x2];
    s16 id;             
    s16 prio;           
    u8 _padA[0x2];
    s32 unkC;           
} BSndSlot;

typedef struct BTrailEff {
    EffHead8008B934 h; /* 0x00 */
    u8 _pad1C[0x4];
    SVECTOR vel;       /* 0x20 */
    u8 _pad28[0xC];
    struct BTrailEff *last; /* 0x34: the last segment */
} BTrailEff;

typedef struct BShotEff {
    EffHead8008B934 h; /* 0x00 */
    Vec3s pos;         /* 0x1C: where the burst is laid (func_80089A08) */
    SVECTOR unk22;     /* 0x22: the direction it was fired in; pad -1: it bursts at once */
    SVECTOR unk2A;     /* 0x2A: its step along it */
    u16 kind;          /* 0x32: its row of the kinds (D_800988C4) */
    u8 _pad34[0x96];
    u16 blink;         /* 0xCA: toggled each tick */
} BShotEff;

typedef struct EObj8008B744 {
    EffHead8008B934 h; /* 0x00 */
    union {
        Vec3s pos;     /* where it is, when it is given one */
        u8 given;      /* 0: none */
    } at;              /* 0x1C */
    u8 unk22[0x2];
    s32 unk24;         /* 0x24 */
    u16 grow;          /* 0x28 */
    s16 unk2A;         /* 0x2A */
    u16 unk2C;         /* 0x2C */
    u16 unk2E;         /* 0x2E */
    u8 life;           /* 0x30: its full life */
    u8 kind;           /* 0x31: its row of the kinds */
    u8 unk32[0x8A];
    s16 unkBC;         /* 0xBC: the kind's unk0 */
    s16 unkBE;         /* 0xBE */
    s16 rot[3];        /* 0xC0: random (kind 0x13: a yaw only) */
    u8 unkC6[0x2];
    u16 size[3];       /* 0xC8 */
    u8 unkCE[0x2];
    CVECTOR col;       /* 0xD0 */
} EObj8008B744;

/* @data */
extern SprTex D_80091CBC;
extern s32 D_8008FDCC;
extern Vec2s D_8008FDAC;
extern SprTex D_8008FDB0;
extern SprTex D_8008FDBC;
extern s32 D_8008FDDC;
extern s32 D_8008FDE0;
extern WeaponRow D_800912B0[];  /* the missile launchers' rows (AC1 FDAT_204's table) */
extern Obj80075280 D_8009116C;  /* the hit a move hands an area that takes it */
extern Obj80075280 D_80091174;
extern s16 D_800453E4;  /* player 1's alarm (D_80045198 + 0x24C): 40 when the other player hits */
extern s16 D_80045784;  /* player 2's */
extern u16 D_8004541C;  /* player 1's D_80045198 + 0x284 (bit 0: full knock-back) */
extern u16 D_800457BC;  /* player 2's */
extern BActor *D_801ADF8C;  /* the sweep query's context (func_800723BC, func_80072024) */
extern Elem800736AC **D_801ADF90;
extern Elem800730DC *D_801ADF94;
extern Elem801EAA64 *D_801ADF98;
extern s32 D_801ADF9C;
extern s32 D_801ADFA0;
extern s32 D_801ADFA4;
extern s32 D_801ADFA8;
extern s32 D_801ADFAC;
extern s32 D_801ADFB0;
extern s32 D_801ADFB4;
extern s32 D_801ADFB8;
extern s32 D_801ADFBC;
extern SVECTOR D_801ADFC0;
extern s32 D_801ADFC8;
extern s32 D_8008FCCC;
extern s32 D_8008FCD0;
extern u8 D_8003EA29;   /* the track to play when the round ends (0xFF: none) */
extern u8 D_8003EA92;
extern BRec D_801D6ED0;  /* the pad recorder */
extern s32 D_801D6EF0;
extern s32 D_801D6EF4;
extern s32 D_801D4B08;
extern s32 D_801A8C24;
extern BMapBlk D_801D2BF8_s;  /* the map block (c_syms) */
extern CVECTOR D_80099F80[];
extern CVECTOR D_80099F40[];
extern CVECTOR D_80099F00[];
extern MATRIX D_80036AC4;
extern SVECTOR D_800441D8;  /* the camera block's first SVECTOR (D_800441D8_s): player 1's listener, player 2's at + 0x14 */
extern Sub80045198 D_80045198;  /* the exe's player block (D_8003EAA0 points into it) */
extern s32 D_80097EAC;
extern SVECTOR D_8009193C;
extern SVECTOR D_80091934;
extern SVECTOR D_8009192C;
extern SVECTOR D_80091924;
extern u8 D_801D4C18[];
extern Sub80078CFC *D_80097EA4;
extern MRender D_801A2568;
extern AreaTab D_801BDFD0_s;  /* D_801BDFD0 as the table and its allocator (c_syms) */

/* @funcs */
void func_800795DC(BActor *a, Obj80075280 *hit, s32 b, s32 c);
void *func_80072024(s32 arg0);
void func_8008907C();
void func_8007DC80(BActor *a, s32 step, s32 max);
void *func_8002C0D4(void *dst, void *src, s32 n);
s32 func_8001767C(void);
void func_8008FAB0(Sub800A0DB0 *s);
void func_8008FB34(void);
void func_80014344(SVECTOR *pos, SVECTOR *ang, MATRIX *m, void *work, MATRIX *out);
void func_80029904(MATRIX *m, SVECTOR *v, VECTOR *r);
void func_800876C4(u16 a, u16 b, u16 c, s32 d, s32 e, s32 f, s32 g, void *h);
void func_80014B30(SVECTOR *rot, SVECTOR *out);
void func_80013EF8(s16 arg0, MATRIX *arg1);
void func_80029B24(MATRIX *m);
void func_80029BB4(MATRIX *m);
void func_8002A224(SVECTOR *r, MATRIX *m);
void func_80029954(MATRIX *m, SVECTOR *v0, SVECTOR *v1);
void func_8001583C(u8 *dst, u8 *src, s32 n);
void func_80016A58(s32 x, s32 y, void *arg2);
s32 func_800162A4(s32 x, s32 y);
void func_8005C3F4(u8 *tmd);
void func_8002F7CC(s32, s32, s32);

/* @decls (tools/portlib.py) */
void func_80051E84(void);
void func_80052834(s32 arg0, u32 *arg1, u8 *arg2);
extern Elem8004C7A8 D_80044218[];
s16 func_80027EF4(u32 *arg0, s32 arg1);
s16 func_80028864(u8 *arg0, s32 arg1, s16 arg2);
void func_80028A84(s32 arg0);
s32 *func_800528DC(s32 *arg0);
void func_800529DC(void);
void func_80052E70(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3);
s32 func_80052D9C(s32 id, u8 *prog, Sub8004DE88 *pos, s32 vol, s32 range, s32 falloff, s32 pitch);
void func_800530AC(s32 arg0, s32 arg1);
void func_80053284(s32 id, s32 key, s32 l, s32 r, s32 pitch);
void func_80053130(s32 arg0, s32 arg1, s32 arg2);
void func_80053684(s32 id, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern SndReq D_80045158[4];
void func_80053A60(s16 arg0);
void func_80053F50(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_80054018(Sub8007618C *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2);
void func_800135DC(Sub8004EFB8 *arg0, s32 arg1, s16 arg2);
void func_800540B8(MotionCh *m, s32 n, SVECTOR *v);
s32 func_80054124(SVECTOR *v, SVECTOR *out, s32 w, s32 h, s32 arg4);
void func_80054ADC(Sub8007618C *arg0, s32 arg1, s32 arg2);
void func_80054B30(Sub8007618C *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_80054B68(Sub8007618C *arg0);
s32 func_80054DE4(Sub8007618C *arg0);
s32 func_80054FF8(Sub8004EFB8 *arg0, s32 arg1, s32 arg2);
s32 func_80055034(Sub8007618C *arg0, Sub8004DE88 *arg1);
s32 func_8005509C(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_80054E34(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_80054CD8(Sub8007618C *arg0);
s32 func_800550F4(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_80054D38(Sub8007618C *arg0);
s32 func_80055144(Sub8007618C *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2);
s32 func_80055D50(s32 x0, s32 z0, s32 x1, s32 z1, s32 r2, s32 *ox0, s32 *oz0, s32 *ox1, s32 *oz1);
void func_80057634(s32 arg0, s32 arg1, s32 arg2, s32 arg3, ...);
extern s32 D_8008FDC8[];
void func_800659DC(Sub8007BA2C *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4);
void func_800576C0(SVECTOR *v0, long *sxy);
void func_80057E64(s32 arg0, s32 arg1, s32 arg2);
extern Elem80051CDC D_8008FEB8[];
void func_80057558(s32 arg0, s32 arg1, s32 arg2, Elem80051CDC *arg3);
s32 func_800586E8(Obj80053908 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_800584FC(Obj80053908 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80058578(s32 arg0, s32 arg1);
void func_80058838(void *pose, AnimPart *parts);
u16 *func_8005893C(u16 *stream, AnimPart *parts, s32 from, s32 to, s32 mask);
void func_80058E90(u16 *p, AnimPart *parts, s32 blend, s32 mask);
void func_800592D4(Elem8005460C *arg0);
void func_8005953C(s16 *anim, s32 time, s32 *frame, s32 *arg3);
void func_8005A768(Obj800558A8 *arg0);
void func_8005AC68(ModelInst *inst);
void func_8005ACC8(Obj80055E20 *arg0, u8 *arg1);
void func_8005AD24(SVECTOR *v0, SVECTOR *v1);
void func_8005AD58(Obj800563DC *o, SVECTOR *out, s32 a, s32 b, s32 c);
void func_8005AE74(Obj800563DC *o, SVECTOR *out, s32 a, s32 b, s32 c, s32 d);
void func_8005B194(Obj800563DC *obj, s32 n);
void func_8005B268(Obj800563DC *obj, s32 n);
void func_8005AF8C(s32 i);
void func_8005B778(void);
extern Tmpl80056958 D_800AAFE0[32];
extern Elem80056A54 D_801A8D80[];
void func_8005B874(void);
Elem80057134 *func_8005BA4C(void);
extern Elem80057134 D_801A8CC0[];
void func_8005BF90(void);
void func_8005CEF8(long *opz, long sxy0, long sxy1, long sxy2);
void func_8005DF74(long *opz, long sxy0, long sxy1, long sxy2);
void func_8005DF98(SVECTOR *v, CVECTOR *rgb, long p);
void func_8005DFCC(SVECTOR *v0, CVECTOR *rgb, long p);
void func_8005DFF0(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *rgb, long p);
void func_8005E028(SVECTOR *v);
void func_8005F240(SVECTOR *v0, long *sxy, long *p, long *otz);
void func_80060C50(long *opz, long sxy0, long sxy1, long sxy2);
void func_80060C74(SVECTOR *v0, CVECTOR *rgb, long p);
void func_80060C98(CVECTOR *rgb, long p);
s32 func_80061560(SVECTOR *a, SVECTOR *b);
s32 func_80061484(SVECTOR *v);
void func_80061EB8(ColorRampSrc *src);
extern CVECTOR D_80099EC0[];
u8 *func_80063470(u8 *s, CVECTOR *c);
long func_800651AC(SVECTOR *v0, long *sxy);
void func_80067C70(SVECTOR *v, s32 n);
extern RenderGlobal D_801A2340;
void func_80067CBC(long *opz, long sxy0, long sxy1, long sxy2);
void func_80067CE0(SVECTOR *v0, CVECTOR *rgb);
void func_800687D8(SVECTOR *v, s32 n);
void func_800691FC(SVECTOR *v0, CVECTOR *rgb, long p);
void func_80069220(CVECTOR *rgb, long p);
void func_8006923C(long *opz, long sxy0, long sxy1, long sxy2);
void func_80069260(SVECTOR *v0, CVECTOR *rgb);
void func_80069280(long p);
void func_800697D4(SVECTOR *v, s32 n);
void func_80069828(u16 arg0, s32 arg1, s32 arg2, u16 arg3, s32 arg4);
void func_8006A470(u32 arg0);
void func_800699B0(u16 arg0, s32 arg1, s32 arg2);
void func_8006ACE8(u16 idx, s32 otOfs, u16 mask, s32 extra);
void func_8006994C(long *opz, long sxy0, long sxy1, long sxy2);
void func_80069970(SVECTOR *v0, CVECTOR *rgb, long p);
void func_80069994(CVECTOR *rgb, long p);
void func_8006AC14(long *opz, long sxy0, long sxy1, long sxy2);
void func_8006AC38(SVECTOR *v, CVECTOR *rgb, long p);
void func_8006AC6C(SVECTOR *v0, CVECTOR *rgb, long p);
void func_8006AC90(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *rgb, long p);
void func_8006ACC8(SVECTOR *v);
void func_8006BEDC(SVECTOR *v0, VECTOR *v1);
void func_8006C7E8(SVECTOR *v0, long *sxy, long *p, long *otz);
long func_8006CA88(long sxy0, long sxy1, long sxy2);
void func_8006CAB4(SVECTOR *v0, CVECTOR *rgb);
void func_8006CAD4(CVECTOR *rgb);
void func_8006D5EC(SVECTOR *v0, long *sxy, long *p, long *otz);
long func_8006D88C(long *opz, long sxy0, long sxy1, long sxy2);
void func_8006D8B4(SVECTOR *v0, CVECTOR *rgb);
void func_8006D8D4(CVECTOR *rgb);
void func_8006F568(SVECTOR *v0, CVECTOR *rgb);
void func_8006F588(CVECTOR *rgb);
void func_8006FDD4(SVECTOR *v0, CVECTOR *rgb);
void func_8006FDF4(CVECTOR *rgb);
void func_80070990(SVECTOR *v0, CVECTOR *rgb);
void func_800709B0(CVECTOR *rgb);
void func_800711D4(SVECTOR *v0, CVECTOR *rgb);
void func_800711F4(CVECTOR *rgb);
s32 func_80071E00(Area *a);
extern Elem800730DC D_801BDFD0[];
void func_800724C4(void);
extern RelPair D_801ADFD0[0x400];
void func_80072508(void);
extern u32 D_801CFBF8[3][0x400];
void func_8007255C(void);
void func_8007266C(u32 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800726C0(u32 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80072718(Sub8004DE88 *arg0, s32 arg1);
void func_800727D8(Sub8004DE88 *arg0, s32 arg1);
void func_80072934(u32 *map, s16 y0, s16 y1, u32 *out);
void func_80072AB8(MaskScratch *sc, u32 x, u32 y, u32 z);
s32 func_800731BC(s32 arg0, Obj800895B0 *arg1);
s32 func_80072E70(s32 area, SVECTOR *pos);
void func_8007321C();
s32 func_800734F8(SVECTOR *base, BoxObj *q);
void func_80073A2C(Sub8006F234 *arg0, s16 *arg1, s32 *arg2);
s32 func_800739D8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80075DD8(Sub8004DE88 *arg0, Obj80071610 *arg1);
extern Elem8007334C D_801D2BF8[0x20];
s32 func_80079580(u16 arg0, Obj80075280 *arg1);
s32 func_80079ADC(Actor *a, u8 *spec, SVECTOR *dir, SVECTOR *target, s32 speed, SVECTOR *out);
s32 func_8007A2FC(Obj8007618C *arg0);
s32 func_8007A1E4(BActor *a);
void func_8007C7C8(Obj8007618C *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4);
EObj8008B5A0 *func_8008BA40(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, u8 *arg11);
void func_8007C84C(Obj8007618C *a, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_8008BB78();
s32 func_8007D208();
void func_8007D4A4(s32 arg0, s32 arg1);
void func_80085668(void);
s32 func_8008991C(EffHead *o, SVECTOR *move, SVECTOR *step, s32 w, s32 h);
s32 func_80071F84(Elem80074728 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8008F49C();
void func_8001FDB4(s32 arg0, s32 arg1);
void func_800170B0(void);
void func_8001CEB4(void);
s32 func_80028E74(s32 arg0);
void func_80016594(void *arg0);
s32 func_80015138(s32 n);
void func_8001589C(void *arg0, s32 arg1, s32 arg2);
s32 func_80016710(void);
s32 func_8002C0F4(void);
extern u8 D_80036FEC[];
void func_80028FD4(SVECTOR *v0, SVECTOR *v1);
s32 func_8002A4B4(s32 arg0, s32 arg1);
s16 func_800136E0(s16 a, s16 b, s32 step);
void func_800139F8(MATRIX *src, MATRIX *dst, s32 rot);
extern s32 D_8008FC88;
s32 func_800166FC(s32);
extern volatile u8 D_8008FC8C;
extern s32 D_801D6EC4;
extern s32 D_801D6EC8;
extern s16 D_80097EB4;
extern Sub801F8E70 D_801E5370;
void func_800748D0(long sxy0, long sxy1, long sxy2, long *opz);
extern u8 D_80044208;
void func_80053A8C(void);
extern s32 D_8008FCC0;
void func_800563BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 *arg6, s32 *arg7);
void func_800581D8(s32 arg0, s32 arg1, s32 arg2);
extern Sub80095568 D_8008FF30;
void func_8007E1DC(BActor *arg0);
void func_8007E2DC(BActor *arg0);
extern Sub800441D8 D_800441D8_s;
void func_80027AF4(s32 arg0);
extern s32 D_8008FCA8;
extern s32 D_8008FCB4;
void func_80057B54(s32 arg0, s32 arg1, s32 arg2);
extern Elem80051CDC D_8008FE68[];
void func_80057E2C(s32 arg0, s32 arg1, s32 arg2);
extern Elem80051CDC D_8008FE90[];
extern s32 D_801A8C34;
s32 func_80028B64(s32 arg0);
void func_80066D60(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_800763F0(s32 arg0, s32 arg1);
Target *func_80076660(s32 mask);
s32 func_8005A8D4(s32, s32, Sub8004DE88 *, Sub8004DE88 *, s32, s32, s32, s32, s32 *);
void func_8007B8B0(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4, void (*arg5)());
extern Elem801EAA64 D_801D6F6C[];
extern u16 D_800936F4[];
extern Sub800A0DB0 D_80097EA0;
extern u16 D_80091C0A;
extern s32 D_8003EC54;
extern ModelInst D_801A2E10[];
extern BActor D_801D4BC0[];
extern Sub80045198 *D_8003EAA0;
void func_80029554(s32 *arg0);
extern Elem8005CB58 D_801A9C70[];
extern u8 D_80099FC0[];
extern u8 D_80090014[];
extern Elem800736AC D_801D2EF8[];
Target *func_80078AB0(BActor *a, SVECTOR *pos, SVECTOR *dir, s32 arg3);
void *func_800788D8(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_80077D04(Elem80074728 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80054A2C(Sub8007618C *arg0, s32 arg1, s32 arg2, s32 arg3);
void *func_80074FA4(s32 *seg, Sub8004DE88 *out, s32 mask);
void func_80082430();
void *func_8008C50C(s32 arg0, void *arg1, s16 *arg2, s32 arg3, s32 arg4);
extern Grow80098C94 D_800936EC[];
extern Elem80073B74 D_801D4B68[];
extern Elem80053690 D_80044428[];
void func_80052FAC(Elem80053690 *arg0);
void func_80052EB4(void);
EObj8008BA68 *func_8008F32C(s32 arg0);
extern EObj8008BA68 D_80091944;
s16 func_80022C74(s16 voice, s16 vab, s16 prog, s16 tone, s16 note, s16 fine, s16 voll, s16 volr);  /* SsUtKeyOnV */
s32 func_800542D4(Sub8007618C *arg0, Sub8004DE88 *rot, Sub8004DE88 *base, Sub8004DE88 *out, Sub8004DE88 *out2);
void func_80053F74(Sub8007618C *arg0, s32 arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3);
void func_8007F7BC(BActor *a);
void func_80013CF8(SVECTOR *arg0, SVECTOR *arg1, s32 arg2);
void func_80085D40(BActor *a, s32 mode);
s32 func_80086D48(BActor *a, s32 msg, ...);
void func_80087108(BActor *a);
s32 func_80078C4C(BActor *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3);
void func_80079390(BActor *arg0, Sub8004DE88 *arg1);
extern s32 D_8009117C;
EObj8008BA68 *func_8008B60C(s32 arg0, void *arg1, s32 *arg2);
void func_800859F4(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4);
extern SparkKind D_800930DC[];
extern CVECTOR D_80092814[];
void func_8005B96C(s32 owner, void *pos, s32 r, s32 area, s32 flags, u8 *col, ...);
s32 func_80012BAC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4, s32 arg5, s32 arg6);
s32 func_80013270(s32 arg0, s32 arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3, s32 arg4, s32 arg5);
void func_80014AE8(s32 arg0, SVECTOR *arg1);
s32 func_8008F760(s32 arg0, SVECTOR *dir);
void func_80014714(SVECTOR *arg0, s32 arg1, SVECTOR *arg2);
extern SVECTOR D_8003EA48;
s32 func_8008A898(void *o, SVECTOR *dir, SVECTOR *a, s32 b, s32 c, SVECTOR *out);
void func_80089CA8(EObj8008C780 *o);
void func_80085704(BActor *a);
s32 func_80071ED4(s32 arg0, s32 arg1, s32 arg2, Sub8004DE88 *arg3);
void func_8008C164(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8008821C(s32 arg0, s32 arg1, s16 *arg2, s16 *arg3, u16 *arg4);
Obj8008B564 *func_8008B97C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
EObj8008BA68 *func_8008A660(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 D_80093748;
void func_8008D584(EObj8008ECD4 *o);
extern BoltKind D_80092824[];
void func_80014E9C(s32 x, s32 y, s32 z, SVECTOR *out);
void func_8007E114(BActor *arg0);
extern Obj8007A19C *D_801D6EB8;
extern Target D_801CDFDC[];
extern s32 D_801D6EC0;
Target *func_800792BC(BActor *a, s32 range);
void func_8007E178(BActor *arg0);
void func_8007FBAC(BActor *a);
extern s32 D_801ADF80;
extern u32 *D_801ADF78;
extern s32 D_801ADF84;
extern u32 D_801ADF7C;
extern s32 D_801ADF88;
void func_80057B8C(Marker *m);
void func_80029F64(SVECTOR *v0, VECTOR *v1, long *flag);
extern char D_80050DE8[];
s32 func_800572B4(s32 x, s32 y, s32 depth, s32 font, s32 col, char *str);
s32 func_800128F4(char *buf, s32 n);
void func_80058208(Marker *m);
extern u32 D_801D03F8[3][64][16];
extern volatile BSys80043C70 D_80043C70;
extern s32 D_8003EC48[];
void func_8008A2CC(Obj8008B6D4 *arg0);
void func_8008A210(Obj8008DBC0 *arg0);
void func_8008EDB0(EObj800901B8 *o);
extern BActBlk D_801D4B10;
void func_8008FA3C(void);
void func_8008FBAC(void);
void func_8002C81C(void *r, s32 x, s32 y);
void func_8001BF88(char *status);
extern void (*D_8008FC98)();
void (*func_80017DD8(void (*cb)()))();   /* CdSyncCallback: returns the old one */
s32 func_8001AE84(s32 arg0);
extern BMusicRow D_80036C74[];
s32 func_80017E00(s32 com, u8 *param, u8 *result);
extern RoomInfo *D_801A9AAC;
void func_80023AB4(s32 arg0);
extern SprTex D_80091A28[];
void func_80065494(void *pos, SprTex *tex, s32 flip, s32 *rgb, s32 depth, s32 arg5);
void func_8006E5E4(DivTri *t, s32 depth);
void func_800729D0(SVECTOR *box, MaskScratch *sc);
extern u32 D_801D0BF8[];
extern u32 D_801D1BF8[];
extern CVECTOR D_80051DF0;
void func_80013C18(SVECTOR *in, SVECTOR *out, s32 turns);
s16 func_80023FD0(s16 vc, s16 voll, s16 volr);
s16 func_80022344(s16 voice, s16 vabId, s16 prog, s16 old_note, s16 old_fine, s16 new_note, s16 new_fine);

extern u8 D_80091340[][0x14];  /* the player rows' table (AC1 D_8008A1A0) */

ModelInst *func_80059624(ModelInst **slot, s32 idx, s32 anim, s32 time, s32 blendStep, s32 ovl, s32 ovlTime, SVECTOR *aim);
void func_80082834(void);
void func_8007DC24(void);
void func_80080084(void);
void func_8006BF04(void);
extern u16 D_80036AF4[];

s32 func_8005B334(ModelInst *inst, s32 slot, Sub8004DE88 *pos, Sub8004DE88 *rot, s32 arg4, s32 arg5);

void *func_800157AC(void *base, s32 n, s32 size, void *cmp, void *key);

void func_8007EB48(BActor *a);

extern MATRIX D_800AAFC0;  /* AC1 D_800AD348 */
extern s32 D_801A2564;  /* the depth shift (AC1 D_801A4964; fdat207 D_801B3D34) */
extern SVECTOR D_80091078;
extern SprTex D_80091080;
extern SprTex D_8009108C;
extern CVECTOR D_80091098;
extern u8 D_8009109C[];

void func_8005E048(u16 idx, s32 otOfs, u16 mask, s32 extra);
extern ShotKind D_8009331C[];

extern u8 D_80045178[];
void func_8002CAA4(u32 *ot);                  /* DrawOTag */

void func_8002CB14(void *env);                /* PutDrawEnv */
void func_8002CCE0(void *env);                /* PutDispEnv */

/* A screen word's halves as struct members: GCC 2.8.1 then keeps their loads in order with a primitive's stores (a scalar load at a fixed address never aliases a struct store at a varying one). */
typedef struct SxyHalf { u16 x, y; } SxyHalf;
#define SXY_X(w) (((SxyHalf *)&(w))->x)
#define SXY_Y(w) (((SxyHalf *)&(w))->y)
void func_8008A33C(EObj8008B744 *arg0);
extern Elem80085580 D_8009332C[];
void func_800293C4(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, u8 *arg4);

extern u8 *D_80091014[][6];

void func_8002D384(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);

extern s32 D_801A2560;
void func_80029E2C(VECTOR *v0, VECTOR *v1);
void func_80061700(Area *a, s32 flag, DrawPart **pA, DrawPart **pB, SVECTOR *cam);
#define VSCRATCH ((VECTOR *)0x1F800000)

extern s8 D_8008FE08[];

extern s32 D_8004411C;
extern char D_8008FC9C[];

extern SprFrame *D_80090004[];
void func_80029CE4(s32 r, s32 g, s32 b);
void func_80028CD4(s32 a, s32 b, s32 h);

/* An area table entry seen as its lighting byte (flags' low byte, the Material index). */
typedef struct AreaB {
    u8 _pad0[0x30];
    u8 mat;            /* 0x30 */
    u8 _pad31[0xF];
} AreaB;

void func_80029B84(MATRIX *m);
void func_80029B54(MATRIX *m);
void func_800297A4(MATRIX *m, VECTOR *v0, VECTOR *v1);
void func_8006D8EC(u16 idx, s32 palette);

void func_80029444(MATRIX *m0, MATRIX *m1, MATRIX *m2);

/* The spark spawner's packed word (battleA's fdat207.h). */
/* A spark's packed word (func_8008CA14's arg2). */
typedef struct SparkWord {
    u32 kind : 3;      /* 7: none */
    u32 step : 2;
    u32 life : 5;
    u32 col : 3;
    u32 delay : 4;
    u32 scale : 10;
    u32 sound : 5;     /* 0x1F: none */
} SparkWord;

extern Elem80086854 D_800930A0[];

void func_8002C99C(u32 *ot, s32 n);  /* ClearOTagR */

extern u8 D_8009AFC0[];  /* the model instances' heap (AC1 D_800A1228) */

extern u32 D_801C5FD0[];  /* the areas' lists, moved here by func_80076720 (AC1 D_801C5FD0) */

/* The map objects in use (BMapBlk.list and count, D_801D2BF8_s + 0x1D00) as one block. */
typedef struct BObjList {
    Elem800736AC *obj[0x80];
    s16 count;          /* 0x200 */
} BObjList;
extern BObjList D_801D48F8;

/* The coloured projectile (func_8008C038, ticked by func_80089A7C): AC1's EObj80083A10 + 4 after the head. */
typedef struct EObj8008C038 {
    EffHead8008B934 h; /* 0x00 */
    Vec3s pos;         /* 0x1C */
    s16 unk22;         /* 0x22 */
    SVECTOR vel;       /* 0x24: its jittered direction times its speed (>> 12); vel.pad = unk22 */
    Vec3s unk2C;       /* 0x2C: func_8008BCA0's */
    s16 unk32;         /* 0x32 */
    s32 unk34;         /* 0x34 */
    s32 unk38;         /* 0x38 */
    s32 unk3C;         /* 0x3C: func_8008BCA0's result */
    u8 unk40[0x7C];
    SVECTOR unkBC;     /* 0xBC */
    CVECTOR col;       /* 0xC4 */
    s16 unkC8;         /* 0xC8 */
    s16 unkCA;         /* 0xCA */
} EObj8008C038;

/* The homing projectile (func_8008C478, ticked by func_8008A484): AC1's EObj80084314 + 4 after the head. */
typedef struct EObj8008C478 {
    EffHead8008B934 h; /* 0x00 */
    Vec3s pos;         /* 0x1C */
    SVECTOR dir;       /* 0x22 */
    SVECTOR aim;       /* 0x2A: the target's aim point (func_80079ED0) */
    u8 unk32[0x2];
    s32 unk34;         /* 0x34 */
    void *target;      /* 0x38 */
    u16 unk3C;         /* 0x3C: its age in ticks */
    u16 unk3E;         /* 0x3E: the tick it starts homing */
    u16 kind;          /* 0x40: its row of D_800986BC (HomingKind) */
    u16 unk42;         /* 0x42 */
    u8 unk44[0x78];
    SVECTOR rot;       /* 0xBC: its heading */
    u8 unkC4[0x6];
    u16 blink;         /* 0xCA */
} EObj8008C478;
extern HomingKind D_80093114[];
void func_8008A52C(EffHead8008B934 *o, s32 arg1, s32 arg2, s32 arg3);
void func_80088674(EObj80089A7C *o);

EObj8008C478 *func_8008B070(s32 arg0, Vec3s *pos, s32 arg2, SVECTOR *arg3, SVECTOR *dir, s32 kind, s32 arg7, void *target);

/* A kind of falling piece (D_80092910[], 28 bytes; func_8008CBCC): AC1's PieceKind with a colour and a shot
   effect kind inserted at 0x0E. */
typedef struct PieceKind8008CBCC {
    s16 speed;         /* 0x00 */
    u8 unk2[0x2];
    u16 life;          /* 0x04 */
    u8 snd;            /* 0x06 */
    u8 unk7;
    s16 count;         /* 0x08: pieces at once */
    s16 spread;        /* 0x0A: the jitter mask of each piece's heading */
    u16 turn;          /* 0x0C: added to the heading */
    CVECTOR col;       /* 0x0E: col.cd is the shot effect kind on landing (func_8008C50C), 0xFF for none */
    u8 unk12[0x2];
    s32 spark;         /* 0x14 */
    u32 settle;        /* 0x18 */
} PieceKind8008CBCC;
extern PieceKind8008CBCC D_80092910[];

/* A falling piece (func_8008CBCC; ticked by func_8008C948): AC1's EObj80087BC8 + 4 after the head, with its
   kind and colour. */
typedef struct EObj8008C948 {
    EffHead8008B934 h; /* 0x00: h.unk8 is its owner */
    s16 unk1C[3];      /* 0x1C */
    s16 vel[3];        /* 0x22 */
    u8 unk28[0x2];
    SVECTOR hit;       /* 0x2A: where it hit; hit.pad (0x30): 2 on a solid object, else 1 */
    u8 unk32[0x2];
    s32 spark;         /* 0x34 */
    u32 settle;        /* 0x38: func_8008C164's arguments: bits 0-9, 10-17 and 18-22 */
    u8 unk3C[0x4];
    u16 kind;          /* 0x40: its row of D_80092910 */
    u8 unk42[0x7A];
    CVECTOR col;       /* 0xBC */
    u16 unkC0;         /* 0xC0: 0x11A */
    u16 unkC2;         /* 0xC2: 0x38 */
    s16 unkC4;         /* 0xC4: 100 */
} EObj8008C948;
void func_8008C948(EObj8008C948 *o);
EObj8008C948 *func_8008CBCC(s32 arg0, Sub8004DE88 *at, s32 arg2, Vec3s *pos, s32 kind, s32 arg5, SVECTOR *rot);

/* A volley's shot kind (D_80092980[], 40 bytes; func_8008DEC0): AC1's VolleyKind, unk6 signed. */
typedef struct VolleyKind8008DEC0 {
    s16 speed;         /* 0x00 */
    s16 spread;        /* 0x02: the jitter mask on each axis of its direction (0 or less: none) */
    u16 unk4;          /* 0x04 */
    s16 unk6;          /* 0x06: the first of the shot's unk10 frames (unkBC) */
    s16 unk8;          /* 0x08: func_8008A898's */
    u8 snd;            /* 0x0A */
    u8 unkB;
    u32 n : 8;         /* 0x0C: its burst: 1 spark, or this many within spread (func_8008B7B8) */
    u32 nspread : 8;   /* 0x0D: their spread */
    u32 count : 8;     /* 0x0E: how many shots at once */
    u32 fx : 2;        /* bits 24-25: an effect with each shot (func_8008A700) */
    u32 fxRow : 6;     /* bits 26-31: its size, a row of D_80092C00 */
    s16 unk10;         /* 0x10: non-zero: the shot's unkBC cycles through unk10 values from unk6 */
    s16 unk12;         /* 0x12: added to its unkBE a tick */
    u8 unk14[0x8];
    CVECTOR col;       /* 0x1C: the effect's colour */
    s32 unk20;         /* 0x20 */
    s32 unk24;         /* 0x24 */
} VolleyKind8008DEC0;
extern VolleyKind8008DEC0 D_80092980[];
extern s16 D_80092C00[][2];

/* A volley's shot (func_8008DEC0; ticked by func_8008DB18): AC1's EObj80088664 + 4 after the head, with its
   range kept (kind 10 fires a volley of kind 11 at three times it when it ends). */
typedef struct EObj8008DB18 {
    EffHead8008B934 h; /* 0x00 */
    Vec3s pos;         /* 0x1C */
    s16 kind;          /* 0x22: its row of D_80092980 */
    s16 range;         /* 0x24 */
    SVECTOR vel;       /* 0x26: vel.pad is its life (range / speed) */
    Vec3s unk2E;       /* 0x2E: func_8008A898's */
    s16 burst;         /* 0x34 */
    u8 unk36[0x2];
    s32 unk38;         /* 0x38: its kind's unk20 */
    s32 unk3C;         /* 0x3C: its kind's unk24 */
    s32 unk40;         /* 0x40: func_8008A898's result */
    u8 unk44[0x78];
    u16 unkBC;         /* 0xBC: its kind's unk6 */
    u16 unkBE;         /* 0xBE: its kind's unk4 */
    s16 unkC0;         /* 0xC0: 100 */
} EObj8008DB18;
void func_8008DB18(EObj8008DB18 *o);
EObj8008DB18 *func_8008DEC0(s32 arg0, Sub8004DE88 *arg1, SVECTOR *dir, Vec3s *pos, s32 range, s32 kind);

/* A missile's kind (D_80092C20[], 36 bytes; func_8008E1B0): AC1's MissileKind, the blast byte now the shot
   effect kind of its burst (0xFF for none). */
typedef struct MissileKind8008E1B0 {
    s16 speed;         /* 0x00 */
    u16 size;          /* 0x02 */
    u8 unk4[0x2];
    s16 unk6;          /* 0x06 */
    u8 snd;            /* 0x08 */
    u8 unk9;
    u8 n;              /* 0x0A: its burst's shots (func_8008B7B8) */
    u8 nspread;        /* 0x0B */
    s32 light;         /* 0x0C: its light's (func_8005B96C), 0: none */
    u8 lcol[0x3];      /* 0x10: the light's colour */
    u8 jitter;         /* 0x13: its trail's (func_8008C7FC) */
    u8 unk14[0x3];
    u8 fx;             /* 0x17: a hit's shot effect kind (func_8008C50C), 0xFF: none */
    u8 flash;          /* 0x18: else a flash this size / 64 (func_8008A660), 0: none */
    u8 angle;          /* 0x19: its trail's */
    u8 rate;           /* 0x1A */
    u8 life;           /* 0x1B */
    s32 unk1C;         /* 0x1C */
    s32 unk20;         /* 0x20 */
} MissileKind8008E1B0;
extern MissileKind8008E1B0 D_80092C20[];

/* A missile (ticked by func_8008E1B0): AC1's EObj80088C80 + 4 after the head, with its range kept as the
   volley's shot (EObj8008DB18) has it. */
typedef struct EObj8008E1B0 {
    EffHead8008B934 h; /* 0x00 */
    Vec3s pos;         /* 0x1C */
    s16 kind;          /* 0x22: its row of D_80092C20 */
    s16 range;         /* 0x24 */
    SVECTOR vel;       /* 0x26 */
    Vec3s unk2E;       /* 0x2E */
    s16 burst;         /* 0x34 */
    u8 unk36[0x2];
    s32 unk38;         /* 0x38 */
    s32 unk3C;         /* 0x3C */
    s32 unk40;         /* 0x40 */
    u8 unk44[0x86];
    u16 blink;         /* 0xCA */
    u8 unkCC[0x4];
    CVECTOR col;       /* 0xD0: kinds 6, 7, 11 and 12 fade it each tick (func_8008E190) */
} EObj8008E1B0;
void func_8008E190(u8 *arg0);
EObj8008E1B0 *func_8008E664();

/* A bomb (func_8008EBAC; ticked by func_8008E8FC): AC1's EObj80088C80 + 4 after the head; it falls (vel.vy
   gains 0x28 a tick) until func_80088BF8 finds a hit. Its kind is a row of D_80092E60 (MissileKind8008E1B0). */
typedef struct EObj8008E8FC {
    EffHead8008B934 h; /* 0x00 */
    Vec3s pos;         /* 0x1C */
    s16 kind;          /* 0x22: its row of D_80092E60 */
    SVECTOR vel;       /* 0x24: vel.pad is its life (0x7FFF / speed) */
    Vec3s unk2C;       /* 0x2C */
    s16 unk32;         /* 0x32 */
    s32 unk34;         /* 0x34: its kind's unk1C */
    s32 unk38;         /* 0x38: its kind's unk20 */
    s32 unk3C;         /* 0x3C: func_8008A898's result */
    u8 unk40[0x7C];
    SVECTOR rot;       /* 0xBC: its heading (func_80014E9C) */
    u8 unkC4[0x6];
    u16 blink;         /* 0xCA */
} EObj8008E8FC;
extern MissileKind8008E1B0 D_80092E60[];
s32 func_80088BF8();
void func_8008E8FC(EObj8008E8FC *o);
EObj8008E8FC *func_8008EBAC();

extern s32 D_8008FDF0[];
extern s32 D_8008FDEC[];
extern s32 D_8008FDF8[];

void func_80056754(void);

/* The kind-4 effect func_8008E794 spawns, ticked by func_8008E4AC: it moves along dir at speed (eased by
   accel), sways by unk2E up to +-unk32, and blows up (func_8008D914) on a wall, an object or near an actor. */
typedef struct EObj8008E794 {
    EffHead8008B934 h;
    s32 owner;         /* 0x1C: the actor it came from */
    SVECTOR dir;       /* 0x20 */
    s16 speed;         /* 0x28 */
    s16 accel;         /* 0x2A */
    s16 sway;          /* 0x2C */
    s16 swayStep;      /* 0x2E */
    u16 radius;        /* 0x30: how near an actor sets it off */
    u8 swayMax;        /* 0x32 */
    u8 unk33;          /* 0x33: the blast's kind */
    Vec3s unk34;       /* 0x34: the blast's sizes */
    u16 unk3A;         /* 0x3A: frames before radius counts */
    u8 _pad3C[0x80];
    s16 unkBC;         /* 0xBC */
    s16 unkBE;
    SVECTOR unkC0;     /* 0xC0: dir's angles (func_80014E9C) */
    SVECTOR unkC8;     /* 0xC8 */
    CVECTOR unkD0;     /* 0xD0 */
} EObj8008E794;

/* Its kinds (func_8008E794's arg3). */
typedef struct Row8008E794 {
    u16 speed;
    u16 accel;
    u16 radius;
    u8 swayMax;
    u8 _pad7;
    u8 unk8;
    u8 _pad9;
    u16 life;
    u16 unkC;
    SVECTOR unkE;
} Row8008E794;


extern Row8008E794 D_800928E4[];

extern u8 D_8013C560[];  /* the draw buffers' packet areas */
extern u32 D_80182560[];  /* the ordering tables */
extern u32 D_8018A560[];
extern u32 D_80192560[];
extern u32 D_8019A560[];
void func_800164CC(void *p, s32 n);

/* The stun's hit as func_8007D830 hands it to an actor's unk64 callback (Obj80075280 and two bytes). */
typedef struct Hit8007E6A8 {
    u8 flags;
    u16 val;
    u8 unk4;
    u8 unk5;
} Hit8007E6A8;

extern SVECTOR D_80097EB6;  /* the particles' acceleration */
extern CVECTOR D_80091184;  /* the knock-back smoke's colour */
extern SVECTOR D_80091188;  /* the stun sparks' velocity */
extern CVECTOR D_80091190;  /* and colours */
extern CVECTOR D_80091194;

EObj8008D0C4 *func_8008BCBC(s32 arg0, s32 arg1, s32 arg2, s32 angle, s32 rate, SVECTOR *vel, SVECTOR *acc,
                            CVECTOR *col, CVECTOR *dcol);

void func_80011F94(BDrawEnv *env, s32 x, s32 y, s32 w, s32 h);
void func_80011FF0(BDispEnv *env, s16 x, s16 y, s16 w, s16 h);

extern void (*D_80097EC0[])();  /* the battle's handlers (D_80097EA0.unk4) */
extern Sub80045198 *D_8003EAA4;
extern Sub80045198 *D_8003EAA8;  /* player 2's block */
extern u8 D_801D6EF8[];  /* the two target blocks (0x38 bytes each) */
extern u8 D_8003EA94;
extern u8 D_8003EA91;
extern u8 D_800AB560[];  /* the load buffer */
extern u16 D_80044598[];
extern s32 *D_801E5390;
void func_80011F28(void *p);
void func_8001586C(void *dst, void *src, s32 n);
void func_80058730(s32 arg0, s32 *arg1);
void func_8005C8AC(u16 i, u8 *tmd);
void func_80076720(u8 *data, u32 size);
void func_80077C78(s32 *arg0);
void func_80077B08(u16 *arg0);
void func_8005B8EC(u8 *src);
void func_80078178(u16 *src);
void func_8008342C(BActor *a);

/* The status display's sprites (func_80056754): each a texture and its screen position after it. */
extern SprTex D_8008FCDC[];  /* the radar's frames, by the player block's unk275[2] & 0xF */
extern SprTex D_8008FD0C;    /* the radar without a range */
extern SprTex D_8008FD18;    /* the energy bar's frame */
extern Vec2s D_8008FD24;
extern CVECTOR D_8008FD28;   /* the energy bar's colour */
extern SprTex D_8008FD2C;    /* the other player's hit */
extern Vec2s D_8008FD38;
extern SprTex D_8008FD3C;    /* a hit */
extern Vec2s D_8008FD48;
extern SprTex D_8008FD4C;    /* the area warning */
extern Vec2s D_8008FD58;
extern SprTex D_8008FD5C;    /* low hit points */
extern Vec2s D_8008FD68;
extern SprTex D_8008FD6C;    /* overheating */
extern Vec2s D_8008FD78;
extern SprTex D_8008FD7C;    /* the actor's unk3A warning */
extern Vec2s D_8008FD88;
extern Vec2s D_8008FD8C;     /* the radar's position (x set to 0x14 each frame) */
extern s32 D_8008FD90;
extern s32 D_8008FD94;       /* the two boxes' colours */
extern s32 D_8008FD98;
extern s32 D_8008FD9C;       /* the other actor's marks on the radar */
extern s32 D_8008FDA0;
extern s32 D_8008FDA4;
extern s32 D_8008FDA8[];     /* the range box's colour */
void func_800632E8(s32 x0, s32 y0, s32 x1, s32 y1, CVECTOR *col, s32 z, s32 abr);

/* An effect of D_801D1D2C as the scene pass draws it (func_800669B4; 0xE4 bytes: AC1's EffDraw with 4 more bytes
   before 0xB8). */
typedef struct EDraw800669B4 {
    SVECTOR pos;       /* 0x00: pos.pad: 0 when drawn */
    u8 unk8[0x6];
    s16 area;          /* 0x0E */
    u8 kind;           /* 0x10: 0-6 */
    u8 unk11[0xAB];
    u16 unkBC;
    s16 unkBE;
    s16 unkC0;
    s16 unkC2;
    u16 unkC4;
    s16 unkC6;
    s16 unkC8;
    u16 unkCA;
    u8 unkCC[0x4];
    u8 unkD0[0x2];
    s16 unkD2;
    u8 unkD4[0xC];
    u8 unkE0[0x4];
} EDraw800669B4;

extern s32 D_8003EA3C[];
extern u8 D_80091064[];
void func_80065C44(void);
s32 func_8006647C(s32 far, SVECTOR *pos, s32 w, s32 h);

void func_80017594(void);
void func_8007DA4C(void);

/* BActor under AC1's Actor member names, for handlers ported from AC1's (func_80084F98): MOA's 9 bytes at 0x3A
   (BActor unk3A-unk42), then AC1's members from side on, 9 bytes later up to mode and 8 bytes later from link. */
typedef struct MActor {
    SpawnRec *rec;     /* 0x00 */
    ActorDef *def;     /* 0x04 */
    SVECTOR unk8;      /* 0x08 */
    SVECTOR unk10;     /* 0x10 */
    SVECTOR unk18;     /* 0x18 */
    SVECTOR prev;      /* 0x20 */
    u16 width;         /* 0x28 */
    u16 height;        /* 0x2A */
    s16 unk2C;         /* 0x2C */
    s16 unk2E;
    s16 unk30;         /* 0x30 */
    u16 unk32;
    u8 unk34[0x2];
    u16 unk36;         /* 0x36 */
    u16 unk38;
    u16 m3A;           /* 0x3A: BActor unk3A-unk42 */
    s16 m3C;
    s16 m3E;
    u8 m40[0x2];
    u8 m42;
    u8 side;           /* 0x43: AC1 0x3A */
    u8 unk3B;
    u8 unk3C;          /* 0x45 */
    u8 unk3D;          /* 0x46: the motion mode */
    u8 unk3E;
    u8 unk3F;
    u8 unk40;          /* 0x49 */
    u8 mode;           /* 0x4A */
    u8 unk42[0x5];
    void *link;        /* 0x50: AC1 0x48 */
    void (*think)();
    void (*unk50)();
    void (*unk54)();
    void (*unk58)();
    void (*unk5C)();
    void *model;       /* 0x68 */
    MotionCh motion;   /* 0x6C */
    s16 unkCC[3];      /* 0xD4 */
    s16 timer;         /* 0xDA */
    u8 unkD4[0x8];
    u8 aim;            /* 0xE4 */
    u8 unkDD[0x3];
    struct MActor *aimLink;
    SVECTOR aimPos;    /* 0xEC */
    u8 goal;           /* 0xF4 */
    u8 unkED[0x3];
    void *goalLink;
    SVECTOR goalPos;   /* 0xFC */
    Half5 unkFC;       /* 0x104 */
    u8 unk106[0x2];
    Vec3s unk108;      /* 0x110 */
    s16 unk10E;
    s32 unk110;        /* 0x118 */
    u8 unk114[0x34];
    u16 unk148;        /* 0x150 */
    u8 unk14A[0x4];
    u8 flash[0x3];     /* 0x156 */
    u8 unk151[0xB];
    s32 unk15C;        /* 0x164 */
    u16 hp;            /* 0x168 */
    u16 unk162;
    u16 unk164;
    u8 unk166[0xA];
} MActor;

void func_800828BC();  /* (MActor *a): its callers pass the actor unprototyped */

extern SVECTOR D_80091910;  /* the burst's particles' velocity (func_800828BC) */
extern CVECTOR D_80091918;  /* and their colour and its step */
extern CVECTOR D_8009191C;
extern BurstSpec D_800918EC;  /* the player's burst (func_80079828) */

void func_8008F8B8(SVECTOR *pos, SVECTOR *rot);
void func_8008389C(MActor *a, s32 mode);
s32 func_80085180(MActor *a, s32 msg, ...);  /* the 0xB0 stance's move picker (unk5C) */


/* The match loop (func_80051F4C): the players' blocks saved before the match and put back after it. */
typedef struct BPlayerSave {
    s32 w[0xE8];
} BPlayerSave;

extern BPlayerSave D_80093750;
extern BPlayerSave D_80093AF0;
extern u8 D_80093E90[];   /* the match's heap (0x4000) */
extern RECT D_8008FC90;
extern u8 D_801D4C09;
extern u16 D_8003EAB0[4];  /* the wins and losses (player 2's wins, ..., capped at 999) */
extern u8 D_80045932;
extern u8 D_80044203;  /* D_800441D8_s.unk2B: the sound volume */
void func_8007D7B4(BRec *r);
void func_8007D824(BRec *r);
void func_80087658(void);
void func_80087B90(SVECTOR *out);
void func_8005301C(SVECTOR *cam1, SVECTOR *cam2);
void func_80053C04(s32 arg0);
void func_8008FC10(void);
void func_80077A24(void);
void func_80077FD8(void);
void func_8007DBEC(void);
void func_8008C6C4(void);
void func_8005C1E8(void);
void func_800781D0(void);
void func_800558C0(void);
void func_800881D0(void);
void func_8008F660(void);
void func_800527EC(void);


/* A primitive's tag as libgpu's P_TAG sees it: addPrim is two stores of the 24-bit address (func_80067404). */
typedef struct BTag {
    unsigned addr : 24;
    unsigned len : 8;
} BTag;

/* The split-screen render pass (func_80067404): the clock's and the replay bar's sprites, the banners. */
extern SprTex D_800910E4;
extern Sub8007BA2C D_800910F0;
extern Sub8007BA2C D_800910F4[2];   /* the replay bar: its x end set from the recorders' room */
extern SprTex D_800910FC;
extern Sub8007BA2C D_80091108;
extern SprTex D_8009110C;
extern Sub8007BA2C D_80091118;
extern SprTex D_8009111C;
extern Sub8007BA2C D_80091128;
extern SprTex D_8009112C;
extern Sub8007BA2C D_80091138;
extern SprTex D_8009113C;
extern Sub8007BA2C D_80091148;
extern SprTex D_8009114C;
extern Sub8007BA2C D_80091158;
extern SprTex D_8009115C;
extern Sub8007BA2C D_80091168;
extern s32 D_8008FDFC[2];
extern u16 D_800451A0;   /* D_80045198.unk8 */
extern BActor D_801D4D38;  /* D_801D4BC0[1], player 2's actor */
void func_80067404(CamPose *a, CamPose *b);


/* The shoulder cannon (func_80081B18; battleA's fdat208 func_80082898). */
extern CannonRow D_80091310[];  /* the shoulder cannons' rows */
extern CVECTOR D_800918E0;      /* row 0's shot colour and its two words (func_8008AC30) */
extern s32 D_800918E4;
extern s32 D_800918E8;

/* The gun's tick (func_80080DF4; battleD's fdat208 func_80081B74). */
extern GunKind D_80091198[];  /* the guns' kinds */

#endif /* FDAT209_H */
