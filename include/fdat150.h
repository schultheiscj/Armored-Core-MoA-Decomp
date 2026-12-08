#ifndef FDAT150_H
#define FDAT150_H

#include "common.h"
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80098F60(StArea *arg0);
extern StScore D_801E0130;
void func_800725DC(StArea *arg0);
s32 func_8009905C(StArea *arg0, s32 arg1, s32 arg2, ...);
void func_800530D4(s32 arg0, StVec *arg1, s32 arg2, s32 arg3);
extern StBurstShape D_80099750;
void func_8008CB04(s32 arg0, StVec *arg1, s32 arg2, s32 arg3, s32 *arg4);
void func_8008D4B0(StMActor *arg0, StVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8008D858(s32 arg0, StVec *arg1, StFxArg *arg2, s32 arg3, s32 arg4);
s32 func_80072694(StArea *arg0);
s32 func_80090810(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void *func_800772DC(s32 arg0);

/* @hand */
void func_800992A4(StFx *arg0);
void func_80099370(StMActor *a, StHazard *hz, StBox *box);
void func_80099574(StHazard *arg0);
StTask *func_80078830(s32 size);
s32 func_80015138(s32 n);
s32 func_80015168(s32 n);
void func_8005C8F8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_80089554(StMActor *src, StMActor *a, StHitArg *h, SVECTOR *p, SVECTOR *q);
void *func_8008C958(s32 arg0, StVec *pos, s32 *spec);
s32 func_8005C1A8(void *inst, s32 area, StVec *pos, StVec *ang, s32 n, StPoint *out);
StFx *func_8008D008(s32 arg0, StVec *pos, s32 arg2, s32 arg3, s32 arg4, u8 *arg5, u8 *arg6, u8 *arg7, u8 *arg8);
extern SVECTOR D_8003EA48;
extern StPlayer *D_8003EAA0;
extern StPlayer D_80045198[];
extern StMActor D_801CF9A8[];
extern u8 D_80099754[];
extern u8 D_8009975C[];
extern u8 D_80099764[];
extern u8 D_80099768[];

#endif /* FDAT150_H */
