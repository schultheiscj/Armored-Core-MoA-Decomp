#ifndef FDAT170_H
#define FDAT170_H

#include "common.h"
#include "ac1/fdat090.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80098F88(Elem801C5F00 *arg0, s32 arg1);
extern StArea D_801B8DB8[];  /* the area table */
void func_80099814(Obj801C52C0 *arg0);
Sub801C5550 *func_800772DC(s32 arg0);
void func_80099778(StArea *arg0);
void func_80099938(Obj801C6730 *arg0);
Sub801C6730 *func_80078830(s32 arg0);
void func_80099858(StTrig *arg0);

void func_8005394C(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
s32 func_800991EC(StArea *arg0, s32 arg1);
extern StTurn D_80099978;
void func_80013C18(StTurn *arg0, s16 *arg1, s32 arg2, s32 arg3);
s32 func_80077340(StArea *arg0);
s32 func_80099124(StArea *arg0);
void func_80099508(StArea *arg0);
s32 func_80052EE4(s32 arg0, u8 *arg1, StVec *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_800530D4(s32 arg0, StVec *arg1, s32 arg2, s32 arg3);
s32 func_80098FD8(StArea *arg0, s32 arg1, StMsgSrc **arg2, ...);
void func_800135DC(u16 *arg0, s32 arg1, s32 arg2);

/* @hand */
s32 func_80012BAC(StVec *arg0, u16 arg1, u16 arg2, s32 arg3, StVec *arg4, u16 arg5, u16 arg6);
extern StPlayer *D_8003EAA4;
extern StPlayer *D_8003EAA8;
extern StVis D_8019D4F0;

#endif /* FDAT170_H */
