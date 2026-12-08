#ifndef FDAT102_H
#define FDAT102_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_8009F33C(Obj801C6734 *arg0);
Sub801C5FDC *func_80079C2C(s32 arg0);
void func_8009F24C(StTrigB *arg0);
void func_8009F108(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_8009EFDA;
extern StPlayer D_80045198[2];

#endif /* FDAT102_H */
