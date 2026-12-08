#ifndef FDAT175_H
#define FDAT175_H

#include "common.h"
#include "ac1/fdat004.h"  /* AC1's types, for code ported from AC1 (tools/ac1_types.py) */
#include "psyq_gte.h"
#include "gte.h"
#include "stage2.h"

/* @decls (tools/portlib.py) */
void func_800998AC(Obj801C6734 *arg0);
Sub801C5FDC *func_80078830(s32 arg0);
void func_800997C4(StTrigB *arg0);
void func_80099680(StPlayer *pl, StBox *box, s32 bit);
extern u16 D_80098E32;
extern StPlayer *D_8003EAA4;
extern StPlayer *D_8003EAA8;

extern StCam D_801D1CE8;

void func_8005C8F8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

void func_80098F60(StArea *arg0);
s32 func_800991F8(StArea *arg0, s32 arg1, s32 arg2, ...);
void func_800994F8(StArea *arg0);
void *func_800772DC(s32 arg0);
extern StVec D_8003EA48;
void func_800725DC(StArea *arg0);
void func_800530D4(s32 arg0, StVec *arg1, s32 arg2, s32 arg3);
void func_8008CB04(s32 arg0, StVec *arg1, s32 arg2, s32 arg3, s32 *arg4);
void func_8008D4B0(StMActor *arg0, StVec *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_8008D858(s32 arg0, StVec *arg1, StFxArg *arg2, s32 arg3, s32 arg4);
void func_800776EC(StArea *arg0);
s32 func_80077B9C(StArea *arg0);
extern StBurstShape D_80099A68;
extern StBurstShape D_80099A6C;

#endif /* FDAT175_H */
