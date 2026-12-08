#include "fdat155.h"

/* Drops a spent trigger: adds its score, then either gives the area the box and unk1E it carries (keeping its count
   unk26) and drops its task, or removes the area (func_800725DC) unless its kind is 0x63 (then only the task). */
void func_80098F60(StArea *arg0) {
    StTrigDef *t;
    s32 n;

    if (((StTrigDef *)arg0->unk38)->unk12 >= 0) {
        D_801E0130.unk24 += ((StTrigDef *)arg0->unk38)->unk12;
    } else {
        D_801E0130.unk28 += ((StTrigDef *)arg0->unk38)->unk12;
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
        func_800725DC(arg0);
    } else {
        arg0->unk2C = NULL;
    }
}

s32 func_8009905C(StArea *arg0, s32 arg1, s32 arg2, ...) {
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
                    func_800530D4(t->unk4, (StVec *)&arg0->unk10, t->unk5, 0);
                }
                if (t->unk3 != 0) {
                    D_80099628.unk11 = t->unk3 * 100;
                    func_8008CB04(0, &v, D_80099628.unk11 & 0x3FC, t->unk3 * 2 - 1, (s32 *)&D_80099628);
                }
                if (t->unk2 != 0) {
                    func_8008D4B0((StMActor *)arg0, (StVec *)&arg0->unk10, 0x1E, 0x14, t->unk2, 0);
                }
                if (t->unkC != 0 && t->unkC != 0x63) {
                    fx.unk0 = 0x17;
                    fx.unk2 = t->unkE;
                    fx.unk4 = t->unkD;
                    func_8008D858(0, &v, &fx, t->unkC, 1);
                }
                if (func_80072694(arg0) != 0) {
                    func_80098F60(arg0);
                    func_80090810(t->unk6, t->unk7, t->unk8, t->unkA, t->unkB);
                } else {
                    func_80098F60(arg0);
                }
            } else {
                t->unk0 = d;
            }
        }
    }
    return 0;
}

/* Starts an area's trigger task (kind 0) with its handler. */
void func_8009926C(StArea *arg0) {
    StLift *task;

    task = func_800772DC(0);
    arg0->unk2C = task;
    task->unk4 = func_8009905C;
}

/* A trigger's box from its centre and extents, handed to the program with its parameters */
void func_800992A4(StTrig *arg0) {
    StBox box;

    box.a.vx = arg0->x + ((s8)arg0->ext[0] << 8);
    box.a.vy = arg0->y + ((s8)arg0->ext[1] << 8);
    box.a.vz = arg0->z + ((s8)arg0->ext[2] << 8);
    box.b.vx = arg0->x + ((s8)arg0->ext[3] << 8);
    box.b.vy = arg0->y + ((s8)arg0->ext[4] << 8);
    box.b.vz = arg0->z + ((s8)arg0->ext[5] << 8);
    func_8005394C(&box.a, &box.b, arg0->unk28, arg0->unk2A, arg0->unk2B, arg0->unk2C, arg0->unk2D, arg0->unk2E);
}

/* AC1 fdat004 func_801C6734 */
void func_80099384(Obj801C6734 *arg0) {
    Sub801C5FDC *task;

    task = func_80078830(0);
    arg0->unk14 = task;
    task->unk0 = func_800992A4;
}

/* Sets the player's trigger bit while its actor is inside box, and keeps boxes 1 and 2 */
void func_800993BC(StPlayer *pl, StBox *box, s32 bit) {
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

/* A box trigger: its box from the centre and extents, tested against both players */
void func_80099500(StTrigB *arg0) {
    StBox box;

    box.a.vx = arg0->x + ((s8)arg0->ext[0] << 8);
    box.b.vx = arg0->x + ((s8)arg0->ext[3] << 8);
    box.a.vy = arg0->y + ((s8)arg0->ext[1] << 8);
    box.b.vy = arg0->y + ((s8)arg0->ext[4] << 8);
    box.a.vz = arg0->z + ((s8)arg0->ext[2] << 8);
    box.b.vz = arg0->z + ((s8)arg0->ext[5] << 8);
    if (D_80098E32 != 0xFFFF) {
        func_800993BC(D_8003EAA4, &box, arg0->unk28);
        func_800993BC(D_8003EAA8, &box, arg0->unk28);
    }
}

/* AC1 fdat004 func_801C6734 */
void func_800995E8(Obj801C6734 *arg0) {
    Sub801C5FDC *task;

    task = func_80078830(0);
    arg0->unk14 = task;
    task->unk0 = func_80099500;
}

void func_80099620(void) {
}

INCLUDE_RODATA("asm/USA/fdat155/nonmatchings/fdat155", D_80098E40);
