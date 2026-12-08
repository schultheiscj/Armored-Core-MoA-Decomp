#ifndef FDAT151_H
#define FDAT151_H

#include "common.h"
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80097FE0(StArea *arg0);
extern StScore D_801E5370;
void func_80071D48(StArea *arg0);
s32 func_800980DC(StArea *arg0, s32 arg1, s32 arg2, ...);
void func_80052E70(s32 arg0, StVec *arg1, s32 arg2, s32 arg3);
extern StBurstShape D_800987D0;
void func_8008B7B8(s32 arg0, StVec *arg1, s32 arg2, s32 arg3, s32 *arg4);
void func_8008C164(StMActor *arg0, StVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8008C50C(s32 arg0, StVec *arg1, StFxArg *arg2, s32 arg3, s32 arg4);
s32 func_80071E00(StArea *arg0);
s32 func_8008F4C4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void *func_80076A48(s32 arg0);
void func_80098324(StFx *arg0);
void func_800983F0(StMActor *a, StHazard *hz, StBox *box);
extern SVECTOR D_8003EA48;
void func_8008821C(StMActor *src, StMActor *a, StHitArg *h, SVECTOR *p, SVECTOR *q);
s32 func_80015168(s32 n);
s32 func_80015138(s32 n);
void *func_8008B60C(s32 arg0, StVec *pos, s32 *spec);
s32 func_8005B334(void *inst, s32 area, StVec *pos, StVec *ang, s32 n, StPoint *out);
extern u8 D_800987D4[];
extern u8 D_800987DC[];
extern u8 D_800987E4[];
extern u8 D_800987E8[];
StFx *func_8008BCBC(s32 arg0, StVec *pos, s32 arg2, s32 arg3, s32 arg4, u8 *arg5, u8 *arg6, u8 *arg7, u8 *arg8);
void func_800985F4(StHazard *arg0);
extern StMActor D_801D4BC0[];
extern StPlayer *D_8003EAA0;
extern StPlayer D_80045198[];
StTask *func_80077F9C(s32 size);
void func_8005BA84(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

#endif /* FDAT151_H */
