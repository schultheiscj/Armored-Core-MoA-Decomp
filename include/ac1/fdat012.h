/* AC1's fdat012.h, types and macros only (tools/ac1_types.py; generated, do not edit). */
#ifndef AC1_FDAT012_H
#define AC1_FDAT012_H

#include "common.h"

/* @types */
typedef struct Sub801C4C94 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Sub801C4C94;

typedef struct Sub801C4D98 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 _pad3[0x7];
    s16 unkA;
} Sub801C4D98;

typedef struct Sub801C4E00 {
    u8 _pad0[0x1C];
    u16 unk1C;
    u8 _pad1E[0x2];
    u8 unk20;
} Sub801C4E00;

typedef struct Obj801C52B8 {
    u8 _pad0[0x1F8];
    u16 unk1F8;
    u8 _pad1FA[0x1C];
    u16 unk216;
} Obj801C52B8;

typedef struct Sub801C52B8 {
    u8 _pad0[0x20];
    Obj801C52B8 *unk20;
} Sub801C52B8;

typedef struct Obj801C4C94 {
    Sub801C4E00 *unk0;
    u8 _pad4[0x4];
    Sub801C4C94 unk8;
    Sub801C4C94 unk10;
    u8 _pad18[0x1E];
    s16 unk36;
    u8 _pad38[0x4];
    u8 unk3C;
    u8 unk3D;
    u8 unk3E;
    u8 unk3F;
    u8 unk40;
    u8 unk41;
    u8 _pad42[0xE];
    void (*unk50)(struct Obj801C4C94 *, u8);
    void (*unk54)();
    void (*unk58)();
    void (*unk5C)();
    Sub801C52B8 *unk60;
    Sub801C4D98 unk64;
    u8 _pad70[0x8];
    s16 unk78;
    u8 _pad7A[0x2];
    s16 unk7C;
    u8 _pad7E[0x4E];
    Sub801C4C94 unkCC;
    u8 _padD4[0x2A];
    u16 unkFE;
    u8 _pad100[0x48];
    s16 unk148;
    u8 unk14A;
    u8 unk14B;
    u8 unk14C;
    u8 _pad14D[0xF];
    s32 unk15C;
} Obj801C4C94;

typedef struct Sub801C5B1C {
    void (*unk0)();
    void (*unk4)();
} Sub801C5B1C;

typedef struct Sub801C6EB0 {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u8 unk4;
    u8 unk5;
    u8 unk6;
} Sub801C6EB0;

typedef struct Obj801C5B1C {
    u8 _pad0[0x2C];
    Sub801C5B1C *unk2C;
    u8 _pad30[0x8];
    Sub801C6EB0 *unk38;
} Obj801C5B1C;

typedef struct Sub801C5F98 {
    void (*unk0)();
    void (*unk4)();
    s32 unk8;
} Sub801C5F98;

typedef struct Obj801C7120 {
    u8 _pad0[0x6];
    s16 unk6;
    u8 _pad8[0xC];
    Sub801C5F98 *unk14;
    u8 _pad18[0xA];
    u8 unk22;
    u8 _pad23;
    u16 unk24;
    u8 _pad26[0x4];
    u8 unk2A;
    u8 _pad2B;
    u16 unk2C;
} Obj801C7120;

typedef struct Elem801C7B90 {
    u8 unk0;
    u8 _pad1[0x2B];
} Elem801C7B90;

typedef struct Sub801C5FDC {
    void (*unk0)();
} Sub801C5FDC;

typedef struct Obj801C5F00 {
    u8 _pad0[0x6];
    s16 unk6;
    u8 _pad8[0xC];
    Sub801C5FDC *unk14;
    u8 _pad18[0x4];
    u16 unk1C;
    u8 _pad1E[0x4];
    u8 unk22;
    u8 unk23;
    u16 unk24;
} Obj801C5F00;

typedef struct Elem801C5F00 {
    u8 _pad0[0x2C];
    s32 unk2C;
    u8 _pad30[0x10];
} Elem801C5F00;

typedef struct Sub801A2828 {
    u8 _pad0[0xE];
    s16 unkE;
} Sub801A2828;

typedef struct Obj8019FB68 {
    u8 _pad0[0x2CC0];
    Sub801A2828 unk2CC0;
} Obj8019FB68;

typedef struct Obj8019F51C {
    u8 _pad0[0x20];
    void (*unk20[1])(Sub801A2828 *);
} Obj8019F51C;

typedef struct Elem801C52B8 {
    Sub801C4C94 unk0;
    Sub801C4C94 unk8;
    u8 _pad10[0xC];
    u16 unk1C;
    u8 _pad1E[0x16];
} Elem801C52B8;

typedef struct Elem801C6EB0 {
    u8 _pad0[0xC];
    s32 unkC;
} Elem801C6EB0;

/* @externs */

/* @externs: GTE render paths (fork) */

#endif /* AC1_FDAT012_H */
/* MsnHit with its first word read as a whole (func_801C51B8 returns it). */
typedef struct Hit801C51B8 {
    s32 unk0;
    u8 unk4[0xC];
    MsnVec unk10;
    MsnVec unk18;
    u8 unk20[0x10];
} Hit801C51B8;
