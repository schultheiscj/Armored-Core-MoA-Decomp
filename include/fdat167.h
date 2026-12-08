#ifndef FDAT167_H
#define FDAT167_H

#include "common.h"
#include "ac1/fdat086.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_8009F220(Obj801C6870 *arg0);
void func_8009F798(Obj801C6800 *arg0);
Sub801C6800 *func_80079C2C(s32 arg0);
s32 func_8009F5D8(StMine *arg0, StShot *arg1, StVec *arg2, StVec *arg3, s32 arg4);
void func_8009F4D0(StMine *arg0);
void func_8009F234(StMine *arg0);
extern Elem801C7308 D_801D6F40[];
s32 func_8002C0F4(void);
void func_8009F980(Obj801C6800 *arg0);
void func_8009F8A0(StTrig *arg0);
void func_8009FBEC(Obj801C6800 *arg0);
void func_8009FAFC(StTrigB *arg0);
void func_80053C20(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
extern u16 D_8009EFDA;
extern StPlayer D_80045198[2];
void func_8009F9B8(StPlayer *pl, StBox *box, s32 bit);
extern StVis D_801A6750;
extern StWorld D_801D8B58;
s32 func_80028E74(s32 arg0);
StBlast *func_80092544(s32 arg0, void *pos, s32 *spec);
extern s32 D_8009FC2C[];
extern StMActor D_801D8C08[];
void func_80079720(void);
extern s32 D_8009FC38[];
void func_8009309C(void *arg0, StVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_80093444(s32 arg0, void *arg1, StFxPos *arg2, s32 arg3, s32 arg4);
extern StGraph D_801D6C40;
void func_80014E9C(s32 x, s32 y, s32 z, StVec *out);
s16 func_800136E0(s16 a, s16 b, s32 step);
void func_80014714(StVec *arg0, s32 arg1, StVec *arg2);
s32 func_80073B64(StMine *arg0, StMine *arg1, StVec *arg2, StVec *arg3);
extern StShot D_8009FC30;
s16 func_80074E4C(s16 arg0, StMine *arg1);

#endif /* FDAT167_H */
