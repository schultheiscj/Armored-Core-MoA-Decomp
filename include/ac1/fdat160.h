/* AC1's fdat160.h, types and macros only (tools/ac1_types.py; generated, do not edit). */
#ifndef AC1_FDAT160_H
#define AC1_FDAT160_H

#include "common.h"

/* @types */
typedef struct Sub801C5550 {
    void (*unk0)();
    void (*unk4)();
    u8 unk8;
    u8 unk9;
    u8 _padA[0x2];
    u32 unkC;
} Sub801C5550;

typedef struct Obj801B82DC {
    u8 _pad0[0x14];
    Sub801C5550 *unk14;
    u8 _pad18[0xB];
    u8 unk23;
    u8 _pad24[0x4];
    u16 unk28;
    u8 _pad2A[0x2];
} Obj801B82DC;

typedef struct Obj801C6870 {
    u8 _pad0[0xA];
    u16 unkA;
} Obj801C6870;

typedef struct Elem801C8BA8 {
    u8 _pad0[0x34];
} Elem801C8BA8;

/* @externs */

/* @externs: GTE render paths (fork) */

#endif /* AC1_FDAT160_H */
