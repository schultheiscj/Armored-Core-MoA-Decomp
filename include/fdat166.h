#ifndef FDAT166_H
#define FDAT166_H

#include "common.h"
#include "ac1/fdat086.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_800980F8(Obj801C6870 *arg0);
void func_80098670(Obj801C6800 *arg0);
Sub801C6800 *func_80077F9C(s32 arg0);
s32 func_800984B0(StMine *arg0, StShot *arg1, StVec *arg2, StVec *arg3, s32 arg4);
void func_800983A8(StMine *arg0);
void func_8009810C(StMine *arg0);
extern Elem801C7308 D_801D2EF8[];
s32 func_8002C0F4(void);
void func_80098858(Obj801C6800 *arg0);
void func_80098778(StTrig *arg0);
void func_80098AC4(Obj801C6800 *arg0);
void func_800989D4(StTrigB *arg0);
void func_80053738(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_80098890(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_80097EB2;
extern StPlayer D_80045198[2];
extern StMActor D_801D4BC0[];
void func_80014E9C(s32 x, s32 y, s32 z, StVec *out);
s16 func_800136E0(s16 a, s16 b, s32 step);
void func_80014714(StVec *arg0, s32 arg1, StVec *arg2);
s32 func_80071ED4(StMine *arg0, StMine *arg1, StVec *arg2, StVec *arg3);
extern StShot D_80098B08;
s16 func_800731BC(s16 arg0, StMine *arg1);

/* @hand */
extern StVis1 D_801A2568;
extern StWorld D_801D4B10;
extern StGraph D_801D2BF8;
extern s32 D_80098B04[];
extern s32 D_80098B10[];
s32 func_80028E74(s32 arg0);
StBlast *func_8008B60C(s32 arg0, void *pos, s32 *spec);
void func_8008C164(void *arg0, StVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8008C50C(s32 arg0, void *arg1, StFxPos *arg2, s32 arg3, s32 arg4);
void func_80077A90(void);

#endif /* FDAT166_H */
