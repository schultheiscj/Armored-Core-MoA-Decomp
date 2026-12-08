/* AC1's fdat070.h, types and macros only (tools/ac1_types.py; generated, do not edit). */
#ifndef AC1_FDAT070_H
#define AC1_FDAT070_H

#include "common.h"

/* @types */
typedef struct Sub801C5638 {
    void (*unk0)();
    void (*unk4)();
} Sub801C5638;

typedef struct Obj801C5638 {
    u8 _pad0[0x2C];
    Sub801C5638 *unk2C;
} Obj801C5638;

/* @externs */

/* @externs: GTE render paths (fork) */

#endif /* AC1_FDAT070_H */
