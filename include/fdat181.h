#ifndef FDAT181_H
#define FDAT181_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_800980C0(Obj801C6734 *arg0);
Sub801C5FDC *func_80077F9C(s32 arg0);
void func_80097FE0(StTrig *arg0);
void func_8009832C(Obj801C6734 *arg0);
void func_8009823C(StTrigB *arg0);
void func_800980F8(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_80097EB2;
extern StPlayer D_80045198[2];
void func_80053738(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);

#endif /* FDAT181_H */
