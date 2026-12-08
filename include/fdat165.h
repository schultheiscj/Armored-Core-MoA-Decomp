#ifndef FDAT165_H
#define FDAT165_H

#include "common.h"
#include "ac1/fdat086.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_80099078(Obj801C6870 *arg0);
void func_800995F0(Obj801C6800 *arg0);
Sub801C6800 *func_80078830(s32 arg0);
s32 func_80099430(StMine *arg0, StShot *arg1, StVec *arg2, StVec *arg3, s32 arg4);
void func_80099328(StMine *arg0);
void func_8009908C(StMine *arg0);
extern StNode D_801CDCE0[];  /* the node graph's nodes */
s32 func_8002C0F4(void);
void func_800997D8(Obj801C6800 *arg0);
void func_800996F8(StTrig *arg0);
void func_80099A3C(Obj801C6800 *arg0);
void func_80099954(StTrigB *arg0);

void func_8005394C(SVECTOR *a, SVECTOR *b, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void func_80099810(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_80098E32;
extern StPlayer *D_8003EAA4;
extern StPlayer *D_8003EAA8;
extern StVis D_8019D4F0;
extern StWorld D_801CF8F8;
s32 func_80028E74(s32 arg0);
StBlast *func_8008C958(s32 arg0, void *pos, s32 *spec);
extern s32 D_80099A7C[];
extern StMActor D_801CF9A8[];
void func_80078324(void);
extern s32 D_80099A88[];
void func_8008D4B0(void *arg0, StVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8008D858(s32 arg0, void *arg1, StFxPos *arg2, s32 arg3, s32 arg4);
extern StGraph D_801CD9E0;

/* @hand */
extern StShot D_80099A80;
void func_80014E9C(s32 x, s32 y, s32 z, StVec *out);
s16 func_800136E0(s16 a, s16 b, s32 step);
void func_80014714(StVec *arg0, s32 arg1, StVec *arg2);
s32 func_80072768(StMine *arg0, StMine *arg1, StVec *arg2, StVec *arg3);
s16 func_80073A50(s16 arg0, StMine *arg1);

#endif /* FDAT165_H */
