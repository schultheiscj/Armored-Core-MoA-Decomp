#ifndef FDAT101_H
#define FDAT101_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80098214(Obj801C6734 *arg0);
Sub801C5FDC *func_80077F9C(s32 arg0);
void func_80098124(StTrigB *arg0);

/* @hand */
extern u16 D_80097EB2;
extern StPlayer D_80045198[2];
void func_80097FE0(StPlayer *pl, StBox *box, s32 bit);

#endif /* FDAT101_H */
