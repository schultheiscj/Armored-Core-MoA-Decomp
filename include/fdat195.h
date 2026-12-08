#ifndef FDAT195_H
#define FDAT195_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80098FFC(Obj801C66D8 *arg0);
Sub801C5CD0 *func_800772DC(s32 arg0);
void func_80098F60(StArea *arg0);
void func_80099040(Obj801C6720 *arg0);
void func_80099054(Obj801C6734 *arg0);
Sub801C5FDC *func_80078830(s32 arg0);
void func_8009916C(Obj801C6734 *arg0);
void func_8009908C(StTrig *arg0);
void func_800993D0(Obj801C6734 *arg0);
void func_800992E8(StTrigB *arg0);
void func_800991A4(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_80098E32;
extern StPlayer *D_8003EAA4;
extern StPlayer *D_8003EAA8;
void func_8005394C(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
extern StArea D_801B8DB8[];
extern StVis D_8019D4F0;

#endif /* FDAT195_H */
