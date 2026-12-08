#ifndef FDAT120_H
#define FDAT120_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80099040(Obj801C6734 *arg0);
Sub801C5FDC *func_80078830(s32 arg0);
void func_80098F60(StTrig *arg0);
void func_800992A4(Obj801C6734 *arg0);
void func_800991BC(StTrigB *arg0);

/* @hand */
void func_8005394C(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_80099078(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_80098E32;
extern StPlayer *D_8003EAA4;
extern StPlayer *D_8003EAA8;
void func_800992DC(StMActor *arg0);
u16 func_800788D0(void);

#endif /* FDAT120_H */
