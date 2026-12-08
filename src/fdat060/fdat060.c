#include "fdat060.h"

/* A plain step: turns (func_8007BBAC), then the state callback once the move is done. */
void func_800A1820(OvActor *arg0) {
    func_8007BBAC(arg0);
    if (func_80055138(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

/* A spin step: runs the motion (func_80054DD4), counts its frames (unk2) down to the state callback, and speeds the spin
   (unkD4.unk0) up by unkD4.unk2. */
void func_800A1874(OvActor *arg0) {
    func_80054DD4(&arg0->unk6C);
    if (--arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
    arg0->unkD4.unk0 += arg0->unkD4.unk2;
}

/* Spins one way (at most 0x18 a frame). */
void func_800A18E8(OvActor *arg0) {
    func_800A1874(arg0);
    if (arg0->unkD4.unk0 > 0x18) {
        arg0->unkD4.unk0 = 0x18;
    }
    arg0->unk10.unk2 += arg0->unkD4.unk0;
}

/* Spins the other way (at most 0x18 a frame). */
void func_800A1938(OvActor *arg0) {
    func_800A1874(arg0);
    if (arg0->unkD4.unk0 < -0x18) {
        arg0->unkD4.unk0 = -0x18;
    }
    arg0->unk10.unk2 += arg0->unkD4.unk0;
}

INCLUDE_RODATA("asm/USA/fdat060/nonmatchings/fdat060", D_800A0DD0);

/* The second bot kind's landing step (as func_800A1F80): landing modes 2-6 restart motion 7, 13-17 motion 0x12, 9 and
   11 motion 0; 7 and 18 restart while the motion runs; 19 stops it. Always 1. */
s32 func_800A1988(OvActor *arg0) {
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

/* The second bot kind's motion-end step (as func_800A1AA0, its shot D_800A9F68). */
void func_800A1AA0(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    switch (arg0->unk6C.unk0) {
    case 2:
    case 4:
    case 6:
    case 9:
    case 11:
    case 13:
    case 15:
    case 17:
        func_8007C290(arg0, arg1, 1, 1, 0, NULL, func_800A1820);
        arg0->unk6C.unkE = 0x100;
        return;
    }
    if (arg0->unk6C.unk0 == arg2) {
        if (func_80054C04(&arg0->unk6C) != 0) {
            func_8007C290(arg0, arg1, 1, 0, 2, D_800A9F68, func_800A1820);
            return;
        }
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A1820);
        return;
    }
    if (arg0->unk6C.unk0 == arg3 || arg0->unk6C.unk0 == arg4) {
        if (func_80054C04(&arg0->unk6C) != 0) {
            func_8007C290(arg0, arg1, 1, 0, 2, D_800A9F68, func_800A1820);
            return;
        }
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A1820);
        return;
    }
    if (func_800A1988(arg0) != 0) {
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A1820);
        arg0->unk6C.unkE = 0x100;
    }
}

/* The second bot kind's state callback (as func_800A1C24, with its motions two lower from 6 on and strafe motion 0x13). */
void func_800A1C24(OvActor *arg0, s32 arg1) {
    s32 m;

    m = arg1;
    if (arg0->unk36 & 0x10) {
        m = arg0->unk45;
    }
    func_8007E238(arg0);
    switch (m) {
    case 1:
        func_800A1AA0(arg0, 2, 1, 3, 5);
        break;
    case 2:
        func_800A1AA0(arg0, 4, 3, 1, 5);
        break;
    case 3:
        func_800A1AA0(arg0, 6, 5, 1, 3);
        break;
    case 6:
        func_800A1AA0(arg0, 0xD, 0xC, 0xE, 0x10);
        break;
    case 7:
        func_800A1AA0(arg0, 0xF, 0xE, 0xC, 0x10);
        break;
    case 8:
        func_800A1AA0(arg0, 0x11, 0x10, 0xC, 0xE);
        break;
    case 4:
        func_800A1AA0(arg0, 9, 8, 0xFF, 0xFF);
        break;
    case 5:
        func_800A1AA0(arg0, 0xB, 0xA, 0xFF, 0xFF);
        break;
    case 0:
        if (func_800A1988(arg0) != 0) {
            func_8007C134(arg0, 0, 1, D_8007BBFC);
            arg0->unk6C.unkE = 0x100;
        }
        break;
    case 9:
        if (arg0->unk6C.unk0 == 0x13) {
            func_8007C104(arg0, 2, func_800A18E8);
            func_80054AC8(&arg0->unk6C, 0x13, 0, 0);
            arg0->unkD4.unk2 = 8;
            arg0->unk6C.unk2 = 2;
        } else if (func_800A1988(arg0) != 0) {
            func_8007C20C(arg0, 0x13, 0, 2, 8, 0x20, func_800A18E8);
        }
        break;
    case 10:
        if (arg0->unk6C.unk0 == 0x13) {
            func_8007C104(arg0, 3, func_800A1938);
            func_80054AC8(&arg0->unk6C, 0x13, 0, 0);
            arg0->unkD4.unk2 = -8;
            arg0->unk6C.unk2 = 2;
        } else if (func_800A1988(arg0) != 0) {
            func_8007C20C(arg0, 0x13, 0, 3, -8, -0x20, func_800A1938);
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
s32 func_800A1F08(OvActor *arg0, OvMuzzle *arg1) {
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

void func_800A20A8(OvActor *arg0) {
    s32 n;

    arg0->unk150 = 0;
    arg0->unk164 = 0;
    if (arg0->unk49 != 0xFF) {
        if (func_8007B0D8(arg0, D_800A9FF0) != 0) {
            func_8007EE04(arg0);
        }
        return;
    }
    if (arg0->unk48 == 0) {
        if (func_800A1F08(arg0, (OvMuzzle *)D_800A9F70) != 0) {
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
                                  D_800A9F70, 1, ((OvBotVars *)&arg0->unk104)->unk110.b,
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
void func_800A2230(s32 arg0, s32 arg1) {
    Sub801C4C94 vec;

    vec.unk0 = func_80015138(100) - 50;
    vec.unk4 = func_80015138(100) - 50;
    vec.unk2 = 0;
    func_8007B598(arg0, arg1, &vec);
}

s32 func_800A2290(OvActor *arg0, s32 arg1, ...) {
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
                func_800A2230((s32)arg0, 1);
            } else {
                func_800A2230((s32)arg0, 6);
            }
        }
        break;
    default:
        if (arg0->unk4B == 1) {
            if (d >= 0x9C5) {
                func_800A2230((s32)arg0, 1);
            } else if (d < 1000) {
                func_800A2230((s32)arg0, 6);
            } else {
                switch (func_80015138(0x50)) {
                case 0 ... 5:
                    func_800A2230((s32)arg0, 1);
                    break;
                case 6 ... 7:
                    func_800A2230((s32)arg0, 2);
                    break;
                case 8 ... 9:
                    func_800A2230((s32)arg0, 3);
                    break;
                case 10 ... 11:
                    func_800A2230((s32)arg0, 4);
                    break;
                case 12 ... 13:
                    func_800A2230((s32)arg0, 5);
                    break;
                case 14 ... 15:
                    func_800A2230((s32)arg0, 6);
                    break;
                case 16 ... 17:
                    func_800A2230((s32)arg0, 7);
                    break;
                case 18 ... 19:
                    func_800A2230((s32)arg0, 8);
                    break;
                case 28 ... 31:
                    func_800A2230((s32)arg0, 9);
                    break;
                case 32 ... 35:
                    func_800A2230((s32)arg0, 10);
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
void func_800A24B4(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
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
void func_800A263C(OvActor *arg0) {
    arg0->unk36 = 2;
    arg0->unk58 = func_800A1C24;
    arg0->unk5C = func_800A2290;
    arg0->unk60 = func_800A20A8;
    arg0->unk64 = func_800A24B4;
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

/* AC1 fdat202 func_80073714 (the program's target pick, fdat207 func_8007931C) for side 5, never itself: of the live
   actors of another side within arg1 (the player only while flag 0x400 is clear), links the one with the least
   distance scaled by (1 + the side's actors already linked to it) / the side's count; returns 4 x its half
   distance, -1 for none. */
s32 func_800A2718(OvActor *arg0, s32 arg1) {
    OvActor *u = D_801E7248;
    OvActor *best = NULL;
    OvActor *v;
    s32 i = 0x10;
    s32 bestDist = 0x2710;
    s32 bestScore = 0x7FFFFFFF;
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
        if (u->unk0 != NULL && (u->unk36 & 7) != 5 && u != arg0 && (u != D_801E7248 || !(D_800A0DB0.unkC & 0x400))) {
            dx = (u->unk8.unk0 - arg0->unk8.unk0) >> 1;
            dz = (u->unk8.unk4 - arg0->unk8.unk4) >> 1;
            d = func_80028E74(dx * dx + dz * dz);
            if (d < arg1) {
                n = 0;
                k = 1;
                j = 0x10;
                v = D_801E7248;
                do {
                    if (v->unk0 != NULL && (v->unk36 & 7) == 5) {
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
    ret = -1;
    if (best != NULL) {
        ret = bestDist << 2;
    }
    return ret;
}

/* A plain step: turns (func_8007BBAC), then the state callback once the move is done. */
void func_800A2908(OvActor *arg0) {
    func_8007BBAC(arg0);
    if (func_80055138(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

/* A spin step: runs the motion (func_80054DD4), counts its frames (unk2) down to the state callback, and speeds the spin
   (unkD4.unk0) up by unkD4.unk2. */
void func_800A295C(OvActor *arg0) {
    func_80054DD4(&arg0->unk6C);
    if (--arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
    arg0->unkD4.unk0 += arg0->unkD4.unk2;
}

/* Spins one way (at most 0x18 a frame). */
void func_800A29D0(OvActor *arg0) {
    func_800A295C(arg0);
    if (arg0->unkD4.unk0 > 0x18) {
        arg0->unkD4.unk0 = 0x18;
    }
    arg0->unk10.unk2 += arg0->unkD4.unk0;
}

/* Spins the other way (at most 0x18 a frame). */
void func_800A2A20(OvActor *arg0) {
    func_800A295C(arg0);
    if (arg0->unkD4.unk0 < -0x18) {
        arg0->unkD4.unk0 = -0x18;
    }
    arg0->unk10.unk2 += arg0->unkD4.unk0;
}

/* The second bot kind's landing step (as func_800A1F80): landing modes 2-6 restart motion 7, 13-17 motion 0x12, 9 and
   11 motion 0; 7 and 18 restart while the motion runs; 19 stops it. Always 1. */
s32 func_800A2A70(OvActor *arg0) {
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

/* The second bot kind's motion-end step (as func_800A2B88, its shot D_800AA014). */
void func_800A2B88(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    switch (arg0->unk6C.unk0) {
    case 2:
    case 4:
    case 6:
    case 9:
    case 11:
    case 13:
    case 15:
    case 17:
        func_8007C290(arg0, arg1, 1, 1, 0, NULL, func_800A2908);
        arg0->unk6C.unkE = 0x100;
        return;
    }
    if (arg0->unk6C.unk0 == arg2) {
        if (func_80054C04(&arg0->unk6C) != 0) {
            func_8007C290(arg0, arg1, 1, 0, 2, D_800AA014, func_800A2908);
            return;
        }
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A2908);
        return;
    }
    if (arg0->unk6C.unk0 == arg3 || arg0->unk6C.unk0 == arg4) {
        if (func_80054C04(&arg0->unk6C) != 0) {
            func_8007C290(arg0, arg1, 1, 0, 2, D_800AA014, func_800A2908);
            return;
        }
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A2908);
        return;
    }
    if (func_800A2A70(arg0) != 0) {
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A2908);
        arg0->unk6C.unkE = 0x100;
    }
}

/* The second bot kind's state callback (as func_800A2D0C, with its motions two lower from 6 on and strafe motion 0x13). */
void func_800A2D0C(OvActor *arg0, s32 arg1) {
    s32 m;

    m = arg1;
    if (arg0->unk36 & 0x10) {
        m = arg0->unk45;
    }
    func_8007E238(arg0);
    switch (m) {
    case 1:
        func_800A2B88(arg0, 2, 1, 3, 5);
        break;
    case 2:
        func_800A2B88(arg0, 4, 3, 1, 5);
        break;
    case 3:
        func_800A2B88(arg0, 6, 5, 1, 3);
        break;
    case 6:
        func_800A2B88(arg0, 0xD, 0xC, 0xE, 0x10);
        break;
    case 7:
        func_800A2B88(arg0, 0xF, 0xE, 0xC, 0x10);
        break;
    case 8:
        func_800A2B88(arg0, 0x11, 0x10, 0xC, 0xE);
        break;
    case 4:
        func_800A2B88(arg0, 9, 8, 0xFF, 0xFF);
        break;
    case 5:
        func_800A2B88(arg0, 0xB, 0xA, 0xFF, 0xFF);
        break;
    case 0:
        if (func_800A2A70(arg0) != 0) {
            func_8007C134(arg0, 0, 1, D_8007BBFC);
            arg0->unk6C.unkE = 0x100;
        }
        break;
    case 9:
        if (arg0->unk6C.unk0 == 0x13) {
            func_8007C104(arg0, 2, func_800A29D0);
            func_80054AC8(&arg0->unk6C, 0x13, 0, 0);
            arg0->unkD4.unk2 = 8;
            arg0->unk6C.unk2 = 2;
        } else if (func_800A2A70(arg0) != 0) {
            func_8007C20C(arg0, 0x13, 0, 2, 8, 0x20, func_800A29D0);
        }
        break;
    case 10:
        if (arg0->unk6C.unk0 == 0x13) {
            func_8007C104(arg0, 3, func_800A2A20);
            func_80054AC8(&arg0->unk6C, 0x13, 0, 0);
            arg0->unkD4.unk2 = -8;
            arg0->unk6C.unk2 = 2;
        } else if (func_800A2A70(arg0) != 0) {
            func_8007C20C(arg0, 0x13, 0, 3, -8, -0x20, func_800A2A20);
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

/* This arena's bot aim (as func_800A3714 elsewhere, with collision mask 5). */
s32 func_800A2FF0(OvActor *arg0, OvMuzzle *arg1) {
    OvHit hit;
    OvVec a;
    s16 o14;
    s16 o12;

    if (func_8007A1BC(arg0, &a, arg1->unk0, arg1->unk2, 1, 1) == 0) {
        return;
    }
    if (func_80079828(arg0->unk50, &a, arg0->unk10.unk2, 0, 0, 5, 7000, -0x100, 0x100, -0x400, 0x400, &hit) != 0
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

void func_800A3190(OvActor *arg0) {
    s32 n;

    arg0->unk150 = 0;
    arg0->unk164 = 0;
    if (arg0->unk49 != 0xFF) {
        if (func_8007B0D8(arg0, D_800AA09C) != 0) {
            func_8007EE04(arg0);
        }
        return;
    }
    if (arg0->unk48 == 0) {
        if (func_800A2FF0(arg0, (OvMuzzle *)D_800AA01C) != 0) {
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
                                  D_800AA01C, 1, ((OvBotVars *)&arg0->unk104)->unk110.b,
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
void func_800A3318(s32 arg0, s32 arg1) {
    Sub801C4C94 vec;

    vec.unk0 = func_80015138(100) - 50;
    vec.unk4 = func_80015138(100) - 50;
    vec.unk2 = 0;
    func_8007B598(arg0, arg1, &vec);
}

s32 func_800A3378(OvActor *arg0, s32 arg1, ...) {
    s32 d;
    s32 m;

    d = func_800A2718(arg0, 0x7FFFFFFF);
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
                func_800A3318((s32)arg0, 1);
            } else {
                func_800A3318((s32)arg0, 6);
            }
        }
        break;
    default:
        if (arg0->unk4B == 1) {
            if (d >= 0x9C5) {
                func_800A3318((s32)arg0, 1);
            } else if (d < 1000) {
                func_800A3318((s32)arg0, 6);
            } else {
                switch (func_80015138(0x50)) {
                case 0 ... 5:
                    func_800A3318((s32)arg0, 1);
                    break;
                case 6 ... 7:
                    func_800A3318((s32)arg0, 2);
                    break;
                case 8 ... 9:
                    func_800A3318((s32)arg0, 3);
                    break;
                case 10 ... 11:
                    func_800A3318((s32)arg0, 4);
                    break;
                case 12 ... 13:
                    func_800A3318((s32)arg0, 5);
                    break;
                case 14 ... 15:
                    func_800A3318((s32)arg0, 6);
                    break;
                case 16 ... 17:
                    func_800A3318((s32)arg0, 7);
                    break;
                case 18 ... 19:
                    func_800A3318((s32)arg0, 8);
                    break;
                case 28 ... 31:
                    func_800A3318((s32)arg0, 9);
                    break;
                case 32 ... 35:
                    func_800A3318((s32)arg0, 10);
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
void func_800A359C(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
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

/* Starts the second bot kind as func_800A263C does the first, with flag 4. */
void func_800A3724(OvActor *arg0) {
    arg0->unk36 = 4;
    arg0->unk58 = func_800A2D0C;
    arg0->unk5C = func_800A3378;
    arg0->unk60 = func_800A3190;
    arg0->unk64 = func_800A359C;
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

/* Drops a spent trigger: adds its score, then either gives the area the box and unk1E it carries (keeping its count
   unk26) and drops its task, or removes the area (func_80072F18) unless its kind is 0x63 (then only the task). */
void func_800A3800(OvArea *arg0) {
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

s32 func_800A38FC(OvArea *arg0, s32 arg1, s32 arg2, ...) {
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
                    D_800AA0C0.unk11 = t->unk3 * 100;
                    func_8008CBC0(0, &v, D_800AA0C0.unk11 & 0x3FC, t->unk3 * 2 - 1, (s32 *)&D_800AA0C0);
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
                    func_800A3800(arg0);
                    func_80090934(t->unk6, t->unk7, t->unk8, t->unkA, t->unkB);
                } else {
                    func_800A3800(arg0);
                }
            } else {
                t->unk0 = d;
            }
        }
    }
    return 0;
}

/* Starts an area's trigger task (kind 0) with its handler. */
void func_800A3B0C(OvArea *arg0) {
    OvLift *task;

    task = func_80077D28(0);
    arg0->unk2C = task;
    task->unk4 = func_800A38FC;
}

/* A triggered mine's smoke (AC1 fdat008 func_801C674C): every eighth frame, while it is visible and the player is
   within 6000, puffs a smoke (func_8008CA14, kind 5, sizes 200, 200, 100). */
void func_800A3B44(OvMine *arg0) {
    OvMineTask *t;
    OvFx *e;
    s32 dx;
    s32 dy;
    s32 dz;

    t = arg0->unk14;
    if (!(t->unk8 & 7) && (D_801B3D38.unk6A48[(s16)arg0->unkE >> 5] & (1 << (arg0->unkE & 0x1F)))) {
        dx = D_801E65E8.unkC60[0].unk8.unk0 - arg0->unk0;
        dy = D_801E65E8.unkC60[0].unk8.unk2 - arg0->unk2;
        dz = D_801E65E8.unkC60[0].unk8.unk4 - arg0->unk4;
        if (func_80028E74(dx * dx + dy * dy + dz * dz) < 6000) {
            e = func_8008CA14(0, (OvVec *)arg0, &D_800AA0C4);
            e->unk10 = 5;
            e->unkC0 = 200;
            e->unkBE = 200;
            e->unkC2 = 100;
        }
    }
    t->unk8++;
}

/* A spinner's step (AC1 fdat008 func_801C6870). */
void func_800A3C5C(OvMine *arg0) {
    arg0->unkA += 0x80;
}

void func_800A3C70(OvMine *arg0) {
    OvVec d;
    OvVec r;
    OvVec h;
    OvMineTask *t;
    OvNode *n;

    t = arg0->unk14;
    n = t->unkC;
    d.unk0 = n->unk0 - arg0->unk0;
    d.unk2 = n->unk2 - arg0->unk2;
    d.unk4 = n->unk4 - arg0->unk4;
    func_80014E9C(d.unk0, d.unk2, d.unk4, &r);
    arg0->unk8 = func_800136E0(arg0->unk8, r.unk0, arg0->unk2C);
    arg0->unkA = func_800136E0(arg0->unkA, r.unk2 - 0x400, arg0->unk2C);
    arg0->unkC = func_800136E0(arg0->unkC, r.unk4, arg0->unk2C);
    func_80014714(&d, arg0->unk2A, &d);
    if (func_800730A4(arg0, arg0, &d, &h) != 0) {
        if (arg0->unk14 != NULL && arg0->unk14->unk4 != NULL) {
            arg0->unk14->unk4(arg0, &D_800AA0C8, &d, &h, D_800AA0C8.unk2);
        }
    } else {
        arg0->unk0 += d.unk0;
        arg0->unk2 += d.unk2;
        arg0->unk4 += d.unk4;
    }
    if (arg0->unk0 >= n->unk0 - 0x20 && n->unk0 + 0x20 >= arg0->unk0 && arg0->unk2 >= n->unk2 - 0x28
        && n->unk2 + 0x20 >= arg0->unk2 && arg0->unk4 >= n->unk4 - 0x20 && n->unk4 + 0x20 >= arg0->unk4) {
        if (n->unk28 != 0) {
            t->unkC = &D_801E49D8[n->unk28];
        } else {
            n = &D_801E49D8[arg0->unk28];
            t->unkC = n;
            arg0->unk0 = n->unk0;
            arg0->unk2 = n->unk2;
            arg0->unk4 = n->unk4;
        }
    }
    arg0->unkE = func_8007438C(arg0->unkE, arg0);
}

/* A mine's step (AC1 fdat008 func_801C6AB0): every eighth frame, any actor within its radius sets it off (its hit
   callback, func_800A4014). */
void func_800A3F0C(OvMine *arg0) {
    OvVec b;
    OvShot s;
    OvMineTask *t;
    OvActor *a;
    s32 i;
    s32 dx;
    s32 dy;
    s32 dz;

    t = arg0->unk14;
    if (!(++t->unk8 & 7)) {
        a = D_801E7248;
        i = 16;
        do {
            if (a->unk0 != NULL) {
                dx = (a->unk8.unk0 - arg0->unk0) >> 2;
                dy = (a->unk8.unk2 - arg0->unk2) >> 2;
                dz = (a->unk8.unk4 - arg0->unk4) >> 2;
                if ((u32)(dx * dx + dy * dy + dz * dz) < (u32)t->unkC) {
                    func_800A4014(arg0, &s, &b, &b, 0);
                }
            }
            a++;
        } while (--i != 0);
    }
}

/* A mine's hit callback (AC1 fdat008 func_801C6BBC): the first hit triggers it (flag 0x4000): if visible, a blast at its
   middle (func_8008CA14, func_8008D56C), its effect (unk24), then it becomes node unk22 with the smoke step, or is gone
   (flag 0x8000). Without a shot it returns nothing (retail leaves v0 as it is). */
s32 func_800A4014(OvMine *arg0, OvShot *arg1, OvVec *arg2, OvVec *arg3, s32 arg4) {
    OvVec v;
    OvFxPos fx;
    OvMineTask *t;

    t = arg0->unk14;
    if (arg1 != NULL) {
        if (t->unk9 != 0) {
            return 0;
        }
        t->unk9 = 1;
        arg0->unk1C |= 0x4000;
        func_80078D70();
        if (D_801B3D38.unk6A48[(s16)arg0->unkE >> 5] & (1 << (arg0->unkE & 0x1F))) {
            v.unk0 = arg0->unk0;
            v.unk4 = arg0->unk4;
            v.unk2 = arg0->unk2 - (arg0->unk20 >> 1);
            func_8008CA14(0, &v, &D_800AA0D0);
            func_8008D56C((OvActor *)arg0, &v, 0xA, 0x14, 8, 0);
        }
        if (arg0->unk24 != 0) {
            fx.unk0.unk0 = 0x17;
            fx.unk0.unk2 = arg0->unk26;
            fx.unk0.unk4 = arg0->unk25;
            fx.unk8 = *(OvVec *)&arg0->unk0;
            func_8008D914(0, (OvVec *)arg0, (OvFxArg *)&fx, arg0->unk24, 1);
        }
        if (arg0->unk22 != 0) {
            arg0->unk6 = D_801E46D8.unk300[arg0->unk22].unk6;
            t->unk0 = func_800A3B44;
            t->unk8 = 0;
        } else {
            arg0->unk6 = -1;
            arg0->unk14 = NULL;
            arg0->unk1C |= 0x8000;
            func_80078D70();
        }
        return 0;
    }
}

/* Starts a mine, drone or spinner (AC1 fdat008 func_801C6D74): a task (kind 8) with the hit callback and the kind's
   step; a drone heads for its first node, a mine keeps its radius squared / 16 and a random start frame. */
void func_800A41D4(OvMine *arg0) {
    OvMineTask *task;
    u16 n;

    task = func_8007927C(8);
    arg0->unk14 = task;
    task->unk4 = func_800A4014;
    switch (arg0->unk23) {
    case 1:
        arg0->unk14->unk0 = func_800A3C5C;
        break;
    case 2:
        arg0->unk14->unk0 = func_800A3C70;
        arg0->unk14->unkC = &D_801E49D8[arg0->unk28];
        break;
    case 3:
        arg0->unk14->unk0 = func_800A3F0C;
        n = arg0->unk28;
        arg0->unk14->unkC = (OvNode *)((u32)(n * n) >> 4);
        arg0->unk14->unk8 = func_8002C0F4() & 0x1F;
        break;
    }
    arg0->unk14->unk9 = 0;
}

/* A switch panel's hit callback (AC1 fdat012 func_801C715C): without a shot it runs its event, and one of a kind is then
   gone; a kind-2 panel hit runs its second event, blows up where it is visible (func_8008CA14, func_8008D56C) and is
   gone (flags 0xC000). */
s32 func_800A42DC(OvPanel *arg0, s32 arg1) {
    OvVec v;

    if (arg1 == 0) {
        if (func_80090934(arg0->unk22, arg0->unk23, arg0->unk24, arg0->unk26, arg0->unk27) != 0 && arg0->unk28 != 0) {
            arg0->unk6 = -1;
            arg0->unk14 = NULL;
            goto gone;
        }
    } else if (arg0->unk28 == 2) {
        func_80090934(arg0->unk2A, arg0->unk2B, arg0->unk2C, arg0->unk2E, arg0->unk2F);
        if (D_801B3D38.unk6A48[(s16)arg0->unkE >> 5] & (1 << (arg0->unkE & 0x1F))) {
            v.unk0 = arg0->unk0;
            v.unk4 = arg0->unk4;
            v.unk2 = arg0->unk2 - (arg0->unk20 >> 1);
            func_8008CA14(0, &v, &D_800AA0D4);
            func_8008D56C((OvActor *)arg0, &v, 0xA, 0x14, 8, 0);
        }
        arg0->unk6 = -1;
        arg0->unk14 = NULL;
        arg0->unk1C |= 0xC000;
    gone:
        func_80078D70();
    }
    return 1;
}

/* Whether an event can run: kind 7 only while neither of its flags (D_80036FEC) is set (AC1 fdat012 func_801C729C). */
s32 func_800A441C(s32 arg0, s32 arg1) {
    if (arg0 == 7 && (D_80036FEC[0][arg1] != 0 || D_80036FEC[1][arg1] != 0)) {
        return 0;
    }
    return 1;
}

/* Starts a switch panel (AC1 fdat012 func_801C72E4): a task (kind 4) with its hit callback when both its events can
   run, else it is gone. */
void func_800A4460(OvPanel *arg0) {
    OvLift *task;

    if (func_800A441C(arg0->unk22, arg0->unk24) != 0 && func_800A441C(arg0->unk2A, arg0->unk2C) != 0) {
        task = func_8007927C(4);
        arg0->unk14 = task;
        task->unk4 = func_800A42DC;
    } else {
        arg0->unk6 = -1;
    }
}

void func_800A44D0(void) {
}

/* A switch panel's hit callback as fdat010 func_800A30E8 (AC1 fdat012 func_801C715C), where any panel hit runs its
   second event, blows up where visible and is gone. */
s32 func_800A44D8(OvPanel *arg0, s32 arg1) {
    OvVec v;

    if (arg1 == 0) {
        if (func_80090934(arg0->unk22, arg0->unk23, arg0->unk24, arg0->unk26, arg0->unk27) != 0 && arg0->unk28 != 0) {
            arg0->unk6 = -1;
            arg0->unk14 = NULL;
            goto gone;
        }
    } else {
        func_80090934(arg0->unk2A, arg0->unk2B, arg0->unk2C, arg0->unk2E, arg0->unk2F);
        if (D_801B3D38.unk6A48[(s16)arg0->unkE >> 5] & (1 << (arg0->unkE & 0x1F))) {
            v.unk0 = arg0->unk0;
            v.unk4 = arg0->unk4;
            v.unk2 = arg0->unk2 - (arg0->unk20 >> 1);
            func_8008CA14(0, &v, &D_800AA0FC);
            func_8008D56C((OvActor *)arg0, &v, 0xA, 0x14, 8, 0);
        }
        arg0->unk6 = -1;
        arg0->unk14 = NULL;
        arg0->unk1C |= 0xC000;
    gone:
        func_80078D70();
    }
    return 1;
}

void func_800A4608(void) {
    D_801E65E8.unkC60[0].unk36 |= 4;
    D_801E49EC->unk4 = func_800A44D8;
}

void func_800A4638(void) {
}

/* The stage's script: message 0x65 at the start, messages 0x66-0x68 as each of the records D_800AA0F0 goes down, the
   end when all six records D_800AA0D8 are down, or a 20-frame countdown to the timeout message when the three are. */
void func_800A4640(void) {
    OvStage *st = &D_800A0DB0;
    OvWorld *w;
    s32 i;
    s32 alive;
    OvSpawn *s;
    OvSpawn *t;
    OvSpawn *p;

    if (!(st->unkC & 0x381)) {
        w = &D_801E65E8;
        if (w->unkC60[0].unk168 != 0) {
            func_8009105C();
            if (st->unk12 == 20) {
                func_80058B1C(0, 0, 0x65);
            }
            if (D_800AA100 == 0) {
                alive = 0;
                i = 0;
                s = w->unk160;
                for (; i < 6; i++) {
                    p = (OvSpawn *)(D_800AA0D8[i] * 0x2C + (s32)s);
                    if (p->unk0 != 3) {
                        alive = 1;
                        break;
                    }
                }
                if (alive == 0) {
                    D_800AA100 = 1;
                } else {
                    alive = 0;
                    i = 0;
                    t = D_801E65E8.unk160;
                    for (; i < 3; i++) {
                        p = (OvSpawn *)(D_800AA0F0[i] * 0x2C + (s32)t);
                        if (p->unk0 != 3) {
                            alive = 1;
                        } else if (D_800AA110[i] == 0) {
                            func_80058B1C(0, 0, i + 0x66);
                            D_800AA110[i] = 1;
                        }
                    }
                    if (alive == 0) {
                        D_800AA100 = 2;
                    }
                }
            }
            if (D_800AA100 == 1) {
                func_80058B1C(0, 200, 0x99);
                func_80052490(0x80);
                D_800AA100 = -1;
            } else if (D_800AA100 == 2) {
                D_800AA10C = 20;
                D_800AA100 = -1;
            }
            if (D_800AA10C >= 0) {
                D_800AA10C--;
                if (D_800AA10C == 0) {
                    func_80058B1C(0, 0, 0x3B);
                    D_800AA10C = -2;
                }
            }
            if (D_800AA10C == -2 && func_80058480() != 0) {
                func_80058B1C(0, 0, 0x9E);
                func_80052490(0x100);
                D_800AA10C = -3;
            }
        }
    }
}

/* The actor's per-frame sound: its def's unk3A while no hit mark shows, else unk3B at the bank's 0x1000. */
void func_800A48BC(OvActor *arg0) {
    if (!(arg0->unk150 & 0xF)) {
        func_80052F78(arg0->unk110->unk3A, &arg0->unk8, 0x64, -0x50);
        return;
    }
    func_80052D88(arg0->unk110->unk3B, D_801EA9D0 + 0x1000, &arg0->unk8, 0x64, 0x1F40, 0x2710, -0x30);
}

void func_800A493C(OvActor *arg0, OvDef *arg1) {
    arg0->unk150 &= 0xFFF0;
    arg0->unk164 &= ~arg1->unk38;
}

void func_800A4964(OvActor *arg0, OvDef *arg1) {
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

void func_800A49D4(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 ^= 1 << arg1->unk2D;
}

void func_800A49F0(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 &= ~(1 << arg1->unk2D);
}

void func_800A4A10(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 |= 1 << arg1->unk6;
}

void func_800A4A2C(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 ^= 1 << arg1->unk6;
}

void func_800A4A48(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 &= ~(1 << arg1->unk6);
}

void func_800A4A68(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 ^= 1 << arg1->unk9;
}

void func_800A4A84(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 &= ~(1 << arg1->unk9);
}

void func_800A4AA4(OvActor *arg0, s32 arg1) {
    if (arg0->unk46 != 0xB0) {
        func_80053FEC(&arg0->unk6C, &arg0->unkD4);
        arg0->unkD4.unk2 = 0;
        arg0->unkD4.unk0 <<= 7;
        arg0->unkD4.unk4 <<= 7;
    }
    arg0->unk164 = 0;
    func_8007D160(arg0, arg1, 1, 0x200, &arg0->unkD4, func_800A4FC4);
    arg0->unk45 = 0x41;
    arg0->unk4A = 0x41;
}

void func_800A4B3C(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, u16 *arg4) {
    OvVec v;
    s32 unused[2];
    OvVec r;
    OvVec out;
    OvVec w;
    s32 x;
    s32 z;
    s32 n;

    func_8007C104(arg0, 0x10, func_800A4CF0);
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

void func_800A4CF0(OvActor *arg0) {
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

void func_800A4FC4(OvActor *arg0) {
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
            func_800A48BC(arg0);
            func_800A4964(arg0, def);
            goto low;
        }
    }
rise:
    t = arg0->unkD4.unk2 + 0x100;
    arg0->unkD4.unk2 = t;
    if ((s16)t >= 0x2581) {
        arg0->unkD4.unk2 = 0x2580;
    }
    func_800A493C(arg0, def);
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

void func_800A52AC(OvActor *arg0) {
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
    func_800A48BC(arg0);
    func_800A4964(arg0, def);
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

void func_800A55B0(OvActor *arg0, OvDef *arg1, OvBurst *arg2) {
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
void func_800A5894(OvActor *arg0) {
    OvDef *def;
    u32 f;
    s32 m;

    def = arg0->unk110;
    func_8007BBAC(arg0);
    if ((u32)((u16)arg0->unk6C.unkA - 3) < 9) {
        func_800A48BC(arg0);
        func_800A4964(arg0, def);
    } else {
        func_800A493C(arg0, def);
    }
    f = (u16)arg0->unk6C.unkA;
    if (f < 0x15) {
        if ((s16)f == 8) {
            func_80052F78(def->unk4A, &arg0->unk8, 0x78, 0);
        }
        func_800A49D4(arg0, def);
    } else {
        func_800A49F0(arg0, def);
    }
    m = arg0->unk6C.unkA;
    if (def->unk46 < m && m < def->unk47) {
        func_800A55B0(arg0, def, &def->unk3C);
    } else if (m == def->unk46) {
        func_8007A1BC(arg0, &arg0->unk114, def->unk2C, def->unk2D, 2, 0, 1);
    } else if (m >= def->unk47) {
        if (arg0->unk4A != 0) {
            arg0->unk6C.unk2 = 1;
            arg0->unk36 &= 0xFFEF;
            func_800A49F0(arg0, def);
            func_800A493C(arg0, def);
        }
    }
    if (func_80055190(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

void func_800A5A54(OvActor *arg0) {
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
        func_800A4964(arg0, def);
    } else {
        t = arg0->unkD4.unk2 + 0x100;
        arg0->unkD4.unk2 = t;
        if ((s16)t >= 0x2581) {
            arg0->unkD4.unk2 = 0x2580;
        }
        func_800A493C(arg0, def);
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
        func_800A49D4(arg0, def);
    } else {
        func_800A49F0(arg0, def);
        func_800A493C(arg0, def);
    }
    m = arg0->unk6C.unkA;
    if (def->unk48 < m && m < def->unk49) {
        b = def->unk3C;
        b.unk2 *= 4;
        func_800A55B0(arg0, def, &b);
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
void func_800A5D34(OvActor *arg0) {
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
s32 func_800A5E38(OvNode *arg0, s32 arg1) {
    if (arg0->unk28 == arg1) {
        return 1;
    }
    if (arg0->unk29 == arg1) {
        return 1;
    }
    if (*(u16 *)&arg0->unk28 == 0) {
        return 0;
    }
    if (arg0->unk28 != 0 && func_800A5E38(&D_801E49D8[arg0->unk28], arg1)) {
        return 1;
    }
    if (arg0->unk29 != 0 && func_800A5E38(&D_801E49D8[arg0->unk29], arg1)) {
        return 1;
    }
    return 0;
}

/* Depth of node arg1 below this node through its two links, counting from arg2; 9999 when unreachable. */
s32 func_800A5F08(OvNode *arg0, s32 arg1, s32 arg2) {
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
        a = func_800A5F08(&D_801E49D8[arg0->unk28], arg1, arg2);
    } else {
        a = 9999;
    }
    if (arg0->unk29 != 0) {
        b = func_800A5F08(&D_801E49D8[arg0->unk29], arg1, arg2);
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
void func_800A6014(OvActor *arg0, s32 arg1, u32 *arg2) {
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
            (i == arg1 || func_800A5E38(m, arg1))) {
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

s32 func_800A61DC(OvActor *arg0) {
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
        func_800A6014(arg0, arg0->unk12C, bits);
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

void func_800A657C(OvActor *arg0, s32 arg1) {
    if (arg0->unk12E == -1) {
        func_8007B598(arg0, arg1, &D_8003EA48);
    } else {
        func_8007B6FC(arg0, arg1, &D_801E49D8[arg0->unk12E]);
    }
}

/* Steers to node unk12E when one is set, else func_8007B684 (arg2 passed through). */
void func_800A65D8(OvActor *arg0, s32 arg1, OvVec *arg2) {
    if (arg0->unk12E == -1) {
        func_8007B684(arg0, arg1, arg2);
    } else {
        func_8007B6FC(arg0, arg1, &D_801E49D8[arg0->unk12E]);
    }
}

/* Steers to node unk12E when one is set, else func_8007B598 (arg2 passed through). */
void func_800A6630(OvActor *arg0, s32 arg1, OvVec *arg2) {
    if (arg0->unk12E == -1) {
        func_8007B598(arg0, arg1, arg2);
    } else {
        func_8007B6FC(arg0, arg1, &D_801E49D8[arg0->unk12E]);
    }
}

void func_800A6688(OvActor *arg0, u32 arg1) {
    OvVec v;

    if (arg1 < 9) {
        if (arg0->unk46 == 0xB0) {
            func_800A657C(arg0, 0x38);
            return;
        }
        if (arg0->unk46 == 0xC0) {
            v.unk4 = 0;
            v.unk0 = 0;
            v.unk2 = 0x7FFF;
            func_800A65D8(arg0, 0x41, &v);
            return;
        }
        v.unk0 = func_80015138(0x1F4) - 0xFA;
        v.unk4 = func_80015138(0x1F4) - 0xFA;
        v.unk2 = 0;
        func_800A6630(arg0, arg1, &v);
        return;
    }
    if ((u32)(arg1 - 0x30) < 8) {
        if (arg0->unk46 == 0xC0) {
            v.unk4 = 0;
            v.unk0 = 0;
            v.unk2 = 0x7FFF;
            func_800A65D8(arg0, 0x41, &v);
            return;
        }
        func_800A657C(arg0, arg1);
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
                func_800A65D8(arg0, arg1, &v);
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
            func_800A65D8(arg0, 0x40, &v);
        }
    }
}

s32 func_800A68C4(OvActor *arg0, s32 arg1, ...) {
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
            x = func_800A5F08(&D_801E46D8.unk300[n->unk28], arg0->unk12C, 0);
            if (func_800A5F08(&D_801E46D8.unk300[n->unk29], arg0->unk12C, 0) >= x) {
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
        if (arg0->unk106 != 0 && func_800A61DC(arg0) != 0) {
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
            func_800A6688(arg0, k[def->unk397]);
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

s32 func_800A6E20(OvActor *arg0, OvAttack *arg1, s32 arg2, s32 arg3) {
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

void func_800A70A8(OvActor *arg0, OvAttack *arg1) {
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
    hit = func_800A6E20(arg0, arg1, 0, t->unk0);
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
                        func_800A4B3C(arg0, 0, 0, 0x100, (u16 *)&arg0->unkD4);
                    }
                }
                switch (arg1->unk2 & 0xF) {
                default:
                    goto shot;
                case 0:
                    func_8008C038(arg0, &arg1->unk22, seg, &seg[1], t->unk0, arg1->unk12, 7, D_800AA11C, 0x14, 3, 0x78,
                                  D_800AA120, D_800AA124, 0, 4);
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
                    func_8008C038(arg0, &arg1->unk22, seg, &seg[1], t->unk0, arg1->unk12, 7, D_800AA128, 0x14, 3, 0x78,
                                  D_800AA12C, D_800AA130, 0, 4);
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

void func_800A7884(OvActor *arg0, OvAttack *arg1) {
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
    hit = func_800A6E20(arg0, arg1, 0, spd);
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

void func_800A7C28(OvActor *arg0, OvAttack *arg1) {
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
            func_800A6E20(arg0, arg1, 0, 0);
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
s32 func_800A7F98(OvActor *arg0, OvVec *arg1) {
    s32 dx;
    s32 dy;
    s32 dz;

    dx = arg1->unk0 - arg0->unk8.unk0;
    dy = arg1->unk2 - arg0->unk8.unk2;
    dz = arg1->unk4 - arg0->unk8.unk4;
    return abs(dx) + abs(dy) + abs(dz);
}

void func_800A7FEC(OvActor *arg0) {
    OvPoint pts[3];
    OvPoint *p;
    s32 i;

    if (func_8005C5A0(arg0->unk68, arg0->unk8.unk6 + 0x80, &arg0->unk8, &arg0->unk10, 2, pts) != 0) {
        for (i = 2, p = pts; i != 0; i--, p++) {
            func_8008D0C4(0, &p->unk4, 0x29, 0x14, (func_8002C0F4() & 1) + 3, D_800AA134, D_800A0DC6, D_800AA13C, D_800AA140)->unk16 = 0x50;
        }
    }
}

s32 func_800A80C8(OvActor *arg0) {
    OvDef *def;

    def = arg0->unk110;
    func_800A7FEC(arg0);
    return func_8007B0D8(arg0, &D_800AA148[def->unk4B]);
}

void func_800A8120(OvActor *arg0) {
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
        if (func_800A80C8(arg0) != 0) {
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
            func_800A7884(arg0, a);
            break;
        case 1:
            func_800A7C28(arg0, a);
            break;
        case 2:
            func_800A70A8(arg0, a);
            break;
        }
    }
}

void func_800A857C(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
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
            func_8007CD04(arg0, arg0->unk13D, 1, &arg0->unkD4, func_800A5D34);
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
            func_8007D4BC(arg0, k, 0x400, &arg0->unkD4, func_8007B354(arg0, arg1->unk4), func_800A4FC4);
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

void func_800A88BC(OvActor *arg0) {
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

void func_800A8958(OvActor *arg0) {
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
s32 func_800A8A90(OvActor *arg0) {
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

void func_800A8BB8(OvActor *arg0, s32 arg1) {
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
            func_800A4AA4(arg0, 0x1A);
            return;
        case 3:
        case 4:
        case 0x34:
            func_800A4AA4(arg0, 0x20);
            return;
        case 5:
        case 6:
        case 0x35:
            func_800A4AA4(arg0, 0x21);
            return;
        case 0xE:
        case 0xF:
        case 0x31:
            func_800A4AA4(arg0, 0x1B);
            return;
        case 0x10:
        case 0x11:
        case 0x36:
            func_800A4AA4(arg0, 0x22);
            return;
        case 0x12:
        case 0x13:
        case 0x37:
            func_800A4AA4(arg0, 0x23);
            return;
        case 8:
        case 9:
        case 0x32:
            func_800A4AA4(arg0, 0x1C);
            return;
        case 0xB:
        case 0xC:
        case 0x33:
            func_800A4AA4(arg0, 0x1D);
            return;
        case 0x2D:
        case 0x2E:
            arg0->unk36 &= 0xFFEF;
            func_800A4AA4(arg0, 0x18);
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
                func_8007C290(arg0, 2, 1, 0, 2, def->unk1, func_800A8958);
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
            if (func_800A8A90(arg0) != 0) {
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
                func_8007C290(arg0, 4, 1, 0, 2, def->unk1, func_800A8958);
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
            if (func_800A8A90(arg0) != 0) {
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
                func_8007C290(arg0, 6, 1, 0, 2, def->unk1, func_800A8958);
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
            if (func_800A8A90(arg0) != 0) {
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
                func_8007C290(arg0, 0xF, 1, 0, 2, def->unk1, func_800A8958);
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
            if (func_800A8A90(arg0) != 0) {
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
                func_8007C290(arg0, 0x11, 1, 0, 2, def->unk1, func_800A8958);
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
            if (func_800A8A90(arg0) != 0) {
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
                func_8007C290(arg0, 0x13, 1, 0, 2, def->unk1, func_800A8958);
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
            if (func_800A8A90(arg0) != 0) {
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
                func_8007C290(arg0, 9, 1, 0, 2, def->unk1, func_800A8958);
            } else {
                func_8007C290(arg0, 8, 1, 0, 0, NULL, D_8007BCBC);
            }
            break;
        default:
            if (func_800A8A90(arg0) != 0) {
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
                func_8007C290(arg0, 0xC, 1, 0, 2, def->unk1, func_800A8958);
            } else {
                func_8007C290(arg0, 0xB, 1, 0, 0, NULL, D_8007BCBC);
            }
            break;
        default:
            if (func_800A8A90(arg0) != 0) {
                func_8007C290(arg0, 0xB, 1, 0, 0, NULL, D_8007BCBC);
                arg0->unk6C.unkE = def->unk22;
                break;
            }
            break;
        }
        break;
    case 0:
        if (func_800A8A90(arg0) != 0) {
            func_8007C134(arg0, 0, 1, D_8007BBFC);
            arg0->unk6C.unkE = def->unk22;
            break;
        }
        break;
    case 0x40:
        if (arg0->unk46 != 0xC0) {
            if (func_800A8A90(arg0) != 0) {
                if (arg0->unk6C.unk0 == 0x38) {
                    func_8007C62C(arg0, 0x16, 1, 0xFF, def->unkD, D_8007BCBC);
                    goto slow;
                }
                func_8007C62C(arg0, 0x16, 1, 0xFF, def->unkD, D_8007BCBC);
            }
        } else {
        stagger:
            func_8007D160(arg0, 0x19, 1, def->unk22, &arg0->unkD4, func_800A4FC4);
        }
        break;
    case 0x41:
        func_8007D160(arg0, 0x1A, 1, def->unk22, &arg0->unkD4, func_800A4FC4);
        break;
    case 0x42:
        func_8007D160(arg0, 0x20, 1, def->unk22, &arg0->unkD4, func_800A4FC4);
        break;
    case 0x43:
        func_8007D160(arg0, 0x21, 1, def->unk22, &arg0->unkD4, func_800A4FC4);
        break;
    case 0x44:
        func_8007D160(arg0, 0x1B, 1, def->unk22, &arg0->unkD4, func_800A4FC4);
        break;
    case 0x45:
        func_8007D160(arg0, 0x22, 1, def->unk22, &arg0->unkD4, func_800A4FC4);
        break;
    case 0x46:
        func_8007D160(arg0, 0x23, 1, def->unk22, &arg0->unkD4, func_800A4FC4);
        break;
    case 0x47:
        func_8007D160(arg0, 0x1C, 1, def->unk22, &arg0->unkD4, func_800A4FC4);
        break;
    case 0x48:
        func_8007D160(arg0, 0x1D, 1, def->unk22, &arg0->unkD4, func_800A4FC4);
        break;
    case 0x4B:
        func_8007D160(arg0, 0x18, 1, def->unk22, &arg0->unkD4, func_800A4FC4);
        break;
    case 0x60:
        func_800A493C(arg0, def);
        if (arg0->unk6C.unk0 != 0x17) {
            arg0->unk164 = 0;
            arg0->unk150 = 0;
            func_80052F78(0xE, &arg0->unk8, 60, 0);
        }
        switch (k) {
        case 1:
            func_8007C290(arg0, 2, 1, 0, 2, def->unk1, func_800A8958);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 2:
            func_8007C290(arg0, 4, 1, 0, 2, def->unk1, func_800A8958);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 3:
            func_8007C290(arg0, 6, 1, 0, 2, def->unk1, func_800A8958);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 6:
            func_8007C290(arg0, 0xF, 1, 0, 2, def->unk1, func_800A8958);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 7:
            func_8007C290(arg0, 0x11, 1, 0, 2, def->unk1, func_800A8958);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 8:
            func_8007C290(arg0, 0x13, 1, 0, 2, def->unk1, func_800A8958);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 4:
            func_8007C290(arg0, 9, 1, 0, 2, def->unk1, func_800A8958);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 5:
            func_8007C290(arg0, 0xC, 1, 0, 2, def->unk1, func_800A8958);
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
        func_800A493C(arg0, def);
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
        func_8007CEBC(arg0, 0x30, 1, def->unk22, &arg0->unkD4, func_800A52AC);
        break;
    case 0x31:
        func_8007CEBC(arg0, 0x34, 1, def->unk22, &arg0->unkD4, func_800A52AC);
        break;
    case 0x32:
        func_8007CEBC(arg0, 0x35, 1, def->unk22, &arg0->unkD4, func_800A52AC);
        break;
    case 0x35:
        func_8007CEBC(arg0, 0x31, 1, def->unk22, &arg0->unkD4, func_800A52AC);
        break;
    case 0x37:
        func_8007CEBC(arg0, 0x37, 1, def->unk22, &arg0->unkD4, func_800A52AC);
        break;
    case 0x33:
        func_8007CEBC(arg0, 0x32, 1, def->unk22, &arg0->unkD4, func_800A52AC);
        break;
    case 0x34:
        func_8007CEBC(arg0, 0x33, 1, def->unk22, &arg0->unkD4, func_800A52AC);
        break;
    case 0x36:
        func_8007CEBC(arg0, 0x36, 1, def->unk22, &arg0->unkD4, func_800A52AC);
        break;
    case 0x38:
        if ((arg0->unkD4.unk0 >= 0 ? arg0->unkD4.unk0 : -arg0->unkD4.unk0) >= 21
            || (arg0->unkD4.unk4 >= 0 ? arg0->unkD4.unk4 : -arg0->unkD4.unk4) >= 21) {
            r = -func_8002A4B4(arg0->unkD4.unk0, arg0->unkD4.unk4);
            r = r - arg0->unk10.unk2 + 0x100;
            switch (r >> 9 & 7) {
            case 0:
                func_8007CEBC(arg0, 0x31, 1, def->unk22, &arg0->unkD4, func_800A52AC);
                break;
            case 1:
                func_8007CEBC(arg0, 0x37, 1, def->unk22, &arg0->unkD4, func_800A52AC);
                break;
            case 2:
                func_8007CEBC(arg0, 0x33, 1, def->unk22, &arg0->unkD4, func_800A52AC);
                break;
            case 3:
                func_8007CEBC(arg0, 0x35, 1, def->unk22, &arg0->unkD4, func_800A52AC);
                break;
            case 4:
                func_8007CEBC(arg0, 0x30, 1, def->unk22, &arg0->unkD4, func_800A52AC);
                break;
            case 5:
                func_8007CEBC(arg0, 0x34, 1, def->unk22, &arg0->unkD4, func_800A52AC);
                break;
            case 6:
                func_8007CEBC(arg0, 0x32, 1, def->unk22, &arg0->unkD4, func_800A52AC);
                break;
            case 7:
                func_8007CEBC(arg0, 0x36, 1, def->unk22, &arg0->unkD4, func_800A52AC);
                break;
            }
            break;
        }
        func_8007C134(arg0, 0, 1, D_8007BBFC);
        func_800A493C(arg0, def);
        arg0->unk6C.unkE = def->unk22;
        break;
    case 0x20:
        if (arg0->unk6C.unk0 == 0x38 && func_80054D24(&arg0->unk6C) != 0) {
            arg0->unk36 &= 0xFFEF;
        }
        func_8007C290(arg0, 0x38, 1, 0, 0, NULL, func_800A5894);
    slow:
        arg0->unk6C.unkE = 0x400;
        break;
    case 0x21:
        if (arg0->unk6C.unk0 == 0x2F && func_80054D24(&arg0->unk6C) != 0) {
            arg0->unk36 &= 0xFFEF;
        }
        func_8007D160(arg0, 0x2F, 1, 0x400, &arg0->unkD4, func_800A5A54);
        break;
    case 0x22:
        if ((u32)(arg0->unk6C.unk0 - 0x2D) >= 2) {
            arg0->unkD4 = D_8003EA48;
        }
        func_8007CD04(arg0, arg0->unk13D, 1, &arg0->unkD4, func_800A5D34);
        break;
    case 0x23:
        if (arg0->unk6C.unkC < 0) {
            if (func_80054D24(&arg0->unk6C) != 0) {
                arg0->unk36 &= 0xFFEF;
            }
            func_8007CD04(arg0, arg0->unk13D, -1, &arg0->unkD4, func_800A5D34);
        } else {
            func_8007CD04(arg0, arg0->unk13D, 1, &arg0->unkD4, func_800A5D34);
            arg0->unk6C.unkC = -1;
            arg0->unk6C.unk6 = arg0->unk28;
            arg0->unk6C.unk8 = arg0->unk2A;
        }
        break;
    case 0x80:
        func_8007D50C(arg0, arg0->unk6C.unk0, 1, 0x400, &arg0->unkD4, -1, D_8007C088);
        break;
    case 0x81:
        func_8007D4BC(arg0, arg0->unk6C.unk0, 0x400, &arg0->unkD4, -1, func_800A4FC4);
        break;
    }
    if (!(arg0->unk36 & 0x10)) {
        arg0->unk45 = arg1;
    }
}

void func_800A9F1C(OvActor *arg0) {
    arg0->unk58 = func_800A8BB8;
    arg0->unk5C = func_800A68C4;
    arg0->unk60 = func_800A8120;
    arg0->unk64 = func_800A857C;
    func_800A88BC(arg0);
}
