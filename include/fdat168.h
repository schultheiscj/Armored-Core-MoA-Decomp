#ifndef FDAT168_H
#define FDAT168_H

#include "common.h"
#include "ac1/fdat086.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80098350(Obj801C6870 *arg0);
void func_800988C8(Obj801C6800 *arg0);
Sub801C6800 *func_80077F70(s32 arg0);
s32 func_80098708(StMine *arg0, StShot *arg1, StVec *arg2, StVec *arg3, s32 arg4);
void func_80098600(StMine *arg0);
void func_80098364(StMine *arg0);
extern Elem801C7308 D_801CCFB8[];
s32 func_8002C0F4(void);
void func_80098AB0(Obj801C6800 *arg0);
void func_800989D0(StTrig *arg0);
void func_80098D1C(Obj801C6800 *arg0);
void func_80098C2C(StTrigB *arg0);
void func_800536A0(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_80098AE8(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_8009810A;
extern StPlayer D_80045198[2];
extern StVis D_8019C7C8;
extern StWorld D_801CEBD0;
s32 func_80028E74(s32 arg0);
StBlast *func_8008B854(s32 arg0, void *pos, s32 *spec);
extern s32 D_80098D5C[];
extern StMActor D_801CEC80[];
void func_80077A64(void);
extern s32 D_80098D68[];
void func_8008C3AC(void *arg0, StVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8008C754(s32 arg0, void *arg1, StFxPos *arg2, s32 arg3, s32 arg4);
extern StGraph D_801CCCB8;
void func_80014E9C(s32 x, s32 y, s32 z, StVec *out);
s16 func_800136E0(s16 a, s16 b, s32 step);
void func_80014714(StVec *arg0, s32 arg1, StVec *arg2);
s32 func_80071EA8(StMine *arg0, StMine *arg1, StVec *arg2, StVec *arg3);
extern StShot D_80098D60;
s16 func_80073190(s16 arg0, StMine *arg1);

#endif /* FDAT168_H */
