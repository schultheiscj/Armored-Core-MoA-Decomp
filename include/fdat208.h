#ifndef FDAT208_H
#define FDAT208_H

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

/* libgpu's DRAWENV and DISPENV (include/main.h's DRAWENV/DISPENV) as a draw buffer holds them at +8 and +0x64
   (fdat207 func_8005D3F4). */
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
    s32 unk6544;           /* 0x6544: cleared as the round starts (func_80090E80) */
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
    u8 kind;           /* 0-6 (func_8007B598 .. func_8007B6FC) */
    u8 _pad1[0x3];
    void *link;
    SVECTOR pos;
} BGoal;

typedef struct BActor {
    void *rec;         /* 0x00 */
    void *def;         /* 0x04 */
    Sub8004DE88 unk8;  /* 0x08: the position (unk6: its area?) */
    Sub8004DE88 unk10; /* 0x10: the angles */
    s16 unk18;         /* 0x18 */
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;         /* the def's unk4 (AC1 unk18.pad) */
    SVECTOR prev;      /* 0x20: unk8 before this frame's update */
    u16 width;         /* 0x28 */
    u16 height;        /* 0x2A: its centre is at unk8.unk2 - height / 2 */
    s16 unk2C;         /* 0x2C: the nearest target's d.vy, 0x7FFF none (func_8007E238) */
    s16 unk2E;         /* 0x2E: the same for side 1 */
    s16 unk30;         /* 0x30: the nearest target's area (-1: none) */
    u16 unk32;         /* 0x32: bit 2 = skipped by func_8007A310 */
    u8 _pad34[0x2];
    u16 unk36;         /* 0x36: bit 4 cleared when timer runs out; bits 0-2 its side */
    u16 unk38;         /* 0x38: hidden-by mask (func_80079828) */
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    u8 _pad40[0x2];
    u8 unk42;
    u8 side;           /* 0x43: AC1 0x3A */
    u8 _pad44;
    u8 unk45;          /* 0x45: AC1 unk3C: the motion it was set with (func_8008053C) */
    u8 unk46;          /* AC1 unk3D: the motion mode */
    u8 unk47;
    u8 unk48;
    u8 unk49;          /* 0x49: AC1 unk40, counts down once it is destroyed (func_8007B0D8) */
    u8 mode;           /* 0x4A: AC1 0x41 */
    u8 _pad4B[0x5];
    void *link;        /* 0x50: AC1 0x48 */
    s32 unk54;         /* AC1 unk4C */
    void (*unk58)(struct BActor *, u8); /* 0x58: AC1 unk50, called with mode when a motion ends */
    void (*unk5C)(struct BActor *, s32, s32); /* 0x5C: AC1 unk54 */
    void (*unk60)();
    void (*unk64)();
    void *model;       /* 0x68: AC1 0x60 */
    Sub8007618C unk6C; /* AC1 unk64: the motion */
    u8 _padBC[0x18];
    s16 unkD4;         /* 0xD4: AC1 unkCC, eased to 0 (func_8007B730) */
    s16 unkD6;
    s16 unkD8;
    s16 timer;         /* 0xDA: AC1 0xD2 */
    u8 _padDC[0x8];
    BGoal aim;         /* 0xE4: AC1 0xDC */
    BGoal goal;        /* 0xF4: AC1 0xEC */
    Half5 unk104;      /* from its spawn record (AC1 unkFC) */
    u8 _pad10E[0x2];
    s16 unk110;        /* 0x110: AC1 unk108 */
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s32 unk118;        /* AC1 unk110 */
    u8 _pad11C[0x34];
    u16 unk150;        /* 0x150: AC1 unk148 */
    u8 unk152;         /* 0x152: AC1 unk14A (func_8007FFF4) */
    u8 unk153;
    u8 unk154;
    u8 _pad155;
    u8 unk156;         /* 0x156-0x158: a gun's muzzle flash colour (func_80081B74; AC1 flash) */
    u8 unk157;
    u8 unk158;
    u8 _pad159[0xB];
    s32 unk164;        /* 0x164: AC1 unk15C, a bit set */
    u16 hp;            /* 0x168: AC1 0x160 */
    u16 unk16A;
    u16 unk16C;
    u8 unk16E;
    u8 _pad16F[0x9];
} BActor;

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
    s16 unk1C[0x8];    /* 0x1C: the camera's eye (0-2) and the point looked at (4-6) last frame (func_80088988) */
    SVECTOR unk2C;
    s32 unk34;
    MapObj *unk38;     /* 0x38: the map object it is on (func_80088764) */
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
    s32 *alloc;        /* 0x10000 */
    s32 count;         /* 0x10004 */
    s32 nwords;        /* 0x10008: the words of an area bitset (func_80073A68) */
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
    u16 unk14;         /* 0x14: the round's time (the longer build's unk250 x 22; func_80055ED0) */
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
    u8 unk0;           /* 0x00, 0x04: the frames (- 1) its shots leave on (func_8007EBD0) */
    u8 unk1;           /* 0x01: its landing sound (func_80087E74) */
    u8 _pad2[0x2];
    u8 unk4;
    u8 _pad5[0xC];
    u8 unk11;          /* 0x11: its turning sound */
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
    s16 unk1C[0x8];    /* 0x1C, 0x24: the camera and its target, as last set */
    SVECTOR unk2C;
    s32 unk34;         /* 0x34: counts its frames */
} BTargetBlk;

/* The pad and player block at 0x80045198 in the exe (fdat208's D_8003EAA0 points at it). AC1's
   Player80039D18 with 8 bytes fewer before 0x20C and 2 fewer from 0x26E. */
typedef struct Sub80045198 {
    u16 unk0;          /* the pad: held */
    u16 unk2;          /* held last frame */
    u16 unk4;          /* held, cleared while D_80097EAC bit 10 is set */
    u16 unk6;          /* unk4 last frame */
    u16 unk8;          /* 0x08: flags (bits 4-5 set by func_8007E47C) */
    s16 unkA;          /* 0x0A: the boost's countdown (func_80085EEC); cleared when no move is held (func_80088364; AC1 unk12) */
    u8 _padC[0x4];
    u8 unk10;          /* 0x10: its row of rows[] (AC1 unk18) */
    u8 unk11;
    u8 unk12;          /* 0x12: the motion its boost runs (func_800831A8; AC1 unk1A) */
    u8 _pad13[0x3];
    u16 unk16;         /* 0x16: what func_80081ADC charges from (AC1 unk1E) */
    u16 unk18;         /* 0x18: bit 0: held over from the fire button; bit 0 locks the charge (AC1 unk20) */
    u16 unk1A;
    void *unk1C;       /* 0x1C: AC1 unk24, a shot it tracks */
    SVECTOR aim;       /* 0x20: AC1 0x28 */
    SVECTOR aimAt;     /* 0x28: the point the aim marker is drawn at (func_800580EC; AC1 0x30) */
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
    SVECTOR unk21E[4]; /* 0x21E: two boxes as corner pairs, drawn on the radar (AC1 unk226) */
    u8 _pad23E[0x6];
    s16 unk244;        /* 0x244: the energy warning's countdown (AC1 unk246) */
    s16 unk246;        /* 0x246: the energy bar's length last frame (AC1 unk248) */
    s16 unk248;        /* 0x248: the area warning's countdown (AC1 unk24A) */
    s16 unk24A;        /* 0x24A: and the count it blinks below (AC1 unk24C) */
    s16 unk24C;        /* 0x24C: set to 0x28 when the other player's shot hits it (func_80089554) */
    s16 unk24E;        /* 0x24E: set to 0x28 when its actor is hit (func_800831A8; AC1 unk250) */
    u32 unk250;        /* 0x250: a word; its byte 0x253 is the weight class (4 and up, 6 and up: AC1 unk257) */
    u8 _pad254;
    u8 unk255;         /* 0x255: its arena (func_80055ED0) */
    u8 unk256;         /* 0x256-0x25E: the build's bytes its stats are scaled from (func_8008342C; AC1 0x259-0x261) */
    u8 unk257;
    u8 unk258;
    u8 unk259;
    u8 unk25A;
    u8 unk25B;
    u8 unk25C;
    u8 unk25D;
    u8 unk25E;         /* 0x25E: AC1 unk261, the turn rate's damping (func_8007ED40) */
    u8 unk25F;         /* 0x25F: the interceptor's chance in 128 (func_80084094; AC1 unk262) */
    u8 unk260;         /* 0x260: and its cone, x 4 (AC1 unk263) */
    u8 _pad261;
    u16 unk262;        /* 0x262: AC1 unk264 */
    u16 unk264;
    u16 unk266;
    u16 unk268;        /* 0x268: AC1 unk26A */
    u16 unk26A;
    u16 unk26C;        /* 0x26C: the blade's charge cost (AC1 unk26E) */
    u16 unk26E;        /* 0x26E: AC1 unk270 */
    u16 unk270;        /* 0x270: its hit points (AC1 unk272) */
    u8 unk272;         /* 0x272: func_80079D94's scale (/ 64) for kind 1 (AC1 unk274) */
    u8 unk273;         /* 0x273: and for kind 2 */
    u8 unk274;         /* 0x274: AC1 unk276 */
    u8 unk275[3];      /* 0x275: [2]: the radar's sprite and flags (AC1 unk277) */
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
    u16 unk28E;        /* 0x28E-0x2A4: pad masks (func_80088364; AC1 unk290 on) */
    u16 unk290;
    u16 unk292;
    u16 unk294;
    u16 unk296;        /* 0x296: the weapon change mask (AC1 unk298) */
    u16 unk298;        /* 0x298: the boost mask (AC1 unk29A) */
    u16 unk29A;        /* the missile fire mask */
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
    u8 unk394;         /* 0x394: the rounds it won, a bit each (func_80051FDC) */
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
    u8 unk3B0;         /* player 2's unk10 (its current row) */
    u8 _pad3B1[0x5];
    u16 unk3B6;
    u8 _pad3B8[0x238];
    u32 unk5F0;        /* player 2's unk250 */
    u8 _pad5F4;
    u8 unk5F5;         /* player 2's unk255 */
    u8 _pad5F6[0xC];
    u16 unk602;
    u8 _pad604[0x14];
    u8 unk618;
    u8 _pad619[0x3F];
    u16 unk658;
    u8 _pad65A[0x1D];
    u8 unk677;         /* player 2's unk2D7 (its row count) */
    BPlayerRow rows2[1]; /* player 2's rows */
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
    s16 life;          /* 0x16 */
    void (*tick)();    /* 0x18 */
    Vec3s pos;         /* 0x1C */
    u8 every;          /* 0x22 */
    u8 kind;           /* 0x23 */
    u8 last;           /* 0x24: the count of the last firing */
    u8 count;          /* 0x25 */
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
    u8 kind;           /* 0x10 */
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
    u8 kind;           /* 0x10 */
    u8 _pad11[0x7];
    void (*tick)();    /* 0x18 */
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

typedef struct Spark8008B408 {
    EffHead8008B934 h; /* h.area is drawn with */
    u8 kind;           /* 0x1C: its row of the kinds table (D_80098684) */
    u8 step;           /* 0x1D: added to frame and unkBC each tick */
    u8 frame;          /* 0x1E */
    u8 col;            /* 0x1F: its colour (D_80097DBC[]); 7 = not drawn */
    u8 delay;          /* 0x20: ticks before it starts */
    u8 unk21[0x9B];
    s16 unkBC;         /* 0xBC: its size */
    s16 unkBE;         /* 0xBE: scales the kind's sizes, 6.10 */
    s16 unkC0;
} Spark8008B408;

typedef struct EObj8008BB08 {
    u8 unk0[0x10];
    u8 kind;           /* 0x10 */
    u8 _pad11[0x7];
    void (*tick)();    /* 0x18 */
    u8 _pad1C[0xA0];
    CVECTOR col;       /* 0xBC */
    s16 unkC0;
    s16 unkC2;
    s16 unkC4;
} EObj8008BB08;

typedef struct EObj8008BBC8 {
    u8 unk0[0x10];
    u8 kind;           /* 0x10 */
    u8 _pad11[0x7];
    void (*tick)();    /* 0x18 */
    u8 _pad1C[0xA0];
    SVECTOR unkBC;
    Vec2s unkC4;
    s16 unkC8;
    s16 unkCA;
} EObj8008BBC8;

typedef struct EObj8008C780 {
    EffHead8008B934 h; /* 0x00 */
    Vec3s pos;         /* 0x1C */
    SVECTOR dir;       /* 0x22: its pad is cleared before the copy */
    SVECTOR unk2A;     /* 0x2A: func_8008BCA0's */
    u8 unk32[0x2];
    s32 unk34;         /* 0x34 */
    s32 unk38;         /* 0x38 */
    s32 unk3C;         /* 0x3C: func_8008BCA0's result */
    u8 unk40[0x80];
    u16 unkC0;         /* 0xC0 */
    s16 unkC2;         /* 0xC2: whether its kind is not 0x37 */
    u8 unkC4[0x6];
    u16 blink;         /* 0xCA */
} EObj8008C780;

typedef struct TrailSeg8008C8C4 {
    EffHead8008B934 h; /* 0x00 */
    CVECTOR col;       /* 0x1C */
    SVECTOR vel;       /* 0x20 */
    SVECTOR unk28;     /* 0x28 */
    u8 unk30[0x8C];
    SVECTOR unkBC;     /* 0xBC */
    CVECTOR col2;      /* 0xC4 */
    s16 unkC8;
    s16 unkCA;
} TrailSeg8008C8C4;

typedef struct EObj8008D0C4 {
    EffHead8008B934 h; /* 0x00 */
    SVECTOR vel;       /* 0x1C: vel.pad is its turn rate */
    SVECTOR acc;       /* 0x24 */
    CVECTOR dcol;      /* 0x2C: added to col each tick */
    u8 unk30[0x8C];
    CVECTOR col;       /* 0xBC */
    s16 unkC0;
    s16 angle;         /* 0xC2 */
    s16 unkC4;
} EObj8008D0C4;

typedef struct EObj8008D200 {
    EffHead8008B934 h; /* 0x00 */
    SVECTOR vel;       /* 0x1C */
    SVECTOR spin;      /* 0x24 */
    u8 unk2C[0x90];
    Blk14 unkBC;       /* 0xBC */
    SVECTOR rot;       /* 0xCA */
    s16 unkD2;         /* 0xD2 */
} EObj8008D200;

typedef struct EObj80089A7C {
    EffHead8008B934 h; /* 0x00 */
    Vec3s pos;         /* 0x1C */
    s16 unk22;         /* 0x22 */
    SVECTOR vel;       /* 0x24: vel.pad is its phase */
    Vec3s unk2C;       /* 0x2C */
    s16 unk32;         /* 0x32 */
    s32 unk34;         /* 0x34 */
    s32 unk38;         /* 0x38 */
    s32 unk3C;         /* 0x3C */
    u8 unk40[0x7C];
    SVECTOR unkBC;     /* 0xBC */
    CVECTOR col;       /* 0xC4 */
    s16 unkC8;
    s16 unkCA;
} EObj80089A7C;

typedef struct EObj80089D9C {
    EffHead8008B934 h; /* 0x00 */
    Vec3s pos;         /* 0x1C */
    s16 unk22;         /* 0x22 */
    SVECTOR vel;       /* 0x24: its jittered direction times its speed (>> 12) */
    Vec3s unk2C;       /* 0x2C: func_8008BCA0's */
    s16 unk32;         /* 0x32 */
    s32 unk34;         /* 0x34 */
    s32 unk38;         /* 0x38 */
    s32 unk3C;         /* 0x3C: func_8008BCA0's result */
    u8 unk40[0x7C];
    u16 unkBC;         /* 0xBC: the trail's (func_8008CD84) */
    s16 unkBE;         /* 0xBE */
    s16 unkC0;         /* 0xC0: 100 */
} EObj80089D9C;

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

typedef struct EObj8008ECD4 {
    EffHead8008B934 h; /* 0x00 */
    Vec3s pos;         /* 0x1C */
    SVECTOR vel;       /* 0x22: its jittered direction times its kind's speed (>> 12); vel.pad: 2 */
    SVECTOR unk2A;     /* 0x2A: func_8008BCA0's */
    u8 unk32[0x2];
    s32 unk34;         /* 0x34: its kind's unk10 */
    s32 unk38;         /* 0x38: its kind's unk14 */
    s32 unk3C;         /* 0x3C: func_8008BCA0's result */
    u8 unk40[0x7C];
    SVECTOR unkBC;     /* 0xBC: the point it was fired at */
    CVECTOR col;       /* 0xC4: its kind's */
    u16 unkC8;         /* 0xC8: its kind's unk6 */
    u16 unkCA;         /* 0xCA: its kind's unk4 */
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
    Vec3s unk28;       /* 0x28: passed to func_80090294 */
    s16 unk2E;         /* 0x2E: frames left */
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
    u8 _pad0[0x39C];
    s32 unk39C;        /* 0x39C: the link cable's read handle (func_8002B4F4) */
    s32 unk3A0;        /* 0x3A0: and its write handle (func_8002B504) */
    union {
        volatile u8 b[12];
        volatile u16 h[6];
        volatile s32 w[3];
    } rx;              /* 0x3A4: the packet read: 'R', the side ('M'/'S'), a word at 4, 'C' at 7 or 9 */
    union {
        volatile u8 b[12];
        volatile u16 h[6];
        volatile s32 w[3];
    } tx;              /* 0x3B0: the packet written */
} BSys80043C70;

/* The block around the two actors of fdat208-211 (fdat208: D_801CF8F8_s, c_syms). */
typedef struct BActBlk {
    ActorDef defs[4];  /* the actor kinds (func_800780DC loads their clips) */
    BActor actors[2];
    u8 _pad3A0[0x2000];
    void *unk23A0;
    BActor *unk23A4;   /* the actor being ticked (func_8007D830) */
    u8 *unk23A8;       /* the effects' texture heap (AC1 D_801ADA30); its slot during the tick */
    s32 unk23AC;       /* the frame count (AC1 D_801ADA34) */
    s32 unk23B0;
    s32 unk23B4;       /* 1: a move that hits stops dead (func_80078C4C) */
    s32 unk23B8;       /* nonzero: note a target of kind 2-3 the move hits in unk23BC */
    Target *unk23BC;
} BActBlk;

typedef struct EObj800901B8 {
    EffHead8008B934 h;
    u8 _pad1C[0x2];
    s16 unk1E;         /* 0x1E: added to unkC0 a tick */
    s16 unk20;         /* 0x20: added to unkC2 */
    s16 unk22;         /* 0x22: taken off each colour byte */
    u8 _pad24[0x4];
    SVECTOR unk28;     /* 0x28: the step; pad counts the ticks down */
    u8 _pad30[0x8C];
    CVECTOR col;       /* 0xBC */
    s16 unkC0;
    s16 unkC2;
    s16 unkC4;
} EObj800901B8;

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

typedef struct BRec {
    u8 *base;
    u8 *cur;
    s32 count;           
    s32 val;             
} BRec;

typedef struct BSndSlot {
    u16 unk0;          /* 0x00: 0 = not held */
    s8 voice;          /* 0x02: -1 = free */
    u8 sub;            /* 0x03: ranks voices of equal priority */
    u8 unk4[0x2];
    s16 id;            /* 0x06: the sound it plays */
    s16 prio;          /* 0x08 */
    u8 _padA[0x2];
    s32 unkC;          /* 0x0C: the time-out clock (func_80052FBC) */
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

/* An area table entry seen as its lighting byte (flags' low byte, the Material index). */
typedef struct AreaB {
    u8 _pad0[0x30];
    u8 mat;            /* 0x30 */
    u8 _pad31[0xF];
} AreaB;

/* A screen word's halves as struct members: GCC 2.8.1 then keeps their loads in order with a primitive's
   stores (a scalar load at a fixed address never aliases a struct store at a varying one). */
typedef struct SxyHalf { u16 x, y; } SxyHalf;
#define SXY_X(w) (((SxyHalf *)&(w))->x)
#define SXY_Y(w) (((SxyHalf *)&(w))->y)

/* The map objects in use (the map block's list and count) as one block (battleB's, fdat209 D_801D48F8). */
typedef struct BObjList {
    Elem800736AC *obj[0x80];
    s16 count;          /* 0x200 */
} BObjList;

/* A volley shot (func_8008F2C8, ticked by func_8008EF20 in fdat207): AC1's EObj80088664 + 4 after the head, the
   range it was fired with inserted before vel. Its kind's row is AC1's VolleyKind as is. */
typedef struct EObj8008EF20 {
    EffHead8008B934 h; /* 0x00 */
    Vec3s pos;         /* 0x1C */
    s16 kind;          /* 0x22: its row of the kinds */
    s16 range;         /* 0x24 */
    SVECTOR vel;       /* 0x26: its jittered direction times its kind's speed (>> 12); vel.pad: its life */
    Vec3s unk2E;       /* 0x2E: func_8008BCA0's (AC1 unk28) */
    s16 unk34;         /* 0x34: AC1 unk2E */
    u8 _pad36[0x2];
    s32 unk38;         /* 0x38: its kind's unk20 */
    s32 unk3C;         /* 0x3C: its kind's unk24 */
    s32 unk40;         /* 0x40: func_8008BCA0's result */
    u8 unk44[0x78];
    u16 unkBC;         /* 0xBC: its kind's unk6 */
    u16 unkBE;         /* 0xBE: its kind's unk4 */
    s16 unkC0;         /* 0xC0: 100 */
} EObj8008EF20;

/* A falling piece (func_8008DFD4, ticked by func_8008DD50 in fdat207): AC1's EObj80087BC8 + 4 after the head,
   with its kind (0x40) and its kind's colour (0xBC) added. */
typedef struct EObj8008DD50 {
    EffHead8008B934 h; /* 0x00: h.unk8 is its owner */
    Vec3s pos;         /* 0x1C: func_80089654's (AC1 unk18) */
    s16 vel[3];        /* 0x22 */
    u8 unk28[0x2];
    SVECTOR hit;       /* 0x2A: where it hit; hit.pad (0x30): 2 on a solid object, else 1 */
    u8 unk32[0x2];
    s32 spark;         /* 0x34: its spark spec (func_8008CA14) */
    u32 settle;        /* 0x38: func_8008D56C's arguments: bits 0-9, 10-17 and 18-22 */
    u8 unk3C[0x4];
    u16 kind;          /* 0x40: its row of D_80097EB8 */
    u8 unk42[0x7A];
    CVECTOR col;       /* 0xBC: its kind's col */
    u16 unkC0;         /* 0xC0: 0x11A */
    u16 unkC2;         /* 0xC2: 0x38 */
    s16 unkC4;         /* 0xC4: 100 */
} EObj8008DD50;

/* A falling piece's kind (28 bytes): AC1's PieceKind with col at 0xE (col.cd: the blast it sets off on a soft
   hit; 0xFF none). */
typedef struct PieceKind8008DFD4 {
    s16 speed;         /* 0x00 */
    u8 unk2[0x2];
    u16 life;          /* 0x04 */
    u8 snd;            /* 0x06 */
    u8 unk7;
    s16 count;         /* 0x08: pieces at once */
    s16 spread;        /* 0x0A: the jitter mask of each piece's heading */
    u16 turn;          /* 0x0C: added to the heading */
    CVECTOR col;       /* 0x0E */
    u8 unk12[0x2];
    s32 spark;         /* 0x14 */
    u32 settle;        /* 0x18 */
} PieceKind8008DFD4;

/* A missile (func_8008FA6C, ticked by func_8008F5B8 in fdat207): AC1's EObj80088C80 + 4 after the head, a pad
   inserted before vel as in the volley shot. Its kind's row is AC1's MissileKind as is. */
typedef struct EObj8008F5B8 {
    EffHead8008B934 h; /* 0x00 */
    Vec3s pos;         /* 0x1C */
    s16 kind;          /* 0x22: its row of the kinds */
    u8 _pad24[0x2];
    SVECTOR vel;       /* 0x26: its direction times its kind's speed (>> 12); vel.pad: its life */
    Vec3s unk2E;       /* 0x2E: func_8008BCA0's (AC1 unk28) */
    s16 unk34;         /* 0x34: AC1 unk2E */
    u8 _pad36[0x2];
    s32 unk38;         /* 0x38: its kind's unk1C */
    s32 unk3C;         /* 0x3C: its kind's unk20 */
    s32 unk40;         /* 0x40: func_8008BCA0's result */
    u8 unk44[0x86];
    u16 blink;         /* 0xCA */
    u8 unkCC[0x4];
    CVECTOR col;       /* 0xD0: kinds 6 and 7 fade it each tick (AC1) */
} EObj8008F5B8;

/* A falling missile (func_8008FFB4, ticked by func_8008FD04 in fdat207): the missile's kinds on AC1's
   EObj80088C80 + 4 after the head (no range field: vel at 0x24). */
typedef struct EObj8008FD04 {
    EffHead8008B934 h; /* 0x00 */
    Vec3s pos;         /* 0x1C */
    s16 kind;          /* 0x22: its row of D_80098408 */
    SVECTOR vel;       /* 0x24: vel.vy gains 0x28 a tick; vel.pad: its life (0x7FFF / speed) */
    Vec3s unk2C;       /* 0x2C */
    s16 unk32;
    s32 unk34;         /* 0x34: its kind's unk1C */
    s32 unk38;         /* 0x38: its kind's unk20 */
    s32 unk3C;         /* 0x3C: func_8008BCA0's result */
    u8 unk40[0x7C];
    SVECTOR rot;       /* 0xBC: its heading, from vel (func_80014E9C) */
    u8 unkC4[0x6];
    u16 blink;         /* 0xCA */
} EObj8008FD04;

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

/* A map object as func_80088764 reads it (Elem800736AC, 0x34 bytes): its position, kind record and area. */
typedef struct MapObjPos {
    s16 x;
    s16 y;
    s16 z;
    s16 rec;           /* 0x06: its record in the kinds' table (-1: none) */
    u8 _pad8[0x6];
    u16 area;          /* 0x0E */
    u8 _pad10[0x24];
} MapObjPos;

/* @data */
extern SVECTOR D_8009241C;  /* the sky (func_800643B8): the horizon probe, two cloud strips, colour, rows */
extern SprTex D_80092424;
extern SprTex D_80092430;
extern CVECTOR D_8009243C;
extern u8 D_80092440[];
extern u8 D_80092494[];  /* the round counter's mode by the state byte (func_8007E160) */
extern SprFrame *D_800913A8[];  /* the sprites' frame tables by type (func_8006732C) */
extern s32 D_8004411C;
extern char D_80090F98[];  /* the player model's file name (func_80055824) */
extern BActBlk D_801CF8F8_s;  /* the block around the actors (c_syms) */
extern Sub80045198 D_80045198;  /* the exe's player block (D_8003EAA0 points into it) */
extern BMapBlk D_801CD9E0_s;  /* the map block (c_syms) */
extern CVECTOR D_8009AF08[];
extern CVECTOR D_8009AEC8[];
extern CVECTOR D_8009AE88[];
extern SVECTOR D_80092C48;  /* func_80087E74's four probe points */
extern SVECTOR D_80092C50;
extern SVECTOR D_80092C58;
extern SVECTOR D_80092C60;
extern Sub80045198 *D_8003EAA4;
extern Sub80045198 *D_8003EAA8;  /* player 2's block */
extern WeaponRow D_800925D4[];
extern u8 D_801CFA00[];
extern Sub80078CFC *D_80098E24;
extern Elem80073B74 D_801CF950[];
extern Elem800736AC D_801CDCE0[];
extern Sub80045198 *D_8003EAA0;
extern ModelInst D_8019DC20[];
extern BActor D_801CF9A8[];
extern AreaTab D_801B8DB8_s;  /* D_801B8DB8 as the table and its allocator (c_syms) */

/* @funcs */
void func_80090D88(void);
void func_80090E80(void);
void func_8008092C(BActor *a);
void func_8008840C(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7);
void func_80013EF8(s16 arg0, MATRIX *arg1);
void func_80029B24(MATRIX *m);
void func_80029BB4(MATRIX *m);
void func_8002A224(SVECTOR *r, MATRIX *m);
void func_80029954(MATRIX *m, SVECTOR *v0, SVECTOR *v1);
void func_80014E9C(s32 x, s32 y, s32 z, SVECTOR *out);
s32 func_80090AAC(s32 arg0, SVECTOR *dir);
void func_80014AE8(s32 arg0, SVECTOR *arg1);
s32 func_80013270(s32 arg0, s32 arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3, s32 arg4, s32 arg5);
s32 func_80012BAC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4, s32 arg5, s32 arg6);
void func_80029554(s32 *arg0);
void func_8002F7CC(s32, s32, s32);

/* @decls (tools/portlib.py) */
void func_80051F14(void);
void func_80052AA4(s32 arg0, u32 *arg1, u8 *arg2);
extern Elem8004C7A8 D_80044218[];
s16 func_80027EF4(u32 *arg0, s32 arg1);
s16 func_80028864(u8 *arg0, s32 arg1, s16 arg2);
void func_80028A84(s32 arg0);
s32 *func_80052B4C(s32 *arg0);
void func_80052C4C(void);
void func_800530D4(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3);
s32 func_80052EE4(s32 id, u8 *prog, Sub8004DE88 *pos, s32 vol, s32 range, s32 falloff, s32 pitch);
void func_80053280(SVECTOR *cam);
void func_800532D0(s32 arg0, s32 arg1);
void func_80053498(s32 id, s32 key, s32 l, s32 r, s32 pitch);
void func_80053344(s32 arg0, s32 arg1, s32 arg2);
void func_80053898(s32 id, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern SndReq D_80045158[4];
void func_80053C74(s16 arg0);
void func_80054164(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_8005422C(Sub8007618C *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2);
void func_800135DC(Sub8004EFB8 *arg0, s32 arg1, s16 arg2);
void func_800542CC(MotionCh *m, s32 n, SVECTOR *v);
s32 func_80054338(SVECTOR *v, SVECTOR *out, s32 w, s32 h, s32 arg4);
void func_80054CF0(Sub8007618C *arg0, s32 arg1, s32 arg2);
void func_80054D44(Sub8007618C *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_80054D7C(Sub8007618C *arg0);
s32 func_80054FF8(Sub8007618C *arg0);
s32 func_8005520C(Sub8004EFB8 *arg0, s32 arg1, s32 arg2);
s32 func_80055248(Sub8007618C *arg0, Sub8004DE88 *arg1);
s32 func_800552B0(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_80055048(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_80054EEC(Sub8007618C *arg0);
s32 func_80055308(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_80054F4C(Sub8007618C *arg0);
s32 func_80055358(Sub8007618C *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2);
s32 func_80056354(s32 x0, s32 z0, s32 x1, s32 z1, s32 r2, s32 *ox0, s32 *oz0, s32 *ox1, s32 *oz1);
void func_80058308(s32 arg0, s32 arg1, s32 arg2, s32 arg3, ...);
extern s32 D_80091164[];
extern s32 D_80091188[];
extern s32 D_8009118C[];
extern s32 D_80091194[];
extern s32 D_801D1D1C;
extern MATRIX D_80036AC4;  /* the identity matrix (the exe's) */
void func_8006674C(Sub8007BA2C *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80058540(SVECTOR *v0, long *sxy);
void func_80058A00(Marker *m);
void func_800589C8(s32 x, s32 y, s32 col);
extern char D_80050E40[];
s32 func_80057F88(s32 x, s32 y, s32 depth, s32 font, s32 col, char *str);
void func_80058CD8(s32 arg0, s32 arg1, s32 arg2);
extern Elem80051CDC D_8009125C[];
void func_8005822C(s32 arg0, s32 arg1, s32 arg2, Elem80051CDC *arg3);
void func_8005907C(Marker *m);
void func_8005904C(s32 arg0, s32 arg1, s32 arg2);
s32 func_8005955C(Obj80053908 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_80059370(Obj80053908 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800593EC(s32 arg0, s32 arg1);
void func_800596AC(void *pose, AnimPart *parts);
u16 *func_800597B0(u16 *stream, AnimPart *parts, s32 from, s32 to, s32 mask);
void func_80059D04(u16 *p, AnimPart *parts, s32 blend, s32 mask);
void func_8005A148(Elem8005460C *arg0);
void func_8005A3B0(s16 *anim, s32 time, s32 *frame, s32 *arg3);
void func_8005B5DC(Obj800558A8 *arg0);
void func_8005BADC(ModelInst *inst);
void func_8005BB3C(Obj80055E20 *arg0, u8 *arg1);
void func_8005BB98(SVECTOR *v0, SVECTOR *v1);
void func_8005BBCC(Obj800563DC *o, SVECTOR *out, s32 a, s32 b, s32 c);
void func_8005BCE8(Obj800563DC *o, SVECTOR *out, s32 a, s32 b, s32 c, s32 d);
void func_8005C008(Obj800563DC *obj, s32 n);
void func_8005C0DC(Obj800563DC *obj, s32 n);
void func_8005BE00(s32 i);
void func_8005C5EC(void);
extern Tmpl80056958 D_800ABF68[32];
extern Elem80056A54 D_801A3B90[];
void func_8005C6E8(void);
Elem80057134 *func_8005C8C0(void);
extern Elem80057134 D_801A3AD0[];
void func_8005CE04(void);
void func_8005DC40(long *opz, long sxy0, long sxy1, long sxy2);
void func_8005ECBC(long *opz, long sxy0, long sxy1, long sxy2);
void func_8005ECE0(SVECTOR *v, CVECTOR *rgb, long p);
void func_8005ED14(SVECTOR *v0, CVECTOR *rgb, long p);
void func_8005ED38(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *rgb, long p);
void func_8005ED70(SVECTOR *v);
void func_8005FF88(SVECTOR *v0, long *sxy, long *p, long *otz);
void func_80061998(long *opz, long sxy0, long sxy1, long sxy2);
void func_800619BC(SVECTOR *v0, CVECTOR *rgb, long p);
void func_800619E0(CVECTOR *rgb, long p);
s32 func_800622A8(SVECTOR *a, SVECTOR *b);
s32 func_800621CC(SVECTOR *v);
void func_80062C00(ColorRampSrc *src);
extern CVECTOR D_8009AE48[];
u8 *func_800641E0(u8 *s, CVECTOR *c);
long func_80065F1C(SVECTOR *v0, long *sxy);
void func_80068504(SVECTOR *v, s32 n);
extern RenderGlobal D_8019D150;
void func_80068550(long *opz, long sxy0, long sxy1, long sxy2);
void func_80068574(SVECTOR *v0, CVECTOR *rgb);
void func_8006906C(SVECTOR *v, s32 n);
void func_80069A90(SVECTOR *v0, CVECTOR *rgb, long p);
void func_80069AB4(CVECTOR *rgb, long p);
void func_80069AD0(long *opz, long sxy0, long sxy1, long sxy2);
void func_80069AF4(SVECTOR *v0, CVECTOR *rgb);
void func_80069B14(long p);
void func_8006A068(SVECTOR *v, s32 n);
void func_8006A0BC(u16 arg0, s32 arg1, s32 arg2, u16 arg3, s32 arg4);
void func_8006AD04(u32 arg0);
void func_8006A244(u16 arg0, s32 arg1, s32 arg2);
void func_8006B57C(u16 idx, s32 otOfs, u16 mask, s32 extra);
void func_8006A1E0(long *opz, long sxy0, long sxy1, long sxy2);
void func_8006A204(SVECTOR *v0, CVECTOR *rgb, long p);
void func_8006A228(CVECTOR *rgb, long p);
void func_8006B4A8(long *opz, long sxy0, long sxy1, long sxy2);
void func_8006B4CC(SVECTOR *v, CVECTOR *rgb, long p);
void func_8006B500(SVECTOR *v0, CVECTOR *rgb, long p);
void func_8006B524(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *rgb, long p);
void func_8006B55C(SVECTOR *v);
void func_8006C770(SVECTOR *v0, VECTOR *v1);
void func_8006D07C(SVECTOR *v0, long *sxy, long *p, long *otz);
long func_8006D31C(long sxy0, long sxy1, long sxy2);
void func_8006D348(SVECTOR *v0, CVECTOR *rgb);
void func_8006D368(CVECTOR *rgb);
void func_8006DE80(SVECTOR *v0, long *sxy, long *p, long *otz);
long func_8006E120(long *opz, long sxy0, long sxy1, long sxy2);
void func_8006E148(SVECTOR *v0, CVECTOR *rgb);
void func_8006E168(CVECTOR *rgb);
void func_8006FDFC(SVECTOR *v0, CVECTOR *rgb);
void func_8006FE1C(CVECTOR *rgb);
void func_80070668(SVECTOR *v0, CVECTOR *rgb);
void func_80070688(CVECTOR *rgb);
void func_80071224(SVECTOR *v0, CVECTOR *rgb);
void func_80071244(CVECTOR *rgb);
void func_80071A68(SVECTOR *v0, CVECTOR *rgb);
void func_80071A88(CVECTOR *rgb);
s32 func_80072694(Area *a);
extern Elem800730DC D_801B8DB8[];
void func_80072D58(void);
extern RelPair D_801A8DB8[0x400];
void func_80072D9C(void);
extern u32 D_801CA9E0[3][0x400];
void func_80072DF0(void);
void func_80072F00(u32 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80072F54(u32 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80072FAC(Sub8004DE88 *arg0, s32 arg1);
void func_8007306C(Sub8004DE88 *arg0, s32 arg1);
void func_800731C8(u32 *map, s16 y0, s16 y1, u32 *out);
void func_8007334C(MaskScratch *sc, u32 x, u32 y, u32 z);
s32 func_80073A50(s32 arg0, Obj800895B0 *arg1);
s32 func_80073704(s32 area, SVECTOR *pos);
void func_80073AB0();
s32 func_80073D8C(SVECTOR *base, BoxObj *q);
void func_800742C0(Sub8006F234 *arg0, s16 *arg1, s32 *arg2);
s32 func_8007426C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8007666C(Sub8004DE88 *arg0, Obj80071610 *arg1);
extern Elem8007334C D_801CD9E0[0x20];
s32 func_80079E14(u16 arg0, Obj80075280 *arg1);
s32 func_8007A37C(Actor *a, u8 *spec, SVECTOR *dir, SVECTOR *target, s32 speed, SVECTOR *out);
s32 func_8007AB9C(Obj8007618C *arg0);
s32 func_8007AA84(BActor *a);
void func_8007D064(Obj8007618C *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4);
EObj8008B5A0 *func_8008CD8C(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, u8 *arg11);
void func_8007D0E8(Obj8007618C *a, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_8008CEC4();
s32 func_8007DBB4();
void func_8007DE50(s32 arg0, s32 arg1);
void func_800863D4(void);
void func_80083628();  /* (MActor *a): its callers pass the actor unprototyped */
s32 func_8008AC68(EffHead *o, SVECTOR *move, SVECTOR *step, s32 w, s32 h);
s32 func_80072818(Elem80074728 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800907E8();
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
extern SVECTOR D_800441D8;
void func_80029F64(SVECTOR *v0, VECTOR *v1, long *flag);
s32 func_800128F4(char *buf, s32 n);
void func_80028FD4(SVECTOR *v0, SVECTOR *v1);
s32 func_8002A4B4(s32 arg0, s32 arg1);
s16 func_800136E0(s16 a, s16 b, s32 step);
void func_800139F8(MATRIX *src, MATRIX *dst, s32 rot);
extern volatile s32 D_80090F8C;
s32 func_800166FC(s32);
extern volatile u8 D_80090F90;
extern s32 D_801D1CAC;
extern s32 D_801D1CB0;
extern s16 D_80098E34;
extern Sub801F8E70 D_801E0130;
void func_80075164(long sxy0, long sxy1, long sxy2, long *opz);
extern u8 D_80044208;
void func_80053CA0(void);
extern s32 D_80090FBC;
void func_800569C0(s32, s32, s32, s32, s32, s32, s32 *, s32 *);
extern Sub80095568 D_800912D4;
extern MRender D_8019D4F0;
extern s32 D_8019D4EC;
extern MATRIX D_800ABF48;  /* AC1 D_800AD348 */
void func_8005ED90(u16 idx, s32 otOfs, u16 mask, s32 extra);   /* the light scale's shift (AC1 D_801987CC) */
void func_8005D13C(u8 *tmd);
void func_8007EF5C(BActor *arg0);
void func_8007F05C(BActor *arg0);
extern Sub801EAA28 D_801D1CE8;
extern Sub800441D8 D_800441D8_s;
void func_80027AF4(s32 arg0);
extern s32 D_80090FA4;
extern s32 D_80090FB0;
extern Elem80051CDC D_8009120C[];
void func_80058CA0(s32 arg0, s32 arg1, s32 arg2);
extern Elem80051CDC D_80091234[];
extern s32 D_801A3A44;
s32 func_80028B64(s32 arg0);
void func_80067C7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_80076C84(s32 arg0, s32 arg1);
Target *func_80076EF4(s32 mask);
s32 func_8005B748(s32 arg0, s32 arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 *arg8);
void func_8007C150(BActor *, s32, s32, s32, Sub8004DE88 *, void (*)());
extern SVECTOR D_8003EA48;
extern Elem801EAA64 D_801D1D2C[];
extern u16 D_80094A18[];
extern Sub800A0DB0 D_80098E20;
extern u16 D_80092F2E;
extern s32 D_8003EC54;
s32 func_800162A4(s32 x, s32 y);
void func_80016A58(s32 x, s32 y, void *arg2);
extern Elem8005CB58 D_801A4A58[];
extern u8 D_8009AF48[];
extern u8 D_800913B8[];
Target *func_80079344(BActor *a, SVECTOR *pos, SVECTOR *dir, s32 arg3);
void *func_8007916C(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_80078598(Elem80074728 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80054C40(Sub8007618C *arg0, s32 arg1, s32 arg2, s32 arg3);
void *func_80075838(s32 *seg, Sub8004DE88 *out, s32 mask);
s32 func_80085EEC(MActor *a, s32 msg, ...);
void func_800831A8();
void *func_8008D858(s32 arg0, void *arg1, s16 *arg2, s32 arg3, s32 arg4);
extern Grow80098C94 D_80094A10[];
extern Elem80053690 D_80044428[];
void func_80053210(Elem80053690 *arg0);
void func_80053118(void);
EObj8008BA68 *func_80090678(s32 arg0);
extern EObj8008BA68 D_80092C68;
s16 func_80022C74(s16 voice, s16 vab, s16 prog, s16 tone, s16 note, s16 fine, s16 voll, s16 volr);  /* SsUtKeyOnV */
s32 func_800544E8(Sub8007618C *arg0, Sub8004DE88 *rot, Sub8004DE88 *base, Sub8004DE88 *out, Sub8004DE88 *out2);
void func_80054188(Sub8007618C *arg0, s32 arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3);
void func_8008053C(BActor *a);
void func_80013CF8(SVECTOR *arg0, SVECTOR *arg1, s32 arg2);
void func_80086AAC(BActor *a, s32 mode);
s32 func_80087AB4(BActor *a, s32 msg, ...);
void func_80087E74(BActor *a);
s32 func_800794E0(BActor *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3);
void func_80079C24(BActor *arg0, Sub8004DE88 *arg1);
extern s32 D_80092478;
EObj8008BA68 *func_8008C958(s32 arg0, void *arg1, s32 *arg2);
void func_80086760(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4);
extern Elem80086854 D_800943C4[];
extern SparkKind D_80094400[];
extern CVECTOR D_80093B38[];
void func_8005C7E0(s32 owner, Obj80085580 *pos, s32 r, s32 area, s32 flags, u8 *col, ...);
void func_8001583C(u8 *dst, u8 *src, s32 n);
void func_80014714(SVECTOR *arg0, s32 arg1, SVECTOR *arg2);
s32 func_8008BBE4(void *o, SVECTOR *dir, SVECTOR *a, s32 b, s32 c, SVECTOR *out);
void func_8008AFF4(EObj8008C780 *o);
void func_80086470(BActor *a);
s32 func_80072768(s32 arg0, s32 arg1, s32 arg2, Sub8004DE88 *arg3);
void func_8008D4B0(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_80089554(s32 arg0, s32 arg1, s16 *arg2, s16 *arg3, Sub8004DE88 *arg4);
Obj8008B564 *func_8008CCC8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
EObj8008BA68 *func_8008B9AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 D_80094A6C;
void func_8008E8D0(EObj8008ECD4 *o);
extern BoltKind D_80093B48[];
void func_8007EE94(BActor *arg0);
extern Obj8007A19C *D_801D1CA0;
extern Target D_801C8DC4[];
extern s32 D_801D1CA8;
Target *func_80079B50(BActor *a, s32 range);
void func_8007EEF8(BActor *arg0);
extern s32 D_801A8D68;
extern u32 *D_801A8D60;
extern s32 D_801A8D6C;
extern u32 D_801A8D64;
extern s32 D_801A8D70;
extern u32 D_801CB1E0[3][64][16];
extern BSys80043C70 D_80043C70;  /* its packet bytes are volatile */
extern s32 D_8003EC48[];
void func_8008B618(Obj8008B6D4 *arg0);
void func_8008B55C(Obj8008DBC0 *arg0);
void func_800900FC(EObj800901B8 *o);
void func_80014B30(SVECTOR *rot, SVECTOR *out);
void func_8002C81C(void *r, s32 x, s32 y);
extern SprTex D_80092D4C[];
void func_80066204(void *pos, SprTex *tex, s32 flip, s32 *rgb, s32 depth, s32 arg5);
extern CVECTOR D_80051E80;
extern void (*D_80090F94)();
void (*func_80017DD8(void (*cb)()))();   /* CdSyncCallback: returns the old one */
s32 func_8001AE84(s32 arg0);
extern BMusicRow D_80036C74[];
extern RoomInfo *D_801A4894;
void func_80023AB4(s32 arg0);
void func_80023C94(void);
void func_80023A24(s32 arg0, s32 arg1);
void func_80023C34(s32 arg0);
void func_80023034(s32 arg0);
void func_8001FE04(s32 arg0, s32 arg1);
s32 func_80017E00(s32 com, u8 *param, u8 *result);
void func_8001BF88(char *status);
extern u32 D_801CB9E0[];
extern u32 D_801CC9E0[];
s32 func_800671EC(s32 far, SVECTOR *pos, s32 w, s32 h);
s32 func_800671AC(s32 x, s32 y);
void func_8006EE78(DivTri *t, s32 depth);
void func_80073264(SVECTOR *box, MaskScratch *sc);
void func_80013C18(SVECTOR *in, SVECTOR *out, s32 turns);
void func_8006C798(void);
extern u16 D_80036AF4[];
void func_8006D0B0(s32 n);
void func_8006DEB4(s32 n);
void func_8008A3C8();
extern s32 D_80090FC8;
extern s32 D_80090FCC;
extern s32 D_801A8D84;
extern s32 D_801A8DB0;
extern s32 D_801A8D98;
extern BActor *D_801A8D74;
extern s32 D_801A8D88;
extern Elem800736AC **D_801A8D78;
extern Elem800730DC *D_801A8D7C;
extern s32 D_801A8D90;
extern Elem801EAA64 *D_801A8D80;
extern s32 D_801A8D94;
extern s32 D_801A8D9C;
extern s32 D_801A8D8C;
extern s32 D_801A8DA0;
extern s32 D_801A8DA4;
extern SVECTOR D_801A8DA8;
void *func_800728B8(s32 arg0);
extern BActBlk D_801CF8F8;
void *func_8002C0D4(void *dst, void *src, s32 n);
extern BRec D_801D1CB8;
extern s32 D_801D1CDC;
extern s32 D_801D1CD8;
extern s32 D_801D1CE0;  /* D_801D1CDC last frame (func_80088988) */
extern s32 D_801D1D20;
extern u8 D_8003EA92;  /* nonzero: no pad vibration (func_8007C150) */
void func_800174E4(s32 arg0, s32 arg1, s32 arg2);  /* the pad's actuators */
extern s32 D_801CF8F0;
void func_8007EA00(BActor *a, s32 step, s32 max);
extern u8 D_8003EA29;
void func_80063CA4(u16 tmd, SVECTOR *rot, Material *mat);
MATRIX *func_80029444(MATRIX *m0, MATRIX *m1, MATRIX *m2);
void func_80029B84(MATRIX *m);
void func_800601BC(u16 idx, s32 otOfs);
void func_80090DFC(Sub800A0DB0 *s);
extern Obj80075280 D_80092468;
extern Obj80075280 D_80092470;
s32 func_80052C80(s32 id, s32 prog, SVECTOR *pos, SVECTOR *vel, s32 vol, s32 range, s32 falloff, s32 pitch, s32 doppler);
s32 func_80028C34(s32 arg0);
s16 func_80023FD0(s16 vc, s16 voll, s16 volr);
s16 func_80022344(s16 voice, s16 vabId, s16 prog, s16 old_note, s16 old_fine, s16 new_note, s16 new_fine);
EObj8008C478 *func_8008C3BC(s32 arg0, Vec3s *pos, s32 arg2, SVECTOR *arg3, SVECTOR *dir, s32 kind, s32 arg7, void *target);

/* battleA session 4 */
void func_8002C4B0(s32 arg0);                 /* DrawSync */
s32 func_80016724(s32 arg0);
s32 func_8002B600(s32 arg0);                  /* GetRCnt */
void func_8002CCE0(void *env);                /* PutDispEnv */
void func_8002CB14(void *env);                /* PutDrawEnv */
void func_8002CAA4(u32 *ot);                  /* DrawOTag */
void func_80053808(void);
void func_8005CF44(void);
void func_8005CF68(void);
void func_80011F94(BDrawEnv *env, s32 x, s32 y, s32 w, s32 h);  /* SetDefDrawEnv */
void func_80011FF0(BDispEnv *env, s16 x, s16 y, s16 w, s16 h);  /* SetDefDispEnv */
void func_80029D24(s32 x, s32 y);  /* SetGeomOffset */
void func_80029D44(s32 h);         /* SetGeomScreen */
void func_80029D04(s32 r, s32 g, s32 b);  /* SetFarColor */
extern u8 D_80045178[];
extern SprTex D_80092FE0;  /* the aim marker's sprite */
extern s32 D_80091168;
extern ShotKind D_80094640[];
void *func_800157AC(void *base, s32 n, s32 size, void *cmp, void *key);
void func_80080E04(void);
void func_800835A0(void);
void func_8007E998(void);
extern u8 D_80092664[][0x14];
ModelInst *func_8005A498(ModelInst **slot, s32 idx, s32 anim, s32 time, s32 blendStep, s32 ovl, s32 ovlTime, SVECTOR *aim);
void func_8007F8C8(BActor *a);
extern Elem80085580 D_80094650[];
void func_8008B688(EObj8008B744 *arg0);
void func_800293C4(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, u8 *arg4);
extern s8 D_800911A4[];
void func_80062448(Area *a, s32 flag, DrawPart **pA, DrawPart **pB, SVECTOR *cam);
void func_80029CE4(s32 r, s32 g, s32 b);
void func_80028CD4(s32 a, s32 b, s32 h);
extern s32 D_8019D4E8;
void func_80029E2C(VECTOR *v0, VECTOR *v1);
void func_8002D384(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);
extern u8 *D_800923B8[][6];
void func_8007BEAC(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4, void (*arg5)());
void func_8007B0F4(BActor *o, s32 arg1, s32 arg2);
void func_8008B878(EffHead8008B934 *o, s32 arg1, s32 arg2, s32 arg3);
void func_800899C0(EObj80089A7C *o);
extern HomingKind D_80094438[];
extern u32 D_801C0DB8[];
extern BObjList D_801CF6E0;
extern u8 D_8009BF48[];
void func_8008EE64(EObj8008EF20 *o);
extern VolleyKind D_80093CA4[];
EObj8008EF20 *func_8008F20C(s32 arg0, Sub8004DE88 *arg1, SVECTOR *dir, Vec3s *pos, s32 range, s32 kind);
extern s16 D_80093F24[][2];
void func_8008DC94(EObj8008DD50 *o);
extern PieceKind8008DFD4 D_80093C34[];
EObj8008F5B8 *func_8008F9B0(s32 arg0, Sub8004DE88 *arg1, SVECTOR *dir, Vec3s *pos, s32 range, s32 kind, s32 arg6, SVECTOR *arg7, s32 arg8);
extern MissileKind D_80093F44[];
void func_8008F4FC(EObj8008F5B8 *o);
EObj800901B8 *func_8009059C(s32 pos, SVECTOR *v);
void func_8008FC48(EObj8008FD04 *o);
extern MissileKind D_80094184[];
s32 func_80089F44(EffHead8008B934 *o, s32 n, s32 max, SVECTOR *vel, SVECTOR *dir, Sub8004DE88 *hit);
void func_80064058(s32 x0, s32 y0, s32 x1, s32 y1, CVECTOR *col, s32 z, s32 abr);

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

extern Row8008E794 D_80093C08[];
EObj8008E794 *func_8008E6D8(s32 arg0, s32 arg1, SVECTOR *arg2, s32 arg3, Vec3s *arg4);
void func_8008E3F0(EObj8008E794 *o);

s32 func_80012ABC(SVECTOR *from, s32 range, s32 limit, SVECTOR *box);

/* The stun's hit as func_8007D830 hands it to an actor's unk64 callback (Obj80075280 and two bytes). */
typedef struct Hit8007E6A8 {
    u8 flags;
    u16 val;
    u8 unk4;
    u8 unk5;
} Hit8007E6A8;

extern CVECTOR D_80092480;  /* the knock-back smoke's colour */
extern SVECTOR D_80092484;  /* the stun sparks' velocity */
extern CVECTOR D_8009248C;  /* and colours */
extern CVECTOR D_80092490;
extern SVECTOR D_80098E36;  /* the particles' acceleration */
void func_8007D830(BActor *a, s32 i);

u32 *func_80016610(s32 size);  /* the heap's alloc */
void func_80016658(void *p);  /* and free */
void func_8002C75C(VramRect *r, u32 *p);  /* LoadImage */
void func_8002C7BC(VramRect *r, u32 *p);  /* StoreImage */

extern GunKind D_800924BC[];  /* the guns' kinds (func_80081B74) */

s32 func_8002B4F4(s32 fd, void *buf, s32 n);  /* read */
s32 func_8002B504(s32 fd, void *buf, s32 n);  /* write */
void func_80055428(s32 *out, s32 *in, s32 n);

extern u8 D_8003EA90;  /* 1: this machine is the link's master (func_80055578) */
extern u8 D_8003EA91;  /* nonzero: the link is already set up */
void func_8002A714(s32 n);

/* One player's 0x3A0 bytes of the exe's player block (func_80055578 copies the first over the second). */
typedef struct PlayerBlk3A0 {
    u32 w[0xE8];
} PlayerBlk3A0;

MapObj *func_80088764(void);

extern u16 D_8009247C;  /* the link's frame count (func_8007E4C8) */
u16 func_8001767C(void);  /* the pad */
void func_8007E4C8(void);

/* func_80057CE4's link error box and HUD prompts: positions (Vec2s), sprites (SprTex), colours. */
extern CVECTOR D_800910F0;
extern SprTex D_800910F4;
extern Vec2s D_80091100;
extern Vec2s D_80091104;
extern SprTex D_80091108;
extern Vec2s D_80091114;
extern SprTex D_80091118;
extern SprTex D_80091124;
extern Vec2s D_80091130;
extern SprTex D_80091134;
extern Vec2s D_80091140;
extern SprTex D_80091144;
extern Vec2s D_80091150;
extern SprTex D_80091154;
extern Vec2s D_80091160;
extern s32 D_80091178;
extern s32 D_8009117C;
s32 func_80057F88(s32 x, s32 y, s32 depth, s32 font, s32 col, char *str);

extern SprTex D_80092448[];  /* the replay's view change / cancel marks (func_80067880) */
extern Vec2s D_80092460[];   /* and where they go */

extern void (*D_80098E40[])();  /* the battle's handlers (D_80098E20.unk4) */
extern u8 D_8003EA94;
extern u8 D_800AC4E8[];  /* the load buffer */
extern u16 D_80044598[];
extern s32 *D_801E0150;

extern s8 D_80091204[];  /* the players' label leaders: elbow x, y, run per letter (func_80058394) */
void func_80058394(Sub80045198 *p, s32 n, char *str, s32 len);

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
extern u8 D_80092408[];
void func_80084608(MActor *a, s32 mode);

extern SVECTOR D_80092C34;  /* the burst's particles' velocity (func_80083628) */
extern CVECTOR D_80092C3C;  /* and their colour and its step */
extern CVECTOR D_80092C40;
extern BurstSpec D_80092C10;  /* the player's burst (func_8007A0C8) */
EObj8008D0C4 *func_8008D008(s32 arg0, s32 arg1, s32 arg2, s32 angle, s32 rate, SVECTOR *vel, SVECTOR *acc,
                            CVECTOR *col, CVECTOR *dcol);
EObj8008BBC8 *func_8008BB0C(s32 arg0, s32 arg1, SVECTOR *arg2, s32 arg3, Vec2s *arg4, s32 arg5);
void func_80090C04(SVECTOR *pos, SVECTOR *rot);
void func_80090714(BActor *arg0, s32 arg1, ...);

/* The player block's HUD markers as members (AC1 gPlayer.marks): offsets from the block's own base, where
   `(Marker *)&p->unk7C` makes 0x7C the base (func_800833B4). */
typedef struct PMarks {
    u8 _pad0[0x7C];
    Marker marks[8];   /* 0x7C */
} PMarks;
extern u8 D_801474E8[];
extern u32 D_8018D4E8[];
extern u32 D_801954E8[];
void func_800164CC(void *p, s32 n);

/* The status display's sprites and colours (func_80056D58; fdat210 func_80056F94's) */
extern Vec2s D_80091020;
extern SprTex D_80091014;
extern CVECTOR D_80091024;
extern Vec2s D_80091034;
extern SprTex D_80091028;
extern Vec2s D_80091044;
extern SprTex D_80091038;
extern s32 D_80091198[];
extern Sub8007BA2C D_80091048[2];
extern Vec2s D_8009105C;
extern SprTex D_80091050;
extern Vec2s D_8009106C;
extern SprTex D_80091060;
extern Vec2s D_8009107C;
extern SprTex D_80091070;
extern Vec2s D_8009108C;
extern SprTex D_80091080;
extern Vec2s D_8009109C;
extern SprTex D_80091090;
extern Vec2s D_800910AC;
extern SprTex D_800910A0;
extern s32 D_800910C4[];
extern Vec2s D_800910B0;
extern s32 D_800910B4;
extern SprTex D_80090FD8[];
extern s32 D_800910B8;
extern s32 D_800910BC;
extern s32 D_800910C0;
extern s32 D_800910C8;
extern s32 D_800910CC;
extern SprTex D_80091008;
extern s32 D_800910D0;
extern s32 D_800910D4;
extern CVECTOR D_800910D8;
extern s16 D_8009AE40;
extern SprTex D_800910DC;
extern Vec2s D_800910E8;
extern Vec2s D_800910EC;

void func_80082898(MActor *a, WeaponSpec *w);
extern CannonRow D_80092634[];  /* the shoulder cannons' rows (func_80082898) */
extern CVECTOR D_80092C04;      /* row 0's shot colour and its two words (func_8008BF7C) */
extern s32 D_80092C08;
extern s32 D_80092C0C;

/* The player block's copy (0x3A0 bytes) the link match saves (func_80051FDC). */
typedef struct BPlayerSave {
    s32 w[0xE8];
} BPlayerSave;

extern BPlayerSave D_80094A70;  /* player 1's block, saved for the match */
extern u8 D_80094E10[];         /* the match's heap (0x4000) */
extern u16 D_8003EAB0[4];       /* the wins and losses (player 2's wins, ..., capped at 999) */
extern u8 D_80045932;
extern u8 D_80044203;           /* D_800441D8_s.unk2B: the sound volume */
extern u8 D_8003EA7F;           /* 1: the link dropped (func_80051FDC) */
s32 func_80051FDC(void);

#endif /* FDAT208_H */
