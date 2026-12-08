#ifndef FDAT153_H
#define FDAT153_H

#include "common.h"
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80098238(StArea *arg0);
extern StScore D_801DF408;
void func_80071D1C(StArea *arg0);
s32 func_80098334(StArea *arg0, s32 arg1, s32 arg2, ...);
void func_80052E00(s32 arg0, StVec *arg1, s32 arg2, s32 arg3);
extern StBurstShape D_80098A28;
void func_8008BA00(s32 arg0, StVec *arg1, s32 arg2, s32 arg3, s32 *arg4);
void func_8008C3AC(StMActor *arg0, StVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8008C754(s32 arg0, StVec *arg1, StFxArg *arg2, s32 arg3, s32 arg4);
s32 func_80071DD4(StArea *arg0);
s32 func_8008F70C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void *func_80076A1C(s32 arg0);
void func_8009857C(StFx *arg0);
void func_80098648(StMActor *a, StHazard *hz, StBox *box);
extern SVECTOR D_8003EA48;
void func_80088464(StMActor *src, StMActor *a, StHitArg *h, SVECTOR *p, SVECTOR *q);
s32 func_80015168(s32 n);
s32 func_80015138(s32 n);
void *func_8008B854(s32 arg0, StVec *pos, s32 *spec);
s32 func_8005B8F8(void *inst, s32 area, StVec *pos, StVec *ang, s32 n, StPoint *out);
extern u8 D_80098A2C[];
extern u8 D_80098A34[];
extern u8 D_80098A3C[];
extern u8 D_80098A40[];
StFx *func_8008BF04(s32 arg0, StVec *pos, s32 arg2, s32 arg3, s32 arg4, u8 *arg5, u8 *arg6, u8 *arg7, u8 *arg8);
void func_8009884C(StHazard *arg0);
extern StMActor D_801CEC80[];
extern StPlayer *D_8003EAA0;
extern StPlayer D_80045198[];
StTask *func_80077F70(s32 size);
void func_8005C048(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

#endif /* FDAT153_H */
