#ifndef FDAT157_H
#define FDAT157_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_8009F52C(Obj801C6734 *arg0);
Sub801C5FDC *func_80079C2C(s32 arg0);
void func_8009F44C(StTrig *arg0);
void func_8009F564(StPlayer *pl, StBox *box, s32 bit);
void func_8009F798(Obj801C6734 *arg0);
void func_8009F6A8(StTrigB *arg0);
extern u16 D_8009EFDA;
extern StPlayer D_80045198[2];
void func_80053C20(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_8009F108(StArea *arg0);
extern StScore D_801F0E10;
void func_800739D8(StArea *arg0);
s32 func_8009F204(StArea *arg0, s32 arg1, s32 arg2, ...);
void func_80053380(s32 arg0, StVec *arg1, s32 arg2, s32 arg3);
extern StBurstShape D_8009F7D8;
void func_800926F0(s32 arg0, StVec *arg1, s32 arg2, s32 arg3, s32 *arg4);
void func_8009309C(StMActor *arg0, StVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_80093444(s32 arg0, StVec *arg1, StFxArg *arg2, s32 arg3, s32 arg4);
s32 func_80073A90(StArea *arg0);
s32 func_800963FC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void *func_800786D8(s32 arg0);

#endif /* FDAT157_H */
