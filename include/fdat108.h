#ifndef FDAT108_H
#define FDAT108_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_8009846C(Obj801C6734 *arg0);
Sub801C5FDC *func_80077F70(s32 arg0);
void func_8009837C(StTrigB *arg0);
void func_80098238(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_8009810A;
extern StPlayer D_80045198[2];

extern StMActor D_801CEC80[];
extern StCam D_801D0FC0;

#endif /* FDAT108_H */
