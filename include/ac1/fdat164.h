/* AC1's fdat164.h, types and macros only (tools/ac1_types.py; generated, do not edit). */
#ifndef AC1_FDAT164_H
#define AC1_FDAT164_H

#include "common.h"

/* @types */
typedef struct Sub801C5550 {
    void (*unk0)();
    void (*unk4)();
} Sub801C5550;

typedef struct Obj801B82DC {
    u8 _pad0[0x14];
    Sub801C5550 *unk14;
} Obj801B82DC;

typedef struct Sub801C8DCC {
    u8 _pad0[0x8];
    u16 unk8;
} Sub801C8DCC;

/* @externs */

/* @externs: GTE render paths (fork) */

#endif /* AC1_FDAT164_H */
