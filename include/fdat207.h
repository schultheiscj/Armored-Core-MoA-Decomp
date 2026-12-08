#ifndef FDAT207_H
#define FDAT207_H

#include "common.h"
#include "psyq_gte.h"
#include "gte.h"
#include "ac1/fdat202.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */

/* The program's state block (fdat207 D_800A0DB0; fdat208 D_80098E20). */
typedef struct Sub800A0DB0 {
    u8 unk0;
    u8 _pad1[0x3];
    void (**unk4)();   /* 0x04: the current handler (func_80091390) */
    u8 *unk8;          /* 0x08: the load buffer's next free byte (func_80055214) */
    s32 unkC;
    u16 unk10;         /* 0x10: counts down from 30 (func_8007E47C) */
    u16 unk12;
    u16 unk14;         /* 0x14: the round's time (fdat208 func_80055ED0) */
    u16 unk16;
    u16 unk18;
    u16 unk1A;
} Sub800A0DB0;

typedef struct Sub80053FEC {
    u8 _pad0[0x20];
    u16 unk20;
    u8 _pad22[0x6];
    u16 unk28;
    u8 _pad2A[0x6];
    u16 unk30;
} Sub80053FEC;

/* The HUD message ring at 0x800AE5D8 (AC1's D_801ED840 block): 8 entries, the head and tail, a
   self-relative word at 0xB0 (func_80058518). */
typedef struct Sub800AE5D8 {
    Elem80052338 list[8];
    Elem80052338 *head;  /* 0xA0 */
    Elem80052338 *tail;  /* 0xA4 */
    s16 unkA8;
    s16 unkAA;
    s16 unkAC;
    u16 unkAE;         /* 0xAE: a sound to play as a message starts (func_80058C4C) */
    s32 unkB0;
} Sub800AE5D8;

/* A sequence track (AC1 SeqTrack, 0xC bytes longer after unk8). */
typedef struct BSeqTrack {
    u8 *pos;           /* 0x00: its stream */
    s32 unk4;          /* 0x04: what it moves (an actor; for type 1 a track, 0x1000) */
    void *unk8;        /* 0x08: what its position follows (an actor or a map object, 0x100D) */
    s16 unkC;          /* 0x0C: the offset from it */
    s16 unkE;
    s16 unk10;
    u16 _pad12;
    s32 unk14;         /* 0x14: AC1 unk8, the opcodes below 0x20 read since its last wait (a bit each) */
    u16 type;          /* 0x18: picks the work area's size */
    u16 unk1A;         /* 0x1A: AC1 unkE, the wait's length */
    u16 unk1C;         /* AC1 unk10: the frames left of it (0xFFFF: ended) */
    u16 unk1E;
    void *buf;         /* 0x20: its work area */
} BSeqTrack;

/* What a sequence track works on (BSeqTrack.buf, AC1 SeqWork): each key's pad is where its data is in the
   stream; type 1's area goes on with the effects' saved kinds (0x1006). */
typedef struct SeqWork91CFC {
    SVECTOR pos;       /* 0x00 */
    SVECTOR from;      /* 0x08 */
    SVECTOR rot;       /* 0x10 */
    SVECTOR rfrom;     /* 0x18 */
    u16 unk20;         /* 0x20: the motion opcode's data (0xA) */
    u16 unk22;
    u16 unk24;         /* 0x24: the sound opcodes' data (0xD, 0xE) */
    u16 unk26;         /* 0x26: the footsteps' data (0xF) */
    u16 unk28;         /* 0x28: type 1: bit 0 the effects are held, bit 1 the aim is held */
    u16 unk2A[0x100];  /* 0x2A: type 1: the effects' kinds while held */
} SeqWork91CFC;

/* D_801E6748's records with their position as an SVECTOR (func_80091CFC's key 0x8001). */
typedef struct Spawn91CFC {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    SVECTOR pos;       /* 0x04 */
    u8 _padC[0x20];
} Spawn91CFC;

/* D_801EAA28's chase camera eye and point looked at as SVECTORs (func_80091CFC). */
typedef struct Cam91CFC {
    u8 _pad0[0x1C];
    SVECTOR eye;       /* 0x1C */
    SVECTOR at;        /* 0x24 */
} Cam91CFC;

typedef struct Sub801F8E70 {
    u8 unk0;
    u8 _pad1;
    s16 unk2;
    u8 _pad4[0x8];
    u8 unkC;           /* 0x0C: the song playing (0xFF: none; func_800936D0) */
    u8 unkD;           /* 0x0D: its track count */
    u16 unkE;          /* 0x0E: its tempo */
    void (*unk10)();   /* 0x10: called each frame of a sequence (func_80093844's second argument) */
    s32 unk14;         /* 0x14: the tracks (BSeqTrack[]) */
    s32 unk18;         /* 0x18: the next free byte of the work heap after them (func_800936AC) */
    struct BSeqTrack *unk1C; /* 0x1C: the first track */
    u8 *unk20;         /* 0x20: the song data: a u16 offset per song, then the songs */
    s32 unk24;
    s32 unk28;
} Sub801F8E70;

typedef struct Rgb801F8E68 {
    u8 r;
    u8 g;
    u8 b;
} Rgb801F8E68;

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

typedef struct Sub80095568 {
    u8 _pad0[0x8];
    s16 unk8;
    u8 _padA[0x8];
    s16 unk12;
} Sub80095568;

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
    s16 unk1C[0x8];    /* 0x1C: the chase camera's eye [0-2] and point looked at [4-6] (func_80089084) */
    SVECTOR unk2C;
    s32 unk34;         /* 0x34: counted up by func_80089084 */
} Sub801EAA28;

/* libgpu's DRAWENV and DISPENV (include/main.h's DRAWENV/DISPENV) as a draw buffer holds them at +8 and +0x64
   (func_8005D3F4). */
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

/* The render global (AC1's RenderGlobal, laid out anew): its ot is D_801B3E48. */
typedef struct MRender {
    MDrawBuf buf[2];   /* 0x000 */
    u8 _pad100[0x4];
    MDrawBuf *cur;     /* 0x104: the buffer being drawn (AC1 D_801A5F1C[0]) */
    u8 *pktBase;       /* 0x108: the packet areas' base */
    DrawBuf *draw;     /* 0x10C: the buffer's packet area, unk8 its next free packet (AC1 D_801A5F24[0]) */
    u32 *ot;           /* 0x110 */
    u8 *tmds[1];       /* 0x114: indexed by model set (func_8005D9EC) */
    u8 *tmd;           /* 0x118: the current TMD */
    u8 *files[1];      /* 0x11C: the TMD files by model set (func_80059A5C) */
    u8 _pad120[0x60C];
    SVECTOR *vtxSrc;   /* 0x72C: the rtps loops' source vertices */
    u8 _pad730[0x500];
    ProjVtx vtx[0x5DC];    /* 0xC30 */
    u8 _pad69F0[0x4];
    s32 unk69F4;           /* 0x69F4 */
    s32 rcnt;              /* 0x69F8: the root counter when the last frame went up (func_8005D29C; AC1 D_801AC810) */
    s32 unk69FC;           /* 0x69FC: cleared with unk6A00 as the buffers flip (func_8005D224) */
    s32 unk6A00;
    u32 frame;             /* 0x6A04: frame counter (AC1 vtx + 0x5DD4) */
    u32 unkFrame[0x10];    /* 0x6A08: bitset by area, the areas drawn this frame (func_8005CBD8) */
    u32 visible[0x42];     /* 0x6A48: bitset by object id */
    Material areas[32];    /* 0x6B50: lighting per area (fdat208 0x66A0) */
    s32 depthCue;          /* 0x7850: nonzero = the rtps loops store IR0 in vtx[].p */
    struct Area *room;     /* 0x7854: the area the camera is in (func_800688BC; AC1 D_801AD668) */
    CamPose cam;           /* 0x7858: the camera's position and angles (fdat208 0x73A8) */
    MATRIX view;           /* 0x7868: the camera (func_800640A8) */
    VECTOR viewTrans;      /* 0x7888 */
    MATRIX viewQ;          /* 0x7898: view's rotation / 4 */
    MATRIX mats[11];       /* 0x78B8: by a part's matrix index (func_800697EC) */
    SprEntry spr[0x400];   /* 0x7A18: the billboard sprites */
    VolLight vlight[16];   /* 0xBA18 */
    VolLight *vlnext;      /* 0xBD18: the next free light (func_8005D33C resets the list) */
    s32 nvlight;
} MRender;

/* The area table D_801CFAB0 with the bump allocator after it (func_8007927C). */
typedef struct AreaTab {
    Elem800730DC area[0x400];
    s32 *alloc;        /* 0x10000 */
    s32 count;         /* 0x10004 */
    s32 nwords;        /* 0x10008: the words of an area bitset (func_80073A68) */
    BoxHit hit;        /* 0x1000C: the segment query's hit (D_801CDFDC[0] in fdat209) */
} AreaTab;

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

/* A voice (Elem80053690) as func_800531F0 allocates it: AC1's SndSlot in MOA's 16 bytes. */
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

/* Sub800441D8's unk38-unk3E as one Reverb, the current one (AC1's D_80041BC8): func_80053E6C copies it
   as a member (through the address of unk38 the copy is based on the block itself). */
typedef struct BCurReverb {
    u8 _pad0[0x38];
    Reverb cur;
} BCurReverb;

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
    u8 unk12;          /* 0x12: the motion its boost runs (func_80083C68; AC1 unk1A) */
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
    s16 unk24E;        /* 0x24E: set to 0x28 when its actor is hit (func_80083C68; AC1 unk250) */
    u32 unk250;        /* 0x250: a word; its byte 0x253 is the weight class (4 and up, 6 and up: AC1 unk257) */
    u8 _pad254;
    u8 unk255;         /* 0x255: its arena (func_80055628) */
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
    u8 unk27A;         /* 0x27A: the motion set the mission loads (func_80055628; AC1 D_8004121C) */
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
    u8 unk3B0;         /* player 2's unk10 (its current row) */
    u8 _pad3B1[0x5];
    u16 unk3B6;
    u8 _pad3B8[0x238];
    u32 unk5F0;        /* player 2's unk250 */
    u8 _pad5F4[0xE];
    u16 unk602;
    u8 _pad604[0x14];
    u8 unk618;
    u8 _pad619[0x3F];
    u16 unk658;
    u8 _pad65A[0x1D];
    u8 unk677;         /* player 2's unk2D7 (its row count) */
    BPlayerRow rows2[1]; /* player 2's rows */
} Sub80045198;

typedef struct Obj80091CA0 {
    u8 _pad0[0x4];
    struct BActor *unk4;
} Obj80091CA0;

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

typedef struct Grow80098C94 {
    u16 life;
    s16 size;
    s16 grow;
    s16 accel;
} Grow80098C94;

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

typedef struct Elem8005CB58 {
    SVECTOR unk0;
    u16 unk8;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 _padE[0x2];
} Elem8005CB58;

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

typedef struct Hit80088644 {
    u8 _pad0[0xE];
    s16 unkE;
} Hit80088644;

/* AC1's Obj800895B0, 4 bytes more after 0x12. */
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

/* A spark: AC1's Spark, 4 bytes later after the head. */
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

/* A kind-6 drifting particle (func_8008D0C4, func_8008DC04): AC1's EObj80085454 + 4. */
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

/* A kind-3 falling piece (func_8008D200): AC1's EObj80085510 + 4. */
typedef struct EObj8008D200 {
    EffHead8008B934 h; /* 0x00 */
    SVECTOR vel;       /* 0x1C */
    SVECTOR spin;      /* 0x24 */
    u8 unk2C[0x90];
    Blk14 unkBC;       /* 0xBC */
    SVECTOR rot;       /* 0xCA */
    s16 unkD2;         /* 0xD2 */
} EObj8008D200;

/* An expanding blast (func_8008D914, ticked by func_8008B744): AC1's EObj80085580 + 4 after the head. Its kind's
   row is D_800988D4[kind] (48 bytes, AC1's BlastKind / Elem80085580). */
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

/* A trail segment (func_8008C8C4): AC1's TrailSeg + 4. */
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

typedef struct Obj80091804 {
    s32 unk0[7];
    s32 unk1C[7];
    s32 unk38;         /* 0x38: set to -1 by func_800918E8, read by nothing */
} Obj80091804;

/* The second projectile (func_8008C780, ticked by func_8008B0B0): AC1's EObj80084EE0 + 4. */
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

/* The velocity projectile (func_8008C28C, ticked by func_80089D9C): AC1's EObj80083D38 + 4. */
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

/* A volley shot (func_8008F2C8, ticked by func_8008EF20): AC1's EObj80088664 + 4 after the head, the range it
   was fired with inserted before vel. Its kind's row is D_80097F28[kind] (AC1's VolleyKind as is). */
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

/* A missile (func_8008FA6C, ticked by func_8008F5B8): AC1's EObj80088C80 + 4 after the head, a pad inserted
   before vel as in the volley shot. Its kind's row is D_800981C8[kind] (AC1's MissileKind as is). */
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

/* A falling missile (func_8008FFB4, ticked by func_8008FD04): the missile's kinds (D_80098408[], MissileKind) on
   AC1's EObj80088C80 + 4 after the head (no range field: vel at 0x24). The spawner hands func_8008BCA0 the
   missile view's &vel and &unk2E (0x26, 0x2E) all the same. */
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

/* A falling piece (func_8008DFD4, ticked by func_8008DD50): AC1's EObj80087BC8 + 4 after the head, with its kind
   (0x40) and its kind's colour (0xBC) added. */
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

/* A falling piece's kind (D_80097EB8[], 28 bytes): AC1's PieceKind with col at 0xE (col.cd: the blast it sets off
   on a soft hit, func_8008D914; 0xFF none). */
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

/* The kind-1 velocity projectile (ticked by func_80089A7C): AC1's EObj80083A10 + 4. */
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

/* A bolt (func_8008ECD4, ticked by func_8008E98C): AC1's EObj800880BC + 4. */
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

/* The actor block at 0x801E65E8 (fdat208-211's BActBlk with 72 kinds and 16 actors): the kinds, the actors,
   the heap and counters after them; its visibility bitset by object id sits at +0x4400 (AC1's D_801A5DD8). */
typedef struct Blk801E65E8 {
    ActorDef defs[72]; /* 0x0000: by kind (func_8007EB00) */
    BActor actors[16]; /* 0x0C60: D_801E7248 */
    u8 _pad23E0[0x2000];
    void *unk43E0;     /* 0x43E0: the heap after the actors (AC1 D_801A5DB8; func_800797C8, func_800796D8) */
    BActor *unk43E4;   /* 0x43E4: the actor being ticked (func_8007E6A8) */
    u8 *unk43E8;       /* 0x43E8: the effects' texture heap (BActBlk.unk23A8; func_80086D3C); its slot during the tick */
    s32 unk43EC;       /* 0x43EC: AC1 D_801A5DC4, counted up by func_8007F6A4 */
    s32 unk43F0;       /* 0x43F0: D_801EA9D8 */
    s32 unk43F4;       /* 0x43F4: 1: a move that hits stops dead (func_8007A580; BActBlk.unk23B4) */
    s32 unk43F8;       /* 0x43F8: nonzero: note a target of kind 2-3 the move hits in unk43FC */
    Target *unk43FC;
    u32 visible[1];
} Blk801E65E8;

/* The map's records, objects and drawn-object list from 0x801E46D8 (D_801E46D8_s, c_syms). */
typedef struct BMapBlk {
    Elem8007334C recs[0x20];   /* 0x0000: D_801E46D8 */
    Elem800736AC objs[0x80];   /* 0x0300: D_801E49D8 */
    Elem800736AC *list[0x80];  /* 0x1D00: the objects in use (func_80078D70) */
    u16 count;                 /* 0x1F00 */
} BMapBlk;

/* func_800903B4's effect: a head, then its spawn arguments. */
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

/* The drifting kind-6 effect func_80090294 and func_80090658 spawn (ticked by func_800901B8 and
   func_800905AC): it moves by unk28 for unk28.pad ticks, func_800901B8's grows by unk1E/unk20 and fades by
   unk22 a tick. */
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

/* A row of the exe's music table (D_80036C74, AC1's D_80031764 rows): the length of each of a file's 16
   tracks (bits 0-11, in 6-tick units; AC1: 0x8000 fade out, 0x2000 full volume), then the file's CD place. */
typedef struct BMusicRow {
    u16 len[16];
    u8 loc[4];
} BMusicRow;

/* The exe's system block at 0x80043C70 as the battle programs poll it (CD state bytes). */
typedef struct BSys80043C70 {
    u8 _pad0[0x3A4];
    u8 unk3A4;         /* 0x3A4: 'R' when ready */
    u8 _pad3A5[0x6];
    u8 unk3AB;         /* 0x3AB: 'C' */
} BSys80043C70;

/* DSCRATCH's flat colour and code (0x2C) as one word: func_8006F7B4 reads it as a member (through
   *(u32 *)&DSCRATCH->r the constant address takes a lui of its own). */
typedef struct DivScratchRgb {
    u8 _pad0[0x2C];
    u32 rgbc;
} DivScratchRgb;

typedef struct BActBlk {
    ActorDef defs[4];  /* the actor kinds (func_800780DC loads their clips) */
    BActor actors[2];
    u8 _pad3A0[0x2000];
    void *unk23A0;
    u8 _pad23A4[0x4];
    u8 *unk23A8;       /* the effects' texture heap (AC1 D_801ADA30) */
    s32 unk23AC;       /* the frame count (AC1 D_801ADA34) */
    s32 unk23B0;
    s32 unk23B4;       /* 1: a move that hits stops dead (func_80078C4C) */
    s32 unk23B8;       /* nonzero: note a target of kind 2-3 the move hits in unk23BC */
    Target *unk23BC;
} BActBlk;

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

/* @data */
extern BObjList D_801E63D8;  /* the map objects in use (func_80078FE4) */
extern u32 D_801D7AB0[];  /* the areas' lists, moved here by func_80077A00 (AC1 D_801C5FD0) */
extern SVECTOR D_800966E8;  /* the sky (func_8006498C): the horizon probe, two cloud strips, colour, rows */
extern SprTex D_800966F0;
extern SprTex D_800966FC;
extern CVECTOR D_80096708;
extern u8 D_8009670C[];
extern s32 D_80098CF4;  /* the round's end counter (func_8009105C) */
extern HomingKind D_800986BC[];  /* the homing projectiles' kinds (func_8008C478) */
extern VolleyKind D_80097F28[];  /* the volley shots' kinds (func_8008F2C8) */
extern s16 D_800981A8[][2];      /* the volley effect's sizes by VolleyKind.fxRow (AC1 D_8008FEC8) */
void func_8008EF20(EObj8008EF20 *o);
extern PieceKind8008DFD4 D_80097EB8[];  /* the falling pieces' kinds (func_8008DFD4) */
void func_8008DD50(EObj8008DD50 *o);
extern MissileKind D_80098408[];  /* the falling missiles' kinds (func_8008FFB4) */
void func_8008FD04(EObj8008FD04 *o);
s32 func_8008A000(EffHead8008B934 *o, s32 n, s32 max, SVECTOR *vel, SVECTOR *dir, Sub8004DE88 *hit);
extern MissileKind D_800981C8[];  /* the missiles' kinds (func_8008FA6C) */
void func_8008F5B8(EObj8008F5B8 *o);
EObj800901B8 *func_80090658(s32 pos, SVECTOR *v);
EObj8008F5B8 *func_8008FA6C(s32 arg0, Sub8004DE88 *arg1, SVECTOR *dir, Vec3s *pos, s32 range, s32 kind, s32 arg6,
                            SVECTOR *arg7, s32 arg8);
EObj8008EF20 *func_8008F2C8(s32 arg0, Sub8004DE88 *arg1, SVECTOR *dir, Vec3s *pos, s32 range, s32 kind);
extern SprFrame *D_80095674[];  /* the sprites' frame tables by type (func_80067E64) */
extern s8 D_80095440[];
extern s32 D_801B3D30;
extern u8 *D_80096684[][6];
extern u8 D_8015DD30[];  /* the draw buffers' packet areas */
extern u32 D_801A3D30[];  /* the ordering tables */
extern u32 D_801ABD30[];
extern u8 D_800B2790[];
extern s32 D_8003EC48[];  /* [3]: the score the removed actors add to */
extern volatile BSys80043C70 D_80043C70;
extern BMapBlk D_801E46D8_s;  /* D_801E46D8 as the whole block (c_syms) */
extern u32 D_801E1ED8[3][64][16];  /* the areas by x, y and z slab, a bitset each */
extern CVECTOR D_800B1690[];  /* func_8005EDE8's colour ramps, 0x10 per nibble */
extern CVECTOR D_800B16D0[];
extern CVECTOR D_800B1710[];
extern CVECTOR D_800B1750[];
extern SVECTOR D_80096ECC;  /* func_800886E8's four probe points */
extern SVECTOR D_80096ED4;
extern SVECTOR D_80096EDC;
extern SVECTOR D_80096EE4;
extern Sub80045198 D_80045198;  /* the exe's player block (fdat208-211 reach it through D_8003EAA0) */
extern Marker D_80045214;  /* D_80045198.unk7C, the lock marker, by its own symbol (func_800826AC) */
void func_80029254(SVECTOR *a, SVECTOR *b, s32 p0, s32 p1, SVECTOR *out);  /* LoadAverageShort12 */
extern u32 *D_801BFA58;  /* func_80075810's state: the next mask word */
extern u32 D_801BFA5C;   /* the word being scanned */
extern s32 D_801BFA60;   /* the bit number */
extern s32 D_801BFA64;   /* words left */
extern s32 D_801BFA68;   /* bits left in the word */
extern u16 D_800A0DC0;
extern u8 D_8004540A;
extern u8 D_8004540B;
extern s32 D_8004411C;
extern s32 D_80095424[];
extern s32 D_80095428[];
extern s32 D_80095430[];
extern s32 D_801EAA5C;
extern MATRIX D_80036AC4;  /* the identity matrix (the exe's) */
extern char D_800952D0[];
extern u8 D_8003EA92;  /* nonzero: no pad vibration (func_8007D160) */
extern u8 D_8003EA93;
extern u8 D_8003EA95;
extern s32 D_800AE68C[];
extern SprTex D_8009557C[];  /* the message icons (func_80058C4C) */
extern u8 D_801E67F8[];
extern Sub80078CFC *D_800A0DB4;
extern Obj8007A19C *D_801EA9D0;
extern s32 D_801EA9D8;
extern Target D_801DFABC[];
extern Blk801E65E8 D_801E65E8;
extern BoltKind D_80097DCC[];
extern s32 D_80098CF0;
extern Elem80086854 D_80098648[];
extern SparkKind D_80098684[];
extern CVECTOR D_80097DBC[];
extern s32 D_80096724;
extern Elem80053690 D_80044428[];
extern EObj8008BA68 D_80096EEC;
extern Elem80085580 D_800988D4[];
extern Elem80073B74 D_801E6748[];
extern Elem8005CB58 D_801BB750[];
extern u8 D_800B1790[];
extern u8 D_80095684[];
extern Elem800736AC D_801E49D8[];
extern Grow80098C94 D_80098C94[];
extern Elem80051CDC D_800954C8[];
extern BActor D_801E7248[];
extern Sub800441D8 D_800441D8_s;  /* D_800441D8 as the whole block (c_syms) */
extern void (*volatile D_800952CC)();  /* the CD sync callback func_80053BBC puts back */
extern BMusicRow D_80036C74[];  /* the exe's music table (func_80053BBC) */
void (*func_80017DD8(void (*cb)()))();   /* CdSyncCallback: returns the old one */
s32 func_80017E00(s32 com, u8 *param, u8 *result);  /* CdControl */
s32 func_8001AE84(s32 arg0);
extern RoomInfo *D_801BB58C;  /* the room the player is in (func_80053E6C) */
void func_80023AB4(s32 arg0);  /* SsUtSetReverbType */
void func_80023C94(void);
void func_80023A24(s32 arg0, s32 arg1);  /* SsUtSetReverbDepth */
void func_80023C34(s32 arg0);  /* SsUtSetReverbFeedback */
void func_80023034(s32 arg0);  /* SsUtSetReverbDelay */
void func_8001FE04(s32 arg0, s32 arg1);  /* SsSetRVol */
void func_8001BF88(char *status);  /* SpuGetAllKeysStatus */
extern s32 D_800952DC;
extern s32 D_800952E8;
extern SVECTOR D_8003EA48;
extern Elem801EAA64 D_801EAA64[];
extern u16 D_80098C9C[];
extern u16 D_800971B2;
extern s32 D_8003EC54;
extern Elem80051CDC D_800954A0[];
extern s32 D_801BA73C;
extern AreaTab D_801CFAB0_s;  /* D_801CFAB0 as the table and its allocator (c_syms) */
extern Sub80095568 D_80095568;
extern Sub801EAA28 D_801EAA28;
extern MRender D_801B3D38;
extern s32 D_801B3D34;
extern MATRIX D_800C2790;  /* AC1 D_800AD348 */   /* the light scale's shift (AC1 D_801987CC) */
extern u8 D_80044208;
extern s32 D_800952F4;
extern s32 D_801EA9E0;
extern u8 D_80045441;
extern u16 D_80045454;
extern Rgb801F8E68 D_801F8E68_s;  /* D_801F8E68 as a 3-byte record (c_syms) */
extern s32 D_801EA9DC;
extern s32 *D_800AE67C;
extern Sub800AE5D8 D_800AE5D8;
extern s16 D_800A0DC4;
extern Sub801F8E70 D_801F8E70;
extern s32 D_800952C4;
extern volatile u8 D_800952C8;
extern Sub800A0DB0 D_800A0DB0;

/* @funcs */
void func_8002C81C(void *r, s32 x, s32 y);
void func_800164CC(void *p, s32 n);
void func_80014B30(SVECTOR *rot, SVECTOR *out);
void func_8008B6D4();
void func_8008B618();
void func_8008B744(EObj8008B744 *arg0);
void func_800901B8(EObj800901B8 *o);
void func_8008151C();
Target *func_8007ABF0(BActor *a, s32 range);
void func_80013EF8(s16 arg0, MATRIX *arg1);
void func_80029B24(MATRIX *m);
void func_80029BB4(MATRIX *m);
void func_8002A224(SVECTOR *r, MATRIX *m);
void func_80029954(MATRIX *m, SVECTOR *v0, SVECTOR *v1);
void func_8007FBD0(BActor *arg0);
void func_80014E9C(s32 x, s32 y, s32 z, SVECTOR *out);
s32 func_80014D40(s32 x, s32 y, s32 z);
void func_8008E98C(EObj8008ECD4 *o);
s32 func_800730A4(s32 arg0, s32 arg1, s32 arg2, Sub8004DE88 *arg3);
void func_8008D56C(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_80089654(s32 arg0, s32 arg1, s16 *arg2, s16 *arg3, Sub8004DE88 *arg4);
EObj8008BA68 *func_8008BA68(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
Obj8008B564 *func_8008CD84(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_80086D3C();
void func_80014714(SVECTOR *arg0, s32 arg1, SVECTOR *arg2);
void func_80014AE8(s32 arg0, SVECTOR *arg1);
s32 func_80090CD8(s32 arg0, SVECTOR *dir);
void func_8001583C(u8 *dst, u8 *src, s32 n);
void func_8009159C(s32 x, s32 y, s32 n);
s32 func_8008BCA0(void *o, SVECTOR *dir, SVECTOR *a, s32 b, s32 c, SVECTOR *out);
void func_8008B0B0(EObj8008C780 *o);
s32 func_8007A580(BActor *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3);
void func_8008701C(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4);
s32 func_80012BAC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4, s32 arg5, s32 arg6);
s32 func_80013270(s32 arg0, s32 arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3, s32 arg4, s32 arg5);
void func_8005CBD8(s32 owner, Obj80085580 *pos, s32 r, s32 area, s32 flags, u8 *col, ...);
EObj8008BA68 *func_8008CA14(s32 arg0, void *arg1, s32 *arg2);
void func_8007ACC4(BActor *arg0, Sub8004DE88 *arg1);
void func_80013CF8(SVECTOR *arg0, SVECTOR *arg1, s32 arg2);
s16 func_80022C74(s16 voice, s16 vab, s16 prog, s16 tone, s16 note, s16 fine, s16 voll, s16 volr);  /* SsUtKeyOnV */
s16 func_80023FD0(s16 vc, s16 voll, s16 volr);  /* SsUtSetVVol */
s16 func_80022344(s16 voice, s16 vabId, s16 prog, s16 old_note, s16 old_fine, s16 new_note, s16 new_fine);  /* SsUtChangePitch */
void func_800530B4(Elem80053690 *arg0);
void func_80052FBC(void);
void func_8007CEBC(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4, void (*arg5)());
void func_80081150(BActor *a);
void func_80087368();
s32 func_80088364(BActor *a, s32 msg, ...);
void func_800886E8(BActor *a);
EObj8008BA68 *func_80090734(s32 arg0);
Target *func_8007A3E4(BActor *a, SVECTOR *pos, SVECTOR *dir, s32 arg3);
void *func_8007A20C(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_80078FE4(Elem80074728 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_80086840(MActor *a, s32 msg, ...);
void func_80083C68(BActor *a, u8 *hit, SVECTOR *dir, SVECTOR *target, s32 dmg);
void func_80086CA0();
void *func_80076284(s32 *seg, Sub8004DE88 *arg1, s32 mask);
s32 func_800162A4(s32 x, s32 y);
void func_80016A58(s32 x, s32 y, void *arg2);
void func_80054010(Sub8007618C *arg0, s32 arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3);
s32 func_80054370(Sub8007618C *arg0, Sub8004DE88 *rot, Sub8004DE88 *base, Sub8004DE88 *out, Sub8004DE88 *out2);
void func_80054AC8(Sub8007618C *arg0, s32 arg1, s32 arg2, s32 arg3);
void *func_8008D914(s32 arg0, void *arg1, s16 *arg2, s32 arg3, s32 arg4);
void func_8007FD98(BActor *o);
void func_80027AF4(s32 arg0);
s32 func_80028B64(s32 arg0);
void func_80068618(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_800776D0(s32 arg0, s32 arg1);
Target *func_80077940(s32 mask);
s32 func_8005BB40(s32, s32, Sub8004DE88 *, Sub8004DE88 *, s32, s32, s32, s32, s32 *);
void func_8007D160(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4, void (*arg5)());
void func_800174E4(s32 arg0, s32 arg1, s32 arg2);  /* the pad's actuators */
void func_8007FC98(BActor *o);
void func_80053B28(void);
void func_800561B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 *arg6, s32 *arg7);
void func_8005D534(u8 *tmd);
s32 func_800166FC(s32);
void func_800211A4(s32, s32, s32);
void func_8002F7CC(s32, s32, s32);
void func_80053320(s32 id, s32 key, s32 l, s32 r, s32 pitch);

/* @decls (tools/portlib.py) */
s32 *func_800529F0(s32 *arg0);
void func_80052948(s32 arg0, u32 *arg1, u8 *arg2);
void func_80052AF0(void);
void func_80052F78(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3);
s32 func_80052D88(s32 id, u8 *prog, Sub8004DE88 *pos, s32 vol, s32 range, s32 falloff, s32 pitch);
void func_800531A0(s32 arg0, s32 arg1);
s32 func_800541C0(SVECTOR *v, SVECTOR *out, s32 w, s32 h, s32 arg4);
void func_80054B78(Sub8007618C *arg0, s32 arg1, s32 arg2);
void func_80054BCC(Sub8007618C *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_80054C04(Sub8007618C *arg0);
s32 func_80054E80(Sub8007618C *arg0);
s32 func_80055094(Sub8004EFB8 *arg0, s32 arg1, s32 arg2);
s32 func_800550D0(Sub8007618C *arg0, Sub8004DE88 *arg1);
s32 func_80055138(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_80054ED0(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_80054D74(Sub8007618C *arg0);
s32 func_80055190(Sub8007618C *arg0, Sub8004DE88 *arg1);
void func_80054DD4(Sub8007618C *arg0);
s32 func_800551E0(Sub8007618C *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2);
s32 func_80055B48(s32 x0, s32 z0, s32 x1, s32 z1, s32 r2, s32 *ox0, s32 *oz0, s32 *ox1, s32 *oz1);
void func_800575D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, ...);
extern s32 D_80095400[];
extern SprTex D_80096FD0[];  /* the HUD sprite textures (func_800574F4) */
extern CVECTOR D_800521D4;  /* rodata: func_80090294's grey */
void func_80066D20(Sub8007BA2C *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80057DEC(s32 arg0, s32 arg1, s32 arg2);
extern Elem80051CDC D_800954F0[];
void func_800574F4(s32 arg0, s32 arg1, s32 arg2, Elem80051CDC *arg3);
s32 func_80058498(u8 **pp);
Elem80052338 *func_800584F8(Elem80052338 *arg0);
extern Elem80052338 D_800AE678[];
void func_800588A8();
void func_80058770(s32 x, s32 y, s32 dx, s32 dy, s32 w, s32 h, s32 a, s32 b, s32 c, s32 prio, s32 tag);
s32 func_80059954(Obj80053908 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_80059768(Obj80053908 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800597E4(s32 arg0, s32 arg1);
void func_80059AA4(void *pose, AnimPart *parts);
u16 *func_80059BA8(u16 *stream, AnimPart *parts, s32 from, s32 to, s32 mask);
void func_8005A7A8(s16 *anim, s32 time, s32 *frame, s32 *arg3);
void func_8005B968(void);
extern Obj800558A8 D_801B4468[];
void func_8005B998(void);
void func_8005B9D4(Obj800558A8 *arg0);
void func_8005BA1C(void);
void func_8005BA88(void);
Obj800558A8 *func_8005BAF0(void);
void func_8005BED4(ModelInst *inst);
void func_8005BF34(Obj80055E20 *arg0, u8 *arg1);
void func_8005BFC4(Obj800563DC *o, SVECTOR *out, s32 a, s32 b, s32 c);
void func_8005BF90(SVECTOR *v0, SVECTOR *v1);
void func_8005C0E0(Obj800563DC *o, SVECTOR *out, s32 a, s32 b, s32 c, s32 d);
void func_8005C400(Obj800563DC *obj, s32 n);
void func_8005C9E4(void);
extern Tmpl80056958 D_800C27B0[32];
extern Elem80056A54 D_801BA888[];
Elem80057134 *func_8005CCB8(void);
extern Elem80057134 D_801BA7C8[];
void func_8005D1FC(void);
s32 func_800626AC(SVECTOR *a, SVECTOR *b);
s32 func_800625D0(SVECTOR *v);
void func_8006A9F8(u16 arg0, s32 arg1, s32 arg2, u16 arg3, s32 arg4);
void func_8006B640(u32 mask);
void func_8006AB80(u16 arg0, s32 arg1, s32 arg2);
void func_8006BEB8(u16 arg0, s32 arg1, u16 arg2, s32 arg3);
s32 func_80072FD0(Area *a);
extern Elem800730DC D_801CFAB0[];
void func_80073694(void);
extern RelPair D_801BFAB0[0x400];
void func_800736D8(void);
extern u32 D_801E16D8[3][0x400];
extern u32 D_801E26D8[];  /* D_801E16D8[1] and [2] by their own names (func_80073BA0) */
extern u32 D_801E36D8[];
void func_8007372C(void);
void func_8007383C(u32 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80073890(u32 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800738E8(Sub8004DE88 *arg0, s32 arg1);
void func_800739A8(Sub8004DE88 *arg0, s32 arg1);
void func_80073B04(u32 *map, s16 y0, s16 y1, u32 *out);
void func_80073C88(MaskScratch *sc, u32 x, u32 y, u32 z);
s32 func_8007438C(s32 arg0, Obj800895B0 *arg1);
s32 func_80074040(s32 area, SVECTOR *pos);
void func_800743EC();
s32 func_800747D8(SVECTOR *base, BoxObj *q);
void func_80074D0C(Sub8006F234 *arg0, s16 *arg1, s32 *arg2);
s32 func_80074CB8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80075BB0(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);
void func_800770B8(Sub8004DE88 *arg0, Obj80071610 *arg1);
extern Elem8007334C D_801E46D8[0x20];
s32 func_8007AEA4(u16 arg0, Obj80075280 *arg1);
s32 func_8007BBAC(Obj8007618C *arg0);
s32 func_8007BA94(BActor *a);
void func_8007E09C(Obj8007618C *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4);
EObj8008B5A0 *func_8008CE48(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, u8 *arg11);
void func_8007E120(Obj8007618C *a, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_8008CF80();
s32 func_8007EACC();
void func_8007ED68(s32 arg0, s32 arg1);
void func_80086CA0(void);
void func_80084094();  /* (MActor *a): its callers pass the actor unprototyped */
s32 func_8008AD24(EffHead *o, SVECTOR *move, SVECTOR *step, s32 w, s32 h);
s32 func_80073154(Elem80074728 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8009090C();
extern s8 D_801F8E68;
void func_800667D8(void *pos, SprTex *tex, s32 flip, s32 *rgb, s32 depth, s32 arg5);
s32 func_80091504(u8 *s, s32 n);
void func_80053124(SVECTOR *cam);
void func_8005765C(SVECTOR *v0, long *sxy);
void func_80057B14(Marker *m);
void func_8006462C(s32 x0, s32 y0, s32 x1, s32 y1, CVECTOR *col, s32 z, s32 abr);
void func_80056540(void);
void func_8005767C(BPlayerRow *r, Marker *t);
void func_80057ADC(s32 x, s32 y, s32 col);
extern char D_80050DF8[];
s32 func_80057250(s32 x, s32 y, s32 depth, s32 font, s32 col, char *str);
void func_8005818C(Marker *m);
void func_8005815C(s32 arg0, s32 arg1, s32 arg2);
void func_8005A0FC(u16 *p, AnimPart *parts, s32 blend, s32 mask);
void func_8005A540(Elem8005460C *arg0);
void func_8005C4D4(Obj800563DC *obj, s32 n);
void func_8005C1F8(s32 i);
void func_8005E044(long *opz, long sxy0, long sxy1, long sxy2);
void func_8005F0C0(long *opz, long sxy0, long sxy1, long sxy2);
void func_8005F0E4(SVECTOR *v, CVECTOR *rgb, long p);
void func_8005F118(SVECTOR *v0, CVECTOR *rgb, long p);
void func_8005F13C(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *rgb, long p);
void func_8005F174(SVECTOR *v);
void func_8006038C(SVECTOR *v0, long *sxy, long *p, long *otz);
void func_80061D9C(long *opz, long sxy0, long sxy1, long sxy2);
void func_80061DC0(SVECTOR *v0, CVECTOR *rgb, long p);
void func_80061DE4(CVECTOR *rgb, long p);
void func_80063004(ColorRampSrc *src);
extern CVECTOR D_800B1690[];
long func_800664F0(SVECTOR *v0, long *sxy);
void func_80068E40(SVECTOR *v, s32 n);
extern RenderGlobal D_801B3E48;
void func_80068E8C(long *opz, long sxy0, long sxy1, long sxy2);
void func_80068EB0(SVECTOR *v0, CVECTOR *rgb);
void func_800699A8(SVECTOR *v, s32 n);
void func_8006A3CC(SVECTOR *v0, CVECTOR *rgb, long p);
void func_8006A3F0(CVECTOR *rgb, long p);
void func_8006A40C(long *opz, long sxy0, long sxy1, long sxy2);
void func_8006A430(SVECTOR *v0, CVECTOR *rgb);
void func_8006A450(long p);
void func_8006A9A4(SVECTOR *v, s32 n);
void func_8006AB1C(long *opz, long sxy0, long sxy1, long sxy2);
void func_8006AB40(SVECTOR *v0, CVECTOR *rgb, long p);
void func_8006AB64(CVECTOR *rgb, long p);
void func_8006BDE4(long *opz, long sxy0, long sxy1, long sxy2);
void func_8006BE08(SVECTOR *v, CVECTOR *rgb, long p);
void func_8006BE3C(SVECTOR *v0, CVECTOR *rgb, long p);
void func_8006BE60(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *rgb, long p);
void func_8006BE98(SVECTOR *v);
void func_8006D0AC(SVECTOR *v0, VECTOR *v1);
void func_8006D9B8(SVECTOR *v0, long *sxy, long *p, long *otz);
long func_8006DC58(long sxy0, long sxy1, long sxy2);
void func_8006DC84(SVECTOR *v0, CVECTOR *rgb);
void func_8006DCA4(CVECTOR *rgb);
void func_8006E7BC(SVECTOR *v0, long *sxy, long *p, long *otz);
long func_8006EA5C(long *opz, long sxy0, long sxy1, long sxy2);
void func_8006EA84(SVECTOR *v0, CVECTOR *rgb);
void func_8006EAA4(CVECTOR *rgb);
void func_80070738(SVECTOR *v0, CVECTOR *rgb);
void func_80070758(CVECTOR *rgb);
void func_80070FA4(SVECTOR *v0, CVECTOR *rgb);
void func_80070FC4(CVECTOR *rgb);
void func_80071B60(SVECTOR *v0, CVECTOR *rgb);
void func_80071B80(CVECTOR *rgb);
void func_800723A4(SVECTOR *v0, CVECTOR *rgb);
void func_800723C4(CVECTOR *rgb);
s32 func_8007B38C(Actor *a, u8 *spec, SVECTOR *dir, SVECTOR *target, s32 speed, SVECTOR *out);
void func_8009420C(long *opz, long sxy0, long sxy1, long sxy2);
extern Elem8004C7A8 D_80044218[];
s16 func_80027EF4(u32 *arg0, s32 arg1);
s16 func_80028864(u8 *arg0, s32 arg1, s16 arg2);
void func_80028A84(s32 arg0);
void func_80053720(s32 id, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern SndReq D_80045158[4];
void func_800540B4(Sub8007618C *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2);
void func_800135DC(Sub8004EFB8 *arg0, s32 arg1, s16 arg2);
void func_80054154(MotionCh *m, s32 n, SVECTOR *v);
void func_8005CAE0(void);
void func_800139F8(Sub80056A54 *arg0, Sub80056A54 *arg1, s32 arg2);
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
void func_80055E9C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s16 *arg4);
void func_80059150(Obj80052F90 *arg0, Sub80052F90 *arg1, s32 arg2);
s32 func_80028C34(s32 arg0);
extern u8 D_800955AC[];
void func_800293C4(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, u8 *arg4);
void func_8007F07C(u32 *mask, Actor *a);
void func_8006D0D4(void);
extern u16 D_80036AF4[];
void func_8006D9EC(s32 n);
void func_8006E7F0(s32 n);
s32 func_80067D24(s32 far, SVECTOR *pos, s32 w, s32 h);
s32 func_80067CE4(s32 x, s32 y);
void func_80013C18(SVECTOR *in, SVECTOR *out, s32 turns);
void func_800697EC(DrawPart *p);
extern RenderGlobal D_801B3E4C;
void func_80029B84(MATRIX *m);
void func_80028CD4(long a, long b, long h);
void func_80068ED0(TmdObj *obj, s32 palette, s32 otOfs);
void func_800699FC(TmdObj *obj, s32 palette, s32 otOfs);
void func_8006F7B4(DivTri *t, s32 depth);
void func_8006FE40(DivQuad *t, s32 depth);
void func_80073BA0(SVECTOR *box, MaskScratch *sc);
void func_800640A8(u16 tmd, SVECTOR *rot, Material *mat);
MATRIX *func_80029444(MATRIX *m0, MATRIX *m1, MATRIX *m2);  /* MulMatrix0 */
void func_800605C0(u16 idx, s32 otOfs);

void func_8007F73C(BActor *a, s32 step, s32 max);
extern s32 D_801BFA7C;
extern s32 D_801BFAA8;
extern s32 D_801BFA90;
extern BActor *D_801BFA6C;
extern s32 D_801BFA80;
extern Elem800736AC **D_801BFA70;
extern Elem800730DC *D_801BFA74;
extern s32 D_801BFA88;
extern Elem801EAA64 *D_801BFA78;
extern s32 D_801BFA8C;
extern s32 D_801BFA94;
extern s32 D_801BFA84;
extern s32 D_801BFA98;
extern s32 D_801BFA9C;
extern SVECTOR D_801BFAA0;
void *func_800731F4(s32 arg0);
void func_8009115C(void);
void func_800912C8(void);
void func_8008A484(EObj8008C478 *o);
extern s32 D_80095300;  /* func_8005642C's marker sprites */
extern s32 D_80095304;
void func_80091244(Sub800A0DB0 *s);
void func_8007FC34(BActor *arg0);
extern Obj80075280 D_80096714;
extern Obj80075280 D_8009671C;
void func_8007C104(BActor *o, s32 arg1, s32 arg2);
s32 func_80052B24(s32 id, s32 prog, SVECTOR *pos, SVECTOR *vel, s32 vol, s32 range, s32 falloff, s32 pitch, s32 doppler);

/* battleA session 4 */
/* The pause viewer's offsets and angles (D_801F8EA0; AC1's ViewAdj D_801ED790 and a word more). */
typedef struct BViewAdj {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
    s16 a;
    s16 b;
    s16 c;
} BViewAdj;
extern BViewAdj D_801F8EA0;
/* An effect that lays a trail (func_8008A254): AC1's TrailEff + 4. */
typedef struct BTrailEff {
    EffHead8008B934 h; /* 0x00 */
    u8 _pad1C[0x4];
    SVECTOR vel;       /* 0x20 */
    u8 _pad28[0xC];
    struct BTrailEff *last; /* 0x34: the last segment */
} BTrailEff;
/* A projectile effect (func_8008AF6C): AC1's EObj80084DAC + 4. */
typedef struct BShotEff {
    EffHead8008B934 h; /* 0x00 */
    Vec3s pos;         /* 0x1C: where the burst is laid (func_80089A08) */
    SVECTOR unk22;     /* 0x22: the direction it was fired in; pad -1: it bursts at once */
    SVECTOR unk2A;     /* 0x2A: its step along it */
    u16 kind;          /* 0x32: its row of the kinds (D_800988C4) */
    u8 _pad34[0x96];
    u16 blink;         /* 0xCA: toggled each tick */
} BShotEff;
extern ShotKind D_800988C4[];
/* An area table entry as the marker renderer reads it (AC1's MarkerObj, 0x40 bytes). */
typedef struct BMarkObj {
    u8 _pad0[0x30];
    u32 flags30;       /* 0x30: bit 16 = drawn */
    u32 flags34;       /* 0x34: bit 24 = drawn */
    u8 _pad38[0x8];
} BMarkObj;
/* The same entry's drawn bits as func_800940D0 tests them: bit 0 of the halfword at 0x32 and of the byte
   at 0x37 (BMarkObj's flags30 bit 16, flags34 bit 24). */
typedef struct BMarkBits {
    u8 _pad0[0x32];
    u16 unk32;
    u8 _pad34[0x3];
    u8 unk37;
    u8 _pad38[0x8];
} BMarkBits;
extern u8 D_8004540E;    /* bit 0: the markers are drawn (AC1 D_80041218) */
extern SVECTOR D_80098CF8[];   /* the marker's triangle (func_80093F98) */
extern s32 D_80098D18[];
extern SVECTOR D_80098D10[];   /* its label's corner */
extern u16 D_801EAA30;   /* bit 0: the camera's room is drawn too (func_8007F20C; AC1 D_801987D8) */
extern u32 D_80098D24;   /* the pause sprites' pulse phase (func_80094C58) */
extern u8 D_80098D48[];
extern u8 D_80098D4C[];
extern Vec2s D_80098D40;
extern SprTex D_80098D28;
extern Vec2s D_80098D44;
extern SprTex D_80098D34;
s32 func_80095044(s32 v, s32 d, s32 lo, s32 hi);
void func_80094D78(void);
extern u8 D_8003EA29;     /* the round's end track (0xFF: none) */
s32 func_80058480(void);
void func_80080C3C(BActor *a);
void func_800805CC(BActor *a);
void func_8005F194(u16 idx, s32 otOfs, u16 mask, s32 extra);
extern u8 D_800968E8[][0x14];
extern u8 D_8003EAC9;
/* A block in the exe at 0x8004B5A0: one byte of flags per entry at 0x36 (func_800907D0 sets bit 1). */
typedef struct Blk8004B5A0 {
    u8 _pad0[0x36];
    u8 unk36[1];
} Blk8004B5A0;
extern Blk8004B5A0 D_8004B5A0;  /* the player defs by unk279 (func_80084B8C) */
extern SprTex D_80097264;  /* the aim marker's sprite */
extern s32 D_80095404;
void func_8002C4B0(s32 arg0);                 /* DrawSync */
s32 func_80016724(s32 arg0);
s32 func_8002B600(s32 arg0);                  /* GetRCnt */
void func_8002CCE0(void *env);                /* PutDispEnv */
void func_8002CB14(void *env);                /* PutDrawEnv */
void func_8002CAA4(u32 *ot);                  /* DrawOTag */
void func_80053690(void);
void func_8005D33C(void);
void func_8005D360(void);
void func_80011F94(BDrawEnv *env, s32 x, s32 y, s32 w, s32 h);  /* SetDefDrawEnv */
void func_80011FF0(BDispEnv *env, s16 x, s16 y, s16 w, s16 h);  /* SetDefDispEnv */
void func_80029D24(s32 x, s32 y);  /* SetGeomOffset */
void func_80029D44(s32 h);         /* SetGeomScreen */
void func_80029D04(s32 r, s32 g, s32 b);  /* SetFarColor */
void func_80029CE4(s32 r, s32 g, s32 b);  /* SetBackColor */
void func_8002D384(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, RECT *tw);  /* SetDrawMode */
void func_80013FD8(SVECTOR *rot, MATRIX *m);
void func_80094230(u16 idx, s32 otOfs);
extern MATRIX D_80098D70;  /* the pause viewer's light colours (func_80094D78) */
extern MATRIX D_80098D50;  /* its light directions */
extern MATRIX D_80098D7C;  /* its translation (SetTransMatrix reads t at +0x14) */
void func_80029904(MATRIX *m, SVECTOR *v, VECTOR *r);
void func_80029B54(MATRIX *m);
s32 func_8006D8C4(SVECTOR *p, s32 rxz, s32 ry);
extern u8 D_80045178[];
void func_8007EEE0(u32 *mask, SpawnRec *r);
void func_80083130(BActor *a, WeaponSpec *w);
extern WeaponRow D_80096858[];
void func_80081F54(BActor *a, WeaponSpec *w, WeaponRow *t);
Marker *func_80082E4C(BActor *a, WeaponSpec *w, WeaponRow *t, s32 n, s32 arg4, s32 arg5);
void func_80064298(MapObj *o);
s32 func_80014C98(s16 arg0, s16 arg1, s32 arg2);
void func_800908D4(s32 arg0);
void func_80093844(s32 flags, ...);
void func_80052490(s32 arg0);
s32 func_80058B58(s32 id);
void func_8008B934(EffHead8008B934 *o, s32 arg1, s32 arg2, s32 arg3);
void func_80089A7C(EObj80089A7C *o);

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

extern Row8008E794 D_80097E8C[];
EObj8008E794 *func_8008E794(s32 arg0, s32 arg1, SVECTOR *arg2, s32 arg3, Vec3s *arg4);
void func_8008E4AC(EObj8008E794 *o);

s32 func_80012ABC(SVECTOR *from, s32 range, s32 limit, SVECTOR *box);

/* The stun's hit as func_8007E6A8 hands it to an actor's unk64 callback (Obj80075280 and two bytes). */
typedef struct Hit8007E6A8 {
    u8 flags;
    u16 val;
    u8 unk4;
    u8 unk5;
} Hit8007E6A8;

extern CVECTOR D_8009672C;  /* the knock-back smoke's colour */
extern SVECTOR D_80096730;  /* the stun sparks' velocity */
extern CVECTOR D_80096738;  /* and colours */
extern CVECTOR D_8009673C;
extern SVECTOR D_800A0DC6;  /* the particles' acceleration */
void func_8007E6A8(BActor *a, s32 i);

u32 *func_80016610(s32 size);  /* the heap's alloc */
void func_80016658(void *p);  /* and free */
void func_8002C75C(VramRect *r, u32 *p);  /* LoadImage */
void func_8002C7BC(VramRect *r, u32 *p);  /* StoreImage */

EObj8008C478 *func_8008C478(s32 arg0, Vec3s *pos, s32 arg2, SVECTOR *arg3, SVECTOR *dir, s32 kind, s32 arg7,
                            void *target);

extern u8 D_800C2D30[];  /* the load buffer */
extern void (*D_800A0DD0[])();  /* the mission's handlers (D_800A0DB0.unk4) */
extern u8 D_800AE688[];  /* the motion set's block */
extern s32 *D_801F8E90;
extern u16 D_80044598[];
void func_80011F28(void *p);
void func_8001586C(void *dst, void *src, s32 n);

/* An effect of D_801EAA64 as the scene pass draws it (func_80066F88; fdat208 func_800669B4, 0xE4 bytes: AC1's EffDraw with 4 more bytes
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
extern u8 D_800966D4[];
void func_80067E64(s32 view);
void func_80053FEC(Sub80053FEC *arg0, u16 *arg1);
void func_8008189C(BActor *arg0, s32 arg1);
void func_80081944(BActor *arg0, s32 arg1, s8 arg2);
void func_8007C290(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_8007C134(BActor *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8007C20C(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_8007C62C(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
s32 func_80054D24(Sub8007618C *m);
void func_8007C1A0(BActor *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800819D8(void);
void func_80079590(s32 arg0);
void func_8007CD04(BActor *a, s32 arg1, s32 arg2, SVECTOR *vel, s32 arg4);
void func_80081824(BActor *arg0);
void func_8007D50C(BActor *a, s32 mode, s32 arg2, s32 arg3, SVECTOR *vel, s32 t, s32 arg6);
void func_8007D4BC(BActor *arg0, s32 arg1, s32 arg2, Sub8004DE88 *arg3, s32 arg4, void (*arg5)());
void func_80084F98(MActor *a, s32 mode);

extern SVECTOR D_80096EB8;  /* the burst's particles' velocity (func_80084094) */
extern CVECTOR D_80096EC0;  /* and their colour and its step */
extern CVECTOR D_80096EC4;
extern BurstSpec D_80096E94;  /* the player's burst (func_8007B0D8) */
EObj8008D0C4 *func_8008D0C4(s32 arg0, s32 arg1, s32 arg2, s32 angle, s32 rate, SVECTOR *vel, SVECTOR *acc,
                            CVECTOR *col, CVECTOR *dcol);
EObj8008BBC8 *func_8008BBC8(s32 arg0, s32 arg1, SVECTOR *arg2, s32 arg3, Vec2s *arg4, s32 arg5);
s32 func_80090E30(SVECTOR *pos, SVECTOR *rot);
void func_80090808(BActor *arg0, s32 arg1, ...);
void *func_800157AC(void *base, s32 n, s32 size, void *cmp, void *key);

void func_800833B4(MActor *a, WeaponSpec *w);
extern CannonRow D_800968B8[];  /* the shoulder cannons' rows (func_800833B4) */
extern CVECTOR D_80096E88;      /* row 0's shot colour and its two words (func_8008C038) */
extern s32 D_80096E8C;
extern s32 D_80096E90;
EObj8008C038 *func_8008C038(s32 arg0, Vec3s *pos, SVECTOR *arg2, SVECTOR *dir, s32 speed, s32 arg5,
                            s32 arg6, CVECTOR *col, s32 arg8, s32 arg9, s32 arg10, s32 *arg11, s32 *arg12,
                            s32 jitter, s32 snd);
EObj8008ECD4 *func_8008ECD4(s32 arg0, Sub8004DE88 *at, SVECTOR *dir, Vec3s *pos, s32 arg4, s32 kind);
BShotEff *func_8008C5C8(s32 arg0, Vec3s *pos, SVECTOR *at, SVECTOR *arg3, SVECTOR *dir, s32 arg5, s32 kind,
                        s32 life);

/* The player block's HUD markers as members (AC1 gPlayer.marks): offsets from the block's own base, where
   `(Marker *)&p->unk7C` makes 0x7C the base (func_800833B4). */
typedef struct PMarks {
    u8 _pad0[0x7C];
    Marker marks[8];   /* 0x7C */
} PMarks;

/* The status display's sprites and colours (func_80056540). */
extern SprTex D_80095310[];  /* the radar's frames, by the player block's unk275[2] & 0xF */
extern SprTex D_80095340;    /* the radar without a range */
extern SprTex D_8009534C;    /* the energy bar's frame */
extern Vec2s D_80095358;
extern CVECTOR D_8009535C;   /* the energy bar's colour */
extern SprTex D_80095360;    /* a hit flash */
extern Vec2s D_8009536C;
extern SprTex D_80095370;    /* the other hit flash */
extern Vec2s D_8009537C;
extern SprTex D_80095380;    /* the area warning */
extern Vec2s D_8009538C;
extern SprTex D_80095390;    /* low hit points */
extern Vec2s D_8009539C;
extern SprTex D_800953A0;    /* overheating */
extern Vec2s D_800953AC;
extern SprTex D_800953B0;    /* the actor's unk3A warning */
extern Vec2s D_800953BC;
extern Vec2s D_800953C0;     /* the radar's position */
extern s32 D_800953C4;
extern s32 D_800953C8;       /* the other actors' marks on the radar */
extern s32 D_800953CC;
extern s32 D_800953D0;
extern s32 D_800953D4[];     /* the range box's colour */
extern s32 D_800953D8;       /* the two boxes' colours, with a range */
extern s32 D_800953DC;
extern s32 D_800953E0;       /* and without */
extern s32 D_800953E4;
extern CVECTOR D_800953E8;   /* the compass's backing */
extern SprTex D_800953EC;    /* the compass strip (u and w set each frame) */
extern Vec2s D_800953F8;
extern Vec2s D_800953FC;     /* the strip's wrapped part */
extern s16 D_800AE5D0;       /* the compass's heading, eased toward the actor's */
void func_800563AC(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
void func_800563F0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
void func_8005642C(s32 arg0, s32 arg1);
void func_80056060(SVECTOR *box, s32 *col, s32 sn, s32 cs);

/* The mission loop's callees (func_800524B8). */
void func_8002C104(s32 arg0);
void func_8002BDF4(u8 *arg0, s32 arg1);
void func_80017068(void);
void func_80017178(void);
void func_80017594(void);
void func_800122F0(void);
void func_8005D3F4(void);
void func_800797C8(void);
void func_80055628(void);
void func_80089608(void);
void func_80090BD8(void);
void func_80058518(void);
void func_80088C34(void);
void func_80095298(void);
void func_80052900(void);
void func_80091390(void);
void func_80078D04(void);
void func_800792B8(void);
void func_8007F6A4(void);
void func_8008DACC(void);
void func_80058B1C(s32 a, s32 b, s32 id);
void func_80068980(CamPose *cam);
void func_80053CA0(s32 arg0);
void func_80089084(SVECTOR *out);
void func_800918E8(void);
extern u8 D_80098DA0[];  /* the mission's heap (func_800524B8) */
extern u8 D_80045932;
extern u8 D_8003EA91;
extern s32 D_8003EC50;

extern s32 D_8003EC4C;   /* the mission's reward (func_800918E8) */
extern s32 D_8003EA74;   /* the balance */
void func_8005D224(void);
void func_8005D29C(void);
void func_80091400(u8 arg0);
void func_80091418(void);
void func_80091804(Obj80091804 *arg0);

/* A digit sprite as func_8009159C's local rows hold it (SprTex with its colour as bytes: 2-byte aligned). */
typedef struct SprTex9159C {
    u16 clut;
    u16 tpage;
    u8 u;
    u8 v;
    u8 w;
    u8 h;
    u8 r;
    u8 g;
    u8 b;
    u8 code;
} SprTex9159C;

extern GunKind D_80096740[];  /* the guns' kinds (func_800826AC) */

/* D_801E65E8 with its kind records as Spawn91CFC, D_801E46D8 with MapObj objects, D_801B3D38's fade colour
   (func_80091CFC, struct members so the offsets fold into the loads). */
typedef struct Blk91CFC {
    u8 _pad0[0x160];
    Spawn91CFC spawns[64]; /* 0x160: D_801E6748 */
    BActor actors[16];     /* 0xC60: D_801E7248 */
} Blk91CFC;
typedef struct Map91CFC {
    u8 recs[0x300];
    MapObj objs[0x80];
} Map91CFC;
typedef struct Fade91CFC {
    u8 _pad0[0x6A88];
    CVECTOR fade;
} Fade91CFC;
#define B91CFC ((Blk91CFC *)&D_801E65E8)
#define M91CFC ((Map91CFC *)&D_801E46D8_s)
#define F91CFC ((Fade91CFC *)&D_801B3D38)

#endif /* FDAT207_H */
