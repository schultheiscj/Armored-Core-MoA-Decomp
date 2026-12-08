#include "fdat101.h"

/* Sets the player's trigger bit while its actor is inside box, and keeps boxes 1 and 2 */
void func_80097FE0(StPlayer *pl, StBox *box, s32 bit) {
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
void func_80098124(StTrigB *arg0) {
    StBox box;

    box.a.vx = arg0->x + ((s8)arg0->ext[0] << 8);
    box.b.vx = arg0->x + ((s8)arg0->ext[3] << 8);
    box.a.vy = arg0->y + ((s8)arg0->ext[1] << 8);
    box.b.vy = arg0->y + ((s8)arg0->ext[4] << 8);
    box.a.vz = arg0->z + ((s8)arg0->ext[2] << 8);
    box.b.vz = arg0->z + ((s8)arg0->ext[5] << 8);
    if (D_80097EB2 != 0xFFFF) {
        func_80097FE0(&D_80045198[0], &box, arg0->unk28);
        func_80097FE0(&D_80045198[1], &box, arg0->unk28);
    }
}

/* AC1 fdat004 func_801C6734 */
void func_80098214(Obj801C6734 *arg0) {
    Sub801C5FDC *task;

    task = func_80077F9C(0);
    arg0->unk14 = task;
    task->unk0 = func_80098124;
}

void func_8009824C(void) {
}

INCLUDE_RODATA("asm/USA/fdat101/nonmatchings/fdat101", D_80097EC0);
