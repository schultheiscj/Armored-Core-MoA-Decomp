#ifndef FDAT040_H
#define FDAT040_H

#include "common.h"
#include "overlay.h"  /* the overlays' shared types */
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "ac1/fdat000.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"

/* @decls (tools/portlib.py) */
void func_800A1550(void);
void func_800A5E04();
void func_800A1E00(Obj801C6734 *arg0);
Sub801C5FDC *func_8007927C(s32 arg0);
void func_800A1D20(OvZone *arg0);
void func_800A2184(Obj801C6734 *arg0);
void func_800A1E38(OvTrigBox *arg0);
void func_80053FEC(OvMotion *arg0, OvVec *arg1);
void func_800A2CA8();
extern OvNode D_801E49D8[];
extern OvVec D_8003EA48;
void func_8007B598(OvActor *arg0, s32 arg1, OvVec *arg2);
void func_8007B6FC(OvActor *arg0, s32 arg1, OvNode *arg2);
void func_8007B684();
void func_800A65A0(OvActor *arg0);
u16 func_80079508(void);
void func_800A689C(OvActor *arg0, s32 arg1);
s32 func_800A45A8(OvActor *arg0, s32 arg1, ...);
void func_800A6260();
void func_800A29D4();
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
void func_800A4260(OvActor *arg0, s32 arg1);
s32 func_80015138(s32 arg0);
void func_800A4314(OvActor *arg0, s32 arg1, OvVec *arg2);
s32 func_8002C0F4(void);
void func_800A42BC(OvActor *arg0, s32 arg1, OvVec *arg2);
s32 func_80079828();
void func_800155DC();
void func_8007B024(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_8007B38C(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4, OvVec *arg5);
void func_800A3A18();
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
void func_800A25A0(OvActor *arg0);
void func_80052F78(s32 arg0, OvVec *arg1, s32 arg2, s32 arg3);
extern u8 *D_801EA9D0;
s32 func_80052D88(s32 arg0, u8 *arg1, OvVec *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 func_80014790(OvVec *arg0, s32 arg1, s32 arg2, OvVec *arg3);
s16 func_800137A8(s32 arg0, s32 arg1, s32 arg2);
extern OvWorld D_801E65E8;
s32 func_80055190(OvMotion *arg0, OvVec *arg1);
void func_8007E19C(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8007B7B0(OvActor *arg0, OvVec *arg1);
void func_800A2648(OvActor *arg0, OvDef *arg1);
void func_800A2620(OvActor *arg0, OvDef *arg1);
void func_8007DFD4(OvActor *arg0, u8 arg1, u8 arg2);
void func_800A26B8(OvActor *arg0, OvDef *arg1);
void func_800A26D4(OvActor *arg0, OvDef *arg1);
void func_800A3294(OvActor *arg0, OvDef *arg1, OvBurst *arg2);
extern OvGraph D_801E46D8;
s32 func_800A3B1C(OvNode *arg0, s32 arg1);
void func_800A5CD0(OvActor *arg0);
extern OvHitSet D_800A8754[];
s32 func_8007B0D8(OvActor *arg0, OvHitSet *arg1);
void func_800A590C(OvActor *arg0, OvAttack *arg1);
s32 func_800A4B04(OvActor *arg0, OvAttack *arg1, s32 arg2, s32 arg3);
extern OvSpread D_80096858[];
void func_8007D774();
void func_8007E238(OvActor *arg0);
s32 func_800A5DAC(OvActor *arg0);
void func_8007EE04(OvActor *arg0);
void func_80082674(OvActor *arg0);
void func_800A5568(OvActor *arg0, OvAttack *arg1);
void func_800A4D8C(OvActor *arg0, OvAttack *arg1);
s32 func_800A3EC0(OvActor *arg0);
extern OvArea D_801CFAB0[];
void func_80074454(u32 *arg0, OvArea *arg1);
void func_800A3CF8(OvActor *arg0, s32 arg1, u32 *arg2);
s32 func_8007931C(OvActor *arg0, s32 arg1);
s32 func_800A3BEC(OvNode *arg0, s32 arg1, s32 arg2);
s32 func_80079528(u16 arg0);
s32 func_800151B4(s32 arg0, u8 *arg1, s32 arg2);
void func_800A436C(OvActor *arg0, u32 arg1);
extern OvCannon D_800968B8[];
extern OvModels D_801B3D38;
void func_80028FD4(OvVec *v0, OvVec *v1);
void func_800A2820(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, u16 *arg4);
extern u8 D_800A8728[];
extern u8 D_800A872C[];
extern u8 D_800A8730[];
void func_8008F2C8();
s32 func_8007DEA4(OvActor *arg0);
void func_80014E9C(s32 x, s32 y, s32 z, OvVec *rot);
void func_8008C5C8();
void func_8008ECD4();
void func_8008FA6C();
extern u8 D_800A8734[];
extern u8 D_800A8738[];
extern u8 D_800A873C[];
void func_8008C038();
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
extern s32 D_800A8740[];
extern u8 D_800A0DC6[];
extern s32 D_800A8748[];
extern s32 D_800A874C[];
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
extern s32 D_800A879C;
s32 func_800A1B2C(OvPanel *arg0, s32 arg1);
s32 func_80090934(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 D_800A8718;
OvFx *func_8008CA14(s32 arg0, OvVec *arg1, s32 *arg2);
void func_80078D70();
extern u8 D_80036FEC[][0x100];

extern OvDef D_800A7C4C;
extern OvDef D_800A81D4;
void func_800A7C00(OvActor *arg0);

void func_800A17FC(OvActor *arg0);
s32 func_800A1658(OvActor *arg0);
s16 func_800136E0(s16 a, s16 b, s32 step);
extern OvHitSet D_800A8190;
extern OvVec D_800A81B4;
extern OvBox D_800A87A0;
extern OvBox D_800A87B0;
extern OvNode D_801E4A74[];  /* = D_801E49D8[3] */
extern s32 D_800A0DBC; /* D_800A0DB0.unkC as a word of its own */
void func_8009105C(void);
void func_80058B1C(s32 arg0, s32 arg1, s32 arg2);
void func_80052490(s32 arg0);
void func_800907D0(s32 arg0);
extern s32 D_800A871C;
extern s32 D_800A8720;
extern s32 D_800A8724;

#endif /* FDAT040_H */
