#ifndef FDAT178_H
#define FDAT178_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80098B8C(Obj801C6734 *arg0);
Sub801C5FDC *func_80077F70(s32 arg0);
void func_80098A9C(StTrigB *arg0);
void func_80098958(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_8009810A;
extern StPlayer D_80045198[2];

extern StMActor D_801CEC80[];
extern StCam D_801D0FC0;
void func_8005C048(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 func_800984D0(StArea *arg0, s32 arg1, s32 arg2, ...);
void func_80052E00(s32 arg0, StVec *arg1, s32 arg2, s32 arg3);
extern StBurstShape D_80098D0C;
extern StBurstShape D_80098D08;
void func_8008BA00(s32 arg0, StVec *arg1, s32 arg2, s32 arg3, s32 *arg4);
void func_8008C3AC(StMActor *arg0, StVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8008C754(s32 arg0, StVec *arg1, StFxArg *arg2, s32 arg3, s32 arg4);
void func_80071D1C(StArea *arg0);
void func_800987D0(StArea *arg0);
void *func_80076A1C(s32 arg0);
void func_80098238(StArea *arg0);
extern StVec D_8003EA48;
void func_80076E2C(StArea *arg0);
s32 func_800772DC(StArea *arg0);

#endif /* FDAT178_H */
