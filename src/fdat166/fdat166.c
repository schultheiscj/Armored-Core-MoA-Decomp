#include "fdat166.h"

/* A spent mine's step (AC1 fdat086 func_801C683C): every 8 frames, while its area is drawn and player 0's actor
   is within 6000, a small blast */
void func_80097FE0(StMine *arg0) {
    StMineTask *sub;
    s32 dx;
    s32 dy;
    s32 dz;
    StBlast *e;

    sub = arg0->unk14;
    if (!(sub->unk8 & 7)) {
        if (D_801A2568.unk6710[(s16)arg0->unkE >> 5] & (1 << (arg0->unkE & 0x1F))) {
            dx = D_801D4B10.unkB0[0].unk8.unk0 - arg0->unk0;
            dy = D_801D4B10.unkB0[0].unk8.unk2 - arg0->unk2;
            dz = D_801D4B10.unkB0[0].unk8.unk4 - arg0->unk4;
            if (func_80028E74(dx * dx + dy * dy + dz * dz) < 0x1770) {
                e = func_8008B60C(0, arg0, D_80098B04);
                e->unk10 = 5;
                e->unkC0 = 0xC8;
                e->unkBE = 0xC8;
                e->unkC2 = 0x64;
            }
        }
    }
    sub->unk8++;
}

/* AC1 fdat086 func_801C6960 */
void func_800980F8(Obj801C6870 *arg0) {
    arg0->unkA += 0x80;
}

/* A drone's step (AC1 fdat086 func_801C6974): turn toward its node and move; blocked, it is hit as by D_80098B08;
   at the node it goes on to the linked one, or back to its first */
void func_8009810C(StMine *arg0) {
    StVec d;
    StVec r;
    StVec out;
    StMineTask *t;
    StNode *n;

    t = arg0->unk14;
    n = t->unkC;
    d.unk0 = n->unk0 - arg0->unk0;
    d.unk2 = n->unk2 - arg0->unk2;
    d.unk4 = n->unk4 - arg0->unk4;
    func_80014E9C(d.unk0, d.unk2, d.unk4, &r);
    arg0->unk8 = func_800136E0(arg0->unk8, r.unk0, arg0->unk2C);
    arg0->unkA = func_800136E0(arg0->unkA, r.unk2 - 0x400, arg0->unk2C);
    arg0->unkC = func_800136E0(arg0->unkC, r.unk4, arg0->unk2C);
    func_80014714(&d, arg0->unk2A, &d);
    if (func_80071ED4(arg0, arg0, &d, &out) != 0) {
        if (arg0->unk14 != NULL && arg0->unk14->unk4 != NULL) {
            arg0->unk14->unk4(arg0, &D_80098B08, &d, &out, D_80098B08.unk2);
        }
    } else {
        arg0->unk0 += d.unk0;
        arg0->unk2 += d.unk2;
        arg0->unk4 += d.unk4;
    }
    if (arg0->unk0 >= n->unk0 - 0x20 && n->unk0 + 0x20 >= arg0->unk0 && arg0->unk2 >= n->unk2 - 0x28 &&
        n->unk2 + 0x20 >= arg0->unk2 && arg0->unk4 >= n->unk4 - 0x20 && n->unk4 + 0x20 >= arg0->unk4) {
        if (n->unk28 != 0) {
            t->unkC = &D_801D2EF8[n->unk28];
        } else {
            n = &D_801D2EF8[arg0->unk28];
            t->unkC = n;
            arg0->unk0 = n->unk0;
            arg0->unk2 = n->unk2;
            arg0->unk4 = n->unk4;
        }
    }
    arg0->unkE = func_800731BC(arg0->unkE, arg0);
}

/* A mine's step (AC1 fdat086 func_801C6BA0): every 8 frames, an actor within its radius sets it off */
void func_800983A8(StMine *arg0) {
    StVec b;
    StShot s;
    StMineTask *t;
    StMActor *a;
    s32 i;
    s32 dx;
    s32 dy;
    s32 dz;

    t = arg0->unk14;
    if (!(++t->unk8 & 7)) {
        a = D_801D4BC0;
        i = 2;
        do {
            if (a->unk0 != NULL) {
                dx = (a->unk8.unk0 - arg0->unk0) >> 2;
                dy = (a->unk8.unk2 - arg0->unk2) >> 2;
                dz = (a->unk8.unk4 - arg0->unk4) >> 2;
                if ((u32)(dx * dx + dy * dy + dz * dz) < (u32)t->unkC) {
                    func_800984B0(arg0, &s, &b, &b, 0);
                }
            }
            a++;
        } while (--i != 0);
    }
}

/* A mine's hit callback (AC1 fdat086 func_801C6CAC): once, it blows up (a blast if its area is drawn), starts its
   effect, and turns into its node's kind with the spent step, or is gone */
s32 func_800984B0(StMine *arg0, StShot *arg1, StVec *arg2, StVec *arg3, s32 arg4) {
    StVec v;
    StFxPos fx;
    StMineTask *t;

    t = arg0->unk14;
    if (arg1 != NULL) {
        if (t->unk9 != 0) {
            return 0;
        }
        t->unk9 = 1;
        arg0->unk1C |= 0x4000;
        func_80077A90();
        if (D_801A2568.unk6710[(s16)arg0->unkE >> 5] & (1 << (arg0->unkE & 0x1F))) {
            v.unk0 = arg0->unk0;
            v.unk4 = arg0->unk4;
            v.unk2 = arg0->unk2 - (arg0->unk20 >> 1);
            func_8008B60C(0, &v, D_80098B10);
            func_8008C164(arg0, &v, 0xA, 0x14, 8, 0);
        }
        if (arg0->unk24 != 0) {
            fx.unk0 = 0x17;
            fx.unk2 = arg0->unk26;
            fx.unk4 = arg0->unk25;
            fx.unk8 = *(StVec *)&arg0->unk0;
            func_8008C50C(0, arg0, &fx, arg0->unk24, 1);
        }
        if (arg0->unk22 != 0) {
            arg0->unk6 = D_801D2BF8.unk300[arg0->unk22].unk6;
            t->unk0 = func_80097FE0;
            t->unk8 = 0;
        } else {
            arg0->unk6 = -1;
            arg0->unk14 = NULL;
            arg0->unk1C |= 0x8000;
            func_80077A90();
        }
        return 0;
    }
}

/* AC1 fdat086 func_801C6E64 */
void func_80098670(Obj801C6800 *arg0) {
    arg0->unk14 = func_80077F9C(8);
    arg0->unk14->unk4 = func_800984B0;
    switch (arg0->unk23) {
    case 1:
        arg0->unk14->unk0 = func_800980F8;
        break;
    case 2:
        arg0->unk14->unk0 = func_8009810C;
        arg0->unk14->unkC = (u32)&D_801D2EF8[arg0->unk28];
        break;
    case 3:
        arg0->unk14->unk0 = func_800983A8;
        arg0->unk14->unkC = (u32)(arg0->unk28 * arg0->unk28) >> 4;
        arg0->unk14->unk8 = func_8002C0F4() & 0x1F;
        break;
    }
    arg0->unk14->unk9 = 0;
}

/* A trigger's box from its centre and extents, handed to the program with its parameters */
void func_80098778(StTrig *arg0) {
    StBox box;

    box.a.vx = arg0->x + ((s8)arg0->ext[0] << 8);
    box.a.vy = arg0->y + ((s8)arg0->ext[1] << 8);
    box.a.vz = arg0->z + ((s8)arg0->ext[2] << 8);
    box.b.vx = arg0->x + ((s8)arg0->ext[3] << 8);
    box.b.vy = arg0->y + ((s8)arg0->ext[4] << 8);
    box.b.vz = arg0->z + ((s8)arg0->ext[5] << 8);
    func_80053738(&box.a, &box.b, arg0->unk28, arg0->unk2A, arg0->unk2B, arg0->unk2C, arg0->unk2D, arg0->unk2E);
}

/* AC1 fdat086 func_801C6800 */
void func_80098858(Obj801C6800 *arg0) {
    Sub801C6800 *task;

    task = func_80077F9C(0);
    arg0->unk14 = task;
    task->unk0 = func_80098778;
}

/* Sets the player's trigger bit while its actor is inside box, and keeps boxes 1 and 2 */
void func_80098890(StPlayer *pl, StBox *box, s32 bit) {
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
void func_800989D4(StTrigB *arg0) {
    StBox box;

    box.a.vx = arg0->x + ((s8)arg0->ext[0] << 8);
    box.b.vx = arg0->x + ((s8)arg0->ext[3] << 8);
    box.a.vy = arg0->y + ((s8)arg0->ext[1] << 8);
    box.b.vy = arg0->y + ((s8)arg0->ext[4] << 8);
    box.a.vz = arg0->z + ((s8)arg0->ext[2] << 8);
    box.b.vz = arg0->z + ((s8)arg0->ext[5] << 8);
    if (D_80097EB2 != 0xFFFF) {
        func_80098890(&D_80045198[0], &box, arg0->unk28);
        func_80098890(&D_80045198[1], &box, arg0->unk28);
    }
}

/* AC1 fdat086 func_801C6800 */
void func_80098AC4(Obj801C6800 *arg0) {
    Sub801C6800 *task;

    task = func_80077F9C(0);
    arg0->unk14 = task;
    task->unk0 = func_800989D4;
}

void func_80098AFC(void) {
}

INCLUDE_RODATA("asm/USA/fdat166/nonmatchings/fdat166", D_80097EC0);
