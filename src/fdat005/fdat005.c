#include "fdat005.h"

/* An actor's knock-back launch (the overlay's copy of the battle program's func_8007D160, AC1 FDAT_202
   func_800775B8): starts motion arg1 (or sets its timer) with step arg5 in mode 0xC0 and launches along arg4 (scaled
   down by 64; a vertical drop of 0-0xC80 counts as a scan, OvWorld.unk43F0 set for the time). When its step meets
   something (func_8007A870) and the fall was nearly stopped, a footing just above it (func_8007AB64) ends it: flag
   0x10 and message 4. Each horizontal part the hit changed by 7 or more, and a fall it slowed, becomes the launch
   vector over its length. */
void func_800A15D8(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, OvVec *arg4, void (*arg5)()) {
    OvVec v;
    OvVec w;
    OvVec u;
    OvVec p;
    s32 r;

    func_8007C104(arg0, 0xC0, arg5);
    if (arg1 != -1) {
        func_80054AC8(&arg0->unk6C, arg1, arg2, arg3);
    } else {
        arg0->unk6C.unkC = arg2;
    }
    if (arg4->unk0 == 0 && arg4->unk4 == 0 && arg4->unk2 >= 0 && arg4->unk2 < 0xC81) {
        D_801E65E8.unk43F0 = 1;
    }
    v.unk0 = arg4->unk0 >> 6;
    v.unk2 = arg4->unk2 >> 6;
    v.unk4 = arg4->unk4 >> 6;
    r = func_800541C0(&v, &w, arg0->unk28 - (arg0->unk28 >> 2), arg0->unk2A - (arg0->unk2A >> 2), arg0->unk6C.unk4);
    v = w;
    if (func_8007A870(arg0, &arg0->unk8, &u, &w) != 0) {
        if ((w.unk2 >= 0 ? w.unk2 : -w.unk2)
            < ((arg4->unk2 >= 0 ? arg4->unk2 : -arg4->unk2) >> 7) + ((arg4->unk2 >= 0 ? arg4->unk2 : -arg4->unk2) >> 8)) {
            p.unk0 = arg0->unk8.unk0;
            p.unk4 = arg0->unk8.unk4;
            p.unk2 = arg0->unk8.unk2 + 0x32;
            if (func_8007AB64(arg0, &p) != 0) {
                arg0->unk36 |= 0x10;
                if (arg0->unk5C != NULL) {
                    arg0->unk5C(arg0, 4);
                }
            }
        }
        if ((v.unk0 - w.unk0 >= 0 ? v.unk0 - w.unk0 : -(v.unk0 - w.unk0)) >= 7) {
            arg4->unk0 = (w.unk0 << 6) / r;
        }
        if ((v.unk4 - w.unk4 >= 0 ? v.unk4 - w.unk4 : -(v.unk4 - w.unk4)) >= 7) {
            arg4->unk4 = (w.unk4 << 6) / r;
        }
        if (v.unk2 < 0 && v.unk2 < w.unk2) {
            arg4->unk2 = (w.unk2 << 6) / r;
        }
    }
    D_801E65E8.unk43F0 = 0;
    func_80054154(&arg0->unk6C, r, &w);
}

/* fdat060 func_800A2718's target pick for the actor's own side (AC1 fdat202 func_80073714): the player scores half
   in motions 0x36-0x38, else four times. */
s32 func_800A18BC(OvActor *arg0, s32 arg1) {
    OvActor *u = D_801E7248;
    OvActor *best = NULL;
    OvActor *v;
    s32 i = 0x10;
    s32 bestDist = 0x2710;
    s32 bestScore = 0x7FFFFFFF;
    s32 side = arg0->unk36 & 7;
    s32 d;
    s32 dx;
    s32 dz;
    s32 n;
    s32 k;
    s32 j;
    s32 score;
    s32 ret;

    arg1 >>= 2;
    do {
        if (u->unk0 != NULL && (u->unk36 & 7) != side && (u != D_801E7248 || !(D_800A0DBC & 0x400))) {
            dx = (u->unk8.unk0 - arg0->unk8.unk0) >> 1;
            dz = (u->unk8.unk4 - arg0->unk8.unk4) >> 1;
            d = func_80028E74(dx * dx + dz * dz);
            if (d < arg1) {
                n = 0;
                k = 1;
                j = 0x10;
                v = D_801E7248;
                do {
                    if (v->unk0 != NULL && (v->unk36 & 7) == side) {
                        n++;
                        if (v != arg0 && v->unk50 == u) {
                            k++;
                        }
                    }
                    v++;
                } while (--j != 0);
                if (n >= 2) {
                    score = (d * k) / n;
                } else {
                    score = d;
                }
                if (u == D_801E7248) {
                    if ((u16)u->unk30 - 0x36 < 3U) {
                        score >>= 1;
                    } else {
                        score <<= 2;
                    }
                }
                if (score < bestScore) {
                    bestScore = score;
                    bestDist = d;
                    best = u;
                }
            }
        }
        u++;
    } while (--i != 0);
    arg0->unk50 = best;
    if (best == NULL) {
        return -1;
    }
    return bestDist << 2;
}

/* An actor's death burst (the overlay's copy of the battle program's func_8007B0D8, AC1 FDAT_202 func_800754D0): at
   the end of its countdown (unk49 0) a burst at its middle (a growth effect if the set has one, sparks, a settle mark
   and a sound) and, when its feet are within reach of the ground level (unk2E), debris there; 1. Before that, every
   other frame a small spark somewhere on its body (with a sound every fourth); it counts down, rising 0x20 a frame
   while it is at least its height under the ceiling (unk2C, or unk2E when that is 0x7FFF), else ending the count; 0. */
s32 func_800A1ACC(OvActor *arg0, OvHitSet *arg1) {
    OvVec v;
    OvVec w;
    s16 top;

    if (arg0->unk49 == 0) {
        v.unk0 = arg0->unk8.unk0;
        v.unk2 = arg0->unk8.unk2 - (arg0->unk6C.unk8 >> 1);
        v.unk4 = arg0->unk8.unk4;
        if (arg1->unkC != 0) {
            func_8008CCA4(0, &v, arg1->unk8, arg1->unkA, arg1->unkC);
        }
        func_8008CBC0(0, &v, arg0->unk6C.unk6 << 1, arg1->unkE, &arg1->unk0.w);
        func_8008D56C(arg0, &v, arg1->unk14[0], arg1->unk14[1], arg1->unk14[2], 0);
        func_80052D88(arg1->unk10, NULL, &v, arg1->unk12, 0x4E20, 0x4650, arg1->unk13);
        if (arg0->unk2E <= arg0->unk8.unk2 && arg0->unk8.unk2 - arg0->unk2A <= arg0->unk2E) {
            v.unk2 = arg0->unk2E;
            func_8008CF80(0, &v, arg0->unk6C.unk6, arg1->unkE, 0x28, arg1->unk0.b.unk11, arg1->unk0.b.unk11 << 2,
                          arg1->unk0.b.unk11 >> 1, arg1->unk0.b.unk11 << 1, 0x40);
        }
        return 1;
    }
    if (!(arg0->unk49 & 1)) {
        w.unk0 = arg0->unk8.unk0 + func_80015138(arg0->unk6C.unk6 << 1) - arg0->unk6C.unk6;
        w.unk4 = arg0->unk8.unk4 + func_80015138(arg0->unk6C.unk6 << 1) - arg0->unk6C.unk6;
        w.unk2 = arg0->unk8.unk2 - func_80015138(arg0->unk6C.unk8);
        func_8008CA14(0, &w, &arg1->unk4);
        func_8008D56C(arg0, &w, arg1->unk1E[0], arg1->unk1E[1], arg1->unk1E[2], 1);
        if (!(arg0->unk49 & 3)) {
            func_80052D88(arg1->unk1A, NULL, &w, arg1->unk1C, 0x3E80, 0x4650, arg1->unk1D);
        }
    }
    if (--arg0->unk49 != 0) {
        top = arg0->unk2C;
        if (top == 0x7FFF) {
            top = arg0->unk2E;
        }
        if (top - arg0->unk8.unk2 >= arg0->unk6C.unk8) {
            arg0->unk8.unk2 += 0x20;
            arg0->unk10.unk2 += 0x20;
        } else {
            arg0->unk49 = 0;
        }
    }
    return 0;
}

INCLUDE_RODATA("asm/USA/fdat005/nonmatchings/fdat005", D_800A0DD0);

/* A walker's step (after AC1 fdat004 func_801C4D30): under its ceiling (unk2E, else unk2C) it climbs 0x100 a frame
   while 1500 or more below it or dying (and for unk6 frames after state 0x81), else sinks 0x80; then moves by state
   2-9 at half speed (0xF00 at most). 1500 is a local set first: reload rematerializes it at the compare. */
void func_800A1DAC(OvActor *arg0) {
    OvVec v;
    s16 h;
    s16 d;
    s32 n;
    s16 k;

    k = 0x5DC;
    func_8007E19C(arg0, 400, 300, 500);
    if (arg0->unk45 == 0x81) {
        if (arg0->unkD4.unk6 != 0) {
            arg0->unkD4.unk6--;
            goto up;
        }
        arg0->unk36 &= ~0x10;
    }
    func_8007BBAC(arg0);
    if (arg0->unk2E != 0x7FFF) {
        h = arg0->unk2E;
    } else {
        h = arg0->unk2C;
    }
    if (h == 0x7FFF) {
        arg0->unkD4.unk2 = 0;
    } else {
        h -= arg0->unk8.unk2;
        func_8007B7B0(arg0, &v);
        if (h < 0x9C4 && (v.unk2 <= 0 || arg0->unkD4.unk2 >= 0x4B1)) {
            goto down;
        }
    up:
        if (h >= k || arg0->unk49 != 0xFF) {
            arg0->unkD4.unk2 += 0x100;
            if (arg0->unkD4.unk2 > 0x2580) {
                arg0->unkD4.unk2 = 0x2580;
            }
        } else {
        down:
            arg0->unkD4.unk2 -= 0x80;
            if (arg0->unkD4.unk2 < -0xA00) {
                arg0->unkD4.unk2 = -0xA00;
            }
        }
    }
    switch (arg0->unk45) {
    case 2:
        func_80014AE8(arg0->unk10.unk2, &v);
    drift:
        v.unk0 >>= 1;
        v.unk4 >>= 1;
        arg0->unkD4.unk0 += v.unk0;
        arg0->unkD4.unk4 += v.unk4;
        n = arg0->unkD4.unk0 * arg0->unkD4.unk0 + arg0->unkD4.unk4 * arg0->unkD4.unk4;
        if (n > 0xE10000) {
            n = func_80028E74(n);
            arg0->unkD4.unk0 = arg0->unkD4.unk0 * 0xF00 / n;
            arg0->unkD4.unk4 = arg0->unkD4.unk4 * 0xF00 / n;
        }
        break;
    case 3:
        func_80014AE8(arg0->unk10.unk2 + 0x800, &v);
        goto drift;
    case 4:
        func_80014AE8(arg0->unk10.unk2 + 0x200, &v);
        goto drift;
    case 8:
        func_80014AE8(arg0->unk10.unk2 + 0x600, &v);
        goto drift;
    case 6:
        func_80014AE8(arg0->unk10.unk2 + 0x400, &v);
        goto drift;
    case 5:
        func_80014AE8(arg0->unk10.unk2 - 0x200, &v);
        goto drift;
    case 9:
        func_80014AE8(arg0->unk10.unk2 + 0xA00, &v);
        goto drift;
    case 7:
        func_80014AE8(arg0->unk10.unk2 - 0x400, &v);
        goto drift;
    default:
        func_80014790(&arg0->unkD4, 0x80, 0xF00, &arg0->unkD4);
        break;
    }
    if (func_80055190(&arg0->unk6C, &arg0->unk8) == 0 && arg0->unk58 != NULL) {
        arg0->unk58(arg0, arg0->unk4A);
    }
}

/* A walker's state callback (unk58; after AC1 fdat004 func_801C4FFC): with a def (unk110) its state is its link's
   distance (1 within 5000, 3 within 250, else 2); states 1-9 launch motion 0-8 (func_800A15D8, step func_800A1DAC),
   0x81 motion 0 without its flag; any other stands it still (the motion's unkE 0x200). Keeps the state in unk45 unless
   flag 0x10 holds one. */
void func_800A20E0(OvActor *arg0, s32 arg1) {
    s32 m;
    s32 dx;
    s32 dz;
    s32 d;

    m = arg1;
    if (arg0->unk36 & 0x10) {
        m = arg0->unk45;
    }
    D_801E65E8.unk43F0 = 0;
    if (arg0->unk110 != NULL) {
        dx = arg0->unk8.unk0 - arg0->unk50->unk8.unk0;
        dz = arg0->unk8.unk4 - arg0->unk50->unk8.unk4;
        d = func_80028E74(dx * dx + dz * dz);
        if (d >= 5001) {
            m = 2;
        } else if (d < 250) {
            m = 3;
        } else {
            m = 1;
        }
    }
    switch (m) {
    case 1:
        func_800A15D8(arg0, 0, 1, 0x200, &arg0->unkD4, func_800A1DAC);
        break;
    case 2:
        func_800A15D8(arg0, 1, 1, 0x200, &arg0->unkD4, func_800A1DAC);
        break;
    case 3:
        func_800A15D8(arg0, 2, 1, 0x200, &arg0->unkD4, func_800A1DAC);
        break;
    case 6:
        func_800A15D8(arg0, 5, 1, 0x200, &arg0->unkD4, func_800A1DAC);
        break;
    case 7:
        func_800A15D8(arg0, 6, 1, 0x200, &arg0->unkD4, func_800A1DAC);
        break;
    case 5:
        func_800A15D8(arg0, 4, 1, 0x200, &arg0->unkD4, func_800A1DAC);
        break;
    case 9:
        func_800A15D8(arg0, 8, 1, 0x200, &arg0->unkD4, func_800A1DAC);
        break;
    case 4:
        func_800A15D8(arg0, 3, 1, 0x200, &arg0->unkD4, func_800A1DAC);
        break;
    case 8:
        func_800A15D8(arg0, 7, 1, 0x200, &arg0->unkD4, func_800A1DAC);
        break;
    case 0x81:
        func_800A15D8(arg0, 0, 0, 0x200, &arg0->unkD4, func_800A1DAC);
        break;
    case 0:
    default:
        func_8007C134(arg0, 0, 1, D_8007BBFC);
        arg0->unk6C.unkE = 0x200;
        break;
    }
    if (!(arg0->unk36 & 0x10)) {
        arg0->unk45 = m;
    }
}

/* fdat000's hover aim func_800A18F4 with muzzle 1/1, range 10000, box 0..0x140 x -0x200..0x200. */
s32 func_800A2314(OvActor *arg0) {
    OvHit hit;
    OvVec a;
    s16 y;
    s16 x;

    if (func_8007A1BC(arg0, &a, 1, 1, 1, 1) != 0
        && func_80079828(arg0->unk50, &a, arg0->unk10.unk2, 0, 0, arg0->unk36, 10000, 0, 0x140, -0x200, 0x200,
                         &hit) != 0
        && (hit.unk10.unk6 & 2)) {
        y = arg0->unk6C.unk14;
        x = arg0->unk6C.unk12;
        arg0->unk6C.unk12 = func_800136E0(arg0->unk6C.unk12, hit.unk18.unk0, 0x20);
        arg0->unk6C.unk14 = func_800136E0(arg0->unk6C.unk14, -hit.unk18.unk2, 0x20);
        arg0->unk6C.unk16 = 0;
        if ((y - arg0->unk6C.unk14 >= 0 ? y - arg0->unk6C.unk14 : arg0->unk6C.unk14 - y) < 0x20
            && (x - arg0->unk6C.unk12 >= 0 ? x - arg0->unk6C.unk12 : arg0->unk6C.unk12 - x) < 0x20) {
            return 1;
        }
        return 0;
    }
    arg0->unk6C.unk12 = func_800136E0(arg0->unk6C.unk12, 0, 0x20);
    arg0->unk6C.unk14 = func_800136E0(arg0->unk6C.unk14, 0, 0x20);
    return 0;
}

/* An actor's line of fire: a muzzle point (func_8007A1BC, 1/1) and a cast at its link (func_80079828, range 4000) that hits. */
s32 func_800A24B0(OvActor *arg0) {
    OvHit hit;
    OvVec a;

    if (func_8007A1BC(arg0, &a, 1, 1, 1, 1) != 0
        && func_80079828(arg0->unk50, &a, arg0->unk10.unk2, 0, 0, arg0->unk36, 4000, 0x80, 0x400, -0x300, 0x300,
                         &hit) != 0
        && (hit.unk10.unk6 & 2)) {
        return 1;
    }
    return 0;
}

/* The walker's attack step: its looping sound (0x83), part 4 spinning (0x1F1 a frame), the hit check (D_800ABF2C);
   with a target (unk110) it turns toward the link and fires a snipe (D_800ABF70) when its countdown (unk114) ends,
   without one it fires bursts of 20 (D_800ABF50, muzzle flash, pause 2) while the motion allows; func_800A24B0 aims
   at the next target (countdown 50, cooldown 20 in unk47). */
void func_800A256C(OvActor *arg0) {
    OvVec r;
    s32 s;
    OvPart *p;
    OvActor *l;
    s32 x;
    s32 y;
    s32 z;
    s32 lx;
    s32 ly;
    s32 lz;

    s = func_800A2314(arg0);
    func_8007E238(arg0);
    func_80052B24(0x83, D_801EA9D0 + 0x1000, &arg0->unk8, &arg0->unkD4, 100, 8000, 0x2134, 0, 0x32);
    if (arg0->unk68 != NULL) {
        p = &arg0->unk68->unk20[4];
        p->unk8 += 0x1F1;
        p->unk26 |= 1;
    }
    arg0->unk150 = 0;
    arg0->unk164 = 0;
    if (arg0->unk49 != 0xFF) {
        if (func_800A1ACC(arg0, &D_800ABF2C) != 0) {
            func_8007EE04(arg0);
        }
        return;
    }
    if (*(s32 *)&arg0->unk110 != 0) {
        l = arg0->unk50;
        x = arg0->unk8.unk0;
        y = arg0->unk8.unk2;
        lx = l->unk8.unk0;
        ly = l->unk8.unk2;
        z = arg0->unk8.unk4;
        lz = l->unk8.unk4;
        func_80014E9C(lx - x, ly - y, lz - z, &r);
        r.unk2 &= 0xFFF;
        if (r.unk2 >= 0x800) {
            r.unk2 -= 0x1000;
        }
        arg0->unk10.unk2 = r.unk2;
    } else {
        arg0->unk10.unk0 = 0;
    }
    if (*(s32 *)&arg0->unk110 == 0) {
        if (arg0->unk6C.unk18 == 0 && s != 0) {
            arg0->unk6C.unk18 = 0;
            if (arg0->unk48 == 0) {
                if (arg0->unk47 == 0) {
                    arg0->unk47 = 20;
                } else {
                    func_8007D774(arg0, 0x17, ((OvBotDef *)arg0->unk0)->unk1C, ((OvBotDef *)arg0->unk0)->unk20,
                                  D_800ABF50, 1, 0, 1);
                    arg0->unk150 = 0xF;
                    arg0->unk152 = 0xB4;
                    arg0->unk153 = 0xA0;
                    arg0->unk154 = 0x8C;
                    arg0->unk164 = 2;
                    if (--arg0->unk47 == 0) {
                        arg0->unk48 = 2;
                    }
                }
            } else {
                arg0->unk48--;
            }
        }
    } else if (*(s32 *)&arg0->unk114 == 0) {
        func_8007D774(arg0, 0x17, ((OvBotDef *)arg0->unk0)->unk1E, ((OvBotDef *)arg0->unk0)->unk21, D_800ABF70, 1, 0,
                      1);
        *(s32 *)&arg0->unk110 = 0;
    } else {
        (*(s32 *)&arg0->unk114)--;
    }
    if (*(s32 *)&arg0->unk110 == 0 && func_800A24B0(arg0) != 0) {
        if (arg0->unk47 == 0) {
            *(s32 *)&arg0->unk110 = 1;
            *(s32 *)&arg0->unk114 = 50;
            arg0->unk47 = 20;
        } else {
            arg0->unk47--;
        }
    }
}

/* Steers the actor (func_8007B598) to a random point up to 4000 to each side and up to 2000 up. */
void func_800A2838(OvActor *arg0, s32 arg1) {
    OvVec vec;

    vec.unk0 = func_80015138(8000) - 4000;
    vec.unk4 = func_80015138(8000) - 4000;
    vec.unk2 = -func_80015138(2000);
    func_8007B598(arg0, arg1, &vec);
}

/* Steers the actor (func_8007B60C) to a random point up to 4000 to each side and up to 1000 up. */
void func_800A28A4(OvActor *arg0, s32 arg1) {
    OvVec vec;

    vec.unk0 = func_80015168(8000) - 4000;
    vec.unk4 = func_80015168(8000) - 4000;
    vec.unk2 = -func_800150F4(1000);
    func_8007B60C(arg0, arg1, &vec);
}

/* As func_800A28A4, steering by func_8007B648. */
void func_800A2910(OvActor *arg0, s32 arg1) {
    OvVec vec;

    vec.unk0 = func_80015168(8000) - 4000;
    vec.unk4 = func_80015168(8000) - 4000;
    vec.unk2 = -func_800150F4(1000);
    func_8007B648(arg0, arg1, &vec);
}

/* A walker's message handler (unk5C; after AC1 fdat004 func_801C5534). 4: stops (unk49 0 unless dead) and drops flag
   0x10; 1, 2: a roll of 0-15 (never above 16: nothing); 5 and 0x8100: nothing; any other (and 4): the motion's unk18
   0, beyond 20000 of its link it walks in (func_800A2838, 2); else half the time it moves: beyond 4000 in (2), within
   1000 away (3), else a move by its state from that state's weighted table (func_800151B4). */
s32 func_800A297C(OvActor *arg0, s32 arg1, ...) {
    s32 d;
    s32 k;

    d = func_800A18BC(arg0, 0x7FFFFFFF);
    switch (arg1) {
    case 0x8100:
        return 0;
    case 4:
        if (arg0->unk49 != 0xFF) {
            arg0->unk49 = 0;
        }
        arg0->unk36 &= ~0x10;
        break;
    case 1:
    case 2:
        k = func_8002C0F4() & 0xF;
        goto pick;
    case 5:
        return 0;
    }
    arg0->unk6C.unk18 = 0;
    if (d >= 20000) {
        func_800A2838(arg0, 2);
        return 0;
    }
    k = func_8002C0F4() & 0x20;
pick:
    if (k <= 0x10) {
        return 0;
    }
    if (d > 4000) {
        func_800A2838(arg0, 2);
        return 0;
    }
    if (d < 1000) {
        func_800A2838(arg0, 3);
        return 0;
    }
    switch (arg0->unk4A) {
    case 0:
    case 1:
        func_800A2838(arg0, D_800ABF98[func_800151B4(6, D_800ABF90, 1)]);
        break;
    case 2:
        func_800A2838(arg0, D_800ABFA4[func_800151B4(4, D_800ABFA0, 1)]);
        break;
    case 3:
        func_800A2838(arg0, D_800ABFAC[func_800151B4(4, D_800ABFA8, 1)]);
        break;
    case 4:
        func_800A2838(arg0, D_800ABFB4[func_800151B4(4, D_800ABFB0, 1)]);
        break;
    case 5:
        func_800A2838(arg0, D_800ABFBC[func_800151B4(4, D_800ABFB8, 1)]);
        break;
    case 6:
        func_800A2838(arg0, D_800ABFC4[func_800151B4(3, D_800ABFC0, 1)]);
        break;
    case 7:
        func_800A2838(arg0, D_800ABFCC[func_800151B4(3, D_800ABFC8, 1)]);
        break;
    case 8:
        func_800A2838(arg0, D_800ABFD4[func_800151B4(4, D_800ABFD0, 1)]);
        break;
    case 9:
        func_800A2838(arg0, D_800ABFDC[func_800151B4(4, D_800ABFD8, 1)]);
        break;
    }
    return 0;
}

/* A walker's hit callback (unk64; AC1 fdat004 func_801C58AC): hovering (mode 0xC0) a hit knocks it back (func_8007B38C,
   scaled by 64) in mode 0x81 with the launch, and either plays the hit (func_8007B024, unkD4.unk6 -1) or sets
   unkD4.unk6 from the damage; otherwise unless unk168 is set it plays the hit and drops to mode 0. */
void func_800A2BEC(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg0->unk46 == 0xC0) {
        arg0->unk45 = 0x81;
        arg0->unk36 |= 0x10;
        func_8007B38C(arg0, arg1, arg2, arg3, 0xF33, &arg0->unkD4);
        arg0->unkD4.unk0 <<= 6;
        arg0->unkD4.unk2 <<= 6;
        arg0->unkD4.unk4 <<= 6;
        func_800A15D8(arg0, 0, 0, 0x200, &arg0->unkD4, func_800A1DAC);
        if (arg0->unk168 == 0) {
            func_8007B024(arg0, arg1, arg4, 0x64, -1);
            arg0->unkD4.unk6 = -1;
        } else {
            arg0->unkD4.unk6 = func_8007B354(arg0, arg4);
        }
        return;
    }
    if (arg0->unk168 == 0) {
        func_8007B024(arg0, arg1, arg4, 0x32, 0x100);
        arg0->unk45 = 0;
        arg0->unk36 |= 0x10;
    }
}

/* Starts a walker (AC1 fdat004 func_801C59E8): its state, message, attack and hit callbacks, 20 shots, pause 2, no def,
   its strength x4; tells the message callback 0 and the state callback its state. */
void func_800A2D20(OvActor *arg0) {
    arg0->unk58 = func_800A20E0;
    arg0->unk5C = func_800A297C;
    arg0->unk60 = func_800A256C;
    arg0->unk64 = func_800A2BEC;
    arg0->unk36 = 2;
    arg0->unk47 = 0x14;
    arg0->unk48 = 2;
    arg0->unk110 = NULL;
    arg0->unk16C *= 4;
    if (arg0->unk5C != NULL) {
        arg0->unk5C(arg0, 0);
    }
    if (arg0->unk58 != NULL) {
        arg0->unk58(arg0, arg0->unk4A);
    }
}

/* func_800A18BC's pick where the player in motions 0x3B/0x3C is never picked and else scores a quarter. */
s32 func_800A2DC0(OvActor *arg0, s32 arg1) {
    OvActor *u = D_801E7248;
    OvActor *best = NULL;
    OvActor *v;
    s32 i = 0x10;
    s32 bestDist = 0x2710;
    s32 bestScore = 0x7FFFFFFF;
    s32 side = arg0->unk36 & 7;
    s32 d;
    s32 dx;
    s32 dz;
    s32 n;
    s32 k;
    s32 j;
    s32 score;
    s32 ret;

    arg1 >>= 2;
    do {
        if (u->unk0 != NULL && (u->unk36 & 7) != side && (u != D_801E7248 || !(D_800A0DBC & 0x400))) {
            dx = (u->unk8.unk0 - arg0->unk8.unk0) >> 1;
            dz = (u->unk8.unk4 - arg0->unk8.unk4) >> 1;
            d = func_80028E74(dx * dx + dz * dz);
            if (d < arg1) {
                n = 0;
                k = 1;
                j = 0x10;
                v = D_801E7248;
                do {
                    if (v->unk0 != NULL && (v->unk36 & 7) == side) {
                        n++;
                        if (v != arg0 && v->unk50 == u) {
                            k++;
                        }
                    }
                    v++;
                } while (--j != 0);
                if (n >= 2) {
                    score = (d * k) / n;
                } else {
                    score = d;
                }
                if (u == D_801E7248) {
                    if ((u16)u->unk30 - 0x3B < 2U) {
                        score = 0x7FFFFFFF;
                    } else {
                        score >>= 2;
                    }
                }
                if (score < bestScore) {
                    bestScore = score;
                    bestDist = d;
                    best = u;
                }
            }
        }
        u++;
    } while (--i != 0);
    arg0->unk50 = best;
    if (best == NULL) {
        return -1;
    }
    return bestDist << 2;
}

/* fdat045's body-turning aim func_800A3168 with muzzle 1/0, range 20000, box -0x200..0x100 x -0x7FF..0x7FF, steps of 0x10. */
s32 func_800A2FD4(OvActor *arg0) {
    OvHit hit;
    OvVec a;
    s16 y;
    s16 x;

    if (func_8007A1BC(arg0, &a, 1, 0, 1, 1) != 0
        && func_80079828(arg0->unk50, &a, arg0->unk10.unk2, 0, 0, arg0->unk36, 20000, -0x200, 0x100, -0x7FF, 0x7FF,
                         &hit) != 0
        && (hit.unk10.unk6 & 2)) {
        y = arg0->unk10.unk2;
        x = arg0->unk6C.unk12;
        arg0->unk6C.unk12 = func_800136E0(arg0->unk6C.unk12, hit.unk18.unk0, 0x10);
        arg0->unk10.unk2 = func_800136E0(arg0->unk10.unk2, arg0->unk10.unk2 + hit.unk18.unk2, 0x10);
        arg0->unk6C.unk16 = 0;
        if (arg0->unk10.unk2 < 0) {
            arg0->unk10.unk2 += 0x1000;
        }
        if (y < 0) {
            y += 0x1000;
        }
        if ((y - arg0->unk10.unk2 >= 0 ? y - arg0->unk10.unk2 : arg0->unk10.unk2 - y) < 0x10
            && (x - arg0->unk6C.unk12 >= 0 ? x - arg0->unk6C.unk12 : arg0->unk6C.unk12 - x) < 0x10) {
            return 1;
        }
        return 0;
    }
    arg0->unk6C.unk12 = func_800136E0(arg0->unk6C.unk12, 0, 0x10);
    arg0->unk6C.unk14 = func_800136E0(arg0->unk6C.unk14, 0, 0x10);
    return 0;
}

/* The gun turret's step (fdat075 func_800A1814's shape): every tenth frame it looks for a target (func_8007DEA4, or
   the link in areas 0x3B/0x3C); when its death burst starts its spawn record is released (func_8007ECEC) and the
   record's actor takes its place and facing; else, with the motion still, a target and the aim (func_800A2FD4),
   it fires D_800AC004 (range 20000) with the muzzle flash every 60 frames. */
void func_800A3198(OvActor *arg0) {
    OvArea *a;
    OvActor *b;
    s16 h;
    u16 k;

    if (++((OvSeek *)&arg0->unk114)->unk4 == 10) {
        ((OvSeek *)&arg0->unk114)->unk4 = 0;
        ((OvSeek *)&arg0->unk114)->unk0 = func_8007DEA4(arg0);
        if (((OvSeek *)&arg0->unk114)->unk0 == 0) {
            a = D_801CFAB0;
            if (*(OvArea **)((u8 *)a + 0x10010) == &a[0x3B] || *(OvArea **)((u8 *)a + 0x10010) == &a[0x3C]) {
                ((OvSeek *)&arg0->unk114)->unk0 = 1;
            }
        }
    }
    arg0->unk150 = 0;
    arg0->unk164 = 0;
    if (arg0->unk49 != 0xFF) {
        if (arg0->unk49 == 0 && (k = *(u16 *)&arg0->unk106) != 0xFF) {
            func_8007ECEC(&D_801E65E8.unk160[k]);
            b = &D_801E65E8.unkC60[D_801E65E8.unk160[k].unk1];
            b->unk8.unk0 = arg0->unk8.unk0;
            b->unk8.unk2 = arg0->unk8.unk2;
            b->unk8.unk4 = arg0->unk8.unk4;
            b->unk10.unk0 = arg0->unk10.unk0;
            b->unk10.unk2 = arg0->unk10.unk2;
            b->unk10.unk4 = arg0->unk10.unk4;
            b->unk10.unk2 = arg0->unk10.unk2 - arg0->unk6C.unk14;
        }
        if (func_8007B0D8(arg0, &D_800ABFE0) != 0) {
            func_8007EE04(arg0);
        }
        return;
    }
    if (arg0->unk6C.unk18 == 0) {
        if (func_800A2FD4(arg0) != 0 && ((OvSeek *)&arg0->unk114)->unk0 != 0) {
            arg0->unk6C.unk18 = 0;
            if (arg0->unk48 == 0) {
                D_800AC004.unk6 = 20000;
                h = arg0->unk6C.unk14;
                arg0->unk6C.unk14 = 0;
                func_8007D774(arg0, 0x17, ((OvBotDef *)arg0->unk0)->unk1C, ((OvBotDef *)arg0->unk0)->unk20, &D_800AC004,
                              1, 0, 1);
                arg0->unk150 = 0xF;
                arg0->unk152 = 0xB4;
                arg0->unk153 = 0xA0;
                arg0->unk154 = 0x8C;
                arg0->unk6C.unk14 = h;
                arg0->unk164 = 1;
                arg0->unk48 = 60;
            }
        }
        if (arg0->unk48 != 0) {
            arg0->unk48--;
        }
    }
}

/* A message handler: clears the motion's unk18 (-1) unless func_800A2DC0 finds something within 20000. */
s32 func_800A33E0(OvActor *arg0, s32 arg1, ...) {
    arg0->unk6C.unk18 = -1;
    if (func_800A2DC0(arg0, 20000) != -1) {
        arg0->unk6C.unk18 = 0;
    }
    return 0;
}

/* A hit callback: an actor at full strength takes the hit (func_8007B024, 0x3C) and goes back to mode 0. */
void func_800A3430(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg0->unk168 == 0) {
        func_8007B024(arg0, arg1, arg4, 0x3C, 0x100);
        arg0->unk45 = 0;
        arg0->unk36 |= 0x10;
    }
}

/* Starts a seeker: flag 2, its message, attack and hit callbacks, no state callback, no target; tells the message
   callback 0 and resets its motion. */
void func_800A3480(OvActor *arg0) {
    arg0->unk36 = 2;
    arg0->unk5C = func_800A33E0;
    arg0->unk60 = func_800A3198;
    arg0->unk58 = NULL;
    arg0->unk64 = func_800A3430;
    ((OvSeek *)&arg0->unk114)->unk0 = 0;
    ((OvSeek *)&arg0->unk114)->unk4 = 0;
    if (arg0->unk5C != NULL) {
        arg0->unk5C(arg0, 0);
    }
    func_80054AC8(&arg0->unk6C, 0, 0, 0);
}

/* func_800A18BC's pick where the player in motions 0x3B/0x3C is never picked and else scores a quarter. */
s32 func_800A34FC(OvActor *arg0, s32 arg1) {
    OvActor *u = D_801E7248;
    OvActor *best = NULL;
    OvActor *v;
    s32 i = 0x10;
    s32 bestDist = 0x2710;
    s32 bestScore = 0x7FFFFFFF;
    s32 side = arg0->unk36 & 7;
    s32 d;
    s32 dx;
    s32 dz;
    s32 n;
    s32 k;
    s32 j;
    s32 score;
    s32 ret;

    arg1 >>= 2;
    do {
        if (u->unk0 != NULL && (u->unk36 & 7) != side && (u != D_801E7248 || !(D_800A0DBC & 0x400))) {
            dx = (u->unk8.unk0 - arg0->unk8.unk0) >> 1;
            dz = (u->unk8.unk4 - arg0->unk8.unk4) >> 1;
            d = func_80028E74(dx * dx + dz * dz);
            if (d < arg1) {
                n = 0;
                k = 1;
                j = 0x10;
                v = D_801E7248;
                do {
                    if (v->unk0 != NULL && (v->unk36 & 7) == side) {
                        n++;
                        if (v != arg0 && v->unk50 == u) {
                            k++;
                        }
                    }
                    v++;
                } while (--j != 0);
                if (n >= 2) {
                    score = (d * k) / n;
                } else {
                    score = d;
                }
                if (u == D_801E7248) {
                    if ((u16)u->unk30 - 0x3B < 2U) {
                        score = 0x7FFFFFFF;
                    } else {
                        score >>= 2;
                    }
                }
                if (score < bestScore) {
                    bestScore = score;
                    bestDist = d;
                    best = u;
                }
            }
        }
        u++;
    } while (--i != 0);
    arg0->unk50 = best;
    if (best == NULL) {
        return -1;
    }
    return bestDist << 2;
}

/* fdat005's seeker attack step (fdat075 func_800A1AFC with six shot pairs): when its life is out, at the end the spawn
   record unk106 (unless 0xFF) is restarted (func_8007ECEC) with its actor in this one's place and facing (less the
   motion's turn), and it bursts. */
void func_800A3710(OvActor *arg0) {
    s32 t;
    s32 i;

    arg0->unk150 = 0;
    arg0->unk164 = 0;
    if (arg0->unk49 != 0xFF) {
        if (arg0->unk49 == 0 && (i = *(u16 *)&arg0->unk106) != 0xFF) {
            OvActor *a;

            func_8007ECEC(&D_801E65E8.unk160[i]);
            a = &D_801E65E8.unkC60[D_801E65E8.unk160[i].unk1];
            a->unk8.unk0 = arg0->unk8.unk0;
            a->unk8.unk2 = arg0->unk8.unk2;
            a->unk8.unk4 = arg0->unk8.unk4;
            a->unk10.unk0 = arg0->unk10.unk0;
            a->unk10.unk2 = arg0->unk10.unk2;
            a->unk10.unk4 = arg0->unk10.unk4;
            a->unk10.unk2 = arg0->unk10.unk2 - arg0->unk6C.unk14;
        }
        if (func_8007B0D8(arg0, &D_800AC024) != 0) {
            func_8007EE04(arg0);
        }
        return;
    }
    t = *(s32 *)&arg0->unk110;
    if (t != 0) {
        t--;
    } else {
        if (*(u32 *)&arg0->unk114 == -1) {
            return;
        }
        func_8007D774(arg0, 0x17, ((OvBotDef *)arg0->unk0)->unk1C, ((OvBotDef *)arg0->unk0)->unk20, D_800AC048, 1,
                      *(u32 *)&arg0->unk114 * 2, *(u32 *)&arg0->unk114 * 2 + 1, 0, 0, arg0->unk50);
        if (++*(u32 *)&arg0->unk114 >= 6) {
            *(s32 *)&arg0->unk110 = 200;
            *(u32 *)&arg0->unk114 = -1;
            return;
        }
        t = 7;
    }
    *(s32 *)&arg0->unk110 = t;
}

/* A seeker's message handler: without a target, it takes one when func_800A34FC finds an actor within 25000. */
s32 func_800A38DC(OvActor *arg0, s32 arg1, ...) {
    s32 t;

    t = ((OvSeek *)&arg0->unk114)->unk0;
    if (t != -1) {
        return 0;
    }
    if (func_800A34FC(arg0, 25000) == t) {
        return 0;
    }
    ((OvSeek *)&arg0->unk114)->unk0 = 0;
    return 0;
}

/* A hit callback: an actor at full strength takes the hit (func_8007B024, 0x3C) and goes back to mode 0. */
void func_800A3938(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg0->unk168 == 0) {
        func_8007B024(arg0, arg1, arg4, 0x3C, 0x100);
        arg0->unk45 = 0;
        arg0->unk36 |= 0x10;
    }
}

/* Starts the second seeker kind: flag 2, its message, attack and hit callbacks, no state callback, range 200 (the word
   at 0x110), no target (-1); tells the message callback 0 and resets its motion. */
void func_800A3988(OvActor *arg0) {
    arg0->unk36 = 2;
    arg0->unk5C = func_800A38DC;
    arg0->unk60 = func_800A3710;
    arg0->unk64 = func_800A3938;
    *(s32 *)&arg0->unk110 = 200;
    arg0->unk58 = NULL;
    ((OvSeek *)&arg0->unk114)->unk0 = -1;
    if (arg0->unk5C != NULL) {
        arg0->unk5C(arg0, 0);
    }
    func_80054AC8(&arg0->unk6C, 0, 0, 0);
}

/* The turret's smoke as the burning mine's (func_800A5400, AC1 fdat004 func_801C6770): every 8th frame while visible and
   within 12000 of the player, smoke and a flash at its position; the word at 0x110 counts the frames. */
void func_800A3A0C(OvActor *arg0) {
    OvFx *e;
    s32 dx;
    s32 dy;
    s32 dz;

    if (!(*(s32 *)&arg0->unk110 & 7) &&
        (D_801B3D38.unk6A48[(s16)arg0->unk10.unk6 >> 5] & (1 << (arg0->unk10.unk6 & 0x1F)))) {
        dx = D_801E65E8.unkC60[0].unk8.unk0 - arg0->unk8.unk0;
        dy = D_801E65E8.unkC60[0].unk8.unk2 - arg0->unk8.unk2;
        dz = D_801E65E8.unkC60[0].unk8.unk4 - arg0->unk8.unk4;
        if (func_80028E74(dx * dx + dy * dy + dz * dz) < 12000) {
            func_8008D0C4(0, &arg0->unk8, 0x29, 0x50, (func_8002C0F4() & 3) + 6, D_800AC068, D_800A0DC6, D_800AC070,
                          D_800AC074)->unk16 = 0x50;
            e = func_8008CA14(0, &arg0->unk8, &D_800AC078);
            e->unk10 = 5;
            e->unkC0 = 400;
            e->unkBE = 400;
            e->unkC2 = 100;
        }
    }
    (*(s32 *)&arg0->unk110)++;
}

/* Starts a turret: flags 2 and 0x10, no def, its attack step func_800A3A0C. */
void func_800A3B80(OvActor *arg0) {
    arg0->unk36 = 2;
    arg0->unk38 = 0x10;
    arg0->unk110 = NULL;
    arg0->unk60 = func_800A3A0C;
}

/* The turret's smoke as the burning mine's (func_800A5400, AC1 fdat004 func_801C6770): every 8th frame while visible and
   within 12000 of the player, smoke and a flash at its position; the word at 0x110 counts the frames. */
void func_800A3BA4(OvActor *arg0) {
    OvFx *e;
    s32 dx;
    s32 dy;
    s32 dz;

    if (!(*(s32 *)&arg0->unk110 & 7) &&
        (D_801B3D38.unk6A48[(s16)arg0->unk10.unk6 >> 5] & (1 << (arg0->unk10.unk6 & 0x1F)))) {
        dx = D_801E65E8.unkC60[0].unk8.unk0 - arg0->unk8.unk0;
        dy = D_801E65E8.unkC60[0].unk8.unk2 - arg0->unk8.unk2;
        dz = D_801E65E8.unkC60[0].unk8.unk4 - arg0->unk8.unk4;
        if (func_80028E74(dx * dx + dy * dy + dz * dz) < 12000) {
            func_8008D0C4(0, &arg0->unk8, 0x29, 0x50, (func_8002C0F4() & 3) + 6, D_800AC07C, D_800A0DC6, D_800AC084,
                          D_800AC088)->unk16 = 0x50;
            e = func_8008CA14(0, &arg0->unk8, &D_800AC08C);
            e->unk10 = 5;
            e->unkC0 = 400;
            e->unkBE = 400;
            e->unkC2 = 100;
        }
    }
    (*(s32 *)&arg0->unk110)++;
}

/* Starts the second turret kind: as func_800A3B80, its attack step func_800A3BA4. */
void func_800A3D18(OvActor *arg0) {
    arg0->unk36 = 2;
    arg0->unk38 = 0x10;
    arg0->unk110 = NULL;
    arg0->unk60 = func_800A3BA4;
}

void func_800A3D3C(OvActor *arg0) {
    arg0->unk36 = 1;
    arg0->unk32 = 1;
}

/* AC1 fdat002 func_801C5EA8 */
void func_800A3D4C(OvArea *arg0, s32 arg1) {
    s32 count;
    u16 *idx;

    count = arg0->unk26;
    idx = arg0->unk28 + 1;
    do {
        arg0->unk2C->unk10 = arg1;
        if (arg1 == 4) {
            arg0->unk38->unk6 = 0;
        }
        arg0 = &D_801CFAB0[*idx++];
        count--;
    } while (count != 0);
}

s32 func_800A3D9C(OvArea *arg0, s32 arg1, OvMsgSrc **arg2, ...) {
    OvArea *a;
    OvLift *l;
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
                func_80058B1C(0, 0, arg0->unk38->unk6);
                return 1;
            }
            l = arg0->unk2C;
            n = l->unk11 < l->unk12;
            arg1 = 1;
            if (n) {
            start:
                a = &D_801CFAB0[*arg0->unk28];
                a->unk30 &= ~0x100;
                func_800A3D4C(arg0, arg1);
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
        func_800A3D4C(arg0, 0xA);
        break;
    }
    return 0;
}

/* 1 when the player (the first actor) stands on the lift (func_80012BAC). */
s32 func_800A3EF8(OvLift *arg0) {
    return func_80012BAC(&arg0->unk22, arg0->unk16, arg0->unk18, 0, &D_801E7248[0].unk8, D_801E7248[0].unk28,
                         D_801E7248[0].unk2A);
}

s32 func_800A3F44(OvArea *arg0, s32 arg1) {
    OvLift *t;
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
            D_800AC090.unk4 = (s16)t->unk1E <= 0 ? (t->unk1E += t->unk12, t->unk1C) : t->unk1A;
            func_80013C18(&D_800AC090, &t->unk8, k, dir);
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
        func_80077D8C(arg0);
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
                func_80077D8C(arg0);
                t->unkC = 0;
                t->unkA = 0;
                t->unk8 = 0;
                if (arg0->unk38->unkA == 0) {
                    D_801CFAB0[*arg0->unk28].unk30 |= 0x100;
                }
                return 2;
            }
            if (t->unk10 == 2 && t->unk11 >= t->unk13 && arg0->unk38->unkA == 0 && func_800A3EF8(t) != 0) {
                func_800A3D4C(arg0, 1);
            }
        }
        return 1;
    case 3:
        if (arg0->unk38->unkA == 0 && func_800A3EF8(t) == 0) {
            func_800A3D4C(arg0, 2);
        }
        return 0;
    }
    return 0;
}

/* A lift's step (its task's unk0): a lift that only the player calls (unkB 1) starts once he stands on it; then
   runs it by the area's message (func_800A3F44); a step plays the moving sound at it, the stop the stopping sound. */
void func_800A4260(OvArea *arg0) {
    if (arg0->unk38->unkB == 1 && arg0->unk2C->unk10 != 1 && func_800A3EF8(arg0->unk2C) != 0 &&
        arg0->unk2C->unk11 < arg0->unk2C->unk12) {
        D_801CFAB0[*arg0->unk28].unk30 &= ~0x100;
        func_800A3D4C(arg0, 1);
    }
    switch (func_800A3F44(arg0, arg0->unk38->unk7)) {
    case 1:
        if (arg0->unk38->unk8 != 0) {
            func_80052D88(arg0->unk38->unk8, (u8 *)((arg0 - D_801CFAB0) + 0x3000), &arg0->unk2C->unk22, 100, 8000,
                          10000, 0);
        }
        break;
    case 2:
        if (arg0->unk38->unk9 != 0) {
            func_80052F78(arg0->unk38->unk9, &arg0->unk2C->unk22, 0x78, 0);
        }
        break;
    }
}

/* Starts an area's lift (task kind 0x1A): its step and handler, at rest, its position, its steps out (unk2 / unk0) and
   the step that asks the player (unk4 / unk0), its extents, and its timer (func_800135DC). Retail's frame has 0x90
   bytes nothing touches. */
void func_800A43C8(OvArea *arg0) {
    u8 unused[0x90];
    OvLift *t;
    s32 w;
    s32 d;
    s32 h;

    t = (OvLift *)func_80077D28(0x1A);
    arg0->unk2C = t;
    t->unk0 = func_800A4260;
    t->unk4 = func_800A3D9C;
    t->unk11 = 0;
    t->unk10 = 0;
    t->unk22 = *(OvVec *)&arg0->unk10;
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

/* Turns a sliding door around: when it is at rest, or has passed half its travel from the stop it left, it reverses
   (unk10) and plays its sound at arg1, if given. */
void func_800A44D0(OvArea *arg0, OvVec *arg1, s32 arg2) {
    OvDoor *t;
    OvDoorArg *p;
    s32 d;

    t = (OvDoor *)arg0->unk2C;
    p = (OvDoorArg *)arg0->unk38;
    if (t->unk12 == 0) {
    turn:
        t->unk1A = 0;
        t->unk10 ^= 1;
        if (arg1 != NULL) {
            func_80052F78(arg2, arg1, 0x78, 0);
        }
        return;
    }
    if (t->unk10 != 0) {
        d = arg0->unk12 - p->unk2;
    } else {
        d = p->unk4 - arg0->unk12;
    }
    if (t->unk18 < (d >> 1)) {
        goto turn;
    }
}

/* A sliding door's own handler: a kind-2 hit (message 0x8100) or message 0x8200 turns it (func_800A44D0) with its turn
   sound at its position. */
s32 func_800A4570(OvArea *arg0, s32 arg1, OvMsgSrc **arg2, ...) {
    switch (arg1) {
    case 0x8100:
        if (((*arg2)->unkC & 7) != 2) {
            return 0;
        }
    case 0x8200:
        func_800A44D0(arg0, (OvVec *)&arg0->unk10, ((OvDoorArg *)arg0->unk38)->unkA);
        return 1;
    }
    return 0;
}

/* A door switch's handler: a kind-2 hit (message 0x8100) turns the door its area moves with (func_800A44D0) with its
   sound at the area. */
s32 func_800A45E8(OvArea *arg0, s32 arg1, OvMsgSrc **arg2, ...) {
    if (arg1 == 0x8100 && ((*arg2)->unkC & 7) == 2) {
        func_800A44D0(&D_801CFAB0[*arg0->unk28], (OvVec *)&arg0->unk10, *(u8 *)arg0->unk38);
        return 1;
    }
    return 0;
}

/* A sliding door's step (its task's unk0; AC1 fdat040 func_801C5E5C): accelerates towards the stop ahead up to its top
   speed, slows inside unk18 (to a crawl of at most 4 at the end, playing the stop sound once there); MOA moves x and z
   along between their values at the two stops. Then it moves (func_800785E8); blocked, it waits 0x42 frames and turns
   around, else plays the moving sound by its speed. */
void func_800A4660(OvArea *arg0) {
    OvDoor *t;
    OvDoorArg *p;
    s32 dir;
    s32 d;
    s32 v;

    t = (OvDoor *)arg0->unk2C;
    dir = t->unk10;
    p = (OvDoorArg *)arg0->unk38;
    if (dir != 0) {
        v = t->unk12;
        d = p->unk4 - arg0->unk12;
    } else {
        d = arg0->unk12 - p->unk2;
        v = -t->unk12;
    }
    if (d < t->unk18) {
        v -= t->unk14;
        if (v > 0) {
            goto set;
        }
        if (d == 0) {
            if (t->unkA != 0) {
                t->unkA = 0;
                func_80052F78(p->unk9, (OvVec *)&arg0->unk10, 0x78, 0);
            }
            return;
        }
        v = d;
        if (d >= 4) {
            v = 4;
        }
        if (dir != 0) {
            t->unkA = v;
        } else {
            t->unkA = -v;
        }
    } else {
        v += t->unk14;
        if (t->unk16 < v) {
            v = t->unk16;
        }
    set:
        if (dir != 0) {
            t->unk12 = v;
            t->unkA = (s16)v >> 5;
        } else {
            t->unk12 = -v;
            t->unkA = (s16)-v >> 5;
        }
    }
    if (p->unkC != p->unk10) {
        t->unk8 = p->unkC + (arg0->unk12 + t->unkA - p->unk2) * (p->unk10 - p->unkC) / (p->unk4 - p->unk2) - arg0->unk10;
    }
    if (p->unkE != p->unk12) {
        t->unkC = p->unkE + (arg0->unk12 + t->unkA - p->unk2) * (p->unk12 - p->unkE) / (p->unk4 - p->unk2) - arg0->unk14;
    }
    if (func_800785E8(arg0) == 0) {
        t->unk12 = 0;
        t->unkA = 0;
        if (++t->unk1A >= 0x42) {
            func_800A44D0(arg0, NULL, 0);
        }
    } else {
        t->unk1A = 0;
        func_80052D88(p->unk8, (u8 *)((arg0 - D_801CFAB0) + 0x3000), (OvVec *)&arg0->unk10, 100, 8000, 10000,
                      abs(t->unkA));
    }
}

/* Starts a sliding door (task kind 0xC): its step and handler, its way, at rest, its top speed (x32), its acceleration
   and the distance it slows at (x17). Retail's frame has 0x90 bytes nothing touches. */
void func_800A48CC(OvArea *arg0) {
    s32 unused[36];
    OvDoor *task;
    u16 val;

    task = func_80077D28(0xC);
    arg0->unk2C = (OvLift *)task;
    task->unk0 = func_800A4660;
    task->unk4 = func_800A4570;
    task->unk10 = ((OvDoorArg *)arg0->unk38)->unk7;
    task->unk12 = 0;
    task->unk16 = ((OvDoorArg *)arg0->unk38)->unk0 << 5;
    val = ((OvDoorArg *)arg0->unk38)->unk0;
    task->unk1A = 0;
    task->unk14 = val;
    task->unk18 = (s16)val * 0x11;
}

/* Starts an area's trigger task (kind 0) with its handler. */
void func_800A4964(OvArea *arg0) {
    OvLift *task;

    task = func_80077D28(0);
    arg0->unk2C = task;
    task->unk4 = func_800A45E8;
}

/* A moving area's step: accelerate on each axis up to the top speed, move (func_80078138, or func_800785E8, which
   refuses a blocked step), and turn the acceleration around past either end of the run. The end test's result is
   an s16 (a narrow c is what gives retail's registers). */
void func_800A499C(OvArea *arg0) {
    OvMover *t;
    OvMoverDef *p;
    s16 a;
    s16 c;

    t = (OvMover *)arg0->unk2C;
    p = (OvMoverDef *)arg0->unk38;
    t->unk18 += p->unk6;
    if (p->unk6 > 0) {
        if (t->unk18 > p->unk0) {
            t->unk18 = p->unk0;
        }
    } else if (t->unk18 < -p->unk0) {
        t->unk18 = -p->unk0;
    }
    t->unk1A += p->unk8;
    if (p->unk8 > 0) {
        if (t->unk1A > p->unk2) {
            t->unk1A = p->unk2;
        }
    } else if (t->unk1A < -p->unk2) {
        t->unk1A = -p->unk2;
    }
    t->unk1C += p->unkA;
    if (p->unkA > 0) {
        if (t->unk1C > p->unk4) {
            t->unk1C = p->unk4;
        }
    } else if (t->unk1C < -p->unk4) {
        t->unk1C = -p->unk4;
    }
    t->unk8 = *(OvVec *)&t->unk18;
    if (p->unk28 != 0) {
        func_80078138(arg0);
    } else if (func_800785E8(arg0) == 0) {
        t->unk8 = D_8003EA48;
    }
    a = p->unk6;
    if (a > 0) {
        c = arg0->unk10 > t->unk26;
    } else {
        c = arg0->unk10 < t->unk20;
    }
    if (c) {
        p->unk6 = -a;
    }
    a = p->unk8;
    if (a > 0) {
        c = arg0->unk12 > t->unk28;
    } else {
        c = arg0->unk12 < t->unk22;
    }
    if (c) {
        p->unk8 = -a;
    }
    a = p->unkA;
    if (a > 0) {
        c = arg0->unk14 > t->unk2A;
    } else {
        c = arg0->unk14 < t->unk24;
    }
    if (c) {
        p->unkA = -a;
    }
}

/* A moving area's handler: 0x8000 a hit takes its points; at 0 a sound, a burst, a blast and an effect at the
   box's centre, then the area takes its broken box (moved with the area since its start) or is removed */
s32 func_800A4C34(OvArea *arg0, s32 arg1, s32 arg2, ...) {
    OvVec v;
    OvFxArg fx;
    OvMoverDef *p;
    s32 d;
    s32 n;

    if (arg1 == 0x8000) {
        p = (OvMoverDef *)arg0->unk38;
        d = p->unkC;
        if (d != 0xFFFF) {
            d -= ((u16 **)&arg2)[1][1];
            if (d <= 0) {
                v.unk0 = (arg0->unk18 + arg0->unk20) >> 1;
                v.unk2 = (arg0->unk1A + arg0->unk22) >> 1;
                v.unk4 = (arg0->unk1C + arg0->unk24) >> 1;
                p->unkC = 0xFFFF;
                if (p->unk12 != 0) {
                    func_80052F78(p->unk12, (OvVec *)&arg0->unk10, p->unk13, 0);
                }
                if (p->unk11 != 0) {
                    D_800AC098.unk11 = D_800AC09C.unk11 = p->unk11 * 100;
                    func_8008CBC0(0, &v, D_800AC098.unk11 & 0x3FC, p->unk11 * 2 - 1, (s32 *)&D_800AC098);
                }
                if (p->unk10 != 0) {
                    func_8008D56C((OvActor *)arg0, (OvVec *)&arg0->unk10, 0x1E, 0x14, p->unk10, 0);
                }
                if (p->unk14 != 0) {
                    fx.unk0 = 0x17;
                    fx.unk2 = p->unk16;
                    fx.unk4 = p->unk15;
                    func_8008D914(0, &v, &fx, p->unk14, 1);
                }
                if (((OvMoverDef *)arg0->unk38)->unkE != 0) {
                    n = arg0->unk26;
                    *(OvVec *)&arg0->unk18 = ((OvMoverDef *)arg0->unk38)->unk18;
                    *(OvVec *)&arg0->unk20 = ((OvMoverDef *)arg0->unk38)->unk20;
                    arg0->unk18 += arg0->unk10 - ((OvMover *)arg0->unk2C)->unk10.unk0;
                    arg0->unk1A += arg0->unk12 - ((OvMover *)arg0->unk2C)->unk10.unk2;
                    arg0->unk1C += arg0->unk14 - ((OvMover *)arg0->unk2C)->unk10.unk4;
                    arg0->unk20 += arg0->unk10 - ((OvMover *)arg0->unk2C)->unk10.unk0;
                    arg0->unk22 += arg0->unk12 - ((OvMover *)arg0->unk2C)->unk10.unk2;
                    arg0->unk24 += arg0->unk14 - ((OvMover *)arg0->unk2C)->unk10.unk4;
                    arg0->unk26 = n;
                    arg0->unk1E = ((OvMoverDef *)arg0->unk38)->unkE;
                } else {
                    func_80072F18(arg0);
                }
            } else {
                p->unkC = d;
            }
        }
    }
    return 0;
}

/* Starts a moving area: its step, its velocity from the parameters' signed speeds (which become top speeds), its
   run (the area's unk0-unk4 to unk8-unkC), its start, and the handler when it can be destroyed. Retail's frame has
   0x90 bytes nothing touches. */
void func_800A4F34(OvArea *arg0) {
    u8 unused[0x90];
    OvMover *t;

    t = (OvMover *)func_80077D28(0x1C);
    arg0->unk2C = (OvLift *)t;
    t->unk0 = func_800A499C;
    t->unk18 = ((OvMoverDef *)arg0->unk38)->unk0;
    ((OvMoverDef *)arg0->unk38)->unk0 = abs(((OvMoverDef *)arg0->unk38)->unk0);
    t->unk1A = ((OvMoverDef *)arg0->unk38)->unk2;
    ((OvMoverDef *)arg0->unk38)->unk2 = abs(((OvMoverDef *)arg0->unk38)->unk2);
    t->unk1C = ((OvMoverDef *)arg0->unk38)->unk4;
    ((OvMoverDef *)arg0->unk38)->unk4 = abs(((OvMoverDef *)arg0->unk38)->unk4);
    *(OvVec *)&t->unk18 = D_8003EA48;
    t->unk20 = arg0->unk0;
    t->unk22 = arg0->unk2;
    t->unk24 = arg0->unk4;
    t->unk26 = arg0->unk8;
    t->unk28 = arg0->unkA;
    t->unk2A = arg0->unkC;
    t->unk10 = *(OvVec *)&arg0->unk10;
    if (((OvMoverDef *)arg0->unk38)->unkC != 0) {
        arg0->unk2C->unk4 = func_800A4C34;
    }
}

/* Drops a spent trigger: adds its score, then either gives the area the box and unk1E it carries (keeping its count
   unk26) and drops its task, or removes the area (func_80072F18) unless its kind is 0x63 (then only the task). */
void func_800A50BC(OvArea *arg0) {
    OvTrig *t;
    s32 n;

    if (((OvTrig *)arg0->unk38)->unk12 >= 0) {
        D_801F8E70.unk24 += ((OvTrig *)arg0->unk38)->unk12;
    } else {
        D_801F8E70.unk28 += ((OvTrig *)arg0->unk38)->unk12;
    }
    t = (OvTrig *)arg0->unk38;
    if (t->unk10 != 0) {
        n = arg0->unk26;
        *(OvVec *)&arg0->unk18 = t->unk14;
        *(OvVec *)&arg0->unk20 = ((OvTrig *)arg0->unk38)->unk1C;
        arg0->unk26 = n;
        arg0->unk1E = ((OvTrig *)arg0->unk38)->unk10;
        arg0->unk2C = NULL;
    } else if (t->unkC != 0x63) {
        func_80072F18(arg0);
    } else {
        arg0->unk2C = NULL;
    }
}

s32 func_800A51B8(OvArea *arg0, s32 arg1, s32 arg2, ...) {
    OvVec v;
    OvFxArg fx;
    OvTrig *t;
    s32 d;

    if (arg1 == 0x8000) {
        t = (OvTrig *)arg0->unk38;
        d = t->unk0;
        if (d != 0xFFFF) {
            d -= ((u16 **)&arg2)[1][1];
            if (d <= 0) {
                v.unk0 = (arg0->unk18 + arg0->unk20) >> 1;
                v.unk2 = (arg0->unk1A + arg0->unk22) >> 1;
                v.unk4 = (arg0->unk1C + arg0->unk24) >> 1;
                t->unk0 = 0xFFFF;
                if (t->unk4 != 0) {
                    func_80052F78(t->unk4, (OvVec *)&arg0->unk10, t->unk5, 0);
                }
                if (t->unk3 != 0) {
                    D_800AC0A0.unk11 = t->unk3 * 100;
                    func_8008CBC0(0, &v, D_800AC0A0.unk11 & 0x3FC, t->unk3 * 2 - 1, (s32 *)&D_800AC0A0);
                }
                if (t->unk2 != 0) {
                    func_8008D56C((OvActor *)arg0, (OvVec *)&arg0->unk10, 0x1E, 0x14, t->unk2, 0);
                }
                if (t->unkC != 0 && t->unkC != 0x63) {
                    fx.unk0 = 0x17;
                    fx.unk2 = t->unkE;
                    fx.unk4 = t->unkD;
                    func_8008D914(0, &v, &fx, t->unkC, 1);
                }
                if (func_80072FD0(arg0) != 0) {
                    func_800A50BC(arg0);
                    func_80090934(t->unk6, t->unk7, t->unk8, t->unkA, t->unkB);
                } else {
                    func_800A50BC(arg0);
                }
            } else {
                t->unk0 = d;
            }
        }
    }
    return 0;
}

/* Starts an area's trigger task (kind 0) with its handler. */
void func_800A53C8(OvArea *arg0) {
    OvLift *task;

    task = func_80077D28(0);
    arg0->unk2C = task;
    task->unk4 = func_800A51B8;
}

/* A burning mine's smoke (AC1 fdat004 func_801C6770): unless it is gone, every eighth frame, while it is visible and
   the player is within 12000, a fire (func_8008D0C4, its unk16 0x50) and a smoke puff (func_8008CA14, kind 5, sizes
   400, 400, 100). */
void func_800A5400(OvMine *arg0) {
    OvMineTask *t;
    OvFx *e;
    s32 dx;
    s32 dy;
    s32 dz;

    if (arg0->unk1C & 0x8000) {
        return;
    }
    t = arg0->unk14;
    if (!(t->unk8 & 7) && (D_801B3D38.unk6A48[(s16)arg0->unkE >> 5] & (1 << (arg0->unkE & 0x1F)))) {
        dx = D_801E65E8.unkC60[0].unk8.unk0 - arg0->unk0;
        dy = D_801E65E8.unkC60[0].unk8.unk2 - arg0->unk2;
        dz = D_801E65E8.unkC60[0].unk8.unk4 - arg0->unk4;
        if (func_80028E74(dx * dx + dy * dy + dz * dz) < 12000) {
            func_8008D0C4(0, (OvVec *)arg0, 0x29, 0x50, (func_8002C0F4() & 3) + 6, D_800AC0A4, D_800A0DC6, D_800AC0AC,
                          D_800AC0B0)->unk16 = 0x50;
            e = func_8008CA14(0, (OvVec *)arg0, &D_800AC0B4);
            e->unk10 = 5;
            e->unkC0 = 400;
            e->unkBE = 400;
            e->unkC2 = 100;
        }
    }
    t->unk8++;
}

/* Starts a mine's task (kind 1) with its step. */
void func_800A5590(OvMine *arg0) {
    OvMineTask *task;

    task = func_8007927C(1);
    arg0->unk14 = task;
    task->unk0 = func_800A5400;
}

/* A zone's task step: hands its box (the position plus the corners x256) and its settings to func_800537D4. */
void func_800A55C8(OvZone *arg0) {
    OvBox b;

    b.unk0.unk0 = arg0->unk0 + (arg0->unk22 << 8);
    b.unk0.unk2 = arg0->unk2 + (arg0->unk23 << 8);
    b.unk0.unk4 = arg0->unk4 + (arg0->unk24 << 8);
    b.unk8.unk0 = arg0->unk0 + (arg0->unk25 << 8);
    b.unk8.unk2 = arg0->unk2 + (arg0->unk26 << 8);
    b.unk8.unk4 = arg0->unk4 + (arg0->unk27 << 8);
    func_800537D4(&b.unk0, &b.unk8, arg0->unk28, arg0->unk2A, arg0->unk2B, arg0->unk2C, arg0->unk2D, arg0->unk2E);
}

/* Starts a zone's task (kind 0) with its step. */
void func_800A56A8(OvZone *arg0) {
    OvLift *task;

    task = func_8007927C(0);
    arg0->unk14 = task;
    task->unk0 = func_800A55C8;
}

/* A box trigger's step: its box from the centre and corners; while the battle runs (D_800A0DC2 not 0xFFFF) the player
   inside it sets the player's bit (box 0 also D_800AC1E0), and while D_800AC1E0 holds, boxes 1 and 2 are kept in the
   player record. Box 1 also tells every other actor with flag 0x100 that is outside it (message 8 with the box). */
void func_800A56E0(OvTrigBox *arg0) {
    OvBox b;
    s32 i;
    OvActor *a;

    b.unk0.unk0 = arg0->unk0 + (arg0->unk22 << 8);
    b.unk8.unk0 = arg0->unk0 + (arg0->unk25 << 8);
    b.unk0.unk2 = arg0->unk2 + (arg0->unk23 << 8);
    b.unk8.unk2 = arg0->unk2 + (arg0->unk26 << 8);
    b.unk0.unk4 = arg0->unk4 + (arg0->unk24 << 8);
    b.unk8.unk4 = arg0->unk4 + (arg0->unk27 << 8);
    if (D_800A0DC2 != 0xFFFF) {
        a = D_801E7248;
        if (a->unk8.unk0 >= b.unk0.unk0 && a->unk8.unk0 <= b.unk8.unk0
            && a->unk8.unk2 >= b.unk0.unk2 && a->unk8.unk2 <= b.unk8.unk2
            && a->unk8.unk4 >= b.unk0.unk4 && a->unk8.unk4 <= b.unk8.unk4) {
            D_80045198.unk8 |= 1 << arg0->unk28;
            if (arg0->unk28 == 0) {
                D_800AC1E0 = 1;
            }
        } else if (arg0->unk28 == 0) {
            D_800AC1E0 = 0;
        }
        if (D_800AC1E0 != 0) {
            switch (arg0->unk28) {
            case 1:
                D_80045198.unk21E = b;
                break;
            case 2:
                D_80045198.unk22E = b;
                break;
            }
        }
    }
    if (arg0->unk28 == 1) {
        for (a = &D_801E7248[1], i = 15; i != 0; a++, i--) {
            if (a->unk0 != NULL && (a->unk36 & 0x100)
                && (a->unk8.unk0 < b.unk0.unk0 || a->unk8.unk0 > b.unk8.unk0
                    || a->unk8.unk2 < b.unk0.unk2 || a->unk8.unk2 > b.unk8.unk2
                    || a->unk8.unk4 < b.unk0.unk4 || a->unk8.unk4 > b.unk8.unk4)) {
                if (a->unk5C != NULL) {
                    a->unk5C(a, 8, &b);
                }
            }
        }
    }
}

/* Starts a box trigger's task (kind 0) with its step. */
void func_800A5A2C(OvZone *arg0) {
    OvLift *task;

    task = func_8007927C(0);
    arg0->unk14 = task;
    task->unk0 = func_800A56E0;
}

void func_800A5A64(void) {
}

/* Sets up the arena's two screens (func_8005CCF0) and turns the vector at D_800A0DB0 0x16 around. */
void func_800A5A6C(void) {
    func_8005CCF0(0x2B0, 0xC0, 0x10, 0x40, 0, 1, 1);
    func_8005CCF0(0x2A0, 0x80, 0x20, 0x40, 0, 1, 1);
    D_800A0DB0.unk16 = -D_800A0DB0.unk16;
    D_800A0DB0.unk18 = -D_800A0DB0.unk18;
    D_800A0DB0.unk1A = -D_800A0DB0.unk1A;
}

void func_800A5AF8(void) {
    s16 *p;
    s32 i;

    p = D_800AC1E4;
    for (i = 9; i != -1; i--) {
        *p = 0;
    }
}

/* Takes the first free pending-effect slot (of ten) for arg0 at arg1 with arg2. */
void func_800A5B1C(s32 arg0, OvVec *arg1, s16 arg2) {
    OvSlot *p;
    s32 i;

    p = (OvSlot *)D_800AC1E4;
    for (i = 9; i != -1; i--) {
        if (p->unk0 == 0) {
            p->unk0 = 1;
            p->unk2 = arg2;
            p->unk4 = *arg1;
            p->unk4.unk6 = 0;
            p->unkC = arg0;
            return;
        }
        p++;
    }
}

/* Runs the ten pending-effect slots (D_800AC1E4): a flash when one starts, then from frame 11 every eighth a smoke puff
   blown along its facing (func_80013CF8 turns the two vectors), until frame 51 frees it. */
void func_800A5B8C(void) {
    static const OvVec sa = {0, -0x1E00, 0x1E00, 0};
    static const OvVec sc = {0, 0, -0x80, 0};
    static const OvRgb se = {0xFA, 0xFA, 0xFA, 0};
    static const OvRgb sf = {0xFD, 0xFD, 0xFD, 0};
    OvVec a;
    OvVec b;
    OvVec c;
    OvVec d;
    OvRgb e;
    OvRgb f;
    s32 g;
    OvSlot *p;
    s32 i;

    p = (OvSlot *)D_800AC1E4;
    g = 0x07A00189;
    for (i = 9; i != -1; i--) {
        if (p->unk0 != 0) {
            if (p->unk4.unk6 == 0) {
                func_8008CA14(0, &p->unk4, &g);
            }
            if (p->unk4.unk6 >= 11 && !(p->unk4.unk6 & 7)) {
                a = sa;
                c = sc;
                e = se;
                f = sf;
                func_80013CF8(&a, &b, p->unk2);
                func_80013CF8(&c, &d, p->unk2);
                func_8008D0C4(0, &p->unk4, 0x29, 0x1E, (func_8002C0F4() & 7) + 10, (s32 *)&b, (u8 *)&d, (s32 *)&e,
                              (s32 *)&f)->unk16 = 0x32;
            }
            if (++p->unk4.unk6 >= 0x33) {
                p->unk0 = 0;
            }
        }
        p++;
    }
}

/* A random vertex of a random object of model arg0 + 0x104's TMD (func_80015138 twice). */
OvVec *func_800A5D88(s32 arg0) {
    OvModel *m;
    u8 *tmd;
    OvTmdObj *obj;
    s32 i;

    arg0 += 0x104;
    m = D_801B3D38.unk11C[arg0];
    tmd = (u8 *)m + m->unk8;
    i = func_80015138(*(s32 *)(tmd + 8));
    obj = (OvTmdObj *)(tmd + (i * 32 + 0xC) - i * 4);
    return obj->unk0 + func_80015138(obj->unk4);
}

/* The base's destruction: at frame 0 the pending effects cleared and three of them set at the areas D_800AC0B8 with a
   full flash; from frame 50 three blasts a frame (func_8008CA14) at random vertices of random areas D_800AC130, the
   flash fading 16 a frame; from frame 170 the screen fades to white. */
void func_800A5E04(void) {
    OvVec p;
    OvVec r;
    s32 g;
    OvModels *m;
    OvArea *a;
    s32 i;
    s32 v;

    if (D_800AC13C >= 0) {
        m = &D_801B3D38;
        if (m->unk6A8C > 0x10) {
            m->unk6A8C -= 0x10;
        }
        if (D_800AC13C == 0) {
            func_800A5AF8();
            m->unk6A8C = 0xFF;
            func_800A5B1C((s32)&D_801CFAB0[D_800AC0B8[0]], (OvVec *)&D_801CFAB0[D_800AC0B8[0]].unk10,
                          ((4 - D_801CFAB0[D_800AC0B8[0]].unk16) << 10) & 0xC00);
            func_800A5B1C((s32)&D_801CFAB0[D_800AC0B8[1]], (OvVec *)&D_801CFAB0[D_800AC0B8[1]].unk10,
                          ((4 - D_801CFAB0[D_800AC0B8[1]].unk16) << 10) & 0xC00);
            func_800A5B1C((s32)&D_801CFAB0[D_800AC0B8[2]], (OvVec *)&D_801CFAB0[D_800AC0B8[2]].unk10,
                          ((4 - D_801CFAB0[D_800AC0B8[2]].unk16) << 10) & 0xC00);
        }
        if (D_800AC13C >= 50) {
            if (D_800AC13C > 10) {
                for (i = 2; i != -1; i--) {
                    g = 0x03E80188;
                    a = &D_801CFAB0[D_800AC130[func_80015138(3)]];
                    ((void (*)())func_80013C18)(func_800A5D88(a->unk1E), &r, a->unk16);
                    p.unk0 = a->unk10 + (r.unk0 >> 2);
                    p.unk2 = a->unk12 + (r.unk2 >> 2);
                    p.unk4 = a->unk14 + (r.unk4 >> 2);
                    func_8008CA14(0, &p, &g);
                    D_801B3D38.unk6A8C = 100;
                }
            }
        }
        func_800A5B8C();
    }
    if (D_800AC13C >= 170) {
        v = (D_800AC13C - 170) * 8;
        if (v >= 0x100) {
            v = 0xFF;
        }
        D_801B3D38.unk6A8A = v;
        D_801B3D38.unk6A89 = v;
        D_801B3D38.unk6A88 = v;
        D_801B3D38.unk6A8B = 2;
    }
    D_800AC13C++;
}

/* The base's script: the two moving areas 59 and 64 start (top speed 10) once area 59 passes target area 55, and at
   frame 30 of D_800AC144 take a random heading; node 13 follows area 59. Each of the three targets D_800AC0B8 (state
   D_800AC0C4) goes to 1 when its area is destroyed: bursts at its first node every 4 frames, at 41 the blast (state 2),
   then smoke at its six nodes D_800AC0D0 every 5 frames. In the battle: the camera reset at the start, message 0x19
   at 30; the player's height drives unk42 and above 0x100 the gate's message D_800AC142; the three records
   D_800AC124 down start the countdown D_800AC150 (messages 0x1A, 0x1B); then the player at a target's node and level
   with it sets D_800AC143 (the end, 0x99); target 0 burning starts the destruction cut func_800A5E04. Outside the
   battle the camera is kept below -300 and, with D_800453E8 bit 20, the player below 30000. */
void func_800A6058(void) {
    OvFxArg fx;
    OvStage *st;
    OvArea *a;
    OvArea *b;
    OvNode *n;
    s32 i;
    s32 j;
    s32 s;
    s32 c;
    s32 ok;
    s32 d;
    u8 k;

    k = D_800AC144;
    if (k != 0) {
        b = &D_801CFAB0[59];
        a = &D_801CFAB0[D_800AC0B8[1]];
        if (k == 30) {
            if (b->unk10 + func_80015168(500) > a->unk10) {
                OvMoverDef *p = (OvMoverDef *)D_801CFAB0[59].unk38;
                OvMoverDef *q = (OvMoverDef *)D_801CFAB0[64].unk38;

                q->unk6 = -3;
                p->unk6 = -3;
            } else {
                OvMoverDef *p = (OvMoverDef *)D_801CFAB0[59].unk38;
                OvMoverDef *q = (OvMoverDef *)D_801CFAB0[64].unk38;

                q->unk6 = 3;
                p->unk6 = 3;
            }
        } else {
            D_800AC144 = k + 1;
        }
    } else {
        OvArea *e = &D_801CFAB0[59];
        OvArea *f = &D_801CFAB0[D_800AC0B8[1]];

        if (e->unk10 >= f->unk10) {
            OvMoverDef *p = (OvMoverDef *)D_801CFAB0[59].unk38;
            OvMoverDef *q = (OvMoverDef *)D_801CFAB0[64].unk38;

            D_800AC144 = 1;
            q->unk0 = 10;
            p->unk0 = 10;
        }
    }
    D_801E46D8.unk300[13].unk0 = D_801CFAB0[59].unk10;
    for (i = 0; i < 3; i++) {
        if (D_800AC0C4[i] == 0 && ((OvTrig *)D_801CFAB0[D_800AC0B8[i]].unk38)->unk0 == 0xFFFF) {
            D_800AC0C4[i] = 1;
        }
    }
    for (i = 0; i < 3; i++) {
        s = D_800AC0C4[i];
        if (s == 1) {
            if (!(D_800AC118[i] & 3)) {
                n = &D_801E49D8[D_800AC0D0[i][0]];
                func_8008CBC0(0, (OvVec *)n, 500, 2, &D_800AC168);
            }
            if (++D_800AC118[i] > 40) {
                fx.unk0 = 0x17;
                fx.unk2 = 5000;
                fx.unk4 = 10;
                func_8008D56C((OvActor *)n, (OvVec *)n, 0x1E, 0x14, 5, 0);
                func_8008D914(0, (OvVec *)n, &fx, 0xC, 1);
                func_80052F78(0x11, (OvVec *)n, 0x7F, 0);
                D_800AC0C4[i] = 2;
                D_800AC118[i] = 0;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (D_800AC0C4[i] == 2) {
            c = D_800AC118[i];
            if (c == 4) {
                for (j = 0; j < 6; j++) {
                    d = D_800AC0D0[i][j];
                    if (d != -1) {
                        n = &D_801E49D8[d];
                        func_8008D0C4(0, (OvVec *)n, 0x29, 0x14, (func_8002C0F4() & 3) + 3, D_800AC158, D_800A0DC6,
                                      &D_800AC160, &D_800AC164)->unk16 = 0x28;
                    }
                }
                D_800AC118[i] = 0;
            } else {
                D_800AC118[i] = c + 1;
            }
        }
    }
    st = &D_800A0DB0;
    if ((st->unkC & 0x381) || D_801E65E8.unkC60[0].unk168 == 0) {
        if (D_801EAA28.unk1C.unk2 >= -299) {
            D_801EAA28.unk1C.unk2 = -300;
            D_801EAA28.unk8 |= 1;
        }
        if ((D_800453E8 >> 20) & 1 && D_801E65E8.unkC60[0].unk8.unk2 > 30000) {
            D_801E65E8.unkC60[0].unk8.unk2 = 30000;
        }
    } else {
        if (D_800AC141 == 0) {
            func_80093844(0x200);
            D_801EAA28.unk0 = 0;
            D_800AC141 = 1;
            D_801EAA28.unk1C.unk0 = D_801B3D38.unk7858.unk0;
            D_801EAA28.unk1C.unk2 = D_801B3D38.unk7858.unk2;
            D_801EAA28.unk1C.unk4 = D_801B3D38.unk7858.unk4;
            D_801EAA28.unk24.unk0 = D_801B3D38.unk7860.unk0;
            D_801EAA28.unk24.unk2 = D_801B3D38.unk7860.unk2;
            D_801EAA28.unk24.unk4 = D_801B3D38.unk7860.unk4;
        } else {
            if (st->unk12 == 30) {
                func_80058B1C(0, 0, 0x19);
            }
            func_8009105C();
        }
        if (D_800AC141 != 0 && D_800AC140 == 0) {
            if (D_801E65E8.unkC60[0].unk8.unk2 > 0) {
                D_801E65E8.unkC60[0].unk42 = 0x10;
            } else {
                D_801E65E8.unkC60[0].unk42 = 0;
            }
            if (D_801E65E8.unkC60[0].unk8.unk2 > 0x100) {
                D_800AC140 = 1;
                D_800AC142 = 1;
                D_801EAA28.unk8 |= 1;
            }
        }
        if (D_800AC150 == -1) {
            ok = 1;
            for (i = 0; i < 3; i++) {
                if ((&D_801E65E8.unk160[D_800AC124[i]])->unk0 != 3) {
                    ok = 0;
                    break;
                }
            }
            if (ok) {
                D_800AC150 = 660;
            }
        }
        if (D_800AC150 >= 0) {
            if (D_800AC150 == 560) {
                func_80058B1C(0, 0, 0x1A);
            }
            if (D_800AC150 == 0) {
                func_80058B1C(0, 0, 0x1B);
                D_800AC154 = 1;
                D_800AC150 = -2;
            }
            D_800AC150--;
        }
        if (D_800AC154 != 0 && func_80058480() != 0 && D_800AC143 == 0) {
            if (D_801E65E8.unkC60[0].unk30 == D_800AC0B8[0] || D_801E65E8.unkC60[0].unk30 == D_800AC0B8[1] ||
                D_801E65E8.unkC60[0].unk30 == D_800AC0B8[2]) {
                if ((D_801E65E8.unkC60[0].unk8.unk2 - (s16)D_801E65E8.unkC60[0].unk2C >= 0
                         ? D_801E65E8.unkC60[0].unk8.unk2 - (s16)D_801E65E8.unkC60[0].unk2C
                         : -(D_801E65E8.unkC60[0].unk8.unk2 - (s16)D_801E65E8.unkC60[0].unk2C)) < 10) {
                    D_800AC143 = 1;
                }
            }
        }
        if (D_800AC0C4[0] == 2 && D_800AC142 == 0) {
            func_80093844(0x301, func_800A5E04);
            D_801BA7C4 = 0;
            func_80052490(0x100);
            D_800A0DC0 = 1;
        }
        if (D_800A0DC0 == 0) {
            if (D_800AC142 == 1) {
                func_80058B1C(0, 0, 0x9E);
                func_80052490(0x100);
                D_800AC142 = 0xFF;
                D_800AC150 = -2;
            } else if (D_800AC143 == 1) {
                func_80058B1C(0, 200, 0x99);
                func_80052490(0x80);
                D_800AC143 = 0xFF;
                D_800AC150 = -2;
            }
        } else {
            D_800AC150 = -2;
        }
    }
}

void func_800A6868(void) {
}

void func_800A6870(void) {
}

void func_800A6878(void) {
}

/* The actor's per-frame sound: its def's unk3A while no hit mark shows, else unk3B at the bank's 0x1000. */
void func_800A6880(OvActor *arg0) {
    if (!(arg0->unk150 & 0xF)) {
        func_80052F78(arg0->unk110->unk3A, &arg0->unk8, 0x64, -0x50);
        return;
    }
    func_80052D88(arg0->unk110->unk3B, D_801EA9D0 + 0x1000, &arg0->unk8, 0x64, 0x1F40, 0x2710, -0x30);
}

void func_800A6900(OvActor *arg0, OvDef *arg1) {
    arg0->unk150 &= 0xFFF0;
    arg0->unk164 &= ~arg1->unk38;
}

void func_800A6928(OvActor *arg0, OvDef *arg1) {
    u16 mask;

    arg0->unk150 |= 0xF;
    mask = arg1->unk38;
    if (arg0->unk164 & mask) {
        arg0->unk164 &= ~mask;
        arg0->unk152 = 0x3C;
        arg0->unk153 = 0x28;
        arg0->unk154 = 0x14;
    } else {
        arg0->unk164 |= mask;
        arg0->unk152 = 0xB4;
        arg0->unk153 = 0xA0;
        arg0->unk154 = 0x8C;
    }
}

void func_800A6998(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 ^= 1 << arg1->unk2D;
}

void func_800A69B4(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 &= ~(1 << arg1->unk2D);
}

void func_800A69D4(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 |= 1 << arg1->unk6;
}

void func_800A69F0(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 ^= 1 << arg1->unk6;
}

void func_800A6A0C(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 &= ~(1 << arg1->unk6);
}

void func_800A6A2C(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 ^= 1 << arg1->unk9;
}

void func_800A6A48(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 &= ~(1 << arg1->unk9);
}

void func_800A6A68(OvActor *arg0, s32 arg1) {
    if (arg0->unk46 != 0xB0) {
        func_80053FEC(&arg0->unk6C, &arg0->unkD4);
        arg0->unkD4.unk2 = 0;
        arg0->unkD4.unk0 <<= 7;
        arg0->unkD4.unk4 <<= 7;
    }
    arg0->unk164 = 0;
    func_8007D160(arg0, arg1, 1, 0x200, &arg0->unkD4, func_800A6F88);
    arg0->unk45 = 0x41;
    arg0->unk4A = 0x41;
}

void func_800A6B00(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, u16 *arg4) {
    OvVec v;
    s32 unused[2];
    OvVec r;
    OvVec out;
    OvVec w;
    s32 x;
    s32 z;
    s32 n;

    func_8007C104(arg0, 0x10, func_800A6CB4);
    if (arg1 != -1) {
        func_80054AC8(&arg0->unk6C, arg1, arg2, arg3);
    } else {
        arg0->unk6C.unkC = arg2;
    }
    x = (s16)arg4[0] >> 6;
    v.unk0 = x;
    z = (s16)arg4[2] >> 6;
    v.unk4 = z;
    v.unk2 = func_80028E74(x * x + z * z) >> 1;
    n = func_800541C0(&v, &r, arg0->unk6C.unk6, arg0->unk6C.unk8, arg0->unk6C.unk4);
    v = r;
    w.unk0 = arg0->unk8.unk0 + r.unk0;
    w.unk2 = arg0->unk8.unk2 + r.unk2;
    w.unk4 = arg0->unk8.unk4 + r.unk4;
    if (func_8007A3E4(arg0, &w, &v, 0) != 0) {
        if (v.unk2 <= 0) {
            r.unk2 = 0;
        }
        v = r;
    }
    func_8007A580(arg0, &arg0->unk8, &out, &r);
    func_80054154(&arg0->unk6C, n, &r);
}

void func_800A6CB4(OvActor *arg0) {
    OvDef *def;
    OvVec v;
    s16 d;
    s32 spd;
    u8 *p;

    def = arg0->unk110;
    func_8007BBAC(arg0);
    switch (arg0->unk45) {
    case 1:
        func_80014AE8(arg0->unk10.unk2, &v);
    thrust:
        arg0->unkD4.unk0 += (v.unk0 * def->unk1E) >> 12;
        d = arg0->unkD4.unk4 + ((v.unk4 * def->unk1E) >> 12);
        arg0->unkD4.unk4 = d;
        spd = func_80028E74(arg0->unkD4.unk0 * arg0->unkD4.unk0 + d * d);
        if (def->unk20 < spd) {
            arg0->unkD4.unk0 = arg0->unkD4.unk0 * def->unk20 / spd;
            arg0->unkD4.unk4 = arg0->unkD4.unk4 * def->unk20 / spd;
        }
        break;
    case 2:
        func_80014AE8(arg0->unk10.unk2 + 0x200, &v);
        goto thrust;
    case 3:
        func_80014AE8(arg0->unk10.unk2 - 0x200, &v);
        goto thrust;
    case 6:
        func_80014AE8(arg0->unk10.unk2 + 0x800, &v);
        goto thrust;
    case 7:
        func_80014AE8(arg0->unk10.unk2 + 0x600, &v);
        goto thrust;
    case 8:
        func_80014AE8(arg0->unk10.unk2 + 0xA00, &v);
        goto thrust;
    case 4:
        func_80014AE8(arg0->unk10.unk2 + 0x400, &v);
        goto thrust;
    case 5:
        func_80014AE8(arg0->unk10.unk2 - 0x400, &v);
        goto thrust;
    default:
        spd = func_80014790(&arg0->unkD4, def->unk1E, def->unk20, &arg0->unkD4);
        break;
    }
    arg0->unk12A = func_800137A8(arg0->unk12A, spd, 0x200);
    if (spd != 0 && arg0->unk2E <= arg0->unk8.unk2 && arg0->unk2E >= arg0->unk8.unk2 - arg0->unk2A) {
        if (def->unk2F != 0) {
            p = &(&def->unk30)[(D_801E65E8.unk43EC % def->unk2F) * 2];
            func_8007DF0C(arg0, p[0], p[1], 0, 0x8C, (func_8002C0F4() & 0x7F) + 0xFA, 0x42, D_801E65E8.unk43E8 + 0x1F00);
        }
    }
    if (func_80055190(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

void func_800A6F88(OvActor *arg0) {
    OvDef *def;
    OvVec v;
    s16 n;
    u16 t;
    s32 lo;
    s32 k;
    s32 lim;
    s16 d;
    s32 spd;

    def = arg0->unk110;
    func_8007E19C(arg0, 0x190, 0xA0, 0x1F4);
    if (arg0->unk45 == 0x81) {
        n = arg0->unkD4.unk6;
        if (n != 0) {
            arg0->unkD4.unk6 = n - 1;
            goto rise;
        }
        arg0->unk36 &= 0xFFEF;
    }
    func_8007BBAC(arg0);
    if (arg0->unk45 != 0x4B) {
        func_8007B7B0(arg0, &v);
        if (v.unk2 <= 0) {
            arg0->unkD4.unk2 = -def->unk16 + arg0->unkD4.unk2;
            func_800A6880(arg0);
            func_800A6928(arg0, def);
            goto low;
        }
    }
rise:
    t = arg0->unkD4.unk2 + 0x100;
    arg0->unkD4.unk2 = t;
    if ((s16)t >= 0x2581) {
        arg0->unkD4.unk2 = 0x2580;
    }
    func_800A6900(arg0, def);
low:
    lo = -def->unk18;
    if (arg0->unkD4.unk2 < lo) {
        arg0->unkD4.unk2 = lo;
    }
    k = def->unk1A;
    lim = def->unk1C;
    switch (arg0->unk45) {
    case 0x41:
        func_80014AE8(arg0->unk10.unk2, &v);
    thrust:
        arg0->unkD4.unk0 += (v.unk0 * k) >> 12;
        d = arg0->unkD4.unk4 + ((v.unk4 * k) >> 12);
        arg0->unkD4.unk4 = d;
        spd = func_80028E74(arg0->unkD4.unk0 * arg0->unkD4.unk0 + d * d);
        if (lim < spd) {
            arg0->unkD4.unk0 = arg0->unkD4.unk0 * lim / spd;
            arg0->unkD4.unk4 = arg0->unkD4.unk4 * lim / spd;
        }
        break;
    case 0x42:
        func_80014AE8(arg0->unk10.unk2 + 0x200, &v);
        goto thrust;
    case 0x43:
        func_80014AE8(arg0->unk10.unk2 - 0x200, &v);
        goto thrust;
    case 0x44:
        func_80014AE8(arg0->unk10.unk2 + 0x800, &v);
        goto thrust;
    case 0x45:
        func_80014AE8(arg0->unk10.unk2 + 0x600, &v);
        goto thrust;
    case 0x46:
        func_80014AE8(arg0->unk10.unk2 + 0xA00, &v);
        goto thrust;
    case 0x47:
        func_80014AE8(arg0->unk10.unk2 + 0x400, &v);
        goto thrust;
    case 0x48:
        func_80014AE8(arg0->unk10.unk2 - 0x400, &v);
        goto thrust;
    default:
        func_80014790(&arg0->unkD4, k >> 2, lim, &arg0->unkD4);
        break;
    }
    if (func_80055190(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

void func_800A7270(OvActor *arg0) {
    OvDef *def;
    OvVec v;
    s32 h;
    s32 k;
    s32 lim;
    s16 d;
    s32 spd;

    def = arg0->unk110;
    if (arg0->unk45 != 0x20) {
        arg0->unk36 &= 0xFFEF;
    }
    func_8007BBAC(arg0);
    func_800A6880(arg0);
    func_800A6928(arg0, def);
    if (arg0->unk2E <= arg0->unk8.unk2 && arg0->unk2E >= arg0->unk8.unk2 - arg0->unk2A) {
        h = 0xA0;
        func_8007DF0C(arg0, def->unk30, def->unk31, 0, h, (func_8002C0F4() & 0x7F) + 0x12C, 0x42, D_801E65E8.unk43E8 + 0x1F00);
        func_8007DF0C(arg0, def->unk32, def->unk33, 0, h, (func_8002C0F4() & 0x7F) + 0x12C, -1, 0);
    } else {
        func_8007DFD4(arg0, def->unk30, def->unk31);
        func_8007DFD4(arg0, def->unk32, def->unk33);
    }
    k = def->unk1E;
    lim = def->unk20;
    switch (arg0->unk45) {
    case 0x30:
        func_80014AE8(arg0->unk10.unk2, &v);
    thrust:
        arg0->unkD4.unk0 += (v.unk0 * k) >> 12;
        d = arg0->unkD4.unk4 + ((v.unk4 * k) >> 12);
        arg0->unkD4.unk4 = d;
        spd = func_80028E74(arg0->unkD4.unk0 * arg0->unkD4.unk0 + d * d);
        if (lim < spd) {
            arg0->unkD4.unk0 = arg0->unkD4.unk0 * lim / spd;
            arg0->unkD4.unk4 = arg0->unkD4.unk4 * lim / spd;
        }
        break;
    case 0x31:
        func_80014AE8(arg0->unk10.unk2 + 0x200, &v);
        goto thrust;
    case 0x32:
        func_80014AE8(arg0->unk10.unk2 - 0x200, &v);
        goto thrust;
    case 0x35:
        func_80014AE8(arg0->unk10.unk2 + 0x800, &v);
        goto thrust;
    case 0x36:
        func_80014AE8(arg0->unk10.unk2 + 0x600, &v);
        goto thrust;
    case 0x37:
        func_80014AE8(arg0->unk10.unk2 + 0xA00, &v);
        goto thrust;
    case 0x33:
        func_80014AE8(arg0->unk10.unk2 + 0x400, &v);
        goto thrust;
    case 0x34:
        func_80014AE8(arg0->unk10.unk2 - 0x400, &v);
        goto thrust;
    case 0x38:
        func_80014790(&arg0->unkD4, k, lim, &arg0->unkD4);
        break;
    }
    if (func_80055190(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

JTBL_PAD();

void func_800A7574(OvActor *arg0, OvDef *arg1, OvBurst *arg2) {
    OvVec r[2];
    OvVec m[2];
    OvVec p;
    OvVec q;
    OvVec v;
    s32 col[1];
    s32 dist;
    OvVec *pos;
    OvActor *hit;
    s32 n;

    if (arg1->unk42 & 0x8000) {
        col[0] = 0xFA581C4A;
        dist = arg1->unk42 & 0xFFF;
        func_80014AE8(arg0->unk10.unk2, &v);
        pos = &arg0->unk8;
        p.unk0 = arg0->unk8.unk0 + ((v.unk0 * dist) >> 12);
        p.unk4 = arg0->unk8.unk4 + ((v.unk4 * dist) >> 12);
        p.unk2 = arg0->unk8.unk2;
        hit = func_80073154(arg0, pos, dist, arg0->unk6C.unk8);
        n = 10;
        if (hit != NULL && hit >= D_801E7248 && hit <= &D_801E7248[15]) {
            v.unk2 = (hit->unk8.unk2 - (hit->unk6C.unk8 >> 1)) - (arg0->unk8.unk2 - (arg0->unk6C.unk8 >> 1));
            q.unk0 = hit->unk8.unk0 - (v.unk0 >> 1);
            q.unk4 = hit->unk8.unk4 - (v.unk4 >> 1);
            q.unk2 = hit->unk8.unk2 - (arg0->unk6C.unk8 >> 1);
            func_80089654(arg0, hit, arg2, &v, pos);
            func_8008D56C(hit, &q, 0x14, 0x14, n, 1);
            func_8008CBC0(0, &q, 0x1F4, 6, col);
        }
    } else if (func_8007A1BC(arg0, r, arg1->unk2C, arg1->unk2D, 2, 0, 1) != 0) {
        m[0].unk0 = (arg0->unk114.unk0 + r[0].unk0) >> 1;
        m[0].unk2 = (arg0->unk114.unk2 + r[0].unk2) >> 1;
        m[0].unk4 = (arg0->unk114.unk4 + r[0].unk4) >> 1;
        m[1].unk0 = (arg0->unk11C.unk0 + r[1].unk0) >> 1;
        m[1].unk2 = (arg0->unk11C.unk2 + r[1].unk2) >> 1;
        m[1].unk4 = (arg0->unk11C.unk4 + r[1].unk4) >> 1;
        func_800802D0(arg0, m, arg2);
        func_800802D0(arg0, r, arg2);
        arg0->unk114 = r[0];
        arg0->unk11C = r[1];
    }
}

/* An attack motion's step: hit marks and sounds by the motion's phase (unkA), the burst strike between the def's
   phases unk46 and unk47 (an aim at unk46), the end of the attack after unk47; then the state callback once the
   motion is done. */
void func_800A7858(OvActor *arg0) {
    OvDef *def;
    u32 f;
    s32 m;

    def = arg0->unk110;
    func_8007BBAC(arg0);
    if ((u32)((u16)arg0->unk6C.unkA - 3) < 9) {
        func_800A6880(arg0);
        func_800A6928(arg0, def);
    } else {
        func_800A6900(arg0, def);
    }
    f = (u16)arg0->unk6C.unkA;
    if (f < 0x15) {
        if ((s16)f == 8) {
            func_80052F78(def->unk4A, &arg0->unk8, 0x78, 0);
        }
        func_800A6998(arg0, def);
    } else {
        func_800A69B4(arg0, def);
    }
    m = arg0->unk6C.unkA;
    if (def->unk46 < m && m < def->unk47) {
        func_800A7574(arg0, def, &def->unk3C);
    } else if (m == def->unk46) {
        func_8007A1BC(arg0, &arg0->unk114, def->unk2C, def->unk2D, 2, 0, 1);
    } else if (m >= def->unk47) {
        if (arg0->unk4A != 0) {
            arg0->unk6C.unk2 = 1;
            arg0->unk36 &= 0xFFEF;
            func_800A69B4(arg0, def);
            func_800A6900(arg0, def);
        }
    }
    if (func_80055190(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

void func_800A7A18(OvActor *arg0) {
    OvDef *def;
    OvVec v;
    OvBurst b;
    u16 t;
    s32 lo;
    u32 f;
    s32 m;
    s32 k;
    s32 lim;
    s16 d;
    s32 spd;

    def = arg0->unk110;
    func_8007BBAC(arg0);
    func_8007E19C(arg0, 0x190, 0xA0, 0x1F4);
    func_8007B7B0(arg0, &v);
    if (v.unk2 < 0) {
        arg0->unkD4.unk2 -= def->unk16 * 4;
        func_800A6928(arg0, def);
    } else {
        t = arg0->unkD4.unk2 + 0x100;
        arg0->unkD4.unk2 = t;
        if ((s16)t >= 0x2581) {
            arg0->unkD4.unk2 = 0x2580;
        }
        func_800A6900(arg0, def);
    }
    lo = -def->unk18;
    if (arg0->unkD4.unk2 < lo) {
        arg0->unkD4.unk2 = lo;
    }
    f = (u16)arg0->unk6C.unkA;
    if (f < 0xB) {
        if ((s16)f == 5) {
            func_80052F78(def->unk4A, &arg0->unk8, 0x78, 0);
        }
        func_800A6998(arg0, def);
    } else {
        func_800A69B4(arg0, def);
        func_800A6900(arg0, def);
    }
    m = arg0->unk6C.unkA;
    if (def->unk48 < m && m < def->unk49) {
        b = def->unk3C;
        b.unk2 *= 4;
        func_800A7574(arg0, def, &b);
    } else if (m == def->unk48) {
        func_8007A1BC(arg0, &arg0->unk114, def->unk2C, def->unk2D, 2, 0, 1);
    }
    k = def->unk1A;
    lim = def->unk1C;
    func_80014AE8(arg0->unk10.unk2, &v);
    arg0->unkD4.unk0 += (v.unk0 * k) >> 12;
    d = arg0->unkD4.unk4 + ((v.unk4 * k) >> 12);
    arg0->unkD4.unk4 = d;
    spd = func_80028E74(arg0->unkD4.unk0 * arg0->unkD4.unk0 + d * d);
    if (lim < spd) {
        arg0->unkD4.unk0 = arg0->unkD4.unk0 * lim / spd;
        arg0->unkD4.unk4 = arg0->unkD4.unk4 * lim / spd;
    }
    if (func_80055190(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

/* Per-frame step: turns (func_8007BBAC) and plays sound 0xD on a heading change, decays the two spin rates
   (unkD4.unk0, unkD4.unk4) by an eighth to zero below 0x201, then runs the state callback unk58 once func_80055190
   reports the move done. */
void func_800A7CF8(OvActor *arg0) {
    s32 heading;
    u16 v;
    s32 a;
    u16 w;
    s32 b;

    heading = func_8007BBAC(arg0) & 0xFFF;
    if (arg0->unk10.unk2 != heading) {
        func_80052D88(0xD, D_801EA9D0 + 0x1300, &arg0->unk8, 0x28, 0x1F40, 0x2710, 0);
    }
    v = arg0->unkD4.unk0;
    a = (s16)v;
    if (a < 0) {
        a = -a;
    }
    arg0->unkD4.unk2 = 0;
    if (a < 0x201) {
        arg0->unkD4.unk0 = 0;
    } else {
        arg0->unkD4.unk0 = v - ((s16)v >> 3);
    }
    w = arg0->unkD4.unk4;
    b = (s16)w;
    if (b < 0) {
        b = -b;
    }
    if (b < 0x201) {
        arg0->unkD4.unk4 = 0;
    } else {
        arg0->unkD4.unk4 = w - ((s16)w >> 3);
    }
    if (func_80055190(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

/* 1 when node arg1 is reachable from this node through its two links (unk28, unk29), following them recursively. */
s32 func_800A7DFC(OvNode *arg0, s32 arg1) {
    if (arg0->unk28 == arg1) {
        return 1;
    }
    if (arg0->unk29 == arg1) {
        return 1;
    }
    if (*(u16 *)&arg0->unk28 == 0) {
        return 0;
    }
    if (arg0->unk28 != 0 && func_800A7DFC(&D_801E49D8[arg0->unk28], arg1)) {
        return 1;
    }
    if (arg0->unk29 != 0 && func_800A7DFC(&D_801E49D8[arg0->unk29], arg1)) {
        return 1;
    }
    return 0;
}

/* Depth of node arg1 below this node through its two links, counting from arg2; 9999 when unreachable. */
s32 func_800A7ECC(OvNode *arg0, s32 arg1, s32 arg2) {
    s32 a;
    s32 b;

    if (*(u16 *)&arg0->unk28 == 0) {
        return 9999;
    }
    if (arg0->unk28 == arg1) {
        return arg2;
    }
    if (arg0->unk29 == arg1) {
        return arg2;
    }
    arg2++;
    if (arg0->unk28 != 0) {
        a = func_800A7ECC(&D_801E49D8[arg0->unk28], arg1, arg2);
    } else {
        a = 9999;
    }
    if (arg0->unk29 != 0) {
        b = func_800A7ECC(&D_801E49D8[arg0->unk29], arg1, arg2);
    } else {
        b = 9999;
    }
    if (a <= b) {
        return a;
    }
    return b;
}

/* Picks the goal node: of the 0x80 nodes in the actor's group (unk106) whose area kind is 0xF8 and that reach node
   arg1, the nearest, with the ones not yet marked in the bitmap arg2 pushed back by 0x40000000; unk12E is its index
   (-1: none). */
void func_800A7FD8(OvActor *arg0, s32 arg1, u32 *arg2) {
    OvNode *n;
    OvNode *m;
    OvNode *best;
    s32 bestD;
    s32 i;
    u8 group;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 d;
    u16 bit;

    m = D_801E46D8.unk300;
    best = NULL;
    bestD = 0x7FFFFFFF;
    n = D_801E46D8.unk300;
    group = arg0->unk106;
    for (i = 0; i < 0x80; n++, i++, m++) {
        if (n->unk6 != -1 && n->unk2A == group && D_801E46D8.unk0[n->unk6].unk6 == 0xF8 &&
            (i == arg1 || func_800A7DFC(m, arg1))) {
            dx = (m->unk0 - arg0->unk8.unk0) >> 2;
            dy = (n->unk2 - arg0->unk8.unk2) >> 2;
            dz = (n->unk4 - arg0->unk8.unk4) >> 2;
            d = dx * dx + dy * dy + dz * dz;
            bit = n->unkE;
            if (!(arg2[(s16)bit >> 5] & (1 << (bit & 0x1F)))) {
                d += 0x40000000;
            }
            if (d < bestD) {
                best = n;
                bestD = d;
            }
        }
    }
    if (best != NULL) {
        arg0->unk12E = best - D_801E46D8.unk300;
    } else {
        arg0->unk12E = -1;
    }
}

s32 func_800A81A0(OvActor *arg0) {
    u32 bits[16];
    OvNode *nodes;
    OvNode *n;
    OvNode *best;
    s32 bestS;
    s32 i;
    u16 cur;
    u8 group;
    u16 bit;
    s32 s;

    best = NULL;
    bestS = -1;
    nodes = D_801E46D8.unk300;
    cur = arg0->unk12C;
    group = arg0->unk106;
    if (arg0->unk12C != -1 && arg0->unk12E != -1 && D_801E46D8.unk300[arg0->unk12C].unk2D == 1) {
        best = &nodes[arg0->unk12C];
        goto check;
    }
    i = 0;
    n = nodes;
    do {
        if (n->unk6 != -1 && n->unk2A == group && n->unk2C != 0 && D_801E46D8.unk0[n->unk6].unk6 == 0xF8) {
            switch (n->unk2C) {
            case 1:
                s = (arg0->unk168 << 8) / arg0->unk16A - n->unk2E;
                s = 0x100 - abs(s);
                break;
            case 3:
                s = n->unk2E;
                if (i == (s16)cur) {
                    s += n->unk2F;
                }
                s = func_80015138(s);
                break;
            }
            if (bestS < s) {
                best = n;
                bestS = s;
            }
        }
        i++;
        n++;
    } while (i < 0x80);
    if (best != NULL) {
        arg0->unk12C = best - D_801E46D8.unk300;
    check:
        if (arg0->unk8.unk0 >= best->unk0 + (best->unk22 << 8) && best->unk0 + (best->unk25 << 8) >= arg0->unk8.unk0 &&
            arg0->unk8.unk2 >= best->unk2 + (best->unk23 << 8) - 8 && best->unk2 + (best->unk26 << 8) >= arg0->unk8.unk2 &&
            arg0->unk8.unk4 >= best->unk4 + (best->unk24 << 8) && best->unk4 + (best->unk27 << 8) >= arg0->unk8.unk4) {
            arg0->unk12E = -1;
            return 0;
        }
        func_80074454(bits, &D_801CFAB0[arg0->unk10.unk6]);
        if ((s16)cur == arg0->unk12C) {
            goto held;
        }
    pick:
        func_800A7FD8(arg0, arg0->unk12C, bits);
        if (arg0->unk12E != -1) {
            arg0->unk4B = D_801E46D8.unk300[arg0->unk12E].unk2B;
            arg0->unk4C = func_80079508();
        }
        return 1;
    held:
        if (arg0->unk12E == -1) {
            goto pick;
        }
        bit = D_801E46D8.unk300[arg0->unk12E].unkE;
        if (!(bits[(s16)bit >> 5] & (1 << (bit & 0x1F)))) {
            goto pick;
        }
        return 1;
    }
    arg0->unk12C = -1;
    return 0;
}

void func_800A8540(OvActor *arg0, s32 arg1) {
    if (arg0->unk12E == -1) {
        func_8007B598(arg0, arg1, &D_8003EA48);
    } else {
        func_8007B6FC(arg0, arg1, &D_801E49D8[arg0->unk12E]);
    }
}

/* Steers to node unk12E when one is set, else func_8007B684 (arg2 passed through). */
void func_800A859C(OvActor *arg0, s32 arg1, OvVec *arg2) {
    if (arg0->unk12E == -1) {
        func_8007B684(arg0, arg1, arg2);
    } else {
        func_8007B6FC(arg0, arg1, &D_801E49D8[arg0->unk12E]);
    }
}

/* Steers to node unk12E when one is set, else func_8007B598 (arg2 passed through). */
void func_800A85F4(OvActor *arg0, s32 arg1, OvVec *arg2) {
    if (arg0->unk12E == -1) {
        func_8007B598(arg0, arg1, arg2);
    } else {
        func_8007B6FC(arg0, arg1, &D_801E49D8[arg0->unk12E]);
    }
}

void func_800A864C(OvActor *arg0, u32 arg1) {
    OvVec v;

    if (arg1 < 9) {
        if (arg0->unk46 == 0xB0) {
            func_800A8540(arg0, 0x38);
            return;
        }
        if (arg0->unk46 == 0xC0) {
            v.unk4 = 0;
            v.unk0 = 0;
            v.unk2 = 0x7FFF;
            func_800A859C(arg0, 0x41, &v);
            return;
        }
        v.unk0 = func_80015138(0x1F4) - 0xFA;
        v.unk4 = func_80015138(0x1F4) - 0xFA;
        v.unk2 = 0;
        func_800A85F4(arg0, arg1, &v);
        return;
    }
    if ((u32)(arg1 - 0x30) < 8) {
        if (arg0->unk46 == 0xC0) {
            v.unk4 = 0;
            v.unk0 = 0;
            v.unk2 = 0x7FFF;
            func_800A859C(arg0, 0x41, &v);
            return;
        }
        func_800A8540(arg0, arg1);
        return;
    }
    if (arg0->unk6C.unk0 != 0x16) {
        if (arg0->unk46 == 0xC0) {
            if (func_8002C0F4() < 0x2667 || arg0->unkF4 != 4) {
                v.unk4 = 0;
                v.unk0 = 0;
                if (arg0->unk50 == NULL || arg0->unk107 == 1) {
                    v.unk2 = arg0->unk2C - func_80015138(arg0->unk104) - 0x64;
                } else {
                    v.unk2 = arg0->unk50->unk8.unk2 - func_80015138(arg0->unk104) - 0x64;
                }
                func_800A859C(arg0, arg1, &v);
            } else {
                arg0->unk4A = arg1;
            }
        } else {
            v.unk4 = 0;
            v.unk0 = 0;
            if (arg0->unk50 == NULL || arg0->unk107 == 1) {
                v.unk2 = arg0->unk2C - func_80015138(arg0->unk104) - 0x64;
            } else {
                v.unk2 = arg0->unk50->unk8.unk2 - func_80015138(arg0->unk104) - 0x64;
            }
            func_800A859C(arg0, 0x40, &v);
        }
    }
}

s32 func_800A8888(OvActor *arg0, s32 arg1, ...) {
    OvVec *arg2;
    OvDef *def;
    OvBand *b;
    OvBand *a;
    OvBandHalf *sub;
    OvNode *n;
    u8 *p;
    u8 *q;
    s32 d;
    s32 c;
    s32 k;
    s32 x;

    def = arg0->unk110;
    d = func_8007931C(arg0, 0x7FFFFFFF);
    switch (arg1) {
    case 4:
        if (arg0->unk45 == 0x61 && arg0->unk49 != 0xFF) {
            arg0->unk49 = 0;
        }
        arg0->unkD4.unk2 = 0;
        arg0->unk46 = 0;
        b = &def->unkD8[arg0->unk4B];
        sub = &b->unkE[arg0->unk13E];
        goto pick;
    case 1 ... 3:
        arg0->unk50 = ((OvActor **)&arg1)[1];
        if (func_8002C0F4() < 0x2667) {
            b = &def->unkD8[arg0->unk4B];
            sub = &b->unkE[arg0->unk13E];
            goto pick;
        }
        return 0;
    case 8: {
        OvVec v;

        arg2 = ((OvVec **)&arg1)[1];
        v.unk0 = (arg2[0].unk0 + arg2[1].unk0) >> 1;
        v.unk4 = (arg2[0].unk4 + arg2[1].unk4) >> 1;
        switch (def->unkCE) {
        case 0x30:
        case 1:
            v.unk2 = arg2[1].unk2 - 1000;
            func_8007B6FC(arg0, def->unkCE, (OvNode *)&v);
            break;
        case 0x41:
            v.unk2 = (arg2[0].unk2 + arg2[1].unk2) >> 1;
            func_8007B6FC(arg0, def->unkCE, (OvNode *)&v);
            break;
        }
        return 0;
    }
    case 9:
        n = &D_801E46D8.unk300[arg0->unk12E];
        if (n->unk28 != 0) {
            if (n->unk29 == 0) {
                arg0->unk12E = n->unk28;
                goto next;
            }
            if (n->unk28 == arg0->unk12C) {
                arg0->unk12E = n->unk28;
            next:
                arg0->unk4B = D_801E46D8.unk300[arg0->unk12E].unk2B;
                arg0->unk4C = func_80079508();
                goto band;
            }
            if (n->unk29 == arg0->unk12C) {
                arg0->unk12E = n->unk29;
                goto next;
            }
            x = func_800A7ECC(&D_801E46D8.unk300[n->unk28], arg0->unk12C, 0);
            if (func_800A7ECC(&D_801E46D8.unk300[n->unk29], arg0->unk12C, 0) >= x) {
                arg0->unk12E = n->unk28;
            } else {
                arg0->unk12E = n->unk29;
            }
            goto next;
        }
        if (n->unk29 != 0) {
            arg0->unk12E = n->unk29;
            goto next;
        }
        arg0->unk12E = -1;
    case 0:
    band:
        if (arg0->unk106 != 0 && func_800A81A0(arg0) != 0) {
            b = &def->unkD8[arg0->unk4B];
        } else {
            u8 w[8];

            b = &def->unkD8[arg0->unk4B];
            if (d >= b->unk4 || func_80079528(arg0->unk4C) > b->unkC) {
                p = w;
                q = def->unkCF;
                c = def->unkC8;
                a = def->unkD8;
                do {
                    *p = 0;
                    if (a == b) {
                        if (d < b->unk4) {
                            *p = *q;
                        }
                    } else if (d < a->unk0) {
                        *p = *q;
                    }
                    a++;
                    p++;
                    c--;
                    q++;
                } while (c != 0);
                arg0->unk4B = func_800151B4(def->unkC8, w, 1);
                arg0->unk4C = func_80079508();
                b = &def->unkD8[arg0->unk4B];
            }
        }
        if (d >= b->unk8) {
            arg0->unk13E = 0;
        } else {
            arg0->unk13E = 1;
        }
        sub = &b->unkE[arg0->unk13E];
        if (func_80079528(arg0->unk132) > sub->unkC[arg0->unk138]) {
        pick:
            arg0->unk138 = func_800151B4(def->unkCA, sub->unk0, 1);
            arg0->unk132 = func_80079508();
        }
        k = func_800151B4(def->unkCC + 1, def->unk3B8[arg0->unk138], 1);
        if (k != 0) {
            func_800A864C(arg0, k[def->unk397]);
        }
        if (func_80079528(arg0->unk134) > def->unk4E[arg0->unk13A].unkE * 60) {
            arg0->unk13A = func_800151B4(def->unk4C, &def->unk4E[0].unkD, 0x28);
            arg0->unk134 = func_80079508();
        }
        return 0;
    case 5:      /* messages it ignores: one in 5-7 and one at 0x80 or above (retail's */
    case 0x8200: /* compare tree, not a jump table; the exact values left no code) */
        return 0;
    }
    return 0;
}

s32 func_800A8DE4(OvActor *arg0, OvAttack *arg1, s32 arg2, s32 arg3) {
    OvHit hit;
    OvVec a;
    OvVec d;
    OvVec o1;
    OvVec o2;

    if (func_8007A1BC(arg0, &a, arg1->unk5, arg1->unk6, 1, 1) != 0) {
        if (func_80079828(arg0->unk50, &a, arg0->unk10.unk2, 0, arg2 & 0xFFFF, arg0->unk36, arg1->unk12, (s16)-arg1->unk14,
                          arg1->unk16, (s16)-arg1->unk18, arg1->unk1A, &hit) != 0 && (hit.unk10.unk6 & 2)) {
            if (arg0->unk13B >= arg1->unk1E) {
                if (arg1->unk0 == 1) {
                    if (arg0->unk13C < arg1->unk1C) {
                        arg0->unk13C++;
                    }
                    arg0->unk13B = 0;
                }
            } else {
                arg0->unk13B++;
            }
            if (arg1->unk11 != 0) {
                d.unk0 = hit.unk10.unk0 - arg0->unk114.unk0;
                d.unk2 = hit.unk10.unk2 - arg0->unk114.unk2;
                d.unk4 = hit.unk10.unk4 - arg0->unk114.unk4;
                arg0->unk114 = hit.unk10;
                func_800155DC(&a, &arg0->unk10, arg3, &hit.unk10, &d, &o1, &o2, arg1->unk11);
            } else {
                o2 = hit.unk18;
            }
            if (arg1->unk0 != 0) {
                arg0->unk6C.unk12 = o2.unk0;
                arg0->unk6C.unk14 = -o2.unk2;
                arg0->unk6C.unk16 = 0;
            } else {
                arg0->unk6C.unk12 = o2.unk0;
                arg0->unk6C.unk16 = -o2.unk2;
                arg0->unk6C.unk14 = 0;
            }
            return 1;
        }
        arg0->unk13B = 0;
        arg0->unk13C = 0;
    }
    arg0->unk6C.unk16 = 0;
    arg0->unk6C.unk14 = 0;
    arg0->unk6C.unk12 = 0;
    return 0;
}

void func_800A906C(OvActor *arg0, OvAttack *arg1) {
    OvVec seg[2];
    OvVec r;
    OvVec unused; /* retail's frame has an 8-byte slot nothing touches */
    OvCannon *t;
    OvDef *def;
    OvInst *inst;
    OvModel *model;
    OvChain *c;
    OvPart *part;
    s32 hit;
    s32 ok;
    s32 k;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 life;

    t = &D_800968B8[arg1->unk2 & 0xF];
    def = arg0->unk110;
    hit = func_800A8DE4(arg0, arg1, 0, t->unk0);
    if (def->unk0 != 0
        || (arg0->unk45 == 0x22 && arg0->unk6C.unk0 == arg0->unk13D && func_80054D24(&arg0->unk6C) != 0)) {
        inst = arg0->unk68;
        arg0->unk6C.unk18 = arg1->unkB;
        if (inst != NULL && inst->unkE == arg1->unkB) {
            model = D_801B3D38.unk11C[arg0->unk8.unk6 + 0x80];
            c = (OvChain *)((u8 *)model + ((s32 *)((u8 *)model + model->unk14))[arg1->unkB]);
            part = &inst->unk20[c[arg1->unk4 + 1].unk0];
            if (part->unk26 & 4) {
                goto end;
            }
        }
        if (arg0->unk48 == 0) {
            if (arg0->unk47 == 0) {
                if (hit == 0) {
                    goto end;
                }
                if (arg1->unkF < (func_8002C0F4() & 0xFF)) {
                    goto end;
                }
                arg0->unk47 = arg1->unk10;
            }
            if (!(arg1->unk2 & 0x40)) {
                ok = func_8007A1BC(arg0, seg, arg1->unk5, arg1->unk6, 2, 0, 1);
            } else if (arg0->unk47 & 1) {
                ok = func_8007A1BC(arg0, seg, arg1->unk5, arg1->unk6, 2, 0, 1);
            } else {
                ok = func_8007A1BC(arg0, seg, arg1->unk7, arg1->unk8, 2, 0, 1);
            }
            if (ok != 0) {
                seg[1].unk0 -= seg[0].unk0;
                seg[1].unk2 -= seg[0].unk2;
                seg[1].unk4 -= seg[0].unk4;
                func_80028FD4(&seg[1], &seg[1]);
                k = (arg0->unk110->unk24 * t->unk2) >> 8;
                if (k != 0) {
                    arg0->unkD4.unk0 -= (seg[1].unk0 * k) >> 6;
                    arg0->unkD4.unk2 -= (seg[1].unk2 * k) >> 6;
                    arg0->unkD4.unk4 -= (seg[1].unk4 * k) >> 6;
                    if (arg0->unk46 == 2 || arg0->unk46 == 3) {
                        func_800A6B00(arg0, 0, 0, 0x100, (u16 *)&arg0->unkD4);
                    }
                }
                switch (arg1->unk2 & 0xF) {
                default:
                    goto shot;
                case 0:
                    func_8008C038(arg0, &arg1->unk22, seg, &seg[1], t->unk0, arg1->unk12, 7, D_800AC16C, 0x14, 3, 0x78,
                                  D_800AC170, D_800AC174, 0, 4);
                    if (arg0->unk58 != NULL) {
                        arg0->unk58(arg0, arg0->unk4A);
                    }
                    break;
                case 1:
                    func_8008F2C8(arg0, seg, &seg[1], &arg1->unk22, arg1->unk12, 7);
                    if (arg0->unk58 != NULL) {
                        arg0->unk58(arg0, arg0->unk4A);
                    }
                    break;
                case 2:
                    func_8008F2C8(arg0, seg, &seg[1], &arg1->unk22, arg1->unk12, 6);
                    if (arg0->unk58 != NULL) {
                        arg0->unk58(arg0, arg0->unk4A);
                    }
                    break;
                case 3:
                    if (func_8007DEA4(arg0) == 0) {
                        goto shot;
                    }
                    seg[1].unk0 = (seg[1].unk0 * 75) >> 9;
                    seg[1].unk2 = (seg[1].unk2 * 75) >> 9;
                    seg[1].unk4 = (seg[1].unk4 * 75) >> 9;
                    if (arg0->unk50 != NULL) {
                        dx = (arg0->unk50->unk8.unk0 - arg0->unk8.unk0) >> 1;
                        dy = (arg0->unk50->unk8.unk2 - arg0->unk8.unk2) >> 1;
                        dz = (arg0->unk50->unk8.unk4 - arg0->unk8.unk4) >> 1;
                        life = (func_80028E74(dx * dx + dy * dy + dz * dz) << 2) / 600;
                    } else {
                        life = (s16)(arg1->unk12 / 600);
                    }
                    func_80014E9C(seg[1].unk0, seg[1].unk2, seg[1].unk4, &r);
                    func_8008C5C8(arg0, &arg1->unk22, seg, &r, &seg[1], 0x31, 0, life);
                    if (arg0->unk58 != NULL) {
                        arg0->unk58(arg0, arg0->unk4A);
                    }
                    break;
                case 4:
                    func_8008F2C8(arg0, seg, &seg[1], &arg1->unk22, arg1->unk12, 5);
                    if (arg0->unk58 != NULL) {
                        arg0->unk58(arg0, arg0->unk4A);
                    }
                    break;
                case 5:
                    func_8008ECD4(arg0, seg, &seg[1], &arg1->unk22, arg1->unk12, 1);
                    if (arg0->unk58 != NULL) {
                        arg0->unk58(arg0, arg0->unk4A);
                    }
                    break;
                case 6:
                    func_80014E9C(seg[1].unk0, seg[1].unk2, seg[1].unk4, &r);
                    func_8008FA6C(arg0, seg, &seg[1], &arg1->unk22, arg1->unk12, 3, 0x31, &r, 0);
                    if (arg0->unk58 != NULL) {
                        arg0->unk58(arg0, arg0->unk4A);
                    }
                    break;
                case 7:
                    func_80014E9C(seg[1].unk0, seg[1].unk2, seg[1].unk4, &r);
                    func_8008FA6C(arg0, seg, &seg[1], &arg1->unk22, arg1->unk12, 1, 0, &r, 0);
                    if (arg0->unk58 != NULL) {
                        arg0->unk58(arg0, arg0->unk4A);
                    }
                    break;
                case 8:
                    func_80014E9C(seg[1].unk0, seg[1].unk2, seg[1].unk4, &r);
                    func_8008FA6C(arg0, seg, &seg[1], &arg1->unk22, arg1->unk12, 2, 0, &r, 0);
                    if (arg0->unk58 != NULL) {
                        arg0->unk58(arg0, arg0->unk4A);
                    }
                    break;
                case 9:
                    func_8008C038(arg0, &arg1->unk22, seg, &seg[1], t->unk0, arg1->unk12, 7, D_800AC178, 0x14, 3, 0x78,
                                  D_800AC17C, D_800AC180, 0, 4);
                    if (arg0->unk58 != NULL) {
                        arg0->unk58(arg0, arg0->unk4A);
                    }
                    break;
                }
            }
        shot:
            arg0->unk47--;
            arg0->unk6C.unk1 = arg1->unkC;
            arg0->unk48 = t->unk5;
        }
    } else if (hit != 0 && arg0->unk46 != 0xC0 && arg0->unk45 != 0x22) {
        arg0->unk13D = arg1->unkB + 0x2A;
        arg0->unk45 = 0x22;
        arg0->unk13B = 0;
        arg0->unk36 |= 0x10;
    }
end:
    if (arg0->unk48 != 0) {
        arg0->unk48--;
    }
}

void func_800A9848(OvActor *arg0, OvAttack *arg1) {
    OvFire f;
    s32 z;
    s32 spd;
    OvGun *g;
    s32 hit;
    s32 n;
    u8 t;

    z = 0;
    if (arg1->unk2 & 0xFF00) {
        switch (arg1->unk2 & 0xF000) {
        case 0x2000:
            spd = D_80097F28[(arg1->unk2 & 0xF00) >> 8].unk0;
            break;
        case 0x4000:
            spd = D_800981C8[(arg1->unk2 & 0xF00) >> 8].unk0;
            break;
        case 0x6000:
            spd = D_80097DCC[(arg1->unk2 & 0xF00) >> 8].unk0;
            break;
        case 0x7000:
            spd = 0x258;
            break;
        }
    } else {
        g = &D_80096740[*(volatile u16 *)&arg1->unk2 & 0xF];
        spd = g->unk8;
        f.unk4 = g->unk8;
        f.unk8 = g->unkC;
        f.unkA = g->unkE;
        f.unkC = g->unk10;
        f.unkE = g->unk12;
        f.unk10 = arg1->unk4;
        f.unk12 = g->unk18;
        f.unk18 = g->unk0;
        f.unk1C = g->unk4;
    }
    hit = func_800A8DE4(arg0, arg1, 0, spd);
    arg0->unk6C.unk18 = arg1->unkB;
    if (arg0->unk6C.unk1 == 0xFF) {
        t = arg0->unk48;
        if (t == 0) {
            if (arg0->unk47 == 0) {
                if (hit == 0) {
                    return;
                }
                if (arg1->unkF < (func_8002C0F4() & 0xFF)) {
                    return;
                }
                arg0->unk47 = arg1->unk10;
            }
            n = (arg1->unk2 & 0x10) ? arg0->unk47 : 1;
            if (--n != -1) {
                do {
                    arg0->unk47--;
                    if (!(arg1->unk2 & 0x40)) {
                        f.unk0 = arg1->unk5;
                        f.unk2 = arg1->unk6;
                    } else if (arg0->unk47 & 1) {
                        f.unk0 = arg1->unk5;
                        f.unk2 = arg1->unk6;
                    } else {
                        f.unk0 = arg1->unk7;
                        f.unk2 = arg1->unk8;
                    }
                    if (arg1->unk2 & 0x20) {
                        f.unk0 |= 0x8000;
                    }
                    f.unk0 |= arg1->unk2 & 0xFF00;
                    f.unk6 = arg1->unk12 + 0x190;
                    func_8007D774(arg0, arg1->unk22, arg1->unk24, arg1->unk26, &f, 1, z, z + 1);
                    arg0->unk156[0] = 0xB4;
                    arg0->unk156[1] = 0xA0;
                    arg0->unk156[2] = 0x8C;
                    arg0->unk150 |= 0xF0;
                    arg0->unk164 |= 1 << f.unk2;
                } while (--n != -1);
            }
            if (arg0->unk47 == 0) {
                arg0->unk6C.unk1 = arg1->unkC;
                arg0->unk48 = arg1->unk20;
            }
        } else {
            arg0->unk48 = t - 1;
        }
    }
}

void func_800A9BEC(OvActor *arg0, OvAttack *arg1) {
    OvFire f;
    s32 n;
    s32 k;
    s32 m;
    OvSpread *r;
    s32 a;
    u8 t;

    arg0->unk6C.unk16 = 0;
    arg0->unk6C.unk14 = 0;
    arg0->unk6C.unk12 = 0;
    arg0->unk6C.unk18 = arg1->unkB;
    t = arg0->unk48;
    if (t == 0) {
        if (arg0->unk47 == 0) {
            func_800A8DE4(arg0, arg1, 0, 0);
            if (arg0->unk13C == 0) {
                return;
            }
            if (arg1->unkF < (func_8002C0F4() & 0xFF)) {
                return;
            }
            if ((arg1->unk2 & 0x20) && arg0->unk13C < arg1->unk1C) {
                return;
            }
            arg0->unk47 = arg0->unk13C;
            arg0->unk13B = 0;
            arg0->unk13C = 0;
        }
        n = (arg1->unk2 & 0x10) ? arg0->unk47 : 1;
        if (!(arg0->unk50->unk38 & 8) || func_8002C0F4() >= 0x4000) {
            k = arg1->unk2 & 0xF;
            if (--n != -1) {
                do {
                    arg0->unk47--;
                    if (!(arg1->unk2 & 0x40)) {
                        if (k < 11) {
                            f.unk0 = arg1->unk5 | 0x800;
                        } else {
                            f.unk0 = arg1->unk5 | 0x900;
                        }
                        f.unk2 = arg1->unk6;
                    } else if (arg0->unk47 & 1) {
                        if (k < 11) {
                            f.unk0 = arg1->unk5 | 0x800;
                        } else {
                            f.unk0 = arg1->unk5 | 0x900;
                        }
                        f.unk2 = arg1->unk6;
                    } else {
                        if (k < 11) {
                            f.unk0 = arg1->unk7 | 0x800;
                        } else {
                            f.unk0 = arg1->unk7 | 0x900;
                        }
                        f.unk2 = arg1->unk8;
                    }
                    if (!(arg1->unk2 & 0x80)) {
                        m = 0;
                    } else if (!(arg1->unk2 & 0x40)) {
                        m = arg0->unk47 * 2;
                    } else {
                        m = arg0->unk47 & 0xFFFE;
                    }
                    if (k < 11) {
                        r = &D_80096858[arg1->unk2 & 0xF];
                        f.unkA = r->unk0;
                        f.unkC = 0x30;
                        f.unkE = r->unk1;
                        a = func_80015138(r->unk4) - (r->unk4 >> 1);
                        func_8007D774(arg0, arg1->unk22, arg1->unk24, arg1->unk26, &f, 1, m, m + 1, a,
                                      func_80015138(r->unk6) - (r->unk6 >> 1), arg0->unk50);
                    } else {
                        f.unkA = arg1->unk2 - 11;
                        func_8007D774(arg0, arg1->unk22, arg1->unk24, arg1->unk26, &f, 1, m, m + 1);
                    }
                } while (--n != -1);
            }
        }
        if (arg0->unk47 == 0) {
            arg0->unk48 = arg1->unk20;
        }
    } else {
        arg0->unk48 = t - 1;
    }
}

/* Manhattan distance from the actor's position to arg1. */
s32 func_800A9F5C(OvActor *arg0, OvVec *arg1) {
    s32 dx;
    s32 dy;
    s32 dz;

    dx = arg1->unk0 - arg0->unk8.unk0;
    dy = arg1->unk2 - arg0->unk8.unk2;
    dz = arg1->unk4 - arg0->unk8.unk4;
    return abs(dx) + abs(dy) + abs(dz);
}

void func_800A9FB0(OvActor *arg0) {
    OvPoint pts[3];
    OvPoint *p;
    s32 i;

    if (func_8005C5A0(arg0->unk68, arg0->unk8.unk6 + 0x80, &arg0->unk8, &arg0->unk10, 2, pts) != 0) {
        for (i = 2, p = pts; i != 0; i--, p++) {
            func_8008D0C4(0, &p->unk4, 0x29, 0x14, (func_8002C0F4() & 1) + 3, D_800AC184, D_800A0DC6, D_800AC18C, D_800AC190)->unk16 = 0x50;
        }
    }
}

s32 func_800AA08C(OvActor *arg0) {
    OvDef *def;

    def = arg0->unk110;
    func_800A9FB0(arg0);
    return func_8007B0D8(arg0, &D_800AC198[def->unk4B]);
}

void func_800AA0E4(OvActor *arg0) {
    OvHit hit;
    OvDef *def;
    OvNode *nd;
    OvAttack *a;
    u8 k;

    def = arg0->unk110;
    func_8007E238(arg0);
    arg0->unk150 &= 0xF;
    k = arg0->unk6C.unk0;
    if (k == 0x38 || k == 0x2F) {
        arg0->unk164 &= def->unk38 | (1 << def->unk2D);
    } else {
        arg0->unk164 &= def->unk38;
    }
    if (arg0->unk49 != 0xFF) {
        if (func_800AA08C(arg0) != 0) {
            func_8007EE04(arg0);
        }
        return;
    }
    if (arg0->unk12E != -1) {
        nd = &D_801E49D8[arg0->unk12E];
        if (arg0->unk8.unk0 >= nd->unk0 + (nd->unk22 << 8) && nd->unk0 + (nd->unk25 << 8) >= arg0->unk8.unk0 &&
            arg0->unk8.unk2 >= nd->unk2 + (nd->unk23 << 8) - 8 && nd->unk2 + (nd->unk26 << 8) >= arg0->unk8.unk2 &&
            arg0->unk8.unk4 >= nd->unk4 + (nd->unk24 << 8) && nd->unk4 + (nd->unk27 << 8) >= arg0->unk8.unk4) {
            if (arg0->unk5C != NULL) {
                arg0->unk5C(arg0, 9);
            }
        }
    }
    if (arg0->unk48 == 0) {
        k = arg0->unk13A;
        if (arg0->unk139 != k) {
            arg0->unk139 = k;
            if (arg0->unk45 == 0x22 && def->unk0 == 0) {
                arg0->unk45 = 0x23;
                arg0->unk36 |= 0x10;
            }
            arg0->unk13B = 0;
            arg0->unk13C = 0;
            arg0->unk47 = 0;
        }
    }
    if (arg0->unk6C.unk1 != 0xFF) {
        func_80082674(arg0);
    }
    arg0->unk6C.unk18 = -1;
    if (arg0->unk45 == 0x20 || arg0->unk45 == 0x21) {
        return;
    }
    if (arg0->unk136 == 0) {
        if (!(arg0->unk46 == 0xC0 && def->unk48 == 0xFF) && arg0->unk50 != NULL && def->unk3C.unk2 != 0 &&
            (arg0->unk8.unk2 - arg0->unk50->unk8.unk2 >= 0 ? arg0->unk8.unk2 - arg0->unk50->unk8.unk2
                                                             : arg0->unk50->unk8.unk2 - arg0->unk8.unk2) < 0x3E8 &&
            func_80079828(arg0->unk50, &arg0->unk8, arg0->unk10.unk2, 0, 0, arg0->unk36, def->unk42 & 0xFFF, -0x200,
                          0x200, -0x200, 0x200, &hit) != 0 &&
            (hit.unk10.unk6 & 2)) {
            if (!(arg0->unk36 & 0x10)) {
                if (arg0->unk46 == 0xC0) {
                    arg0->unk45 = 0x21;
                    arg0->unk36 |= 0x10;
                } else {
                    arg0->unk45 = 0x20;
                    arg0->unk36 |= 0x10;
                }
                arg0->unk136 = def->unk44;
                return;
            }
            if (arg0->unk45 == 0x22 && def->unk0 == 0) {
                arg0->unk45 = 0x23;
                arg0->unk36 |= 0x10;
                return;
            }
        }
    } else {
        arg0->unk136--;
    }
    if (def->unk4C != 0) {
        a = &def->unk4E[arg0->unk139];
        switch (a->unk0) {
        case 0:
        case 0x80:
            func_800A9848(arg0, a);
            break;
        case 1:
            func_800A9BEC(arg0, a);
            break;
        case 2:
            func_800A906C(arg0, a);
            break;
        }
    }
}

void func_800AA540(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
    OvVec v;
    u8 t[2];
    OvDef *def;
    s32 a;
    s32 k;

    def = arg0->unk110;
    if (arg0->unk168 == 0) {
        t[0] = 0x3C;
        t[1] = 0x78;
        func_8007B024(arg0, arg1, arg4, t[def->unk4B], 0x100);
    }
    if (arg1->unk4 != 0) {
        arg0->unk164 = 0;
        arg0->unk150 = 0;
        a = func_8007B38C(arg0, arg1, arg2, arg3, 0xCCC, &v);
        v.unk0 <<= 6;
        v.unk2 <<= 6;
        v.unk4 <<= 6;
        if (arg0->unk45 == 0x22) {
            arg0->unkD4 = v;
            func_8007CD04(arg0, arg0->unk13D, 1, &arg0->unkD4, func_800A7CF8);
            return;
        }
        a = ((a - 0x200) & 0xFFF) >> 10;
        if ((arg0->unk46 == 0xC0 || v.unk2 < -0x1D) && def->unk16 != 0) {
            switch (a) {
            case 0:
                k = 0x29;
                break;
            case 1:
                k = 0x2B;
                break;
            case 2:
                k = 0x2A;
                break;
            case 3:
                k = 0x2C;
                break;
            }
            arg0->unk45 = 0x81;
            arg0->unk36 |= 0x10;
            arg0->unkD4.unk0 += v.unk0;
            arg0->unkD4.unk2 += v.unk2 >> 1;
            arg0->unkD4.unk4 += v.unk4;
            func_8007D4BC(arg0, k, 0x400, &arg0->unkD4, func_8007B354(arg0, arg1->unk4), func_800A6F88);
            return;
        }
        switch (a) {
        case 0:
            k = 0x25;
            break;
        case 1:
            k = 0x27;
            break;
        case 2:
            k = 0x26;
            break;
        case 3:
            k = 0x28;
            break;
        }
        arg0->unk45 = 0x80;
        arg0->unk6C.unk0 = 0xFF;
        arg0->unk36 |= 0x10;
        v.unk0 = arg0->unkD4.unk0 + v.unk0;
        v.unk2 = arg0->unkD4.unk2 + v.unk2;
        v.unk4 = arg0->unkD4.unk4 + v.unk4;
        func_8007D50C(arg0, k, 1, 0x400, &v, func_8007B354(arg0, arg1->unk4), D_8007C088);
    }
}

void func_800AA880(OvActor *arg0) {
    s16 val;

    arg0->unk4B = 0;
    arg0->unk138 = 0;
    arg0->unk16C *= 4;
    val = func_80079508();
    arg0->unk132 = val;
    arg0->unk134 = val;
    arg0->unk4C = val;
    arg0->unk12E = -1;
    arg0->unk12C = -1;
    arg0->unk130 = 0;
    arg0->unk13E = 0;
    arg0->unk136 = 0;
    arg0->unk13B = 0;
    arg0->unk13C = 0;
    arg0->unk13A = 0;
    arg0->unk139 = 0;
    if (arg0->unk5C != NULL) {
        arg0->unk5C(arg0, 0);
    }
    if (arg0->unk58 != NULL) {
        arg0->unk58(arg0, arg0->unk4A);
    }
}

void func_800AA91C(OvActor *arg0) {
    OvDef *def;

    if (arg0->unk2E <= arg0->unk8.unk2 && arg0->unk2E >= arg0->unk8.unk2 - arg0->unk2A) {
        if (arg0->unk6C.unk0 == 0x16) {
            if (arg0->unk6C.unkA == 6) {
                func_8007E120(arg0, 0x64, 5, 0x12C, 0x2BC, 0x64, 0x12C, 0x40);
            }
        } else {
            def = arg0->unk110;
            if (arg0->unk6C.unkA == 0xC) {
                func_8007DF0C(arg0, def->unk30, def->unk31, 0, 0x50, 0xC8, 0x41, 0);
            } else if (arg0->unk6C.unkA == 5) {
                func_8007DF0C(arg0, def->unk32, def->unk33, 0, 0x50, 0xC8, 0x41, 0);
            }
        }
    }
    func_8007BBAC(arg0);
    if (func_80055138(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

/* The landing step (a motion callback): on landing modes 2/4/6, 9, 12 and 15/17/19 starts the matching recovery
   motion (7, 0xA, 0xD, 0x14) with the def's unk22 as its unkE; in the recovery modes (7, 10, 13, 20) restarts it while
   the motion runs (func_80054D24). Always 1. */
s32 func_800AAA54(OvActor *arg0) {
    OvDef *def;

    def = arg0->unk110;
    switch (arg0->unk6C.unk0) {
    case 2:
    case 4:
    case 6:
        func_8007C9B8(arg0, 7, 1, D_8007BD64);
        arg0->unk6C.unkE = def->unk22;
        return 1;
    case 7:
        if (func_80054D24(&arg0->unk6C) == 0) {
            func_8007C9B8(arg0, 7, 1, D_8007BD64);
        }
        return 1;
    case 15:
    case 17:
    case 19:
        func_8007C9B8(arg0, 0x14, 1, D_8007BD64);
        arg0->unk6C.unkE = def->unk22;
        return 1;
    case 20:
        if (func_80054D24(&arg0->unk6C) == 0) {
            func_8007C9B8(arg0, 0x14, 1, D_8007BD64);
        }
        return 1;
    case 9:
        func_8007C9B8(arg0, 0xA, 1, D_8007BD64);
        arg0->unk6C.unkE = def->unk22;
        return 1;
    case 10:
        if (func_80054D24(&arg0->unk6C) == 0) {
            func_8007C9B8(arg0, 0xA, 1, D_8007BD64);
        }
        return 1;
    case 12:
        func_8007C9B8(arg0, 0xD, 1, D_8007BD64);
        arg0->unk6C.unkE = def->unk22;
        return 1;
    case 13:
        if (func_80054D24(&arg0->unk6C) == 0) {
            func_8007C9B8(arg0, 0xD, 1, D_8007BD64);
        }
        return 1;
    }
    return 1;
}

JTBL_PAD();

void func_800AAB7C(OvActor *arg0, s32 arg1) {
    OvVec v;
    OvDef *def;
    s32 k;
    s32 r;

    def = arg0->unk110;
    k = arg1;
    if (arg0->unk36 & 0x10) {
        arg1 = arg0->unk45;
    }
    if (arg0->unk6C.unk0 == 0x16) {
        if (func_80054C04(&arg0->unk6C) != 0) {
            func_80053FEC(&arg0->unk6C, &arg0->unkD4);
            arg0->unkD4.unk0 <<= 6;
            arg0->unkD4.unk2 <<= 6;
            arg0->unkD4.unk4 <<= 6;
            goto stagger;
        }
    } else if (def->unk16 != 0 && arg0->unk46 != 0xC0 && arg1 != 0x60 && arg1 != 0x61) {
        if (arg0->unk4A != 0x40 || arg0->unk46 != 0xB0) {
            if ((s16)arg0->unk2C - arg0->unk8.unk2 < 50) {
                goto state;
            }
            v.unk0 = arg0->unk8.unk0;
            v.unk2 = arg0->unk8.unk2 + 50;
            v.unk4 = arg0->unk8.unk4;
            D_801E65E8.unk43F0 = 1;
            r = func_8007AB64(arg0, &v);
            D_801E65E8.unk43F0 = 0;
            if (r != 0) {
                goto state;
            }
            arg1 = 0x4B;
            arg0->unkD4.unk4 = 0;
            arg0->unkD4.unk0 = 0;
            arg0->unkD4.unk2 = 0x100;
            arg0->unk45 = 0x4B;
            arg0->unk4A = 0x4B;
        }
        arg0->unk150 = 0;
        arg0->unk164 = 0;
        switch (arg0->unk6C.unk0) {
        case 1:
        case 2:
        case 0x30:
            func_800A6A68(arg0, 0x1A);
            return;
        case 3:
        case 4:
        case 0x34:
            func_800A6A68(arg0, 0x20);
            return;
        case 5:
        case 6:
        case 0x35:
            func_800A6A68(arg0, 0x21);
            return;
        case 0xE:
        case 0xF:
        case 0x31:
            func_800A6A68(arg0, 0x1B);
            return;
        case 0x10:
        case 0x11:
        case 0x36:
            func_800A6A68(arg0, 0x22);
            return;
        case 0x12:
        case 0x13:
        case 0x37:
            func_800A6A68(arg0, 0x23);
            return;
        case 8:
        case 9:
        case 0x32:
            func_800A6A68(arg0, 0x1C);
            return;
        case 0xB:
        case 0xC:
        case 0x33:
            func_800A6A68(arg0, 0x1D);
            return;
        case 0x2D:
        case 0x2E:
            arg0->unk36 &= 0xFFEF;
            func_800A6A68(arg0, 0x18);
            return;
        }
        JTBL_PAD();
    }
state:
    switch (arg1) {
    case 1:
        switch (arg0->unk6C.unk0) {
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_8007C290(arg0, 2, 1, 1, 0, NULL, D_8007BCBC);
            arg0->unk6C.unkE = def->unk22;
            break;
        case 1:
            if (func_80054C04(&arg0->unk6C) != 0) {
                func_8007C290(arg0, 2, 1, 0, 2, def->unk1, func_800AA91C);
            } else {
                func_8007C290(arg0, 1, 1, 0, 0, NULL, D_8007BCBC);
            }
            break;
        case 3:
        case 5:
            func_8007C290(arg0, 1, 1, 1, 0, NULL, D_8007BCBC);
            arg0->unk6C.unkE = def->unk22;
            break;
        default:
            if (func_800AAA54(arg0) != 0) {
                func_8007C290(arg0, 1, 1, 0, 0, NULL, D_8007BCBC);
                arg0->unk6C.unkE = def->unk22;
                break;
            }
            break;
        }
        break;
    case 2:
        JTBL_PAD();
        switch (arg0->unk6C.unk0) {
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_8007C290(arg0, 4, 1, 1, 0, NULL, D_8007BCBC);
            arg0->unk6C.unkE = def->unk22;
            break;
        case 3:
            if (func_80054C04(&arg0->unk6C) != 0) {
                func_8007C290(arg0, 4, 1, 0, 2, def->unk1, func_800AA91C);
            } else {
                func_8007C290(arg0, 3, 1, 0, 0, NULL, D_8007BCBC);
            }
            break;
        case 1:
        case 5:
            func_8007C290(arg0, 3, 1, 1, 0, NULL, D_8007BCBC);
            arg0->unk6C.unkE = def->unk22;
            break;
        default:
            if (func_800AAA54(arg0) != 0) {
                func_8007C290(arg0, 3, 1, 0, 0, NULL, D_8007BCBC);
                arg0->unk6C.unkE = def->unk22;
                break;
            }
            break;
        }
        break;
    case 3:
        JTBL_PAD();
        switch (arg0->unk6C.unk0) {
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_8007C290(arg0, 6, 1, 1, 0, NULL, D_8007BCBC);
            arg0->unk6C.unkE = def->unk22;
            break;
        case 5:
            if (func_80054C04(&arg0->unk6C) != 0) {
                func_8007C290(arg0, 6, 1, 0, 2, def->unk1, func_800AA91C);
            } else {
                func_8007C290(arg0, 5, 1, 0, 0, NULL, D_8007BCBC);
            }
            break;
        case 1:
        case 3:
            func_8007C290(arg0, 5, 1, 1, 0, NULL, D_8007BCBC);
            arg0->unk6C.unkE = def->unk22;
            break;
        default:
            if (func_800AAA54(arg0) != 0) {
                func_8007C290(arg0, 5, 1, 0, 0, NULL, D_8007BCBC);
                arg0->unk6C.unkE = def->unk22;
                break;
            }
            break;
        }
        break;
    case 6:
        JTBL_PAD();
        switch (arg0->unk6C.unk0) {
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_8007C290(arg0, 0xF, 1, 1, 0, NULL, D_8007BCBC);
            arg0->unk6C.unkE = def->unk22;
            break;
        case 14:
            if (func_80054C04(&arg0->unk6C) != 0) {
                func_8007C290(arg0, 0xF, 1, 0, 2, def->unk1, func_800AA91C);
            } else {
                func_8007C290(arg0, 0xE, 1, 0, 0, NULL, D_8007BCBC);
            }
            break;
        case 16:
        case 18:
            func_8007C290(arg0, 0xE, 1, 1, 0, NULL, D_8007BCBC);
            arg0->unk6C.unkE = def->unk22;
            break;
        default:
            if (func_800AAA54(arg0) != 0) {
                func_8007C290(arg0, 0xE, 1, 0, 0, NULL, D_8007BCBC);
                arg0->unk6C.unkE = def->unk22;
                break;
            }
            break;
        }
        break;
    case 7:
        switch (arg0->unk6C.unk0) {
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_8007C290(arg0, 0x11, 1, 1, 0, NULL, D_8007BCBC);
            arg0->unk6C.unkE = def->unk22;
            break;
        case 16:
            if (func_80054C04(&arg0->unk6C) != 0) {
                func_8007C290(arg0, 0x11, 1, 0, 2, def->unk1, func_800AA91C);
            } else {
                func_8007C290(arg0, 0x10, 1, 0, 0, NULL, D_8007BCBC);
            }
            break;
        case 14:
        case 18:
            func_8007C290(arg0, 0x10, 1, 1, 0, NULL, D_8007BCBC);
            arg0->unk6C.unkE = def->unk22;
            break;
        default:
            if (func_800AAA54(arg0) != 0) {
                func_8007C290(arg0, 0x10, 1, 0, 0, NULL, D_8007BCBC);
                arg0->unk6C.unkE = def->unk22;
                break;
            }
            break;
        }
        break;
    case 8:
        switch (arg0->unk6C.unk0) {
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_8007C290(arg0, 0x13, 1, 1, 0, NULL, D_8007BCBC);
            arg0->unk6C.unkE = def->unk22;
            break;
        case 18:
            if (func_80054C04(&arg0->unk6C) != 0) {
                func_8007C290(arg0, 0x13, 1, 0, 2, def->unk1, func_800AA91C);
            } else {
                func_8007C290(arg0, 0x12, 1, 0, 0, NULL, D_8007BCBC);
            }
            break;
        case 14:
        case 16:
            func_8007C290(arg0, 0x12, 1, 1, 0, NULL, D_8007BCBC);
            arg0->unk6C.unkE = def->unk22;
            break;
        default:
            if (func_800AAA54(arg0) != 0) {
                func_8007C290(arg0, 0x12, 1, 0, 0, NULL, D_8007BCBC);
                arg0->unk6C.unkE = def->unk22;
                break;
            }
            break;
        }
        break;
    case 4:
        switch (arg0->unk6C.unk0) {
        case 2:
        case 4:
        case 6:
        case 9:
        case 15:
        case 17:
        case 19:
            func_8007C290(arg0, 9, 1, 1, 0, NULL, D_8007BCBC);
            arg0->unk6C.unkE = def->unk22;
            break;
        case 8:
            if (func_80054C04(&arg0->unk6C) != 0) {
                func_8007C290(arg0, 9, 1, 0, 2, def->unk1, func_800AA91C);
            } else {
                func_8007C290(arg0, 8, 1, 0, 0, NULL, D_8007BCBC);
            }
            break;
        default:
            if (func_800AAA54(arg0) != 0) {
                func_8007C290(arg0, 8, 1, 0, 0, NULL, D_8007BCBC);
                arg0->unk6C.unkE = def->unk22;
                break;
            }
            break;
        }
        break;
    case 5:
        switch (arg0->unk6C.unk0) {
        case 2:
        case 4:
        case 6:
        case 12:
        case 15:
        case 17:
        case 19:
            func_8007C290(arg0, 0xC, 1, 1, 0, NULL, D_8007BCBC);
            arg0->unk6C.unkE = def->unk22;
            break;
        case 11:
            if (func_80054C04(&arg0->unk6C) != 0) {
                func_8007C290(arg0, 0xC, 1, 0, 2, def->unk1, func_800AA91C);
            } else {
                func_8007C290(arg0, 0xB, 1, 0, 0, NULL, D_8007BCBC);
            }
            break;
        default:
            if (func_800AAA54(arg0) != 0) {
                func_8007C290(arg0, 0xB, 1, 0, 0, NULL, D_8007BCBC);
                arg0->unk6C.unkE = def->unk22;
                break;
            }
            break;
        }
        break;
    case 0:
        if (func_800AAA54(arg0) != 0) {
            func_8007C134(arg0, 0, 1, D_8007BBFC);
            arg0->unk6C.unkE = def->unk22;
            break;
        }
        break;
    case 0x40:
        if (arg0->unk46 != 0xC0) {
            if (func_800AAA54(arg0) != 0) {
                if (arg0->unk6C.unk0 == 0x38) {
                    func_8007C62C(arg0, 0x16, 1, 0xFF, def->unkD, D_8007BCBC);
                    goto slow;
                }
                func_8007C62C(arg0, 0x16, 1, 0xFF, def->unkD, D_8007BCBC);
            }
        } else {
        stagger:
            func_8007D160(arg0, 0x19, 1, def->unk22, &arg0->unkD4, func_800A6F88);
        }
        break;
    case 0x41:
        func_8007D160(arg0, 0x1A, 1, def->unk22, &arg0->unkD4, func_800A6F88);
        break;
    case 0x42:
        func_8007D160(arg0, 0x20, 1, def->unk22, &arg0->unkD4, func_800A6F88);
        break;
    case 0x43:
        func_8007D160(arg0, 0x21, 1, def->unk22, &arg0->unkD4, func_800A6F88);
        break;
    case 0x44:
        func_8007D160(arg0, 0x1B, 1, def->unk22, &arg0->unkD4, func_800A6F88);
        break;
    case 0x45:
        func_8007D160(arg0, 0x22, 1, def->unk22, &arg0->unkD4, func_800A6F88);
        break;
    case 0x46:
        func_8007D160(arg0, 0x23, 1, def->unk22, &arg0->unkD4, func_800A6F88);
        break;
    case 0x47:
        func_8007D160(arg0, 0x1C, 1, def->unk22, &arg0->unkD4, func_800A6F88);
        break;
    case 0x48:
        func_8007D160(arg0, 0x1D, 1, def->unk22, &arg0->unkD4, func_800A6F88);
        break;
    case 0x4B:
        func_8007D160(arg0, 0x18, 1, def->unk22, &arg0->unkD4, func_800A6F88);
        break;
    case 0x60:
        func_800A6900(arg0, def);
        if (arg0->unk6C.unk0 != 0x17) {
            arg0->unk164 = 0;
            arg0->unk150 = 0;
            func_80052F78(0xE, &arg0->unk8, 60, 0);
        }
        switch (k) {
        case 1:
            func_8007C290(arg0, 2, 1, 0, 2, def->unk1, func_800AA91C);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 2:
            func_8007C290(arg0, 4, 1, 0, 2, def->unk1, func_800AA91C);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 3:
            func_8007C290(arg0, 6, 1, 0, 2, def->unk1, func_800AA91C);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 6:
            func_8007C290(arg0, 0xF, 1, 0, 2, def->unk1, func_800AA91C);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 7:
            func_8007C290(arg0, 0x11, 1, 0, 2, def->unk1, func_800AA91C);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 8:
            func_8007C290(arg0, 0x13, 1, 0, 2, def->unk1, func_800AA91C);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 4:
            func_8007C290(arg0, 9, 1, 0, 2, def->unk1, func_800AA91C);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 5:
            func_8007C290(arg0, 0xC, 1, 0, 2, def->unk1, func_800AA91C);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        default:
            if (arg0->unk6C.unk0 == 0x17) {
                if (func_80054D24(&arg0->unk6C) != 0) {
                    arg0->unk36 &= 0xFFEF;
                    func_8007C134(arg0, 0, 1, D_8007BBFC);
                } else {
                    func_8007C1A0(arg0, 0x17, 1, D_8007BC5C);
                }
            } else {
                func_8007C1A0(arg0, 0x17, 1, D_8007BC5C);
                arg0->unkD4 = D_8003EA48;
            }
            arg0->unk6C.unkE = def->unk22;
            break;
        }
        break;
    case 0x61:
        func_800A6900(arg0, def);
        if (arg0->unk6C.unk0 == 0x24) {
            if (func_80054D24(&arg0->unk6C) != 0) {
                arg0->unk36 &= 0xFFEF;
                func_8007C134(arg0, 0, 1, D_8007BBFC);
            } else {
                func_8007C1A0(arg0, 0x24, 1, D_8007BC5C);
            }
        } else {
            arg0->unk164 = 0;
            arg0->unk150 = 0;
            func_8007C1A0(arg0, 0x24, 1, D_8007BC5C);
            func_80054B78(&arg0->unk6C, 1, &def->unk9);
            arg0->unkD4 = D_8003EA48;
            if (arg0->unk2E <= arg0->unk8.unk2 && arg0->unk2E >= arg0->unk8.unk2 - arg0->unk2A) {
                func_8007E120(arg0, 100, 5, 300, 700, 100, 300, 0x40);
            }
        }
        break;
    case 0x30:
        func_8007CEBC(arg0, 0x30, 1, def->unk22, &arg0->unkD4, func_800A7270);
        break;
    case 0x31:
        func_8007CEBC(arg0, 0x34, 1, def->unk22, &arg0->unkD4, func_800A7270);
        break;
    case 0x32:
        func_8007CEBC(arg0, 0x35, 1, def->unk22, &arg0->unkD4, func_800A7270);
        break;
    case 0x35:
        func_8007CEBC(arg0, 0x31, 1, def->unk22, &arg0->unkD4, func_800A7270);
        break;
    case 0x37:
        func_8007CEBC(arg0, 0x37, 1, def->unk22, &arg0->unkD4, func_800A7270);
        break;
    case 0x33:
        func_8007CEBC(arg0, 0x32, 1, def->unk22, &arg0->unkD4, func_800A7270);
        break;
    case 0x34:
        func_8007CEBC(arg0, 0x33, 1, def->unk22, &arg0->unkD4, func_800A7270);
        break;
    case 0x36:
        func_8007CEBC(arg0, 0x36, 1, def->unk22, &arg0->unkD4, func_800A7270);
        break;
    case 0x38:
        if ((arg0->unkD4.unk0 >= 0 ? arg0->unkD4.unk0 : -arg0->unkD4.unk0) >= 21
            || (arg0->unkD4.unk4 >= 0 ? arg0->unkD4.unk4 : -arg0->unkD4.unk4) >= 21) {
            r = -func_8002A4B4(arg0->unkD4.unk0, arg0->unkD4.unk4);
            r = r - arg0->unk10.unk2 + 0x100;
            switch (r >> 9 & 7) {
            case 0:
                func_8007CEBC(arg0, 0x31, 1, def->unk22, &arg0->unkD4, func_800A7270);
                break;
            case 1:
                func_8007CEBC(arg0, 0x37, 1, def->unk22, &arg0->unkD4, func_800A7270);
                break;
            case 2:
                func_8007CEBC(arg0, 0x33, 1, def->unk22, &arg0->unkD4, func_800A7270);
                break;
            case 3:
                func_8007CEBC(arg0, 0x35, 1, def->unk22, &arg0->unkD4, func_800A7270);
                break;
            case 4:
                func_8007CEBC(arg0, 0x30, 1, def->unk22, &arg0->unkD4, func_800A7270);
                break;
            case 5:
                func_8007CEBC(arg0, 0x34, 1, def->unk22, &arg0->unkD4, func_800A7270);
                break;
            case 6:
                func_8007CEBC(arg0, 0x32, 1, def->unk22, &arg0->unkD4, func_800A7270);
                break;
            case 7:
                func_8007CEBC(arg0, 0x36, 1, def->unk22, &arg0->unkD4, func_800A7270);
                break;
            }
            break;
        }
        func_8007C134(arg0, 0, 1, D_8007BBFC);
        func_800A6900(arg0, def);
        arg0->unk6C.unkE = def->unk22;
        break;
    case 0x20:
        if (arg0->unk6C.unk0 == 0x38 && func_80054D24(&arg0->unk6C) != 0) {
            arg0->unk36 &= 0xFFEF;
        }
        func_8007C290(arg0, 0x38, 1, 0, 0, NULL, func_800A7858);
    slow:
        arg0->unk6C.unkE = 0x400;
        break;
    case 0x21:
        if (arg0->unk6C.unk0 == 0x2F && func_80054D24(&arg0->unk6C) != 0) {
            arg0->unk36 &= 0xFFEF;
        }
        func_8007D160(arg0, 0x2F, 1, 0x400, &arg0->unkD4, func_800A7A18);
        break;
    case 0x22:
        if ((u32)(arg0->unk6C.unk0 - 0x2D) >= 2) {
            arg0->unkD4 = D_8003EA48;
        }
        func_8007CD04(arg0, arg0->unk13D, 1, &arg0->unkD4, func_800A7CF8);
        break;
    case 0x23:
        if (arg0->unk6C.unkC < 0) {
            if (func_80054D24(&arg0->unk6C) != 0) {
                arg0->unk36 &= 0xFFEF;
            }
            func_8007CD04(arg0, arg0->unk13D, -1, &arg0->unkD4, func_800A7CF8);
        } else {
            func_8007CD04(arg0, arg0->unk13D, 1, &arg0->unkD4, func_800A7CF8);
            arg0->unk6C.unkC = -1;
            arg0->unk6C.unk6 = arg0->unk28;
            arg0->unk6C.unk8 = arg0->unk2A;
        }
        break;
    case 0x80:
        func_8007D50C(arg0, arg0->unk6C.unk0, 1, 0x400, &arg0->unkD4, -1, D_8007C088);
        break;
    case 0x81:
        func_8007D4BC(arg0, arg0->unk6C.unk0, 0x400, &arg0->unkD4, -1, func_800A6F88);
        break;
    }
    if (!(arg0->unk36 & 0x10)) {
        arg0->unk45 = arg1;
    }
}

void func_800ABEE0(OvActor *arg0) {
    arg0->unk58 = func_800AAB7C;
    arg0->unk5C = func_800A8888;
    arg0->unk60 = func_800AA0E4;
    arg0->unk64 = func_800AA540;
    func_800AA880(arg0);
}
