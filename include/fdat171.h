#ifndef FDAT171_H
#define FDAT171_H

#include "common.h"
#include "ac1/fdat090.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80098008(Elem801C5F00 *arg0, s32 arg1);
extern StArea D_801BDFD0[];  /* the area table */
void func_80098874(Obj801C52C0 *arg0);
Sub801C5550 *func_80076A48(s32 arg0);
void func_800987D8(StArea *arg0);
void func_80098998(Obj801C6730 *arg0);
Sub801C6730 *func_80077F9C(s32 arg0);
void func_800988B8(StTrig *arg0);

void func_80053738(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
s32 func_8009824C(StArea *arg0, s32 arg1);
extern StTurn D_800989D8;
void func_80013C18(StTurn *arg0, s16 *arg1, s32 arg2, s32 arg3);
s32 func_80076AAC(StArea *arg0);
s32 func_800981A4(StArea *arg0);
void func_80098568(StArea *arg0);
s32 func_80052D9C(s32 arg0, u8 *arg1, StVec *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_80052E70(s32 arg0, StVec *arg1, s32 arg2, s32 arg3);
s32 func_80098058(StArea *arg0, s32 arg1, StMsgSrc **arg2, ...);
void func_800135DC(u16 *arg0, s32 arg1, s32 arg2);

/* @hand */
s32 func_80012BAC(StVec *arg0, u16 arg1, u16 arg2, s32 arg3, StVec *arg4, u16 arg5, u16 arg6);
extern StMActor D_801D4BC0[];
extern StVis1 D_801A2568;

#endif /* FDAT171_H */
