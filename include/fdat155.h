#ifndef FDAT155_H
#define FDAT155_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80099384(Obj801C6734 *arg0);
Sub801C5FDC *func_80078830(s32 arg0);
void func_800992A4(StTrig *arg0);
void func_800993BC(StPlayer *pl, StBox *box, s32 bit);
void func_80099500(StTrigB *arg0);
extern u16 D_80098E32;
extern StPlayer *D_8003EAA4;
extern StPlayer *D_8003EAA8;
void func_800995E8(Obj801C6734 *arg0);
void func_8005394C(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_80098F60(StArea *arg0);
extern StScore D_801E0130;
void func_800725DC(StArea *arg0);
s32 func_8009905C(StArea *arg0, s32 arg1, s32 arg2, ...);
void func_800530D4(s32 arg0, StVec *arg1, s32 arg2, s32 arg3);
extern StBurstShape D_80099628;
void func_8008CB04(s32 arg0, StVec *arg1, s32 arg2, s32 arg3, s32 *arg4);
void func_8008D4B0(StMActor *arg0, StVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8008D858(s32 arg0, StVec *arg1, StFxArg *arg2, s32 arg3, s32 arg4);
s32 func_80072694(StArea *arg0);
s32 func_80090810(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void *func_800772DC(s32 arg0);

#endif /* FDAT155_H */
