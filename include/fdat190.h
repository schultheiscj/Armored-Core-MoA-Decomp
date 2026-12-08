#ifndef FDAT190_H
#define FDAT190_H

#include "common.h"
#include "ac1/fdat024.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_800994D0(Obj801C6360 *arg0);
Sub801C6360 *func_80078830(s32 arg0);
void func_800993F0(StTrig *arg0);
void func_80099734(Obj801C6360 *arg0);
void func_8009964C(StTrigB *arg0);

void func_8005394C(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_80099508(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_80098E32;
extern StPlayer *D_8003EAA4;
extern StPlayer *D_8003EAA8;
void func_80098F60(StArea *arg0);
extern StScore D_801E0130;
void func_800725DC(StArea *arg0);
s32 func_8009905C(StArea *arg0, s32 arg1, s32 arg2, ...);
void func_800530D4(s32 arg0, StVec *arg1, s32 arg2, s32 arg3);
extern StBurstShape D_800998BC;
void func_8008CB04(s32 arg0, StVec *arg1, s32 arg2, s32 arg3, s32 *arg4);
void func_8008D4B0(StMActor *arg0, StVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8008D858(s32 arg0, StVec *arg1, StFxArg *arg2, s32 arg3, s32 arg4);
s32 func_80072694(StArea *arg0);
s32 func_80090810(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void *func_800772DC(s32 arg0);
void func_800992A4(StVent *arg0);
s32 func_80015138(s32 n);

extern StCam D_801D1CE8;

/* @hand */
void func_80014B30(StVec *arg0, StVec *arg1);
void func_80090380(StVent *arg0, StVec *arg1, s32 arg2, s32 arg3);

#endif /* FDAT190_H */
