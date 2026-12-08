#ifndef FDAT211_H
#define FDAT211_H

#include "common.h"
#include "ac1/fdat202.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */

/* @types */#include "psyq_gte.h"
#include "gte.h"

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

/* One of the render global's two draw buffers (MRender.buf, 0x80 bytes; AC1's per-buffer globals). */
typedef struct MDrawBuf {
    u8 _pad0[0x4];
    void *unk4;        /* 0x04 */
    u8 _pad8[0x16];
    u8 unk1E;          /* 0x1E: dithering */
    u8 _pad1F;
    u8 unk20;          /* 0x20: background clearing */
    u8 _pad21[0x57];
    u8 *pkt;           /* 0x78: its packet area */
    u8 *pktEnd;        /* 0x7C */
} MDrawBuf;

/* The render global (AC1's RenderGlobal, laid out anew; fdat207's has its lights 0x4B0 later). */
typedef struct MRender {
    MDrawBuf buf[2];   /* 0x000 */
    u8 _pad100[0x4];
    MDrawBuf *cur;     /* 0x104: the buffer being drawn (AC1 D_801A5F1C[0]) */
    u8 *pktBase;       /* 0x108: the packet areas' base */
    DrawBuf *draw;     /* 0x10C: the buffer's packet area, unk8 its next free packet (AC1 D_801A5F24[0]) */
    u32 *ot;           /* 0x110 */
    u8 *tmds[1];       /* 0x114: indexed by model set */
    u8 *tmd;           /* 0x118: the current TMD */
    u8 *files[1];      /* 0x11C: the TMD files by model set */
    u8 _pad120[0x60C];
    SVECTOR *vtxSrc;   /* 0x72C: the rtps loops' source vertices */
    u8 _pad730[0x50];
    ProjVtx vtx[0x5DC];    /* 0x780 */
    u8 _pad6540[0x4];
    s32 unk6544;           /* 0x6544 */
    s32 rcnt;              /* 0x6548: the root counter when the last frame went up (AC1 D_801AC810) */
    s32 unk654C;           /* 0x654C: cleared with unk6550 as the buffers flip */
    s32 unk6550;
    u32 frame;             /* 0x6554: frame counter (AC1 vtx + 0x5DD4) */
    u32 unkFrame[0x10];    /* 0x6558: bitset by area, the areas drawn this frame */
    u32 visible[0x42];     /* 0x6598: bitset by object id */
    Material areas[32];    /* 0x66A0: lighting per area (fdat209 0x6818) */
    s32 depthCue;          /* 0x73A0: nonzero = the rtps loops store IR0 in vtx[].p */
    struct Area *room;     /* 0x73A4: the area the camera is in (AC1 D_801AD668) */
    CamPose cam;           /* 0x73A8: the camera's position and angles (fdat209 0x7548) */
    MATRIX view;           /* 0x73B8: the camera (func_80063CA4) */
    VECTOR viewTrans;      /* 0x73D8 */
    MATRIX viewQ;          /* 0x73E8: view's rotation / 4 */
    MATRIX mats[11];       /* 0x7408: by a part's matrix index (func_80068EB0) */
    SprEntry spr[0x400];   /* 0x7568: the billboard sprites */
    VolLight vlight[16];   /* 0xB568 */
    VolLight *vlnext;      /* 0xB868: the next free light */
    s32 nvlight;
} MRender;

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
    s16 unk1C[0x8];    /* 0x1C: the camera's eye (0-2) and the point looked at (4-6) last frame (func_800878A8) */
    SVECTOR unk2C;
    s32 unk34;
    void *unk38;       /* 0x38: the map object locked on (func_80087684 favours it) */
} Sub801EAA28;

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
    BoxHit hit;        /* 0x1000C: the segment query's hit (D_801CDFDC[0] in fdat209) */
} AreaTab;

/* The program's state block (fdat207 D_800A0DB0; fdat208 D_80098E20). */
typedef struct Sub800A0DB0 {
    u8 unk0;
    u8 _pad1[0x3];
    void (**unk4)();   /* 0x04: the current handler (func_80091390) */
    u8 *unk8;          /* 0x08: the load buffer's next free byte (func_80055214) */
    s32 unkC;
    u16 unk10;         /* 0x10: counts down from 30 (func_8007E47C) */
    u16 unk12;
    u16 unk14;         /* 0x14: the round's time (the longer build's unk250 x 22; func_80055828) */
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
    s16 unkA;            /* 0x0A: the boost's countdown (func_80084E0C); cleared when no move is held (func_800869D4; AC1 unk12) */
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
    u8 unk255;           /* 0x255: its arena (func_80055828) */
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
    u8 _pad316[0x82];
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
    u8 _pad6B6[0x82];
    struct BActor *unk738; /* player 2's unk398 (its actor) */
} Sub80045198;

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
    BActor *unk23A4;    /* the actor being ticked */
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

typedef struct BCurReverb {
    u8 _pad0[0x38];
    Reverb cur;
} BCurReverb;

typedef struct BMusicRow {
    u16 len[16];
    u8 loc[4];
} BMusicRow;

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

typedef struct BObjList {
    Elem800736AC *obj[0x80];
    s16 count;          /* 0x200 */
} BObjList;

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

/* @data */
extern BMapBlk D_801CCCB8_s;  /* the map block (c_syms) */
extern CVECTOR D_8009A1E0[];
extern CVECTOR D_8009A1A0[];
extern CVECTOR D_8009A160[];
extern SVECTOR D_80091B98;
extern SVECTOR D_80091B90;
extern SVECTOR D_80091B88;
extern SVECTOR D_80091B80;
extern u8 D_801CECD8[];
extern Sub80078CFC *D_800980FC;
extern AreaTab D_801B8090_s;  /* D_801B8090 as the table and its allocator (c_syms) */

/* @funcs */
void func_80013EF8(s16 arg0, MATRIX *arg1);
void func_80029B24(MATRIX *m);
void func_80029BB4(MATRIX *m);
void func_8002A224(SVECTOR *r, MATRIX *m);
void func_80029954(MATRIX *m, SVECTOR *v0, SVECTOR *v1);
void func_8002F7CC(s32, s32, s32);

/* @decls (tools/portlib.py) */
void func_80051EDC(void);
void func_800527D0(s32 arg0, u32 *arg1, u8 *arg2);
extern Elem8004C7A8 D_80044218[];
s16 func_80027EF4(u32 *arg0, s32 arg1);
s16 func_80028864(u8 *arg0, s32 arg1, s16 arg2);
void func_80028A84(s32 arg0);
s32 *func_80052878(s32 *arg0);
void func_80052978(void);
void func_80052E00(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3);
s32 func_80052C10(s32 id, u8 *prog, Sub8004DE88 *pos, s32 vol, s32 range, s32 falloff, s32 pitch);
void func_80052FFC(s32 arg0, s32 arg1);
void func_800531EC(s32 id, s32 key, s32 l, s32 r, s32 pitch);
void func_80053098(s32 arg0, s32 arg1, s32 arg2);
void func_800535EC(s32 id, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern SndReq D_80045158[4];
void func_800539C8(s16 arg0);
void func_800211A4(s32 arg0, s16 arg1, s16 arg2);
void func_80053EB8(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_80053F80(Sub8007618C *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2);
void func_800135DC(Sub8004EFB8 *arg0, s32 arg1, s16 arg2);
void func_80054020(MotionCh *m, s32 n, SVECTOR *v);
s32 func_8005408C(SVECTOR *v, SVECTOR *out, s32 w, s32 h, s32 arg4);
void func_80054A44(Sub8007618C *arg0, s32 arg1, s32 arg2);
void func_80054A98(Sub8007618C *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_80054AD0(Sub8007618C *arg0);
s32 func_80054D4C(Sub8007618C *arg0);
s32 func_80054F60(Sub8004EFB8 *arg0, s32 arg1, s32 arg2);
s32 func_80054F9C(Sub8007618C *arg0, Sub8004DE88 *arg1);
s32 func_80055004(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_80054D9C(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_80054C40(Sub8007618C *arg0);
s32 func_8005505C(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_80054CA0(Sub8007618C *arg0);
s32 func_800550AC(Sub8007618C *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2);
s32 func_80055C90(s32 x0, s32 z0, s32 x1, s32 z1, s32 r2, s32 *ox0, s32 *oz0, s32 *ox1, s32 *oz1);
void func_80057A58(s32 arg0, s32 arg1, s32 arg2, s32 arg3, ...);
extern s32 D_8009009C[];
void func_80065E9C(Sub8007BA2C *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80057C90(SVECTOR *v0, long *sxy);
void func_80058150(Marker *m);
void func_80058118(s32 x, s32 y, s32 col);
extern char D_80050E04[];
s32 func_800576D8(s32 x, s32 y, s32 depth, s32 font, s32 col, char *str);
void func_80058428(s32 arg0, s32 arg1, s32 arg2);
extern Elem80051CDC D_80090194[];
void func_8005797C(s32 arg0, s32 arg1, s32 arg2, Elem80051CDC *arg3);
void func_800587CC(Marker *m);
void func_8005879C(s32 arg0, s32 arg1, s32 arg2);
s32 func_80058CAC(Obj80053908 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_80058AC0(Obj80053908 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80058B3C(s32 arg0, s32 arg1);
void func_80058DFC(void *pose, AnimPart *parts);
u16 *func_80058F00(u16 *stream, AnimPart *parts, s32 from, s32 to, s32 mask);
void func_80059454(u16 *p, AnimPart *parts, s32 blend, s32 mask);
void func_80059898(Elem8005460C *arg0);
void func_80059B00(s16 *anim, s32 time, s32 *frame, s32 *arg3);
void func_8005AD2C(Obj800558A8 *arg0);
void func_8005B22C(ModelInst *inst);
void func_8005B28C(Obj80055E20 *arg0, u8 *arg1);
void func_8005B2E8(SVECTOR *v0, SVECTOR *v1);
void func_8005B31C(Obj800563DC *o, SVECTOR *out, s32 a, s32 b, s32 c);
void func_8005B438(Obj800563DC *o, SVECTOR *out, s32 a, s32 b, s32 c, s32 d);
void func_8005B758(Obj800563DC *obj, s32 n);
void func_8005B82C(Obj800563DC *obj, s32 n);
void func_8005B550(s32 i);
void func_8005BD3C(void);
extern Tmpl80056958 D_800AB240[32];
extern Elem80056A54 D_801A2E68[];
void func_8005BE38(void);
Elem80057134 *func_8005C010(void);
extern Elem80057134 D_801A2DA8[];
void func_8005C554(void);
void func_8005D390(long *opz, long sxy0, long sxy1, long sxy2);
void func_8005E40C(long *opz, long sxy0, long sxy1, long sxy2);
void func_8005E430(SVECTOR *v, CVECTOR *rgb, long p);
void func_8005E464(SVECTOR *v0, CVECTOR *rgb, long p);
void func_8005E488(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *rgb, long p);
void func_8005E4C0(SVECTOR *v);
void func_8005F6D8(SVECTOR *v0, long *sxy, long *p, long *otz);
void func_800610E8(long *opz, long sxy0, long sxy1, long sxy2);
void func_8006110C(SVECTOR *v0, CVECTOR *rgb, long p);
void func_80061130(CVECTOR *rgb, long p);
s32 func_800619F8(SVECTOR *a, SVECTOR *b);
s32 func_8006191C(SVECTOR *v);
void func_80062350(ColorRampSrc *src);
extern CVECTOR D_8009A120[];
u8 *func_80063930(u8 *s, CVECTOR *c);
long func_8006566C(SVECTOR *v0, long *sxy);
void func_80067C44(SVECTOR *v, s32 n);
extern RenderGlobal D_8019C428;
void func_80067C90(long *opz, long sxy0, long sxy1, long sxy2);
void func_80067CB4(SVECTOR *v0, CVECTOR *rgb);
void func_800687AC(SVECTOR *v, s32 n);
void func_800691D0(SVECTOR *v0, CVECTOR *rgb, long p);
void func_800691F4(CVECTOR *rgb, long p);
void func_80069210(long *opz, long sxy0, long sxy1, long sxy2);
void func_80069234(SVECTOR *v0, CVECTOR *rgb);
void func_80069254(long p);
void func_800697A8(SVECTOR *v, s32 n);
void func_800697FC(u16 arg0, s32 arg1, s32 arg2, u16 arg3, s32 arg4);
void func_8006A444(u32 arg0);
void func_80069984(u16 arg0, s32 arg1, s32 arg2);
void func_8006ACBC(u16 arg0, s32 arg1, u16 arg2, s32 arg3);
void func_80069920(long *opz, long sxy0, long sxy1, long sxy2);
void func_80069944(SVECTOR *v0, CVECTOR *rgb, long p);
void func_80069968(CVECTOR *rgb, long p);
void func_8006ABE8(long *opz, long sxy0, long sxy1, long sxy2);
void func_8006AC0C(SVECTOR *v, CVECTOR *rgb, long p);
void func_8006AC40(SVECTOR *v0, CVECTOR *rgb, long p);
void func_8006AC64(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *rgb, long p);
void func_8006AC9C(SVECTOR *v);
void func_8006BEB0(SVECTOR *v0, VECTOR *v1);
void func_8006C7BC(SVECTOR *v0, long *sxy, long *p, long *otz);
long func_8006CA5C(long sxy0, long sxy1, long sxy2);
void func_8006CA88(SVECTOR *v0, CVECTOR *rgb);
void func_8006CAA8(CVECTOR *rgb);
void func_8006D5C0(SVECTOR *v0, long *sxy, long *p, long *otz);
long func_8006D860(long *opz, long sxy0, long sxy1, long sxy2);
void func_8006D888(SVECTOR *v0, CVECTOR *rgb);
void func_8006D8A8(CVECTOR *rgb);
void func_8006F53C(SVECTOR *v0, CVECTOR *rgb);
void func_8006F55C(CVECTOR *rgb);
void func_8006FDA8(SVECTOR *v0, CVECTOR *rgb);
void func_8006FDC8(CVECTOR *rgb);
void func_80070964(SVECTOR *v0, CVECTOR *rgb);
void func_80070984(CVECTOR *rgb);
void func_800711A8(SVECTOR *v0, CVECTOR *rgb);
void func_800711C8(CVECTOR *rgb);
s32 func_80071DD4(Area *a);
extern Elem800730DC D_801B8090[];
void func_80072498(void);
extern RelPair D_801A8090[0x400];
void func_800724DC(void);
extern u32 D_801C9CB8[3][0x400];
void func_80072530(void);
void func_80072640(u32 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80072694(u32 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800726EC(Sub8004DE88 *arg0, s32 arg1);
void func_800727AC(Sub8004DE88 *arg0, s32 arg1);
void func_80072908(u32 *map, s16 y0, s16 y1, u32 *out);
void func_80072A8C(MaskScratch *sc, u32 x, u32 y, u32 z);
s32 func_80073190(s32 arg0, Obj800895B0 *arg1);
s32 func_80072E44(s32 area, SVECTOR *pos);
void func_800731F0();
s32 func_800734CC(SVECTOR *base, BoxObj *q);
void func_80073A00(Sub8006F234 *arg0, s16 *arg1, s32 *arg2);
s32 func_800739AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80075DAC(Sub8004DE88 *arg0, Obj80071610 *arg1);
extern Elem8007334C D_801CCCB8[0x20];
s32 func_80079554(u16 arg0, Obj80075280 *arg1);
s32 func_80079AB0(Actor *a, u8 *spec, SVECTOR *dir, SVECTOR *target, s32 speed, SVECTOR *out);
s32 func_8007A2D0(Obj8007618C *arg0);
s32 func_8007A1B8(BActor *a);
void func_8007C78C(Obj8007618C *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4);
EObj8008B5A0 *func_8008BC88(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, u8 *arg11);
void func_8007C810(Obj8007618C *a, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_8008BDC0();
s32 func_8007CD48();
void func_8007CFE4(s32 arg0, s32 arg1);
void func_800852F4(void);
s32 func_80089B64(EffHead *o, SVECTOR *move, SVECTOR *step, s32 w, s32 h);
s32 func_80071F58(Elem80074728 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001FDB4(s32 arg0, s32 arg1);
void func_800170B0(void);
void func_8001CEB4(void);
s32 func_80028E74(s32 arg0);
void func_80016594(void *arg0);
s32 func_80015138(s32 n);
void func_8001589C(void *arg0, s32 arg1, s32 arg2);
s32 func_80016710(void);
s32 func_8002C0F4(void);
void func_80029F64(SVECTOR *v0, VECTOR *v1, long *flag);
s32 func_800128F4(char *buf, s32 n);
void func_80028FD4(SVECTOR *v0, SVECTOR *v1);
s32 func_8002A4B4(s32 arg0, s32 arg1);
s16 func_800136E0(s16 a, s16 b, s32 step);
void func_800139F8(MATRIX *src, MATRIX *dst, s32 rot);
extern s32 D_8008FED0;
s32 func_800166FC(s32);
extern volatile u8 D_8008FED4;
void func_80052FAC(SVECTOR *cam);
extern SVECTOR D_800441D8;
extern s32 D_801D0F84;
extern s32 D_801D0F88;
void func_8008F6E4();
extern u8 D_80036FEC[];
extern s16 D_8009810C;
extern Sub801F8E70 D_801DF408;
void func_800748A4(long sxy0, long sxy1, long sxy2, long *opz);
extern u8 D_80044208;
void func_800539F4(void);
extern s32 D_8008FF00;
void func_800562FC(s32, s32, s32, s32, s32, s32, s32 *, s32 *);
extern Sub80095568 D_8009020C;
extern MRender D_8019C7C8;
void func_8005C88C(u8 *tmd);
void func_8007DE88(BActor *arg0);
void func_8007DF88(BActor *arg0);
extern Sub801EAA28 D_801D0FC0;
extern Sub800441D8 D_800441D8_s;
void func_80027AF4(s32 arg0);
extern s32 D_8008FEE8;
extern s32 D_8008FEF4;
extern Elem80051CDC D_80090144[];
void func_800583F0(s32 arg0, s32 arg1, s32 arg2);
extern Elem80051CDC D_8009016C[];
extern s32 D_801A2D1C;
s32 func_80028B64(s32 arg0);
void func_800673BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_800763C4(s32 arg0, s32 arg1);
Target *func_80076634(s32 mask);
s32 func_8005AE98(s32 arg0, s32 arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 *arg8);
void func_8007B884(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4, void (*arg5)());
extern SVECTOR D_8003EA48;
extern Elem801EAA64 D_801D1004[];
extern u16 D_80093950[];
extern Sub800A0DB0 D_800980F8;
extern u16 D_80091E66;
extern s32 D_8003EC54;
extern ModelInst D_8019CEF8[];
extern BActor D_801CEC80[];
extern Sub80045198 *D_8003EAA0;
void func_80029554(s32 *arg0);
s32 func_800162A4(s32 x, s32 y);
void func_80016A58(s32 x, s32 y, void *arg2);
extern Elem8005CB58 D_801A3D30[];
extern u8 D_8009A220[];
extern u8 D_800902F0[];
extern Elem800736AC D_801CCFB8[];
Target *func_80078A84(BActor *a, SVECTOR *pos, SVECTOR *dir, s32 arg3);
void *func_800788AC(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_80077CD8(Elem80074728 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80054994(Sub8007618C *arg0, s32 arg1, s32 arg2, s32 arg3);
void *func_80074F78(s32 *seg, Sub8004DE88 *out, s32 mask);
void func_80083528();
void func_800820CC();
void *func_8008C754(s32 arg0, void *arg1, s16 *arg2, s32 arg3, s32 arg4);
extern Grow80098C94 D_80093948[];
extern Elem80073B74 D_801CEC28[];
extern Elem80053690 D_80044428[];
void func_80052F3C(Elem80053690 *arg0);
void func_80052E44(void);
EObj8008BA68 *func_8008F574(s32 arg0);
extern EObj8008BA68 D_80091BA0;
s16 func_80022C74(s16 voice, s16 vab, s16 prog, s16 tone, s16 note, s16 fine, s16 voll, s16 volr);  /* SsUtKeyOnV */
s32 func_8005423C(Sub8007618C *arg0, Sub8004DE88 *rot, Sub8004DE88 *base, Sub8004DE88 *out, Sub8004DE88 *out2);
void func_80053EDC(Sub8007618C *arg0, s32 arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3);
void func_8007F468(BActor *a);
void func_80013CF8(SVECTOR *arg0, SVECTOR *arg1, s32 arg2);
void func_800859CC(BActor *a, s32 mode);
s32 func_800869D4(BActor *a, s32 msg, ...);
void func_80086D94(BActor *a);
s32 func_80078C20(BActor *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3);
void func_80079364(BActor *arg0, Sub8004DE88 *arg1);
extern s32 D_800913B0;
EObj8008BA68 *func_8008B854(s32 arg0, void *arg1, s32 *arg2);
void func_80085680(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4);
extern SparkKind D_80093338[];
extern CVECTOR D_80092A70[];
void func_8005BF30(s32 owner, Obj80085580 *pos, s32 r, s32 area, s32 flags, u8 *col, ...);
s32 func_80012BAC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4, s32 arg5, s32 arg6);
s32 func_80013270(s32 arg0, s32 arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3, s32 arg4, s32 arg5);
void func_80014AE8(s32 arg0, SVECTOR *arg1);
s32 func_8008F9A8(s32 arg0, SVECTOR *dir);
void func_8001583C(u8 *dst, u8 *src, s32 n);
void func_80014714(SVECTOR *arg0, s32 arg1, SVECTOR *arg2);
s32 func_8008AAE0(void *o, SVECTOR *dir, SVECTOR *a, s32 b, s32 c, SVECTOR *out);
void func_80089EF0(EObj8008C780 *o);
void func_80085390(BActor *a);
s32 func_80071EA8(s32 arg0, s32 arg1, s32 arg2, Sub8004DE88 *arg3);
void func_8008C3AC(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_80088464(s32 arg0, s32 arg1, s16 *arg2, s16 *arg3, u16 *arg4);
Obj8008B564 *func_8008BBC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
EObj8008BA68 *func_8008A8A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 D_800939A4;
void func_8008D7CC(EObj8008ECD4 *o);
extern BoltKind D_80092A80[];
void func_80014E9C(s32 x, s32 y, s32 z, SVECTOR *out);
void func_8007DDC0(BActor *arg0);
extern Obj8007A19C *D_801D0F78;
extern Target D_801C809C[];
extern s32 D_801D0F80;
Target *func_80079290(BActor *a, s32 range);
void func_8007DE24(BActor *arg0);
void func_8007F858(BActor *a);
extern s32 D_801A8040;
extern u32 *D_801A8038;
extern s32 D_801A8044;
extern u32 D_801A803C;
extern s32 D_801A8048;
void func_8008732C(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
extern u32 D_801CA4B8[3][64][16];
extern volatile BSys80043C70 D_80043C70;
extern s32 D_8003EC48[];
void func_8008A514(Obj8008B6D4 *arg0);
void func_8008A458(Obj8008DBC0 *arg0);
void func_8008EFF8(EObj800901B8 *o);
extern BActBlk D_801CEBD0;
extern Sub80045198 D_80045198;
void func_8008FC84(void);
void func_8008FDF4(void);
void func_80014B30(SVECTOR *rot, SVECTOR *out);
void func_8002C81C(void *r, s32 x, s32 y);
void *func_8002C0D4(void *dst, void *src, s32 n);
extern BRec D_801D0F90;
extern s32 D_801D0FB4;
extern s32 D_801D0FB0;
extern s32 D_801D0FB8;  /* D_801D0FB4 last frame (func_800878A8) */
extern s32 D_801D0FF8;
extern u8 D_8003EA92;
extern s32 D_801CEBC8;
s32 func_8001767C(void);
extern s32 D_80098104;
extern u8 D_8003EA29;
void func_8008FD7C(void);
extern s32 D_801A2D0C;
void func_8008FCF8(Sub800A0DB0 *s);
void func_800892C4();
extern s32 D_8008FF0C;
extern s32 D_8008FF10;
extern s32 D_801A805C;
extern s32 D_801A8088;
extern s32 D_801A8070;
extern BActor *D_801A804C;
extern s32 D_801A8060;
extern Elem800736AC **D_801A8050;
extern Elem800730DC *D_801A8054;
extern s32 D_801A8068;
extern Elem801EAA64 *D_801A8058;
extern s32 D_801A806C;
extern s32 D_801A8074;
extern s32 D_801A8064;
extern s32 D_801A8078;
extern s32 D_801A807C;
extern SVECTOR D_801A8080;
void *func_80071FF8(s32 arg0);
void func_8007D92C(BActor *a, s32 step, s32 max);
void func_800795B0(BActor *a, Obj80075280 *hit, s32 b, s32 c);
extern u16 D_8004541C;
extern u16 D_800457BC;
extern s16 D_800453E4;
extern s16 D_80045784;
extern RoomInfo *D_801A3B6C;
void func_80023AB4(s32 arg0);
void func_80023C94(void);
void func_80023A24(s32 arg0, s32 arg1);
void func_80023C34(s32 arg0);
void func_80023034(s32 arg0);
void func_8001FE04(s32 arg0, s32 arg1);
extern SprTex D_80091C84[];
void func_80065954(void *pos, SprTex *tex, s32 flip, s32 *rgb, s32 depth, s32 arg5);
void func_8001BF88(char *status);
extern void (*D_8008FED8)();
void (*func_80017DD8(void (*cb)()))();   /* CdSyncCallback: returns the old one */
s32 func_8001AE84(s32 arg0);
extern BMusicRow D_80036C74[];
s32 func_80017E00(s32 com, u8 *param, u8 *result);
s32 func_8006693C(s32 far, SVECTOR *pos, s32 w, s32 h);
s32 func_800668FC(s32 x, s32 y);
void func_8006E5B8(DivTri *t, s32 depth);
void func_800729A4(SVECTOR *box, MaskScratch *sc);
extern u32 D_801CACB8[];
extern u32 D_801CBCB8[];
extern CVECTOR D_80051E48;
void func_80013C18(SVECTOR *in, SVECTOR *out, s32 turns);
extern Obj80075280 D_800913A0;
extern Obj80075280 D_800913A8;
s32 func_800529AC(s32 id, s32 prog, SVECTOR *pos, SVECTOR *vel, s32 vol, s32 range, s32 falloff, s32 pitch, s32 doppler);
s32 func_80028C34(s32 arg0);
s16 func_80023FD0(s16 vc, s16 voll, s16 volr);
s16 func_80022344(s16 voice, s16 vabId, s16 prog, s16 old_note, s16 old_fine, s16 new_note, s16 new_fine);

MATRIX *func_80029444(MATRIX *m0, MATRIX *m1, MATRIX *m2);
void func_80029B84(MATRIX *m);
void func_8005F90C(u16 idx, s32 otOfs);
void func_800633F4(u16 tmd, SVECTOR *rot, Material *mat);
void func_800824C0(void);
void func_8007D8D0(void);
extern u8 D_8009159C[][0x14];
void func_8007FD30(void);
ModelInst *func_80059BE8(ModelInst **slot, s32 idx, s32 anim, s32 time, s32 blendStep, s32 ovl, s32 ovlTime, SVECTOR *aim);
void func_8006BED8(void);
extern u16 D_80036AF4[];
void func_8006C7F0(s32 n);
void func_8006D5F4(s32 n);
void *func_800157AC(void *base, s32 n, s32 size, void *cmp, void *key);
void func_8007E7F4();
extern ShotKind D_80093578[];
extern SprTex D_80091F18;
extern s32 D_800900A0;
extern MATRIX D_800AB220;
void func_8002C4B0(s32 arg0);
void func_8005355C(void);
s32 func_80016724(s32 arg0);
void func_8002CCE0(void *env);
void func_8002CB14(void *env);
void func_8002CAA4(u32 *ot);
s32 func_8002B600(s32 arg0);
void func_8005C694(void);
extern u8 D_80045178[];
extern s32 D_8019C7C4;
void func_8005E4E0(u16 idx, s32 otOfs, u16 mask, s32 extra);

/* A screen word's halves as struct members: GCC 2.8.1 then keeps their loads in order with a primitive's stores (a scalar load at a fixed address never aliases a struct store at a varying one). */
typedef struct SxyHalf { u16 x, y; } SxyHalf;
#define SXY_X(w) (((SxyHalf *)&(w))->x)
#define SXY_Y(w) (((SxyHalf *)&(w))->y)
extern SVECTOR D_80091354;
extern SprTex D_80091368;
extern SprTex D_8009135C;
extern u8 D_80091378[];
extern CVECTOR D_80091374;
void func_8008A584(EObj8008B744 *arg0);
extern Elem80085580 D_80093588[];
void func_800293C4(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, u8 *arg4);
extern WeaponRow D_8009150C[];

extern u8 *D_800912F0[][6];

void func_8002D384(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);

extern s32 D_8019C7C0;
void func_80029E2C(VECTOR *v0, VECTOR *v1);
void func_80061B98(Area *a, s32 flag, DrawPart **pA, DrawPart **pB, SVECTOR *cam);
#define VSCRATCH ((VECTOR *)0x1F800000)

extern s8 D_800900DC[];

extern s32 D_8004411C;
extern char D_8008FEDC[];

/* An area table entry seen as its lighting byte (flags' low byte, the Material index). */
typedef struct AreaB {
    u8 _pad0[0x30];
    u8 mat;            /* 0x30 */
    u8 _pad31[0xF];
} AreaB;

extern SprFrame *D_800902E0[];
void func_80029CE4(s32 r, s32 g, s32 b);
void func_80028CD4(s32 a, s32 b, s32 h);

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

extern Elem80086854 D_800932FC[];

extern u8 D_8009B220[];  /* the model instances' heap (AC1 D_800A1228) */
extern u32 D_801C0090[];
extern BObjList D_801CE9B8;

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
extern HomingKind D_80093370[];
void func_8008A774(EffHead8008B934 *o, s32 arg1, s32 arg2, s32 arg3);
void func_800888BC(EObj80089A7C *o);

EObj8008C478 *func_8008B2B8(s32 arg0, Vec3s *pos, s32 arg2, SVECTOR *arg3, SVECTOR *dir, s32 kind, s32 arg7, void *target);
extern u8 D_800913CC[];
void func_8008CB90(EObj8008C948 *o);
extern PieceKind8008CBCC D_80092B6C[];
EObj8008C948 *func_8008CE14(s32 arg0, Sub8004DE88 *at, s32 arg2, Vec3s *pos, s32 kind, s32 arg5, SVECTOR *rot);
void func_8008DD60(EObj8008DB18 *o);
extern VolleyKind8008DEC0 D_80092BDC[];
EObj8008DB18 *func_8008E108(s32 arg0, Sub8004DE88 *arg1, SVECTOR *dir, Vec3s *pos, s32 range, s32 kind);
extern s16 D_80092E5C[][2];
extern MissileKind8008E1B0 D_80092E7C[];
void func_8008E3D8(u8 *arg0);
EObj8008E1B0 *func_8008E8AC(s32 arg0, Sub8004DE88 *arg1, SVECTOR *dir, Vec3s *pos, s32 range, s32 kind, s32 arg6, SVECTOR *arg7, s32 arg8);
void func_8008EB44(EObj8008E8FC *o);
extern MissileKind8008E1B0 D_800930BC[];
s32 func_80088E40();
EObj8008E8FC *func_8008EDF4(s32 arg0, Sub8004DE88 *arg1, SVECTOR *dir, Vec3s *pos, s32 kind, s32 arg5, SVECTOR *arg6);
void func_8007A828(BActor *o, s32 arg1, s32 arg2);
void func_800174E4(s32 arg0, s32 arg1, s32 arg2);
void func_80029D24(s32 x, s32 y);
void func_80029D44(s32 h);
void func_80011F94(BDrawEnv *env, s32 x, s32 y, s32 w, s32 h);
void func_80011FF0(BDispEnv *env, s16 x, s16 y, s16 w, s16 h);
void func_8005C6B8(void);
void func_80029D04(s32 r, s32 g, s32 b);
extern s32 D_800900C4[];
extern s32 D_800900C0[];
extern s32 D_801D0FF4;
extern s32 D_800900CC[];
extern MATRIX D_80036AC4;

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
extern Row8008E794 D_80092B40[];

extern s8 D_8009013C[];  /* the player labels' line: (dx, dy, length step) per player */

/* func_80057534's HUD sprites: (position, sprite) pairs and their colours */
extern Vec2s D_80090038;
extern SprTex D_8009002C;
extern Vec2s D_8009003C;
extern SprTex D_80090040;
extern Vec2s D_8009004C;
extern SprTex D_80090050;
extern Vec2s D_80090068;
extern SprTex D_8009005C;
extern Vec2s D_80090078;
extern SprTex D_8009006C;
extern Vec2s D_80090088;
extern SprTex D_8009007C;
extern Vec2s D_80090098;
extern SprTex D_8009008C;
extern s32 D_800900B0;
extern s32 D_800900B4;

/* A map object as func_80087684 reads it (Elem800736AC, 0x34 bytes): its position, kind record and area. */
typedef struct MapObjPos {
    s16 x;
    s16 y;
    s16 z;
    s16 rec;           /* 0x06: its record in D_801CCCB8[] (-1: none) */
    u8 _pad8[0x6];
    u16 area;          /* 0x0E */
    u8 _pad10[0x24];
} MapObjPos;

extern u8 D_801467C0[];  /* the draw buffers' packet areas */
extern u32 D_8018C7C0[];  /* the ordering tables */
extern u32 D_801947C0[];
void func_800164CC(void *p, s32 n);

/* The stun's hit as func_8007D830 hands it to an actor's unk64 callback (Obj80075280 and two bytes). */
typedef struct Hit8007E6A8 {
    u8 flags;
    u16 val;
    u8 unk4;
    u8 unk5;
} Hit8007E6A8;
extern SVECTOR D_8009810E;
extern CVECTOR D_800913B8;
EObj8008D0C4 *func_8008BF04(s32 arg0, s32 arg1, s32 arg2, s32 angle, s32 rate, SVECTOR *vel, SVECTOR *acc, CVECTOR *col, CVECTOR *dcol);
extern SVECTOR D_800913BC;
extern CVECTOR D_800913C4;
extern CVECTOR D_800913C8;

extern Vec2s D_80091398[2];  /* func_80066FD0's replay marks: positions */
extern SprTex D_80091380[2];  /* and sprites */
void func_80056694(void);
void func_80057AE4(Sub80045198 *p, s32 k, char *str, s32 n);

extern void (*D_80098118[])();  /* the battle's handlers (D_800980F8.unk4) */
extern u8 D_8003EA94;
extern u8 D_8003EA91;
extern u8 D_800AB7C0[];  /* the load buffer */
extern u16 D_80044598[];
extern s32 *D_801DF428;
void func_80011F28(void *p);
void func_8001586C(void *dst, void *src, s32 n);
void func_80058CF4(u16 idx, s32 *arg1);
void func_8005CD44(u16 i, u8 *tmd);
void func_800766F4(u8 *data, u32 size);
void func_80077C4C(s32 *arg0);
void func_80077ADC(u16 *arg0);
void func_8005BEB0(u8 *src);
void func_8007814C(u16 *src);
void func_800830B8(BActor *a);

/* The status display's sprites (func_80056694): each a texture and its screen position after it. */
extern SprTex D_8008FF1C[];  /* the radar's frames, by the player block's unk275[2] & 0xF */
extern SprTex D_8008FF4C;    /* the radar without a range */
extern SprTex D_8008FF58;    /* the energy bar's frame */
extern Vec2s D_8008FF64;
extern CVECTOR D_8008FF68;   /* the energy bar's colour */
extern SprTex D_8008FF6C;    /* "1P" */
extern Vec2s D_8008FF78;
extern SprTex D_8008FF7C;    /* "2P" */
extern Vec2s D_8008FF88;
extern SprTex D_8008FF8C;    /* the other player's hit */
extern Vec2s D_8008FF98;
extern SprTex D_8008FF9C;    /* a hit */
extern Vec2s D_8008FFA8;
extern SprTex D_8008FFAC;    /* the area warning */
extern Vec2s D_8008FFB8;
extern SprTex D_8008FFBC;    /* low hit points */
extern Vec2s D_8008FFC8;
extern SprTex D_8008FFCC;    /* overheating */
extern Vec2s D_8008FFD8;
extern SprTex D_8008FFDC;    /* the actor's unk3A warning */
extern Vec2s D_8008FFE8;
extern Vec2s D_8008FFEC;     /* the radar's position */
extern s32 D_8008FFF0;
extern s32 D_8008FFF4;       /* the other actor's marks on the radar */
extern s32 D_8008FFF8;
extern s32 D_8008FFFC;
extern s32 D_80090000[];     /* the range box's colour */
extern s32 D_80090004;       /* the two boxes' colours, with a range */
extern s32 D_80090008;
extern s32 D_8009000C;       /* and without */
extern s32 D_80090010;
extern CVECTOR D_80090014;   /* the compass's backing */
extern SprTex D_80090018;    /* the compass strip (u and w set each frame) */
extern Vec2s D_80090024;
extern Vec2s D_80090028;     /* the strip's wrapped part */
extern s16 D_8009A118;       /* the compass's heading, eased toward the actor's */
void func_800637A8(s32 x0, s32 y0, s32 x1, s32 y1, CVECTOR *col, s32 z, s32 abr);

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
extern u8 D_80091340[];
void func_80066104(void);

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

void func_80082548();  /* (MActor *a): its callers pass the actor unprototyped */

extern SVECTOR D_80091B6C;  /* the burst's particles' velocity (func_80082548) */
extern CVECTOR D_80091B74;  /* and their colour and its step */
extern CVECTOR D_80091B78;
extern BurstSpec D_80091B48;  /* the player's burst (func_800797FC) */
void func_8008FB00(SVECTOR *pos, SVECTOR *rot);

s32 func_80084E0C(MActor *a, s32 msg, ...);  /* the 0xB0 stance's move picker (unk5C) */


/* The match loop (func_80051FA4): the players' blocks saved before the match and put back after it. */
typedef struct BPlayerSave {
    s32 w[0xE8];
} BPlayerSave;

extern BPlayerSave D_800939A8;
extern BPlayerSave D_80093D48;
extern u8 D_800940E8[];   /* the match's heap (0x4000) */
extern u8 D_801CECC9;
extern u8 D_80045932;
void func_80067724(CamPose *cam);
void func_8007D3C4(BRec *r);
void func_8007D65C(void);
void func_8005C74C(void);
void func_800781A4(void);
void func_80055828(void);
void func_80088418(void);
void func_8008F8A8(void);
void func_800872E4(void);
void func_80052788(void);
void func_8008FE58(void);
void func_800779F8(void);
void func_80077FAC(void);
void func_8007D898(void);
void func_8008C90C(void);
void func_800878A8(SVECTOR *out);
void func_80053B6C(s32 arg0);


/* The shoulder cannon (func_800817C4; fdat209 func_80081B18). */
extern CannonRow D_8009156C[];  /* the shoulder cannons' rows */
extern CVECTOR D_80091B3C;      /* row 0's shot colour and its two words */
extern s32 D_80091B40;
extern s32 D_80091B44;

/* The gun's tick (func_80080AA0; fdat209 func_80080DF4). */
extern GunKind D_800913F4[];  /* the guns' kinds */

#endif /* FDAT211_H */
