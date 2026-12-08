#ifndef FDAT122_H
#define FDAT122_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_8009F1E8(Obj801C6734 *arg0);
Sub801C5FDC *func_80079C2C(s32 arg0);
void func_8009F108(StTrig *arg0);
void func_8009F454(Obj801C6734 *arg0);
void func_8009F364(StTrigB *arg0);
void func_8009F220(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_8009EFDA;
extern StPlayer D_80045198[2];
void func_80053C20(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_8009F48C(StMActor *arg0);
u16 func_80079CCC(void);

#endif /* FDAT122_H */
