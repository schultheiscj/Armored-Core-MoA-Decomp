#include "fdat197.h"

/* A zone area's step: while the area is drawn, its box goes to the program with its parameters */
void func_8009F108(StArea *arg0) {
    s32 i;
    StZoneParm *p;

    i = arg0 - D_801C2018;
    if (D_801A6750.unk6598[i >> 5] & (1 << (i & 0x1F))) {
        p = (StZoneParm *)arg0->unk38;
        func_80053C20((SVECTOR *)&arg0->unk18, (SVECTOR *)&arg0->unk20, p->unk0, p->unk2, p->unk3, p->unk4, p->unk5,
                      p->unk6);
    }
}

/* AC1 fdat004 func_801C66D8 */
void func_8009F1A4(Obj801C66D8 *arg0) {
    s32 unused[36];

    arg0->unk2C = func_800786D8(0);
    arg0->unk2C->unk0 = func_8009F108;
    arg0->unk2C->unk4 = NULL;
}

/* AC1 fdat004 func_801C6720 */
void func_8009F1E8(Obj801C6720 *arg0) {
    arg0->unkA += 0x20;
}

/* AC1 fdat004 func_801C6734 */
void func_8009F1FC(Obj801C6734 *arg0) {
    Sub801C5FDC *task;

    task = func_80079C2C(0);
    arg0->unk14 = task;
    task->unk0 = func_8009F1E8;
}

/* A trigger's box from its centre and extents, handed to the program with its parameters */
void func_8009F234(StTrig *arg0) {
    StBox box;

    box.a.vx = arg0->x + ((s8)arg0->ext[0] << 8);
    box.a.vy = arg0->y + ((s8)arg0->ext[1] << 8);
    box.a.vz = arg0->z + ((s8)arg0->ext[2] << 8);
    box.b.vx = arg0->x + ((s8)arg0->ext[3] << 8);
    box.b.vy = arg0->y + ((s8)arg0->ext[4] << 8);
    box.b.vz = arg0->z + ((s8)arg0->ext[5] << 8);
    func_80053C20(&box.a, &box.b, arg0->unk28, arg0->unk2A, arg0->unk2B, arg0->unk2C, arg0->unk2D, arg0->unk2E);
}

/* AC1 fdat004 func_801C6734 */
void func_8009F314(Obj801C6734 *arg0) {
    Sub801C5FDC *task;

    task = func_80079C2C(0);
    arg0->unk14 = task;
    task->unk0 = func_8009F234;
}

/* Sets the player's trigger bit while its actor is inside box, and keeps boxes 1 and 2 */
void func_8009F34C(StPlayer *pl, StBox *box, s32 bit) {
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
void func_8009F490(StTrigB *arg0) {
    StBox box;

    box.a.vx = arg0->x + ((s8)arg0->ext[0] << 8);
    box.b.vx = arg0->x + ((s8)arg0->ext[3] << 8);
    box.a.vy = arg0->y + ((s8)arg0->ext[1] << 8);
    box.b.vy = arg0->y + ((s8)arg0->ext[4] << 8);
    box.a.vz = arg0->z + ((s8)arg0->ext[2] << 8);
    box.b.vz = arg0->z + ((s8)arg0->ext[5] << 8);
    if (D_8009EFDA != 0xFFFF) {
        func_8009F34C(&D_80045198[0], &box, arg0->unk28);
        func_8009F34C(&D_80045198[1], &box, arg0->unk28);
    }
}

/* AC1 fdat004 func_801C6734 */
void func_8009F580(Obj801C6734 *arg0) {
    Sub801C5FDC *task;

    task = func_80079C2C(0);
    arg0->unk14 = task;
    task->unk0 = func_8009F490;
}

void func_8009F5B8(void) {
}

INCLUDE_RODATA("asm/USA/fdat197/nonmatchings/fdat197", D_8009EFE8);
