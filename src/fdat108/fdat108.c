#include "fdat108.h"

/* Sets the player's trigger bit while its actor is inside box, and keeps boxes 1 and 2 */
void func_80098238(StPlayer *pl, StBox *box, s32 bit) {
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
void func_8009837C(StTrigB *arg0) {
    StBox box;

    box.a.vx = arg0->x + ((s8)arg0->ext[0] << 8);
    box.b.vx = arg0->x + ((s8)arg0->ext[3] << 8);
    box.a.vy = arg0->y + ((s8)arg0->ext[1] << 8);
    box.b.vy = arg0->y + ((s8)arg0->ext[4] << 8);
    box.a.vz = arg0->z + ((s8)arg0->ext[2] << 8);
    box.b.vz = arg0->z + ((s8)arg0->ext[5] << 8);
    if (D_8009810A != 0xFFFF) {
        func_80098238(&D_80045198[0], &box, arg0->unk28);
        func_80098238(&D_80045198[1], &box, arg0->unk28);
    }
}

/* AC1 fdat004 func_801C6734 */
void func_8009846C(Obj801C6734 *arg0) {
    Sub801C5FDC *task;

    task = func_80077F70(0);
    arg0->unk14 = task;
    task->unk0 = func_8009837C;
}

void func_800984A4(void) {
}

void func_800984AC(void) {
}

void func_800984B4(void) {
}

/* The stage script: a player in state 1 gets flag bit 20; while it is set, its actor's height is held at 30000 or
   below, and for player 0 the camera's unk1E at -0x600 or below */
void func_800984BC(void) {
    StMActor *a;

    if ((D_80045198[0].unk8 & 7) == 1) {
        D_80045198[0].unk250 |= 0x100000;
    }
    if ((D_80045198[1].unk8 & 7) == 1) {
        D_80045198[1].unk250 |= 0x100000;
    }
    if ((D_80045198[0].unk250 >> 20) & 1) {
        a = &D_801CEC80[0];
        if (a->unk8.unk2 > 30000) {
            a->unk8.unk2 = 30000;
        }
        if (D_801D0FC0.unk1E > -0x600) {
            D_801D0FC0.unk1E = -0x600;
            D_801D0FC0.unk8 |= 1;
        }
    }
    if ((D_80045198[1].unk250 >> 20) & 1) {
        a = &D_801CEC80[1];
        if (a->unk8.unk2 > 30000) {
            a->unk8.unk2 = 30000;
        }
    }
}

INCLUDE_RODATA("asm/USA/fdat108/nonmatchings/fdat108", D_80098118);
