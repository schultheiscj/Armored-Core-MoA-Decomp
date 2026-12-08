#include "fdat137.h"

void func_8009F108(void) {
}

/* The stage script: a player in state 1 gets flag bit 20; while it is set, its actor's height is held at 30000 or
   below */
void func_8009F110(void) {
    StMActor *a;

    if ((D_80045198[0].unk8 & 7) == 1) {
        D_80045198[0].unk250 |= 0x100000;
    }
    if ((D_80045198[1].unk8 & 7) == 1) {
        D_80045198[1].unk250 |= 0x100000;
    }
    if ((D_80045198[0].unk250 >> 20) & 1) {
        a = &D_801D8C08[0];
        if (a->unk8.unk2 > 30000) {
            a->unk8.unk2 = 30000;
        }
    }
    if ((D_80045198[1].unk250 >> 20) & 1) {
        a = &D_801D8C08[1];
        if (a->unk8.unk2 > 30000) {
            a->unk8.unk2 = 30000;
        }
    }
}

INCLUDE_RODATA("asm/USA/fdat137/nonmatchings/fdat137", D_8009EFE8);
