#ifndef FDAT173_H
#define FDAT173_H

#include "common.h"
#include "ac1/fdat090.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80098260(Elem801C5F00 *arg0, s32 arg1);
extern StArea D_801B8090[];  /* the area table */
void func_80098ACC(Obj801C52C0 *arg0);
Sub801C5550 *func_80076A1C(s32 arg0);
void func_80098A30(StArea *arg0);
void func_80098BF0(Obj801C6730 *arg0);
Sub801C6730 *func_80077F70(s32 arg0);
void func_80098B10(StTrig *arg0);

void func_800536A0(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
s32 func_800984A4(StArea *arg0, s32 arg1);
extern StTurn D_80098C30;
void func_80013C18(StTurn *arg0, s16 *arg1, s32 arg2, s32 arg3);
s32 func_80076A80(StArea *arg0);
s32 func_800983FC(StArea *arg0);
void func_800987C0(StArea *arg0);
s32 func_80052C10(s32 arg0, u8 *arg1, StVec *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_80052E00(s32 arg0, StVec *arg1, s32 arg2, s32 arg3);
s32 func_800982B0(StArea *arg0, s32 arg1, StMsgSrc **arg2, ...);
void func_800135DC(u16 *arg0, s32 arg1, s32 arg2);
extern StVis D_8019C7C8;
extern StMActor D_801CEC80[];
s32 func_80012BAC(StVec *arg0, u16 arg1, u16 arg2, s32 arg3, StVec *arg4, u16 arg5, u16 arg6);

#endif /* FDAT173_H */
