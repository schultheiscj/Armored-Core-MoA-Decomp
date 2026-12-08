#ifndef FDAT015_H
#define FDAT015_H

#include "common.h"
#include "overlay.h"  /* the overlays' shared types */
#include "ac1/fdat010.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"

/* @decls (tools/portlib.py) */
void func_800A3A70(Obj801C5B1C *arg0);
Sub801C5B1C *func_80077D28(s32 arg0);
s32 func_800A39B4(Obj801C5B1C *arg0, s32 arg1, Elem801C5C6C **arg2, ...);
void func_800A3CB4(Obj801C5F98 *arg0);
Sub801C5F98 *func_8007927C(s32 arg0);
void func_800A3BD4(OvZone *arg0);
void func_800A4038(Obj801C5F98 *arg0);
void func_800A3CEC(OvTrigBox *arg0);
void func_80053FEC(OvMotion *arg0, OvVec *arg1);
void func_800A604C();
extern OvNode D_801E49D8[];
extern OvVec D_8003EA48;
void func_8007B598(OvActor *arg0, s32 arg1, OvVec *arg2);
void func_8007B6FC(OvActor *arg0, s32 arg1, OvNode *arg2);
void func_8007B684();
void func_800A9944(OvActor *arg0);
u16 func_80079508(void);
void func_800A9C40(OvActor *arg0, s32 arg1);
s32 func_800A794C(OvActor *arg0, s32 arg1, ...);
void func_800A91A8();
void func_800A9604();
void func_800A5D78();
void func_80054AC8(OvMotion *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_80028E74(s32 arg0);
s32 func_800541C0(OvVec *arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_8007A3E4(OvActor *arg0, OvVec *arg1, OvVec *arg2, s32 arg3);
void func_8007A580(OvActor *arg0, OvVec *arg1, OvVec *arg2, OvVec *arg3);
void func_80054154(OvMotion *arg0, s32 arg1, OvVec *arg2);
void func_80014AE8(s32 arg0, OvVec *arg1);
OvActor *func_80073154(OvActor *arg0, OvVec *arg1, s32 arg2, s32 arg3);
extern OvActor D_801E7248[];
void func_80089654(OvActor *arg0, OvActor *arg1, OvBurst *arg2, OvVec *arg3, OvVec *arg4);
void func_8008D56C(OvActor *arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8008CBC0(s32 arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 *arg4);
s32 func_8007A1BC();
void func_800802D0(OvActor *arg0, OvVec *arg1, OvBurst *arg2);
void func_800A7604(OvActor *arg0, s32 arg1);
s32 func_80015138(s32 arg0);
void func_800A76B8(OvActor *arg0, s32 arg1, OvVec *arg2);
s32 func_8002C0F4(void);
void func_800A7660(OvActor *arg0, s32 arg1, OvVec *arg2);
s32 func_80079828();
void func_800155DC();
void func_8007B024(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_8007B38C(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4, OvVec *arg5);
void func_800A6DBC();
s32 func_8007B354(OvActor *arg0, s32 arg1);
extern u8 D_8007C088[];
void func_8007D50C(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, OvVec *arg4, s32 arg5, void *arg6);
void func_8007E120(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_8007DF0C(OvActor *arg0, u8 arg1, u8 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
s32 func_8007BBAC(OvActor *arg0);
s32 func_80055138(OvMotion *arg0, OvVec *arg1);
s32 func_80054D24(OvMotion *arg0);
extern u8 D_8007BD64[];
void func_8007C9B8(OvActor *arg0, s32 arg1, s32 arg2, void *arg3);
void func_800A5944(OvActor *arg0);
void func_80052F78(s32 arg0, OvVec *arg1, s32 arg2, s32 arg3);
extern u8 *D_801EA9D0;
s32 func_80052D88(s32 arg0, u8 *arg1, OvVec *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 func_80014790(OvVec *arg0, s32 arg1, s32 arg2, OvVec *arg3);
s16 func_800137A8(s32 arg0, s32 arg1, s32 arg2);
extern OvWorld D_801E65E8;
s32 func_80055190(OvMotion *arg0, OvVec *arg1);
void func_8007E19C(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8007B7B0(OvActor *arg0, OvVec *arg1);
void func_800A59EC(OvActor *arg0, OvDef *arg1);
void func_800A59C4(OvActor *arg0, OvDef *arg1);
void func_8007DFD4(OvActor *arg0, u8 arg1, u8 arg2);
void func_800A5A5C(OvActor *arg0, OvDef *arg1);
void func_800A5A78(OvActor *arg0, OvDef *arg1);
void func_800A6638(OvActor *arg0, OvDef *arg1, OvBurst *arg2);
extern OvGraph D_801E46D8;
s32 func_800A6EC0(OvNode *arg0, s32 arg1);
void func_800A9074(OvActor *arg0);
extern OvHitSet D_800AB8C4[];
s32 func_8007B0D8(OvActor *arg0, OvHitSet *arg1);
void func_800A8CB0(OvActor *arg0, OvAttack *arg1);
s32 func_800A7EA8(OvActor *arg0, OvAttack *arg1, s32 arg2, s32 arg3);
extern OvSpread D_80096858[];
void func_8007D774();
void func_8007E238(OvActor *arg0);
s32 func_800A9150(OvActor *arg0);
void func_8007EE04(OvActor *arg0);
void func_80082674(OvActor *arg0);
void func_800A890C(OvActor *arg0, OvAttack *arg1);
void func_800A8130(OvActor *arg0, OvAttack *arg1);
s32 func_800A7264(OvActor *arg0);
extern OvArea D_801CFAB0[];
void func_80074454(u32 *arg0, OvArea *arg1);
void func_800A709C(OvActor *arg0, s32 arg1, u32 *arg2);
s32 func_8007931C(OvActor *arg0, s32 arg1);
s32 func_800A6F90(OvNode *arg0, s32 arg1, s32 arg2);
s32 func_80079528(u16 arg0);
s32 func_800151B4(s32 arg0, u8 *arg1, s32 arg2);
void func_800A7710(OvActor *arg0, u32 arg1);
extern OvCannon D_800968B8[];
extern OvModels D_801B3D38;
void func_80028FD4(OvVec *v0, OvVec *v1);
void func_800A5BC4(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, u16 *arg4);
extern u8 D_800AB898[];
extern u8 D_800AB89C[];
extern u8 D_800AB8A0[];
void func_8008F2C8();
s32 func_8007DEA4(OvActor *arg0);
void func_80014E9C(s32 x, s32 y, s32 z, OvVec *rot);
void func_8008C5C8();
void func_8008ECD4();
void func_8008FA6C();
extern u8 D_800AB8A4[];
extern u8 D_800AB8A8[];
extern u8 D_800AB8AC[];
void func_8008C038();
extern OvKindProcs *D_800A0DB4;
s32 func_80015168(s32 arg0);
s32 func_800150F4(s32 arg0);
void func_8007B60C(OvActor *arg0, s32 arg1, OvVec *arg2);
void func_8007B648(OvActor *arg0, s32 arg1, OvVec *arg2);
void func_800537D4(OvVec *arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
s32 func_80054C04(OvMotion *arg0);
s32 func_8007AB64(OvActor *arg0, OvVec *arg1);
void D_8007BCBC();
void func_8007C134(OvActor *arg0, s32 arg1, s32 arg2, void *arg3);
extern u8 D_8007BBFC[];
void func_8007C1A0(OvActor *arg0, s32 arg1, s32 arg2, void *arg3);
extern u8 D_8007BC5C[];
void func_80054B78(OvMotion *arg0, s32 arg1, u8 *arg2);
s32 func_8002A4B4(s32 arg0, s32 arg1);
extern OvVolley D_80097F28[];
extern OvMissile D_800981C8[];
extern OvBolt D_80097DCC[];
extern OvGun D_80096740[];
s32 func_8005C5A0(void *arg0, s32 arg1, OvVec *arg2, OvVec *arg3, s32 arg4, OvPoint *arg5);
extern s32 D_800AB8B0[];
extern u8 D_800A0DC6[];
extern s32 D_800AB8B8[];
extern s32 D_800AB8BC[];
OvFx *func_8008D0C4(s32 arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5, u8 *arg6, s32 *arg7, s32 *arg8);

void func_8007C104(OvActor *arg0, s32 arg1, void (*arg2)());
void func_8007C290(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 *arg5, void (*arg6)());
void func_8007C62C(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, void (*arg5)());
void func_8007CD04(OvActor *arg0, s32 arg1, s32 arg2, OvVec *arg3, void (*arg4)());
void func_8007CEBC(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, OvVec *arg4, void (*arg5)());
void func_8007D160(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, OvVec *arg4, void (*arg5)());
void func_8007D4BC(OvActor *arg0, s32 arg1, s32 arg2, OvVec *arg3, s32 arg4, void (*arg5)());
extern u16 D_800A0DC2;
extern OvPlayer D_80045198;
extern s32 D_800AB90C;
s32 func_8007A870(OvActor *arg0, OvVec *arg1, OvVec *arg2, OvVec *arg3);
void func_8008CCA4(s32 arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 arg4);
void func_8008CF80(s32 arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9);
OvFx *func_8008CA14(s32 arg0, OvVec *arg1, s32 *arg2);
void func_800A2C30(OvActor *arg0, s32 arg1);
s32 func_800A34EC(OvActor *arg0, s32 arg1, ...);
void func_800A30BC(OvActor *arg0);
void func_800A3784(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4);
extern s16 D_800AB910[];

s16 func_8007438C(s16 arg0, void *arg1);
OvEff4 *func_80090734(s32 arg0);
extern OvEff4 D_80096EEC;
void func_800A4278(OvEff4 *arg0);

extern OvDef D_800AB2E4;
void func_800AAFA4(OvActor *arg0);
void func_800A3AA8(OvGroup *arg0);
void func_800A3B04(OvGroup *arg0);

void func_800A1CDC(OvActor *arg0);
void func_800A2268();
void func_800A2920(OvActor *arg0);
s16 func_800136E0(s16 a, s16 b, s32 step);
extern u8 D_800AB294[];
extern u8 D_800AB29C[];
extern u8 D_800AB2A4[];
extern u8 D_800AB2A8[];
extern u8 D_800AB2AC[];
extern u8 D_800AB2B0[];
extern u8 D_800AB2B4[];
extern u8 D_800AB2B8[];
extern u8 D_800AB2BC[];
extern u8 D_800AB2C0[];
extern u8 D_800AB2C4[];
extern u8 D_800AB2C8[];
extern u8 D_800AB2CC[];
extern u8 D_800AB2D0[];
extern u8 D_800AB2D4[];
extern u8 D_800AB2D8[];
extern u8 D_800AB2DC[];
extern u8 D_800AB2E0[];
s32 func_800A25A8(OvActor *arg0, s32 arg1, ...);
s32 func_80090934(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern OvCam D_801EAA28;
extern OvStage D_800A0DB0;
void func_800A1600(OvActor *arg0);
void func_80058B1C(s32 arg0, s32 arg1, s32 arg2);
extern s32 D_800AB828;
extern OvHitSet D_800AB230;
extern u8 D_800AB254[];
extern u8 D_800AB274[];
s32 func_80052B24(s32 id, u8 *prog, OvVec *pos, OvVec *vel, s32 vol, s32 range, s32 falloff, s32 pitch, s32 doppler);

void func_80013CF8(OvVec *arg0, OvVec *arg1, s32 arg2);
void func_8009043C(OvVec *arg0, OvVec *arg1, s32 arg2, s32 arg3);

extern s32 D_800AB83C[];
extern s32 D_800AB884;
void func_80013C18();
extern s32 D_800AB82C;
extern s32 D_800AB830;
extern s32 D_800AB834;
extern s32 D_800AB888;
extern u8 D_800AB88C;
extern s32 D_800AB890;
extern u8 D_800AB894;
extern s32 D_801BA72C[];
extern s32 *D_800AE67C;
extern u8 D_801BA7C4;
extern s16 D_800A0DC4;
extern u16 D_800A0DC0; /* D_800A0DB0.unk10 as a halfword of its own */
void func_8005CCF0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_80090FF4(s32 arg0);
void func_80090FD8();
void func_80053CA0(s32 arg0);
void func_80093844();
void func_80052490(s32 arg0);
void func_8007ECEC(OvSpawn *arg0);
void func_800907D0(s32 arg0);
void func_800A4980(void);
extern OvRideStep D_800AAFF0[];
extern u8 D_800AB0F4[];
extern OvHitSet D_800AB0D0;
extern s32 D_801EA9D8;
OvTarget *func_8007302C(s32 arg0);
OvTarget *func_8007ABF0(OvActor *arg0, s32 arg1);
void func_80053320(s32 arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80054DD4(OvMotion *arg0);
/* A step of the mount's second path (D_800AB0F8, 18 bytes): OvRideStep with a spawn record index at unkB. */
typedef struct OvRideStep18 {
    s16 unk0;
    s16 unk2;          /* 0x02: climb per frame */
    s16 unk4;          /* 0x04: speed */
    s16 unk6;
    u16 unk8;          /* 0x08: frames */
    u8 unkA;           /* 0x0A: 1 drop spawn record unkB's actor at the mount, 2 clear its flag 4, 9 leave */
    u8 unkB;
    u8 unkC;           /* 0x0C: a message (0xFF: none) */
    u8 unkD;           /* 0x0D: the engine sound's volume and pan */
    u8 unkE;
    u8 unkF;           /* 0x0F: a sound on entering */
    u8 unk10;          /* 0x10: the motion */
    u8 unk11;
} OvRideStep18;
extern OvRideStep18 D_800AB0F8[];
extern u8 D_800AB22C[];
extern OvHitSet D_800AB208;
extern s32 D_800AB880;
void func_8005CBD8(s32 arg0, OvNode *arg1, s32 arg2, s32 arg3, s32 arg4, u8 *arg5, s32 arg6);
void func_80014714(OvVec *arg0, s32 arg1, OvVec *arg2);
void func_8002C0E4(void *arg0, s32 arg1, s32 arg2);
#endif /* FDAT015_H */
