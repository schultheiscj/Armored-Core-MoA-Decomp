#ifndef FDAT105_H
#define FDAT105_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_8009918C(Obj801C6734 *arg0);
Sub801C5FDC *func_80078830(s32 arg0);
void func_800990A4(StTrigB *arg0);
void func_80098F60(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_80098E32;
extern StPlayer *D_8003EAA4;
extern StPlayer *D_8003EAA8;

extern StCam D_801D1CE8;

#endif /* FDAT105_H */
