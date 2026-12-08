#include "fdat176.h"

/* A moving area's step: accelerate on each axis up to the top speed, move (func_80076E58, or func_80077308, which
   refuses a blocked step), and turn the acceleration around past either end of the run. The end test's result is
   an s16 (a narrow c is what gives retail's registers). */
void func_80097FE0(StArea *arg0) {
    StMover *t;
    StMoverDef *p;
    s16 a;
    s16 c;

    t = (StMover *)arg0->unk2C;
    p = (StMoverDef *)arg0->unk38;
    t->unk18 += p->unk6;
    if (p->unk6 > 0) {
        if (t->unk18 > p->unk0) {
            t->unk18 = p->unk0;
        }
    } else if (t->unk18 < -p->unk0) {
        t->unk18 = -p->unk0;
    }
    t->unk1A += p->unk8;
    if (p->unk8 > 0) {
        if (t->unk1A > p->unk2) {
            t->unk1A = p->unk2;
        }
    } else if (t->unk1A < -p->unk2) {
        t->unk1A = -p->unk2;
    }
    t->unk1C += p->unkA;
    if (p->unkA > 0) {
        if (t->unk1C > p->unk4) {
            t->unk1C = p->unk4;
        }
    } else if (t->unk1C < -p->unk4) {
        t->unk1C = -p->unk4;
    }
    t->unk8 = *(StVec *)&t->unk18;
    if (p->unk28 != 0) {
        func_80076E58(arg0);
    } else if (func_80077308(arg0) == 0) {
        t->unk8 = D_8003EA48;
    }
    a = p->unk6;
    if (a > 0) {
        c = arg0->unk10 > t->unk26;
    } else {
        c = arg0->unk10 < t->unk20;
    }
    if (c) {
        p->unk6 = -a;
    }
    a = p->unk8;
    if (a > 0) {
        c = arg0->unk12 > t->unk28;
    } else {
        c = arg0->unk12 < t->unk22;
    }
    if (c) {
        p->unk8 = -a;
    }
    a = p->unkA;
    if (a > 0) {
        c = arg0->unk14 > t->unk2A;
    } else {
        c = arg0->unk14 < t->unk24;
    }
    if (c) {
        p->unkA = -a;
    }
}

/* A moving area's handler: 0x8000 a hit takes its points; at 0 a sound, a burst, a blast and an effect at the
   box's centre, then the area takes its broken box (moved with the area since its start) or is removed */
s32 func_80098278(StArea *arg0, s32 arg1, s32 arg2, ...) {
    StVec v;
    StFxArg fx;
    StMoverDef *p;
    s32 d;
    s32 n;

    if (arg1 == 0x8000) {
        p = (StMoverDef *)arg0->unk38;
        d = p->unkC;
        if (d != 0xFFFF) {
            d -= ((u16 **)&arg2)[1][1];
            if (d <= 0) {
                v.unk0 = (arg0->unk18 + arg0->unk20) >> 1;
                v.unk2 = (arg0->unk1A + arg0->unk22) >> 1;
                v.unk4 = (arg0->unk1C + arg0->unk24) >> 1;
                p->unkC = 0xFFFF;
                if (p->unk12 != 0) {
                    func_80052E70(p->unk12, (StVec *)&arg0->unk10, p->unk13, 0);
                }
                if (p->unk11 != 0) {
                    D_80098AF4.unk11 = D_80098AF8.unk11 = p->unk11 * 100;
                    func_8008B7B8(0, &v, D_80098AF4.unk11 & 0x3FC, p->unk11 * 2 - 1, (s32 *)&D_80098AF4);
                }
                if (p->unk10 != 0) {
                    func_8008C164((StMActor *)arg0, (StVec *)&arg0->unk10, 0x1E, 0x14, p->unk10, 0);
                }
                if (p->unk14 != 0) {
                    fx.unk0 = 0x17;
                    fx.unk2 = p->unk16;
                    fx.unk4 = p->unk15;
                    func_8008C50C(0, &v, &fx, p->unk14, 1);
                }
                if (((StMoverDef *)arg0->unk38)->unkE != 0) {
                    n = arg0->unk26;
                    *(StVec *)&arg0->unk18 = ((StMoverDef *)arg0->unk38)->unk18;
                    *(StVec *)&arg0->unk20 = ((StMoverDef *)arg0->unk38)->unk20;
                    arg0->unk18 += arg0->unk10 - ((StMover *)arg0->unk2C)->unk10.unk0;
                    arg0->unk1A += arg0->unk12 - ((StMover *)arg0->unk2C)->unk10.unk2;
                    arg0->unk1C += arg0->unk14 - ((StMover *)arg0->unk2C)->unk10.unk4;
                    arg0->unk20 += arg0->unk10 - ((StMover *)arg0->unk2C)->unk10.unk0;
                    arg0->unk22 += arg0->unk12 - ((StMover *)arg0->unk2C)->unk10.unk2;
                    arg0->unk24 += arg0->unk14 - ((StMover *)arg0->unk2C)->unk10.unk4;
                    arg0->unk26 = n;
                    arg0->unk1E = ((StMoverDef *)arg0->unk38)->unkE;
                } else {
                    func_80071D48(arg0);
                }
            } else {
                p->unkC = d;
            }
        }
    }
    return 0;
}

/* Starts a moving area: its step, its velocity from the parameters' signed speeds (which become top speeds), its
   run (the area's unk0-unk4 to unk8-unkC), its start, and the handler when it can be destroyed. Retail's frame has
   0x90 bytes nothing touches. */
void func_80098578(StArea *arg0) {
    u8 unused[0x90];
    StMover *t;

    t = (StMover *)func_80076A48(0x1C);
    arg0->unk2C = (StLift *)t;
    t->unk0 = func_80097FE0;
    t->unk18 = ((StMoverDef *)arg0->unk38)->unk0;
    ((StMoverDef *)arg0->unk38)->unk0 = abs(((StMoverDef *)arg0->unk38)->unk0);
    t->unk1A = ((StMoverDef *)arg0->unk38)->unk2;
    ((StMoverDef *)arg0->unk38)->unk2 = abs(((StMoverDef *)arg0->unk38)->unk2);
    t->unk1C = ((StMoverDef *)arg0->unk38)->unk4;
    ((StMoverDef *)arg0->unk38)->unk4 = abs(((StMoverDef *)arg0->unk38)->unk4);
    *(StVec *)&t->unk18 = D_8003EA48;
    t->unk20 = arg0->unk0;
    t->unk22 = arg0->unk2;
    t->unk24 = arg0->unk4;
    t->unk26 = arg0->unk8;
    t->unk28 = arg0->unkA;
    t->unk2A = arg0->unkC;
    t->unk10 = *(StVec *)&arg0->unk10;
    if (((StMoverDef *)arg0->unk38)->unkC != 0) {
        arg0->unk2C->unk4 = func_80098278;
    }
}

/* Sets the player's trigger bit while its actor is inside box, and keeps boxes 1 and 2 */
void func_80098700(StPlayer *pl, StBox *box, s32 bit) {
    StActor *a = pl->unk398;

    if (a->x >= box->a.vx && a->x <= box->b.vx && a->y >= box->a.vy && a->y <= box->b.vy &&
        a->z >= box->a.vz && a->z <= box->b.vz) {
        pl->unk8 |= 1 << bit;
    }
    switch (bit) {
    case 1:
        pl->box1 = *box;
        break;
    case 2:
        pl->box2 = *box;
        break;
    }
}

/* A box trigger: its box from the centre and extents, tested against both player records */
void func_80098844(StTrigB *arg0) {
    StBox box;

    box.a.vx = arg0->x + ((s8)arg0->ext[0] << 8);
    box.b.vx = arg0->x + ((s8)arg0->ext[3] << 8);
    box.a.vy = arg0->y + ((s8)arg0->ext[1] << 8);
    box.b.vy = arg0->y + ((s8)arg0->ext[4] << 8);
    box.a.vz = arg0->z + ((s8)arg0->ext[2] << 8);
    box.b.vz = arg0->z + ((s8)arg0->ext[5] << 8);
    if (D_80097EB2 != 0xFFFF) {
        func_80098700(&D_80045198[0], &box, arg0->unk28);
        func_80098700(&D_80045198[1], &box, arg0->unk28);
    }
}

/* AC1 fdat004 func_801C6734 */
void func_80098934(Obj801C6734 *arg0) {
    Sub801C5FDC *task;

    task = func_80077F9C(0);
    arg0->unk14 = task;
    task->unk0 = func_80098844;
}

void func_8009896C(void) {
}

void func_80098974(void) {
    func_8005BA84(0x208, 0x140, 8, 0x40, 0, 1, 1);
}

void func_800989B0(void) {
}

/* The stage script: a player in state 1 gets flag bit 20; while it is set, its actor's height is held at 30000 or
   below and its camera's unk1E at 5000 or below */
void func_800989B8(void) {
    StMActor *a;

    if ((D_80045198[0].unk8 & 7) == 1) {
        D_80045198[0].unk250 |= 0x100000;
    }
    if ((D_80045198[1].unk8 & 7) == 1) {
        D_80045198[1].unk250 |= 0x100000;
    }
    if ((D_80045198[0].unk250 >> 20) & 1) {
        a = &D_801D4BC0[0];
        if (a->unk8.unk2 > 30000) {
            a->unk8.unk2 = 30000;
        }
        if (D_80045198[0].unk39C->unk1E > 5000) {
            D_80045198[0].unk39C->unk1E = 5000;
            D_80045198[0].unk39C->unk8 |= 1;
        }
    }
    if ((D_80045198[1].unk250 >> 20) & 1) {
        a = &D_801D4BC0[1];
        if (a->unk8.unk2 > 30000) {
            a->unk8.unk2 = 30000;
        }
        if (D_80045198[1].unk39C->unk1E > 5000) {
            D_80045198[1].unk39C->unk1E = 5000;
            D_80045198[1].unk39C->unk8 |= 1;
        }
    }
}

INCLUDE_RODATA("asm/USA/fdat176/nonmatchings/fdat176", D_80097EC0);
