#include "fdat188.h"

/* A trigger's box from its centre and extents, handed to the program with its parameters */
void func_80098238(StTrig *arg0) {
    StBox box;

    box.a.vx = arg0->x + ((s8)arg0->ext[0] << 8);
    box.a.vy = arg0->y + ((s8)arg0->ext[1] << 8);
    box.a.vz = arg0->z + ((s8)arg0->ext[2] << 8);
    box.b.vx = arg0->x + ((s8)arg0->ext[3] << 8);
    box.b.vy = arg0->y + ((s8)arg0->ext[4] << 8);
    box.b.vz = arg0->z + ((s8)arg0->ext[5] << 8);
    func_800536A0(&box.a, &box.b, arg0->unk28, arg0->unk2A, arg0->unk2B, arg0->unk2C, arg0->unk2D, arg0->unk2E);
}

/* AC1 fdat004 func_801C6734 */
void func_80098318(Obj801C6734 *arg0) {
    Sub801C5FDC *task;

    task = func_80077F70(0);
    arg0->unk14 = task;
    task->unk0 = func_80098238;
}

void func_80098350(void) {
}

INCLUDE_RODATA("asm/USA/fdat188/nonmatchings/fdat188", D_80098118);
