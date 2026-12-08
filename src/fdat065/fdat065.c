#include "fdat065.h"

void func_800A1714(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, OvVec *arg4, void (*arg5)()) {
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

s32 func_800A19F8(OvActor *arg0, OvHitSet *arg1) {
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

INCLUDE_RODATA("asm/USA/fdat065/nonmatchings/fdat065", D_800A0DD0);

void func_800A1CD8(OvActor *arg0) {
    OvVec v;
    s16 n;
    s16 y;
    s16 lo;
    s16 hi;
    s32 a;
    s16 d;
    s32 sq;

    lo = -12000;
    hi = -1000;
    func_8007E19C(arg0, 0x190, 0x12C, 0x1F4);
    if (arg0->unk45 == 0x81) {
        n = arg0->unkD4.unk6;
        if (n != 0) {
            arg0->unkD4.unk6 = n - 1;
            goto rise;
        }
        arg0->unk36 &= 0xFFEF;
    }
    func_8007BBAC(arg0);
    y = arg0->unk8.unk2;
    func_8007B7B0(arg0, &v);
    if (v.unk2 > 0) {
        arg0->unkD4.unk2 += 0x100;
    }
    if (v.unk2 <= 0) {
        arg0->unkD4.unk2 -= 0x500;
    }
    if (y < lo) {
    rise:
        arg0->unkD4.unk2 += 0x100;
    }
    if (y > hi && arg0->unk49 == 0xFF) {
        arg0->unkD4.unk2 -= 0x500;
    }
    if (arg0->unkD4.unk2 >= 0x2581) {
        arg0->unkD4.unk2 = 0x2580;
    }
    if (arg0->unkD4.unk2 < -0xA00) {
        arg0->unkD4.unk2 = -0xA00;
    }
    switch (arg0->unk45) {
    case 2:
        func_80014AE8(arg0->unk10.unk2, &v);
    thrust:
        v.unk0 >>= 1;
        v.unk4 >>= 1;
        arg0->unkD4.unk0 += v.unk0;
        d = arg0->unkD4.unk4 + v.unk4;
        arg0->unkD4.unk4 = d;
        sq = arg0->unkD4.unk0 * arg0->unkD4.unk0 + d * d;
        if (sq > 0x3840000) {
            sq = func_80028E74(sq);
            arg0->unkD4.unk0 = arg0->unkD4.unk0 * 0x1E00 / sq;
            arg0->unkD4.unk4 = arg0->unkD4.unk4 * 0x1E00 / sq;
        }
        break;
    case 3:
        func_80014AE8(arg0->unk10.unk2 + 0x800, &v);
        goto thrust;
    case 4:
        func_80014AE8(arg0->unk10.unk2 + 0x200, &v);
        goto thrust;
    case 8:
        func_80014AE8(arg0->unk10.unk2 + 0x600, &v);
        goto thrust;
    case 6:
        func_80014AE8(arg0->unk10.unk2 + 0x400, &v);
        goto thrust;
    case 5:
        func_80014AE8(arg0->unk10.unk2 - 0x200, &v);
        goto thrust;
    case 9:
        func_80014AE8(arg0->unk10.unk2 + 0xA00, &v);
        goto thrust;
    case 7:
        func_80014AE8(arg0->unk10.unk2 - 0x400, &v);
        goto thrust;
    default:
        func_80014790(&arg0->unkD4, 0x80, 0x1E00, &arg0->unkD4);
        break;
    }
    if (func_80055190(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

/* fdat015's walker state callback func_800A2C30 (fdat005 func_800A20E0's shape): state 5 within 3000 of the link, 4
   within 5000, else 2; every state launches motion 0. */
void func_800A1FE8(OvActor *arg0, s32 arg1) {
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
        if (d < 3000) {
            m = 5;
        } else if (d < 5000) {
            m = 4;
        } else {
            m = 2;
        }
    }
    switch (m) {
    case 1:
        func_800A1714(arg0, 0, 1, 0x200, &arg0->unkD4, func_800A1CD8);
        break;
    case 2:
        func_800A1714(arg0, 0, 1, 0x200, &arg0->unkD4, func_800A1CD8);
        break;
    case 3:
        func_800A1714(arg0, 0, 1, 0x200, &arg0->unkD4, func_800A1CD8);
        break;
    case 6:
        func_800A1714(arg0, 0, 1, 0x200, &arg0->unkD4, func_800A1CD8);
        break;
    case 7:
        func_800A1714(arg0, 0, 1, 0x200, &arg0->unkD4, func_800A1CD8);
        break;
    case 5:
        func_800A1714(arg0, 0, 1, 0x200, &arg0->unkD4, func_800A1CD8);
        break;
    case 9:
        func_800A1714(arg0, 0, 1, 0x200, &arg0->unkD4, func_800A1CD8);
        break;
    case 4:
        func_800A1714(arg0, 0, 1, 0x200, &arg0->unkD4, func_800A1CD8);
        break;
    case 8:
        func_800A1714(arg0, 0, 1, 0x200, &arg0->unkD4, func_800A1CD8);
        break;
    case 0x81:
        func_800A1714(arg0, 0, 0, 0x200, &arg0->unkD4, func_800A1CD8);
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

/* fdat000's hover aim func_800A18F4 with muzzle 1/0, range 10000, box 0..0x140 x -0x200..0x200. */
s32 func_800A2220(OvActor *arg0) {
    OvHit hit;
    OvVec a;
    s16 y;
    s16 x;

    if (func_8007A1BC(arg0, &a, 1, 0, 1, 1) != 0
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

/* An actor's line of fire: a muzzle point (func_8007A1BC, 1/0) and a cast at its link (func_80079828, range 10000) that hits. */
s32 func_800A23BC(OvActor *arg0) {
    OvHit hit;
    OvVec a;

    if (func_8007A1BC(arg0, &a, 1, 0, 1, 1) != 0
        && func_80079828(arg0->unk50, &a, arg0->unk10.unk2, 0, 0, arg0->unk36, 10000, -0x80, 0x200, -0x200, 0x200,
                         &hit) != 0
        && (hit.unk10.unk6 & 2)) {
        return 1;
    }
    return 0;
}

/* This kind's attack step (fdat005 func_800A256C's shape without the spinning part): its looping sound (0x81), the
   hit check (D_800AA840); with a target (unk110) it turns toward the link and fires two snipe pairs (D_800AA884)
   when its countdown (unk114) ends, without one bursts of 20 (D_800AA864); func_800A23BC aims at the next target. */
void func_800A2474(OvActor *arg0) {
    OvVec r;
    s32 s;
    OvActor *l;
    s32 x;
    s32 y;
    s32 z;
    s32 lx;
    s32 ly;
    s32 lz;

    s = func_800A2220(arg0);
    func_8007E238(arg0);
    func_80052B24(0x81, D_801EA9D0 + 0x1000, &arg0->unk8, &arg0->unkD4, 100, 8000, 0x2134, 0, 0x32);
    arg0->unk150 = 0;
    arg0->unk164 = 0;
    if (arg0->unk49 != 0xFF) {
        if (func_800A19F8(arg0, &D_800AA840) != 0) {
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
                                  D_800AA864, 1, 0, 1);
                    arg0->unk150 = 0xF;
                    arg0->unk152 = 0xB4;
                    arg0->unk153 = 0xA0;
                    arg0->unk154 = 0x8C;
                    arg0->unk164 = 1;
                    if (--arg0->unk47 == 0) {
                        arg0->unk48 = 2;
                    }
                }
            } else {
                arg0->unk48--;
            }
        }
    } else if (*(s32 *)&arg0->unk114 == 0) {
        func_8007D774(arg0, 0x17, ((OvBotDef *)arg0->unk0)->unk1E, ((OvBotDef *)arg0->unk0)->unk21, D_800AA884, 1, 0,
                      1, 0, 0, arg0->unk50);
        func_8007D774(arg0, 0x17, ((OvBotDef *)arg0->unk0)->unk1E, ((OvBotDef *)arg0->unk0)->unk21, D_800AA884, 1, 2,
                      3, 0, 0, arg0->unk50);
        *(s32 *)&arg0->unk110 = 0;
    } else {
        (*(s32 *)&arg0->unk114)--;
    }
    if (*(s32 *)&arg0->unk110 == 0 && func_800A23BC(arg0) != 0) {
        if (arg0->unk47 == 0) {
            *(s32 *)&arg0->unk110 = 1;
            *(s32 *)&arg0->unk114 = 10;
            arg0->unk47 = 20;
        } else {
            arg0->unk47--;
        }
    }
}

/* Steers the actor (func_8007B598) to a random point up to 4000 to each side and up to 2000 up. */
void func_800A2760(OvActor *arg0, s32 arg1) {
    OvVec vec;

    vec.unk0 = func_80015138(8000) - 4000;
    vec.unk4 = func_80015138(8000) - 4000;
    vec.unk2 = -func_80015138(2000);
    func_8007B598(arg0, arg1, &vec);
}

/* Steers the actor (func_8007B60C) to a random point up to 4000 to each side and up to 1000 up. */
void func_800A27CC(OvActor *arg0, s32 arg1) {
    OvVec vec;

    vec.unk0 = func_80015168(8000) - 4000;
    vec.unk4 = func_80015168(8000) - 4000;
    vec.unk2 = -func_800150F4(1000);
    func_8007B60C(arg0, arg1, &vec);
}

/* Steers the actor (func_8007B648) to a random point up to 4000 to each side and up to 1000 up. */
void func_800A2838(OvActor *arg0, s32 arg1) {
    OvVec vec;

    vec.unk0 = func_80015168(8000) - 4000;
    vec.unk4 = func_80015168(8000) - 4000;
    vec.unk2 = -func_800150F4(1000);
    func_8007B648(arg0, arg1, &vec);
}

s32 func_800A28A4(OvActor *arg0, s32 arg1, ...) {
    s32 d;
    s32 k;

    if (D_800A0DC2 == 0xFFFF) {
        return;
    }
    d = func_8007931C(arg0, 0x7FFFFFFF);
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
        func_800A2760(arg0, 2);
        return 0;
    }
    k = func_8002C0F4() & 0x20;
pick:
    if (k > 0x10) {
        if (d > 10000) {
            func_800A2760(arg0, 2);
        } else if (d < 5000) {
            if (k >= 0x19) {
                func_800A2760(arg0, 5);
            } else {
                func_800A2760(arg0, 4);
            }
        } else {
                switch (arg0->unk4A) {
                case 0:
                case 1:
                    func_800A2760(arg0, D_800AA8AC[func_800151B4(6, D_800AA8A4, 1)]);
                    break;
                case 2:
                    func_800A2760(arg0, D_800AA8B8[func_800151B4(4, D_800AA8B4, 1)]);
                    break;
                case 3:
                    func_800A2760(arg0, D_800AA8C0[func_800151B4(4, D_800AA8BC, 1)]);
                    break;
                case 4:
                    func_800A2760(arg0, D_800AA8C8[func_800151B4(4, D_800AA8C4, 1)]);
                    break;
                case 5:
                    func_800A2760(arg0, D_800AA8D0[func_800151B4(4, D_800AA8CC, 1)]);
                    break;
                case 6:
                    func_800A2760(arg0, D_800AA8D8[func_800151B4(3, D_800AA8D4, 1)]);
                    break;
                case 7:
                    func_800A2760(arg0, D_800AA8E0[func_800151B4(3, D_800AA8DC, 1)]);
                    break;
                case 8:
                    func_800A2760(arg0, D_800AA8E8[func_800151B4(4, D_800AA8E4, 1)]);
                    break;
                case 9:
                    func_800A2760(arg0, D_800AA8F0[func_800151B4(4, D_800AA8EC, 1)]);
                    break;
                }
        }
    }
    return 0;
}

/* As fdat005 func_800A2BEC (AC1 fdat004 func_801C58AC), dropping to mode 1 where fdat005 drops to 0. */
void func_800A2B3C(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg0->unk46 == 0xC0) {
        arg0->unk45 = 0x81;
        arg0->unk36 |= 0x10;
        func_8007B38C(arg0, arg1, arg2, arg3, 0xF33, &arg0->unkD4);
        arg0->unkD4.unk0 <<= 6;
        arg0->unkD4.unk2 <<= 6;
        arg0->unkD4.unk4 <<= 6;
        func_800A1714(arg0, 0, 0, 0x200, &arg0->unkD4, func_800A1CD8);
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
        arg0->unk45 = 1;
        arg0->unk36 |= 0x10;
    }
}

void func_800A2C74(OvActor *arg0) {
    arg0->unk58 = func_800A1FE8;
    arg0->unk5C = func_800A28A4;
    arg0->unk60 = func_800A2474;
    arg0->unk64 = func_800A2B3C;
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

/* As fdat035 func_800A2350 at 0x400, and at a path's end it also ends (func_8007EE04). */
void func_800A2D14(OvActor *arg0) {
    OvVec t;
    OvVec d;
    OvVec r;
    OvBox b;
    OvNode *n;
    OvNode *f;

    n = *(OvNode **)&arg0->unk114.unk4;
    b.unk0.unk0 = arg0->unk8.unk0 - 0x32;
    b.unk8.unk0 = arg0->unk8.unk0 + 0x32;
    b.unk0.unk4 = arg0->unk8.unk4 - 0x32;
    b.unk8.unk4 = arg0->unk8.unk4 + 0x32;
    b.unk0.unk2 = arg0->unk8.unk2 - 200;
    b.unk8.unk2 = arg0->unk8.unk2 + 0x1000;
    f = func_800779B8(&b, 7);
    if (f != NULL) {
        arg0->unk8.unk2 = f->unkE;
    }
    t = *(OvVec *)n;
    d.unk0 = n->unk0 - arg0->unk8.unk0;
    d.unk2 = n->unk2 - arg0->unk8.unk2;
    d.unk4 = n->unk4 - arg0->unk8.unk4;
    func_80014E9C(d.unk0, d.unk2, d.unk4, &r);
    arg0->unk10.unk0 = func_800136E0(arg0->unk10.unk0, r.unk0, 0x60);
    arg0->unk10.unk2 = func_800136E0(arg0->unk10.unk2, r.unk2, 0x60);
    arg0->unk10.unk4 = func_800136E0(arg0->unk10.unk4, r.unk4, 0x60);
    func_80014714(&d, 0x400, &arg0->unkD4);
    func_80052B24(0x81, D_801EA9D0 + 0x1000, &arg0->unk8, &arg0->unkD4, 100, 8000, 0x2134, 0, 0x32);
    if (func_80055190(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
    if (arg0->unk8.unk0 >= n->unk0 - 0x40 && n->unk0 + 0x40 >= arg0->unk8.unk0 && arg0->unk8.unk2 >= n->unk2 - 0x48
        && n->unk2 + 0x40 >= arg0->unk8.unk2 && arg0->unk8.unk4 >= n->unk4 - 0x40 && n->unk4 + 0x40 >= arg0->unk8.unk4) {
        if (n->unk28 != 0) {
            *(OvNode **)&arg0->unk114.unk4 = &D_801E49D8[n->unk28];
        } else {
            ((void (**)())D_800A0DB4)[2](0);
            func_8007EE04(arg0);
        }
    }
}

/* Sets the actor's state (unk45), stops it (func_8007E238) and starts its move with the step func_800A2D14. */
void func_800A2FBC(OvActor *arg0, s32 arg1) {
    arg0->unk45 = arg1;
    func_8007E238(arg0);
    func_8007CEBC(arg0, 0, 0, 0, &arg0->unkD4, func_800A2D14);
}

/* A message handler: 5 clears the state passed to the callbacks; 1-3, 5 and 0x8100 return 0, any other message
   returns nothing (retail leaves v0 as it is). */
s32 func_800A300C(OvActor *arg0, s32 arg1, ...) {
    switch (arg1) {
    case 0x8100:
        return 0;
    case 5:
        arg0->unk4A = 0;
        return 0;
    case 1:
    case 2:
    case 3:
        return 0;
    }
}

/* An attack step that only bursts and explodes once its life (unk49) is out. */
void func_800A306C(OvActor *arg0) {
    if (arg0->unk49 != 0xFF && func_8007B0D8(arg0, &D_800AA8F4) != 0) {
        func_8007EE04(arg0);
    }
}

/* A hit callback: unless unk168 is set, plays the hit (func_8007B024, 100). */
void func_800A30B4(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg0->unk168 == 0) {
        func_8007B024(arg0, arg1, arg4, 0x64, -1);
    }
}

/* Starts an actor: flag 2, its state, message, attack and hit callbacks, motion 0, strength x4, node 6 in the word at
   0x118; tells the message callback 0 and the state callback its state. */
void func_800A30EC(OvActor *arg0) {
    arg0->unk36 = 2;
    arg0->unk58 = func_800A2FBC;
    arg0->unk5C = func_800A300C;
    arg0->unk60 = func_800A306C;
    arg0->unk64 = func_800A30B4;
    arg0->unk6C.unk0 = 0;
    arg0->unk16C *= 4;
    func_80054AC8(&arg0->unk6C, 0, 0, 0);
    ((OvSeek *)&arg0->unk114)->unk4 = (s32)&D_801E4970[6];
    if (arg0->unk5C != NULL) {
        arg0->unk5C(arg0, 0);
    }
    if (arg0->unk58 != NULL) {
        arg0->unk58(arg0, arg0->unk4A);
    }
}

/* A plain step: turns (func_8007BBAC), then the state callback once the move is done. */
void func_800A31A4(OvActor *arg0) {
    func_8007BBAC(arg0);
    if (func_80055138(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

/* A spin step: runs the motion (func_80054DD4), counts its frames (unk2) down to the state callback, and speeds the spin
   (unkD4.unk0) up by unkD4.unk2. */
void func_800A31F8(OvActor *arg0) {
    func_80054DD4(&arg0->unk6C);
    if (--arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
    arg0->unkD4.unk0 += arg0->unkD4.unk2;
}

/* Spins one way (at most 0x18 a frame). */
void func_800A326C(OvActor *arg0) {
    func_800A31F8(arg0);
    if (arg0->unkD4.unk0 > 0x18) {
        arg0->unkD4.unk0 = 0x18;
    }
    arg0->unk10.unk2 += arg0->unkD4.unk0;
}

/* Spins the other way (at most 0x18 a frame). */
void func_800A32BC(OvActor *arg0) {
    func_800A31F8(arg0);
    if (arg0->unkD4.unk0 < -0x18) {
        arg0->unkD4.unk0 = -0x18;
    }
    arg0->unk10.unk2 += arg0->unkD4.unk0;
}

/* The second bot kind's landing step (as func_800A1F80): landing modes 2-6 restart motion 7, 13-17 motion 0x12, 9 and
   11 motion 0; 7 and 18 restart while the motion runs; 19 stops it. Always 1. */
s32 func_800A330C(OvActor *arg0) {
    switch (arg0->unk6C.unk0) {
    case 2:
    case 4:
    case 6:
        func_8007C9B8(arg0, 7, 1, D_8007BD64);
    land:
        arg0->unk6C.unkE = 0x100;
        break;
    case 7:
        if (func_80054D24(&arg0->unk6C) == 0) {
            func_8007C9B8(arg0, 7, 1, D_8007BD64);
        wait:
            return 1;
        }
        return 1;
    case 13:
    case 15:
    case 17:
        func_8007C9B8(arg0, 0x12, 1, D_8007BD64);
        goto land;
    case 18:
        if (func_80054D24(&arg0->unk6C) == 0) {
            func_8007C9B8(arg0, 0x12, 1, D_8007BD64);
            goto wait;
        }
        return 1;
    case 9:
        func_8007C9B8(arg0, 0, 1, D_8007BD64);
        goto land;
    case 11:
        func_8007C9B8(arg0, 0, 1, D_8007BD64);
        goto land;
    case 19:
        func_80054AC8(&arg0->unk6C, 0, 1, 0x100);
        arg0->unk6C.unk2 = 4;
        arg0->unkD4.unk2 = 0;
        arg0->unkD4.unk0 = 0;
        return 1;
    }
    return 1;
}

/* The second bot kind's motion-end step (as func_800A3424, its shot D_800AA918). */
void func_800A3424(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    switch (arg0->unk6C.unk0) {
    case 2:
    case 4:
    case 6:
    case 9:
    case 11:
    case 13:
    case 15:
    case 17:
        func_8007C290(arg0, arg1, 1, 1, 0, NULL, func_800A31A4);
        arg0->unk6C.unkE = 0x100;
        return;
    }
    if (arg0->unk6C.unk0 == arg2) {
        if (func_80054C04(&arg0->unk6C) != 0) {
            func_8007C290(arg0, arg1, 1, 0, 2, D_800AA918, func_800A31A4);
            return;
        }
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A31A4);
        return;
    }
    if (arg0->unk6C.unk0 == arg3 || arg0->unk6C.unk0 == arg4) {
        if (func_80054C04(&arg0->unk6C) != 0) {
            func_8007C290(arg0, arg1, 1, 0, 2, D_800AA918, func_800A31A4);
            return;
        }
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A31A4);
        return;
    }
    if (func_800A330C(arg0) != 0) {
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A31A4);
        arg0->unk6C.unkE = 0x100;
    }
}

/* The second bot kind's state callback (as func_800A35A8, with its motions two lower from 6 on and strafe motion 0x13). */
void func_800A35A8(OvActor *arg0, s32 arg1) {
    s32 m;

    m = arg1;
    if (arg0->unk36 & 0x10) {
        m = arg0->unk45;
    }
    func_8007E238(arg0);
    switch (m) {
    case 1:
        func_800A3424(arg0, 2, 1, 3, 5);
        break;
    case 2:
        func_800A3424(arg0, 4, 3, 1, 5);
        break;
    case 3:
        func_800A3424(arg0, 6, 5, 1, 3);
        break;
    case 6:
        func_800A3424(arg0, 0xD, 0xC, 0xE, 0x10);
        break;
    case 7:
        func_800A3424(arg0, 0xF, 0xE, 0xC, 0x10);
        break;
    case 8:
        func_800A3424(arg0, 0x11, 0x10, 0xC, 0xE);
        break;
    case 4:
        func_800A3424(arg0, 9, 8, 0xFF, 0xFF);
        break;
    case 5:
        func_800A3424(arg0, 0xB, 0xA, 0xFF, 0xFF);
        break;
    case 0:
        if (func_800A330C(arg0) != 0) {
            func_8007C134(arg0, 0, 1, D_8007BBFC);
            arg0->unk6C.unkE = 0x100;
        }
        break;
    case 9:
        if (arg0->unk6C.unk0 == 0x13) {
            func_8007C104(arg0, 2, func_800A326C);
            func_80054AC8(&arg0->unk6C, 0x13, 0, 0);
            arg0->unkD4.unk2 = 8;
            arg0->unk6C.unk2 = 2;
        } else if (func_800A330C(arg0) != 0) {
            func_8007C20C(arg0, 0x13, 0, 2, 8, 0x20, func_800A326C);
        }
        break;
    case 10:
        if (arg0->unk6C.unk0 == 0x13) {
            func_8007C104(arg0, 3, func_800A32BC);
            func_80054AC8(&arg0->unk6C, 0x13, 0, 0);
            arg0->unkD4.unk2 = -8;
            arg0->unk6C.unk2 = 2;
        } else if (func_800A330C(arg0) != 0) {
            func_8007C20C(arg0, 0x13, 0, 3, -8, -0x20, func_800A32BC);
        }
        break;
    case 11:
        func_8007D50C(arg0, arg0->unk6C.unk0, 1, 0x400, &arg0->unkD4, -1, D_8007C088);
        break;
    }
    if (!(arg0->unk36 & 0x10)) {
        arg0->unk45 = m;
    }
}

/* The bot kind's aim (as func_800A2538, with a narrower yaw and wider pitch range). */
s32 func_800A388C(OvActor *arg0, OvMuzzle *arg1) {
    OvHit hit;
    OvVec a;
    s16 o14;
    s16 o12;

    if (func_8007A1BC(arg0, &a, arg1->unk0, arg1->unk2, 1, 1) == 0) {
        return;
    }
    if (func_80079828(arg0->unk50, &a, arg0->unk10.unk2, 0, 0, arg0->unk36, 7000, -0x100, 0x100, -0x400, 0x400, &hit) != 0
        && (hit.unk10.unk6 & 2)) {
        o14 = arg0->unk6C.unk14;
        o12 = arg0->unk6C.unk12;
        arg0->unk6C.unk12 = func_800136E0(arg0->unk6C.unk12, hit.unk18.unk0, 0x10);
        arg0->unk6C.unk14 = func_800136E0(arg0->unk6C.unk14, -hit.unk18.unk2, 0x10);
        arg0->unk6C.unk16 = 0;
        if ((o14 - arg0->unk6C.unk14 >= 0 ? o14 - arg0->unk6C.unk14 : arg0->unk6C.unk14 - o14) < 0x10
            && (o12 - arg0->unk6C.unk12 >= 0 ? o12 - arg0->unk6C.unk12 : arg0->unk6C.unk12 - o12) < 0x10) {
            return 1;
        }
        return 0;
    }
    arg0->unk6C.unk12 = func_800136E0(arg0->unk6C.unk12, 0, 0x10);
    arg0->unk6C.unk14 = func_800136E0(arg0->unk6C.unk14, 0, 0x10);
    return 0;
}

void func_800A3A2C(OvActor *arg0) {
    s32 n;

    arg0->unk150 = 0;
    arg0->unk164 = 0;
    if (arg0->unk49 != 0xFF) {
        if (func_8007B0D8(arg0, D_800AA9A0) != 0) {
            func_8007EE04(arg0);
        }
        return;
    }
    if (arg0->unk48 == 0) {
        if (func_800A388C(arg0, (OvMuzzle *)D_800AA920) != 0) {
            if (arg0->unk47 == 0) {
                if (func_8002C0F4() < 0xA3E && (func_8002C0F4() < 0x148 || func_8007DEA4(arg0) != 0)) {
                    arg0->unk47 = 6;
                }
            } else {
                if (arg0->unk47 & 1) {
                    n = 0x10;
                    if (((OvBotVars *)&arg0->unk104)->unk104 != 2) {
                        n = 0x20;
                    }
                    func_8007D774(arg0, n | 7, ((OvBotDef *)arg0->unk0)->unk1C, ((OvBotDef *)arg0->unk0)->unk20,
                                  D_800AA920, 1, ((OvBotVars *)&arg0->unk104)->unk110.b,
                                  ((OvBotVars *)&arg0->unk104)->unk110.b + 1);
                    arg0->unk150 = 0xF;
                    arg0->unk152 = 0xB4;
                    arg0->unk153 = 0xA0;
                    arg0->unk154 = 0x8C;
                    arg0->unk164 = 0x80;
                    ((OvBotVars *)&arg0->unk104)->unk110.b ^= 2;
                }
                if (arg0->unk47-- == 0) {
                    arg0->unk48 = 10;
                }
            }
        }
    } else {
        arg0->unk48--;
    }
}

/* AC1 fdat002 func_801C5978 */
void func_800A3BB4(s32 arg0, s32 arg1) {
    Sub801C4C94 vec;

    vec.unk0 = func_80015138(100) - 50;
    vec.unk4 = func_80015138(100) - 50;
    vec.unk2 = 0;
    func_8007B598(arg0, arg1, &vec);
}

s32 func_800A3C14(OvActor *arg0, s32 arg1, ...) {
    s32 d;
    s32 m;

    d = func_8007931C(arg0, 0x7FFFFFFF);
    switch (arg1) {
    case 0x8100:
        return 0;
    case 5:
        switch (arg0->unk4A) {
        case 1:
            m = 6;
            break;
        case 2:
            m = 8;
            break;
        case 3:
            m = 7;
            break;
        case 4:
            m = 5;
            break;
        case 5:
            m = 4;
            break;
        case 6:
            m = 1;
            break;
        case 7:
            m = 3;
            break;
        case 8:
            m = 2;
            break;
        default:
            return 0;
        }
        arg0->unk4A = m;
        break;
    case 1 ... 2:
        if (func_8002C0F4() < 0x2A3E) {
            if (func_8002C0F4() < 0x4000) {
                func_800A3BB4((s32)arg0, 1);
            } else {
                func_800A3BB4((s32)arg0, 6);
            }
        }
        break;
    default:
        if (arg0->unk4B == 1) {
            if (d >= 0x9C5) {
                func_800A3BB4((s32)arg0, 1);
            } else if (d < 1000) {
                func_800A3BB4((s32)arg0, 6);
            } else {
                switch (func_80015138(0x50)) {
                case 0 ... 5:
                    func_800A3BB4((s32)arg0, 1);
                    break;
                case 6 ... 7:
                    func_800A3BB4((s32)arg0, 2);
                    break;
                case 8 ... 9:
                    func_800A3BB4((s32)arg0, 3);
                    break;
                case 10 ... 11:
                    func_800A3BB4((s32)arg0, 4);
                    break;
                case 12 ... 13:
                    func_800A3BB4((s32)arg0, 5);
                    break;
                case 14 ... 15:
                    func_800A3BB4((s32)arg0, 6);
                    break;
                case 16 ... 17:
                    func_800A3BB4((s32)arg0, 7);
                    break;
                case 18 ... 19:
                    func_800A3BB4((s32)arg0, 8);
                    break;
                case 28 ... 31:
                    func_800A3BB4((s32)arg0, 9);
                    break;
                case 32 ... 35:
                    func_800A3BB4((s32)arg0, 10);
                    break;
                }
            }
        }
        break;
    }
    return 0;
}

/* A bot's hit callback (unk64; AC1 fdat002 func_801C5BFC): unless unk168 is set it plays the hit (func_8007B024, 0x28)
   and drops to mode 0; a shot with a kind (unk4) knocks it back (func_8007B38C, scaled by 64) into the reaction
   0x14-0x17 for the hit's side, in mode 0xB with its motion freed. */
void func_800A3E38(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
    OvVec v;
    s32 k;

    if (arg0->unk168 == 0) {
        func_8007B024(arg0, arg1, arg4, 0x28, 0x100);
        arg0->unk45 = 0;
        arg0->unk36 |= 0x10;
    }
    if (arg1->unk4 != 0) {
        switch (((func_8007B38C(arg0, arg1, arg2, arg3, 0xCCC, &v) - 0x200) & 0xFFF) >> 10) {
        case 0:
            k = 0x14;
            break;
        case 1:
            k = 0x16;
            break;
        case 2:
            k = 0x15;
            break;
        case 3:
            k = 0x17;
            break;
        }
        arg0->unk45 = 0xB;
        arg0->unk6C.unk0 = 0xFF;
        arg0->unk36 |= 0x10;
        v.unk0 <<= 6;
        v.unk2 <<= 6;
        v.unk4 <<= 6;
        func_8007D50C(arg0, k, 1, 0x400, &v, func_8007B354(arg0, arg1->unk4), D_8007C088);
    }
}

/* Starts a bot of the second kind (AC1 fdat002 func_801C5D8C): its state, message, attack and hit callbacks, motion
   and muzzle point cleared, active, its strength x4, the clock; tells the message callback 0 and the state callback
   its state, and clears the motion's aim. */
void func_800A3FC0(OvActor *arg0) {
    arg0->unk36 = 2;
    arg0->unk58 = func_800A35A8;
    arg0->unk5C = func_800A3C14;
    arg0->unk60 = func_800A3A2C;
    arg0->unk64 = func_800A3E38;
    arg0->unk6C.unk0 = 0;
    ((OvBotVars *)&arg0->unk104)->unk110.b = 0;
    arg0->unk4B = 1;
    arg0->unk16C *= 4;
    arg0->unk4C = func_80079508();
    if (arg0->unk5C != NULL) {
        arg0->unk5C(arg0, 0);
    }
    if (arg0->unk58 != NULL) {
        arg0->unk58(arg0, arg0->unk4A);
    }
    *(OvVec *)&arg0->unk6C.unk12 = D_8003EA48;
    arg0->unk6C.unk18 = 0;
}

/* Runs the cut's two camera tracks (D_800AA9C4: the eye into D_801EAA28.unk1C, the target into unk24): at a key's end
   the next key, its point relative to a node or a spawn record's actor, set or eased in by >> unk4. */
void func_800A409C(void) {
    OvVec p;
    OvVec d;
    OvVec e;
    OvCamKey *k;
    OvActor *a;
    OvNode *n;
    OvVec *c;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (--D_800AAAC4[i] <= 0) {
            k = &D_800AA9C4[i][++D_800AAACC[i]];
            D_800AAAC4[i] = k->unk6;
            if (k->unk6 == -1) {
                continue;
            }
        } else {
            k = &D_800AA9C4[i][D_800AAACC[i]];
        }
        if (k->unk0 != 0) {
            p = k->unk8;
            switch (k->unk1) {
            case 0:
                break;
            case 1:
                n = &D_801E49D8[k->unk2];
                p.unk0 += n->unk0;
                p.unk2 += n->unk2;
                p.unk4 += n->unk4;
                break;
            case 2:
                a = &D_801E65E8.unkC60[D_801E65E8.unk160[k->unk2].unk1];
                p.unk0 += a->unk8.unk0;
                p.unk2 += a->unk8.unk2;
                p.unk4 += a->unk8.unk4;
                break;
            }
            if (i == 0) {
                c = &D_801EAA28.unk1C;
            } else {
                c = &D_801EAA28.unk24;
            }
            switch (k->unk0) {
            case 0:
                break;
            case 1:
                *c = p;
                break;
            case 2:
                d.unk0 = p.unk0 - c->unk0;
                d.unk2 = p.unk2 - c->unk2;
                d.unk4 = p.unk4 - c->unk4;
                c->unk0 += d.unk0 >> k->unk4;
                c->unk2 += d.unk2 >> k->unk4;
                c->unk4 += d.unk4 >> k->unk4;
                break;
            }
        }
    }
}

/* The player's mount's step as fdat015 func_800A1600 (AC1 fdat004 func_801C5EA8) on path D_800AAAD4; dropping the player
   also stops the camera tracks (D_800AABB4, run by func_800A409C while set) and clears two camera flags. */
void func_800A4378(OvActor *arg0) {
    OvVec v;
    OvRideStep *st;
    OvRideStep *prev;
    OvTarget *t;
    s32 spd;
    s16 clb;
    s32 q;

    if (arg0->unk49 != 0xFF) {
        t = func_8007302C(1);
        if (t != NULL) {
            arg0->unk2E = t->unkC.unk2;
        } else {
            arg0->unk2E = 0x7FFF;
        }
        arg0->unk8.unk2 += 50;
        if (arg0->unk8.unk2 >= (s16)arg0->unk2C) {
            arg0->unk49 = 0;
        }
        if (func_8007B0D8(arg0, &D_800AABB8) != 0) {
            func_8007EE04(arg0);
        }
        return;
    }
    if ((u16)arg0->unk4C == 0) {
        arg0->unk4B++;
        st = &D_800AAAD4[arg0->unk4B];
        arg0->unk4C = st->unk8;
        if (st->unkB != 0xFF) {
            func_80058B1C(0, 0, D_800AABDC[st->unkB]);
        }
        if (st->unkE != 0) {
            func_80053320(st->unkE, 0, 0x7F, 0x7F, 0);
        }
    } else {
        st = &D_800AAAD4[arg0->unk4B];
    }
    func_80014AE8(arg0->unk10.unk2, &v);
    prev = st - 1;
    spd = (prev->unk4 - st->unk4) * (u16)arg0->unk4C / st->unk8 + st->unk4;
    arg0->unk8.unk0 += (v.unk0 * spd) >> 12;
    arg0->unk8.unk4 += (v.unk4 * spd) >> 12;
    q = (prev->unk2 - st->unk2) * (u16)arg0->unk4C / st->unk8;
    clb = st->unk2 + q;
    arg0->unk8.unk2 += clb;
    arg0->unk10.unk6 = func_8007438C(arg0->unk10.unk6, &arg0->unk8);
    func_80052D88(0xB5, D_801E65E8.unk43E8 + 0x1000, &arg0->unk8,
                  (prev->unkC - st->unkC) * (u16)arg0->unk4C / st->unk8 + st->unkC, 13000, 14000,
                  (prev->unkD - st->unkD) * (u16)arg0->unk4C / st->unk8 + st->unkD);
    D_801E65E8.unk43F0 = 1;
    t = func_8007ABF0(arg0, 0x1800);
    if (t != NULL) {
        arg0->unk2C = t->unkC.unk2;
        arg0->unk30 = t->unk4 - D_801CFAB0;
    } else {
        arg0->unk2C = 0x7FFF;
        arg0->unk30 = -1;
    }
    D_801EA9D8 = 0;
    switch (st->unkF) {
    case 0:
        func_80054AC8(&arg0->unk6C, 0, 0, 0);
        func_80054DD4(&arg0->unk6C);
        break;
    case 1:
        func_80054AC8(&arg0->unk6C, 1, 1, 0);
        func_80054DD4(&arg0->unk6C);
        break;
    case 2:
        func_80054AC8(&arg0->unk6C, 1, -1, 0);
        func_80054DD4(&arg0->unk6C);
        break;
    case 3:
        func_80054AC8(&arg0->unk6C, 2, 1, 0);
        func_80054DD4(&arg0->unk6C);
        if (func_80054D24(&arg0->unk6C) == 0) {
            func_80053320(0xB6, D_801EA9D0 + 0x1100, 0x7F, 0x7F, 0);
        }
        break;
    case 4:
        func_80054AC8(&arg0->unk6C, 2, -1, 0);
        func_80054DD4(&arg0->unk6C);
        if (func_80054D24(&arg0->unk6C) == 0) {
            func_80053320(0xB6, D_801EA9D0 + 0x1100, 0x7F, 0x7F, 0);
        }
        break;
    }
    switch (st->unkA) {
    case 0:
        D_801E65E8.unkC60[0].unk8.unk0 = arg0->unk8.unk0;
        *(s16 *)&arg0->unk110 = D_801E65E8.unkC60[0].unk8.unk2 = arg0->unk8.unk2;
        D_801E65E8.unkC60[0].unk8.unk4 = arg0->unk8.unk4;
        D_801E65E8.unkC60[0].unk10.unk6 = arg0->unk10.unk6;
        break;
    case 1:
        D_801E65E8.unkC60[0].unk8.unk0 = arg0->unk8.unk0;
        D_801E65E8.unkC60[0].unk8.unk4 = arg0->unk8.unk4;
        D_801E65E8.unkC60[0].unk32 = 0;
        D_801E65E8.unkC60[0].unk36 = 1;
        arg0->unkD4.unk2 += 0x100;
        D_801E65E8.unkC60[0].unk8.unk2 = *(s16 *)&arg0->unk110 += arg0->unkD4.unk2 >> 6;
        break;
    case 2:
        D_800AABB4 = 0;
        D_801E65E8.unkC60[0].unk4A = 0x4B;
        D_800A0DB0.unkC &= ~0x2400;
        D_801EAA28.unk8 &= 0xFFFC;
        D_801E65E8.unkC60[0].unkD4 = arg0->unkD4;
        D_800A0DB0.unk12 = 0xFFFE;
        break;
    case 9:
        if (arg0->unk8.unk0 > 32000 || arg0->unk8.unk0 < -32000 || arg0->unk8.unk4 > 32000 ||
            arg0->unk8.unk4 < -32000) {
            func_8007EE04(arg0);
        }
        break;
    }
    arg0->unk4C--;
    if (D_800AABB4 != 0) {
        func_800A409C();
    }
}

/* A hit callback: while D_800A0DC2 is 0xFFFF the damage only adds up (unk168); otherwise an actor at full strength
   takes the hit (func_8007B024, 0xC8) and drops to mode 0. */
void func_800A48EC(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (D_800A0DC2 == 0xFFFF) {
        arg0->unk168 += arg4;
        return;
    }
    if (arg0->unk168 == 0) {
        func_8007B024(arg0, arg1, arg4, 0xC8, -1);
        arg0->unk45 = 0;
        arg0->unk36 |= 0x10;
    }
}

/* The player's mount start as fdat015 func_800A1BD0 (AC1 fdat004 func_801C6528), the camera flags 3. */
void func_800A4964(OvActor *arg0) {
    arg0->unk36 = 1;
    arg0->unk60 = func_800A4378;
    arg0->unk58 = NULL;
    arg0->unk5C = NULL;
    arg0->unk64 = func_800A48EC;
    arg0->unk4B = 0;
    arg0->unk4C = 0;
    func_80054AC8(&arg0->unk6C, 0, 0, 0);
    ((OvRec *)arg0->unk0)->unk14 |= 0x80;
    D_801E65E8.unkC60[0].unk32 = 1;
    D_801E65E8.unkC60[0].unk4A = 0;
    D_801E65E8.unkC60[0].unk10.unk2 = arg0->unk10.unk2;
    D_800A0DB0.unk12 = 0xFFFF;
    D_800A0DB0.unkC |= 0x2400;
    D_801EAA28.unk8 |= 3;
    D_801EAA28.unk1C = D_801E65E8.unkC60[0].unk8;
    arg0->unkD4 = D_8003EA48;
}

/* A zone's task step: hands its box (the position plus the corners x256) and its settings to func_800537D4. */
void func_800A4A70(OvZone *arg0) {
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
void func_800A4B50(OvZone *arg0) {
    OvLift *task;

    task = func_8007927C(0);
    arg0->unk14 = task;
    task->unk0 = func_800A4A70;
}

/* A box trigger's step: its box from the centre and corners; while the battle runs (D_800A0DC2 not 0xFFFF) the player
   inside it sets the player's bit (box 0 also D_800AAC84), and while D_800AAC84 holds, boxes 1 and 2 are kept in the
   player record. Box 1 also tells every other actor with flag 0x100 that is outside it (message 8 with the box). */
void func_800A4B88(OvTrigBox *arg0) {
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
                D_800AAC84 = 1;
            }
        } else if (arg0->unk28 == 0) {
            D_800AAC84 = 0;
        }
        if (D_800AAC84 != 0) {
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

/* Starts a zone's task (kind 0) with its step. */
void func_800A4ED4(OvZone *arg0) {
    OvLift *task;

    task = func_8007927C(0);
    arg0->unk14 = task;
    task->unk0 = func_800A4B88;
}

void func_800A4F0C(void) {
}

void func_800A4F14(void) {
    func_8005CCF0(0x170, 0, 0x10, 0x80, 1, 1, 1);
}

/* Once (D_800AABFC), on message 0: plays message 0x9E (func_80058B1C) and calls func_80052490(0x100). */
void func_800A4F50(s32 arg0) {
    if (arg0 == 0 && D_800AABFC == 0) {
        func_80058B1C(0, 0xC8, 0x9E);
        func_80052490(0x100);
        D_800AABFC = 1;
    }
}

/* fdat065's arena script: unless flags 0x381 are set, while the player lives: func_80090FF4 with a frame count up to
   0x1000; starts the battle when D_800A0DC2 is 0xFFFE and holds it again on D_800AAC08; counts the spawn records 4-63
   still in play: with fewer than eight, message 0x5D and the four records D_800AABEC restarted (once); with none, 30
   frames later message 0x99 and func_80052490(0x80). */
void func_800A4FA0(void) {
    OvSpawn *r;
    OvStage *st;
    s32 n;
    s32 i;
    s32 j;

    st = &D_800A0DB0;
    if (!(st->unkC & 0x381) && D_801E65E8.unkC60[0].unk168 != 0) {
        if (D_800AAC0C < 0x1000) {
            func_80090FF4(D_800AAC0C++);
        }
        if (st->unk12 == 0xFFFE) {
            st->unk12 = 0;
            D_801BA72C[0] = 1;
        }
        if (D_800AAC08 != 0) {
            D_801BA72C[0] = 0;
            st->unk12 = 0xFFFF;
            D_800AAC08 = 0;
            st->unkC |= 0x2400;
        }
        if (D_800AAC00 == 0) {
            r = &D_801E65E8.unk160[4];
            n = 0;
            for (i = 0x3B; i != -1; i--) {
                if (r->unk4[3] != -1 && r->unk0 != 3) {
                    n++;
                }
                r++;
            }
            if (n == 0) {
                D_800AAC00 = 1;
            } else if (n < 8 && D_800AAC04 == 0) {
                func_80058B1C(0, 0, 0x5D);
                for (j = 0; j < 4; j++) {
                    func_8007ECEC(&D_801E65E8.unk160[D_800AABEC[j]]);
                }
                D_800AAC04 = 1;
            }
        }
        if (D_800AAC00 > 0) {
            if (D_800AAC00 == 30) {
                func_80058B1C(0, 0xC8, 0x99);
                func_80052490(0x80);
                D_800AAC00 = -2;
            }
            D_800AAC00++;
        }
    }
}

/* The actor's per-frame sound: its def's unk3A while no hit mark shows, else unk3B at the bank's 0x1000. */
void func_800A5194(OvActor *arg0) {
    if (!(arg0->unk150 & 0xF)) {
        func_80052F78(arg0->unk110->unk3A, &arg0->unk8, 0x64, -0x50);
        return;
    }
    func_80052D88(arg0->unk110->unk3B, D_801EA9D0 + 0x1000, &arg0->unk8, 0x64, 0x1F40, 0x2710, -0x30);
}

void func_800A5214(OvActor *arg0, OvDef *arg1) {
    arg0->unk150 &= 0xFFF0;
    arg0->unk164 &= ~arg1->unk38;
}

void func_800A523C(OvActor *arg0, OvDef *arg1) {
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

void func_800A52AC(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 ^= 1 << arg1->unk2D;
}

void func_800A52C8(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 &= ~(1 << arg1->unk2D);
}

void func_800A52E8(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 |= 1 << arg1->unk6;
}

void func_800A5304(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 ^= 1 << arg1->unk6;
}

void func_800A5320(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 &= ~(1 << arg1->unk6);
}

void func_800A5340(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 ^= 1 << arg1->unk9;
}

void func_800A535C(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 &= ~(1 << arg1->unk9);
}

void func_800A537C(OvActor *arg0, s32 arg1) {
    if (arg0->unk46 != 0xB0) {
        func_80053FEC(&arg0->unk6C, &arg0->unkD4);
        arg0->unkD4.unk2 = 0;
        arg0->unkD4.unk0 <<= 7;
        arg0->unkD4.unk4 <<= 7;
    }
    arg0->unk164 = 0;
    func_8007D160(arg0, arg1, 1, 0x200, &arg0->unkD4, func_800A589C);
    arg0->unk45 = 0x41;
    arg0->unk4A = 0x41;
}

void func_800A5414(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, u16 *arg4) {
    OvVec v;
    s32 unused[2];
    OvVec r;
    OvVec out;
    OvVec w;
    s32 x;
    s32 z;
    s32 n;

    func_8007C104(arg0, 0x10, func_800A55C8);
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

void func_800A55C8(OvActor *arg0) {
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

void func_800A589C(OvActor *arg0) {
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
            func_800A5194(arg0);
            func_800A523C(arg0, def);
            goto low;
        }
    }
rise:
    t = arg0->unkD4.unk2 + 0x100;
    arg0->unkD4.unk2 = t;
    if ((s16)t >= 0x2581) {
        arg0->unkD4.unk2 = 0x2580;
    }
    func_800A5214(arg0, def);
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

void func_800A5B84(OvActor *arg0) {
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
    func_800A5194(arg0);
    func_800A523C(arg0, def);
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

void func_800A5E88(OvActor *arg0, OvDef *arg1, OvBurst *arg2) {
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
void func_800A616C(OvActor *arg0) {
    OvDef *def;
    u32 f;
    s32 m;

    def = arg0->unk110;
    func_8007BBAC(arg0);
    if ((u32)((u16)arg0->unk6C.unkA - 3) < 9) {
        func_800A5194(arg0);
        func_800A523C(arg0, def);
    } else {
        func_800A5214(arg0, def);
    }
    f = (u16)arg0->unk6C.unkA;
    if (f < 0x15) {
        if ((s16)f == 8) {
            func_80052F78(def->unk4A, &arg0->unk8, 0x78, 0);
        }
        func_800A52AC(arg0, def);
    } else {
        func_800A52C8(arg0, def);
    }
    m = arg0->unk6C.unkA;
    if (def->unk46 < m && m < def->unk47) {
        func_800A5E88(arg0, def, &def->unk3C);
    } else if (m == def->unk46) {
        func_8007A1BC(arg0, &arg0->unk114, def->unk2C, def->unk2D, 2, 0, 1);
    } else if (m >= def->unk47) {
        if (arg0->unk4A != 0) {
            arg0->unk6C.unk2 = 1;
            arg0->unk36 &= 0xFFEF;
            func_800A52C8(arg0, def);
            func_800A5214(arg0, def);
        }
    }
    if (func_80055190(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

void func_800A632C(OvActor *arg0) {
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
        func_800A523C(arg0, def);
    } else {
        t = arg0->unkD4.unk2 + 0x100;
        arg0->unkD4.unk2 = t;
        if ((s16)t >= 0x2581) {
            arg0->unkD4.unk2 = 0x2580;
        }
        func_800A5214(arg0, def);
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
        func_800A52AC(arg0, def);
    } else {
        func_800A52C8(arg0, def);
        func_800A5214(arg0, def);
    }
    m = arg0->unk6C.unkA;
    if (def->unk48 < m && m < def->unk49) {
        b = def->unk3C;
        b.unk2 *= 4;
        func_800A5E88(arg0, def, &b);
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
void func_800A660C(OvActor *arg0) {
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
s32 func_800A6710(OvNode *arg0, s32 arg1) {
    if (arg0->unk28 == arg1) {
        return 1;
    }
    if (arg0->unk29 == arg1) {
        return 1;
    }
    if (*(u16 *)&arg0->unk28 == 0) {
        return 0;
    }
    if (arg0->unk28 != 0 && func_800A6710(&D_801E49D8[arg0->unk28], arg1)) {
        return 1;
    }
    if (arg0->unk29 != 0 && func_800A6710(&D_801E49D8[arg0->unk29], arg1)) {
        return 1;
    }
    return 0;
}

/* Depth of node arg1 below this node through its two links, counting from arg2; 9999 when unreachable. */
s32 func_800A67E0(OvNode *arg0, s32 arg1, s32 arg2) {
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
        a = func_800A67E0(&D_801E49D8[arg0->unk28], arg1, arg2);
    } else {
        a = 9999;
    }
    if (arg0->unk29 != 0) {
        b = func_800A67E0(&D_801E49D8[arg0->unk29], arg1, arg2);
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
void func_800A68EC(OvActor *arg0, s32 arg1, u32 *arg2) {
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
            (i == arg1 || func_800A6710(m, arg1))) {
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

s32 func_800A6AB4(OvActor *arg0) {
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
        func_800A68EC(arg0, arg0->unk12C, bits);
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

void func_800A6E54(OvActor *arg0, s32 arg1) {
    if (arg0->unk12E == -1) {
        func_8007B598(arg0, arg1, &D_8003EA48);
    } else {
        func_8007B6FC(arg0, arg1, &D_801E49D8[arg0->unk12E]);
    }
}

/* Steers to node unk12E when one is set, else func_8007B684 (arg2 passed through). */
void func_800A6EB0(OvActor *arg0, s32 arg1, OvVec *arg2) {
    if (arg0->unk12E == -1) {
        func_8007B684(arg0, arg1, arg2);
    } else {
        func_8007B6FC(arg0, arg1, &D_801E49D8[arg0->unk12E]);
    }
}

/* Steers to node unk12E when one is set, else func_8007B598 (arg2 passed through). */
void func_800A6F08(OvActor *arg0, s32 arg1, OvVec *arg2) {
    if (arg0->unk12E == -1) {
        func_8007B598(arg0, arg1, arg2);
    } else {
        func_8007B6FC(arg0, arg1, &D_801E49D8[arg0->unk12E]);
    }
}

void func_800A6F60(OvActor *arg0, u32 arg1) {
    OvVec v;

    if (arg1 < 9) {
        if (arg0->unk46 == 0xB0) {
            func_800A6E54(arg0, 0x38);
            return;
        }
        if (arg0->unk46 == 0xC0) {
            v.unk4 = 0;
            v.unk0 = 0;
            v.unk2 = 0x7FFF;
            func_800A6EB0(arg0, 0x41, &v);
            return;
        }
        v.unk0 = func_80015138(0x1F4) - 0xFA;
        v.unk4 = func_80015138(0x1F4) - 0xFA;
        v.unk2 = 0;
        func_800A6F08(arg0, arg1, &v);
        return;
    }
    if ((u32)(arg1 - 0x30) < 8) {
        if (arg0->unk46 == 0xC0) {
            v.unk4 = 0;
            v.unk0 = 0;
            v.unk2 = 0x7FFF;
            func_800A6EB0(arg0, 0x41, &v);
            return;
        }
        func_800A6E54(arg0, arg1);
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
                func_800A6EB0(arg0, arg1, &v);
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
            func_800A6EB0(arg0, 0x40, &v);
        }
    }
}

s32 func_800A719C(OvActor *arg0, s32 arg1, ...) {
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
            x = func_800A67E0(&D_801E46D8.unk300[n->unk28], arg0->unk12C, 0);
            if (func_800A67E0(&D_801E46D8.unk300[n->unk29], arg0->unk12C, 0) >= x) {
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
        if (arg0->unk106 != 0 && func_800A6AB4(arg0) != 0) {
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
            func_800A6F60(arg0, k[def->unk397]);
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

s32 func_800A76F8(OvActor *arg0, OvAttack *arg1, s32 arg2, s32 arg3) {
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

void func_800A7980(OvActor *arg0, OvAttack *arg1) {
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
    hit = func_800A76F8(arg0, arg1, 0, t->unk0);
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
                        func_800A5414(arg0, 0, 0, 0x100, (u16 *)&arg0->unkD4);
                    }
                }
                switch (arg1->unk2 & 0xF) {
                default:
                    goto shot;
                case 0:
                    func_8008C038(arg0, &arg1->unk22, seg, &seg[1], t->unk0, arg1->unk12, 7, D_800AAC10, 0x14, 3, 0x78,
                                  D_800AAC14, D_800AAC18, 0, 4);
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
                    func_8008C038(arg0, &arg1->unk22, seg, &seg[1], t->unk0, arg1->unk12, 7, D_800AAC1C, 0x14, 3, 0x78,
                                  D_800AAC20, D_800AAC24, 0, 4);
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

void func_800A815C(OvActor *arg0, OvAttack *arg1) {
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
    hit = func_800A76F8(arg0, arg1, 0, spd);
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

void func_800A8500(OvActor *arg0, OvAttack *arg1) {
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
            func_800A76F8(arg0, arg1, 0, 0);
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
s32 func_800A8870(OvActor *arg0, OvVec *arg1) {
    s32 dx;
    s32 dy;
    s32 dz;

    dx = arg1->unk0 - arg0->unk8.unk0;
    dy = arg1->unk2 - arg0->unk8.unk2;
    dz = arg1->unk4 - arg0->unk8.unk4;
    return abs(dx) + abs(dy) + abs(dz);
}

void func_800A88C4(OvActor *arg0) {
    OvPoint pts[3];
    OvPoint *p;
    s32 i;

    if (func_8005C5A0(arg0->unk68, arg0->unk8.unk6 + 0x80, &arg0->unk8, &arg0->unk10, 2, pts) != 0) {
        for (i = 2, p = pts; i != 0; i--, p++) {
            func_8008D0C4(0, &p->unk4, 0x29, 0x14, (func_8002C0F4() & 1) + 3, D_800AAC28, D_800A0DC6, D_800AAC30, D_800AAC34)->unk16 = 0x50;
        }
    }
}

s32 func_800A89A0(OvActor *arg0) {
    OvDef *def;

    def = arg0->unk110;
    func_800A88C4(arg0);
    return func_8007B0D8(arg0, &D_800AAC3C[def->unk4B]);
}

void func_800A89F8(OvActor *arg0) {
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
        if (func_800A89A0(arg0) != 0) {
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
            func_800A815C(arg0, a);
            break;
        case 1:
            func_800A8500(arg0, a);
            break;
        case 2:
            func_800A7980(arg0, a);
            break;
        }
    }
}

void func_800A8E54(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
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
            func_8007CD04(arg0, arg0->unk13D, 1, &arg0->unkD4, func_800A660C);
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
            func_8007D4BC(arg0, k, 0x400, &arg0->unkD4, func_8007B354(arg0, arg1->unk4), func_800A589C);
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

void func_800A9194(OvActor *arg0) {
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

void func_800A9230(OvActor *arg0) {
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
s32 func_800A9368(OvActor *arg0) {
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

void func_800A9490(OvActor *arg0, s32 arg1) {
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
            func_800A537C(arg0, 0x1A);
            return;
        case 3:
        case 4:
        case 0x34:
            func_800A537C(arg0, 0x20);
            return;
        case 5:
        case 6:
        case 0x35:
            func_800A537C(arg0, 0x21);
            return;
        case 0xE:
        case 0xF:
        case 0x31:
            func_800A537C(arg0, 0x1B);
            return;
        case 0x10:
        case 0x11:
        case 0x36:
            func_800A537C(arg0, 0x22);
            return;
        case 0x12:
        case 0x13:
        case 0x37:
            func_800A537C(arg0, 0x23);
            return;
        case 8:
        case 9:
        case 0x32:
            func_800A537C(arg0, 0x1C);
            return;
        case 0xB:
        case 0xC:
        case 0x33:
            func_800A537C(arg0, 0x1D);
            return;
        case 0x2D:
        case 0x2E:
            arg0->unk36 &= 0xFFEF;
            func_800A537C(arg0, 0x18);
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
                func_8007C290(arg0, 2, 1, 0, 2, def->unk1, func_800A9230);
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
            if (func_800A9368(arg0) != 0) {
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
                func_8007C290(arg0, 4, 1, 0, 2, def->unk1, func_800A9230);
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
            if (func_800A9368(arg0) != 0) {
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
                func_8007C290(arg0, 6, 1, 0, 2, def->unk1, func_800A9230);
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
            if (func_800A9368(arg0) != 0) {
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
                func_8007C290(arg0, 0xF, 1, 0, 2, def->unk1, func_800A9230);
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
            if (func_800A9368(arg0) != 0) {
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
                func_8007C290(arg0, 0x11, 1, 0, 2, def->unk1, func_800A9230);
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
            if (func_800A9368(arg0) != 0) {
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
                func_8007C290(arg0, 0x13, 1, 0, 2, def->unk1, func_800A9230);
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
            if (func_800A9368(arg0) != 0) {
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
                func_8007C290(arg0, 9, 1, 0, 2, def->unk1, func_800A9230);
            } else {
                func_8007C290(arg0, 8, 1, 0, 0, NULL, D_8007BCBC);
            }
            break;
        default:
            if (func_800A9368(arg0) != 0) {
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
                func_8007C290(arg0, 0xC, 1, 0, 2, def->unk1, func_800A9230);
            } else {
                func_8007C290(arg0, 0xB, 1, 0, 0, NULL, D_8007BCBC);
            }
            break;
        default:
            if (func_800A9368(arg0) != 0) {
                func_8007C290(arg0, 0xB, 1, 0, 0, NULL, D_8007BCBC);
                arg0->unk6C.unkE = def->unk22;
                break;
            }
            break;
        }
        break;
    case 0:
        if (func_800A9368(arg0) != 0) {
            func_8007C134(arg0, 0, 1, D_8007BBFC);
            arg0->unk6C.unkE = def->unk22;
            break;
        }
        break;
    case 0x40:
        if (arg0->unk46 != 0xC0) {
            if (func_800A9368(arg0) != 0) {
                if (arg0->unk6C.unk0 == 0x38) {
                    func_8007C62C(arg0, 0x16, 1, 0xFF, def->unkD, D_8007BCBC);
                    goto slow;
                }
                func_8007C62C(arg0, 0x16, 1, 0xFF, def->unkD, D_8007BCBC);
            }
        } else {
        stagger:
            func_8007D160(arg0, 0x19, 1, def->unk22, &arg0->unkD4, func_800A589C);
        }
        break;
    case 0x41:
        func_8007D160(arg0, 0x1A, 1, def->unk22, &arg0->unkD4, func_800A589C);
        break;
    case 0x42:
        func_8007D160(arg0, 0x20, 1, def->unk22, &arg0->unkD4, func_800A589C);
        break;
    case 0x43:
        func_8007D160(arg0, 0x21, 1, def->unk22, &arg0->unkD4, func_800A589C);
        break;
    case 0x44:
        func_8007D160(arg0, 0x1B, 1, def->unk22, &arg0->unkD4, func_800A589C);
        break;
    case 0x45:
        func_8007D160(arg0, 0x22, 1, def->unk22, &arg0->unkD4, func_800A589C);
        break;
    case 0x46:
        func_8007D160(arg0, 0x23, 1, def->unk22, &arg0->unkD4, func_800A589C);
        break;
    case 0x47:
        func_8007D160(arg0, 0x1C, 1, def->unk22, &arg0->unkD4, func_800A589C);
        break;
    case 0x48:
        func_8007D160(arg0, 0x1D, 1, def->unk22, &arg0->unkD4, func_800A589C);
        break;
    case 0x4B:
        func_8007D160(arg0, 0x18, 1, def->unk22, &arg0->unkD4, func_800A589C);
        break;
    case 0x60:
        func_800A5214(arg0, def);
        if (arg0->unk6C.unk0 != 0x17) {
            arg0->unk164 = 0;
            arg0->unk150 = 0;
            func_80052F78(0xE, &arg0->unk8, 60, 0);
        }
        switch (k) {
        case 1:
            func_8007C290(arg0, 2, 1, 0, 2, def->unk1, func_800A9230);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 2:
            func_8007C290(arg0, 4, 1, 0, 2, def->unk1, func_800A9230);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 3:
            func_8007C290(arg0, 6, 1, 0, 2, def->unk1, func_800A9230);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 6:
            func_8007C290(arg0, 0xF, 1, 0, 2, def->unk1, func_800A9230);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 7:
            func_8007C290(arg0, 0x11, 1, 0, 2, def->unk1, func_800A9230);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 8:
            func_8007C290(arg0, 0x13, 1, 0, 2, def->unk1, func_800A9230);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 4:
            func_8007C290(arg0, 9, 1, 0, 2, def->unk1, func_800A9230);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 5:
            func_8007C290(arg0, 0xC, 1, 0, 2, def->unk1, func_800A9230);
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
        func_800A5214(arg0, def);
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
        func_8007CEBC(arg0, 0x30, 1, def->unk22, &arg0->unkD4, func_800A5B84);
        break;
    case 0x31:
        func_8007CEBC(arg0, 0x34, 1, def->unk22, &arg0->unkD4, func_800A5B84);
        break;
    case 0x32:
        func_8007CEBC(arg0, 0x35, 1, def->unk22, &arg0->unkD4, func_800A5B84);
        break;
    case 0x35:
        func_8007CEBC(arg0, 0x31, 1, def->unk22, &arg0->unkD4, func_800A5B84);
        break;
    case 0x37:
        func_8007CEBC(arg0, 0x37, 1, def->unk22, &arg0->unkD4, func_800A5B84);
        break;
    case 0x33:
        func_8007CEBC(arg0, 0x32, 1, def->unk22, &arg0->unkD4, func_800A5B84);
        break;
    case 0x34:
        func_8007CEBC(arg0, 0x33, 1, def->unk22, &arg0->unkD4, func_800A5B84);
        break;
    case 0x36:
        func_8007CEBC(arg0, 0x36, 1, def->unk22, &arg0->unkD4, func_800A5B84);
        break;
    case 0x38:
        if ((arg0->unkD4.unk0 >= 0 ? arg0->unkD4.unk0 : -arg0->unkD4.unk0) >= 21
            || (arg0->unkD4.unk4 >= 0 ? arg0->unkD4.unk4 : -arg0->unkD4.unk4) >= 21) {
            r = -func_8002A4B4(arg0->unkD4.unk0, arg0->unkD4.unk4);
            r = r - arg0->unk10.unk2 + 0x100;
            switch (r >> 9 & 7) {
            case 0:
                func_8007CEBC(arg0, 0x31, 1, def->unk22, &arg0->unkD4, func_800A5B84);
                break;
            case 1:
                func_8007CEBC(arg0, 0x37, 1, def->unk22, &arg0->unkD4, func_800A5B84);
                break;
            case 2:
                func_8007CEBC(arg0, 0x33, 1, def->unk22, &arg0->unkD4, func_800A5B84);
                break;
            case 3:
                func_8007CEBC(arg0, 0x35, 1, def->unk22, &arg0->unkD4, func_800A5B84);
                break;
            case 4:
                func_8007CEBC(arg0, 0x30, 1, def->unk22, &arg0->unkD4, func_800A5B84);
                break;
            case 5:
                func_8007CEBC(arg0, 0x34, 1, def->unk22, &arg0->unkD4, func_800A5B84);
                break;
            case 6:
                func_8007CEBC(arg0, 0x32, 1, def->unk22, &arg0->unkD4, func_800A5B84);
                break;
            case 7:
                func_8007CEBC(arg0, 0x36, 1, def->unk22, &arg0->unkD4, func_800A5B84);
                break;
            }
            break;
        }
        func_8007C134(arg0, 0, 1, D_8007BBFC);
        func_800A5214(arg0, def);
        arg0->unk6C.unkE = def->unk22;
        break;
    case 0x20:
        if (arg0->unk6C.unk0 == 0x38 && func_80054D24(&arg0->unk6C) != 0) {
            arg0->unk36 &= 0xFFEF;
        }
        func_8007C290(arg0, 0x38, 1, 0, 0, NULL, func_800A616C);
    slow:
        arg0->unk6C.unkE = 0x400;
        break;
    case 0x21:
        if (arg0->unk6C.unk0 == 0x2F && func_80054D24(&arg0->unk6C) != 0) {
            arg0->unk36 &= 0xFFEF;
        }
        func_8007D160(arg0, 0x2F, 1, 0x400, &arg0->unkD4, func_800A632C);
        break;
    case 0x22:
        if ((u32)(arg0->unk6C.unk0 - 0x2D) >= 2) {
            arg0->unkD4 = D_8003EA48;
        }
        func_8007CD04(arg0, arg0->unk13D, 1, &arg0->unkD4, func_800A660C);
        break;
    case 0x23:
        if (arg0->unk6C.unkC < 0) {
            if (func_80054D24(&arg0->unk6C) != 0) {
                arg0->unk36 &= 0xFFEF;
            }
            func_8007CD04(arg0, arg0->unk13D, -1, &arg0->unkD4, func_800A660C);
        } else {
            func_8007CD04(arg0, arg0->unk13D, 1, &arg0->unkD4, func_800A660C);
            arg0->unk6C.unkC = -1;
            arg0->unk6C.unk6 = arg0->unk28;
            arg0->unk6C.unk8 = arg0->unk2A;
        }
        break;
    case 0x80:
        func_8007D50C(arg0, arg0->unk6C.unk0, 1, 0x400, &arg0->unkD4, -1, D_8007C088);
        break;
    case 0x81:
        func_8007D4BC(arg0, arg0->unk6C.unk0, 0x400, &arg0->unkD4, -1, func_800A589C);
        break;
    }
    if (!(arg0->unk36 & 0x10)) {
        arg0->unk45 = arg1;
    }
}

void func_800AA7F4(OvActor *arg0) {
    arg0->unk58 = func_800A9490;
    arg0->unk5C = func_800A719C;
    arg0->unk60 = func_800A89F8;
    arg0->unk64 = func_800A8E54;
    func_800A9194(arg0);
}
