#include "fdat170.h"

/* AC1 fdat090 func_801C6180 */
void func_80098F88(Elem801C5F00 *arg0, s32 arg1) {
    s32 count;
    u16 *idx;

    count = arg0->unk26;
    idx = arg0->unk28 + 1;
    do {
        arg0->unk2C->unk10 = arg1;
        if (arg1 == 4) {
            arg0->unk38->unk6 = 0;
        }
        arg0 = &D_801B8DB8[*idx++];
        count--;
    } while (count != 0);
}

/* A lift's handler (its task's unk4): 0x8100 the player calls it (not a lift hits leave alone, only while it is out
   or at rest, only for a player in state 2; a lift that only reports, unk6, does not move), 0x8200 and 0x8201 send
   it out (1) or back (4), 0x8202 brings it back (10) if it has moved. The overlays' func_800A1FD4 without the
   report call: one local for the lift over 0x8100 and 0x8202 gives retail's copy of it */
s32 func_80098FD8(StArea *arg0, s32 arg1, StMsgSrc **arg2, ...) {
    StArea *a;
    StLift *l;
    s32 n;

    switch (arg1) {
    case 0x8100:
        n = arg0->unk38->unkB;
        if (n == 1) {
            return 0;
        }
        if (arg0->unk2C->unk10 < 4) {
            if (((*arg2)->unkC & 7) != 2) {
                return 0;
            }
            if (arg0->unk38->unk6 != 0) {
                return 1;
            }
            l = arg0->unk2C;
            n = l->unk11 < l->unk12;
            arg1 = 1;
            if (n) {
            start:
                a = &D_801B8DB8[*arg0->unk28];
                a->unk30 &= ~0x100;
                func_80098F88(arg0, arg1);
                return 1;
            }
            return 1;
        }
        break;
    case 0x8200:
        arg1 = 1;
        goto start;
    case 0x8201:
        arg1 = 4;
        goto start;
    case 0x8202:
        l = arg0->unk2C;
        if (l->unk11 == 0) {
            return 0;
        }
        func_80098F88(arg0, 0xA);
        break;
    }
    return 0;
}

/* Whether either player's actor touches the area (func_80012BAC: the area's point unk22 and size unk16/unk18
   against the actor's position and size) */
s32 func_80099124(StArea *arg0) {
    if (func_80012BAC((StVec *)&arg0->unk22, arg0->unk16, arg0->unk18, 0, (StVec *)&D_8003EAA4->unk398->x,
                      D_8003EAA4->unk398->unk28, D_8003EAA4->unk398->unk2A) != 0) {
        return 1;
    }
    return func_80012BAC((StVec *)&arg0->unk22, arg0->unk16, arg0->unk18, 0, (StVec *)&D_8003EAA8->unk398->x,
                         D_8003EAA8->unk398->unk28, D_8003EAA8->unk398->unk2A) != 0;
}

INCLUDE_RODATA("asm/USA/fdat170/nonmatchings/fdat170", D_80098E40);

s32 func_800991EC(StArea *arg0, s32 arg1) {
    StLift *t;
    s32 turn;
    s32 k;
    s32 dir;

    t = arg0->unk2C;
    turn = 1;
    if (arg1 >= 4) {
        turn = 0;
        dir = 1;
        if (arg1 == 4) {
            dir = -1;
        }
    } else {
        k = arg1;
    }
    switch (t->unk10) {
    case 2:
    case 10:
        k += 2;
        dir = -dir;
    case 1:
    case 4:
        if (turn != 0) {
            k = (k + arg0->unk16) & 3;
            t->unk1E -= t->unk20;
            D_80099978.unk4 = (s16)t->unk1E <= 0 ? (t->unk1E += t->unk12, t->unk1C) : t->unk1A;
            func_80013C18(&D_80099978, &t->unk8, k, dir);
        } else if (dir > 0) {
            u16 v;

            t->unk1E -= t->unk20;
            if ((s16)t->unk1E <= 0) {
                v = t->unk1C;
                t->unk1E += t->unk12;
            } else {
                v = t->unk1A;
            }
            t->unkA = v;
        } else {
            s32 w;

            t->unk1E -= t->unk20;
            if ((s16)t->unk1E <= 0) {
                w = -t->unk1C;
                t->unk1E += t->unk12;
            } else {
                w = -(s16)t->unk1A;
            }
            t->unkA = w;
        }
        func_80077340(arg0);
        if (t->unk10 == 1 || t->unk10 == 4) {
            if (++t->unk11 >= t->unk12) {
                t->unk10 += 2;
            }
        } else {
            if (--t->unk11 == 0) {
                t->unk10 = 0;
                t->unk8 = t->unk22.unk0 - arg0->unk10;
                t->unkA = t->unk22.unk2 - arg0->unk12;
                t->unkC = t->unk22.unk4 - arg0->unk14;
                func_80077340(arg0);
                t->unkC = 0;
                t->unkA = 0;
                t->unk8 = 0;
                if (arg0->unk38->unkA == 0) {
                    D_801B8DB8[*arg0->unk28].unk30 |= 0x100;
                }
                return 2;
            }
            if (t->unk10 == 2 && t->unk11 >= t->unk13 && arg0->unk38->unkA == 0 && func_80099124(t) != 0) {
                func_80098F88(arg0, 1);
            }
        }
        return 1;
    case 3:
        if (arg0->unk38->unkA == 0 && func_80099124(t) == 0) {
            func_80098F88(arg0, 2);
        }
        return 0;
    }
    return 0;
}

/* A lift's step (its task's unk0): a lift that only the player calls (unkB 1) starts once he stands on it; then
   runs it by the area's message (func_800991EC); a step plays the moving sound at it, the stop the stopping sound. */
void func_80099508(StArea *arg0) {
    if (arg0->unk38->unkB == 1 && arg0->unk2C->unk10 != 1 && func_80099124(arg0->unk2C) != 0 &&
        arg0->unk2C->unk11 < arg0->unk2C->unk12) {
        D_801B8DB8[*arg0->unk28].unk30 &= ~0x100;
        func_80098F88(arg0, 1);
    }
    switch (func_800991EC(arg0, arg0->unk38->unk7)) {
    case 1:
        if (arg0->unk38->unk8 != 0) {
            func_80052EE4(arg0->unk38->unk8, (u8 *)((arg0 - D_801B8DB8) + 0x3000), &arg0->unk2C->unk22, 100, 8000,
                          10000, 0);
        }
        break;
    case 2:
        if (arg0->unk38->unk9 != 0) {
            func_800530D4(arg0->unk38->unk9, &arg0->unk2C->unk22, 0x78, 0);
        }
        break;
    }
}

/* Starts an area's lift (task kind 0x1A): its step and handler, at rest, its position, its steps out (unk2 / unk0) and
   the step that asks the player (unk4 / unk0), its extents, and its timer (func_800135DC). Retail's frame has 0x90
   bytes nothing touches. */
void func_80099670(StArea *arg0) {
    u8 unused[0x90];
    StLift *t;
    s32 w;
    s32 d;
    s32 h;

    t = (StLift *)func_800772DC(0x1A);
    arg0->unk2C = t;
    t->unk0 = func_80099508;
    t->unk4 = func_80098FD8;
    t->unk11 = 0;
    t->unk10 = 0;
    t->unk22 = *(StVec *)&arg0->unk10;
    t->unk12 = arg0->unk38->unk2 / arg0->unk38->unk0;
    t->unk13 = arg0->unk38->unk4 / arg0->unk38->unk0;
    w = arg0->unk20 - arg0->unk18;
    h = arg0->unk22 - arg0->unk1A;
    d = arg0->unk24 - arg0->unk1C;
    if (d < w) {
        d = w;
    }
    t->unk16 = d;
    t->unk18 = h;
    func_800135DC(&t->unk1A, t->unk12, arg0->unk38->unk2);
}

/* A zone area's step: while the area is drawn, its box goes to the program with its parameters */
void func_80099778(StArea *arg0) {
    s32 i;
    StZoneParm *p;

    i = arg0 - D_801B8DB8;
    if (D_8019D4F0.unk6598[i >> 5] & (1 << (i & 0x1F))) {
        p = (StZoneParm *)arg0->unk38;
        func_8005394C((SVECTOR *)&arg0->unk18, (SVECTOR *)&arg0->unk20, p->unk0, p->unk2, p->unk3, p->unk4, p->unk5,
                      p->unk6);
    }
}

/* AC1 fdat090 func_801C6D50 */
void func_80099814(Obj801C52C0 *arg0) {
    s32 unused[36];
    Sub801C5550 *task;

    task = func_800772DC(0);
    arg0->unk2C = task;
    task->unk0 = func_80099778;
    arg0->unk2C->unk4 = 0;
}

/* A trigger's box from its centre and extents, handed to the program with its parameters */
void func_80099858(StTrig *arg0) {
    StBox box;

    box.a.vx = arg0->x + ((s8)arg0->ext[0] << 8);
    box.a.vy = arg0->y + ((s8)arg0->ext[1] << 8);
    box.a.vz = arg0->z + ((s8)arg0->ext[2] << 8);
    box.b.vx = arg0->x + ((s8)arg0->ext[3] << 8);
    box.b.vy = arg0->y + ((s8)arg0->ext[4] << 8);
    box.b.vz = arg0->z + ((s8)arg0->ext[5] << 8);
    func_8005394C(&box.a, &box.b, arg0->unk28, arg0->unk2A, arg0->unk2B, arg0->unk2C, arg0->unk2D, arg0->unk2E);
}

/* AC1 fdat090 func_801C7504 */
void func_80099938(Obj801C6730 *arg0) {
    Sub801C6730 *task;

    task = func_80078830(0);
    arg0->unk14 = task;
    task->unk0 = func_80099858;
}

void func_80099970(void) {
}
