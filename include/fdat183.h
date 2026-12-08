#ifndef FDAT183_H
#define FDAT183_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80098318(Obj801C6734 *arg0);
Sub801C5FDC *func_80077F70(s32 arg0);
void func_80098238(StTrig *arg0);
void func_80098584(Obj801C6734 *arg0);
void func_80098494(StTrigB *arg0);
void func_80098350(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_8009810A;
extern StPlayer D_80045198[2];
void func_800536A0(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);

#endif /* FDAT183_H */
