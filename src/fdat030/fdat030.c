#include "fdat030.h"

/* A plain step: turns (func_8007BBAC), then the state callback once the move is done. */
void func_800A1E18(OvActor *arg0) {
    func_8007BBAC(arg0);
    if (func_80055138(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

/* A spin step: runs the motion (func_80054DD4), counts its frames (unk2) down to the state callback, and speeds the spin
   (unkD4.unk0) up by unkD4.unk2. */
void func_800A1E6C(OvActor *arg0) {
    func_80054DD4(&arg0->unk6C);
    if (--arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
    arg0->unkD4.unk0 += arg0->unkD4.unk2;
}

/* Spins one way (at most 0x18 a frame). */
void func_800A1EE0(OvActor *arg0) {
    func_800A1E6C(arg0);
    if (arg0->unkD4.unk0 > 0x18) {
        arg0->unkD4.unk0 = 0x18;
    }
    arg0->unk10.unk2 += arg0->unkD4.unk0;
}

/* Spins the other way (at most 0x18 a frame). */
void func_800A1F30(OvActor *arg0) {
    func_800A1E6C(arg0);
    if (arg0->unkD4.unk0 < -0x18) {
        arg0->unkD4.unk0 = -0x18;
    }
    arg0->unk10.unk2 += arg0->unkD4.unk0;
}

INCLUDE_RODATA("asm/USA/fdat030/nonmatchings/fdat030", D_800A0DD0);

/* A bot's landing step (a motion callback; AC1 fdat002 func_801C4FD8): landing modes start the matching recovery motion
   (7, 0xA, 0xD, 0x18) with the motion's unkE 0x100; recovery modes restart it while the motion runs; mode 25 stops it
   (motion 0, unk2 4, spin cleared). Always 1. */
s32 func_800A1F80(OvActor *arg0) {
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
    case 15:
    case 17:
    case 19:
        func_8007C9B8(arg0, 0x18, 1, D_8007BD64);
        goto land;
    case 24:
        if (func_80054D24(&arg0->unk6C) == 0) {
            func_8007C9B8(arg0, 0x18, 1, D_8007BD64);
            goto wait;
        }
        return 1;
    case 9:
        func_8007C9B8(arg0, 0xA, 1, D_8007BD64);
        goto land;
    case 10:
        if (func_80054D24(&arg0->unk6C) == 0) {
            func_8007C9B8(arg0, 0xA, 1, D_8007BD64);
            goto wait;
        }
        return 1;
    case 12:
        func_8007C9B8(arg0, 0xD, 1, D_8007BD64);
        goto land;
    case 13:
        if (func_80054D24(&arg0->unk6C) == 0) {
            func_8007C9B8(arg0, 0xD, 1, D_8007BD64);
            goto wait;
        }
        return 1;
    case 25:
        func_80054AC8(&arg0->unk6C, 0, 1, 0x100);
        arg0->unk6C.unk2 = 4;
        arg0->unkD4.unk2 = 0;
        arg0->unkD4.unk0 = 0;
        return 1;
    }
    return 1;
}

/* A bot's motion-end step (AC1 fdat002 func_801C5128): landing modes restart the jump motion arg1 (unkE 0x100); in
   motion arg2, or arg3 and arg4, a finished motion (func_80054C04) fires arg1 with the shot D_800AD0A8, else goes on in
   arg2; otherwise a landing (func_800A1F80) starts arg2. */
void func_800A20D0(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    switch (arg0->unk6C.unk0) {
    case 2:
    case 4:
    case 6:
    case 9:
    case 12:
    case 15:
    case 17:
    case 19:
        func_8007C290(arg0, arg1, 1, 1, 0, NULL, func_800A1E18);
        arg0->unk6C.unkE = 0x100;
        return;
    }
    if (arg0->unk6C.unk0 == arg2) {
        if (func_80054C04(&arg0->unk6C) != 0) {
            func_8007C290(arg0, arg1, 1, 0, 2, D_800AD0A8, func_800A1E18);
            return;
        }
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A1E18);
        return;
    }
    if (arg0->unk6C.unk0 == arg3 || arg0->unk6C.unk0 == arg4) {
        if (func_80054C04(&arg0->unk6C) != 0) {
            func_8007C290(arg0, arg1, 1, 0, 2, D_800AD0A8, func_800A1E18);
            return;
        }
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A1E18);
        return;
    }
    if (func_800A1F80(arg0) != 0) {
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A1E18);
        arg0->unk6C.unkE = 0x100;
    }
}

/* A bot's state callback (unk58; AC1 fdat002 func_801C529C): by its state (arg1, or unk45 while flag 0x10 is set)
   picks its motions through func_800A20D0 (1-8), stands (0), strafes left or right (9, 10: from motion 0x19 a turn
   with func_800A1EE0 / func_800A1F30, else a strafe start), or takes a hit's knock-back (11); keeps the state in
   unk45. */
void func_800A2254(OvActor *arg0, s32 arg1) {
    s32 m;

    m = arg1;
    if (arg0->unk36 & 0x10) {
        m = arg0->unk45;
    }
    func_8007E238(arg0);
    switch (m) {
    case 1:
        func_800A20D0(arg0, 2, 1, 3, 5);
        break;
    case 2:
        func_800A20D0(arg0, 4, 3, 1, 5);
        break;
    case 3:
        func_800A20D0(arg0, 6, 5, 1, 3);
        break;
    case 6:
        func_800A20D0(arg0, 0xF, 0xE, 0x10, 0x12);
        break;
    case 7:
        func_800A20D0(arg0, 0x11, 0x10, 0xE, 0x12);
        break;
    case 8:
        func_800A20D0(arg0, 0x13, 0x12, 0xE, 0x10);
        break;
    case 4:
        func_800A20D0(arg0, 9, 8, 0xFF, 0xFF);
        break;
    case 5:
        func_800A20D0(arg0, 0xC, 0xB, 0xFF, 0xFF);
        break;
    case 0:
        if (func_800A1F80(arg0) != 0) {
            func_8007C134(arg0, 0, 1, D_8007BBFC);
            arg0->unk6C.unkE = 0x100;
        }
        break;
    case 9:
        if (arg0->unk6C.unk0 == 0x19) {
            func_8007C104(arg0, 2, func_800A1EE0);
            func_80054AC8(&arg0->unk6C, 0x19, 0, 0);
            arg0->unkD4.unk2 = 8;
            arg0->unk6C.unk2 = 2;
        } else if (func_800A1F80(arg0) != 0) {
            func_8007C20C(arg0, 0x19, 0, 2, 8, 0x20, func_800A1EE0);
        }
        break;
    case 10:
        if (arg0->unk6C.unk0 == 0x19) {
            func_8007C104(arg0, 3, func_800A1F30);
            func_80054AC8(&arg0->unk6C, 0x19, 0, 0);
            arg0->unkD4.unk2 = -8;
            arg0->unk6C.unk2 = 2;
        } else if (func_800A1F80(arg0) != 0) {
            func_8007C20C(arg0, 0x19, 0, 3, -8, -0x20, func_800A1F30);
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

/* A bot's aim at its link (AC1 fdat002 func_801C5580, MOA's ranges): from the muzzle (func_8007A1BC), a cast at the
   link (func_80079828) that hits eases the motion's aim (unk12, unk14) towards the hit's angles and clears unk16; 1 once
   both moved less than 16. A miss eases the aim back to 0. No muzzle point: the bare `return;` hands back
   func_8007A1BC's 0 (retail branches straight to the epilogue). */
s32 func_800A2538(OvActor *arg0, OvMuzzle *arg1) {
    OvHit hit;
    OvVec a;
    s16 o14;
    s16 o12;

    if (func_8007A1BC(arg0, &a, arg1->unk0, arg1->unk2, 1, 1) == 0) {
        return;
    }
    if (func_80079828(arg0->unk50, &a, arg0->unk10.unk2, 0, 0, arg0->unk36, 7000, -0x7FF, 0x7FF, -0x7FF, 0x7FF, &hit) != 0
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

/* A bot's line of fire: 1 when a cast from muzzle point 0xB (func_8007A1BC) reaches its link (func_80079828). */
s32 func_800A26D0(OvActor *arg0) {
    OvHit hit;
    OvVec a;

    if (func_8007A1BC(arg0, &a, 0, 0xB, 1, 1) != 0
        && func_80079828(arg0->unk50, &a, arg0->unk10.unk2, 0, 0, arg0->unk36, 10000, -0x200, 0x200, -0x200, 0x200, &hit) != 0
        && (hit.unk10.unk6 & 2)) {
        return 1;
    }
    return 0;
}

/* The sniper's attack step (unk60; the muzzle pair is one pointer, the crouched one `f + 1`): dying, its burst (func_8007B0D8) and the explosion. Its stance flips when the
   stance timer runs out (a new one of 128-255 frames). After the pause unk48, standing (motion unk18 0) it aims with
   the burst muzzle and, as the bot kind, fires a burst of 6 on every other frame; crouched (unk18 1) it aims with the
   second muzzle and fires one three-shot volley. While its line of fire holds (func_800A26D0) it counts down to the
   snipe, then fires a snipe shot on every fifth of its 20 frames (pairs of points) and starts the countdown again. */
void func_800A2784(OvActor *arg0) {
    OvFire *f;

    arg0->unk150 = 0;
    arg0->unk164 = 0;
    if (arg0->unk49 != 0xFF) {
        if (func_8007B0D8(arg0, D_800AD0F0) != 0) {
            func_8007EE04(arg0);
        }
        return;
    }
    if (--((OvBotVars *)&arg0->unk104)->unk11C == -1) {
        ((OvBotVars *)&arg0->unk104)->unk11C = func_8002C0F4() & 0xFF;
        if (((OvBotVars *)&arg0->unk104)->unk11C < 0x80) {
            ((OvBotVars *)&arg0->unk104)->unk11C = 0x80;
        }
        ((OvBotVars *)&arg0->unk104)->unk118 = ((OvBotVars *)&arg0->unk104)->unk118 == 0;
    }
    if (arg0->unk48 == 0) {
        f = D_800AD0B0;
        if (((OvBotVars *)&arg0->unk104)->unk118 == 0) {
            arg0->unk6C.unk18 = 0;
            if (func_800A2538(arg0, (OvMuzzle *)f) != 0) {
                if (arg0->unk47 == 0) {
                    if (func_8002C0F4() < 0xA3E && (func_8002C0F4() < 0x148 || func_8007DEA4(arg0) != 0)) {
                        arg0->unk47 = 6;
                    }
                } else {
                    if (arg0->unk47 & 1) {
                        func_8007D774(arg0, 0x17, ((OvBotDef *)arg0->unk0)->unk1C, ((OvBotDef *)arg0->unk0)->unk20,
                                      f, 1, 0, 1);
                        arg0->unk150 = 0xF;
                        arg0->unk152 = 0xB4;
                        arg0->unk153 = 0xA0;
                        arg0->unk154 = 0x8C;
                        arg0->unk164 |= 0x100;
                    }
                    if (arg0->unk47-- == 0) {
                        arg0->unk48 = 10;
                    }
                }
            }
        } else {
            arg0->unk6C.unk18 = 1;
            if (func_800A2538(arg0, (OvMuzzle *)(f + 1)) != 0) {
                if (arg0->unk47 == 0) {
                    if (func_8002C0F4() < 0xA3E && (func_8002C0F4() < 0x148 || func_8007DEA4(arg0) != 0)) {
                        arg0->unk47 = 1;
                    }
                } else {
                    func_8007D774(arg0, 0x17, 1000, 0, f + 1, 3, 0, 1, 0, 1, 0, 1);
                    arg0->unk150 = 0xF;
                    arg0->unk152 = 0xB4;
                    arg0->unk153 = 0xA0;
                    arg0->unk154 = 0x8C;
                    arg0->unk164 |= 0x40;
                    if (arg0->unk47-- == 0) {
                        arg0->unk48 = 1;
                    }
                }
            }
        }
    } else {
        arg0->unk48--;
    }
    if (func_800A26D0(arg0) != 0) {
        if (((OvBotVars *)&arg0->unk104)->unk110.w != 0) {
            ((OvBotVars *)&arg0->unk104)->unk110.w--;
        } else {
            if (((OvBotVars *)&arg0->unk104)->unk114 == 0) {
                ((OvBotVars *)&arg0->unk104)->unk114 = 0x14;
                return;
            }
            if (((OvBotVars *)&arg0->unk104)->unk114 % 5 == 0) {
                func_8007D774(arg0, 0x17, ((OvBotDef *)arg0->unk0)->unk1E, ((OvBotDef *)arg0->unk0)->unk21, D_800AD114, 1,
                              (((OvBotVars *)&arg0->unk104)->unk114 / 5 - 1) * 2,
                              (((OvBotVars *)&arg0->unk104)->unk114 / 5 - 1) * 2 + 1, 0, 0, arg0->unk50);
            }
            if (--((OvBotVars *)&arg0->unk104)->unk114 == 0) {
                ((OvBotVars *)&arg0->unk104)->unk110.w = 0x78;
            }
        }
    }
}

/* AC1 fdat002 func_801C5978 */
void func_800A2B30(s32 arg0, s32 arg1) {
    Sub801C4C94 vec;

    vec.unk0 = func_80015138(100) - 50;
    vec.unk4 = func_80015138(100) - 50;
    vec.unk2 = 0;
    func_8007B598(arg0, arg1, &vec);
}

/* A bot's message handler (unk5C; AC1 fdat002 func_801C59DC). 5: turns its state to the mirrored one (1-6, 2-8, 3-7,
   4-5); 1 and 2: sometimes dodges (func_800A2B30) one way or the other; 0x8100: nothing; any other while it is active
   (unk4B 1): far from its link it moves in (1), near it backs off (6), else a random move from func_80015138's roll.
   Always 0. */
s32 func_800A2B90(OvActor *arg0, s32 arg1, ...) {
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
                func_800A2B30((s32)arg0, 1);
            } else {
                func_800A2B30((s32)arg0, 6);
            }
        }
        break;
    default:
        if (arg0->unk4B == 1) {
            if (d >= 0x9C5) {
                func_800A2B30((s32)arg0, 1);
            } else if (d < 1000) {
                func_800A2B30((s32)arg0, 6);
            } else {
                switch (func_80015138(0x50)) {
                case 0 ... 5:
                    func_800A2B30((s32)arg0, 1);
                    break;
                case 6 ... 7:
                    func_800A2B30((s32)arg0, 2);
                    break;
                case 8 ... 9:
                    func_800A2B30((s32)arg0, 3);
                    break;
                case 10 ... 11:
                    func_800A2B30((s32)arg0, 4);
                    break;
                case 12 ... 13:
                    func_800A2B30((s32)arg0, 5);
                    break;
                case 14 ... 15:
                    func_800A2B30((s32)arg0, 6);
                    break;
                case 16 ... 17:
                    func_800A2B30((s32)arg0, 7);
                    break;
                case 18 ... 19:
                    func_800A2B30((s32)arg0, 8);
                    break;
                case 28 ... 31:
                    func_800A2B30((s32)arg0, 9);
                    break;
                case 32 ... 35:
                    func_800A2B30((s32)arg0, 10);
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
void func_800A2DB4(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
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

/* Starts a sniper bot: its state, message, attack and hit callbacks, the snipe's countdown 120, 20 shots, standing
   with a 60-frame stance timer, active, its strength x4, the clock; tells the callbacks as func_800A3E48 does. */
void func_800A2F3C(OvActor *arg0) {
    arg0->unk36 = 2;
    arg0->unk58 = func_800A2254;
    arg0->unk5C = func_800A2B90;
    arg0->unk60 = func_800A2784;
    arg0->unk64 = func_800A2DB4;
    ((OvBotVars *)&arg0->unk104)->unk110.w = 0x78;
    ((OvBotVars *)&arg0->unk104)->unk114 = 0x14;
    ((OvBotVars *)&arg0->unk104)->unk11C = 0x3C;
    arg0->unk6C.unk0 = 0;
    ((OvBotVars *)&arg0->unk104)->unk118 = 0;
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
}

/* A plain step: turns (func_8007BBAC), then the state callback once the move is done. */
void func_800A302C(OvActor *arg0) {
    func_8007BBAC(arg0);
    if (func_80055138(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

/* A spin step: runs the motion (func_80054DD4), counts its frames (unk2) down to the state callback, and speeds the spin
   (unkD4.unk0) up by unkD4.unk2. */
void func_800A3080(OvActor *arg0) {
    func_80054DD4(&arg0->unk6C);
    if (--arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
    arg0->unkD4.unk0 += arg0->unkD4.unk2;
}

/* Spins one way (at most 0x18 a frame). */
void func_800A30F4(OvActor *arg0) {
    func_800A3080(arg0);
    if (arg0->unkD4.unk0 > 0x18) {
        arg0->unkD4.unk0 = 0x18;
    }
    arg0->unk10.unk2 += arg0->unkD4.unk0;
}

/* Spins the other way (at most 0x18 a frame). */
void func_800A3144(OvActor *arg0) {
    func_800A3080(arg0);
    if (arg0->unkD4.unk0 < -0x18) {
        arg0->unkD4.unk0 = -0x18;
    }
    arg0->unk10.unk2 += arg0->unkD4.unk0;
}

/* The second bot kind's landing step (as func_800A1F80): landing modes 2-6 restart motion 7, 13-17 motion 0x12, 9 and
   11 motion 0; 7 and 18 restart while the motion runs; 19 stops it. Always 1. */
s32 func_800A3194(OvActor *arg0) {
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

/* The second bot kind's motion-end step (as func_800A32AC, its shot D_800AD134). */
void func_800A32AC(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    switch (arg0->unk6C.unk0) {
    case 2:
    case 4:
    case 6:
    case 9:
    case 11:
    case 13:
    case 15:
    case 17:
        func_8007C290(arg0, arg1, 1, 1, 0, NULL, func_800A302C);
        arg0->unk6C.unkE = 0x100;
        return;
    }
    if (arg0->unk6C.unk0 == arg2) {
        if (func_80054C04(&arg0->unk6C) != 0) {
            func_8007C290(arg0, arg1, 1, 0, 2, D_800AD134, func_800A302C);
            return;
        }
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A302C);
        return;
    }
    if (arg0->unk6C.unk0 == arg3 || arg0->unk6C.unk0 == arg4) {
        if (func_80054C04(&arg0->unk6C) != 0) {
            func_8007C290(arg0, arg1, 1, 0, 2, D_800AD134, func_800A302C);
            return;
        }
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A302C);
        return;
    }
    if (func_800A3194(arg0) != 0) {
        func_8007C290(arg0, arg2, 1, 0, 0, NULL, func_800A302C);
        arg0->unk6C.unkE = 0x100;
    }
}

/* The second bot kind's state callback (as func_800A3430, with its motions two lower from 6 on and strafe motion 0x13). */
void func_800A3430(OvActor *arg0, s32 arg1) {
    s32 m;

    m = arg1;
    if (arg0->unk36 & 0x10) {
        m = arg0->unk45;
    }
    func_8007E238(arg0);
    switch (m) {
    case 1:
        func_800A32AC(arg0, 2, 1, 3, 5);
        break;
    case 2:
        func_800A32AC(arg0, 4, 3, 1, 5);
        break;
    case 3:
        func_800A32AC(arg0, 6, 5, 1, 3);
        break;
    case 6:
        func_800A32AC(arg0, 0xD, 0xC, 0xE, 0x10);
        break;
    case 7:
        func_800A32AC(arg0, 0xF, 0xE, 0xC, 0x10);
        break;
    case 8:
        func_800A32AC(arg0, 0x11, 0x10, 0xC, 0xE);
        break;
    case 4:
        func_800A32AC(arg0, 9, 8, 0xFF, 0xFF);
        break;
    case 5:
        func_800A32AC(arg0, 0xB, 0xA, 0xFF, 0xFF);
        break;
    case 0:
        if (func_800A3194(arg0) != 0) {
            func_8007C134(arg0, 0, 1, D_8007BBFC);
            arg0->unk6C.unkE = 0x100;
        }
        break;
    case 9:
        if (arg0->unk6C.unk0 == 0x13) {
            func_8007C104(arg0, 2, func_800A30F4);
            func_80054AC8(&arg0->unk6C, 0x13, 0, 0);
            arg0->unkD4.unk2 = 8;
            arg0->unk6C.unk2 = 2;
        } else if (func_800A3194(arg0) != 0) {
            func_8007C20C(arg0, 0x13, 0, 2, 8, 0x20, func_800A30F4);
        }
        break;
    case 10:
        if (arg0->unk6C.unk0 == 0x13) {
            func_8007C104(arg0, 3, func_800A3144);
            func_80054AC8(&arg0->unk6C, 0x13, 0, 0);
            arg0->unkD4.unk2 = -8;
            arg0->unk6C.unk2 = 2;
        } else if (func_800A3194(arg0) != 0) {
            func_8007C20C(arg0, 0x13, 0, 3, -8, -0x20, func_800A3144);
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
s32 func_800A3714(OvActor *arg0, OvMuzzle *arg1) {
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

/* The bot kind's attack step (unk60; AC1 fdat002 func_801C56A8 without the snipe): dying, its burst (func_8007B0D8)
   and the explosion; after the pause unk48, aiming at its link (func_800A3714) starts a burst of 6 now and then, and
   fires on every other frame of it from its muzzle (the point alternating at 0x110), with the burst marks; the burst's
   end sets the pause to 10. */
void func_800A38B4(OvActor *arg0) {
    s32 n;

    arg0->unk150 = 0;
    arg0->unk164 = 0;
    if (arg0->unk49 != 0xFF) {
        if (func_8007B0D8(arg0, D_800AD1BC) != 0) {
            func_8007EE04(arg0);
        }
        return;
    }
    if (arg0->unk48 == 0) {
        if (func_800A3714(arg0, (OvMuzzle *)D_800AD13C) != 0) {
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
                                  D_800AD13C, 1, ((OvBotVars *)&arg0->unk104)->unk110.b,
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
void func_800A3A3C(s32 arg0, s32 arg1) {
    Sub801C4C94 vec;

    vec.unk0 = func_80015138(100) - 50;
    vec.unk4 = func_80015138(100) - 50;
    vec.unk2 = 0;
    func_8007B598(arg0, arg1, &vec);
}

/* The bot kind's message handler (as func_800A2B90). */
s32 func_800A3A9C(OvActor *arg0, s32 arg1, ...) {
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
                func_800A3A3C((s32)arg0, 1);
            } else {
                func_800A3A3C((s32)arg0, 6);
            }
        }
        break;
    default:
        if (arg0->unk4B == 1) {
            if (d >= 0x9C5) {
                func_800A3A3C((s32)arg0, 1);
            } else if (d < 1000) {
                func_800A3A3C((s32)arg0, 6);
            } else {
                switch (func_80015138(0x50)) {
                case 0 ... 5:
                    func_800A3A3C((s32)arg0, 1);
                    break;
                case 6 ... 7:
                    func_800A3A3C((s32)arg0, 2);
                    break;
                case 8 ... 9:
                    func_800A3A3C((s32)arg0, 3);
                    break;
                case 10 ... 11:
                    func_800A3A3C((s32)arg0, 4);
                    break;
                case 12 ... 13:
                    func_800A3A3C((s32)arg0, 5);
                    break;
                case 14 ... 15:
                    func_800A3A3C((s32)arg0, 6);
                    break;
                case 16 ... 17:
                    func_800A3A3C((s32)arg0, 7);
                    break;
                case 18 ... 19:
                    func_800A3A3C((s32)arg0, 8);
                    break;
                case 28 ... 31:
                    func_800A3A3C((s32)arg0, 9);
                    break;
                case 32 ... 35:
                    func_800A3A3C((s32)arg0, 10);
                    break;
                }
            }
        }
        break;
    }
    return 0;
}

/* The bot kind's hit callback (as func_800A2DB4). */
void func_800A3CC0(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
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
void func_800A3E48(OvActor *arg0) {
    arg0->unk36 = 2;
    arg0->unk58 = func_800A3430;
    arg0->unk5C = func_800A3A9C;
    arg0->unk60 = func_800A38B4;
    arg0->unk64 = func_800A3CC0;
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

/* This arena's actor definition: flags 0x101, def D_800AD1E0, the actor start (func_800AD05C), unk106 1, motion 2. */
void func_800A3F24(OvActor *arg0) {
    arg0->unk36 = 0x101;
    arg0->unk110 = &D_800AD1E0;
    func_800AD05C(arg0);
    arg0->unk106 = 1;
    func_80054AC8(&arg0->unk6C, 2, 0, 0);
}

void func_800A3F78(OvActor *arg0) {
    arg0->unk36 = 1;
    arg0->unk32 = 8;
}

/* AC1 fdat002 func_801C5EA8 */
void func_800A3F8C(OvArea *arg0, s32 arg1) {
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

s32 func_800A3FDC(OvArea *arg0, s32 arg1, OvMsgSrc **arg2, ...) {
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
                func_800A3F8C(arg0, arg1);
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
        func_800A3F8C(arg0, 0xA);
        break;
    }
    return 0;
}

/* 1 when the player (the first actor) stands on the lift (func_80012BAC). */
s32 func_800A4138(OvLift *arg0) {
    return func_80012BAC(&arg0->unk22, arg0->unk16, arg0->unk18, 0, &D_801E7248[0].unk8, D_801E7248[0].unk28,
                         D_801E7248[0].unk2A);
}

s32 func_800A4184(OvArea *arg0, s32 arg1) {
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
            D_800AD724.unk4 = (s16)t->unk1E <= 0 ? (t->unk1E += t->unk12, t->unk1C) : t->unk1A;
            func_80013C18(&D_800AD724, &t->unk8, k, dir);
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
            if (t->unk10 == 2 && t->unk11 >= t->unk13 && arg0->unk38->unkA == 0 && func_800A4138(t) != 0) {
                func_800A3F8C(arg0, 1);
            }
        }
        return 1;
    case 3:
        if (arg0->unk38->unkA == 0 && func_800A4138(t) == 0) {
            func_800A3F8C(arg0, 2);
        }
        return 0;
    }
    return 0;
}

/* A lift's step (its task's unk0): a lift that only the player calls (unkB 1) starts once he stands on it; then
   runs it by the area's message (func_800A4184); a step plays the moving sound at it, the stop the stopping sound. */
void func_800A44A0(OvArea *arg0) {
    if (arg0->unk38->unkB == 1 && arg0->unk2C->unk10 != 1 && func_800A4138(arg0->unk2C) != 0 &&
        arg0->unk2C->unk11 < arg0->unk2C->unk12) {
        D_801CFAB0[*arg0->unk28].unk30 &= ~0x100;
        func_800A3F8C(arg0, 1);
    }
    switch (func_800A4184(arg0, arg0->unk38->unk7)) {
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
void func_800A4608(OvArea *arg0) {
    u8 unused[0x90];
    OvLift *t;
    s32 w;
    s32 d;
    s32 h;

    t = (OvLift *)func_80077D28(0x1A);
    arg0->unk2C = t;
    t->unk0 = func_800A44A0;
    t->unk4 = func_800A3FDC;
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

/* A moving area's step: accelerate on each axis up to the top speed, move (func_80078138, or func_800785E8, which
   refuses a blocked step), and turn the acceleration around past either end of the run. The end test's result is
   an s16 (a narrow c is what gives retail's registers). */
void func_800A4710(OvArea *arg0) {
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
s32 func_800A49A8(OvArea *arg0, s32 arg1, s32 arg2, ...) {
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
                    D_800AD72C.unk11 = D_800AD730.unk11 = p->unk11 * 100;
                    func_8008CBC0(0, &v, D_800AD72C.unk11 & 0x3FC, p->unk11 * 2 - 1, (s32 *)&D_800AD72C);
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
void func_800A4CA8(OvArea *arg0) {
    u8 unused[0x90];
    OvMover *t;

    t = (OvMover *)func_80077D28(0x1C);
    arg0->unk2C = (OvLift *)t;
    t->unk0 = func_800A4710;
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
        arg0->unk2C->unk4 = func_800A49A8;
    }
}

/* Drops a spent trigger: adds its score, then either gives the area the box and unk1E it carries (keeping its count
   unk26) and drops its task, or removes the area (func_80072F18) unless its kind is 0x63 (then only the task). */
void func_800A4E30(OvArea *arg0) {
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

s32 func_800A4F2C(OvArea *arg0, s32 arg1, s32 arg2, ...) {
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
                    D_800AD734.unk11 = t->unk3 * 100;
                    func_8008CBC0(0, &v, D_800AD734.unk11 & 0x3FC, t->unk3 * 2 - 1, (s32 *)&D_800AD734);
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
                    func_800A4E30(arg0);
                    func_80090934(t->unk6, t->unk7, t->unk8, t->unkA, t->unkB);
                } else {
                    func_800A4E30(arg0);
                }
            } else {
                t->unk0 = d;
            }
        }
    }
    return 0;
}

/* Starts an area's trigger task (kind 0) with its handler. */
void func_800A513C(OvArea *arg0) {
    OvLift *task;

    task = func_80077D28(0);
    arg0->unk2C = task;
    task->unk4 = func_800A4F2C;
}

/* A zone's task step: hands its box (the position plus the corners x256) and its settings to func_800537D4. */
void func_800A5174(OvZone *arg0) {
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
void func_800A5254(OvZone *arg0) {
    OvLift *task;

    task = func_8007927C(0);
    arg0->unk14 = task;
    task->unk0 = func_800A5174;
}

/* A box trigger's step: its box from the centre and corners; while the battle runs (D_800A0DC2 not 0xFFFF) the player
   inside it sets the player's bit (box 0 also D_800AD8BC), and while D_800AD8BC holds, boxes 1 and 2 are kept in the
   player record. Box 1 also tells every other actor with flag 0x100 that is outside it (message 8 with the box). */
void func_800A528C(OvTrigBox *arg0) {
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
                D_800AD8BC = 1;
            }
        } else if (arg0->unk28 == 0) {
            D_800AD8BC = 0;
        }
        if (D_800AD8BC != 0) {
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
void func_800A55D8(OvZone *arg0) {
    OvLift *task;

    task = func_8007927C(0);
    arg0->unk14 = task;
    task->unk0 = func_800A528C;
}

/* Clears the callbacks of spawn record arg0's actor. */
void func_800A5610(s32 arg0) {
    OvActor *a;

    a = &D_801E65E8.unkC60[D_801E65E8.unk160[arg0].unk1];
    a->unk54 = NULL;
    a->unk58 = NULL;
    a->unk5C = NULL;
    a->unk60 = NULL;
    a->unk64 = NULL;
}

/* Runs the kind procedure of spawn record arg0's actor. */
void func_800A5668(s32 arg0) {
    OvActor *a;

    a = &D_801E65E8.unkC60[D_801E65E8.unk160[arg0].unk1];
    (*(D_800A0DB4->unk20 + a->unk8.unk6))(a);
}

/* Clears an area task's step and handler. */
void func_800A56E4(OvArea *arg0) {
    arg0->unk2C->unk0 = NULL;
    arg0->unk2C->unk4 = NULL;
}

/* Vertex arg2 of object arg1 of model arg0 + 0x104's TMD (the object as retail indexes it: 32 bytes on, 4 back). */
OvVec *func_800A56FC(s32 arg0, s32 arg1, s32 arg2) {
    OvModel *m;
    u8 *tmd;

    arg0 += 0x104;
    m = D_801B3D38.unk11C[arg0];
    tmd = (u8 *)m + m->unk8;
    return ((OvTmdObj *)(tmd + (arg1 * 32 + 0xC) - arg1 * 4))->unk0 + arg2;
}

/* The moving area's wake at depth arg1 (from 8): at each of its twelve model vertices D_800AD7F0 a splash
   (func_8008CE48 0x120) raised by a random share of the depth, a spray (func_80090294) and, at vertices 0x8F, 0x77,
   0x82 and 0x76, half the time a second splash (0x28). */
void func_800A5748(OvArea *arg0, s32 arg1) {
    OvVec p;
    OvVec v;
    OvVec w;
    OvVec r;
    s32 *idx;
    s32 n;
    s32 q;
    s32 i;
    s32 t;
    s32 k;
    s32 e;

    idx = D_800AD7F0;
    if (arg1 >= 8) {
        n = arg1;
        q = n >> 2;
        for (i = 11; i != -1; i--) {
            ((void (*)())func_80013C18)(func_800A56FC(arg0->unk1E, 0, *idx), &r, arg0->unk16);
            t = arg1 * ((func_8002C0F4() & 0xFFF) + 0x800) / 4096;
            p.unk0 = arg0->unk10 + (r.unk0 >> 2);
            p.unk2 = arg0->unk12 + (r.unk2 >> 2) + t;
            p.unk4 = arg0->unk14 + (r.unk4 >> 2);
            func_8008CE48(0, &p, 0x120, n, t * 4, 0, 0, 0, 0, 0, -1, NULL)->unk16 = 0;
            e = func_80015168(0x100);
            p.unk2 = 0;
            p.unk0 += e;
            e = func_80015168(0x100);
            v.unk4 = 0;
            v.unk0 = 0;
            v.unk2 = -q;
            p.unk4 += e;
            func_80090294(&p, &v, 0, n, q, 0x126, 0x30, 3);
            k = *idx;
            if ((k == 0x8F || k == 0x77 || k == 0x82 || k == 0x76) && func_80015138(100) > 50) {
                func_8008CE48(0, &p, 0x28, n, arg1, n >> 1, arg1 >> 1, -n >> 4, -arg1 >> 4, 0, -1, NULL);
            }
            idx++;
        }
    }
}

/* Sets an area's task step (x, y, z) and moves it (func_800785E8). */
void func_800A5984(OvArea *arg0, OvVec *arg1) {
    *(OvVec *)&arg0->unk2C->unk8 = *arg1;
    func_800785E8(arg0);
}

/* A swaying area's step: a random vector (func_8002C0E4), its y a sine (func_80028C34) of a countdown from 0x80
   scaled by 6, moved by func_800A5984. */
void func_800A59C8(OvArea *arg0) {
    OvVec v;

    func_8002C0E4(&v, 0, 8);
    if (D_800AD820 == 0) {
        D_800AD820 = 0x80;
        v.unk2 = 0;
    }
    v.unk2 = func_80028C34((D_800AD820 << 12) / 128) * 6 / 4096;
    func_800A5984(arg0, &v);
    D_800AD820--;
}

/* A moving area's path step: at a key's end the next key (its velocity and frames; -1 turns to swaying,
   func_800A5BBC 2), the move (func_800A5984), an engine sound by its depth, func_800A5748, and the key's change. */
void func_800A5A74(OvArea *arg0) {
    s32 h;
    s32 vol;

    if (D_800AD8C0.unk4 == 0) {
        D_800AD8C0.unk0++;
        if (D_800AD8C0.unk0->unk10 == -1) {
            func_800A5BBC(arg0, 2);
            return;
        }
        D_800AD8C0.unk4 = D_800AD8C0.unk0->unk10;
        D_800AD8C0.unk8 = D_800AD8C0.unk0->unk0;
    }
    func_800A5984(arg0, &D_800AD8C0.unk8);
    h = -arg0->unk12;
    vol = h >> 1;
    if (vol >= 0x100) {
        vol = 0xFF;
    }
    func_80052D88(0x42, (u8 *)0x6000, (OvVec *)&arg0->unk10, vol, 8000, 10000, 0);
    func_800A5748(arg0, h);
    D_800AD8C0.unk8.unk0 += D_800AD8C0.unk0->unk8.unk0;
    D_800AD8C0.unk8.unk2 += D_800AD8C0.unk0->unk8.unk2;
    D_800AD8C0.unk8.unk4 += D_800AD8C0.unk0->unk8.unk4;
    D_800AD8C0.unk4--;
}

/* Sets a moving area's step: 0 and 1 follow the paths D_800AD738 and D_800AD794 (func_800A5A74), 2 sways
   (func_800A59C8). */
void func_800A5BBC(OvArea *arg0, s32 arg1) {
    switch (arg1) {
    case 0:
        D_800AD8C0.unk0 = D_800AD738;
        D_800AD8C0.unk4 = D_800AD738[0].unk10;
        D_800AD8C0.unk8 = D_800AD738[0].unk0;
        arg0->unk2C->unk0 = func_800A5A74;
        arg0->unk2C->unk4 = NULL;
        break;
    case 1:
        D_800AD8C0.unk0 = D_800AD794;
        D_800AD8C0.unk4 = D_800AD794[0].unk10;
        D_800AD8C0.unk8 = D_800AD794[0].unk0;
        arg0->unk2C->unk0 = func_800A5A74;
        arg0->unk2C->unk4 = NULL;
        break;
    case 2:
        arg0->unk2C->unk0 = func_800A59C8;
        arg0->unk2C->unk4 = NULL;
        break;
    }
}

void func_800A5CAC(void) {
}

void func_800A5CB4(void) {
}

void func_800A5CBC(void) {
}

/* The cut's pad (fdat000 func_800A2A5C with node 5): while the player stands within 10 of its floor, holds the forward
   bits and turns toward node 5 while it is more than 255 away (unk290 pressed while it faces it within 127), else
   toward spawn record 4's actor; D_801F8E70.unkE drops to 1 once it faces the actor. */
void func_800A5CC4(s32 arg0) {
    OvVec p;
    OvVec d;
    OvVec e;
    OvActor *a;
    OvGraph *g;
    OvWorld *w;
    s32 t;
    s16 ang;

    w = &D_801E65E8;
    a = &D_801E65E8.unkC60[w->unk160[4].unk1];
    g = &D_801E46D8;
    p = *(OvVec *)&g->unk300[5];
    D_80045198.unk2 = D_80045198.unk0;
    D_80045198.unk6 = D_80045198.unk4;
    D_80045198.unk0 = 0;
    if (abs((s16)w->unkC60[0].unk2C - w->unkC60[0].unk8.unk2) < 11) {
        d.unk0 = p.unk0 - w->unkC60[0].unk8.unk0;
        d.unk4 = p.unk4 - w->unkC60[0].unk8.unk4;
        D_80045198.unk0 = D_80045198.unk2A0 | D_80045198.unk2A4;
        if (d.unk0 * d.unk0 + d.unk4 * d.unk4 > 0xFFFF) {
            s32 r;

            r = func_8002A4B4(d.unk4, d.unk0) - (u16)w->unkC60[0].unk10.unk2;
            t = (r + 0x400) & 0xFFF;
            ang = t;
            if (t > 0x800) {
                ang = t | 0xF000;
            }
            if (ang >= -0x7F && ang <= 0x7F) {
                D_80045198.unk0 |= D_80045198.unk290;
            }
            if (ang > 0x40) {
                D_80045198.unk0 |= D_80045198.unk292;
            } else if (ang < -0x40) {
                D_80045198.unk0 |= D_80045198.unk294;
            }
        } else {
            s32 r;

            e.unk0 = a->unk8.unk0 - w->unkC60[0].unk8.unk0;
            e.unk4 = a->unk8.unk4 - w->unkC60[0].unk8.unk4;
            r = func_8002A4B4(e.unk4, e.unk0) - 0x400;
            t = (r - (u16)w->unkC60[0].unk10.unk2) & 0xFFF;
            ang = t;
            if (t > 0x800) {
                ang = t | 0xF000;
            }
            if (ang > 0x40) {
                D_80045198.unk0 |= D_80045198.unk292;
            } else if (ang < -0x40) {
                D_80045198.unk0 |= D_80045198.unk294;
            } else if (D_801F8E70.unkE >= 2) {
                D_801F8E70.unkE = 1;
            }
        }
    }
    D_80045198.unk4 = D_80045198.unk0;
}

void func_800A5F3C(s32 arg0) {
    func_800A5CC4(arg0);
}

/* A lift's step while it moves: above the ground dust (func_80090294) from its points 8/3 and 0xB/0 along its last
   move and flag 0x20 at 0x42; every second frame a shake (func_8007E120) that fades with the height over 256, and the
   landing rumble within 64. */
void func_800A5F5C(OvActor *arg0) {
    OvVec m;
    OvVec n;
    OvVec v;
    s32 h;
    s32 s;

    func_8007A1BC(arg0, &m, 8, 3, 1, 0);
    func_8007A1BC(arg0, &n, 0xB, 0, 1, 0);
    if (arg0->unk8.unk2 > 0) {
        v.unk0 = arg0->unk20.unk0 - arg0->unk8.unk0;
        v.unk2 = arg0->unk20.unk2 - arg0->unk8.unk2;
        v.unk4 = arg0->unk20.unk4 - arg0->unk8.unk4;
        func_80090294(&m, &v, 0, 0x50, 10, 0x121, 12, 8);
        func_80090294(&n, &v, 0, 0x50, 10, 0x121, 12, 8);
        arg0->unk42 = 0x20;
    } else {
        arg0->unk42 = 0;
    }
    func_8007E238(arg0);
    arg0->unk2E = 0;
    if (++D_800AD828 == 2) {
        h = abs(arg0->unk8.unk2);
        if (h < 0x100) {
            s = ((0x100 - h) * 700) >> 8;
        }
        func_8007E120(arg0, 100, 3, 300, s, 75, s >> 2, -1);
        if (h < 0x40) {
            func_80052B24(0x40, NULL, &arg0->unk8, &v, 200000, 0x80E8, 0x84D0, 0, 0);
        }
        D_800AD828 = 0;
    }
}

/* Spawn record 6's actor gets flag 0x10 at 0x42 while it is above the ground (y > 0). */
void func_800A6174(void) {
    if (D_801E65E8.unkC60[D_801E65E8.unk160[6].unk1].unk8.unk2 > 0) {
        D_801E65E8.unkC60[D_801E65E8.unk160[6].unk1].unk42 = 0x10;
        return;
    }
    D_801E65E8.unkC60[D_801E65E8.unk160[6].unk1].unk42 = 0;
}

/* Spawn record 4's actor in the cut: placed at node 22 and restarted (func_8007C134) at frame 0; from frame 40 state
   0x40, from 60 by the player's x (beyond +700: 0x41 twelve frames in 16, short of +350: 0x44 ten in 16, else 0x4B)
   until it lands on motion 0x97; once landed func_800A6B5C runs it, opening area D_801D2070 ten frames on. */
void func_800A61BC(s32 arg0) {
    OvActor *a;

    a = &D_801E65E8.unkC60[D_801E65E8.unk160[4].unk1];
    if (D_800AD830 != 1) {
        if (D_800AD82C == 0) {
            a->unk8.unk0 = D_801E46D8.unk300[22].unk0;
            a->unk8.unk2 = D_801E46D8.unk300[22].unk2;
            a->unk8.unk4 = D_801E46D8.unk300[22].unk4;
            a->unkE4 = 0;
            a->unkF4 = 0;
            a->unkE8 = 0;
            a->unkF8 = 0;
            a->unkD4 = D_8003EA48;
            a->unk6C.unk30 = 0;
            a->unk6C.unk28 = 0;
            a->unk6C.unk20 = 0;
            a->unk10.unk2 = 0x400;
            a->unk4A = 0;
            a->unk45 = 0;
            func_8007C134(a, 0, 1, D_8007BBFC);
        } else if (D_800AD82C >= 40) {
            if (D_800AD82C >= 60) {
                if (a->unk30 == 0x97 && (s16)a->unk2C - a->unk8.unk2 < 2) {
                    a->unk4A = 0;
                    a->unk45 = 0;
                    D_800AD830 = 1;
                    D_800AD82C = 0;
                    goto next;
                }
                if (D_801E65E8.unkC60[0].unk8.unk0 + 700 < a->unk8.unk0 && D_800AD82C % 16 < 12) {
                    a->unk4A = 0x41;
                    a->unk45 = 0x41;
                } else if (a->unk8.unk0 < D_801E65E8.unkC60[0].unk8.unk0 + 350 && D_800AD82C % 16 < 10) {
                    a->unk4A = 0x44;
                    a->unk45 = 0x44;
                } else {
                    a->unk4A = 0x4B;
                    a->unk45 = 0x4B;
                }
            } else {
                a->unk4A = 0x40;
                a->unk45 = 0x40;
            }
        }
    } else {
        if (D_800AD82C == 10) {
            func_800A56E4(&D_801D2070);
            func_800A5BBC(&D_801D2070, 1);
        }
        func_800A6B5C(a, a->unk110);
        a->unk4A = 0;
        a->unk45 = 0;
    }
next:
    D_800AD82C++;
}

void func_800A63FC(s32 arg0) {
    func_800A61BC(arg0);
}

/* The stage's script: once D_800AD834 is 1, area D_801D2070 set up again, cut 0x200 and the camera reset; with spawn
   records 4-63 down (but 4-6) the lifts 0x84/0x85 set going (state 4); once lift 0x84 moves, record 5's actor removed,
   records 4 and 6 restarted with two cuts (func_800A5F3C, func_800A6174), the lifts at state 3 and message 0x25; record
   4's actor above 30000 or down opens the gate 0x12 with message 0x7B; record 6 down ends the stage (0x99) or, without
   the gate, fades to white over 60 frames and puts the player at node 0x15 for the last cut (func_800A63FC). Outside
   the battle the camera is kept below -0x100 and, with D_800453E8 bit 20, the player below 30000. */
void func_800A641C(void) {
    OvSpawn *r;
    OvSpawn *q;
    OvActor *a;
    s32 ok;
    s32 i;
    s32 v;

    if ((D_800AD844 <= 0 && (D_800A0DB0.unkC & 0x381)) || D_801E65E8.unkC60[0].unk168 == 0) {
        if (D_801EAA28.unk1C.unk2 >= -0xFF) {
            D_801EAA28.unk1C.unk2 = -0x100;
            D_801EAA28.unk8 |= 1;
        }
        if ((D_800453E8 >> 20) & 1 && D_801E65E8.unkC60[0].unk8.unk2 > 30000) {
            D_801E65E8.unkC60[0].unk8.unk2 = 30000;
        }
    } else {
        if (D_800AD834 == 1) {
            func_800A56E4(&D_801D2070);
            func_800A5BBC(&D_801D2070, 0);
            func_80093844(0x200);
            D_801EAA28.unk0 = 0;
            D_801EAA28.unk1C.unk0 = D_801B3D38.unk7858.unk0;
            D_801EAA28.unk1C.unk2 = D_801B3D38.unk7858.unk2;
            D_801EAA28.unk1C.unk4 = D_801B3D38.unk7858.unk4;
            D_801EAA28.unk24.unk0 = D_801B3D38.unk7860.unk0;
            D_800AD834 = 0;
            D_801EAA28.unk24.unk2 = D_801B3D38.unk7860.unk2;
            D_801EAA28.unk24.unk4 = D_801B3D38.unk7860.unk4;
        }
        func_8009105C();
        if (D_801E65E8.unkC60[0].unk8.unk2 > 0) {
            D_801E65E8.unkC60[0].unk42 = 0x20;
        } else {
            D_801E65E8.unkC60[0].unk42 = 0;
        }
        if (D_801EAA28.unk1C.unk2 >= -0xFF) {
            D_801EAA28.unk1C.unk2 = -0x100;
        }
        if (D_800AD838 == 0) {
            r = &D_801E65E8.unk160[4];
            ok = 1;
            for (i = 0x3B; i != -1; i--) {
                if (r->unk4[3] != -1 && r->unk0 != 3 && r != &D_801E65E8.unk160[4] && r != &D_801E65E8.unk160[5] &&
                    r != &D_801E65E8.unk160[6]) {
                    ok = 0;
                    break;
                }
                r++;
            }
            if (ok) {
                D_800AD838 = 1;
                D_801CFAB0[0x84].unk38->unk6 = 0;
                D_801CFAB0[0x85].unk38->unk6 = 0;
                D_801CFAB0[0x84].unk38->unkA = 4;
                D_801CFAB0[0x85].unk38->unkA = 4;
            }
        }
        if (D_800AD838 == 1 && D_801CFAB0[0x84].unk2C->unk10 != 0) {
            if (D_801E65E8.unk160[5].unk0 == 1) {
                func_8007EE04(&D_801E65E8.unkC60[D_801E65E8.unk160[5].unk1]);
            }
            func_8007ECEC(&D_801E65E8.unk160[4]);
            func_800A5610(4);
            D_800A0DB0.unkC |= 0x8000;
            func_80093844(0x1301, func_800A5F3C);
            D_800A0DB0.unkC &= ~0x8000;
            D_801CFAB0[0x84].unk38->unkA = 3;
            D_801CFAB0[0x85].unk38->unkA = 3;
            func_80093844(0x202);
            func_8007ECEC(&D_801E65E8.unk160[6]);
            func_800A5610(6);
            D_801E65E8.unkC60[D_801E65E8.unk160[6].unk1].unk60 = func_800A5F5C;
            D_801E65E8.unkC60[D_801E65E8.unk160[6].unk1].unk6C.unk18 = -1;
            func_80093844(0x903, func_800A6174);
            D_801EAA28.unk0 = 0;
            D_801EAA28.unk1C.unk0 = D_801B3D38.unk7858.unk0;
            D_801EAA28.unk1C.unk2 = D_801B3D38.unk7858.unk2;
            D_801EAA28.unk1C.unk4 = D_801B3D38.unk7858.unk4;
            D_801EAA28.unk24.unk0 = D_801B3D38.unk7860.unk0;
            D_801EAA28.unk24.unk2 = D_801B3D38.unk7860.unk2;
            D_801EAA28.unk24.unk4 = D_801B3D38.unk7860.unk4;
            func_80058B1C(0, 0, 0x25);
            func_800A5668(4);
            func_800A5668(6);
            D_800AD838 = -1;
        }
        if (D_800AD838 == -1 && D_800AD83C == 0) {
            q = &D_801E65E8.unk160[4];
            if (D_801E65E8.unkC60[q->unk1].unk8.unk2 > 30000) {
                func_8007EE04(&D_801E65E8.unkC60[q->unk1]);
                func_80058B1C(0, 200, 0x7B);
                func_800907D0(0x12);
                D_800AD83C = 1;
            }
            if (q->unk0 == 3) {
                func_80058B1C(0, 200, 0x7B);
                func_800907D0(0x12);
                D_800AD83C = 1;
            }
        }
        if (D_800AD840 == 0 && D_801E65E8.unk160[6].unk0 == 3) {
            if (D_800AD83C == 0) {
                D_800A0DC0 = 0x4000;
                D_800AD844 = 60;
            } else {
                func_80058B1C(0, 200, 0x99);
                func_80052490(0x80);
            }
            D_800AD840 = 1;
        }
        if (D_800AD844 > 0) {
            D_800AD844--;
            if (D_800AD844 < 0x20) {
                v = (0x20 - D_800AD844) * 8;
                if (v >= 0x100) {
                    v = 0xFF;
                }
                D_801B3D38.unk6A8A = v;
                D_801B3D38.unk6A89 = v;
                D_801B3D38.unk6A88 = v;
                D_801B3D38.unk6A8B = 2;
            }
            if (D_800AD844 == 0) {
                a = &D_801E65E8.unkC60[D_801E65E8.unk160[4].unk1];
                if (D_801E65E8.unk160[4].unk0 != 1) {
                    func_8007ECEC(&D_801E65E8.unk160[4]);
                }
                a->unk12E = -1;
                a->unk5C = NULL;
                a->unk64 = NULL;
                a->unk106 = 0;
                a->unk54 = NULL;
                D_801E65E8.unkC60[0].unk8.unk0 = D_801E46D8.unk300[0x15].unk0;
                D_801E65E8.unkC60[0].unk8.unk2 = D_801E46D8.unk300[0x15].unk2;
                D_801E65E8.unkC60[0].unk8.unk4 = D_801E46D8.unk300[0x15].unk4;
                func_8007E238(D_801E65E8.unkC60);
                D_801E65E8.unkC60[0].unk8.unk2 = D_801E65E8.unkC60[0].unk2C;
                D_801E65E8.unkC60[0].unkD4 = D_8003EA48;
                func_80054AC8(&D_801E65E8.unkC60[0].unk6C, 0, 0, 0);
                D_801E65E8.unkC60[0].unk42 = 0;
                D_801E65E8.unkC60[0].unk10.unk6 = func_8007438C(a->unk10.unk6, &a->unk8);
                D_801E65E8.unkC60[0].unk10.unk2 = 0xC00;
                D_800453B0 = 0;
                func_80093844(0x1304, func_800A63FC);
                func_80052490(0x80);
                D_800A0DC0 = 1;
                D_800AD844 = -2;
            }
        }
    }
}

/* The actor's per-frame sound: its def's unk3A while no hit mark shows, else unk3B at the bank's 0x1000. */
void func_800A6ADC(OvActor *arg0) {
    if (!(arg0->unk150 & 0xF)) {
        func_80052F78(arg0->unk110->unk3A, &arg0->unk8, 0x64, -0x50);
        return;
    }
    func_80052D88(arg0->unk110->unk3B, D_801EA9D0 + 0x1000, &arg0->unk8, 0x64, 0x1F40, 0x2710, -0x30);
}

void func_800A6B5C(OvActor *arg0, OvDef *arg1) {
    arg0->unk150 &= 0xFFF0;
    arg0->unk164 &= ~arg1->unk38;
}

void func_800A6B84(OvActor *arg0, OvDef *arg1) {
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

void func_800A6BF4(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 ^= 1 << arg1->unk2D;
}

void func_800A6C10(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 &= ~(1 << arg1->unk2D);
}

void func_800A6C30(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 |= 1 << arg1->unk6;
}

void func_800A6C4C(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 ^= 1 << arg1->unk6;
}

void func_800A6C68(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 &= ~(1 << arg1->unk6);
}

void func_800A6C88(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 ^= 1 << arg1->unk9;
}

void func_800A6CA4(OvActor *arg0, OvDef *arg1) {
    arg0->unk164 &= ~(1 << arg1->unk9);
}

void func_800A6CC4(OvActor *arg0, s32 arg1) {
    if (arg0->unk46 != 0xB0) {
        func_80053FEC(&arg0->unk6C, &arg0->unkD4);
        arg0->unkD4.unk2 = 0;
        arg0->unkD4.unk0 <<= 7;
        arg0->unkD4.unk4 <<= 7;
    }
    arg0->unk164 = 0;
    func_8007D160(arg0, arg1, 1, 0x200, &arg0->unkD4, func_800A71E4);
    arg0->unk45 = 0x41;
    arg0->unk4A = 0x41;
}

void func_800A6D5C(OvActor *arg0, s32 arg1, s32 arg2, s32 arg3, u16 *arg4) {
    OvVec v;
    s32 unused[2];
    OvVec r;
    OvVec out;
    OvVec w;
    s32 x;
    s32 z;
    s32 n;

    func_8007C104(arg0, 0x10, func_800A6F10);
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

void func_800A6F10(OvActor *arg0) {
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

void func_800A71E4(OvActor *arg0) {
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
            func_800A6ADC(arg0);
            func_800A6B84(arg0, def);
            goto low;
        }
    }
rise:
    t = arg0->unkD4.unk2 + 0x100;
    arg0->unkD4.unk2 = t;
    if ((s16)t >= 0x2581) {
        arg0->unkD4.unk2 = 0x2580;
    }
    func_800A6B5C(arg0, def);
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

void func_800A74CC(OvActor *arg0) {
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
    func_800A6ADC(arg0);
    func_800A6B84(arg0, def);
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

void func_800A77D0(OvActor *arg0, OvDef *arg1, OvBurst *arg2) {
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
void func_800A7AB4(OvActor *arg0) {
    OvDef *def;
    u32 f;
    s32 m;

    def = arg0->unk110;
    func_8007BBAC(arg0);
    if ((u32)((u16)arg0->unk6C.unkA - 3) < 9) {
        func_800A6ADC(arg0);
        func_800A6B84(arg0, def);
    } else {
        func_800A6B5C(arg0, def);
    }
    f = (u16)arg0->unk6C.unkA;
    if (f < 0x15) {
        if ((s16)f == 8) {
            func_80052F78(def->unk4A, &arg0->unk8, 0x78, 0);
        }
        func_800A6BF4(arg0, def);
    } else {
        func_800A6C10(arg0, def);
    }
    m = arg0->unk6C.unkA;
    if (def->unk46 < m && m < def->unk47) {
        func_800A77D0(arg0, def, &def->unk3C);
    } else if (m == def->unk46) {
        func_8007A1BC(arg0, &arg0->unk114, def->unk2C, def->unk2D, 2, 0, 1);
    } else if (m >= def->unk47) {
        if (arg0->unk4A != 0) {
            arg0->unk6C.unk2 = 1;
            arg0->unk36 &= 0xFFEF;
            func_800A6C10(arg0, def);
            func_800A6B5C(arg0, def);
        }
    }
    if (func_80055190(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->unk4A);
        }
    }
}

void func_800A7C74(OvActor *arg0) {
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
        func_800A6B84(arg0, def);
    } else {
        t = arg0->unkD4.unk2 + 0x100;
        arg0->unkD4.unk2 = t;
        if ((s16)t >= 0x2581) {
            arg0->unkD4.unk2 = 0x2580;
        }
        func_800A6B5C(arg0, def);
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
        func_800A6BF4(arg0, def);
    } else {
        func_800A6C10(arg0, def);
        func_800A6B5C(arg0, def);
    }
    m = arg0->unk6C.unkA;
    if (def->unk48 < m && m < def->unk49) {
        b = def->unk3C;
        b.unk2 *= 4;
        func_800A77D0(arg0, def, &b);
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
void func_800A7F54(OvActor *arg0) {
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
s32 func_800A8058(OvNode *arg0, s32 arg1) {
    if (arg0->unk28 == arg1) {
        return 1;
    }
    if (arg0->unk29 == arg1) {
        return 1;
    }
    if (*(u16 *)&arg0->unk28 == 0) {
        return 0;
    }
    if (arg0->unk28 != 0 && func_800A8058(&D_801E49D8[arg0->unk28], arg1)) {
        return 1;
    }
    if (arg0->unk29 != 0 && func_800A8058(&D_801E49D8[arg0->unk29], arg1)) {
        return 1;
    }
    return 0;
}

/* Depth of node arg1 below this node through its two links, counting from arg2; 9999 when unreachable. */
s32 func_800A8128(OvNode *arg0, s32 arg1, s32 arg2) {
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
        a = func_800A8128(&D_801E49D8[arg0->unk28], arg1, arg2);
    } else {
        a = 9999;
    }
    if (arg0->unk29 != 0) {
        b = func_800A8128(&D_801E49D8[arg0->unk29], arg1, arg2);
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
void func_800A8234(OvActor *arg0, s32 arg1, u32 *arg2) {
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
            (i == arg1 || func_800A8058(m, arg1))) {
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

s32 func_800A83FC(OvActor *arg0) {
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
        func_800A8234(arg0, arg0->unk12C, bits);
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

void func_800A879C(OvActor *arg0, s32 arg1) {
    if (arg0->unk12E == -1) {
        func_8007B598(arg0, arg1, &D_8003EA48);
    } else {
        func_8007B6FC(arg0, arg1, &D_801E49D8[arg0->unk12E]);
    }
}

/* Steers to node unk12E when one is set, else func_8007B684 (arg2 passed through). */
void func_800A87F8(OvActor *arg0, s32 arg1, OvVec *arg2) {
    if (arg0->unk12E == -1) {
        func_8007B684(arg0, arg1, arg2);
    } else {
        func_8007B6FC(arg0, arg1, &D_801E49D8[arg0->unk12E]);
    }
}

/* Steers to node unk12E when one is set, else func_8007B598 (arg2 passed through). */
void func_800A8850(OvActor *arg0, s32 arg1, OvVec *arg2) {
    if (arg0->unk12E == -1) {
        func_8007B598(arg0, arg1, arg2);
    } else {
        func_8007B6FC(arg0, arg1, &D_801E49D8[arg0->unk12E]);
    }
}

void func_800A88A8(OvActor *arg0, u32 arg1) {
    OvVec v;

    if (arg1 < 9) {
        if (arg0->unk46 == 0xB0) {
            func_800A879C(arg0, 0x38);
            return;
        }
        if (arg0->unk46 == 0xC0) {
            v.unk4 = 0;
            v.unk0 = 0;
            v.unk2 = 0x7FFF;
            func_800A87F8(arg0, 0x41, &v);
            return;
        }
        v.unk0 = func_80015138(0x1F4) - 0xFA;
        v.unk4 = func_80015138(0x1F4) - 0xFA;
        v.unk2 = 0;
        func_800A8850(arg0, arg1, &v);
        return;
    }
    if ((u32)(arg1 - 0x30) < 8) {
        if (arg0->unk46 == 0xC0) {
            v.unk4 = 0;
            v.unk0 = 0;
            v.unk2 = 0x7FFF;
            func_800A87F8(arg0, 0x41, &v);
            return;
        }
        func_800A879C(arg0, arg1);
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
                func_800A87F8(arg0, arg1, &v);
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
            func_800A87F8(arg0, 0x40, &v);
        }
    }
}

s32 func_800A8AE4(OvActor *arg0, s32 arg1, ...) {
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
            x = func_800A8128(&D_801E46D8.unk300[n->unk28], arg0->unk12C, 0);
            if (func_800A8128(&D_801E46D8.unk300[n->unk29], arg0->unk12C, 0) >= x) {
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
        if (arg0->unk106 != 0 && func_800A83FC(arg0) != 0) {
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
            func_800A88A8(arg0, k[def->unk397]);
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

s32 func_800A9040(OvActor *arg0, OvAttack *arg1, s32 arg2, s32 arg3) {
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

void func_800A92C8(OvActor *arg0, OvAttack *arg1) {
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
    hit = func_800A9040(arg0, arg1, 0, t->unk0);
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
                        func_800A6D5C(arg0, 0, 0, 0x100, (u16 *)&arg0->unkD4);
                    }
                }
                switch (arg1->unk2 & 0xF) {
                default:
                    goto shot;
                case 0:
                    func_8008C038(arg0, &arg1->unk22, seg, &seg[1], t->unk0, arg1->unk12, 7, D_800AD848, 0x14, 3, 0x78,
                                  D_800AD84C, D_800AD850, 0, 4);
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
                    func_8008C038(arg0, &arg1->unk22, seg, &seg[1], t->unk0, arg1->unk12, 7, D_800AD854, 0x14, 3, 0x78,
                                  D_800AD858, D_800AD85C, 0, 4);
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

void func_800A9AA4(OvActor *arg0, OvAttack *arg1) {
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
    hit = func_800A9040(arg0, arg1, 0, spd);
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

void func_800A9E48(OvActor *arg0, OvAttack *arg1) {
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
            func_800A9040(arg0, arg1, 0, 0);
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
s32 func_800AA1B8(OvActor *arg0, OvVec *arg1) {
    s32 dx;
    s32 dy;
    s32 dz;

    dx = arg1->unk0 - arg0->unk8.unk0;
    dy = arg1->unk2 - arg0->unk8.unk2;
    dz = arg1->unk4 - arg0->unk8.unk4;
    return abs(dx) + abs(dy) + abs(dz);
}

void func_800AA20C(OvActor *arg0) {
    OvPoint pts[3];
    OvPoint *p;
    s32 i;

    if (func_8005C5A0(arg0->unk68, arg0->unk8.unk6 + 0x80, &arg0->unk8, &arg0->unk10, 2, pts) != 0) {
        for (i = 2, p = pts; i != 0; i--, p++) {
            func_8008D0C4(0, &p->unk4, 0x29, 0x14, (func_8002C0F4() & 1) + 3, D_800AD860, D_800A0DC6, D_800AD868, D_800AD86C)->unk16 = 0x50;
        }
    }
}

s32 func_800AA2E8(OvActor *arg0) {
    OvDef *def;

    def = arg0->unk110;
    func_800AA20C(arg0);
    return func_8007B0D8(arg0, &D_800AD874[def->unk4B]);
}

void func_800AA340(OvActor *arg0) {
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
        if (func_800AA2E8(arg0) != 0) {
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
            func_800A9AA4(arg0, a);
            break;
        case 1:
            func_800A9E48(arg0, a);
            break;
        case 2:
            func_800A92C8(arg0, a);
            break;
        }
    }
}

void func_800AA79C(OvActor *arg0, OvShot *arg1, s32 arg2, s32 arg3, s32 arg4) {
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
            func_8007CD04(arg0, arg0->unk13D, 1, &arg0->unkD4, func_800A7F54);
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
            func_8007D4BC(arg0, k, 0x400, &arg0->unkD4, func_8007B354(arg0, arg1->unk4), func_800A71E4);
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

void func_800AAADC(OvActor *arg0) {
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

void func_800AAB78(OvActor *arg0) {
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
s32 func_800AACB0(OvActor *arg0) {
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

void func_800AADD8(OvActor *arg0, s32 arg1) {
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
            func_800A6CC4(arg0, 0x1A);
            return;
        case 3:
        case 4:
        case 0x34:
            func_800A6CC4(arg0, 0x20);
            return;
        case 5:
        case 6:
        case 0x35:
            func_800A6CC4(arg0, 0x21);
            return;
        case 0xE:
        case 0xF:
        case 0x31:
            func_800A6CC4(arg0, 0x1B);
            return;
        case 0x10:
        case 0x11:
        case 0x36:
            func_800A6CC4(arg0, 0x22);
            return;
        case 0x12:
        case 0x13:
        case 0x37:
            func_800A6CC4(arg0, 0x23);
            return;
        case 8:
        case 9:
        case 0x32:
            func_800A6CC4(arg0, 0x1C);
            return;
        case 0xB:
        case 0xC:
        case 0x33:
            func_800A6CC4(arg0, 0x1D);
            return;
        case 0x2D:
        case 0x2E:
            arg0->unk36 &= 0xFFEF;
            func_800A6CC4(arg0, 0x18);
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
                func_8007C290(arg0, 2, 1, 0, 2, def->unk1, func_800AAB78);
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
            if (func_800AACB0(arg0) != 0) {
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
                func_8007C290(arg0, 4, 1, 0, 2, def->unk1, func_800AAB78);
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
            if (func_800AACB0(arg0) != 0) {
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
                func_8007C290(arg0, 6, 1, 0, 2, def->unk1, func_800AAB78);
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
            if (func_800AACB0(arg0) != 0) {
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
                func_8007C290(arg0, 0xF, 1, 0, 2, def->unk1, func_800AAB78);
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
            if (func_800AACB0(arg0) != 0) {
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
                func_8007C290(arg0, 0x11, 1, 0, 2, def->unk1, func_800AAB78);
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
            if (func_800AACB0(arg0) != 0) {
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
                func_8007C290(arg0, 0x13, 1, 0, 2, def->unk1, func_800AAB78);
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
            if (func_800AACB0(arg0) != 0) {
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
                func_8007C290(arg0, 9, 1, 0, 2, def->unk1, func_800AAB78);
            } else {
                func_8007C290(arg0, 8, 1, 0, 0, NULL, D_8007BCBC);
            }
            break;
        default:
            if (func_800AACB0(arg0) != 0) {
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
                func_8007C290(arg0, 0xC, 1, 0, 2, def->unk1, func_800AAB78);
            } else {
                func_8007C290(arg0, 0xB, 1, 0, 0, NULL, D_8007BCBC);
            }
            break;
        default:
            if (func_800AACB0(arg0) != 0) {
                func_8007C290(arg0, 0xB, 1, 0, 0, NULL, D_8007BCBC);
                arg0->unk6C.unkE = def->unk22;
                break;
            }
            break;
        }
        break;
    case 0:
        if (func_800AACB0(arg0) != 0) {
            func_8007C134(arg0, 0, 1, D_8007BBFC);
            arg0->unk6C.unkE = def->unk22;
            break;
        }
        break;
    case 0x40:
        if (arg0->unk46 != 0xC0) {
            if (func_800AACB0(arg0) != 0) {
                if (arg0->unk6C.unk0 == 0x38) {
                    func_8007C62C(arg0, 0x16, 1, 0xFF, def->unkD, D_8007BCBC);
                    goto slow;
                }
                func_8007C62C(arg0, 0x16, 1, 0xFF, def->unkD, D_8007BCBC);
            }
        } else {
        stagger:
            func_8007D160(arg0, 0x19, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        }
        break;
    case 0x41:
        func_8007D160(arg0, 0x1A, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x42:
        func_8007D160(arg0, 0x20, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x43:
        func_8007D160(arg0, 0x21, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x44:
        func_8007D160(arg0, 0x1B, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x45:
        func_8007D160(arg0, 0x22, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x46:
        func_8007D160(arg0, 0x23, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x47:
        func_8007D160(arg0, 0x1C, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x48:
        func_8007D160(arg0, 0x1D, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x4B:
        func_8007D160(arg0, 0x18, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x60:
        func_800A6B5C(arg0, def);
        if (arg0->unk6C.unk0 != 0x17) {
            arg0->unk164 = 0;
            arg0->unk150 = 0;
            func_80052F78(0xE, &arg0->unk8, 60, 0);
        }
        switch (k) {
        case 1:
            func_8007C290(arg0, 2, 1, 0, 2, def->unk1, func_800AAB78);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 2:
            func_8007C290(arg0, 4, 1, 0, 2, def->unk1, func_800AAB78);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 3:
            func_8007C290(arg0, 6, 1, 0, 2, def->unk1, func_800AAB78);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 6:
            func_8007C290(arg0, 0xF, 1, 0, 2, def->unk1, func_800AAB78);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 7:
            func_8007C290(arg0, 0x11, 1, 0, 2, def->unk1, func_800AAB78);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 8:
            func_8007C290(arg0, 0x13, 1, 0, 2, def->unk1, func_800AAB78);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 4:
            func_8007C290(arg0, 9, 1, 0, 2, def->unk1, func_800AAB78);
            arg1 = k;
            arg0->unk6C.unkE = def->unk22;
            arg0->unk36 &= 0xFFEF;
            break;
        case 5:
            func_8007C290(arg0, 0xC, 1, 0, 2, def->unk1, func_800AAB78);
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
        func_800A6B5C(arg0, def);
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
        func_8007CEBC(arg0, 0x30, 1, def->unk22, &arg0->unkD4, func_800A74CC);
        break;
    case 0x31:
        func_8007CEBC(arg0, 0x34, 1, def->unk22, &arg0->unkD4, func_800A74CC);
        break;
    case 0x32:
        func_8007CEBC(arg0, 0x35, 1, def->unk22, &arg0->unkD4, func_800A74CC);
        break;
    case 0x35:
        func_8007CEBC(arg0, 0x31, 1, def->unk22, &arg0->unkD4, func_800A74CC);
        break;
    case 0x37:
        func_8007CEBC(arg0, 0x37, 1, def->unk22, &arg0->unkD4, func_800A74CC);
        break;
    case 0x33:
        func_8007CEBC(arg0, 0x32, 1, def->unk22, &arg0->unkD4, func_800A74CC);
        break;
    case 0x34:
        func_8007CEBC(arg0, 0x33, 1, def->unk22, &arg0->unkD4, func_800A74CC);
        break;
    case 0x36:
        func_8007CEBC(arg0, 0x36, 1, def->unk22, &arg0->unkD4, func_800A74CC);
        break;
    case 0x38:
        if ((arg0->unkD4.unk0 >= 0 ? arg0->unkD4.unk0 : -arg0->unkD4.unk0) >= 21
            || (arg0->unkD4.unk4 >= 0 ? arg0->unkD4.unk4 : -arg0->unkD4.unk4) >= 21) {
            r = -func_8002A4B4(arg0->unkD4.unk0, arg0->unkD4.unk4);
            r = r - arg0->unk10.unk2 + 0x100;
            switch (r >> 9 & 7) {
            case 0:
                func_8007CEBC(arg0, 0x31, 1, def->unk22, &arg0->unkD4, func_800A74CC);
                break;
            case 1:
                func_8007CEBC(arg0, 0x37, 1, def->unk22, &arg0->unkD4, func_800A74CC);
                break;
            case 2:
                func_8007CEBC(arg0, 0x33, 1, def->unk22, &arg0->unkD4, func_800A74CC);
                break;
            case 3:
                func_8007CEBC(arg0, 0x35, 1, def->unk22, &arg0->unkD4, func_800A74CC);
                break;
            case 4:
                func_8007CEBC(arg0, 0x30, 1, def->unk22, &arg0->unkD4, func_800A74CC);
                break;
            case 5:
                func_8007CEBC(arg0, 0x34, 1, def->unk22, &arg0->unkD4, func_800A74CC);
                break;
            case 6:
                func_8007CEBC(arg0, 0x32, 1, def->unk22, &arg0->unkD4, func_800A74CC);
                break;
            case 7:
                func_8007CEBC(arg0, 0x36, 1, def->unk22, &arg0->unkD4, func_800A74CC);
                break;
            }
            break;
        }
        func_8007C134(arg0, 0, 1, D_8007BBFC);
        func_800A6B5C(arg0, def);
        arg0->unk6C.unkE = def->unk22;
        break;
    case 0x20:
        if (arg0->unk6C.unk0 == 0x38 && func_80054D24(&arg0->unk6C) != 0) {
            arg0->unk36 &= 0xFFEF;
        }
        func_8007C290(arg0, 0x38, 1, 0, 0, NULL, func_800A7AB4);
    slow:
        arg0->unk6C.unkE = 0x400;
        break;
    case 0x21:
        if (arg0->unk6C.unk0 == 0x2F && func_80054D24(&arg0->unk6C) != 0) {
            arg0->unk36 &= 0xFFEF;
        }
        func_8007D160(arg0, 0x2F, 1, 0x400, &arg0->unkD4, func_800A7C74);
        break;
    case 0x22:
        if ((u32)(arg0->unk6C.unk0 - 0x2D) >= 2) {
            arg0->unkD4 = D_8003EA48;
        }
        func_8007CD04(arg0, arg0->unk13D, 1, &arg0->unkD4, func_800A7F54);
        break;
    case 0x23:
        if (arg0->unk6C.unkC < 0) {
            if (func_80054D24(&arg0->unk6C) != 0) {
                arg0->unk36 &= 0xFFEF;
            }
            func_8007CD04(arg0, arg0->unk13D, -1, &arg0->unkD4, func_800A7F54);
        } else {
            func_8007CD04(arg0, arg0->unk13D, 1, &arg0->unkD4, func_800A7F54);
            arg0->unk6C.unkC = -1;
            arg0->unk6C.unk6 = arg0->unk28;
            arg0->unk6C.unk8 = arg0->unk2A;
        }
        break;
    case 0x80:
        func_8007D50C(arg0, arg0->unk6C.unk0, 1, 0x400, &arg0->unkD4, -1, D_8007C088);
        break;
    case 0x81:
        func_8007D4BC(arg0, arg0->unk6C.unk0, 0x400, &arg0->unkD4, -1, func_800A71E4);
        break;
    }
    if (!(arg0->unk36 & 0x10)) {
        arg0->unk45 = arg1;
    }
}

void func_800AC13C(OvActor *arg0) {
    arg0->unk58 = func_800AADD8;
    arg0->unk5C = func_800A8AE4;
    arg0->unk60 = func_800AA340;
    arg0->unk64 = func_800AA79C;
    func_800AAADC(arg0);
}

/* The second engine's stop (AC1 fdat008 func_801CAFB8): from a standing or landing motion with a drift it starts
   motion 0 and says 0; else 1. */
s32 func_800AC188(OvActor *arg0) {
    switch (arg0->unk6C.unk0) {
    case 0:
    case 2:
    case 4:
    case 6:
    case 9:
    case 12:
    case 15:
    case 17:
    case 19:
        if (arg0->unkD4.unk0 != 0 || arg0->unkD4.unk4 != 0) {
            func_800A6D5C(arg0, 0, 0, 0x100, (u16 *)&arg0->unkD4);
            return 0;
        }
    }
    return 1;
}

/* The second engine's actor state callback (unk58; AC1 fdat008 func_801CB03C, a hovering walker): a motion 0x16 that
   ends turns its knock-back into a stagger (motion 0x19). Out of the hit modes (0xC0, 0x60-0x61) it falls (mode 0x4B)
   once no floor lies 50 below it (func_8007AB64); then (or when it has landed from mode 0x40) its current motion picks
   the matching landing (func_800A6CC4, climb cleared), or from motion 21 a hover-step (0x49/0x4A by side). Otherwise
   by state: 0-8 start their move (func_800A6D5C) at once or after the stop (func_800AC188), 0x20-0x21 kneel and turn,
   0x40-0x4B the hover motions, 0x60-0x61 the hit reactions, 0x80-0x81 the knock-downs. */
void func_800AC210(OvActor *arg0, s32 arg1) {
    OvVec v;
    OvDef *def;
    s32 r;

    def = arg0->unk110;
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
    } else if (arg0->unk46 != 0xC0 && arg1 != 0x60 && arg1 != 0x61) {
        if (arg0->unk4A != 0x40) {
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
            arg0->unk36 &= 0xFFEF;
        }
        arg0->unk150 = 0;
        arg0->unk164 = 0;
        switch (arg0->unk6C.unk0) {
        case 2:
            arg0->unkD4.unk2 = 0;
            func_800A6CC4(arg0, 0x1A);
            return;
        case 4:
            arg0->unkD4.unk2 = 0;
            func_800A6CC4(arg0, 0x20);
            return;
        case 6:
            arg0->unkD4.unk2 = 0;
            func_800A6CC4(arg0, 0x21);
            return;
        case 15:
            arg0->unkD4.unk2 = 0;
            func_800A6CC4(arg0, 0x1B);
            return;
        case 17:
            arg0->unkD4.unk2 = 0;
            func_800A6CC4(arg0, 0x22);
            return;
        case 19:
            arg0->unkD4.unk2 = 0;
            func_800A6CC4(arg0, 0x23);
            return;
        case 9:
            arg0->unkD4.unk2 = 0;
            func_800A6CC4(arg0, 0x1C);
            return;
        case 12:
            arg0->unkD4.unk2 = 0;
            func_800A6CC4(arg0, 0x1D);
            return;
        case 21:
            arg0->unkD4 = D_8003EA48;
            if (arg0->unk46 == 2) {
                func_8007D160(arg0, 0x1E, 1, 0x200, &arg0->unkD4, func_800A71E4);
                r = 0x49;
            } else {
                func_8007D160(arg0, 0x1F, 1, 0x200, &arg0->unkD4, func_800A71E4);
                r = 0x4A;
            }
            arg0->unk45 = r;
            arg0->unk4A = r;
            return;
        case 0: /* no code: retail's table starts at 0 */
        default:
            break;
        }
    }
state:
    switch (arg1) {
    case 1:
        switch (arg0->unk6C.unk0) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_800A6D5C(arg0, 2, 0, 0x100, (u16 *)&arg0->unkD4);
            break;
        default:
            if (func_800AC188(arg0) != 0) {
                func_800A6D5C(arg0, 2, 0, 0x100, (u16 *)&arg0->unkD4);
            }
            break;
        }
        break;
    case 2:
        switch (arg0->unk6C.unk0) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_800A6D5C(arg0, 4, 0, 0x100, (u16 *)&arg0->unkD4);
            break;
        default:
            if (func_800AC188(arg0) != 0) {
                func_800A6D5C(arg0, 4, 0, 0x100, (u16 *)&arg0->unkD4);
            }
            break;
        }
        break;
    case 3:
        switch (arg0->unk6C.unk0) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_800A6D5C(arg0, 6, 0, 0x100, (u16 *)&arg0->unkD4);
            break;
        default:
            if (func_800AC188(arg0) != 0) {
                func_800A6D5C(arg0, 6, 0, 0x100, (u16 *)&arg0->unkD4);
            }
            break;
        }
        break;
    case 6:
        switch (arg0->unk6C.unk0) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_800A6D5C(arg0, 0xF, 0, 0x100, (u16 *)&arg0->unkD4);
            break;
        default:
            if (func_800AC188(arg0) != 0) {
                func_800A6D5C(arg0, 0xF, 0, 0x100, (u16 *)&arg0->unkD4);
            }
            break;
        }
        break;
    case 7:
        switch (arg0->unk6C.unk0) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_800A6D5C(arg0, 0x11, 0, 0x100, (u16 *)&arg0->unkD4);
            break;
        default:
            if (func_800AC188(arg0) != 0) {
                func_800A6D5C(arg0, 0x11, 0, 0x100, (u16 *)&arg0->unkD4);
            }
            break;
        }
        break;
    case 8:
        switch (arg0->unk6C.unk0) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_800A6D5C(arg0, 0x13, 0, 0x100, (u16 *)&arg0->unkD4);
            break;
        default:
            if (func_800AC188(arg0) != 0) {
                func_800A6D5C(arg0, 0x13, 0, 0x100, (u16 *)&arg0->unkD4);
            }
            break;
        }
        break;
    case 4:
        switch (arg0->unk6C.unk0) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_800A6D5C(arg0, 9, 0, 0x100, (u16 *)&arg0->unkD4);
            break;
        default:
            if (func_800AC188(arg0) != 0) {
                func_800A6D5C(arg0, 9, 0, 0x100, (u16 *)&arg0->unkD4);
            }
            break;
        }
        break;
    case 5:
        switch (arg0->unk6C.unk0) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_800A6D5C(arg0, 0xC, 0, 0x100, (u16 *)&arg0->unkD4);
            break;
        default:
            if (func_800AC188(arg0) != 0) {
                func_800A6D5C(arg0, 0xC, 0, 0x100, (u16 *)&arg0->unkD4);
            }
            break;
        }
        break;
    case 0:
        switch (arg0->unk6C.unk0) {
        default:
            if (func_800AC188(arg0) == 0) {
                break;
            }
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 12:
        case 15:
        case 17:
        case 19:
            func_800A6D5C(arg0, 0, 0, 0x100, (u16 *)&arg0->unkD4);
            break;
        }
        break;
    case 0x40:
        if (arg0->unk46 != 0xC0) {
            if (def->unk0 == 1) {
                arg0->unkD4.unk2 = 0;
                goto stagger;
            }
            if (func_800AC188(arg0) != 0) {
                if (arg0->unk6C.unk0 == 0x38) {
                    func_8007C62C(arg0, 0x16, 1, 0xFF, def->unkD, D_8007BCBC);
                    goto slow;
                }
                func_8007C62C(arg0, 0x16, 1, 0xFF, def->unkD, D_8007BCBC);
            }
        } else {
        stagger:
            func_8007D160(arg0, 0x19, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        }
        break;
    case 0x41:
        func_8007D160(arg0, 0x1A, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x42:
        func_8007D160(arg0, 0x20, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x43:
        func_8007D160(arg0, 0x21, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x44:
        func_8007D160(arg0, 0x1B, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x45:
        func_8007D160(arg0, 0x22, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x46:
        func_8007D160(arg0, 0x23, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x47:
        func_8007D160(arg0, 0x1C, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x48:
        func_8007D160(arg0, 0x1D, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x49:
        func_8007D160(arg0, 0x1E, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x4A:
        func_8007D160(arg0, 0x1F, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x4B:
        func_8007D160(arg0, 0x18, 1, def->unk22, &arg0->unkD4, func_800A71E4);
        break;
    case 0x60:
        func_8007FFC8(arg0);
        if (arg0->unk6C.unk0 != 0x17) {
            arg0->unk164 = 0;
            arg0->unk150 = 0;
            func_80052F78(0xE, &arg0->unk8, 60, 0);
        }
        switch (arg0->unk6C.unk0) {
        case 0x18:
        case 0x19:
            func_800A6D5C(arg0, 0, 0, 0x100, (u16 *)&arg0->unkD4);
            arg1 = 0;
            arg0->unk36 &= 0xFFEF;
            break;
        case 0x1A:
            func_800A6D5C(arg0, 2, 0, 0x100, (u16 *)&arg0->unkD4);
            arg1 = 1;
            arg0->unk36 &= 0xFFEF;
            break;
        case 0x20:
            func_800A6D5C(arg0, 4, 0, 0x100, (u16 *)&arg0->unkD4);
            arg1 = 2;
            arg0->unk36 &= 0xFFEF;
            break;
        case 0x21:
            func_800A6D5C(arg0, 6, 0, 0x100, (u16 *)&arg0->unkD4);
            arg1 = 3;
            arg0->unk36 &= 0xFFEF;
            break;
        case 0x1B:
            func_800A6D5C(arg0, 0xF, 0, 0x100, (u16 *)&arg0->unkD4);
            arg1 = 6;
            arg0->unk36 &= 0xFFEF;
            break;
        case 0x22:
            func_800A6D5C(arg0, 0x11, 0, 0x100, (u16 *)&arg0->unkD4);
            arg1 = 7;
            arg0->unk36 &= 0xFFEF;
            break;
        case 0x23:
            func_800A6D5C(arg0, 0x13, 0, 0x100, (u16 *)&arg0->unkD4);
            arg1 = 8;
            arg0->unk36 &= 0xFFEF;
            break;
        case 0x1C:
            func_800A6D5C(arg0, 9, 0, 0x100, (u16 *)&arg0->unkD4);
            arg1 = 4;
            arg0->unk36 &= 0xFFEF;
            break;
        case 0x1D:
            func_800A6D5C(arg0, 0xC, 0, 0x100, (u16 *)&arg0->unkD4);
            arg1 = 5;
            arg0->unk36 &= 0xFFEF;
            break;
        default:
            if (arg0->unk6C.unk0 == 0x17) {
                if (func_80054D24(&arg0->unk6C) != 0) {
                    arg0->unk36 &= 0xFFEF;
                    func_800A6D5C(arg0, 0, 0, 0x100, (u16 *)&arg0->unkD4);
                } else {
                    func_8007C1A0(arg0, 0x17, 1, D_8007BC5C);
                }
            } else {
                func_8007C1A0(arg0, 0x17, 1, D_8007BC5C);
                arg0->unkD4 = D_8003EA48;
            }
            arg0->unk6C.unkE = 0x200;
            break;
        }
        break;
    case 0x61:
        func_800A6B5C(arg0, def);
        if (arg0->unk6C.unk0 == 0x24) {
            if (func_80054D24(&arg0->unk6C) != 0) {
                arg0->unk36 &= 0xFFEF;
                func_8007C134(arg0, 0, 1, D_8007BBFC);
            } else {
                func_8007C1A0(arg0, 0x24, 1, D_8007BC5C);
                arg0->unk6C.unkE = 0x200;
            }
        } else {
            arg0->unk164 = 0;
            arg0->unk150 = 0;
            func_8007C1A0(arg0, 0x24, 1, D_8007BC5C);
            arg0->unk6C.unkE = 0x200;
            func_80054B78(&arg0->unk6C, 1, &def->unk9);
            arg0->unkD4 = D_8003EA48;
            if (arg0->unk2E <= arg0->unk8.unk2 && arg0->unk2E >= arg0->unk8.unk2 - arg0->unk2A) {
                func_8007E120(arg0, 100, 5, 300, 700, 100, 300, 0x40);
            }
        }
        break;
    case 0x20:
        if (arg0->unk6C.unk0 == 0x38 && func_80054D24(&arg0->unk6C) != 0) {
            arg0->unk36 &= 0xFFEF;
        }
        func_8007C290(arg0, 0x38, 1, 0, 0, NULL, func_800A7AB4);
    slow:
        arg0->unk6C.unkE = 0x400;
        break;
    case 0x21:
        if (arg0->unk6C.unk0 == 0x2F && func_80054D24(&arg0->unk6C) != 0) {
            arg0->unk36 &= 0xFFEF;
        }
        func_8007D160(arg0, 0x2F, 1, 0x400, &arg0->unkD4, func_800A7C74);
        break;
    case 0x80:
        func_8007D50C(arg0, arg0->unk6C.unk0, 1, 0x400, &arg0->unkD4, -1, D_8007C088);
        break;
    case 0x81:
        func_8007D4BC(arg0, arg0->unk6C.unk0, 0x400, &arg0->unkD4, -1, func_800A71E4);
        break;
    }
    if (!(arg0->unk36 & 0x10)) {
        arg0->unk45 = arg1;
    }
}

/* The second engine's step with its engine sound (AC1 fdat008 func_801CBDC8): runs its motion (func_800AA340), plays
   the sound (func_80052D88) at a volume by unk12A / 128, and fades unk12A by 0x100 a frame down to 0. */
void func_800ACFC8(OvActor *arg0) {
    func_800AA340(arg0);
    func_80052D88(D_800451DC[1], D_801EA9D0 + 0x1300, &arg0->unk8, ((s16)(u16)arg0->unk12A >> 7) + 50, 8000, 10000,
                  (s16)(u16)arg0->unk12A >> 7);
    arg0->unk12A -= 0x100;
    if (arg0->unk12A < 0) {
        arg0->unk12A = 0;
    }
}

void func_800AD05C(OvActor *arg0) {
    arg0->unk58 = func_800AC210;
    arg0->unk5C = func_800A8AE4;
    arg0->unk60 = func_800ACFC8;
    arg0->unk64 = func_800AA79C;
    func_800AAADC(arg0);
}
