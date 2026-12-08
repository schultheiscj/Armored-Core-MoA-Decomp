#ifndef FDAT176_H
#define FDAT176_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80098934(Obj801C6734 *arg0);
Sub801C5FDC *func_80077F9C(s32 arg0);
void func_80098844(StTrigB *arg0);
void func_80098700(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_80097EB2;
extern StPlayer D_80045198[2];

extern StMActor D_801D4BC0[];
void func_8005BA84(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 func_80098278(StArea *arg0, s32 arg1, s32 arg2, ...);
void func_80052E70(s32 arg0, StVec *arg1, s32 arg2, s32 arg3);
extern StBurstShape D_80098AF8;
extern StBurstShape D_80098AF4;
void func_8008B7B8(s32 arg0, StVec *arg1, s32 arg2, s32 arg3, s32 *arg4);
void func_8008C164(StMActor *arg0, StVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8008C50C(s32 arg0, StVec *arg1, StFxArg *arg2, s32 arg3, s32 arg4);
void func_80071D48(StArea *arg0);
void func_80098578(StArea *arg0);
void *func_80076A48(s32 arg0);
void func_80097FE0(StArea *arg0);
extern StVec D_8003EA48;
void func_80076E58(StArea *arg0);
s32 func_80077308(StArea *arg0);

#endif /* FDAT176_H */
