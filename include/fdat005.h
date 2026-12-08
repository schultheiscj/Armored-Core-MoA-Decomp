#ifndef FDAT005_H
#define FDAT005_H

#include "common.h"
#include "overlay.h"  /* the overlays' shared types */
#include "ac1/fdat002.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"

/* @decls (tools/portlib.py) */
void func_800A3D4C(OvArea *arg0, s32 arg1);
extern OvArea D_801CFAB0[];
void func_80053FEC(OvMotion *arg0, OvVec *arg1);
void func_800A6F88();
extern OvNode D_801E49D8[];
extern OvVec D_8003EA48;
void func_8007B598(OvActor *arg0, s32 arg1, OvVec *arg2);
void func_8007B6FC(OvActor *arg0, s32 arg1, OvNode *arg2);
void func_8007B684();
void func_800AA880(OvActor *arg0);
u16 func_80079508(void);
void func_800AAB7C(OvActor *arg0, s32 arg1);
s32 func_800A8888(OvActor *arg0, s32 arg1, ...);
void func_800AA0E4();
void func_800AA540();
void func_800A6CB4();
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
void func_800A8540(OvActor *arg0, s32 arg1);
s32 func_80015138(s32 arg0);
void func_800A85F4(OvActor *arg0, s32 arg1, OvVec *arg2);
s32 func_8002C0F4(void);
void func_800A859C(OvActor *arg0, s32 arg1, OvVec *arg2);
s32 func_80079828();
void func_800155DC();
void func_8007B024(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4);
s32 func_8007B38C(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4, OvVec *arg5);
void func_800A7CF8();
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
void func_800A6880(OvActor *arg0);
void func_80052F78(s32 arg0, OvVec *arg1, s32 arg2, s32 arg3);
extern u8 *D_801EA9D0;
s32 func_80052D88(s32 arg0, u8 *arg1, OvVec *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 func_80014790(OvVec *arg0, s32 arg1, s32 arg2, OvVec *arg3);
s16 func_800137A8(s32 arg0, s32 arg1, s32 arg2);
extern OvWorld D_801E65E8;
s32 func_80055190(OvMotion *arg0, OvVec *arg1);
void func_8007E19C(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8007B7B0(OvActor *arg0, OvVec *arg1);
void func_800A6928(OvActor *arg0, OvDef *arg1);
void func_800A6900(OvActor *arg0, OvDef *arg1);
void func_8007DFD4(OvActor *arg0, u8 arg1, u8 arg2);
void func_800A6998(OvActor *arg0, OvDef *arg1);
void func_800A69B4(OvActor *arg0, OvDef *arg1);
void func_800A7574(OvActor *arg0, OvDef *arg1, OvBurst *arg2);
extern OvGraph D_801E46D8;
s32 func_800A7DFC(OvNode *arg0, s32 arg1);
void func_800A9FB0(OvActor *arg0);
extern OvHitSet D_800AC198[];
s32 func_8007B0D8(OvActor *arg0, OvHitSet *arg1);
void func_800A9BEC(OvActor *arg0, OvAttack *arg1);
s32 func_800A8DE4(OvActor *arg0, OvAttack *arg1, s32 arg2, s32 arg3);
extern OvSpread D_80096858[];
void func_8007D774();
void func_8007E238(OvActor *arg0);
s32 func_800AA08C(OvActor *arg0);
void func_8007EE04(OvActor *arg0);
void func_80082674(OvActor *arg0);
void func_800A9848(OvActor *arg0, OvAttack *arg1);
void func_800A906C(OvActor *arg0, OvAttack *arg1);
s32 func_800A81A0(OvActor *arg0);
void func_80074454(u32 *arg0, OvArea *arg1);
void func_800A7FD8(OvActor *arg0, s32 arg1, u32 *arg2);
s32 func_8007931C(OvActor *arg0, s32 arg1);
s32 func_800A7ECC(OvNode *arg0, s32 arg1, s32 arg2);
s32 func_80079528(u16 arg0);
s32 func_800151B4(s32 arg0, u8 *arg1, s32 arg2);
void func_800A864C(OvActor *arg0, u32 arg1);
extern OvCannon D_800968B8[];
extern OvModels D_801B3D38;
void func_80028FD4(OvVec *v0, OvVec *v1);
void func_800A6B00(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, u16 *arg4);
extern u8 D_800AC16C[];
extern u8 D_800AC170[];
extern u8 D_800AC174[];
void func_8008F2C8();
s32 func_8007DEA4(OvActor *arg0);
void func_80014E9C(s32 x, s32 y, s32 z, OvVec *rot);
void func_8008C5C8();
void func_8008ECD4();
void func_8008FA6C();
extern u8 D_800AC178[];
extern u8 D_800AC17C[];
extern u8 D_800AC180[];
void func_8008C038();
s32 func_800A3EF8(OvLift *arg0);
s32 func_80012BAC(OvVec *arg0, u16 arg1, u16 arg2, s32 arg3, OvVec *arg4, u16 arg5, u16 arg6);
s32 func_800A3F44(OvArea *arg0, s32 arg1);
extern OvTurn D_800AC090;
void func_80013C18(OvTurn *arg0, s16 *arg1, s32 arg2, s32 arg3);
s32 func_80077D8C(OvArea *arg0);
void func_800A4260(OvArea *arg0);
void *func_80077D28(s32 arg0);
s32 func_800A3D9C(OvArea *arg0, s32 arg1, OvMsgSrc **arg2, ...);
void func_800135DC(u16 *arg0, s32 arg1, s32 arg2);
s32 func_800A45E8(OvArea *arg0, s32 arg1, OvMsgSrc **arg2, ...);
s32 func_800A51B8(OvArea *arg0, s32 arg1, s32 arg2, ...);
void func_800A50BC(OvArea *arg0);
extern OvScore D_801F8E70;
void func_80072F18(OvArea *arg0);
extern OvBurstShape D_800AC0A0;
void func_8008D914(s32 arg0, OvVec *arg1, OvFxArg *arg2, s32 arg3, s32 arg4);
s32 func_80072FD0(OvArea *arg0);
s32 func_80090934(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 func_80015168(s32 arg0);
s32 func_800150F4(s32 arg0);
void func_8007B60C(OvActor *arg0, s32 arg1, OvVec *arg2);
void *func_8007927C(s32 arg0);
void func_800537D4(OvVec *arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_800A55C8(OvZone *arg0);

void func_8007B648(OvActor *arg0, s32 arg1, OvVec *arg2);

void func_800A44D0(OvArea *arg0, OvVec *arg1, s32 arg2);
s32 func_800A4570(OvArea *arg0, s32 arg1, OvMsgSrc **arg2, ...);
void func_800A4660(OvArea *arg0);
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
extern s32 D_800AC184[];
extern u8 D_800A0DC6[];
extern s32 D_800AC18C[];
extern s32 D_800AC190[];
OvFx *func_8008D0C4(s32 arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5, u8 *arg6, s32 *arg7, s32 *arg8);

void func_8007C104(OvActor *arg0, s32 arg1, void (*arg2)());
void func_8007C290(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 *arg5, void (*arg6)());
void func_8007C62C(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4, void (*arg5)());
void func_8007CD04(OvActor *arg0, s32 arg1, s32 arg2, OvVec *arg3, void (*arg4)());
void func_8007CEBC(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, OvVec *arg4, void (*arg5)());
void func_8007D160(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, OvVec *arg4, void (*arg5)());
void func_8007D4BC(OvActor *arg0, s32 arg1, s32 arg2, OvVec *arg3, s32 arg4, void (*arg5)());extern u16 D_800A0DC2;
extern s32 D_800AC1E0;  /* the player is inside box trigger 0 */
extern OvPlayer D_80045198;
s32 func_8007A870(OvActor *arg0, OvVec *arg1, OvVec *arg2, OvVec *arg3);
void func_8008CCA4(s32 arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 arg4);
void func_8008CF80(s32 arg0, OvVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9);
OvFx *func_8008CA14(s32 arg0, OvVec *arg1, s32 *arg2);
s32 func_800785E8(OvArea *arg0);
void func_800A1DAC(OvActor *arg0);
void func_800A256C(OvActor *arg0);
s32 func_800A297C(OvActor *arg0, s32 arg1, ...);

void func_800A3A0C(OvActor *arg0);
void func_800A3BA4(OvActor *arg0);
extern s16 D_800AC1E4[];
void func_800A5400(OvMine *arg0);

s32 func_800A2DC0(OvActor *arg0, s32 arg1);
s32 func_800A34FC(OvActor *arg0, s32 arg1);
void func_800A3198(OvActor *arg0);
s32 func_800A33E0(OvActor *arg0, s32 arg1, ...);
void func_800A3430(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4);
void func_8005CCF0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern OvStage D_800A0DB0;
void func_800A3710(OvActor *arg0);
s32 func_800A38DC(OvActor *arg0, s32 arg1, ...);
void func_800A3938(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80058B1C(s32 arg0, s32 arg1, s32 arg2);
void func_800A499C(OvArea *arg0);
void func_80078138(OvArea *arg0);
s32 func_800A4C34(OvArea *arg0, s32 arg1, s32 arg2, ...);
extern OvBurstShape D_800AC09C;
extern OvBurstShape D_800AC098;
void func_800A4F34(OvArea *arg0);

extern s32 D_800AC0A4[];
extern s32 D_800AC0AC[];
extern s32 D_800AC0B0[];
extern s32 D_800AC0B4;
s32 func_800A18BC(OvActor *arg0, s32 arg1);
extern u8 D_800ABF90[];
extern u8 D_800ABF98[];
extern u8 D_800ABFA0[];
extern u8 D_800ABFA4[];
extern u8 D_800ABFA8[];
extern u8 D_800ABFAC[];
extern u8 D_800ABFB0[];
extern u8 D_800ABFB4[];
extern u8 D_800ABFB8[];
extern u8 D_800ABFBC[];
extern u8 D_800ABFC0[];
extern u8 D_800ABFC4[];
extern u8 D_800ABFC8[];
extern u8 D_800ABFCC[];
extern u8 D_800ABFD0[];
extern u8 D_800ABFD4[];
extern u8 D_800ABFD8[];
extern u8 D_800ABFDC[];
extern s32 D_800A0DBC; /* D_800A0DB0.unkC as a word of its own */
extern s32 D_800AC068[];
extern s32 D_800AC070[];
extern s32 D_800AC074[];
extern s32 D_800AC078;
extern s32 D_800AC07C[];
extern s32 D_800AC084[];
extern s32 D_800AC088[];
extern s32 D_800AC08C;
s16 func_800136E0(s16 a, s16 b, s32 step);
extern OvHitSet D_800AC024;
extern u8 D_800AC048[];
void func_8007ECEC(OvSpawn *arg0);
void func_80013CF8(OvVec *arg0, OvVec *arg1, s32 arg2);
extern OvHitSet D_800ABF2C;
extern u8 D_800ABF50[];
extern u8 D_800ABF70[];
s32 func_80052B24(s32 id, u8 *prog, OvVec *pos, OvVec *vel, s32 vol, s32 range, s32 falloff, s32 pitch, s32 doppler);

extern OvHitSet D_800ABFE0;
extern OvFire D_800AC004;

extern s32 D_800AC0B8[];
extern s32 D_800AC130[];
extern s32 D_800AC13C;
extern s32 D_800AC0C4[];  /* the three targets' states (1: destroyed, 2: burning) */
extern s32 D_800AC0D0[][6];  /* their nodes (-1: none) */
extern s32 D_800AC118[];  /* their counters */
extern s32 D_800AC124[];  /* spawn records whose destruction starts the countdown */
extern u8 D_800AC140;
extern u8 D_800AC141;
extern u8 D_800AC142; /* the gate's message pending (1), done (0xFF) */
extern u8 D_800AC143; /* the end's message pending (1), done (0xFF) */
extern u8 D_800AC144;
extern s32 D_800AC150;
extern s32 D_800AC154;
extern s32 D_800AC158[];
extern s32 D_800AC160;
extern s32 D_800AC164;
extern s32 D_800AC168;
extern u16 D_800A0DC0; /* D_800A0DB0.unk10 as a halfword of its own */
extern u8 D_801BA7C4;
extern u32 D_800453E8;
extern OvCam D_801EAA28;
void func_80093844();
void func_8009105C(void);
s32 func_80058480(void);
void func_80052490(s32 arg0);
#endif /* FDAT005_H */
