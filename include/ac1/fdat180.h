/* AC1's fdat180.h, types and macros only (tools/ac1_types.py; generated, do not edit). */
#ifndef AC1_FDAT180_H
#define AC1_FDAT180_H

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

typedef struct Obj801C6720 {
    u8 _pad0[0xA];
    u16 unkA;
} Obj801C6720;

/* @externs */

/* @externs: GTE render paths (fork) */

#endif /* AC1_FDAT180_H */
