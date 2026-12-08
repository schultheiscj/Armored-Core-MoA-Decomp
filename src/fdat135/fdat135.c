#include "fdat135.h"

void func_80098F60(void) {
}

/* The stage script: a player in state 1 gets flag bit 20; while it is set, the actor's height is held at 30000 or
   below */
void func_80098F68(void) {
    if ((D_8003EAA4->unk8 & 7) == 1) {
        D_8003EAA4->unk250 |= 0x100000;
    }
    if ((D_8003EAA8->unk8 & 7) == 1) {
        D_8003EAA8->unk250 |= 0x100000;
    }
    if ((D_8003EAA4->unk250 >> 20) & 1) {
        if (D_8003EAA4->unk398->y > 30000) {
            D_8003EAA4->unk398->y = 30000;
        }
    }
    if ((D_8003EAA8->unk250 >> 20) & 1) {
        if (D_8003EAA8->unk398->y > 30000) {
            D_8003EAA8->unk398->y = 30000;
        }
    }
}

INCLUDE_RODATA("asm/USA/fdat135/nonmatchings/fdat135", D_80098E40);
