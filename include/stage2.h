#ifndef STAGE2_H
#define STAGE2_H

/* Types shared by the small stage overlays fdat100-fdat197 (the stage overlays of fdat208-fdat211). */

#include "common.h"
#include "psyq_gte_types.h"

/* Two corners of an axis-aligned box (2-byte aligned: copies of it go through lwl/lwr) */
typedef struct StBox {
    SVECTOR a;
    SVECTOR b;
} StBox;

/* An actor as the triggers read it: its position at 8 */
typedef struct StActor {
    u8 _pad0[8];
    s16 x;
    s16 y;
    s16 z;
    s16 unkE;
    u8 _pad10[0x18];
    u16 unk28;             /* 0x28: width */
    u16 unk2A;             /* 0x2A: height */
} StActor;

/* A player record (the exe's 0x3A0-byte records at 0x80045198) as the triggers see it */
typedef struct StPlayer {
    u8 _pad0[8];
    u16 unk8;              /* flags: bit n set while the actor is inside trigger box n */
    u8 _padA[0x21E - 0xA];
    StBox box1;            /* 0x21E */
    StBox box2;            /* 0x22E */
    u8 _pad23E[0x250 - 0x23E];
    u32 unk250;            /* 0x250: flags; bit 20 set by the stage scripts for a player in state 1 */
    u8 _pad254[0x398 - 0x254];
    StActor *unk398;
    struct StCam *unk39C;  /* 0x39C: its camera */
} StPlayer;

/* A player's camera as the stage scripts see it (fdat211's D_801D0FC0) */
typedef struct StCam {
    u8 _pad0[8];
    u16 unk8;              /* 0x08: flags */
    u8 _padA[0x1E - 0xA];
    s16 unk1E;             /* 0x1E: clamped by the stage scripts */
} StCam;

/* A trigger object: its centre, then signed extents in units of 256 */
typedef struct StTrig {
    u16 x;
    u16 y;
    u16 z;
    u8 _pad6[0x22 - 6];
    u8 ext[6];             /* 0x22: min x, y, z, max x, y, z (signed) */
    u16 unk28;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    s8 unk2D;
    u8 unk2E;
} StTrig;

/* The same with a byte at 0x28 (the box triggers) */
typedef struct StTrigB {
    u16 x;
    u16 y;
    u16 z;
    u8 _pad6[0x22 - 6];
    u8 ext[6];
    u8 unk28;              /* the trigger's bit */
} StTrigB;

/* ---- Copies of the overlays area's types (include/overlay.h, `Ov` names there): the stage code of fdat207's
   overlays and of these units is the same code. OvTrig is StTrigDef here, OvActor StMActor. ---- */

typedef struct StVec {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} StVec;

/* An area's parameters (OvSwitch) */
typedef struct StSwitch {
    u16 unk0;          /* 0x00: a step's length */
    u16 unk2;          /* 0x02: the way out */
    u16 unk4;          /* 0x04: where it asks the player */
    u8 unk6;           /* 0x06: a hit's message instead of moving */
    u8 unk7;
    u8 unk8;           /* 0x08: the sound while it moves */
    u8 unk9;           /* 0x09: the sound when it stops */
    u8 unkA;           /* 0x0A: nonzero: the lift does not wait for the player */
    u8 unkB;           /* 0x0B: 1: hits do not move it */
} StSwitch;

/* An area's task (OvLift): a lift's state, or a trigger's handler */
typedef struct StLift {
    void (*unk0)();    /* 0x00: its step */
    s32 (*unk4)();     /* 0x04: its handler (area, message, ...) */
    s16 unk8;          /* 0x08: its step (x, y, z) */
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
    StVec unk22;
    u8 unk2A[0x2];
} StLift;

/* An area (OvArea): a 64-byte record of the program's area table */
typedef struct StArea {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;          /* 0x06: -1 for a free-standing area */
    s16 unk8;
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
    StLift *unk2C;     /* 0x2C: its task */
    s32 unk30;         /* 0x30: flags; 0x100: a lift at rest */
    s32 unk34;
    StSwitch *unk38;   /* 0x38: its parameters */
    u8 unk3C;
    u8 unk3D;
    u8 unk3E[0x2];
} StArea;

/* A trigger area's parameters (OvTrig) */
typedef struct StTrigDef {
    u16 unk0;          /* 0x00: frames left; 0xFFFF: done */
    u8 unk2;
    u8 unk3;
    u8 unk4;           /* 0x04: sound and its volume */
    u8 unk5;
    u8 unk6;           /* 0x06: func_80090934's arguments (unk6-unkB) */
    u8 unk7;
    u16 unk8;
    u8 unkA;
    u8 unkB;
    u8 unkC;           /* 0x0C: effect kind; 0x63: the area stays */
    u8 unkD;
    u16 unkE;
    u16 unk10;         /* 0x10: nonzero: the area takes the box unk14/unk1C and this as unk1E */
    s16 unk12;         /* 0x12: added to the score (unk24, or unk28 when negative) */
    StVec unk14;
    StVec unk1C;
} StTrigDef;

typedef struct StFxArg {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u8 unk4;
    u8 unk5[0x3];
} StFxArg;

typedef struct StBurstShape {
    u32 unk0 : 17;
    u32 unk11 : 10;
    u32 unk1B : 5;
} StBurstShape;

typedef struct StScore {
    u8 unk0[0x24];
    s32 unk24;
    s32 unk28;
} StScore;

typedef struct StTurn {
    s32 unk0;
    u16 unk4;
} StTurn;

typedef struct StMsgSrc {
    u8 unk0[0xC];
    s32 unkC;
} StMsgSrc;

/* A mission actor (OvActor, 0x178 bytes) */
typedef struct StMActor {
    void *unk0;
    void *unk4;
    StVec unk8;            /* 0x08: position */
    StVec unk10;           /* 0x10: angles */
    u8 _pad18[0x10];
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    s16 unk2E;
    u8 _pad30[0x6];
    u16 unk36;
    u16 unk38;
    u8 _pad3A[0xB];
    u8 unk45;
    u8 unk46;              /* the motion mode */
    u8 unk47;
    u8 unk48;
    u8 unk49;              /* 0xFF while alive */
    u8 unk4A;              /* the state passed to the callbacks */
    u8 unk4B;
    s16 unk4C;
    u8 _pad4E[0x2];
    struct StMActor *unk50;
    void (*unk54)();
    void (*unk58)();       /* state callback (actor, unk4A) */
    void (*unk5C)();       /* message callback (actor, message) */
    void (*unk60)();
    void (*unk64)();
    void *unk68;           /* its model instance */
    u8 unk6C[0x68];        /* its motion */
    StVec unkD4;
    u8 _padDC[0x18];
    u8 unkF4;
    u8 _padF5[0xF];
    u16 unk104;
    u8 unk106;
    u8 unk107;
    u8 _pad108[0x8];
    void *unk110;          /* its definition record */
    StVec unk114;
    StVec unk11C;
    u8 _pad124[0x6];
    s16 unk12A;
    s16 unk12C;
    s16 unk12E;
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
    u8 _pad13F[0x11];
    u16 unk150;
    u8 unk152;
    u8 unk153;
    u8 unk154;
    u8 unk155;
    u8 unk156[0x3];
    u8 _pad159[0xB];
    u32 unk164;
    u16 unk168;
    u16 unk16A;
    u16 unk16C;
    u8 _pad16E[0xA];
} StMActor;

/* ---- The zone objects' own code ---- */

/* A zone's task (func_80078830 in fdat208): its step, its handler, a timer */
typedef struct StTask {
    void (*unk0)();    /* 0x00: its step */
    void *unk4;        /* 0x04: its handler */
    s32 unk8;          /* 0x08: frames to the next tick */
    s32 unkC;
} StTask;

/* A hazard zone (AC1's MsnHazard): every unk28 frames it hurts an actor inside its box and throws sparks or debris */
typedef struct StHazard {
    u16 x;
    u16 y;
    u16 z;
    u8 _pad6[0xE];
    StTask *unk14;     /* 0x14: its task */
    u8 _pad18[0xA];
    u8 ext[6];         /* 0x22: box min x, y, z, max x, y, z (signed, units of 256) */
    u8 unk28;          /* 0x28: the period, in frames */
    u8 unk29;          /* 0x29: 0 sparks at a random point, 1 debris off the model */
    u16 unk2A;         /* 0x2A: the damage */
} StHazard;

/* A hit's arguments (AC1's MsnHitArg) */
typedef struct StHitArg {
    u8 unk0;           /* 0x00: kind */
    u8 _pad1;
    u16 unk2;          /* 0x02: damage */
    u8 unk4;
    u8 _pad5[0x3];
} StHitArg;

/* A model point (OvPoint, 0x20 bytes) */
typedef struct StPoint {
    s32 unk0;
    StVec unk4;
    u8 unkC[0x14];
} StPoint;

/* A particle effect (AC1's MsnEffect, 4 bytes further on from 0x14) */
typedef struct StFx {
    u16 unk0;          /* 0x00: position */
    u16 unk2;
    u16 unk4;
    u8 _pad6[0x10];
    s16 unk16;         /* 0x16: lifetime */
    void (*unk18)();   /* 0x18: its step */
    s16 unk1C;         /* 0x1C: velocity (8.8) */
    s16 unk1E;
    s16 unk20;
    u16 unk22;         /* 0x22: unk2A's rate */
    u16 unk24;         /* 0x24: acceleration */
    u16 unk26;
    u16 unk28;
    s16 unk2A;
    u8 unk2C;          /* 0x2C: spin rates of unkBC-unkBE */
    u8 unk2D;
    u8 unk2E;
    u8 _pad2F[0x8D];
    u8 unkBC;          /* 0xBC: angles */
    u8 unkBD;
    u8 unkBE;
    u8 _padBF[0x3];
    s16 unkC2;         /* 0xC2: size (unk2A >> 4) */
    s16 unkC4;
} StFx;

/* A zone area's parameters (StArea.unk38 of the areas func_80099778 in fdat170 tests) */
typedef struct StZoneParm {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    s8 unk5;
    u8 unk6;
} StZoneParm;

/* The render block (fdat208's D_8019D4F0; fdat210's and fdat211's sit at the same offset) as the stage code sees
   it: a bit per area of the area table, set while the area is drawn */
typedef struct StVis {
    u8 _pad0[0x6598];
    u32 unk6598[1];    /* 0x6598 */
} StVis;

/* The same in fdat209 (D_801A2568) */
typedef struct StVis1 {
    u8 _pad0[0x6710];
    u32 unk6710[1];    /* 0x6710 */
} StVis1;

/* A waypoint of the stage's node graph (OvNode, AC1's MsnNode, 0x34 bytes) */
typedef struct StNode {
    s16 unk0;          /* 0x00: position */
    s16 unk2;
    s16 unk4;
    s16 unk6;          /* 0x06: its area kind */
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
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
    u8 unk2F;
    u8 unk30[0x4];
} StNode;

/* An area kind (OvKind, 0x18 bytes) */
typedef struct StKind {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    s16 unk6;
    u16 unk8[8];
} StKind;

/* The area kinds and the node graph, one block (OvGraph; fdat208's D_801CD9E0, nodes at D_801CDCE0) */
typedef struct StGraph {
    StKind unk0[0x20];
    StNode unk300[0x80];
} StGraph;

/* A mine's or drone's task (AC1's MsnMineTask) */
typedef struct StMineTask {
    void (*unk0)();    /* 0x00: its step */
    s32 (*unk4)();     /* 0x04: its hit callback */
    u8 unk8;           /* 0x08: frames */
    u8 unk9;           /* 0x09: triggered */
    u8 unkA[0x2];
    StNode *unkC;      /* 0x0C: a drone's node; a mine's radius squared / 16 */
} StMineTask;

/* A mine, spinner or drone (AC1's MsnMine) */
typedef struct StMine {
    s16 unk0;          /* 0x00: position */
    s16 unk2;
    s16 unk4;
    s16 unk6;          /* 0x06: its node kind (-1: gone) */
    s16 unk8;          /* 0x08: rotation */
    s16 unkA;
    s16 unkC;
    u16 unkE;          /* 0x0E: its area (its bit in the render block's bitmap) */
    u8 unk10[0x4];
    StMineTask *unk14; /* 0x14: its task */
    u8 unk18[0x4];
    u16 unk1C;         /* 0x1C: flags; 0x4000 triggered, 0x8000 gone */
    u8 unk1E[0x2];
    u16 unk20;         /* 0x20: its height */
    u8 unk22;          /* 0x22: the node it turns into once triggered (0: none) */
    u8 unk23;          /* 0x23: kind: 1 spinner, 2 drone, 3 mine */
    u8 unk24;          /* 0x24: its effect kind */
    u8 unk25;
    u16 unk26;
    u16 unk28;         /* 0x28: a drone's first node; a mine's radius */
    u16 unk2A;         /* 0x2A: a drone's speed */
    s16 unk2C;         /* 0x2C: its turn rate */
    u8 unk2E[0x6];
} StMine;

/* A hit's effect position (AC1's MsnFxPos) */
typedef struct StFxPos {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u8 unk4;
    u8 unk5[0x3];
    StVec unk8;
} StFxPos;

/* A shot as a hit callback is handed it (OvShot) */
typedef struct StShot {
    u8 unk0[0x2];
    u16 unk2;
    u8 unk4;
    u8 unk5[0x3];
} StShot;

/* An explosion func_8008C958 (fdat208) starts */
typedef struct StBlast {
    u8 _pad0[0x10];
    u8 unk10;
    u8 _pad11[0xAD];
    s16 unkBE;
    s16 unkC0;
    s16 unkC2;
} StBlast;

/* The battle program's world block (fdat208's D_801CF8F8): the actors at 0xB0 (D_801CF9A8) */
typedef struct StWorld {
    u8 _pad0[0xB0];
    StMActor unkB0[2];
} StWorld;

/* A push zone (fdat190's func_800992A4): every unk28 frames it pushes along its facing */
typedef struct StVent {
    u16 x;
    u16 y;
    u16 z;
    u8 _pad6[2];
    StVec unk8;        /* 0x08: its facing */
    u8 _pad10[4];
    StTask *unk14;     /* 0x14: its task */
    u8 _pad18[0xA];
    u8 unk22;          /* 0x22: kind: 1 and 3 push */
    u8 _pad23;
    u16 unk24;         /* 0x24: strength (4.12) */
    u8 _pad26[2];
    u8 unk28;          /* 0x28: the period, in frames */
    u8 unk29;
    u16 unk2A;
} StVent;

/* A moving area's parameters (fdat175's movers: StArea.unk38) */
typedef struct StMoverDef {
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
    StVec unk18;
    StVec unk20;
    u8 unk28;          /* 0x28: moves by func_800776EC (nonzero) or func_80077B9C */
} StMoverDef;

/* A moving area's task */
typedef struct StMover {
    void (*unk0)();    /* 0x00: its step */
    s32 (*unk4)();     /* 0x04: its handler */
    StVec unk8;        /* 0x08: this frame's step */
    StVec unk10;       /* 0x10: where it started */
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
} StMover;

#endif /* STAGE2_H */
