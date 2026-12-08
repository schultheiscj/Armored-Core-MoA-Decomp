/* AC1's fdat074.h, types and macros only (tools/ac1_types.py; generated, do not edit). */
#ifndef AC1_FDAT074_H
#define AC1_FDAT074_H

#include "common.h"

/* @types */
typedef struct Sub801C68D8 {
    void (*unk0)();
    void (*unk4)();
} Sub801C68D8;

typedef struct Sub801C60A8 {
    u8 _pad0[0x1C];
    u16 unk1C;
    u8 _pad1E[0x2];
    u8 unk20;
} Sub801C60A8;

typedef struct Obj801C5AF0 {
    Sub801C60A8 *unk0;
    u8 _pad4[0x28];
    Sub801C68D8 *unk2C;
    u8 _pad30[0x6];
    s16 unk36;
    u8 _pad38[0x7];
    u8 unk3F;
    u8 unk40;
    u8 unk41;
    u8 unk42;
    u8 _pad43[0x1];
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    u8 _pad4C[0x4];
    void (*unk50)();
    void (*unk54)();
    void (*unk58)();
    void (*unk5C)();
    u8 _pad60[0x1C];
    s16 unk7C;
    u8 _pad7E[0x7E];
    s16 unkFC;
    u8 unkFE;
    u8 _padFF[0x49];
    u16 unk148;
    u8 unk14A;
    u8 unk14B;
    u8 unk14C;
    u8 _pad14D[0xF];
    s32 unk15C;
    u8 _pad160[0x4];
    u16 unk164;
    u8 _pad166[0xA];
} Obj801C5AF0;

typedef struct Sub801C6B58 {
    void (*unk0)();
    void (*unk4)();
} Sub801C6B58;

typedef struct Obj801C6B58 {
    u8 _pad0[0x14];
    Sub801C6B58 *unk14;
} Obj801C6B58;

typedef struct Elem801C5F00 {
    u8 _pad0[0x6];
    s16 unk6;
    u8 _pad8[0x16];
    s16 unk1E;
    u8 _pad20[0xC];
    s32 unk2C;
    u8 _pad30[0x10];
} Elem801C5F00;

typedef struct Sub801C4C94 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Sub801C4C94;

/* @externs */

/* @externs: GTE render paths (fork) */

#endif /* AC1_FDAT074_H */
/* func_801C6FA0's local initializer (its constant is the last rodata word pair, which splat counts into its func_801C4D48). */
typedef struct Vec801C6FA0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Vec801C6FA0;
