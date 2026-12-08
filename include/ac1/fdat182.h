/* AC1's fdat182.h, types and macros only (tools/ac1_types.py; generated, do not edit). */
#ifndef AC1_FDAT182_H
#define AC1_FDAT182_H

#include "common.h"

/* @types */
typedef struct Sub801C5550 {
    void (*unk0)();
    void (*unk4)();
} Sub801C5550;

typedef struct Obj801B8280 {
    u8 _pad0[0x2C];
    Sub801C5550 *unk2C;
} Obj801B8280;

typedef struct Obj801B82DC {
    u8 _pad0[0x14];
    Sub801C5550 *unk14;
} Obj801B82DC;

typedef struct Obj801C7360 {
    u8 _pad0[0x8];
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 _padE[0x14];
    u16 unk22;
    u16 unk24;
    u16 unk26;
} Obj801C7360;

/* @externs */

/* @externs: GTE render paths (fork) */

#endif /* AC1_FDAT182_H */
/* FDAT_182's mission script block: two loader records, then the actors. */
typedef struct Scr8019B4F8 {
    MsnRec unk0[2];
    MsnActor unk58[2];
} Scr8019B4F8;
