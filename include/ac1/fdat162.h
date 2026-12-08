/* AC1's fdat162.h, types and macros only (tools/ac1_types.py; generated, do not edit). */
#ifndef AC1_FDAT162_H
#define AC1_FDAT162_H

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

typedef struct Sub801C8580 {
    u8 _pad0[0x10];
    u8 unk10;
} Sub801C8580;

typedef struct Sub801C8580_38 {
    u8 _pad0[0x6];
    u8 unk6;
} Sub801C8580_38;

typedef struct Elem801C8580 {
    u8 _pad0[0x26];
    s16 unk26;
    u16 *unk28;
    Sub801C8580 *unk2C;
    u8 _pad30[0x8];
    Sub801C8580_38 *unk38;
    u8 _pad3C[0x4];
} Elem801C8580;

/* @externs */

/* @externs: GTE render paths (fork) */

#endif /* AC1_FDAT162_H */
