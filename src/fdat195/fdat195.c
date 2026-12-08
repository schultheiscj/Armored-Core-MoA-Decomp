#include "fdat195.h"

/* A zone area's step: while the area is drawn, its box goes to the program with its parameters */
void func_80098F60(StArea *arg0) {
    s32 i;
    StZoneParm *p;

    i = arg0 - D_801B8DB8;
    if (D_8019D4F0.unk6598[i >> 5] & (1 << (i & 0x1F))) {
        p = (StZoneParm *)arg0->unk38;
        func_8005394C((SVECTOR *)&arg0->unk18, (SVECTOR *)&arg0->unk20, p->unk0, p->unk2, p->unk3, p->unk4, p->unk5,
                      p->unk6);
    }
}

/* AC1 fdat004 func_801C66D8 */
void func_80098FFC(Obj801C66D8 *arg0) {
    s32 unused[36];

    arg0->unk2C = func_800772DC(0);
    arg0->unk2C->unk0 = func_80098F60;
    arg0->unk2C->unk4 = NULL;
}

/* AC1 fdat004 func_801C6720 */
void func_80099040(Obj801C6720 *arg0) {
    arg0->unkA += 0x20;
}

/* AC1 fdat004 func_801C6734 */
void func_80099054(Obj801C6734 *arg0) {
    Sub801C5FDC *task;

    task = func_80078830(0);
    arg0->unk14 = task;
    task->unk0 = func_80099040;
}

/* A trigger's box from its centre and extents, handed to the program with its parameters */
void func_8009908C(StTrig *arg0) {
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
void func_8009916C(Obj801C6734 *arg0) {
    Sub801C5FDC *task;

    task = func_80078830(0);
    arg0->unk14 = task;
    task->unk0 = func_8009908C;
}

/* Sets the player's trigger bit while its actor is inside box, and keeps boxes 1 and 2 */
void func_800991A4(StPlayer *pl, StBox *box, s32 bit) {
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
void func_800992E8(StTrigB *arg0) {
    StBox box;

    box.a.vx = arg0->x + ((s8)arg0->ext[0] << 8);
    box.b.vx = arg0->x + ((s8)arg0->ext[3] << 8);
    box.a.vy = arg0->y + ((s8)arg0->ext[1] << 8);
    box.b.vy = arg0->y + ((s8)arg0->ext[4] << 8);
    box.a.vz = arg0->z + ((s8)arg0->ext[2] << 8);
    box.b.vz = arg0->z + ((s8)arg0->ext[5] << 8);
    if (D_80098E32 != 0xFFFF) {
        func_800991A4(D_8003EAA4, &box, arg0->unk28);
        func_800991A4(D_8003EAA8, &box, arg0->unk28);
    }
}

/* AC1 fdat004 func_801C6734 */
void func_800993D0(Obj801C6734 *arg0) {
    Sub801C5FDC *task;

    task = func_80078830(0);
    arg0->unk14 = task;
    task->unk0 = func_800992E8;
}

void func_80099408(void) {
}

INCLUDE_RODATA("asm/USA/fdat195/nonmatchings/fdat195", D_80098E40);
