#include "fdat153.h"

/* Drops a spent trigger: adds its score, then either gives the area the box and unk1E it carries (keeping its count
   unk26) and drops its task, or removes the area (func_80071D1C) unless its kind is 0x63 (then only the task). */
void func_80098238(StArea *arg0) {
    StTrigDef *t;
    s32 n;

    if (((StTrigDef *)arg0->unk38)->unk12 >= 0) {
        D_801DF408.unk24 += ((StTrigDef *)arg0->unk38)->unk12;
    } else {
        D_801DF408.unk28 += ((StTrigDef *)arg0->unk38)->unk12;
    }
    t = (StTrigDef *)arg0->unk38;
    if (t->unk10 != 0) {
        n = arg0->unk26;
        *(StVec *)&arg0->unk18 = t->unk14;
        *(StVec *)&arg0->unk20 = ((StTrigDef *)arg0->unk38)->unk1C;
        arg0->unk26 = n;
        arg0->unk1E = ((StTrigDef *)arg0->unk38)->unk10;
        arg0->unk2C = NULL;
    } else if (t->unkC != 0x63) {
        func_80071D1C(arg0);
    } else {
        arg0->unk2C = NULL;
    }
}

s32 func_80098334(StArea *arg0, s32 arg1, s32 arg2, ...) {
    StVec v;
    StFxArg fx;
    StTrigDef *t;
    s32 d;

    if (arg1 == 0x8000) {
        t = (StTrigDef *)arg0->unk38;
        d = t->unk0;
        if (d != 0xFFFF) {
            d -= ((u16 **)&arg2)[1][1];
            if (d <= 0) {
                v.unk0 = (arg0->unk18 + arg0->unk20) >> 1;
                v.unk2 = (arg0->unk1A + arg0->unk22) >> 1;
                v.unk4 = (arg0->unk1C + arg0->unk24) >> 1;
                t->unk0 = 0xFFFF;
                if (t->unk4 != 0) {
                    func_80052E00(t->unk4, (StVec *)&arg0->unk10, t->unk5, 0);
                }
                if (t->unk3 != 0) {
                    D_80098A28.unk11 = t->unk3 * 100;
                    func_8008BA00(0, &v, D_80098A28.unk11 & 0x3FC, t->unk3 * 2 - 1, (s32 *)&D_80098A28);
                }
                if (t->unk2 != 0) {
                    func_8008C3AC((StMActor *)arg0, (StVec *)&arg0->unk10, 0x1E, 0x14, t->unk2, 0);
                }
                if (t->unkC != 0 && t->unkC != 0x63) {
                    fx.unk0 = 0x17;
                    fx.unk2 = t->unkE;
                    fx.unk4 = t->unkD;
                    func_8008C754(0, &v, &fx, t->unkC, 1);
                }
                if (func_80071DD4(arg0) != 0) {
                    func_80098238(arg0);
                    func_8008F70C(t->unk6, t->unk7, t->unk8, t->unkA, t->unkB);
                } else {
                    func_80098238(arg0);
                }
            } else {
                t->unk0 = d;
            }
        }
    }
    return 0;
}

/* Starts an area's trigger task (kind 0) with its handler. */
void func_80098544(StArea *arg0) {
    StLift *task;

    task = func_80076A1C(0);
    arg0->unk2C = task;
    task->unk4 = func_80098334;
}

/* A debris particle's step (AC1 fdat024 func_801C63CC): size from unk2A, spin, then move and accelerate */
void func_8009857C(StFx *arg0) {
    arg0->unkC2 = arg0->unk2A >> 4;
    arg0->unk2A += arg0->unk22;
    arg0->unkBC += arg0->unk2C;
    arg0->unkBD += arg0->unk2D;
    arg0->unkBE += arg0->unk2E;
    arg0->unk0 += arg0->unk1C >> 8;
    arg0->unk2 += arg0->unk1E >> 8;
    arg0->unk4 += arg0->unk20 >> 8;
    arg0->unk1C += arg0->unk24;
    arg0->unk1E += arg0->unk26;
    arg0->unk20 += arg0->unk28;
}

/* A hazard's tick for one actor: inside the box, it is hurt (kind 7) and sparks fly at a random point of it
   (unk29 0) or debris off its model (1) */
void func_80098648(StMActor *a, StHazard *hz, StBox *box) {
    StHitArg h;
    StVec v;
    StPoint pts[2];
    s32 spec[1];
    StFx *e;

    if (a->unk8.unk0 >= box->a.vx && box->b.vx >= a->unk8.unk0 && a->unk8.unk2 >= box->a.vy &&
        box->b.vy >= a->unk8.unk2 && a->unk8.unk4 >= box->a.vz && box->b.vz >= a->unk8.unk4) {
        h.unk0 = 7;
        h.unk2 = hz->unk2A;
        h.unk4 = 0;
        func_80088464(NULL, a, &h, &D_8003EA48, &D_8003EA48);
        switch (hz->unk29) {
        case 0:
            spec[0] = 0x01901D88;
            v.unk0 = a->unk8.unk0 + func_80015168(a->unk28);
            v.unk4 = a->unk8.unk4 + func_80015168(a->unk28);
            v.unk2 = a->unk8.unk2 - func_80015138(a->unk2A);
            func_8008B854(0, &v, spec);
            break;
        case 1:
            if (func_8005B8F8(a->unk68, a->unk8.unk6 + 0x80, &a->unk8, &a->unk10, 1, pts) != 0) {
                e = func_8008BF04(0, &pts[0].unk4, 0x126, 5, 6, D_80098A2C, D_80098A34, D_80098A3C, D_80098A40);
                e->unk16 = 0x28;
                e->unkC4 = 0x50;
                e->unk18 = func_8009857C;
                e->unk2A = e->unkC2 << 4;
            }
            break;
        }
    }
}

/* A hazard zone's step (AC1 fdat024 func_801C6498): every unk28 frames, its box is tested against both actors,
   with D_8003EAA0 naming the actor's player record */
void func_8009884C(StHazard *arg0) {
    StBox b;
    StTask *t;

    t = arg0->unk14;
    if (t->unk8 == 0) {
        t->unk8 = arg0->unk28;
        b.a.vx = arg0->x + ((s8)arg0->ext[0] << 8);
        b.b.vx = arg0->x + ((s8)arg0->ext[3] << 8);
        b.a.vy = arg0->y + ((s8)arg0->ext[1] << 8);
        b.b.vy = arg0->y + ((s8)arg0->ext[4] << 8);
        b.a.vz = arg0->z + ((s8)arg0->ext[2] << 8);
        b.b.vz = arg0->z + ((s8)arg0->ext[5] << 8);
        D_8003EAA0 = &D_80045198[0];
        func_80098648(&D_801CEC80[0], arg0, &b);
        D_8003EAA0 = &D_80045198[1];
        func_80098648(&D_801CEC80[1], arg0, &b);
    } else {
        t->unk8--;
    }
}

/* Starts a hazard zone's task (AC1 fdat024 func_801C674C): its first tick at a random frame of the period */
void func_80098980(StHazard *arg0) {
    StTask *task;

    task = func_80077F70(4);
    arg0->unk14 = task;
    task->unk0 = func_8009884C;
    arg0->unk14->unk8 = func_80015138(arg0->unk28);
}

void func_800989D0(void) {
}

void func_800989D8(void) {
    func_8005C048(1, 0x1E3, 0xFE, 1, 0, 1, 2);
}

void func_80098A18(void) {
}

void func_80098A20(void) {
}

INCLUDE_RODATA("asm/USA/fdat153/nonmatchings/fdat153", D_80098118);
