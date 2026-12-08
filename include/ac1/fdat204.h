/* AC1's fdat204.h, types and macros only (tools/ac1_types.py; generated, do not edit). */
#ifndef AC1_FDAT204_H
#define AC1_FDAT204_H

#include "common.h"
/* fork: addition (the next 3 lines) */
#define RG_GAP_VTX 0x50
#define RG_GAP_MAT 0x8C
#include "ac1/render.h"

/* @types */
typedef struct Elem8004EDA8 {
    u8 _pad0[0x10];
    s16 unk10;
} Elem8004EDA8;

typedef struct Sub8004EDA8 {
    u8 _pad0[0xC];
    u16 unkC[1];
} Sub8004EDA8;

typedef struct Sub8004F0B8 {
    s16 unk0;
    u8 _pad2[0x6];
} Sub8004F0B8;

typedef struct Obj8004EDA8 {
    u8 unk0;
    u8 _pad1[0x1];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x6];
    s16 unkA;
    s16 unkC;
    u8 _padE[0xE];
    Sub8004EDA8 *unk1C;
    Sub8004F0B8 unk20;
    Sub8004F0B8 unk28;
    Sub8004F0B8 unk30;
    Sub8004F0B8 unk38;
    Sub8004F0B8 unk40;
    Sub8004F0B8 unk48;
} Obj8004EDA8;

typedef struct Obj8004F0B8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Obj8004F0B8;

typedef struct Elem80053658 {
    u8 _pad0[0x7C];
} Elem80053658;

typedef struct Elem80056180 {
    u8 unk0;
    u8 _pad1[0x17];
} Elem80056180;

typedef struct Obj8006FBC0 {
    u8 _pad0[0x4];
    s32 unk4[8];
    s32 unk24[8];
    s32 unk44[8];
} Obj8006FBC0;

typedef struct Obj80073138 {
    s32 unk0;
    u8 _pad4[0x4];
    Obj8004F0B8 unk8;
    Obj8004F0B8 unk10;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u8 _pad1E[0xC];
    u16 unk2A;
    u8 _pad2C[0x2];
    s16 unk2E;
    u8 _pad30[0x6];
    u16 unk36;
    u8 _pad38[0x4];
    u8 unk3C;
    u8 unk3D;
    u8 _pad3E[0x3];
    u8 unk41;
    u8 _pad42[0x6];
    struct Obj80073138 *unk48;
    u8 _pad4C[0x4];
    void (*unk50)(struct Obj80073138 *, u8);
    void (*unk54)(struct Obj80073138 *, s32, s32);
    void (*unk58)();
    void (*unk5C)();
    s32 unk60;
    Obj8004EDA8 unk64;
    u8 _padB4[0x18];
    s16 unkCC;
    s16 unkCE;
    s16 unkD0;
    s16 unkD2;
    u8 _padD4[0x34];
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    u8 _pad110[0x38];
    u16 unk148;
    u8 _pad14A[0x12];
    s32 unk15C;
} Obj80073138;

typedef struct Obj80074314 {
    u8 _pad0[0x164];
    u16 unk164;
} Obj80074314;

typedef struct Sub80077EAC {
    u8 _pad0[0x4];
} Sub80077EAC;

typedef struct Obj80077CD8 {
    s32 unk0;
    u8 _pad4[0x50];
    void (*unk54)(struct Obj80077CD8 *, s32);
} Obj80077CD8;

typedef struct Sub80078460 {
    u8 _pad0[0x11];
    u8 unk11;
} Sub80078460;

/* fork: addition (the next 19 lines) */
/* The block a player's target is tracked in (Obj80077EAC.unk398). */
typedef struct TargetBlk {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    Sub80077EAC *unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s32 unk14;
    s32 unk18;
    s16 unk1C[0x8];    /* 0x1C, 0x24: the camera and its target, as last set (func_80081A00) */
    SVECTOR unk2C;
    s32 unk34;         /* 0x34: counts its frames */
} TargetBlk;

typedef struct Obj80077EAC {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 _pad10[0x3C];
    Sub80078460 *unk4C;
    u8 _pad50[0x1C4];
    u16 unk214;
    u16 unk216;
    u8 _pad218[0x49];
    u8 unk261;
    u8 _pad262[0xE];
    u16 unk270;
    u8 _pad272[0x16];
    u16 unk288;
    u16 unk28A;
    u16 unk28C;
    u16 unk28E;
    u8 _pad290[0x4];
    u16 unk294;
    u16 unk296;
    u8 _pad298[0x13];
    u8 unk2AB;
    u8 unk2AC;
    u8 unk2AD;
    u8 _pad2AE[0x10];
    u16 unk2BE;
    Sub80077EAC unk2C0;
    u8 _pad2C4[0xD0];
    Obj80077CD8 *unk394;
    TargetBlk *unk398; /* fork: pad typed */
} Obj80077EAC;

typedef struct Sub80082384 {
    u8 _pad0[0x6];
} Sub80082384;

typedef struct Obj80082384 {
    u8 _pad0[0x8];
    s32 unk8;
    u8 _padC[0xC];
    Sub80082384 unk18;
    u8 unk1E;
    u8 unk1F;
    u8 unk20;
    u8 unk21;
} Obj80082384;

typedef struct Sub8008800C {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Sub8008800C;

typedef struct Obj8008800C {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 _pad6[0x2];
    s32 unk8;
    u8 _padC[0x2];
    s16 unkE;
    u8 _pad10[0x2];
    s16 unk12;
    u8 _pad14[0x4];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    u16 unk22;
    Sub8008800C unk24;
    s16 unk2A;
    u8 _pad2C[0x4];
    s32 unk30;
    u32 unk34;
    s32 unk38;
    u8 _pad3C[0x7C];
    union { u8 b[4]; s16 h; } unkB8;
    u16 unkBC;
    u16 unkBE;
} Obj8008800C;

typedef struct Sub8004DE88 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Sub8004DE88;

typedef struct Sub8004EFB8 {
    s16 unk0;
    u8 _pad2[0x6];
} Sub8004EFB8;

typedef struct Elem8004ECA8 {
    u8 _pad0[0x10];
    s16 unk10;
} Elem8004ECA8;

typedef struct Sub8004ECA8 {
    u8 _pad0[0xC];
    u16 unkC[1];
} Sub8004ECA8;

typedef struct Obj8004DE88 {
    u8 unk0;
    u8 _pad1;
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x6];
    s16 unkA;
    s16 unkC;
    u8 _padE[0xE];
    Sub8004ECA8 *unk1C;
    Sub8004EFB8 unk20;
    Sub8004EFB8 unk28;
    Sub8004EFB8 unk30;
} Obj8004DE88;

typedef struct Obj800558A8 {
    s16 unk0;
    u8 _pad2[0x2];
    s16 unk4;
    u8 _pad6[0x8];
    s16 unkE;
    s16 unk10;
    u8 _pad12[0xE];
    void *unk20;
    s32 *unk24;
} Obj800558A8;

typedef struct Elem8005460C {
    u8 _pad0[0x12];
    s16 unk12;
    u8 _pad14[0x68];
} Elem8005460C;

typedef struct Obj80055E20 {
    u8 _pad0[0x20];
    Elem8005460C *unk20;
} Obj80055E20;

typedef struct Obj800718B4 {
    s32 unk0;
    u8 _pad4[0x4];
    s32 unk8;
    s32 unkC;
    u8 _pad10[0x4];
    s32 unk14;
} Obj800718B4;

typedef struct Sub8007618C {
    u8 _pad0[0x2];
    u8 unk2;
} Sub8007618C;

typedef struct Obj8007618C {
    u8 _pad0[0x8];
    u8 unk8[0x39];
    u8 unk41;
    u8 _pad42[0xE];
    void (*unk50)(struct Obj8007618C *, u8);
    u8 _pad54[0x10];
    Sub8007618C unk64;
    u8 _pad67[0xE1];
    u16 unk148;
    u8 _pad14A[0x12];
    s32 unk15C;
} Obj8007618C;

typedef struct Obj8007A108 {
    u8 _pad0[0x3];
    u8 unk3;
    u8 _pad4[0x2];
    u8 unk6;
} Obj8007A108;

typedef struct Obj80085394 {
    u8 _pad0[0x10];
    s8 unk10;
    u8 _pad11[0x1];
    s16 unk12;
    void (*unk14)(struct Obj80085394 *);
    u16 unk18;
    u16 unk1A;
    s16 unk1C;
    u16 unk1E;
    s16 unk20;
    u8 _pad22[0x96];
    s16 unkB8;
    u16 unkBA;
    u16 unkBC;
    u8 _padBE[0x2];
} Obj80085394;

typedef struct Obj80085510 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 _pad6[0x12];
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u8 _pad1E[0x2];
    u16 unk20;
    u16 unk22;
    u16 unk24;
    u8 _pad26[0xA0];
    u16 unkC6;
    u16 unkC8;
    u16 unkCA;
} Obj80085510;

typedef struct Obj80087A24 {
    u8 _pad0[0x1E];
    u16 unk1E;
    u8 _pad20[0x8];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 _pad2B[0x8D];
    u8 unkB8;
    u8 unkB9;
    u8 unkBA;
    u8 _padBB[0x3];
    u16 unkBE;
} Obj80087A24;

typedef struct Elem8004C840 {
    s16 unk0;
    u8 _pad2[0x2];
    u32 *unk4;
} Elem8004C840;

typedef struct Obj8006C810 {
    u8 _pad0[0x6];
    s16 unk6;
} Obj8006C810;

typedef struct Obj8006CF18 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 _pad6[0x2];
    u16 unk8;
    u16 unkA;
    u16 unkC;
} Obj8006CF18;

typedef struct Obj8006E3F4 {
    u8 _pad0[0x50];
    u16 unk50;
    u16 unk52;
    u16 unk54;
    u8 _pad56[0x2];
    u16 unk58;
    u16 unk5A;
    u16 unk5C;
    u8 _pad5E[0x2];
    s32 unk60;
    u8 _pad64[0x3A];
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s32 unkA4;
    u8 _padA8[0x28];
    s32 unkD0;
    u8 _padD4[0x10];
    s32 unkE4;
} Obj8006E3F4;

typedef struct Obj8007789C {
    u8 _pad0[0xE];
    s16 unkE;
} Obj8007789C;

typedef struct Sub8007789C {
    u8 _pad0[0x20];
    void (*unk20[1])(Obj8007789C *);
} Sub8007789C;

typedef struct Sub8007618C_fdat202 {
    u8 unk0;
    u8 _pad1[0x1];
    u8 unk2;
    u8 unk3;
    u8 _pad4[0x6];
    s16 unkA;
    s16 unkC;
    u8 _padE[0xE];
    Sub8004ECA8 *unk1C;
    Sub8004EFB8 unk20;
    Sub8004EFB8 unk28;
    Sub8004EFB8 unk30;
    Sub8004EFB8 unk38;
    Sub8004EFB8 unk40;
    Sub8004EFB8 unk48;
} Sub8007618C_fdat202;

typedef struct Obj80072180 {
    Sub8004DE88 unk0;
    Sub8004DE88 unk8;
    Sub8004DE88 unk10;
    Sub8004DE88 unk18;
    Sub8004DE88 unk20;
    u8 _pad28[0x4];
    struct Obj80072180 *unk2C;
} Obj80072180;

typedef struct Obj800851A8 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 _pad6[0x12];
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 _pad1B;
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u8 _pad22[0x2];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u8 _pad2A[0x8E];
    u16 unkB8;
    u16 unkBA;
    u16 unkBC;
    u8 _padBE[0x2];
    u8 unkC0;
    u8 unkC1;
    u8 unkC2;
} Obj800851A8;

typedef struct Obj80087A24_fdat202 {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 _pad6[0x12];
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 _pad26[0x2];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 _pad2B[0x8D];
    u8 unkB8;
    u8 unkB9;
    u8 unkBA;
    u8 _padBB[0x3];
    u16 unkBE;
} Obj80087A24_fdat202;

typedef struct Obj80077854 {
    u8 _pad0[0xE];
    s16 unkE;
} Obj80077854;

typedef struct Sub800507B8 {
    s16 unk0;
    s16 unk2;
} Sub800507B8;

typedef struct Elem80073290 {
    s32 unk0;
    u8 _pad4[0x4];
    Sub8004DE88 unk8;
    u8 _pad10[0x22];
    u16 unk32;
    u8 _pad34[0x36];
    u16 unk6A;
    u16 unk6C;
    u8 _pad6E[0x102];
} Elem80073290;

typedef struct Sub80076D7C {
    u8 _pad0[0x6];
    s16 unk6;
} Sub80076D7C;

typedef struct Obj80076D7C {
    u8 _pad0[0x4];
    Sub80076D7C *unk4;
} Obj80076D7C;

typedef struct Elem80081FD0 {
    u8 _pad0[0x6];
    s16 unk6;
    u8 _pad8[0xA]; /* fork: pad split into fields */
    s16 unk12;
    u8 _pad14[0xCC];
} Elem80081FD0;

typedef struct Sub80083FDC {
    u8 unk0;
    u8 _pad1[0x7];
} Sub80083FDC;

typedef struct Obj80083FDC {
    u8 _pad0[0xE];
    s16 unkE;
    u8 _pad10[0x2];
    s16 unk12;
    u8 _pad14[0x4];
    Sub80083FDC unk18;
    s32 unk20;
    u16 unk24;
    s16 unk26;
    u16 unk28;
    u16 unk2A;
    u8 unk2C;
    u8 unk2D;
    u8 _pad2E[0x96];
    u16 unkC4;
    u16 unkC6;
    u16 unkC8;
    u8 _padCA[0x2];
    u8 unkCC;
    u8 unkCD;
    u8 unkCE;
} Obj80083FDC;

typedef struct Elem80083FDC {
    u8 _pad0[0x6];
    u16 unk6;
    u16 unk8;
    u8 _padA[0x2];
    s32 unkC;
    s32 unk10;
    u8 _pad14[0x4];
    u16 unk18;
    u8 unk1A[4];
    u8 unk1E[4];
    u8 _pad22[0x4];
    u8 unk26;
    u8 unk27;
    u8 unk28;
    u8 _pad29[0x3];
    s32 unk2C;
} Elem80083FDC;

typedef struct Obj800842F8 {
    u8 _pad0[0x12];
    s16 unk12;
} Obj800842F8;

typedef struct Sub8007229C {
    void (*unk0)();
    void (*unk4)();
} Sub8007229C;

typedef struct Elem8007229C {
    u8 _pad0[0x2C];
    Sub8007229C *unk2C;
    u8 _pad30[0x10];
} Elem8007229C;

typedef struct Obj80088DA0 {
    u8 _pad0[0x2C];
    Sub8007229C *unk2C;
    u8 _pad30[0x24];
    void (*unk54)();
} Obj80088DA0;

typedef struct Elem80016D64 {
    s16 unk0;
    s8 unk2;
    u8 _pad3[7];
} Elem80016D64;

typedef struct Elem80051FF8 {
    u8 _pad0[0x2];
    s16 unk2;
    u16 unk4;
    u16 unk6;
    s16 unk8;
} Elem80051FF8;

typedef struct Obj80052658 {
    u8 _pad0[0x8];
    s32 unk8;
} Obj80052658;

typedef struct Sub80055AA0 {
    u8 _pad0[0x14];
} Sub80055AA0;

typedef struct Elem80055AA0 {
    u8 _pad0[0x14];
    Sub80055AA0 unk14;
    Sub80055AA0 unk28;
    Sub80055AA0 unk3C;
    u8 _pad50[0x18];
} Elem80055AA0;

typedef struct Elem80056434 {
    u8 _pad0[0x5C];
} Elem80056434;

typedef struct Sub80056434 {
    u8 _pad0[0x14];
} Sub80056434;

typedef struct Obj80056434 {
    Elem80056434 unk0[3];
    Sub80056434 unk114;
    u8 _pad128[0x14];
} Obj80056434;

typedef struct Sub8007286C {
    void (*unk0)();
} Sub8007286C;

typedef struct Elem8007286C {
    u8 _pad0[0x6];
    s16 unk6;
    u8 _pad8[0xC];
    Sub8007286C *unk14;
    u8 _pad18[0x4];
    u16 unk1C;
    u8 _pad1E[0x16];
} Elem8007286C;

typedef struct Sub80071188 {
    u32 unk0;
    u8 _pad4[0x8];
    u16 unkC[4];
} Sub80071188;

typedef struct Sub80071188_unk4 {
    u8 _pad0[0x12];
    u16 unk12;
} Sub80071188_unk4;

typedef struct Elem80071188 {
    u8 _pad0[0x2];
    u16 unk2;
} Elem80071188;

typedef struct Obj80071188 {
    Sub80071188 *unk0;
    Sub80071188_unk4 *unk4;
    s32 *unk8;
} Obj80071188;

typedef struct Elem8004CF0C {
    u16 unk0;
    s8 unk2;
    u8 _pad3[0x3];
    u8 unk6;
    u8 _pad7[0x3];
} Elem8004CF0C;

typedef struct Sub8004CF0C {
    s16 unk0;
    u8 _pad2[0x8];
} Sub8004CF0C;

typedef struct Sub800707D0 {
    u16 unk0_0 : 3;
    u16 unk0_3 : 12;
    u16 unk0_15 : 1;
} Sub800707D0;

typedef struct Obj800707D0 {
    u8 _pad0[0x5C];
    s32 unk5C[3];
    s32 unk68[3];
    u8 _pad74[0x20];
    s32 *unk94;
    u8 _pad98[0x4];
    u32 unk9C;
    u8 _padA0[0x8];
    Sub800707D0 unkA8[4];
    u8 _padB0[0x10];
    Sub8004DE88 *unkC0[4];
} Obj800707D0;

typedef struct Obj8006FB14 {
    s16 unk0;
    u8 _pad2[0x2];
    s16 unk4;
    u8 _pad6[0x2];
    s16 unk8;
    u8 _padA[0x2];
    s16 unkC;
} Obj8006FB14;

typedef struct Sub80076548 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Sub80076548;

typedef struct Sub80075350 {
    u8 _pad0[0x14];
    u16 unk14;
} Sub80075350;

typedef struct Obj8007618C_fdat202 {
    Sub80075350 *unk0;
    u8 _pad4[0x4];
    Sub8004DE88 unk8;
    Sub8004DE88 unk10;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u8 _pad1E[0xC];
    u16 unk2A;
    u8 _pad2C[0xA];
    u16 unk36;
    u8 _pad38[0x4];
    s8 unk3C;
    u8 unk3D;
    u8 _pad3E[0x2];
    u8 unk40;
    u8 unk41;
    u8 _pad42[0x6];
    struct Obj8007618C_fdat202 *unk48;
    s32 unk4C;
    void (*unk50)(struct Obj8007618C_fdat202 *, u8);
    void (*unk54)(struct Obj8007618C_fdat202 *, s32, s32);
    void (*unk58)();
    void (*unk5C)();
    s32 unk60;
    Sub8007618C_fdat202 unk64;
    u8 _padB4[0x18];
    Sub8004DE88 unkCC;
    u8 _padD4[0x8];
    Sub80076548 unkDC;
    Sub80076548 unkEC;
    u8 _padFC[0xC];
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    u8 _pad110[0x38];
    u16 unk148;
    u8 _pad14A[0x12];
    s32 unk15C;
    u16 unk160;
    u16 unk162;
} Obj8007618C_fdat202;

typedef struct Obj800852B0 {
    u8 _pad0[0x6];
    s16 unk6;
    u8 _pad8[0x8];
    u8 unk10;
    u8 _pad11[0x1];
    s16 unk12;
    void (*unk14)();
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 _pad1D[0x9B];
    s16 unkB8;
    s16 unkBA;
    s16 unkBC;
} Obj800852B0;

typedef struct Elem800852B0 {
    u16 unk0;
    u8 _pad2[0x2];
    s16 unk4;
    s16 unk6;
} Elem800852B0;

typedef struct Sub800852B0 {
    u8 unk0;
    u8 _pad1[0x7];
} Sub800852B0;

typedef struct Obj80072330 {
    Elem8007286C unk0[0x200];
    Elem8007286C *unk6800[0x80];
    u16 unk6A00;
} Obj80072330;

/* @externs */
/* fork: addition (the next 6 lines) */
/* Two cameras: the render block just before its area and cam (D_801B4F60, D_801B4F74). */
typedef struct CamView {
    s32 area;
    CamPose pose;
} CamView;
#define RG_VIEW ((CamView *)((u8 *)&gRenderGlobal + 0x7290))

typedef struct Elem800561A8 {
    u32 *ot[2];
    u8 unk8[0x128];
    DrawBuf buf;
} Elem800561A8;
typedef struct Obj800561A8 {
    s32 cur;
    Elem800561A8 unk4[2];
} Obj800561A8;
/* A LINE_F3 with its corners as halfwords. */
typedef struct LineF3 {
    u32 tag;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    u32 pad;
} LineF3;
typedef struct Sub8005218C {
    s16 unk0;
    s16 unk2;
} Sub8005218C;
/* @externs: GTE render paths (fork) */
/* What D_801AB6F0 holds in a two-player mission: each player's record, then the two actors. */
typedef struct MissionPair {
    struct {
        u8 unk0[0xA];
        s16 id;
        u8 unkC[0x20];
    } rec[2];
    Actor actor[2];
} MissionPair;
#endif /* AC1_FDAT204_H */
