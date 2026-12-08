/* Types shared by the 21 arena overlays (fdat000-fdat095, every 5th, and fdat200), loaded at 0x800A0DD0 beside a
   battle program. Every overlay header includes this; names carry an `Ov` prefix so they never meet AC1's per-mission
   type names (include/ac1/<unit>.h). The actor is AC1's MsnActor (include/ac1/mission.h) grown by 8 bytes ahead of
   0x3C (fields from AC1's 0x44 on sit 8 higher, AC1's 0x3C-0x42 sit 9 higher). */
#ifndef OVERLAY_H
#define OVERLAY_H

#include "common.h"

/* a matched function whose retail jump table ends in a zero pad word is followed by JTBL_PAD() */
#ifndef JTBL_PAD
#define JTBL_PAD() __asm__(".section .rodata\n\t.word 0\n.section .text")
#endif

typedef struct OvVec {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} OvVec;

/* A waypoint of the arena's node graph (D_801E49D8, AC1's MsnNode): position, area and two links. */
typedef struct OvNode {
    s16 unk0;          /* 0x00: position */
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u16 unkE;
    void *unk10;
    u8 unk14[0x8];
    u16 unk1C;
    u8 unk1E[0x4];
    s8 unk22;
    s8 unk23;
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    u8 unk28;          /* 0x28: linked node (0: none) */
    u8 unk29;          /* 0x29: second link (0: none) */
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    u8 unk30[0x4];
} OvNode;

/* A lift's (an area task's) state (AC1's MsnLift), from func_80077D28; its step at 0, its handler at 4. */
typedef struct OvLift {
    void (*unk0)();    /* 0x00: its step */
    s32 (*unk4)();     /* 0x04: its handler (area, message, ...) */
    s16 unk8;          /* 0x08: its step (x, y, z): a turn's arguments, or unkA the speed */
    s16 unkA;
    s16 unkC;
    u8 unkE[0x2];
    u8 unk10;          /* 0x10: state: 1, 4 moving out, 2, 10 moving back, 3 waiting, 0 at rest */
    u8 unk11;          /* 0x11: steps taken */
    u8 unk12;          /* 0x12: steps out; the timer's reload */
    u8 unk13;
    u8 unk14[0x2];
    s16 unk16;
    s16 unk18;
    u16 unk1A;
    s16 unk1C;
    u16 unk1E;
    u16 unk20;
    OvVec unk22;
    u8 unk2A[0x2];
} OvLift;

/* The turn record a lift hands func_80013C18 (D_800A87E8 in fdat000). */
typedef struct OvTurn {
    s32 unk0;
    u16 unk4;
} OvTurn;

/* An area's parameters (unk38; AC1's MsnSwitch, MOA adds unkB). */
typedef struct OvSwitch {
    u16 unk0;          /* 0x00: a step's length */
    u16 unk2;          /* 0x02: the way out */
    u16 unk4;          /* 0x04: where it asks the player */
    u8 unk6;           /* 0x06: a hit's message (func_80058B1C) instead of moving */
    u8 unk7;
    u8 unk8;           /* 0x08: the sound while it moves */
    u8 unk9;           /* 0x09: the sound when it stops */
    u8 unkA;           /* 0x0A: nonzero: the lift does not wait for the player */
    u8 unkB;           /* 0x0B: 1: hits do not move it */
} OvSwitch;

/* A message's sender as a hit hands it (a lift's handler reads its kind at unkC). */
typedef struct OvMsgSrc {
    u8 unk0[0xC];
    s32 unkC;
} OvMsgSrc;

/* A timed trigger's parameters (an area's unk38 for its handler; AC1's MsnTrig, MOA adds unk10-unk23). */
typedef struct OvTrig {
    u16 unk0;          /* 0x00: frames left; 0xFFFF: done */
    u8 unk2;           /* 0x02: func_8008D56C's kind */
    u8 unk3;           /* 0x03: the burst's size (func_8008CBC0) */
    u8 unk4;           /* 0x04: sound (func_80052F78) and its volume */
    u8 unk5;
    u8 unk6;           /* 0x06: func_80090934's arguments (unk6-unkB) */
    u8 unk7;
    u16 unk8;
    u8 unkA;
    u8 unkB;
    u8 unkC;           /* 0x0C: effect kind (func_8008D914); 0x63: the area stays */
    u8 unkD;
    u16 unkE;
    u16 unk10;         /* 0x10: nonzero: the area takes the box unk14/unk1C and this as unk1E */
    s16 unk12;         /* 0x12: added to the score (D_801F8E70.unk24, or unk28 when negative) */
    OvVec unk14;
    OvVec unk1C;
} OvTrig;

/* An effect's arguments (AC1's MsnFxArg). */
typedef struct OvFxArg {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u8 unk4;
    u8 unk5[0x3];
} OvFxArg;

/* A burst's shape word (func_8008CBC0's fifth argument): bits 17-26 its size. */
typedef struct OvBurstShape {
    u32 unk0 : 17;
    u32 unk11 : 10;
    u32 unk1B : 5;
} OvBurstShape;

/* The battle program's score block (D_801F8E70). */
typedef struct OvScore {
    u8 unk0[0xE];
    u16 unkE;          /* 0x0E: D_801F8E7E, a frame count (fdat000's cut) */
    u8 _pad10[0x14];
    s32 unk24;
    s32 unk28;
} OvScore;

/* A zone (AC1's MsnZone): a position, a task at 0x14, a box (the corners x256 from the position) and its settings. */
typedef struct OvZone {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 unk8[0xC];
    struct OvLift *unk14; /* 0x14: its task */
    u8 unk18[0xA];
    s8 unk22;          /* 0x22-0x27: the box's corners, x256 */
    s8 unk23;
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    u16 unk28;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    s8 unk2D;
    u8 unk2E;
    u8 unk2F;
} OvZone;

typedef struct OvBox {
    OvVec unk0;
    OvVec unk8;
} OvBox;

/* A box trigger (stage2's StTrigB): its centre, its box's corners x256 (signed) and its bit. */
typedef struct OvTrigBox {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 _pad6[0x1C];
    s8 unk22;          /* 0x22-0x27: min x, y, z, max x, y, z */
    s8 unk23;
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    u8 unk28;          /* 0x28: the trigger's bit */
} OvTrigBox;

/* The exe's player record (0x80045198, 0x3A0 bytes; stage2's StPlayer) as the overlays see it. */
typedef struct OvPlayer {
    u16 unk0;          /* 0x00: the pad: held */
    u16 unk2;          /* 0x02: held last frame */
    u16 unk4;          /* 0x04: held (a copy) */
    u16 unk6;          /* 0x06: unk4 last frame */
    u16 unk8;          /* 0x08: bit n set while the player is inside trigger box n */
    u8 _padA[0x214];
    OvBox unk21E;      /* 0x21E: trigger box 1 */
    OvBox unk22E;      /* 0x22E: trigger box 2 */
    u8 _pad23E[0x50];
    u16 unk28E;        /* 0x28E-0x2A4: the pad bits of the moves (fdat000's cut presses them) */
    u16 unk290;
    u16 unk292;
    u16 unk294;
    u8 _pad296[0xA];
    u16 unk2A0;
    u8 _pad2A2[0x2];
    u16 unk2A4;
    u8 _pad2A6[0x3E];
    u8 unk2E4;         /* 0x2E4, 0x322, 0x360: flag bytes of three rows (0x3E apart); bit 7 cleared by fdat000's script */
    u8 _pad2E5[0x3D];
    u8 unk322;
    u8 _pad323[0x3D];
    u8 unk360;
} OvPlayer;

/* An entry of the message ring (the battle program's Elem80052338): unk10 the text it shows. */
typedef struct OvMsg {
    u8 _pad0[0x10];
    s32 unk10;
} OvMsg;

/* The battle program's message ring (D_800AE5D8, its Sub800AE5D8): unkA4 the entry on screen; unkB0 the text table
   (halfword offsets from &unkB0, func_80058B1C). */
typedef struct OvMsgRing {
    u8 _pad0[0xA4];
    OvMsg *unkA4;
    u8 _padA8[0x8];
    u16 *unkB0;
} OvMsgRing;

/* What D_801D435C (and fdat080's D_801D00DC, fdat045's D_801D251C/D_801D2528) point to: the scripts wait on unk10. */
typedef struct OvGate {
    u8 _pad0[0x6];
    u8 unk6;           /* 0x06: cleared by fdat045's script */
    u8 _pad7[0x9];
    u8 unk10;
} OvGate;

/* A switch panel or target (a map object; AC1's MsnPanel). */
typedef struct OvPanel {
    s16 unk0;          /* 0x00: position */
    s16 unk2;
    s16 unk4;
    s16 unk6;          /* 0x06: its node kind (-1: gone) */
    u8 unk8[0x6];
    u16 unkE;          /* 0x0E: its bit in the visibility bitmap */
    u8 unk10[0x4];
    struct OvLift *unk14; /* 0x14: its task */
    u8 unk18[0x4];
    u16 unk1C;         /* 0x1C: flags */
    u8 unk1E[0x2];
    u16 unk20;         /* 0x20: its height */
    u8 unk22;          /* 0x22-0x27: the event func_80090934 runs when it is used */
    u8 unk23;
    u16 unk24;
    u8 unk26;
    u8 unk27;
    u8 unk28;          /* 0x28: kind (2: a target with a second event) */
    u8 unk29;
    u8 unk2A;          /* 0x2A-0x2F: the second event */
    u8 unk2B;
    u16 unk2C;
    u8 unk2E;
    u8 unk2F;
} OvPanel;

/* A mine, drone or spinner (a map object; AC1's MsnMine). */
typedef struct OvMine {
    s16 unk0;          /* 0x00: position */
    s16 unk2;
    s16 unk4;
    s16 unk6;          /* 0x06: its node kind (-1: gone) */
    s16 unk8;          /* 0x08: rotation */
    s16 unkA;
    s16 unkC;
    u16 unkE;          /* 0x0E: its bit in the visibility bitmap */
    u8 unk10[0x4];
    struct OvMineTask *unk14; /* 0x14: its task */
    u8 unk18[0x4];
    u16 unk1C;         /* 0x1C: flags; 0x4000 triggered, 0x8000 gone */
    u8 unk1E[0x2];
    u16 unk20;         /* 0x20: its height */
    u8 unk22;          /* 0x22: the node it turns into once triggered (0: none) */
    u8 unk23;          /* 0x23: kind: 1 spinner, 2 drone, 3 mine */
    u8 unk24;          /* 0x24: its effect kind (func_8008D914) */
    u8 unk25;
    u16 unk26;
    u16 unk28;         /* 0x28: a drone's first node; a mine's radius */
    u16 unk2A;         /* 0x2A: a drone's speed */
    s16 unk2C;         /* 0x2C: its turn rate */
    u8 unk2E[0x6];
} OvMine;

/* A mine's task (AC1's MsnMineTask). */
typedef struct OvMineTask {
    void (*unk0)();    /* 0x00: its step */
    s32 (*unk4)();     /* 0x04: its hit callback */
    u8 unk8;           /* 0x08: frames */
    u8 unk9;           /* 0x09: triggered */
    u8 unkA[0x2];
    OvNode *unkC;      /* 0x0C: a drone's node; a mine's radius squared / 16 */
} OvMineTask;

/* An effect's arguments with its position (AC1's MsnFxPos). */
typedef struct OvFxPos {
    OvFxArg unk0;
    OvVec unk8;
} OvFxPos;

/* A sliding door's task (an area's unk2C, AC1's MsnDoor). */
typedef struct OvDoor {
    void (*unk0)();    /* 0x00: its step */
    s32 (*unk4)();     /* 0x04: its handler */
    s16 unk8;          /* 0x08: the step handed on (x, y, z): y is speed / 32, signed; MOA moves x and z along */
    s16 unkA;
    s16 unkC;
    u8 unkE[0x2];
    u8 unk10;          /* 0x10: which way it moves */
    u8 unk11;
    s16 unk12;         /* 0x12: its speed */
    s16 unk14;         /* 0x14: its acceleration */
    u16 unk16;         /* 0x16: its top speed */
    u16 unk18;         /* 0x18: the distance it starts to slow at */
    u16 unk1A;         /* 0x1A: frames blocked */
} OvDoor;

/* A sliding door's parameters (an area's unk38). */
typedef struct OvDoorArg {
    u16 unk0;          /* 0x00: its acceleration */
    s16 unk2;          /* 0x02: its low stop */
    s16 unk4;          /* 0x04: its high stop */
    u8 unk6;
    u8 unk7;           /* 0x07: the way it starts */
    u8 unk8;           /* 0x08: the sound while it moves */
    u8 unk9;           /* 0x09: the sound when it stops */
    u8 unkA;           /* 0x0A: its turn sound */
    u8 unkB;
    s16 unkC;          /* 0x0C: x and z at the low stop (unkC, unkE) and at the high stop (unk10, unk12) */
    s16 unkE;
    s16 unk10;
    s16 unk12;
} OvDoorArg;

/* An area (map object) record, 64 bytes (D_801CFAB0; AC1's MsnArea at D_801D0B68). */
typedef struct OvArea {
    s16 unk0;          /* 0x00: its run's low end (a moving area) */
    s16 unk2;
    s16 unk4;
    s16 unk6;          /* 0x06: -1 for a free-standing area */
    s16 unk8;          /* 0x08: its run's high end */
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;         /* 0x10: its position (unk10-unk14) */
    s16 unk12;
    s16 unk14;
    s16 unk16;         /* 0x16: its facing, in quarter turns */
    s16 unk18;         /* 0x18: its box's low corner (unk18-unk1C) */
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;         /* 0x20: its high corner (unk20-unk24) */
    s16 unk22;
    s16 unk24;
    s16 unk26;         /* 0x26: how many areas it moves together */
    u16 *unk28;        /* 0x28: their indices, its own first */
    OvLift *unk2C;     /* 0x2C: its task */
    s32 unk30;         /* 0x30: flags; 0x100: a lift at rest */
    s32 unk34;
    OvSwitch *unk38;   /* 0x38: its parameters */
    u8 unk3C;
    u8 unk3D;
    u8 unk3E[0x2];
} OvArea;

/* The area table's count (D_801DFAB0, just after the table D_801CFAB0). */
typedef struct OvAreaInfo {
    s32 unk0;
    s32 unk4;          /* 0x04: the areas in use */
} OvAreaInfo;

/* A key of fdat030's moving area's path (0x12 bytes): its velocity, the velocity's change a frame, its frames (-1 ends
   the path). */
typedef struct OvPathKey {
    OvVec unk0;
    OvVec unk8;
    s16 unk10;
} OvPathKey;

/* A path's state (fdat030 D_800AD8C0): the current key, its frames left, the velocity. */
typedef struct OvPath {
    OvPathKey *unk0;
    s32 unk4;
    OvVec unk8;
} OvPath;

/* An area kind (AC1's MsnKind, 0x18 bytes). */
typedef struct OvKind {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    s16 unk6;          /* 0x06: 0xF8 marks the kind whose nodes func_800A2DB8 may pick */
    u16 unk8[8];
} OvKind;

/* The arena's area kinds and node graph, one block (D_801E46D8): code that reads both addresses the nodes from the
   kinds' base (D_801E49D8 = unk300). */
typedef struct OvGraph {
    OvKind unk0[0x20];
    OvNode unk300[0x80];
} OvGraph;

/* AC1's MsnMotion (0x68 bytes) */
typedef struct OvMotion {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u16 unk6;
    u16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    u8 unk1A[0x6];
    s16 unk20;         /* 0x20, 0x28, 0x30: cleared with the actor's restart (fdat030's lift kind) */
    u8 _pad22[0x6];
    s16 unk28;
    u8 _pad2A[0x6];
    s16 unk30;
    u8 _pad32[0x36];
} OvMotion;

/* An attack record func_800A3BC4 is handed (AC1's MsnAttack). */
typedef struct OvAttack {
    u16 unk0;
    u16 unk2;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9[0x2];
    s8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
    s16 unk12;
    u16 unk14;
    s16 unk16;
    u16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    u16 unk24;
    u8 unk26;
    u8 unk27;
} OvAttack;

/* A cast's result (AC1's MsnHit). */
typedef struct OvHit {
    u8 unk0[0x10];
    OvVec unk10;       /* 0x10: the hit point; unk10.unk6 bit 1 = hit */
    OvVec unk18;
    u8 unk20[0x10];
} OvHit;

/* A bot's spawn record (OvActor.unk0 of a bot, AC1's MsnBotDef). */
typedef struct OvBotDef {
    u8 unk0[0x1C];
    u16 unk1C;         /* 0x1C: the burst's func_8007D774 arguments */
    u16 unk1E;         /* 0x1E: the snipe's */
    u8 unk20;
    u8 unk21;
    u8 unk22[0x2];
    u8 unk24;
} OvBotDef;

/* A bot's fields from OvActor 0x104 on (a bot is an OvActor whose 0x104 and 0x110-0x11F hold these; reached as
   (OvBotVars *)&actor->unk104): its row (the burst's sides), and where the arena actors keep their OvDef, the bot kind
   alternates its muzzle point in the byte at 0x110; the sniper kind counts down to its snipe there (unk110.w), then the
   snipe's shots (unk114), and keeps its stance (unk118: 1 crouched) and the stance's timer (unk11C). */
typedef struct OvBotVars {
    u8 unk104;
    u8 _pad105[0xB];
    union {
        s32 w;
        u8 b;
    } unk110;
    u32 unk114;
    s32 unk118;
    u32 unk11C;
} OvBotVars;

/* A bot's muzzle (func_8007A1BC's marker and point; AC1's MsnMuzzle). */
typedef struct OvMuzzle {
    u8 unk0;
    u8 unk1;
    u16 unk2;
} OvMuzzle;

/* The shot that hit an actor, as its hit callback (OvActor.unk64) is handed it (AC1's MsnShot). */
typedef struct OvShot {
    u8 unk0[0x2];
    u16 unk2;
    u8 unk4;           /* 0x04: the shot's kind (0: no knock-back) */
    u8 unk5[0x3];
} OvShot;

/* A point of a model func_8005C5A0 fills (0x20 bytes). */
typedef struct OvPoint {
    s32 unk0;
    OvVec unk4;
    u8 unkC[0x14];
} OvPoint;

/* A colour (CVECTOR). */
typedef struct OvRgb {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} OvRgb;

/* A blast's damage (AC1's Hit, 6 bytes): bits 4-5 of unk0 its kind, unk2 the damage, unk4 scaled with it. */
typedef struct OvDmg {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u8 unk4;
    u8 unk5;
} OvDmg;

/* fdat020's shock wave: a kind-4 effect (tick func_800A34E0) that grows and damages what it reaches (func_800A3344). */
typedef struct OvEffWave {
    OvVec unk0;        /* 0x00: position */
    struct OvActor *unk8; /* 0x08: its owner */
    u8 _padC[0xA];
    s16 unk16;         /* 0x16: life */
    void (*unk18)();   /* 0x18: its tick */
    OvDmg unk1C;       /* 0x1C: its damage */
    u8 _pad22[0x2];
    s32 unk24;         /* 0x24: bits of the actors it has hit */
    u16 unk28;         /* 0x28: growth a tick */
    u16 unk2A;
    u16 unk2C;
    s16 unk2E;         /* 0x2E: its size last tick */
    u8 unk30;
    u8 _pad31[0x97];
    u16 unkC8;         /* 0xC8: its size */
    u16 unkCA;
    u16 unkCC;
} OvEffWave;

/* A shock wave's def (fdat020 D_800A9CB4). */
typedef struct OvWaveDef {
    s16 unk0;          /* 0x00: the effect's value */
    u16 unk2;          /* 0x02: its first size */
    u16 unk4;          /* 0x04: its first growth */
    u16 unk6;          /* 0x06: the growth's growth (three times a tick) */
    u16 unk8;          /* 0x08: life */
    OvRgb unkA;        /* 0x0A: colour */
    u16 unkE;
    u16 unk10;
    u8 _pad12[0x2];
    OvDmg unk14;       /* 0x14: damage */
    u8 _pad1A[0x2];
    s32 unk1C;         /* 0x1C: the flash at an actor it hits (func_8008CA14) */
    u32 unk20;         /* 0x20: the hit mark (func_8008D56C: 10 bits, 8 bits, 5 bits) */
} OvWaveDef;

/* fdat020's falling bomb: a kind-0 effect (tick func_800A3878) that flickers as it falls and sets off a shock wave
   where it lands. */
typedef struct OvEffBomb {
    OvVec unk0;        /* 0x00: position */
    u8 _pad8[0x6];
    s16 unkE;          /* 0x0E: its area */
    u8 _pad10[0x6];
    s16 unk16;         /* 0x16: life */
    void (*unk18)();   /* 0x18: its tick */
    u8 _pad1C[0xC];
    OvVec unk28;       /* 0x28: velocity */
    u8 _pad30[0x8C];
    OvVec unkBC;       /* 0xBC: its facing (the kind-0 body's) */
} OvEffBomb;

/* The falling bomb's def (fdat020 D_800A9C90). */
typedef struct OvBombDef {
    s32 unk0;
    s32 unk4;          /* 0x00, 0x04: its fall (func_8008AD24) */
    s32 unk8;          /* 0x08: its model in flight (func_8005CBD8) */
    s32 unkC;
} OvBombDef;

/* An effect object's head (the battle program's EffHead8008B934, AC1 fdat202's EffHead). */
typedef struct OvEffHead {
    OvVec unk0;        /* 0x00: position; unk6 is the slot's state */
    s32 unk8;          /* 0x08: its owner */
    s16 unkC;
    s16 unkE;          /* 0x0E: its area (func_8007438C unless given) */
    u8 unk10;          /* 0x10: kind */
    u8 unk11;
    u8 unk12;
    u8 _pad13[0x3];
    s16 unk16;         /* 0x16: life */
    void (*unk18)();   /* 0x18: its tick */
} OvEffHead;

/* A kind-0 effect's body (the battle program's EObj8008B9B8). */
typedef struct OvEff0 {
    u8 _pad0[0x10];
    u8 unk10;
    u8 _pad11[0xAB];
    OvVec unkBC;
    s16 unkC4;
    s16 unkC6;
    s16 unkC8;
    s16 unkCA;
    s16 unkCC;
    u8 _padCE[0x12];
    s32 unkE0;
} OvEff0;

/* A kind-4 effect's body: a value, two vectors and a colour (the battle program's EObj8008B9F8). */
typedef struct OvEff4 {
    u8 _pad0[0x10];
    u8 unk10;
    u8 _pad11[0x5];
    s16 unk16;         /* 0x16: life */
    void (*unk18)();   /* 0x18: its tick */
    u8 _pad1C[0x2];
    s16 unk1E;
    s16 unk20;         /* 0x20: fdat015's growing glow: the size it grows to, by unk22 a tick */
    s16 unk22;
    s16 unk24;
    s16 unk26;
    u8 _pad28[0x94];
    s16 unkBC;
    s16 unkBE;
    OvVec unkC0;
    OvVec unkC8;
    OvRgb unkD0;
} OvEff4;

/* fdat015's pulsing glow (a kind-4 effect): its size swings by unk20 a tick around unk1E, its colour shifts by
   unk22/unk24/unk26. */
typedef struct OvEffPulse {
    u8 _pad0[0x1E];
    s16 unk1E;
    s16 unk20;
    u8 unk22;
    u8 _pad23;
    u8 unk24;
    u8 _pad25;
    u8 unk26;
    u8 _pad27[0xA1];
    OvVec unkC8;
    OvRgb unkD0;
} OvEffPulse;

/* fdat015's moving glow (a kind-4 effect) that leaves growing glows (func_800A42DC) behind: velocity unk28,
   size growing to unk24 by unk26, the trail's value unk20 and life unk1E. */
typedef struct OvEffTrail {
    OvVec unk0;
    u8 _pad8[0x6];
    s16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    void (*unk18)();
    u8 _pad1C[0x2];
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    OvVec unk28;
    u8 _pad30[0x90];
    OvVec unkC0;
    OvVec unkC8;
    OvRgb unkD0;
} OvEffTrail;

/* Two words some actor kinds keep at 0x114 in place of the last hit point (a view: (OvSeek *)&a->unk114). */
typedef struct OvSeek {
    s32 unk0;          /* 0x114: -1 while it has no target in range */
    s32 unk4;          /* 0x118 */
} OvSeek;

/* A node that waits for a group to go (AC1's Obj801C5F00): kind 0 until none of its areas has a task, kind 1 until
   all of its nodes are gone; then it goes too. */
typedef struct OvGroup {
    u8 _pad0[0x6];
    s16 unk6;          /* 0x06: -1: gone */
    u8 _pad8[0xC];
    OvLift *unk14;     /* 0x14: its task */
    u8 _pad18[0x4];
    u16 unk1C;         /* 0x1C: flags; 0x8000 gone */
    u8 _pad1E[0x4];
    u8 unk22;          /* 0x22: kind */
    u8 unk23;          /* 0x23: how many areas or nodes */
    u16 unk24;         /* 0x24: the first */
} OvGroup;

/* fdat005's ten pending-effect slots (D_800AC1E4, 0x10 bytes each). */
typedef struct OvSlot {
    s16 unk0;          /* 0x00: in use */
    s16 unk2;
    OvVec unk4;        /* 0x04: where */
    s32 unkC;
} OvSlot;

/* The record an actor points to (OvActor.unk0), as far as the overlays read it. */
typedef struct OvRec {
    u8 _pad0[0x14];
    u16 unk14;         /* 0x14: flags */
} OvRec;

/* The battle program's block just below the overlay (0x800A0DB0): the kind procedures (also D_800A0DB4) and a vector at
   0x16 one arena turns around. */
typedef struct OvStage {
    u8 _pad0[0x4];
    struct OvKindProcs *unk4;
    u8 _pad8[0x4];
    s32 unkC;              /* 0x0C: flags (0x400: the player is no target) */
    u8 _pad10[0x2];
    u16 unk12;             /* 0x12: 0xFFFF while the battle has not started (D_800A0DC2) */
    u16 unk14;             /* 0x14: fdat070's script reads 1-3 and clears it */
    s16 unk16;
    s16 unk18;
    s16 unk1A;
} OvStage;

/* Four spawn record indices (a const block in an overlay's rodata, copied whole). */
typedef struct OvIdx4 {
    s32 unk0[4];
} OvIdx4;

/* A moving area's task (an area's unk2C; stage2's StMover). */
typedef struct OvMover {
    void (*unk0)();    /* 0x00: its step */
    s32 (*unk4)();     /* 0x04: its handler */
    OvVec unk8;        /* 0x08: this frame's step */
    OvVec unk10;       /* 0x10: where it started */
    s16 unk18;         /* 0x18: velocity */
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;         /* 0x20: the low end of its run */
    s16 unk22;
    s16 unk24;
    s16 unk26;         /* 0x26: the high end */
    s16 unk28;
    s16 unk2A;
} OvMover;

/* A moving area's parameters (an area's unk38; stage2's StMoverDef). */
typedef struct OvMoverDef {
    s16 unk0;          /* 0x00: top speed on each axis */
    s16 unk2;
    s16 unk4;
    s16 unk6;          /* 0x06: acceleration on each axis (its sign flips at the ends) */
    s16 unk8;
    s16 unkA;
    u16 unkC;          /* 0x0C: hit points (0xFFFF: done) */
    u16 unkE;          /* 0x0E: nonzero: the area takes the box unk18/unk20 and this as unk1E when destroyed */
    u8 unk10;
    u8 unk11;          /* 0x11: the burst's size */
    u8 unk12;          /* 0x12: sound and its volume */
    u8 unk13;
    u8 unk14;          /* 0x14: effect kind */
    u8 unk15;
    u16 unk16;
    OvVec unk18;
    OvVec unk20;
    u8 unk28;          /* 0x28: moves by func_800776EC (nonzero) or func_80077B9C */
} OvMoverDef;

/* An effect func_8008D0C4 starts. */
typedef struct OvFx {
    u8 unk0[0x10];
    u8 unk10;          /* 0x10: kind (5: smoke) */
    u8 unk11[0x5];
    s16 unk16;
    u8 unk18[0xA6];
    s16 unkBE;         /* 0xBE-0xC2: sizes */
    s16 unkC0;
    s16 unkC2;
} OvFx;

/* A hit's effect set, and an actor's death burst (0x24 bytes, AC1's BurstSpec; picked by OvDef.unk4B). */
typedef struct OvHitSet {
    union {
        s32 w;             /* 0x00: the sparks' spec (func_8008CBC0) */
        OvBurstShape b;    /* bits 17-26: the debris size */
    } unk0;
    s32 unk4;              /* 0x04: the countdown's small sparks (func_8008CA14) */
    s16 unk8;              /* 0x08: the growth effect (func_8008CCA4): its argument, row and scale (0: none) */
    s16 unkA;
    s16 unkC;
    s16 unkE;              /* 0x0E: how many sparks, and pieces of debris */
    s16 unk10;             /* 0x10: the burst's sound (func_80052D88), its volume and pan */
    u8 unk12;
    s8 unk13;
    s16 unk14[3];          /* 0x14: func_8008D56C's arguments */
    s16 unk1A;             /* 0x1A: the countdown's sound, every fourth frame */
    u8 unk1C;
    s8 unk1D;
    s16 unk1E[3];          /* 0x1E: func_8008D56C's arguments during the countdown */
} OvHitSet;

/* A random spread row (AC1's MsnSpread; D_80096858, by OvAttack.unk2 & 0xF). */
typedef struct OvSpread {
    u8 unk0;
    u8 unk1;
    u8 unk2[0x2];
    u16 unk4;          /* 0x04: the random spread on each axis (centred) */
    u16 unk6;
} OvSpread;

/* Two halfwords copied as one (2-aligned, so by lwl/lwr). */
typedef struct OvPair {
    s16 unk0;
    s16 unk2;
} OvPair;

/* A shot's launch record (AC1's MsnFire, 0x20 bytes). */
typedef struct OvFire {
    u16 unk0;          /* 0x00: the muzzle's marker, the attack's flags 0x8000, 0xFF00 */
    u16 unk2;          /* 0x02: the muzzle's point */
    s16 unk4;
    s16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    s16 unk10;
    OvPair unk12;
    u8 unk16[0x2];
    s32 unk18;
    s32 unk1C;
} OvFire;

/* A gun row (AC1's MsnGun, 28 bytes; D_80096740 by OvAttack.unk2 & 0xF). */
typedef struct OvGun {
    s32 unk0;
    s32 unk4;
    s16 unk8;          /* 0x08: the shot's speed */
    u8 unkA[0x2];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u8 unk14[0x4];
    OvPair unk18;
} OvGun;

/* The other weapon tables' rows as func_800A4628 reads them: the speed first (volleys D_80097F28, 40 bytes; missiles
   D_800981C8, 36; bolts D_80097DCC, 24). */
typedef struct OvVolley {
    s16 unk0;
    u8 unk2[0x26];
} OvVolley;

typedef struct OvMissile {
    s16 unk0;
    u8 unk2[0x22];
} OvMissile;

typedef struct OvBolt {
    s16 unk0;
    u8 unk2[0x16];
} OvBolt;

/* A cannon row (AC1's MsnCannon; D_800968B8 by OvAttack.unk2 & 0xF). */
typedef struct OvCannon {
    u16 unk0;          /* 0x00: shot speed */
    u16 unk2;          /* 0x02: recoil */
    u8 unk4;
    u8 unk5;           /* 0x05: the pause after a shot */
} OvCannon;

/* A model part's state (AC1's MsnPart, 0x7C bytes). */
typedef struct OvPart {
    u8 unk0[0x8];
    s16 unk8;
    u8 unkA[0x1C];
    u16 unk26;         /* 0x26: bit 0: spinning; bit 2: rotation still easing */
    u8 unk28[0x54];
} OvPart;

/* A model instance (AC1's MsnInst). */
typedef struct OvInst {
    u8 unk0[0xE];
    s16 unkE;          /* 0x0E: the aimed chain, -1 = none */
    u8 unk10[0x10];
    OvPart *unk20;     /* 0x20: its parts */
} OvInst;

/* A model's chain list: a header, then entries of the part index (AC1's MsnChain, 20 bytes). */
typedef struct OvChain {
    u16 unk0;
    s16 unk2[9];
} OvChain;

typedef struct OvModel {
    u8 unk0[0x8];
    s32 unk8;          /* 0x08: offset of its TMD (header 0xC bytes, object count at 8, then OvTmdObj) */
    u8 unkC[0x8];
    s32 unk14;         /* 0x14: offset of the chain offsets */
} OvModel;

/* A TMD object (0x1C bytes, the PlayStation format's layout; FDAT_201's TmdObjL in AC1). */
typedef struct OvTmdObj {
    OvVec *unk0;       /* 0x00: its vertices */
    u16 unk4;          /* 0x04: how many */
    u16 unk6;
    OvVec *unk8;       /* 0x08: its normals */
    u32 unkC;
    u32 *unk10;        /* 0x10: its primitives */
    u32 unk14;
    s32 unk18;         /* 0x18: scale */
} OvTmdObj;

/* The battle program's model table (D_801B3D38): models by kind + 0x80 at 0x11C. */
typedef struct OvModels {
    u8 unk0[0x11C];
    OvModel *unk11C[0x100];
    u8 _pad51C[0x652C];
    u32 unk6A48[0x10]; /* 0x6A48: the visibility bitmap (AC1's D_801AC860) */
    u8 unk6A88;        /* 0x6A88-0x6A8A: a colour the screen fades to (fdat020's blast) */
    u8 unk6A89;
    u8 unk6A8A;
    u8 unk6A8B;        /* 0x6A8B: 1 while it applies */
    u8 unk6A8C;        /* 0x6A8C: a flash's strength (fdat005/015's destruction: 0xFF, then 0x10 less a frame) */
    u8 _pad6A8D[0xDCB];
    OvVec unk7858;     /* 0x7858, 0x7860: the camera's two points (fdat035 copies them to D_801EAA28) */
    OvVec unk7860;
} OvModels;

/* A camera block (D_801EAA28): unk0 its mode, two points at 0x1C and 0x24. */
typedef struct OvCam {
    u8 unk0;
    u8 _pad1[0x7];
    u16 unk8;          /* 0x08: flags */
    u8 _padA[0x12];
    OvVec unk1C;
    OvVec unk24;
    s16 unk2C;         /* 0x2C, 0x2E: cleared by fdat095's cut */
    s16 unk2E;
} OvCam;

/* A key of a camera track (fdat065's cut: two tracks of eight, the eye and the target): unk0 how (1: set, 2: ease by
   >> unk4), unk1 relative to what (1: node unk2, 2: spawn record unk2's actor), unk6 its frames (-1: the track's end). */
typedef struct OvCamKey {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    s16 unk6;
    OvVec unk8;
} OvCamKey;

/* A burst (AC1's MsnBurst). */
typedef struct OvBurst {
    u16 unk0;
    u16 unk2;
    s16 unk4;
} OvBurst;

/* A range band of an actor's definition (OvDef.unkD8, AC1's MsnBand), 0x58 bytes: it is picked while the link is
   nearer than unk0 (unk4 for the band it is in) and kept at least unkC frames; the half (unkE) by unk8 picks the moves. */
typedef struct OvBandHalf {
    u8 unk0[0xC];      /* 0x00: each move's weight */
    u16 unkC[0xC];     /* 0x0C: how long each move is kept */
} OvBandHalf;

typedef struct OvBand {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u16 unkC;
    OvBandHalf unkE[2];
    u8 unk56[0x2];
} OvBand;

/* An actor's definition record (AC1's MsnDef). */
typedef struct OvDef {
    u8 unk0;
    u8 unk1[0x5];
    u8 unk6;
    u8 unk7[0x2];
    u8 unk9;
    u8 unkA[0x3];
    u8 unkD[0x9];
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u16 unk22;         /* 0x22: the motion's unkE when a landing starts */
    u16 unk24;
    u8 unk26[0x6];
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    u8 unk30;          /* 0x30: (kind, variant) pairs for func_8007DF0C */
    u8 unk31;
    u8 unk32;
    u8 unk33;
    u8 unk34[0x4];
    u16 unk38;         /* 0x38: the hit-mark bits OvActor.unk164 keeps */
    u8 unk3A;
    u8 unk3B;
    OvBurst unk3C;
    u16 unk42;         /* 0x42: bit 15: func_800A2354 strikes at the low 12 bits' range, else casts at the link */
    u16 unk44;
    u8 unk46;
    u8 unk47;
    u8 unk48;
    u8 unk49;
    u8 unk4A;
    u8 unk4B;          /* 0x4B: the hit sound's pick (func_800A5320) */
    u16 unk4C;         /* 0x4C: nonzero: it attacks */
    OvAttack unk4E[3]; /* 0x4E: its attacks, picked by OvActor.unk139 */
    u8 unkC6[0x2];
    u16 unkC8;         /* 0xC8: count of its range bands */
    u16 unkCA;         /* 0xCA: count of a band's moves */
    u16 unkCC;         /* 0xCC: count of the actions at unk397 */
    u8 unkCE;          /* 0xCE: the steer kind a message 8 hands func_8007B6FC */
    u8 unkCF[0x9];     /* 0xCF: each band's weight */
    OvBand unkD8[7];   /* 0xD8: its range bands (OvActor.unk4B) */
    u8 unk340[0x57];
    u8 unk397[0x21];   /* 0x397: the action of each pick (0: none), for func_800A342C */
    u8 unk3B8[12][0x21]; /* 0x3B8: each move's action weights */
} OvDef;

typedef struct OvActor {
    void *unk0;
    void *unk4;
    OvVec unk8;            /* 0x08: position */
    OvVec unk10;           /* 0x10: angles */
    OvVec unk18;
    OvVec unk20;           /* 0x20: last frame's position (fdat030's lift drives its dust by unk20 - unk8) */
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    s16 unk2E;
    s16 unk30;
    u16 unk32;
    u8 _pad34[0x2];
    u16 unk36;
    u16 unk38;             /* 0x38: bit 3: it dodges bursts */
    s16 unk3A;
    s16 unk3C;
    u8 _pad3E[0x4];
    u8 unk42;
    u8 _pad43[0x2];
    u8 unk45;              /* AC1 0x3C */
    u8 unk46;              /* AC1 0x3D: the motion mode (0xB0, ...) */
    u8 unk47;              /* AC1 0x3E: the burst's shots left */
    u8 unk48;              /* AC1 0x3F: the pause after a burst */
    u8 unk49;              /* AC1 0x40: 0xFF while alive */
    u8 unk4A;              /* AC1 0x41: the state passed to the callbacks */
    u8 unk4B;              /* AC1 0x42 */
    s16 unk4C;             /* AC1 0x44 */
    u8 _pad4E[0x2];
    struct OvActor *unk50; /* AC1 0x48: linked actor */
    void (*unk54)();       /* AC1 0x4C */
    void (*unk58)();       /* AC1 0x50: state callback (actor, unk4A) */
    void (*unk5C)();       /* AC1 0x54: message callback (actor, message) */
    void (*unk60)();
    void (*unk64)();
    OvInst *unk68;         /* AC1 0x60: its model instance */
    OvMotion unk6C;        /* AC1 0x64 */
    OvVec unkD4;           /* AC1 0xCC */
    u8 _padDC[0x8];
    u8 unkE4;
    u8 _padE5[0x3];
    s32 unkE8;
    u8 _padEC[0x8];
    u8 unkF4;              /* AC1 0xEC: the goal kind */
    u8 _padF5[0x3];
    s32 unkF8;
    u8 _padFC[0x8];
    u16 unk104;            /* AC1 0xFC */
    u8 unk106;
    u8 unk107;             /* AC1 0xFF */
    u8 unk108;
    u8 _pad109[0x7];
    OvDef *unk110;         /* AC1 0x108: its definition record */
    OvVec unk114;          /* AC1 0x10C: last hit point */
    OvVec unk11C;          /* AC1 0x114 */
    u8 _pad124[0x6];
    s16 unk12A;            /* AC1 0x122: eased speed */
    s16 unk12C;            /* AC1 0x124 */
    s16 unk12E;            /* AC1 0x126: the node steered to (-1: none) */
    s16 unk130;
    s16 unk132;
    s16 unk134;
    u16 unk136;
    u8 unk138;
    u8 unk139;
    u8 unk13A;
    u8 unk13B;
    u8 unk13C;
    u8 unk13D;
    u8 unk13E;
    u8 _pad13F[0xD];
    s32 unk14C;            /* AC1 0x144 */
    u16 unk150;            /* AC1 0x148 */
    u8 unk152;
    u8 unk153;
    u8 unk154;
    u8 unk155;
    u8 unk156[0x3];        /* AC1 0x14E: set 0xB4, 0xA0, 0x8C as a burst fires */
    u8 _pad159[0xB];
    u32 unk164;            /* AC1 0x15C: hit-mark bits */
    u16 unk168;            /* AC1 0x160: health (nonzero: no hit reaction sound) */
    u16 unk16A;            /* AC1 0x162: full health */
    u16 unk16C;            /* AC1 0x164 */
    u8 unk16E;
    u8 _pad16F;
    s32 unk170;
    s32 unk174;
} OvActor;                 /* 0x178 bytes: the actor table D_801E7248 holds 16 */

/* A spawn record (AC1's MsnRec, 44 bytes). */
typedef struct OvSpawn {
    u8 unk0;           /* 0x00: kind (1: an actor, 3: always met) */
    u8 unk1;           /* 0x01: the actor's slot */
    u16 unk2;
    s16 unk4[8];
    u16 unk14;         /* 0x14: flags */
    s16 unk16[11];
} OvSpawn;

/* The battle program's world state at 0x801E65E8 (as far as the overlays read it): the spawn records, then the actor
   table (D_801E7248 = unkC60). */
typedef struct OvWorld {
    u8 _pad0[0x160];
    OvSpawn unk160[0x40];
    OvActor unkC60[16];
    u8 _pad23E0[0x2008];
    u8 *unk43E8;           /* 0x43E8 (D_801EA9D0): the sound bank */
    s32 unk43EC;           /* 0x43EC: the frame counter */
    s32 unk43F0;           /* 0x43F0: set while func_8007AB64 probes the floor below an actor */
} OvWorld;

/* What a floor probe finds (func_8007302C, func_8007ABF0; AC1's MsnTarget). */
typedef struct OvTarget {
    void *unk0;
    OvArea *unk4;      /* 0x04: the area it stands on */
    u8 unk8[0x4];
    OvVec unkC;        /* 0x0C: unkC.unk2 its height */
    OvVec unk14;
} OvTarget;

/* A step of a carrier's path (16 bytes, AC1's MsnRideStep): unk8 frames easing climb, speed and the engine sound from
   the previous step's. */
typedef struct OvRideStep {
    s16 unk0;
    s16 unk2;          /* 0x02: climb per frame */
    s16 unk4;          /* 0x04: speed */
    s16 unk6;
    u16 unk8;          /* 0x08: frames */
    u8 unkA;           /* 0x0A: 0 carry the player, 1 lift it, 2 drop it, 9 leave once out of range */
    u8 unkB;           /* 0x0B: a message (0xFF: none) */
    u8 unkC;           /* 0x0C: the engine sound's volume and pan */
    u8 unkD;
    u8 unkE;           /* 0x0E: a sound on entering */
    u8 unkF;           /* 0x0F: the motion */
} OvRideStep;

/* The actor kinds' procedures (*D_800A0DB4, AC1's MsnKindProcs). */
typedef struct OvKindProcs {
    u8 unk0[0x20];
    void (*unk20[0x10])();
    void (*unk60[0x10])();
} OvKindProcs;

#endif /* OVERLAY_H */
