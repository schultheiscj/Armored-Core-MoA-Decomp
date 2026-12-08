#ifndef FDAT197_H
#define FDAT197_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_8009F1A4(Obj801C66D8 *arg0);
Sub801C5CD0 *func_800786D8(s32 arg0);
void func_8009F108(StArea *arg0);
void func_8009F1E8(Obj801C6720 *arg0);
void func_8009F1FC(Obj801C6734 *arg0);
Sub801C5FDC *func_80079C2C(s32 arg0);
void func_8009F314(Obj801C6734 *arg0);
void func_8009F234(StTrig *arg0);
void func_8009F580(Obj801C6734 *arg0);
void func_8009F490(StTrigB *arg0);
void func_8009F34C(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_8009EFDA;
extern StPlayer D_80045198[2];
void func_80053C20(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
extern StArea D_801C2018[];
extern StVis D_801A6750;

#endif /* FDAT197_H */
