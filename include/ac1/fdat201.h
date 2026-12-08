/* AC1's fdat201.h, types and macros only (tools/ac1_types.py; generated, do not edit). */
#ifndef AC1_FDAT201_H
#define AC1_FDAT201_H

#include "common.h"

/* @types */
typedef struct Obj8004DEB0 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    u8 _pad18[0x28];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x4];
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    u8 _pad64[0x8];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    struct Obj8004DEB0 *unk7C;
    void (*unk80)();
    u8 unk84;
    u8 unk85;
    u8 _pad86[0x2];
    u8 unk88;
    u8 unk89;
    u8 unk8A;
    u8 unk8B[6];
    u8 unk91;
    u8 _pad92[0x5];
    u8 unk97;
    struct Obj8004DEB0 *unk98;
    struct Obj8004DEB0 *unk9C;
    u8 _padA0[0x3];
    u8 unkA3;
    u8 unkA4;
    u8 _padA5[0x1];
    u16 unkA6;
    u16 unkA8;
    u8 unkAA;
    u8 unkAB;
    u8 _padAC[0x2];
    s8 unkAE;
    u8 _padAF[0x11];
    s32 unkC0;
    s32 unkC4;
    u8 _padC8[0x8];
} Obj8004DEB0;

typedef struct Sub8004E044 {
    u8 _pad0[0x7E];
    u8 unk7E;
} Sub8004E044;

typedef struct Obj8004E044 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x8];
    Sub8004E044 *unk80;
    u8 _pad84[0x14];
    Obj8004DEB0 *unk98;
} Obj8004E044;

typedef struct Obj8004F9D8 {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x72];
    void (*unk74)();
    u8 _pad78[0x4];
    s16 unk7C;
} Obj8004F9D8;

typedef struct Obj8004FF14 {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x72];
    void (*unk74)();
    u8 _pad78[0x4];
    u8 unk7C[4];
} Obj8004FF14;

typedef struct Obj800513F0 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Obj800513F0;

typedef struct Obj80051C20 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    s8 *unk7C;
    s8 *unk80;
} Obj80051C20;

typedef struct Sub8005552C {
    u8 _pad0[0x70];
    void (*unk70)();
    void (*unk74)();
    u8 _pad78[0x5];
    u8 unk7D;
    u8 _pad7E[0x1E];
    u8 unk9C;
} Sub8005552C;

typedef struct Obj8005552C {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x7A];
    Sub8005552C *unk7C;
    void (*unk80)();
} Obj8005552C;

typedef struct Obj80056FC4 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 *unk7C;
    u8 *unk80;
} Obj80056FC4;

typedef struct Obj8005DCDC {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x8E];
    u8 *unk90;
    u8 _pad94[0x2];
    u8 unk96;
} Obj8005DCDC;

typedef struct Obj8006AB34 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4D];
    u8 unkC5;
    u8 _padC6[0x2];
    u16 unkC8;
} Obj8006AB34;

typedef struct Obj8006B1E8 {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x7A];
    Obj8004DEB0 *unk7C;
    void (*unk80)();
    u8 _pad84[0x4];
    u32 *unk88;
} Obj8006B1E8;

typedef struct Elem8006FE38 {
    u8 _pad0[0xC];
} Elem8006FE38;

typedef struct Sub8006DCEC {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    Elem8006FE38 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 _pad7C[0x2];
    u16 unk7E;
    u16 unk80;
    u8 _pad82[0x2];
    struct Obj80068A20 *unk84;
} Sub8006DCEC;

typedef struct Obj8006DCEC {
    u8 _pad0[0x98];
    Sub8006DCEC *unk98;
} Obj8006DCEC;

typedef struct Sub8006FE38 {
    u8 _pad0[0x86];
    u8 unk86;
    u8 _pad87[0x5];
    u8 unk8C;
} Sub8006FE38;

typedef struct Obj8006FE38 {
    u8 _pad0[0xC];
    Elem8006FE38 *unkC;
    u8 _pad10[0x38];
    s32 unk48;
    u8 _pad4C[0x30];
    Sub8006FE38 *unk7C;
} Obj8006FE38;

typedef struct Obj800702A8 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 *unk7C;
    s16 unk80;
    s16 unk82;
} Obj800702A8;

typedef struct Obj80056EF4 {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x3];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    s8 unk10;
    u8 _pad11[0x3];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 *unk7C;
    u8 *unk80;
} Obj80056EF4;

typedef struct Obj800709D4 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    s32 unk7C;
    Obj80056EF4 *unk80;
    struct Obj800709D4 *unk84;
    u8 unk88;
    u8 _pad89[0x3];
} Obj800709D4;

typedef struct Obj8007281C {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 unk7C;
    u8 _pad7D[0x3];
} Obj8007281C;

typedef struct Sub80080080 {
    u8 _pad0[0x80];
    s8 unk80;
    u8 _pad81[0xB];
    u8 unk8C;
    u8 unk8D;
} Sub80080080;

typedef struct Obj80080080 {
    u8 _pad0[0x4C];
    s32 unk4C;
    u8 _pad50[0x2C];
    Sub80080080 *unk7C;
} Obj80080080;

typedef struct Elem80081260 {
    u8 unk0;
    u8 unk1;
} Elem80081260;

typedef struct Obj80081BEC {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x22];
    u8 unk9A;
    u8 unk9B;
} Obj80081BEC;

typedef struct Obj80090CEC {
    u8 _pad0[0x8A];
    s16 unk8A;
} Obj80090CEC;

typedef struct Obj800A2EB0 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0xC];
    u16 unk84;
} Obj800A2EB0;

typedef struct Obj800A3D30 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x27];
    u8 unk9F;
} Obj800A3D30;

typedef struct Obj800A5318 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x8];
    Obj8004DEB0 *unk80;
} Obj800A5318;

typedef struct Sub800A7A44 {
    u8 _pad0[0x8A];
    s8 unk8A;
} Sub800A7A44;

typedef struct Obj800A7A44 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    Sub800A7A44 *unk7C;
} Obj800A7A44;

typedef struct Obj800A8974 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 unk7C;
    u8 _pad7D[0x3];
    u8 unk80;
    u8 unk81;
} Obj800A8974;

typedef struct Obj800B1924 {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x7E];
    Obj8004DEB0 *unk80;
    void (*unk84)();
} Obj800B1924;

typedef struct Sub80068A20 {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 _pad9[0x1];
    u8 unkA;
    u8 _padB[0x1];
    s32 unkC;
    u8 unk10;
    u8 _pad11[0x1];
    u8 unk12;
    u8 unk13;
} Sub80068A20;

typedef struct Obj80068A20 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    Sub80068A20 unk7C;
    u8 _pad90[0x2];
    s16 unk92;
    s16 unk94;
    u8 unk96;
    u8 _pad97[0x1];
    struct Sub8006DCEC *unk98;
    struct Obj8006FC84 *unk9C;
    s32 unkA0;
    s32 unkA4;
    u8 _padA8[0x22];
    u8 unkCA;
    u8 _padCB[0x1];
} Obj80068A20;

typedef struct Obj8006FC84 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    Elem8006FE38 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u16 unk7C;
    u16 unk7E;
    struct Obj80068A20 *unk80;
} Obj8006FC84;

typedef struct Obj8004DF10 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x8];
    void (*unk80)();
    void (*unk84)();
    void (*unk88)();
    void (*unk8C)();
    void (*unk90)();
    void (*unk94)();
    u8 _pad98[0x8];
    Obj8004DEB0 *unkA0;
    Obj8004DEB0 *unkA4;
    u8 _padA8[0x6];
    s8 unkAE;
} Obj8004DF10;

typedef struct Obj80052334 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x8];
    s32 unk80;
    u8 _pad84[0x4];
    Obj8004DEB0 *unk88;
    Obj8004DEB0 *unk8C;
    u8 _pad90[0x8];
    s32 unk98;
    s32 unk9C;
    s8 unkA0;
    s8 unkA1;
} Obj80052334;

typedef struct Obj80053C98 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x2F];
    u8 unkA7;
} Obj80053C98;

typedef struct Obj8005D15C {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Obj8005D15C;

typedef struct Obj8005E23C {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    Obj8004DEB0 *unk7C;
    void (*unk80)();
    s16 unk84;
    u8 _pad86[0x2];
    u8 *unk88;
    s16 unk8C;
    u8 _pad8E[0x2];
    Obj80056EF4 *unk90;
} Obj8005E23C;

typedef struct Obj8005EAF8 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    Elem8006FE38 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    struct Obj80068A20 *unk7C;
    s16 unk80;
    u8 _pad82[0x2];
} Obj8005EAF8;

typedef struct Obj8007437C {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    s32 unk7C;
    s32 unk80;
} Obj8007437C;

typedef struct Obj8007F598 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x14];
    Obj8004DEB0 *unk8C[9];
} Obj8007F598;

typedef struct Obj8007FED0 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    Obj8004DEB0 *unk7C;
} Obj8007FED0;

typedef struct Obj80081010 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    void *unk7C;
} Obj80081010;

typedef struct Obj80082688 {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x72];
    void (*unk74)();
    u8 _pad78[0x4];
    Obj800709D4 *unk7C;
    void (*unk80)();
    u8 _pad84[0x4];
    u8 unk88;
} Obj80082688;

typedef struct Sub80082688 {
    u8 _pad0[0x7C];
    u8 unk7C;
} Sub80082688;

typedef struct Obj80083894 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 *unk7C;
    u8 *unk80;
} Obj80083894;

typedef struct Obj80088334 {
    u8 _pad0[0x1];
    s8 unk1;
    u8 _pad2[0x22];
    s16 unk24;
} Obj80088334;

typedef struct Obj8008AF0C {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
} Obj8008AF0C;

typedef struct Obj80095094 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 _pad3[0x2];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
} Obj80095094;

typedef struct Obj800A3088 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    Obj8004DEB0 *unk7C;
    Obj8004DEB0 *unk80;
    s16 unk84;
    s16 unk86;
    u8 _pad88[0x4];
    Obj8004DEB0 *unk8C;
    u8 _pad90[0xF];
    u8 unk9F;
} Obj800A3088;

typedef struct Obj800A3814 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    s32 unk7C;
} Obj800A3814;

typedef struct Obj800A7244 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0xC];
    s32 unk84;
} Obj800A7244;

typedef struct Obj800ACCC0 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    u8 unk7C;
    u8 unk7D;
    u8 _pad7E[0x5];
    u8 unk83;
} Obj800ACCC0;

typedef struct Obj800B26C8 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x1C];
    Obj80056FC4 *unk94;
    u8 unk98;
    u8 unk99;
    u8 _pad9A[0x2];
} Obj800B26C8;

typedef struct Obj800828BC {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0xC];
    Obj8004DEB0 *unk84;
    Obj8004DEB0 *unk88;
    Obj8004DEB0 *unk8C;
    Obj8004DEB0 *unk90;
    u8 _pad94[0x6]; /* fork: pad split into fields */
    u8 unk9A;
    u8 unk9B;
    u8 unk9C;
    u8 unk9D;
} Obj800828BC;

typedef struct Obj8008E70C {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 _pad7C[0x10];
    Obj8004DEB0 *unk8C;
    Obj8004DEB0 *unk90;
} Obj8008E70C;

typedef struct Obj800B2584 {
    u8 _pad0[0x7C];
    Obj8004DEB0 *unk7C;
    Obj8004DEB0 *unk80;
    Obj8004DEB0 *unk84;
    Obj8004DEB0 *unk88;
    Obj8004DEB0 *unk8C;
} Obj800B2584;

typedef struct Obj8009A658 {
    u8 _pad0[0x1];
    s8 unk1;
    u8 _pad2[0x22];
    s16 unk24;
} Obj8009A658;

typedef struct Obj8005D9E8 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    Obj80056EF4 *unk7C;
    Obj80056EF4 *unk80;
    Obj80056EF4 *unk84;
    s16 unk88;
    u8 _pad8A[0x2];
    u8 *unk8C;
    u8 _pad90[0x4];
    s16 unk94;
} Obj8005D9E8;

typedef struct Obj80080EB0 {
    u8 _pad0[0x8D];
    u8 unk8D;
} Obj80080EB0;

typedef struct Elem800B3010 {
    s32 unk0;
    u8 _pad4[0xC];
} Elem800B3010;

typedef struct Elem800B3168 {
    u8 *unk0;
    u8 _pad4[0xC];
} Elem800B3168;

typedef struct Obj800B4EBC {
    s32 unk0[16];
    s32 unk40[16];
    s32 unk80[32];
} Obj800B4EBC;

typedef struct Obj80051F24 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0xC];
    u8 *unk84;
    s16 unk88;
    u8 _pad8A[0x2];
    Obj80056EF4 *unk8C;
} Obj80051F24;

typedef struct Sub80053AB4 {
    u8 _pad0[0x26];
    u8 unk26;
    u8 _pad27[0x1];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
} Sub80053AB4;

typedef struct Obj80053AB4 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    Sub80053AB4 unk7C;
} Obj80053AB4;

typedef struct Elem80053AB4 {
    u32 unk0;
    u8 _pad4[0x888];
} Elem80053AB4;

typedef struct Sub8005E040 {
    Obj8004DEB0 *unk0;
    void (*unk4)();
    s16 unk8;
    u8 _padA[0x2];
    u8 *unkC;
    s16 unk10;
    u8 _pad12[0x2];
    Obj80056EF4 *unk14;
} Sub8005E040;

typedef struct Elem8006F708 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Elem8006F708;

typedef struct Obj800701D4 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 *unk7C;
    s16 unk80;
} Obj800701D4;

typedef struct Obj800703D0 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 _pad3[0x2];
    u8 unk5;
    u8 _pad6[0xE];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    Obj80068A20 *unk7C;
} Obj800703D0;

typedef struct Obj800A3EBC {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x72];
    void (*unk74)();
    u8 _pad78[0x24];
    u8 unk9C;
} Obj800A3EBC;

typedef struct Obj800ADC4C {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 _pad7C[0xC];
    s16 unk88;
    u8 _pad8A[0x2];
    s32 unk8C;
    u8 *unk90;
    s16 unk94;
    u8 _pad96[0x1];
    u8 unk97;
} Obj800ADC4C;

typedef struct Obj80051138 {
    u8 unk0[4];
    s32 unk4;
    u8 unk8[0x10];
} Obj80051138;

typedef struct Obj80068E14 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x14];
    u8 unk8C;
    u8 unk8D;
    u8 _pad8E[0x2];
    u8 unk90[1];
} Obj80068E14;

typedef struct Obj800B1B08 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x11];
    u8 unk89;
} Obj800B1B08;

typedef struct Elem8008F08C_2C {
    s32 unk0;
    u8 _pad4[0x28];
} Elem8008F08C_2C;

typedef struct Elem8008F08C_30 {
    s32 unk0;
    u8 _pad4[0x2C];
} Elem8008F08C_30;

typedef struct Elem8008F08C_34 {
    s32 unk0;
    u8 _pad4[0x30];
} Elem8008F08C_34;

typedef struct Elem8008F08C_38 {
    s32 unk0;
    u8 _pad4[0x34];
} Elem8008F08C_38;

typedef struct Elem8008F08C_3C {
    s32 unk0;
    u8 _pad4[0x38];
} Elem8008F08C_3C;

typedef struct Elem8008F08C_48 {
    s32 unk0;
    u8 _pad4[0x44];
} Elem8008F08C_48;

typedef struct Elem8008F08C_60 {
    s32 unk0;
    u8 _pad4[0x5C];
} Elem8008F08C_60;

/* @externs */
/* fork: addition (the next 28 lines) */
/* The title menu as its step func_8004E2BC reads it: six items at 0x80 (each with its label task at 0x80), the selected
 * item's task (0x98), the two arrows (0xA0, 0xA4), the selection (0xAE), the slide's direction and step (0xAF, 0xB0). */
typedef struct Item2BC {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x14];
    s16 unk16;
    u8 _pad18[0x5C];
    void (*unk74)();
    u8 _pad78[0x4];
    s16 unk7C;
    u8 _pad7E[0x2];
    struct Item2BC *unk80;
} Item2BC;
typedef struct Obj8004E2BC {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x8];
    Item2BC *unk80[6];
    Obj8004DEB0 *unk98;
    u8 _pad9C[0x4];
    Obj8004DEB0 *unkA0;
    Obj8004DEB0 *unkA4;
    u8 _padA8[0x6];
    s8 unkAE;
    s8 unkAF;
    u8 unkB0;
} Obj8004E2BC;
/* fork: addition (the next 19 lines) */
/* The memory card file menu's data at 0x7C as its step func_800531B8 reads it: the owner (0), a callback flag (4),
 * a box task (8), the two slots' labels (0xC, 0x10), their card status (0x1C), the cursor (0x24) and the slot (0x28). */
typedef struct Menu531B8 {
    Obj8004DEB0 *unk0;
    s32 unk4;
    Obj8004DEB0 *unk8;
    Obj80056EF4 *unkC;
    Obj80056EF4 *unk10;
    u8 _pad14[0x8];
    s32 stat[2];
    s8 unk24;
    u8 _pad25[0x3];
    u8 unk28;
} Menu531B8;
/* fork: addition (the next 23 lines) */
/* func_8006A3EC's sample picker, its part at 0x7C: the four grid arrows (0xAC-0xB8) and the two page arrows (0xBC, 0xC0),
   the answer byte (0xC4), the page (0xC5), the column and row (0xC6, 0xC7), the scroll (0xC8) and the mode (0xCA). */
typedef struct Sample7C {
    u8 _pad0[0x30];
    Obj8004DEB0 *unk30;
    Obj8004DEB0 *unk34;
    Obj8004DEB0 *unk38;
    Obj8004DEB0 *unk3C;
    Obj8004DEB0 *unk40;
    Obj8004DEB0 *unk44;
    u8 unk48;
    u8 unk49;
    s8 unk4A;
    s8 unk4B;
    u16 unk4C;
    u8 unk4E;
} Sample7C;
typedef struct Obj8006A3EC {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    Sample7C unk7C;
} Obj8006A3EC;
/* fork: addition (the next 21 lines) */
/* The garage menu's steps (func_80070A44): its block at 0x7C (the cursor task, the label task at 0x84, the sortie
   answer at 0x89), the preview rectangles and the next steps. */
typedef struct GarageMenu7C {
    u8 *unk0;
    Obj80056EF4 *unk4;
    Obj8004DEB0 *unk8;
    u8 unkC;
    u8 unkD;
} GarageMenu7C;
/* fork: addition (the next 28 lines) */
/* The option part screen's menu at 0x7C (func_80084AE4): its owner and the owner's next step, the up and down arrows,
 * the cursor row (0x48) of the rows shown (0x49), the list entry (0x4A) and the pending sound bank (0x4B-0x50). */
typedef struct Menu84AE4 {
    struct Obj8004DEB0 *owner;
    void (*next)();
    struct Obj8004DEB0 *up;
    struct Obj8004DEB0 *down;
    u8 _pad10[0x38];
    u8 cur;
    u8 count;
    u8 entry;
    u8 unk4B;
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
    u8 unk4F;
    u8 unk50;
} Menu84AE4;
typedef struct Obj84AE4 {
    u8 _pad0[0xC0];
    s32 unkC0;
    u8 _padC4[0x3];
    u8 unkC7;
    u8 unkC8;
    u8 unkC9;
} Obj84AE4;
/* fork: addition (the next 31 lines) */
/* func_800810F0's name entry, its part at 0x7C: the owner, the next step, the kind ('A' or 'P', 0x95), the name's length
   (0x96) and the cursor's two bytes (0x9A, 0x9B). */
typedef struct Name7C {
    Obj8004DEB0 *unk0;
    void (*unk4)();
    u8 _pad8[0x11];
    u8 unk19;
    u8 unk1A;
    u8 _pad1B[0x3];
    u8 unk1E;
    u8 unk1F;
} Name7C;
typedef struct Obj800810F0 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    Name7C unk7C;
} Obj800810F0;
/* The garage's AC task as func_800744A8 starts it: its owner and caller (0x7C, 0x80), the part model (0x88), the slot
 * (0x97), three parts (0x98-0x9A), the slot bits (0xB0); and its model data from 0x7C (Sub744A8). */
typedef struct Task744A8 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    Obj8004DEB0 *unk7C;
    void (*unk80)();
    u8 unk84;
    u8 unk85;
    u8 _pad86[0x2];
    Obj8004DEB0 *unk88;
    u8 _pad8C[0xB];
    u8 unk97;
    u8 unk98;
    u8 unk99;
    u8 unk9A;
    u8 _pad9B[0x13];
    u8 unkAE;
    u8 _padAF[0x1];
    u16 unkB0;
} Task744A8;
typedef struct Sub744A8 {
    u8 _pad0[0xA];
    u8 unkA;
    u8 unkB;
    u8 _padC[0x8];
    s16 unk14;
    s16 unk16;
    s16 unk18;
    u8 unk1A;
    u8 _pad1B[0x5];
    Obj8004DEB0 *unk20;
    u8 unk24;
    u8 unk25;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 _pad2E[0x1];
    u8 unk2F;
    s16 unk30;
} Sub744A8;
/* fork: addition (the next 22 lines) */
/* The link block in the main executable: the read and write handles (0x2F4, 0x2F8), the answer packet (0x2FC) and the
   packet sent (0x308); the packet bytes also go by their own names. */
typedef struct Link9F90 {
    u8 _pad0[0x2F4];
    s32 unk2F4;
    s32 unk2F8;
    volatile u8 unk2FC[0x8];
    u8 _pad304[0x4];
    u8 unk308[0x8];
} Link9F90;
/* The versus setup's task: its stage label at 0x8C (func_800A89C0). */
typedef struct Task89C0 {
    u8 _pad0[0x8C];
    struct Obj80056EF4 *unk8C;
} Task89C0;
/* fork: addition (the next 29 lines) */
/* The two-pad versus menu (func_800A9AFC): its cursor (0x7C, of five), the exit answer (0x7E), the stage (0x82) and the
   two arrow tasks (0x84, 0x88); the steps it moves to and their sprites. */
typedef struct VsMenu7C {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 _pad3[0x3];
    u8 unk6;
    u8 _pad7;
    Obj8004DEB0 *unk8;
    Obj8004DEB0 *unkC;
} VsMenu7C;
typedef struct ObjA9AFC {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    VsMenu7C unk7C;
} ObjA9AFC;
/* fork: addition (the next 9 lines) */
/* func_80096550's view of the record at D_801F3750: the count (signed, 0x02) and the flag word at 0x28. */
typedef struct Rec96550 {
    u8 _pad0[0x2];
    s8 unk2;
    u8 _pad3[0x25];
    s32 unk28;
} Rec96550;
/* fork: addition (the next 19 lines) */
/* The garage preview's step (func_8007AD64): its slot index (0x92) and that slot's part (0xA6); the two preview draw
   environments and the warning sprites (missing part, overweight, arms overload, legs overload). */
typedef struct ObjAD64 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x1A];
    u16 unk92;
    u8 _pad94[0x12];
    u16 unkA6;
} ObjAD64;
/* fork: addition (the next 19 lines) */
/* func_8007DFF0's part screen: the part's kind (0x85), two letters (0x86, 0x87) and its sprites and placers (0x8C-0xAC). */
typedef struct Obj8007DFF0 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0xD];
    u8 unk85;
    u8 unk86;
    u8 unk87;
    u8 _pad88[0x4];
    Obj80056EF4 *unk8C;
    Obj80056EF4 *unk90;
    Obj80056EF4 *unk94;
    Obj80056EF4 *unk98;
    Obj8004DEB0 *unk9C;
    Obj8004DEB0 *unkA0;
    Obj8004DEB0 *unkA4;
    Obj8004DEB0 *unkA8;
    Obj8004DEB0 *unkAC;
} Obj8007DFF0;
/* fork: addition (the next 11 lines) */
/* The garage AC model task (func_800744A8's) as func_80072958 builds into it: the weapon arm at 0x88, the slot kind at 0x94. */
typedef struct AcTask72958 {
    u8 _pad0[0x84];
    u8 unk84;
    u8 unk85;
    u8 _pad86[0x2];
    Obj8004DEB0 *unk88;
    Obj8004DEB0 *unk8C;
    u8 _pad90[0x4];
    u16 unk94;
} AcTask72958;
/* fork: addition (the next 13 lines) */
/* A part's name as code ranges: up to eight single codes (0xFFFF = none, the first and fifth always there), then the
 * first and last code of a run (func_800829F4). */
typedef struct Name10 {
    u16 w[10];
} Name10;
/* The name's text lines, 18 SJIS characters, '>' and 0 each (func_800829F4). */
typedef struct Line38 {
    u8 c[0x24];
    u8 end;
    u8 nul;
} Line38;
/* fork: addition (the next 26 lines) */
/* The part-name list box (func_80082E90), its part at 0x7C: the four arrow tasks (0x84, 0x88, 0x8C, 0x90), the name's
   kind and length (0x95, 0x96), the line count (0x97), the last line's width (0x98), the top line (0x99, by eights)
   and the cursor's column and row (0x9C, 0x9D). */
typedef struct NameList7C {
    u8 _pad0[0x8];
    Obj8004DEB0 *unk8;
    Obj8004DEB0 *unkC;
    Obj8004DEB0 *unk10;
    Obj8004DEB0 *unk14;
    u8 _pad18[0x1];
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 _pad1E[0x2];
    u8 unk20;
    u8 unk21;
} NameList7C;
typedef struct Obj80082E90 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    NameList7C unk7C;
} Obj80082E90;
/* fork: addition (the next 13 lines) */
/* A memory card's directory as func_80066994 reads it (one per port, 0x88C bytes): the blocks used, the file count, the save
   count, then every file and this game's saves, each its size in blocks and its name. */
typedef struct CardFile201 {
    s32 blocks;
    char name[0x40];
} CardFile201;
typedef struct CardDir201 {
    u32 used;
    s32 nfiles;
    s32 nsaves;
    CardFile201 files[16];
    CardFile201 saves[16];
} CardDir201;
/* fork: addition (the next 51 lines) */
/* The shop's state from D_8019C090 (func_8008F3B4, func_8008E260, func_8008FA94, func_80093A20, func_80093C3C): buying
   (mode 0) or selling, the category, the rows shown, a text line (0x07), the list's length and cursor (0x58, 0x5A), the
   entry count (0x5C), the selling list's saved cursor (0x5E), each category's saved cursor (0x60), the top row (0x74),
   the selling list's saved top row (0x76), each category's saved top row (0x78), size (0x8C) and first entry (0x96),
   and the rows' three task columns (0xD4 the frames, 0xF8 the names, 0x104 the prices). */
typedef struct ShopState {
    s8 unk0;
    s8 mode;
    s8 cat;
    s8 unk3;
    s8 rows;
    u8 _pad5[0x2];
    u8 text[0x51];
    s16 total;
    s16 sel;
    s16 count;
    s16 sellSel;
    s16 selSave[10];
    s16 top;
    s16 sellTop;
    s16 topSave[10];
    s8 catCount[10];
    u16 first[10];
    u8 _padAA[0x2A];
    Obj8004DEB0 *frame[3];
    Obj8004DEB0 *unkE0[6];
    Obj8004DEB0 *name[3];
    Obj8004DEB0 *price[3];
} ShopState;

/* @externs: GTE render paths (fork) */
#include "render.h"
/* The primitive buffer state: which buffer is being built and its cursor (also D_801EF6CC). */
typedef struct GsBuf201 {
    u8 id;             /* 0x00 */
    u8 pad1[3];
    u8 *prim;          /* 0x04 */
} GsBuf201;
/* D_801EF6C8's buffer id as a one-byte struct. */
typedef struct GsId201 {
    u8 id;
} GsId201;
/* A sprite description (FDAT_201 func_80064C18): the SPRT's u, v, clut, w and h, then the page. */
typedef struct SprUV201 {
    u8 u0;
    u8 v0;
    u16 clut;
    s16 w;
    s16 h;
} SprUV201;
typedef struct SprDesc201 {
    SprUV201 uv;       /* 0x00 */
    s32 tpage;         /* 0x08 */
} SprDesc201;
/* A HUD element's view data (FDAT_201): a gauge level, or a map's centre, cell size and cells. */
typedef struct HudView201 {
    u16 x;             /* 0x00: the gauge length x 4 (func_80064EB0); the map centre's x */
    s16 y;             /* 0x02 */
    u8 unk4[0x4];
    u8 cell;           /* 0x08: map cell size in pixels */
    u8 unk9[0x3];
    u8 *map;           /* 0x0C: 32 bytes per row, a cell per nibble */
} HudView201;
/* A HUD window's own data in the same place (func_8005F5E8). */
typedef struct HudWin201 {
    u8 unk0[0x8];
    s16 content;       /* 0x08: what the window holds, func_8006035C .. func_80063F64; 0 = nothing */
    u8 unkA[0x4];
    s16 plain;         /* 0x0E: nonzero = a shaded backing in place of the textured one */
} HudWin201;
/* The paint palette's data in the same place (func_8006C934): the selected swatch. */
typedef struct HudPal201 {
    u8 unk0[0xA];
    u8 sel;            /* 0x0A: the selected colour, 0-15 */
} HudPal201;
typedef struct DrawEnv201 {
    u8 unk0[0x8];
    u16 state;         /* 0x08: the HUD frame's state (func_80064874) */
    u8 unkA[0x2];
    SprDesc201 *desc;  /* 0x0C: the sprite (func_800653D4) */
    u8 unk10[0x4];
    u16 depth;         /* 0x14: OT index */
    u16 mode;          /* 0x16: 0x15 = drawn unlit at 0x80 grey (func_800653D4) */
    u8 *ot[2];         /* 0x18: per buffer */
    MATRIX m;          /* 0x20 */
    u8 unk40[0x8];
    s32 x;             /* 0x48: screen position, relative to the frame's origin */
    s32 y;             /* 0x4C */
    u8 unk50[0x2C];
    union {
        HudView201 view;
        HudWin201 win;
        HudPal201 pal;
    } u;               /* 0x7C: per element type */
    u8 unk8C[0xC];
    struct DrawEnv201 *owner;  /* 0x98: whose OT the map is drawn into (func_8006C554) */
    struct DrawEnv201 *target; /* 0x9C: whose position centres the map */
} DrawEnv201;
/* A HUD frame layout (FDAT_201), 100 bytes: its screen rectangle and its origin. */
typedef struct HudFrame201 {
    RECT r;            /* 0x00 */
    s16 ox;            /* 0x08 */
    s16 oy;            /* 0x0A */
    u8 unkC[0x50];
    u8 *prim;          /* 0x5C: its primitive area in this buffer */
    s32 n;             /* 0x60: that area's size in words */
} HudFrame201;
/* The per-buffer HUD state, 0x19458 bytes; the frame layouts come first. */
typedef struct HudBuf201 {
    HudFrame201 f[10]; /* 0x000 */
    u8 unk3E8[0x19070];
} HudBuf201;
/* D_801EF6CC (the primitive cursor) as a one-member struct, written whole (func_8007053C). */
typedef struct GsCur201 { u8 *prim; } GsCur201;
typedef struct Pair8 {
    u8 b[2];
} Pair8;
/* The movie's two frame buffers and the one in use (func_800A4BE8). */
typedef struct Obj800A4BE8 {
    u32 *buf[2];
    s32 cur;
} Obj800A4BE8;
/* Ten halfwords, copied as a whole (func_8008CFD4). */
typedef struct Tab10 {
    u16 v[10];
} Tab10;
/* A 0x78-byte record, copied as a whole (func_80086654). */
typedef struct Blk78 {
    s32 w[0x1E];
} Blk78;
/* The window D_80180860[0] seen as its list of item pointers (func_800971AC). */
typedef struct Obj800971AC {
    u8 _pad0[0x3C];
    u8 *unk3C[1];
} Obj800971AC;
/* The movie decoder's environment, laid out as in Sony's movie sample (func_800A499C, func_800A4DA0). */
typedef struct DecEnv {
    u32 *vlcbuf[2]; /* 0x00: the VLC buffers */
    s32 vlcid;      /* 0x08: the one being decoded */
    u16 *imgbuf[2]; /* 0x0C: the image buffers */
    s32 imgid;      /* 0x14: the one in use */
    RECT rect[2];   /* 0x18: the two frame origins in VRAM */
    s32 rectid;     /* 0x28: the one being sent */
    RECT slice;     /* 0x2C: the strip one DecDCTout covers */
    s32 isdone;     /* 0x34: set once the frame is all decoded */
} DecEnv;
/* 0x30 bytes, copied as a whole (func_800AE7A4). */
typedef struct Blk30 {
    s32 w[0xC];
} Blk30;
/* The window's 34-byte text lines from 0x447: two lead bytes, then the text (func_8009720C). */
typedef struct Line972 {
    u8 a;
    u8 b;
    u8 text[32];
} Line972;
typedef struct Win972 {
    u8 _pad0[0x447];
    Line972 line[1];
} Win972;
/* The second list window D_80180860[0] as its scroll step func_800998B4 moves it: entries (0), rows shown (1), the
 * rows' text tasks (0x28) and frame tasks (0x3C), and the rows' text lines (0x447). */
typedef struct Win998B4 {
    s8 count;
    s8 rows;
    u8 _pad2[0x26];
    Obj80056EF4 *row[5];
    u8 *item[5];
    u8 _pad50[0x3F7];
    Line972 line[5];
} Win998B4;
/* The task func_8004F588 places by its kind at 0x7C. */
typedef struct Obj8004F588 {
    u8 _pad0[0x7C];
    s16 unk7C;
} Obj8004F588;
/* libpress's decode environment: the two quantization tables (func_800B4F48). */
typedef struct DecDctEnv {
    u8 iq_y[64];
    u8 iq_c[64];
    s16 dct[64];
} DecDctEnv;
/* Two 64-entry tables side by side (func_80087EB8 adds entry n of each). */
typedef struct Tab4114 {
    s32 a[0x40];
    s32 b[0x40];
} Tab4114;
/* The window D_801F5094[0]'s 0x60-byte items from 0x5C: 80 bytes of text, then four words (func_80088A18). */
typedef struct Item88A18 {
    u8 text[0x50];
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
} Item88A18;
typedef struct Win88A18 {
    u8 _pad0[0x5C];
    Item88A18 item[1];
} Win88A18;
/* A RECT by another type: an identical initializer of type RECT would share func_80070834's constant, where retail has two (func_800A5F90). */
typedef struct RectA5F90 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} RectA5F90;
/* The window D_80180860[0]'s two lists of 0x60-byte items, from 0x84 and 0x264 (func_8009795C, func_800981BC). */
typedef struct Win9795C {
    u8 _pad0[0x50];
    Obj80056EF4 *unk50[2];
    u8 _pad58[0x2C];
    Item88A18 a[5];
    Item88A18 b[1];
} Win9795C;
/* func_800A2D0C's task: its mode at 0x9F. */
typedef struct Obj800A2D0C {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x6A];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 _pad7C[0x21];
    u8 unk9D;
    u8 _pad9E[0x1];
    u8 unk9F;
} Obj800A2D0C;
/* What func_8007C240 moves: a speed at 0x7C added to 0x48 each frame, checked against a limit (kind 0x80, entry 0x88). */
typedef struct Sub7C240 {
    u8 _pad0[0x26];
    u16 unk26;
    u16 unk28;
} Sub7C240;
typedef struct Owner7C240 {
    u8 _pad0[0x7C];
    Sub7C240 sub;
} Owner7C240;
typedef struct Obj8007C240 {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x40];
    u16 unk42;
    u8 _pad44[0x4];
    s32 unk48;
    u8 _pad4C[0x28];
    void (*unk74)();
    u8 _pad78[0x4];
    s16 unk7C;
    s16 unk7E;
    u16 unk80;
    u8 _pad82[0x2];
    Owner7C240 *unk84;
    u16 unk88;
} Obj8007C240;
typedef struct Lim16 {
    s16 lim;
    u8 _pad2[0xE];
} Lim16;
typedef struct Tab16 {
    Lim16 *p;
    u8 _pad4[0xC];
} Tab16;
/* func_8004F924's task. */
typedef struct Obj8004F924 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 _padC[0x8];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    s16 unk7C;
} Obj8004F924;
/* 16-byte entries of the table D_800BCB50 points to (func_80085258). */
typedef struct Ent800BCB50 {
    u8 _pad0[0x4];
    s16 unk4;
    u8 _pad6[0x6];
    s32 unkC;
} Ent800BCB50;
/* 0xC4 bytes, byte-aligned, copied as a whole (func_800960C0). */
typedef struct BlkC4 {
    u8 b[0xC4];
} BlkC4;
/* The object at 0x7C of func_8004EDC0's, reaching the one being lowered (0x20) and its floor (0x30). */
typedef struct SubEDC0 {
    u8 _pad0[0x20];
    Obj8004DEB0 *unk20;
    u8 _pad24[0xC];
    s16 unk30;
} SubEDC0;
/* The menu step func_8008240C runs on: its page at 0x94. */
typedef struct Obj8008240C {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x1C];
    u8 unk94;
} Obj8008240C;
/* The two sound banks: their VAB ids, header and body pointers, and the load flags at 0x20-0x23 (func_8005D430). */
typedef struct SndBank {
    s16 vab[2];
    s16 seq[2];
    u32 *head[2];
    u32 *body[2];
    u32 *seqdata[2];
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
} SndBank;
/* func_800B04BC's task: two bytes at 0x7C, its caller and callback at 0x80. */
typedef struct Obj800B04BC {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 unk7C;
    u8 unk7D;
    u8 _pad7E[0x2];
    Obj8004DEB0 *unk80;
    void (*unk84)();
} Obj800B04BC;
/* The page func_8006AFA0 runs on: its page at 0xC4. */
typedef struct Obj8006AFA0 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4C];
    u8 unkC4;
} Obj8006AFA0;
/* func_800ADB40's task: what it moves (0x7C), from (0x80, 0x82) by its kind (0x84). */
typedef struct Obj800ADB40 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    void *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 *unk7C;
    s16 unk80;
    s16 unk82;
    s16 unk84;
} Obj800ADB40;
/* func_8004F4A4's task: a position eased to (0, -0x40, -0x9DC), done flag at 0x7E. */
typedef struct Obj8004F4A4 {
    u8 _pad0[0x42];
    u16 unk42;
    u8 _pad44[0x4];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x20];
    void (*unk74)();
    u8 _pad78[0x6];
    u8 unk7E;
} Obj8004F4A4;
/* func_80053DB4's screen: a label at 0x26 of its part at 0x7C, its mode at 0xA5. */
typedef struct Sub53DB4 {
    u8 _pad0[0x26];
    u8 unk26[0x3];
} Sub53DB4;
typedef struct Obj80053DB4 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    Sub53DB4 unk7C;
    u8 unkA5;
    u8 _padA6[0x2];
    u8 unkA8;
    u8 unkA9;
} Obj80053DB4;
/* func_800542F0's file list, its part at 0x7C: the two scroll arrows (0x90, 0x94), the cursor row (0xA2), the answer
   byte (0xA3), the card slot (0xA4), the mode ('S' to save, 0xA5), the first row shown (0xA6) and the new-entry row
   flag (0xA7). */
typedef struct File7C {
    u8 _pad0[0x4];
    void (*unk4)();
    u8 _pad8[0xC];
    Obj8004DEB0 *unk14;
    Obj8004DEB0 *unk18;
    u8 _pad1C[0xA];
    s8 unk26;
    u8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
} File7C;
typedef struct Obj800542F0 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    File7C unk7C;
} Obj800542F0;
/* func_800A2DBC's task: two labels at 0x7C and a count at 0x84. */
typedef struct Obj800A2DBC {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    void *unk7C;
    void *unk80;
    s16 unk84;
} Obj800A2DBC;
/* func_80084670's menu: its part at 0x7C, with an object at 0x44 (0xC0) and the page bytes from 0x4B (0xC7). */
typedef struct Sub84670 {
    u8 _pad0[0x44];
    Obj8004DEB0 *unk44;
    u8 _pad48[0x3];
    u8 unk4B;
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
    u8 unk4F;
    u8 unk50;
} Sub84670;
typedef struct Obj80084670 {
    u8 _pad0[0x7C];
    Sub84670 unk7C;
} Obj80084670;
/* The window D_801F5094[0]'s 34-byte text lines from 0x23F (func_80087F58). */
typedef struct Win87F58 {
    u8 _pad0[0x23F];
    Line972 line[1];
} Win87F58;
/* func_800AA61C's screen: a byte at 0x7F. */
typedef struct Obj800AA61C {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x7];
    u8 unk7F;
} Obj800AA61C;
/* 7 bytes, byte-aligned, copied as a whole (func_800AA61C). */
typedef struct Blk7 {
    u8 b[7];
} Blk7;
/* The 0xD0-byte objects of the pools func_800505F0 walks: live when unk0 is set. */
typedef struct Obj800505F0 {
    u8 unk0;
    u8 unk1;
    u8 _pad2[0x14];
    s16 unk16;
    u8 _pad18[0xB8];
} Obj800505F0;
/* func_8004FB28's and func_8004FC3C's task: a 12-byte entry at 0xC by kind. */
typedef struct Obj8004FB28 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    void *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    u16 unk40;
    u16 unk42;
    u16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    s16 unk7C;
} Obj8004FB28;
/* The byte at 0xB1 of func_8004DCC0's task: set for the second layout (func_8004FB28). */
typedef struct ObjB1 {
    u8 _pad0[0xB1];
    u8 unkB1;
} ObjB1;
typedef struct Ent12 {
    u8 b[12];
} Ent12;
/* func_800AD868's screen: its page at 0x7E. */
typedef struct Obj800AD868 {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x72];
    void (*unk74)();
    u8 _pad78[0x6];
    u8 unk7E;
} Obj800AD868;
/* The 0x78-byte record at D_801F3750, field by field (func_80086EC8 resets it). */
typedef struct Rec801F3750 {
    u8 unk0;
    s8 unk1;
    u8 unk2;
    u8 unk3;
    s8 unk4;        /* 0x04: D_801F3754 */
    u8 unk5;
    s16 unk6;
    s16 unk8;
    s16 unkA[15];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    u8 unk38[0x40]; /* 0x38: D_801F3788 */
} Rec801F3750;
/* The same record as the mission result func_80086838 applies: the mission (0), the clears (2), the result (4, 1 = won),
 * the rank change (5), the rewards (6 won, 8 lost, then fifteen bonuses), the rank (0x28), wins and losses (0x30,
 * 0x34, held at 999), and the missions' flags (0x38). */
typedef struct Rec86838 {
    s8 id;
    s8 unk1;
    s8 count;
    u8 unk3;
    s8 result;
    s8 rank;
    u16 pay;
    u16 cost;
    u16 bonus[15];
    s32 unk28;
    u32 sorties;
    u32 wins;
    u32 losses;
    u8 flags[0x40];
} Rec86838;
/* The block the record heads, as one symbol (func_8008729C reaches its fields from each other): the record, the list
 * window's busy flag (0x78), selection (0x79) and top (0x7A), the list (0x84), the missions' tables (fees and deposits,
 * two bytes, ranks, pay, cost and bonus odds, func_8008A4BC) and the window (0x1944, D_801F5094). */
typedef struct State3750 {
    Rec86838 rec;
    volatile u8 busy;
    s8 sel;
    s8 top;
    u8 _pad7B[0x9];
    s8 list[0x40];
    u8 _padC4[0x900];
    s32 fee[0x40];        /* 0x9C4: D_801F4114.a */
    s32 deposit[0x40];    /* 0xAC4: D_801F4114.b */
    u8 unkBC4[0x40];      /* 0xBC4: D_801F4314, to D_800411F8 */
    u8 unkC04[0x40];      /* 0xC04: D_801F4354, to D_80039C5D */
    struct MissionText {
        s16 pic[8];       /* each page's picture (the '%n' page command, func_80088AC4) */
        s16 page[8];      /* each briefing page's text file, -1 for none (func_80088DE4) */
    } text[0x40];         /* 0xC44 */
    s8 rankTbl[0x40];     /* 0x1444: D_801F4B94 */
    u16 payTbl[0x40];     /* 0x1484 */
    u16 costTbl[0x40];    /* 0x1504 */
    u8 odds[15][0x40];    /* 0x1584: each bonus's odds by clear count */
    struct Obj80088334 *win;
} State3750;
/* The second list's block (the arena's), laid out like State3750 without the missions' tables: its selection (0x79,
   D_8017F795), list (0x84, D_8017F7A0), the entries' text records (0x944) and the window (0x1144, D_80180860). */
typedef struct State7F71C {
    u8 _pad0[0x79];
    s8 sel;
    s8 top;
    u8 _pad7B[0x9];
    s8 list[0x40];
    u8 _padC4[0x880];
    struct MissionText text[0x40];
    struct Obj8009A658 *win;
} State7F71C;
/* A RECT by its own type, so func_80098550's initializer does not pool with func_80088DE4's identical one. */
typedef struct Rect98550 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect98550;
/* The mission accept's view of the list window: its three info panels' tasks (0x50). */
typedef struct Win8A4BC {
    u8 _pad0[0x50];
    Obj8004DEB0 *panel[3];
} Win8A4BC;
/* The list window D_801F5094[0] as its text step func_800897D0 runs it: the page flags (2, 3), the scroll counters (4
   down, 5 up), the page and last page (6, 7), a busy flag (9), a tick (0xB), a reset flag (0xC), the scroll history
   (0xD, its high mark 0xE, the lines scrolled at 0x10), the scroll offset into the text (0x26), the three panels' tasks
   (0x50), the five items (0x5C) and the text (0x2F0). */
typedef struct Win897D0 {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    s8 unk3;
    s8 unk4;
    s8 unk5;
    s8 unk6;
    s8 unk7;
    s8 unk8;
    u8 unk9;
    s8 unkA;
    u8 unkB;
    s8 unkC;
    u8 unkD;
    u8 unkE;
    u8 _padF;
    u16 unk10[10];
    s16 unk24;
    s16 unk26;
    u8 _pad28[0x28];
    Obj8004DEB0 *panel[3];
    Item88A18 item[5];
    u8 unk23C[3];
    u8 _pad23F[0xB1];
    u8 text[0x100];
} Win897D0;
/* The second list window D_80180860[0] as its text step func_80098A58 runs it: Win897D0's fields one byte on from 9
   (the picture page 8 and its last 9, the busy flags 0xA and 0xB), the panels at 0x78, the items at 0x264 and the text at
   0x56C. */
typedef struct Win98A58 {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    s8 unk3;
    s8 unk4;
    s8 unk5;
    s8 unk6;
    s8 unk7;
    s8 unk8;
    s8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    s8 unkD;
    u8 unkE;
    u8 unkF;
    u16 unk10[10];
    s16 unk24;
    s16 unk26;
    u8 _pad28[0x50];
    Obj8004DEB0 *panel[3];
    u8 _pad84[0x1E0];
    Item88A18 item[5];
    u8 _pad444[0x128];
    u8 text[0x100];
} Win98A58;
/* The first list window's VRAM copy rectangle: its own type, so its initializer does not pool with func_80096944's. */
typedef struct Rect8729C {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect8729C;
/* func_8004F6DC's task: its entry at 0xC, a flag at 6, its owner at 0x6C. */
typedef struct Obj8004F6DC {
    u8 _pad0[0x6];
    u8 unk6;
    u8 _pad7[0x3];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x18];
    Obj8004DEB0 *unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
} Obj8004F6DC;
/* func_800557CC's view of its part at 0x7C: the card states by port at 0x1C. */
typedef struct Sub557CC {
    u8 _pad0[0x1C];
    s32 unk1C[2];
} Sub557CC;
/* func_8005D8D4's task: a text (0x8C), the byte it reports into (0x90), a count (0x94) and a flag (0x88). */
typedef struct Obj8005D8D4 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 _pad7C[0xC];
    s16 unk88;
    u8 _pad8A[0x2];
    u8 *unk8C;
    u8 *unk90;
    s16 unk94;
} Obj8005D8D4;
/* The block from D_801A2308 seen as one struct: a callback at 0xC (func_800AE644). */
typedef struct Sys2308 {
    u8 _pad0[0xC];
    void (*fn)();
} Sys2308;
/* func_8006A2C4's grid: the item pointer at 0xA8 and, in its part at 0x7C, the scroll at 0x4C. */
typedef struct Sub6A2C4 {
    u8 _pad0[0x2C];
    u8 *unk2C;
    u8 _pad30[0x1C];
    u16 unk4C;
} Sub6A2C4;
typedef struct View6A2C4 {
    u8 _pad0[0x7C];
    Sub6A2C4 unk7C;
} View6A2C4;
/* func_800804F0's task: from 0x7C its owner, callback, two arrows and the page counts. */
typedef struct Sub804F0 {
    Obj8004DEB0 *unk0;
    s32 unk4;
    Obj8004DEB0 *unk8;
    Obj8004DEB0 *unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
} Sub804F0;
typedef struct Obj800804F0 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    Sub804F0 unk7C;
} Obj800804F0;
/* Nine bytes copied as a whole ("INFINITY" and its NUL, func_80090D60). */
typedef struct Str9 {
    u8 s[9];
} Str9;
/* A stream sector's header (libpress StHEADER, as Sony's movie sample reads it). */
typedef struct StHeader {
    u16 id;
    u16 type;
    u16 secCount;
    u16 nSectors;
    u32 frameCount;
    u32 frameSize;
    u16 width;
    u16 height;
} StHeader;
/* func_80051DF0's box task: its owner, callback and text, its part (0x88) and box (0x90-0x96). */
typedef struct Obj80051DF0 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    Obj8004DEB0 *unk7C;
    void (*unk80)();
    u8 *unk84;
    s16 unk88;
    u8 _pad8A[0x2];
    Obj8004DEB0 *unk8C;
    s16 unk90;
    s16 unk92;
    s16 unk94;
    s16 unk96;
} Obj80051DF0;
/* func_80071328's page: the two items at 0x80, its page at 0x89. */
typedef struct Obj80071328 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x8];
    Obj8004DEB0 *unk80;
    Obj8004DEB0 *unk84;
    u8 _pad88[0x1];
    u8 unk89;
} Obj80071328;
/* 0xA0 bytes, byte-aligned, copied as a whole (func_8007250C). */
typedef struct BlkA0 {
    u8 b[0xA0];
} BlkA0;
/* Two words seen as a struct, as func_8007250C clears D_800485F0 and D_800485F4 (its stores then stay ahead of a field load). */
typedef struct Pair32 {
    u32 a;
    u32 b;
} Pair32;
/* func_800AD198's screen: the player it saves for at 0x81. */
typedef struct Obj800AD198 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x9];
    u8 unk81;
} Obj800AD198;
/* func_800B32D4's screen: from 0x7C, the slot (0x98 + 0x99) and its label (0x9C). */
typedef struct Sub32D4 {
    u8 _pad0[0x1C];
    u8 unk1C;
    u8 unk1D;
    u8 _pad1E[0x2];
    u8 *unk20;
} Sub32D4;
typedef struct Obj800B32D4 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    Sub32D4 unk7C;
} Obj800B32D4;
/* The text line func_80097A08 fills: the read position (0x50), the next one (0x54), the write offset (0x58), a done flag (0x5C). */
typedef struct Txt97A08 {
    u8 _pad0[0x50];
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
} Txt97A08;
/* libgpu's DRAWENV (func_80072134). */
typedef struct DrawEnvPsx {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0;
    u8 g0;
    u8 b0;
    u32 dr_env[16];
} DrawEnvPsx;
/* func_8005E528's box task: owner, callback and text, its part (0x8C) and the centred box (0x94-0x9A). */
typedef struct Obj8005E528 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    Obj8004DEB0 *unk7C;
    void (*unk80)();
    s16 unk84;
    u8 _pad86[0x2];
    u8 *unk88;
    s16 unk8C;
    u8 _pad8E[0x6];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
} Obj8005E528;
/* The SJIS glyph ranges: the first code of each range (highest first) and its sheet position. */
typedef struct {
    u16 code;
    u16 x;
    u16 kind;
} GlyphRange;
/* The paint screen (func_8006A14C): its item list (0xA8), six sprites (0xAC-0xC0) and the cursor bytes from 0xC5. */
typedef struct Obj8006A14C {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x30];
    u8 *unkA8;
    Obj8004DEB0 *unkAC;
    Obj8004DEB0 *unkB0;
    Obj8004DEB0 *unkB4;
    Obj8004DEB0 *unkB8;
    Obj8004DEB0 *unkBC;
    Obj8004DEB0 *unkC0;
    u8 _padC4[0x1];
    u8 unkC5;
    u8 unkC6;
    u8 unkC7;
    u16 unkC8;
} Obj8006A14C;
/* A part's 16-byte table entry as func_800800A4 reads it. */
typedef struct Part16 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 _pad6[0x6];
    s32 unkC;
} Part16;
/* func_8007F9C4's task: its part (0x7C, with letter codes at 0x85 and 0x86) and channel letter (0x80). */
typedef struct Sub7F9C4 {
    u8 *unk0;
    u8 unk4;
} Sub7F9C4;
typedef struct Obj8007F9C4 {
    u8 _pad0[0x48];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x28];
    Sub7F9C4 unk7C;
} Obj8007F9C4;
/* func_8007AAF0's task: the part kind at 0x96 picks its rows of D_800B8204-D_800B8240. */
typedef struct Obj8007AAF0 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    u8 unk7C[0x14];
    s16 unk90;
    s16 unk92;
    s16 unk94;
    u8 unk96;
    u8 _pad97[0xA];
    u8 unkA1;
    u8 _padA2[0x4];
    u16 unkA6;
    u16 unkA8;
    u8 _padAA[0x1];
    u8 unkAB;
    s16 unkAC;
} Obj8007AAF0;
/* The slot list's task (func_8008405C): from 0x7C its owner, callback, the two arrow labels, the up to five marks and labels
   func_80084474 lays out, the slot count (0x49) and the first slot shown (0x4A). */
typedef struct Sub84474 {
    Obj8004DEB0 *unk0;
    void (*unk4)();
    Obj80056EF4 *unk8;
    Obj80056EF4 *unkC;
    u8 _pad10[0x4];
    Obj80056EF4 *unk14[5];
    u8 _pad28[0x4];
    Obj8004DEB0 *unk2C[5];
    u8 _pad40[0x8];
    u8 unk48;
    u8 unk49;
    u8 unk4A;
    u8 unk4B;
    u8 unk4C;
    u8 unk4D;
    u8 unk4E;
} Sub84474;
typedef struct Obj80084474 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    Sub84474 unk7C;
} Obj80084474;
/* The option parts as structs (the same address): a member by variable index stays inside a loop, where the
   u8 array's base is hoisted. */
typedef struct OptPart {
    u8 label[0x12];
    u8 name[0x12];
    s32 unk24;
    u8 slots;
    u8 _pad29[3];
} OptPart;
/* Three bytes copied as a whole (func_8005B2CC's 4x4 tables). */
typedef struct Blk3 {
    u8 b[3];
} Blk3;
/* A 12- and an 18-byte message copied as a whole, byte-aligned (func_800714FC). */
typedef struct Blk12 {
    u8 b[12];
} Blk12;
typedef struct Blk18 {
    u8 b[18];
} Blk18;
/* 0x24 bytes copied as a whole (func_8005B2CC). */
typedef struct Blk24 {
    u8 b[0x24];
} Blk24;
/* func_8005CC48's task: 1 at 0x7C. */
typedef struct Obj8005CC48 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    s16 unk7C;
} Obj8005CC48;
/* The load queue: sixteen 0x28-byte entries (a live flag at 0, the buffer at 0xC), then its next-free and current pointers
   (D_8004A260 and D_8004A264, which func_800517C8 reads by those names). */
typedef struct Ent28 {
    u8 unk0;
    u8 unk1;
    u8 _pad2[0xA];
    u32 *unkC;
    u8 _pad10[0x18];
} Ent28;
typedef struct Pool28 {
    Ent28 e[16];
    Ent28 *unk280;
    Ent28 *unk284;
} Pool28;
/* The list window D_801F5094[0] as func_80087AEC counts it: its entries (0), rows shown (1) and top (0x24). */
typedef struct Win87AEC {
    s8 unk0;
    s8 unk1;
    u8 _pad2[0x22];
    u16 unk24;
} Win87AEC;
/* func_8007B850's task: from 0x7C its owner and the callback to give back to it. */
typedef struct Sub7B850 {
    Obj8004DEB0 *unk0;
    void (*unk4)();
} Sub7B850;
typedef struct Obj8007B850 {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x72];
    void (*unk74)();
    u8 _pad78[0x4];
    Sub7B850 unk7C;
} Obj8007B850;
/* func_8005E710's task: from 0x7C its frame count (8), box (0x10) and part (0x14), and the box's rectangle (0x18-0x1E). */
typedef struct Sub5E710 {
    u8 _pad0[0x8];
    s16 unk8;
    u8 _padA[0x6];
    u16 unk10;
    u8 _pad12[0x2];
    Obj8004DEB0 *unk14;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Sub5E710;
typedef struct Obj8005E710 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    Sub5E710 unk7C;
} Obj8005E710;
/* func_8004F2CC's task: the eased position's start (rotation 0x40-0x44, position 0x48-0x50), and its part at 0x80. */
typedef struct Obj8004F2CC {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x3C];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 _pad7C[0x2];
    u8 unk7E;
    u8 unk7F;
    Obj8004F6DC *unk80;
} Obj8004F2CC;
/* A ranking entry (func_800B2398): two name pointers and the score at 0xC. */
typedef struct Rank16 {
    u8 *unk0;
    u8 *unk4;
    s32 unk8;
    u32 unkC;
} Rank16;
/* A list of up to 64 entries' presence bits, low word first (func_8007C2F0), at the head of a 16-byte record. */
typedef struct BitRec {
    u32 *bits;
    u8 _pad4[0xC];
} BitRec;
typedef struct Sub7C2F0 {
    u8 _pad0[0x14];
    u16 unk14;         /* 0x90: which list */
    u8 _pad16[0x14];
    u16 unk2A;         /* 0xA6: the current entry, 0xFF for none */
} Sub7C2F0;
typedef struct Obj8007C2F0 {
    u8 _pad0[0x7C];
    Sub7C2F0 unk7C;
} Obj8007C2F0;
/* The ranking page's task (func_800B20A4). */
typedef struct ObjB20A4 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 _pad7C[0x14];
    Obj80056EF4 *unk90;
    u8 _pad94[0x4];
    u8 unk98;
    u8 unk99;
} ObjB20A4;
/* A byte seen as a struct, so it is read and written through a register (D_8019C091 in func_800951B0). */
typedef struct Byte1 {
    s8 v;
} Byte1;
/* An s16 global read as a one-field struct, so its load keeps its place after struct stores (func_80095784). */
typedef struct Half1 {
    s16 v;
} Half1;
/* The shop task func_80052134 starts (func_80052334 runs it): its owner and callback at 0x7C and 0x80, its name label at 0x84,
   and from 0x7C + 0x29 its two letters and the light flag (0x2F). */
typedef struct Sub52134 {
    Obj8004DEB0 *unk0;
    u8 _pad4[0x25];
    u8 unk29;
    u8 _pad2A[0x4];
    u8 unk2E;
    u8 unk2F;
} Sub52134;
typedef struct Obj80052134 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x1];
    u8 unk5;
    u8 _pad6[0x66];
    s32 unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    Obj8004DEB0 *unk7C;
    void (*unk80)();
    Obj80056EF4 *unk84;
    u8 _pad88[0x18];
    u8 unkA0;
    u8 unkA1;
    u8 unkA2;
} Obj80052134;
/* func_8007FB44's sprite task: placed by its part's three letters (func_8007FD48), the part at 0x7C. */
typedef struct Obj8007FB44 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 *unk7C;
} Obj8007FB44;
/* A colour letter's sprite task (func_8007F7B0): func_8007FB44's, with its channel letter at 0x80. */
typedef struct Obj8007F7B0 {
    u8 _pad0[0x5];
    u8 unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 *unkC;
    u8 _pad10[0x4];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 *unk7C;
    u8 unk80;
} Obj8007F7B0;
/* The paint screen's tool data at 0x7C as func_8006D1D8 moves the cursor: the cell size (8), the tool (0x10) and the
 * vertical and horizontal edge arrows (0x24, 0x28). */
typedef struct Sub6D1D8 {
    u8 _pad0[0x8];
    u8 unk8;
    u8 _pad9[0x7];
    u8 unk10;
    u8 _pad11[0x13];
    Obj8004DEB0 *unk24;
    Obj8004DEB0 *unk28;
} Sub6D1D8;
/* func_800A3334's task: from 0x7C its cursor (0x14) and the two choices' labels (0x18, 0x1C; 0x94 is the first). */
typedef struct Sub800A3334 {
    u8 _pad0[0x14];
    Obj8004DEB0 *unk14;
    Obj80056EF4 *unk18;
    Obj80056EF4 *unk1C;
} Sub800A3334;
typedef struct Obj800A3334 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    Sub800A3334 unk7C;
} Obj800A3334;
/* The pilot name's 18 bytes (nine SJIS characters with the '>' and its end), copied whole by func_8009C6DC. */
typedef struct Str18 {
    u8 b[18];
} Str18;
/* The movies func_800A448C plays: each one's file name and frame count. */
typedef struct Movie201 {
    u8 *file;
    u16 frames;
} Movie201;
/* func_800A3088's task from 0x7C, as func_800A310C runs it: the two prompts, the wait count (8), the blink count (0xA), the
   blinking label (0x10), the cursor and the two choices (0x14-0x1C, func_800A3334's). */
typedef struct Sub800A310C {
    Obj8004DEB0 *unk0;
    Obj8004DEB0 *unk4;
    s16 unk8;
    s16 unkA;
    u8 _padC[0x4];
    Obj8004DEB0 *unk10;
    Obj80056EF4 *unk14;
    Obj80056EF4 *unk18;
    Obj80056EF4 *unk1C;
} Sub800A310C;
/* func_8005DAB0's yes/no task: from 0x7C its cursor and the two choices' labels, the choice (0xC), its box (0x18) and the
   answer (0x1A). */
typedef struct Sub5DAB0 {
    Obj8004DEB0 *unk0;
    Obj8004DEB0 *unk4;
    Obj8004DEB0 *unk8;
    s16 unkC;
    u8 _padE[0xA];
    s16 unk18;
    u8 unk1A;
} Sub5DAB0;
typedef struct Obj8005DAB0 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    Sub5DAB0 unk7C;
} Obj8005DAB0;
/* func_80078AAC's task: the slot kind at 0x92, the part's model task at 0x9C (its 0x42 and 0x7C set from 0xA2 and 0xA4), the
   slot and part at 0xA1 and 0xA0, the part number at 0xA6. */
typedef struct Model78AAC {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x2];
    u8 unk4;
    u8 _pad5[0x5];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40;
    u16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x4];
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    u8 _pad64[0xC];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u16 unk7C;      /* the part */
    u16 unk7E;
    u16 unk80;      /* its kind (D_800BCAC0's row) */
    u8 _pad82[0x2];
    struct Obj80078AAC *unk84;
    u16 unk88;
} Model78AAC;
typedef struct Obj80078AAC {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x1A];
    u16 unk92;
    u8 _pad94[0x8];
    Model78AAC *unk9C;
    u8 unkA0;
    u8 unkA1;
    u16 unkA2;
    u16 unkA4;
    u16 unkA6;
} Obj80078AAC;
/* libgpu's DISPENV, and the movie player's helpers defined after it (func_800A46AC). */
typedef struct DispEnvPsx {
    RECT disp;
    RECT screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad0;
    u8 pad1;
} DispEnvPsx;
/* The HUD's double buffer as func_8009A83C sets it up (D_801BCE18, 0x19458 bytes each): its draw and display
   environments, then the frame layouts (D_801BCE88 is buffer 0's f). */
typedef struct HudDb201 {
    DrawEnvPsx draw;   /* 0x00 */
    DispEnvPsx disp;   /* 0x5C */
    HudFrame201 f[10]; /* 0x70 */
    u8 unk458[0x19000];
} HudDb201;
/* libcd's CdlLOC: minute, second, sector, track. */
typedef struct CdLoc4 {
    u8 b[4];
} CdLoc4;
/* func_800ADE38's yes/no box (func_800ADD70 builds it): the cursor and two labels, the choice at 0x88 (1 = yes), the box at
   0x94, the answer at 0x96 and the layout at 0x97 (vertical keys when set); SubADE38 is the same fields from 0x7C. */
typedef struct SubADE38 {
    Obj80056EF4 *unk0;
    Obj80056EF4 *unk4;
    Obj80056EF4 *unk8;
    s16 unkC;
    u8 _padE[0xA];
    s16 unk18;
    u8 unk1A;
    u8 unk1B;
} SubADE38;
typedef struct ObjADE38 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    Obj80056EF4 *unk7C;
    u8 _pad80[0x8];
    s16 unk88;
    u8 _pad8A[0xD];
    u8 unk97;
} ObjADE38;
/* func_8008DF6C's task: the two arrows it opens at 0x7C and 0x80. */
typedef struct ObjDF6C {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    Obj8004DEB0 *unk7C;
    Obj8004DEB0 *unk80;
} ObjDF6C;
/* The list window D_801F5094[0] as func_80088040 fills it: entries (0), rows (1), the rows' text tasks from 0x28 and the
   34-byte text lines from 0x23F. */
typedef struct Win88040 {
    s8 unk0;
    s8 unk1;
    u8 _pad2[0x26];
    Obj8004DEB0 *unk28[5];
    Obj80056EF4 *unk3C[5];
} Win88040;
/* func_800AD4F8's RECT: the same as func_800A5F90's, which retail does not share. */
typedef struct RectAD4F8 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} RectAD4F8;
/* func_800A3564's task: a flag at 1, the yes/no cursor's label at 0x90 (its row in unk4C), a byte at 0x9E. */
typedef struct Obj800A3564 {
    u8 _pad0[0x1];
    u8 unk1;
    u8 _pad2[0x72];
    void (*unk74)();
    u8 _pad78[0x18];
    Obj8004DEB0 *unk90;
    u8 _pad94[0xA];
    u8 unk9E;
} Obj800A3564;
/* A card directory entry (libapi's DIRENTRY), as firstfile (func_80029BB0) and nextfile (func_80029BC0) fill it. */
typedef struct Dir201 {
    char name[20];
    s32 attr;
    s32 size;
    struct Dir201 *next;
    s32 head;
    char system[4];
} Dir201;
/* The card's saves as func_80066CB0 lists them: each one's 0x24-byte title, a halfword and a word from its header. */
typedef struct Save5098 {
    Blk24 title;
    s16 unk24;
    s32 unk28;
} Save5098;
/* A part's offset (x, y, z) as func_80080224 adds them: D_800BCAC0's second pointer, the frame parts' D_800BC428 and the
   per-frame mounts of D_800BC440 (five per frame). */
typedef struct Pos8 {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} Pos8;
typedef struct Tab16Pos {
    Lim16 *p;
    Pos8 *pos;
    u8 _pad8[0x8];
} Tab16Pos;
typedef struct Task3748 {
    u8 _pad0[0x2];
    u8 unk2;
    u8 _pad3[0x3];
    u8 unk6;
    u8 _pad7[0x3];
    s16 unkA;
    u16 unkC;
    u16 unkE;
    u8 _pad10[0x6];
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    u8 _pad46[0x2];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    u8 _pad54[0x18];
    struct Obj8004DEB0 *unk6C;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u16 unk7C;
    u8 _pad7E[0x2];
    struct Obj8004DEB0 *unk80;
    struct Obj8004DEB0 *unk84;
} Task3748;
/* The link menu's cursor task (func_800AB584): the menu's two item tasks at 0x84 and 0x88, reached through 0x7C, and
   the entry index saved at 0x82. */
typedef struct LinkMenu84 {
    u8 _pad0[0x8];
    Obj8004DEB0 *unk8;
    Obj8004DEB0 *unkC;
} LinkMenu84;
typedef struct ObjAB584 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    u8 _pad7C[0x6];
    u8 unk82;
    u8 _pad83[0x9];
} ObjAB584;
/* The garage's part-change task (func_800551B0): its owner at 0x7C, a mode at 0x80 and a word per slot at 0x98, reached
   through 0x7C; the slot (0xA4) and the part (0xA6 plus the signed step at 0xA2). */
typedef struct Garage7C {
    Obj8004DEB0 *unk0;
    s32 unk4;
    u8 _pad8[0x14];
    s32 unk1C[2];
} Garage7C;
typedef struct Obj800551B0 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x2A];
    u8 unkA2;
    u8 _padA3;
    u8 unkA4;
    u8 _padA5;
    u8 unkA6;
} Obj800551B0;
/* The blocks the card load copies out of its 0xE80-byte buffer (func_80067CF0): word-aligned 0x38, 0x40 and 0x60,
   byte-aligned 0x30. */
typedef struct Blk38 {
    s32 w[0xE];
} Blk38;
typedef struct Blk40 {
    s32 w[0x10];
} Blk40;
typedef struct Blk60 {
    s32 w[0x18];
} Blk60;
typedef struct Blk30b {
    u8 b[0x30];
} Blk30b;
/* The title menu's slide (func_8004E894): six items at 0x80, each with a label task at 0x80; the direction (0xAF), the
   step (0xB0) and the selected item (0xAE). */
typedef struct ItemE894 {
    u8 _pad0[0x40];
    s16 unk40;
    s16 unk42;
    u8 _pad44[0x3C];
    struct ItemE894 *unk80;
} ItemE894;
typedef struct ObjE894 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x8];
    ItemE894 *unk80[6];
    u8 _pad98[0x16];
    s8 unkAE;
    s8 unkAF;
    u8 unkB0;
} ObjE894;
/* A HUD window's open/close task (func_8005BF0C, func_8005C6CC): its rectangle at 0x7C and target at 0x8A, reached through 0x7C, and
   its frame layout (0x88). */
typedef struct WinRect7C {
    s16 x, y, w, h;
    s16 unk8, unkA;
    u8 _padC[0x2];
    s16 tx, ty, tw, th;
} WinRect7C;
typedef struct ObjC6CC {
    u8 _pad0;
    u8 unk1;
    u8 _pad2[0x6];
    s16 unk8;
    u8 _padA[0x72];
    s16 unk7C, unk7E, unk80, unk82;
    u8 _pad84[0x4];
    s16 unk88;
} ObjC6CC;
/* A task's head as func_800501BC sets it up: its pool's buffer pair (0x18, 0x1C), its matrix (0x20), its list (0x68). */
typedef struct TaskHead {
    u8 unk0, unk1, unk2, unk3, unk4, unk5, unk6;
    u8 _pad7;
    s16 unk8;
    u8 _padA[0xE];
    u8 *unk18;
    u8 *unk1C;
    MATRIX unk20;
    u8 _pad40[0x28];
    u8 *unk68;
    s32 unk6C;
    u8 _pad70[0x60];
} TaskHead;
/* The list window D_801F5094[0] as func_80088DE4 resets it: its flags (2-0xE), the five item tasks at 0x3C, three words
   at 0x50, the 0x60-byte items from 0x5C, three bytes at 0x23C and the 0x100-byte text at 0x2F0. */
typedef struct Win88DE4 {
    s8 unk0, unk1, unk2, unk3, unk4, unk5, unk6, unk7;
    s8 unk8, unk9, unkA, unkB, unkC, unkD, unkE;
    u8 _padF[0x15];
    s16 unk24;
    s16 unk26;
    u8 _pad28[0x14];
    Obj80056EF4 *unk3C[5];
    s32 unk50[3];
    Item88A18 item[5];
    u8 unk23C[3];
    u8 _pad23F[0xB1];
    u8 unk2F0[0x100];
} Win88DE4;
/* The window D_801F5094[0] as func_800887B8 sets its name: a flag at 9 and the name at 0x2F0. */
typedef struct Name5094 {
    u8 _pad0[0x9];
    u8 unk9;
    u8 _padA[0x2E6];
    u8 name[0x20];
} Name5094;
/* A HUD window's draw task as func_8005B648 (and func_8005C2D0, closing to its centre at 0x8A) starts it: sprite 0x57E (0x14), its frame layout (0x88) by kind, its
   rectangle at 0x7C and sprite at 0x84. */
typedef struct HudWinTask {
    u8 unk0, unk1, unk2, unk3, unk4, unk5;
    u8 _pad6[0x4];
    s16 unkA;
    u8 _padC[0x8];
    s16 unk14;
    s16 unk16;
    u8 _pad18[0x28];
    s16 unk40, unk42, unk44;
    u8 _pad46[0x2];
    s32 unk48, unk4C, unk50;
    u8 _pad54[0x1C];
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    s16 unk7C, unk7E, unk80, unk82;
    s16 unk84, unk86, unk88, unk8A;
    s16 unk8C, unk8E, unk90;
} HudWinTask;
/* The second list window D_80180860[0] as func_80098550 resets it: flags (2-0xF), the five item tasks at 0x64, three
   words at 0x78, the items from 0x264, three bytes at 0x444, and the texts at 0x520 (0x13 bytes) and 0x56C. */
typedef struct Win98550 {
    s8 unk0, unk1, unk2, unk3, unk4, unk5, unk6, unk7;
    s8 unk8, unk9, unkA, unkB, unkC, unkD, unkE, unkF;
    u8 _pad10[0x16];
    s16 unk26;
    u8 _pad28[0x3C];
    Obj80056EF4 *unk64[5];
    s32 unk78[3];
    u8 _pad84[0x1E0];
    Item88A18 item[5];
    u8 unk444[3];
    u8 _pad447[0xD9];
    u8 unk520[0x4C];
    u8 unk56C[0x100];
} Win98550;
/* The shop's buy-list task (func_8008E260): its two arrow tasks at 0x7C and 0x80. */
typedef struct ObjE260 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    Obj8004DEB0 *unk7C;
    Obj8004DEB0 *unk80;
} ObjE260;
/* The parts tables as records (func_80071A18): the price (0x24), energy (0x28), weight (0x2A) and the third stat (0x2C)
 * sit at the same offsets in every kind; the legs' limit at 0x32; the two defences at 0x2E and 0x30 (func_80085640). */
typedef struct PartStat44 {
    u8 _pad0[0x24];
    s32 price;
    u16 en;
    u16 wt;
} PartStat44;
typedef struct PartStat48 {
    u8 _pad0[0x24];
    s32 price;
    u16 en;
    u16 wt;
    u16 x2C;
    u8 _pad2E[0x2];
} PartStat48;
typedef struct PartStat52 {
    u8 _pad0[0x24];
    s32 price;
    u16 en;
    u16 wt;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u16 x32;
    u8 _pad34[0x0];
} PartStat52;
typedef struct PartStat56 {
    u8 _pad0[0x24];
    s32 price;
    u16 en;
    u16 wt;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u16 x32;
    u8 _pad34[0x4];
} PartStat56;
typedef struct PartStat60 {
    u8 _pad0[0x24];
    s32 price;
    u16 en;
    u16 wt;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u16 x32;
    u8 _pad34[0x8];
} PartStat60;
typedef struct PartStat72 {
    u8 _pad0[0x24];
    s32 price;
    u16 en;
    u16 wt;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u16 x32;
    u16 x34;
    u16 x36;
    u16 x38;
    u8 _pad3A[0x6];
    u16 x40;
    u8 _pad42[0x6];
} PartStat72;
typedef struct PartStat96 {
    u8 _pad0[0x24];
    s32 price;
    u16 en;
    u16 wt;
    u8 x2C;
    u8 _pad2D;
    u16 x2E;
    s16 slot[4][6]; /* 0x30: four 12-byte entries, their first two halfwords summed by func_80085640; [0][4] at 0x38 */
} PartStat96;
/* The AC stats screen (func_80085640): the weapons' power tables (24-byte records, the power first), the grade letters,
   its text lines and the radar block. */
typedef struct Power24 {
    u16 v;
    u8 _pad2[0x16];
} Power24;
/* func_8007509C's task: the part kind at 0x90 and the part at 0xA6, reached through 0x7C. */
typedef struct Part7C {
    u8 _pad0[0x14];
    u16 unk14;
    u8 _pad16[0x14];
    u16 unk2A;
} Part7C;
/* A part record seen at its kind's size: the name, then three stats at 0x28 (func_8007509C). */
typedef struct PartRec44 {
    u8 name[0x28];
    u16 unk28;
    u16 unk2A;
} PartRec44;
typedef struct PartRec48 {
    u8 name[0x28];
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 _pad2E[0x2];
} PartRec48;
typedef struct PartRec52 {
    u8 name[0x28];
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 _pad2E[0x6];
} PartRec52;
typedef struct PartRec56 {
    u8 name[0x28];
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 _pad2E[0xA];
} PartRec56;
typedef struct PartRec60 {
    u8 name[0x28];
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 _pad2E[0xE];
} PartRec60;
typedef struct PartRec72 {
    u8 name[0x28];
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 _pad2E[0x1A];
} PartRec72;
typedef struct PartRec96 {
    u8 name[0x28];
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 _pad2E[0x32];
} PartRec96;
/* The link's garage restore task (func_800AA710): whether the link ran (0x7F) and the mode it left (0x81). */
typedef struct Link7F {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x7];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
} Link7F;
/* The emblem menu's grid (func_8005616C): the column (0xA8) and row (0xA9), reached through 0x7C. */
typedef struct Grid7C {
    u8 _pad0[0x2C];
    u8 col;
    u8 row;
} Grid7C;
/* The pad block from D_801A2550 seen as one struct (the pad-block bodies): the latched keys, the two repeat delays, the
   keys held this frame (0x18) and last frame (0x1C). D_801A2550_pad is named in configs/USA/c_syms.fdat201.txt. */
typedef struct PadState {
    s32 rep;
    s16 delay;
    s16 delay2;
    u8 _pad8[0x4];
    s16 delayB;  /* 0x0C: the second pad's (func_800A9AFC) */
    s16 delay2B; /* 0x0E */
    u8 _pad10[0x8];
    s32 press;
    s32 prev;
} PadState;
/* The emblem file menu's task (func_80052BD0): busy flag at 0x80, the box task at 0x84, the cursor (0xA1) and the file
   letters (0xA5, 0xAA), reached through 0x7C. */
typedef struct Menu7C {
    u8 _pad0[0x4];
    s32 unk4;
    Obj8004DEB0 *unk8;
    u8 _padC[0x19];
    s8 unk25;
    u8 _pad26[0x3];
    u8 unk29;
    u8 _pad2A[0x4];
    u8 unk2E;
} Menu7C;
/* The colour picker's task (func_800807CC): its two arrow tasks at 0x84 and 0x88, the entry (0x8C) and the top row
   (0x8D); the entry and top also reached through 0x7C. */
typedef struct Pick7C {
    u8 _pad0[0x8];
    Obj8004DEB0 *unk8;
    Obj8004DEB0 *unkC;
    u8 unk10;
    u8 unk11;
} Pick7C;
typedef struct Obj800807CC {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0xC];
    Obj8004DEB0 *unk84;
    Obj8004DEB0 *unk88;
    u8 unk8C;
    u8 unk8D;
} Obj800807CC;
/* func_8007D254's task through 0x7C: its owner's saved handler (0x80) and the entry (0x84). */
typedef struct Ret7C {
    Obj8004DEB0 *unk0;
    void (*unk4)();
    s8 unk8;
} Ret7C;
/* func_800AEF2C's task through 0x7C: its owner and the cursor (0x88). */
typedef struct Owner7C {
    Obj8004DEB0 *unk0;
    u8 _pad4[0x8];
    u8 unkC;
} Owner7C;
/* The paint menu's task through 0x7C (func_80069D40): the image at 0x88, the entry (0x91) and the name at 0xC4. */
typedef struct PaintMenu7C {
    u8 _pad0[0x8];
    u8 unk8;
    u8 unk9;
    u8 _padA[0x2];
    u32 *unkC;
    u8 _pad10[0x4];
    u8 unk14;
    u8 unk15;
    u8 _pad16[0x32];
    u8 unk48[0x10];
} PaintMenu7C;
/* The ranking entry task (func_800B2AC4): its six label tasks from 0x7C, and through 0x7C the row (0x98), the scroll
   (0x99) and the name task at 0x9C. */
typedef struct Rank7C {
    u8 _pad0[0x1C];
    u8 unk1C;
    u8 unk1D;
    u8 _pad1E[0x2];
    s32 unk20;
} Rank7C;
typedef struct ObjB2AC4 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    Obj8004DEB0 *unk7C, *unk80, *unk84, *unk88, *unk8C, *unk90;
} ObjB2AC4;
/* The overlay's main loop (func_8009B414): the tasks as it runs them (0xD0 bytes: flags 0-5, the light set 6, the draw
   kind 0xA and its arguments 0xC, 0xE, the colour set 0x16, the two buffers' packets 0x18, the matrix 0x20 built from
   the rotation 0x40, the translation 0x48 and the scale 0x58, the object record 0x68 and the parent task 0x6C), the
   active list, and the ten object matrices (rotation, translation, matrix). */
typedef struct Task9B414 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 _pad7[0x3];
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u8 _pad10[0x6];
    u16 unk16;
    u8 *unk18[2];
    MATRIX m;
    SVECTOR rot;
    VECTOR trans;
    VECTOR scale;
    struct Obj2320 *obj;
    struct Task9B414 *parent;
    void (*unk70)();
    void (*unk74)();
    void (*unk78)();
    u8 _pad7C[0x54];
} Task9B414;
typedef struct Obj2320 {
    SVECTOR rot;
    VECTOR trans;
    MATRIX m;
} Obj2320;
typedef struct TaskList5E8 {
    Task9B414 **end;
    Task9B414 *list[1];
} TaskList5E8;
typedef struct EnvPair9B414 {
    DrawEnvPsx draw;
    DispEnvPsx disp;
} EnvPair9B414;
/* The garage part screen's block at 0x7C (func_80078D84): the confirm box flags (0x84, 0x85), the arm weapon parts kept for
   the arms slots (0x86 right, 0x87 left), the list (0x90), the slot (0x92), the model buffer (0x94), the part kind (0x96),
   the model task (0x9C) with its move and saved state (0xA0-0xA4), the part shown (0xA6) and loaded (0xA8), the sound bank
   (0xAB) and its base (0xAC), a box up (0xAE) and the core's option bits (0xB0). */
typedef struct Sub78D84 {
    u8 _pad0[0x8];
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 _padC[0x8];
    u16 unk14;
    u16 unk16;
    s16 unk18;
    u8 unk1A;
    u8 _pad1B[0x5];
    Model78AAC *unk20;
    u8 unk24;
    u8 unk25;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 _pad2E;
    u8 unk2F;
    u16 unk30;
    u8 unk32;
    u8 _pad33;
    u16 unk34;
} Sub78D84;
typedef struct Part78D84 {
    u8 _pad0[0x74];
    void (*unk74)();
    u8 _pad78[0x4];
    Sub78D84 sub;
} Part78D84;
#endif /* AC1_FDAT201_H */
/* The shop's stats panel (func_80090E88): each category's part records as it reads them (the two name lines, the
   price, then the stats it formats or looks up), the weapons' 24-byte records (D_800BB314's view starts 0x14 in),
   the label lists and the value strings. */
typedef struct ShopHead {
    u8 name[0x12];
    u8 name2[0x12];
    s32 price;
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u8 x32;
    u8 x33;
    u8 x34;
    u8 x35;
    u8 x36;
    u8 _pad37;
    u16 x38;
    u8 _pad3A;
    u8 x3B;
} ShopHead;
typedef struct ShopCore {
    u8 name[0x12];
    u8 name2[0x12];
    s32 price;
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u16 x32;
    u8 x34;
    u8 x35;
    u8 x36;
    u8 _pad37;
} ShopCore;
typedef struct ShopLegs {
    u8 name[0x12];
    u8 name2[0x12];
    s32 price;
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u16 x32;
    u8 _pad34[0x2];
    u16 x36;
    u8 _pad38[0x8];
    u16 x40;
    u8 x42;
    u8 _pad43[0x5];
} ShopLegs;
typedef struct ShopRec52 {
    u8 name[0x12];
    u8 name2[0x12];
    s32 price;
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u8 _pad32[0x2];
} ShopRec52;
typedef struct ShopRec52b {
    u8 name[0x12];
    u8 name2[0x12];
    s32 price;
    u16 x28;
    u16 x2A;
    u8 x2C;
    u8 _pad2D;
    u16 x2E;
    u8 x30;
    u8 x31;
    u8 _pad32[0x2];
} ShopRec52b;
typedef struct ShopRec48 {
    u8 name[0x12];
    u8 name2[0x12];
    s32 price;
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
} ShopRec48;
typedef struct ShopRec44 {
    u8 name[0x12];
    u8 name2[0x12];
    s32 price;
    u16 x28;
    u16 x2A;
} ShopRec44;
typedef struct ShopRec44b {
    u8 name[0x12];
    u8 name2[0x12];
    s32 price;
    u8 x28;
    u8 _pad29[0x3];
} ShopRec44b;
typedef struct ShopRec96 {
    u8 name[0x12];
    u8 name2[0x12];
    s32 price;
    u16 x28;
    u16 x2A;
    u8 x2C;
    u8 x2D;
    u8 _pad2E[0x32];
} ShopRec96;
typedef struct ShopWpn {
    u8 _pad0[0x6];
    u8 x6;
    u8 _pad7;
    u16 x8;
    u8 _padA[0x2];
    u16 xC;
    s16 xE;
    u8 x10;
    u8 x11;
    u8 x12;
    u8 _pad13;
    u16 power;
    u8 _pad16[0x2];
} ShopWpn;
/* The AC build (func_8009C964): the AC record it fills at D_800411F4 (0x39C per AC), its weapon slots, and the part
   tables as it reads them. */
typedef struct AcWpnBlk {
    u8 flags;
    u8 x13;
    u16 power;
} AcWpnBlk;
typedef struct AcWpn16 {
    s16 v[8];
} AcWpn16;
typedef struct AcBack6 {
    u8 a;
    u8 b;
    u16 c;
    u8 d;
    u8 e;
} AcBack6;
typedef struct AcWpn {
    u8 type;
    u8 x1;
    u8 x2;
    u8 x3;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 x7;
    u8 x8;
    u8 x9;
    u8 xA;
    u8 xB;
    u8 xC;
    u8 _padD;
    u16 xE;
    u16 x10;
    u16 x12;
    s16 x14;
    s16 x16;
    u16 x18;
    u16 x1A;
    u16 x1C;
    u16 x1E;
    u16 x20;
    u8 x22;
    u8 x23;
    AcWpnBlk x24;
    s16 x28;
    AcWpn16 x2A;
    u8 _pad3A[0x2];
} AcWpn;
typedef struct AcSpec {
    u32 x0 : 16;
    u32 f16 : 1;
    u32 f17 : 1;
    u32 f18 : 1;
    u32 f19 : 1;
    u32 : 4;
    u32 x3 : 8;
    u8 _pad4;
    u8 x5;
    u8 x6;
    u8 x7;
    u8 x8;
    u8 x9;
    u8 xA;
    u8 xB;
    u8 xC;
    u8 xD;
    u8 xE;
    u8 xF;
    u16 x10;
    u16 x12;
    u16 x14;
    u16 x16;
    u16 x18;
    u16 x1A;
    u16 x1C;
    s16 x1E;
    u8 x20;
    u8 x21;
    u8 x22;
    u8 x23;
    u8 x24;
    u8 x25;
    s8 x26;
    s8 x27;
    u8 x28;
    u8 x29;
    u8 x2A;
    u8 x2B;
    u8 x2C;
    u8 x2D;
    u8 x2E;
    u8 x2F;
    u8 x30;
    u8 x31;
    u16 x32;
    u16 x34;
    u16 x36;
    u16 x38;
    u16 x3A;
    u8 _pad3C[0x18];
    u8 x54[0x10];
    AcBack6 x64;
    s16 x6A;
    u8 x6C[0x18];
    u8 x84;
    u8 _pad85;
    AcWpn wpn[4];
    u8 _pad176[0x226];
} AcSpec;
/* A weapon's record (D_800BB300 arm weapons from 8, D_800BB3C0 back weapons, D_800BB540 the rest). */
typedef struct WpnRec {
    u8 type;
    u8 x1;
    u8 x2;
    s8 x3;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 x7;
    u16 x8;
    u16 xA;
    u16 xC;
    u16 xE;
    u8 x10;
    u8 x11;
    AcWpnBlk x12;
    s16 x16;
} WpnRec;
/* The generator's four 12-byte slots from 0x2E, by a weapon's x6. */
typedef struct GenSlot {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
    u16 e;
    s16 f;
} GenSlot;
typedef struct GenRec {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u8 x2C;
    u8 _pad2D;
    GenSlot slot[4];
    u8 _pad5E[0x2];
} GenRec;
typedef struct LegsRec {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u16 x32;
    u16 x34;
    u8 _pad36[0x2];
    u16 x38;
    u8 x3A;
    u8 _pad3B;
    u16 x3C;
    u16 x3E;
    u16 x40;
    u8 x42;
    u8 _pad43;
    u16 x44;
    u8 _pad46[0x2];
} LegsRec;
typedef struct HeadRec {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u8 x32;
    u8 x33;
    u8 x34;
    u8 x35;
    u8 x36;
    u8 _pad37;
    u16 x38;
    u8 x3A;
    u8 x3B;
} HeadRec;
typedef struct CoreRec {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u8 _pad32[0x2];
    u8 x34;
    u8 x35;
    u8 _pad36[0x2];
} CoreRec;
typedef struct ArmsRec {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
    u16 x30;
    u8 _pad32[0x2];
} ArmsRec;
typedef struct BackRec {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u16 x2C;
    AcBack6 x2E;
} BackRec;
typedef struct BigRec {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u8 _pad2C[0x2];
    u16 x2E;
    u8 x30;
    u8 x31;
    u8 _pad32[0x2];
} BigRec;
typedef struct Rec44 {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
} Rec44;
typedef struct Rec48 {
    u8 _pad0[0x28];
    u16 x28;
    u16 x2A;
    u16 x2C;
    u16 x2E;
} Rec48;
typedef struct FrameRec {
    u8 *bytes;
    s8 x4;
    u8 _pad5;
    u16 x6;
    u16 x8;
    u16 xA;
    u16 xC;
    u8 _padE[0x2];
} FrameRec;
typedef struct CoreFit {
    u8 core;
    u8 _pad1[0x3];
    u8 *arms;
    u8 *legs;
} CoreFit;

typedef struct { u8 a; u8 b; } Set2_8663;
/* D_801F3814 as its 64 records: the lowest and highest rank, then the kind (func_80086FFC). */
typedef struct Ent801F3814 {
    s8 lo;
    s8 hi;
    s8 kind;
    u8 pad;
} Ent801F3814;
/* fork: a double as its two words (soft-float helpers) */
typedef struct DW64 {
    u32 lo;
    u32 hi;
} DW64;
/* fork: a double as its two words with a signed high word (the arithmetic shift) */
typedef struct DW64S {
    u32 lo;
    s32 hi;
} DW64S;
/* fork: a double and its two words (the soft-float compares and __subdf3) */
typedef union DF64 {
    double d;
    DW64 w;
} DF64;
/* fork: a TMD object entry (func_800B597C) */
typedef struct TmdObj597C {
    u32 vert;
    u32 nvert;
    u32 normal;
    u32 nnormal;
    u32 prim;
    u32 nprim;
    s32 scale;
} TmdObj597C;
