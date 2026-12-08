#ifndef FDAT200_H
#define FDAT200_H

#include "common.h"
#include "overlay.h"  /* the overlays' shared types */
#include "psyq_gte.h"
#include "gte.h"

/* @types */

/* @data */
extern OvCannon D_800968B8[];
extern OvModels D_801B3D38;
extern u8 D_800A7254[];
extern u8 D_800A7258[];
extern u8 D_800A725C[];
extern u8 D_800A7260[];
extern u8 D_800A7264[];
extern u8 D_800A7268[];
extern OvGun D_80096740[];
extern OvBolt D_80097DCC[];
extern OvVolley D_80097F28[];
extern OvMissile D_800981C8[];
extern OvSpread D_80096858[];
extern OvArea D_801CFAB0[];
extern OvWorld D_801E65E8;
extern OvGraph D_801E46D8;  /* c_syms */
extern u8 *D_801EA9D0;  /* the sound bank */
extern u8 D_800A0DC6[];
extern s32 D_800A726C[];
extern s32 D_800A7274[];
extern s32 D_800A7278[];
extern OvHitSet D_800A7280[];
extern OvDef D_800A6D0C;  /* the arena's actor definition */
extern u8 D_8007C088[];
extern OvActor D_801E7248[];  /* the actor table (16) */
extern u8 D_8007BD64[];  /* the battle program's motion-done callback */
extern OvVec D_8003EA48;
extern OvNode D_801E49D8[];

/* @funcs */
void func_80014E9C(s32 x, s32 y, s32 z, OvVec *rot);
void func_80028FD4(OvVec *v0, OvVec *v1);
s32 func_8007DEA4(OvActor *arg0);
void func_8008C038();
void func_8008C5C8();
void func_8008ECD4();
void func_8008F2C8();
void func_8008FA6C();
void func_800A18E0(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, u16 *arg4);
s32 func_8007931C(OvActor *arg0, s32 arg1);
s32 func_80079528(u16 arg0);
s32 func_800151B4(s32 arg0, u8 *arg1, s32 arg2);
s32 func_800A2F80(OvActor *arg0);
void func_800A342C(OvActor *arg0, u32 arg1);
void func_8007E238(OvActor *arg0);
void func_8007EE04(OvActor *arg0);
void func_80082674(OvActor *arg0);
void func_800A3E4C(OvActor *arg0, OvAttack *arg1);
void func_800A4628(OvActor *arg0, OvAttack *arg1);
void func_800A49CC(OvActor *arg0, OvAttack *arg1);
s32 func_800A4E6C(OvActor *arg0);
void func_8007D774();
s32 func_800A3BC4(OvActor *arg0, OvAttack *arg1, s32 arg2, s32 arg3);
void func_80074454(u32 *arg0, OvArea *arg1);
void func_800A2DB8(OvActor *arg0, s32 arg1, u32 *arg2);
s16 func_800137A8(s32 arg0, s32 arg1, s32 arg2);
s32 func_80014790(OvVec *arg0, s32 arg1, s32 arg2, OvVec *arg3);
void func_8007DFD4(OvActor *arg0, u8 arg1, u8 arg2);
void func_8007B7B0(OvActor *arg0, OvVec *arg1);
void func_8007E19C(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800A1660(OvActor *arg0);
void func_800A16E0(OvActor *arg0, OvDef *arg1);
void func_800A1708(OvActor *arg0, OvDef *arg1);
void func_800A1778(OvActor *arg0, OvDef *arg1);
void func_800A1794(OvActor *arg0, OvDef *arg1);
void func_800A2354(OvActor *arg0, OvDef *arg1, OvBurst *arg2);
s32 func_80052D88(s32 arg0, u8 *arg1, OvVec *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_80052F78(s32 arg0, OvVec *arg1, s32 arg2, s32 arg3);
s32 func_80055190(OvMotion *arg0, OvVec *arg1);
s32 func_8005C5A0(void *arg0, s32 arg1, OvVec *arg2, OvVec *arg3, s32 arg4, OvPoint *arg5);
s32 func_8007B0D8(OvActor *arg0, OvHitSet *arg1);
OvFx *func_8008D0C4(s32 arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5, u8 *arg6, s32 *arg7, s32 *arg8);
void func_800A4D90(OvActor *arg0);
void func_8005CCF0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_800A6CC0(OvActor *arg0);
void func_8007B024(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_8007B354(OvActor *arg0, s32 arg1);
s32 func_8007B38C(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4, OvVec *arg5);
void func_8007CD04(OvActor *arg0, s32 arg1, s32 arg2, OvVec *arg3, void (*arg4)());
void func_8007D4BC(OvActor *arg0, s32 arg1, s32 arg2, OvVec *arg3, s32 arg4, void (*arg5)());
void func_8007D50C(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, OvVec *arg4, s32 arg5, void *arg6);
void func_800A2AD8();
void func_80014AE8(s32 arg0, OvVec *arg1);
OvActor *func_80073154(OvActor *arg0, OvVec *arg1, s32 arg2, s32 arg3);
void func_800802D0(OvActor *arg0, OvVec *arg1, OvBurst *arg2);
void func_80089654(OvActor *arg0, OvActor *arg1, OvBurst *arg2, OvVec *arg3, OvVec *arg4);
void func_8008CBC0(s32 arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 *arg4);
void func_8008D56C(OvActor *arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_800155DC();
s32 func_80079828();
s32 func_8007A1BC();
s32 func_80015138(s32 arg0);
s32 func_8002C0F4(void);
void func_800A3320(OvActor *arg0, s32 arg1);
void func_800A337C(OvActor *arg0, s32 arg1, OvVec *arg2);
void func_800A33D4(OvActor *arg0, s32 arg1, OvVec *arg2);
s32 func_80028E74(s32 arg0);
void func_80054154(OvMotion *arg0, s32 arg1, OvVec *arg2);
s32 func_800541C0(OvVec *arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80054AC8(OvMotion *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8007A3E4(OvActor *arg0, OvVec *arg1, OvVec *arg2, s32 arg3);
void func_8007A580(OvActor *arg0, OvVec *arg1, OvVec *arg2, OvVec *arg3);
void func_8007C104(OvActor *arg0, s32 arg1, void (*arg2)());
void func_800A1A94();
s32 func_80054D24(OvMotion *arg0);
s32 func_80055138(OvMotion *arg0, OvVec *arg1);
s32 func_8007BBAC(OvActor *arg0);
void func_8007C9B8(OvActor *arg0, s32 arg1, s32 arg2, void *arg3);
void func_8007DF0C(OvActor *arg0, u8 arg1, u8 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_8007E120(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
s32 func_800A2BDC(OvNode *arg0, s32 arg1);
s32 func_800A2CAC(OvNode *arg0, s32 arg1, s32 arg2);
void func_80053FEC(OvMotion *arg0, OvVec *arg1);
u16 func_80079508(void);
void func_8007B598(OvActor *arg0, s32 arg1, OvVec *arg2);
void func_8007B684();
void func_8007B6FC(OvActor *arg0, s32 arg1, OvNode *arg2);
void func_8007D160(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, OvVec *arg4, void (*arg5)());
void func_800A1D68();
s32 func_800A3668(OvActor *arg0, s32 arg1, ...);
void func_800A4EC4();
void func_800A5320();
void func_800A5660(OvActor *arg0);
void func_800A595C(OvActor *arg0, s32 arg1);
s32 func_80054C04(OvMotion *arg0);
s32 func_8007AB64(OvActor *arg0, OvVec *arg1);
void func_8007C290(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 *arg5, void (*arg6)());
void D_8007BCBC();  /* the motions' default end callback (code splat named as data) */
void func_8007C134(OvActor *arg0, s32 arg1, s32 arg2, void *arg3);
extern u8 D_8007BBFC[];
void func_8007C62C(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, void (*arg5)());
void func_8007C1A0(OvActor *arg0, s32 arg1, s32 arg2, void *arg3);
extern u8 D_8007BC5C[];
void func_80054B78(OvMotion *arg0, s32 arg1, u8 *arg2);
void func_8007CEBC(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, OvVec *arg4, void (*arg5)());
s32 func_8002A4B4(s32 arg0, s32 arg1);

extern s32 D_800A0DBC;
extern s32 D_800A7250;
void func_8009105C(void);
void func_80058B1C(s32 arg0, s32 arg1, s32 arg2);
void func_80052490(s32 arg0);
#endif /* FDAT200_H */
