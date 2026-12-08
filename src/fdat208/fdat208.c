#include "fdat208.h"

s32 func_80051E9C(void) {
    if (func_800166FC(D_80090F8C) >= 300) {
        D_80090F90 = 1;
        return 0;
    }
    return 1;
}

void func_80051EE0(void) {
    D_80090F90 = 0;
    func_8002F7CC(4, 0, (s32)func_80051E9C);
}

/* AC1 fdat202 func_8004C234 */
void func_80051F14(void) {
    func_8002F7CC(4, 0, NULL);
}

/* Waits on the link cable: 1 once the packet read shows 'R' at 0x3A4 or 'C' at 0x3AB; 0 (and D_80090F90 set)
   after 300 ticks. */
s32 func_80051F3C(void) {
    D_80090F8C = func_80016710();
    while (D_80043C70.rx.b[0] != 0x52) {
        if (D_80043C70.rx.b[7] == 0x43) {
            break;
        }
        if (func_800166FC(D_80090F8C) >= 0x12C) {
            D_80090F90 = 1;
            return 0;
        }
    }
    return 1;
}

/* The link match's loop (fdat209 func_80051F4C over the link cable): player 1's block saved, the battle set up,
   then the link handshake ('R'...'C' packets; 1800 ticks without an answer drop the link, D_80090F90), both
   packets cleared, and the loop: the pads masked, the frame run unless the link game is over (D_8003EA92 2:
   only the link step), the round's end counted down (at 30 the result screen waits for the players: start or
   the cross leaves, stopping both recorders unless it was a replay, the circle plays again) with the volume
   faded out over its last 20 frames; else the round's time and the result: the higher hp on time, a player
   whose actor is destroyed (unk8 & 7 == 1), or after 12 frames one that is gone (unk49 0 or 0xFE); the wins
   are counted (D_8003EAB0, the rounds' bits unk394) unless it is a replay. The camera follows the player of
   D_801D1CDC. Leaving restores the block and, if the link dropped, tells the exe (D_8003EA7F). */
s32 func_80051FDC(void) {
    SVECTOR cam[2];
    s32 ret;
    s32 t;

    t = 0;
    ret = 0;
    D_80094A70 = *(BPlayerSave *)&D_80045198;
    func_8002C104(1);
    func_8001FDB4(0, 0);
    func_8002C4B0(0);
    func_8001589C(D_80094E10, 0, 0x1000);
    func_8002BDF4(D_80094E10, 0x4000);
    func_80021A04(0);
    func_8005CFFC();
    func_80051EE0();
    func_80072DF0();
    func_80078A64();
    func_80017178();
    func_80055ED0();
    if (D_80090F90 != 0) {
        goto end;
    }
    func_80089508();
    func_800909AC();
    func_800883C4();
    D_80098E20.unk4[1]();
    func_8002C104(1);
    func_8007E230(&D_801D1CB8);
    func_8007E230(&D_801D1CB8 + 1);
    func_80052A5C();
    if (D_80090F90 != 0) {
        goto end;
    }
    D_80043C70.rx.b[0] = D_80043C70.rx.b[7] = 0;
    D_80043C70.tx.b[0] = 'R';
    D_80043C70.tx.b[7] = 'C';
    func_8002B4F4(D_80043C70.unk39C, D_80043C70.rx.b, 8);
    D_80090F8C = func_80016710();
    while (((s32 (*)())func_8002F7CC)(3, 1, 0) == 0) {
        if (func_800166FC(D_80090F8C) >= 0x708) {
            D_80090F90 = 1;
            goto end;
        }
    }
    D_80090F8C = func_80016710();
    func_8002B504(D_80043C70.unk3A0, D_80043C70.tx.b, 8);
    if (D_80090F90 != 0) {
        goto end;
    }
    if (func_80051F3C() == 0) {
        goto end;
    }
    D_80043C70.rx.w[0] = D_80043C70.rx.w[1] = D_80043C70.rx.w[2] = D_80043C70.tx.w[0] = D_80043C70.tx.w[1] =
        D_80043C70.tx.w[2] = 0;
    D_80043C70.rx.b[0] = D_80043C70.tx.b[0] = 'R';
    D_80043C70.rx.b[7] = D_80043C70.tx.b[7] = 'C';
    func_8001FDB4(D_80044203, D_80044203);
    func_800122F0();
    D_8003EA91 = 1;
    D_80045932 = 0;
    while (1) {
        func_80017594();
        D_80045198.unk8 &= 0xFFF8;
        D_80045198.unk3A8 &= 0xFFF8;
        if (D_8003EA92 != 2) {
            func_80090F14();
            func_800782B8();
            func_8007886C();
            func_8007E960();
            func_8008DA10();
        } else {
            func_8007E4C8();
        }
        D_80098E20.unk4[0]();
        if (D_80098E20.unk10 != 0) {
            D_80045932 = 1;
            func_800174E4(0, 0, 0);
            func_800174E4(1, 0, 0);
            if (D_80098E20.unk10 == 0x5A && (D_80098E20.unkC & 0xB0)) {
                D_80098E20.unkC &= ~0x40;
            } else if (D_80098E20.unk10 == 0x1E && D_80090F90 == 0) {
                D_80098E20.unkC &= ~0x80;
                D_80045198.unk8 |= 0x30;
                D_80045198.unk3A8 |= 0x30;
                if (D_8003EA92 == 0) {
                    func_8007E4C8();
                }
                if (D_80045198.unk2 == 0) {
                    if (D_80045198.unk0 == 0x4000 || D_80045198.unk0 == 8) {
                    leave:
                        if (D_80045198.unk0 == 8 || D_80045198.unk3A0 == 8) {
                            ret = 2;
                            if (D_8003EA92 == 0) {
                                func_8007E2A0(&D_801D1CB8);
                                func_8007E2A0(&D_801D1CB8 + 1);
                            }
                            D_8003EA92 = 1;
                        } else {
                            ret = 2;
                            D_8003EA92 = 0;
                        }
                        func_800532D0(0x37, 0x64);
                        D_801A3A44 = 0;
                        D_80045198.unk8 &= ~0x30;
                        D_80045198.unk3A8 &= ~0x30;
                        func_80067FE4(NULL);
                        func_80067FE4(NULL);
                        break;
                    }
                    if (D_80045198.unk0 == 0x2000) {
                        goto again;
                    }
                }
                if (D_80045198.unk3A2 != 0) {
                    goto next;
                }
                if (D_80045198.unk3A0 == 0x4000 || D_80045198.unk3A0 == 8) {
                    goto leave;
                }
                if (D_80045198.unk3A0 != 0x2000) {
                    goto next;
                }
            again:
                func_800532D0(0x36, 0x64);
            }
            if (D_80098E20.unk10 < 0x14) {
                Sub800441D8 *snd = &D_800441D8_s;

                snd->unk2B -= 6;
                if (snd->unk2B > 0x80) {
                    snd->unk2B = 0;
                }
                func_8001FDB4(snd->unk2B, snd->unk2B);
            }
            if (--D_80098E20.unk10 == 0) {
                break;
            }
        } else {
            if (D_80098E20.unk12 >= 0x10 && D_8003EAA4->unk398->unk49 == 0xFF && D_80098E20.unk14 >= 2) {
                D_80098E20.unk14--;
            }
            if (D_80098E20.unk14 == 1) {
                D_80098E20.unk10 = 0x1E;
                D_80098E20.unkC |= 0x40;
                if (D_8003EAA4->unk398->hp > D_8003EAA8->unk398->hp) {
                    goto win0;
                }
                if (D_8003EAA4->unk398->hp < D_8003EAA8->unk398->hp) {
                    goto win1;
                }
            draw:
                D_80098E20.unk14 = 0;
                D_80098E20.unkC |= 0x80;
                D_80098E20.unk10 += 0x5A;
            } else if ((D_8003EAA4->unk8 & 7) == 1) {
                if ((D_8003EAA8->unk8 & 7) == 1) {
                    goto draw;
                }
            win1:
                D_80098E20.unk14 = 0;
                D_80098E20.unkC |= 0x30;
                D_80098E20.unk10 += 0x5A;
                D_8003EAA4->unk8 |= 0x20;
                D_8003EAA8->unk8 |= 0x10;
                if (D_8003EA92 == 0) {
                    D_8003EAA8->unk394 |= 1 << D_8003EA94;
                    if (++D_8003EAB0[1] >= 1000) {
                        D_8003EAB0[1] = 999;
                    }
                    if (++D_8003EAB0[2] >= 1000) {
                        D_8003EAB0[2] = 999;
                    }
                    D_8003EA94++;
                }
            } else if ((D_8003EAA8->unk8 & 7) == 1) {
            win0:
                D_80098E20.unk14 = 0;
                D_80098E20.unkC |= 0x30;
                D_80098E20.unk10 += 0x5A;
                D_8003EAA4->unk8 |= 0x10;
                D_8003EAA8->unk8 |= 0x20;
                if (D_8003EA92 == 0) {
                    D_8003EAA4->unk394 |= 1 << D_8003EA94;
                    if (++D_8003EAB0[3] >= 1000) {
                        D_8003EAB0[3] = 999;
                    }
                    if (++D_8003EAB0[0] >= 1000) {
                        D_8003EAB0[0] = 999;
                    }
                    D_8003EA94++;
                }
            } else if (t == 0) {
                if (D_8003EAA4->unk398->unk49 == 0 || D_8003EAA4->unk398->unk49 == 0xFE
                    || D_8003EAA8->unk398->unk49 == 0 || D_8003EAA8->unk398->unk49 == 0xFE) {
                    t = 12;
                }
            } else if (--t == 0) {
                if (D_8003EAA4->unk398->unk49 == 0 || D_8003EAA4->unk398->unk49 == 0xFE) {
                    if (D_8003EAA8->unk398->unk49 == 0 || D_8003EAA8->unk398->unk49 == 0xFE) {
                        goto draw;
                    }
                    goto win1;
                }
                if (D_8003EAA8->unk398->unk49 == 0 || D_8003EAA8->unk398->unk49 == 0xFE) {
                    goto win0;
                }
            }
        }
    next:
        switch (D_801D1CDC) {
        case 0:
        case 3:
            D_8003EAA0 = D_8003EAA4;
            break;
        case 1:
        case 4:
            D_8003EAA0 = D_8003EAA8;
            break;
        }
        func_80088988(cam);
        func_80067FE4((CamPose *)cam);
        func_80053280(cam);
        if (D_80098E20.unk12 < 0x4000) {
            D_80098E20.unk12++;
        }
    }
end:
    if (*(void (*volatile *)())&D_80090F94 != NULL) {
        func_80017DD8(*(void (*volatile *)())&D_80090F94);
    }
    func_8001FDB4(0, 0);
    func_80053E18(0xFFFF);
    func_80017068();
    func_800170B0();
    func_800174E4(0, 0, 0);
    func_800174E4(1, 0, 0);
    func_80051F14();
    *(BPlayerSave *)&D_80045198 = D_80094A70;
    if (D_80090F90 != 0) {
        func_8002F7CC(2, 3, 0);
        D_8003EA7F = 1;
    }
    func_8002C4B0(0);
    func_8002A714(0);
    return ret;
}

void func_80052A5C(void) {
    D_800441D8_s.unk3E = 0xFF;
    D_800441D8_s.unk3D = 0xFF;
    D_800441D8_s.unk3C = 0xFF;
    D_800441D8_s.unk3B = 0xFF;
    D_800441D8_s.unk3A = 0xFF;
    D_800441D8_s.unk39 = 0xFF;
    D_800441D8_s.unk38 = 0xFF;
    D_800441D8_s.unk10 = 0;
    D_800441D8_s.unk32 = 0xF0;
    D_800441D8_s.unk2B = D_800441D8_s.unk28;
    D_800441D8_s.unk2D = D_800441D8_s.unk2A;
}

/* AC1 fdat202 func_8004C7A8 */
void func_80052AA4(s32 arg0, u32 *arg1, u8 *arg2) {
    Elem8004C7A8 *vab;
    s16 id;

    vab = &D_80044218[arg0];
    id = func_80027EF4(arg1, -1);
    vab->unk0 = id;
    if (id != -1) {
        vab->unk4 = arg1;
        while (func_80028864(arg2, 0x800, vab->unk0) != vab->unk0) {
            func_80028A84(1);
            arg2 += 0x800;
        }
        func_80028A84(1);
    }
}

/* AC1 fdat202 func_8004C854 */
s32 *func_80052B4C(s32 *arg0) {
    s32 n = *arg0;
    s32 *hdr;
    s32 *body;
    s32 *end;
    s32 i;

    if (n == 0) {
        return arg0;
    }
    hdr = ++arg0;
    end = arg0;
    i = n;
    while (--i != -1) {
        end = (s32 *)((u8 *)end + (*end + 4));
    }
    body = end;
    i = n;
    while (--i != -1) {
        s32 *h = hdr + 1;
        s32 *b = body + 1;

        hdr = (s32 *)((u8 *)hdr + (*hdr + 4));
        body = (s32 *)((u8 *)body + (*body + 4));
        func_80052AA4(*b, (u32 *)h, (u8 *)(b + 1));
    }
    return end;
}

void func_80052C0C(s32 arg0) {
    Elem8004C7A8 *e = &D_80044218[arg0];
    if (e->unk0 != -1) {
        func_80027AF4(e->unk0);
    }
}

/* AC1 fdat202 func_8004C958 */
void func_80052C4C(void) {
    func_8001FDB4(0, 0);
    func_800170B0();
    func_8001CEB4();
}

/* AC1 fdat202 func_8004C98C */
s32 func_80052C80(s32 id, s32 prog, SVECTOR *pos, SVECTOR *vel, s32 vol, s32 range, s32 falloff,
                  s32 pitch, s32 doppler) {
    VECTOR *d = SND_D;
    VECTOR *sq = SND_SQ;
    s32 dist;
    s32 v;
    s32 ang;
    s32 l;
    s32 r;

    id &= 0xFFF;
    d->vx = (pos->vx - D_800441D8_s.unk0.vx) >> 1;
    d->vy = (pos->vy - D_800441D8_s.unk0.vy) >> 1;
    d->vz = (pos->vz - D_800441D8_s.unk0.vz) >> 1;
    gte_ldlvl(d);
    gte_sqr0();
    gte_stlvnl(sq);
    dist = func_80028E74(sq->vx + sq->vy + sq->vz);
    if (dist != 0) {
        pitch -= (((d->vx * vel->vx + d->vy * vel->vy + d->vz * vel->vz) / dist) * doppler) >> 12;
    }
    dist *= 2;
    if (dist >= range) {
        return 0;
    }
    dist = ((falloff - dist) << 7) / falloff;
    v = (dist * vol) >> 7;
    if (v < 10) {
        return 0;
    }
    if (v >= 128) {
        v = 127;
    }
    ang = (0x400 - func_8002A4B4(d->vx, d->vz) - D_800441D8_s.unk8.vy) & 0xFFF;
    if (ang >= 0x800) {
        ang = 0x1000 - ang;
    }
    ang >>= 1;
    v = v * 64 + v * 8 + v * 4 + v; /* 77 * v, spelled as retail's shift-adds */
    l = (v * func_80028B64(ang)) >> 18;
    if (l >= 128) {
        l = 127;
    }
    r = (v * func_80028C34(ang)) >> 18;
    if (r >= 128) {
        r = 127;
    }
    func_80053498(id, prog, l, r, pitch);
    return 1;
}

/* AC1 fdat202 func_8004CC30 */
s32 func_80052EE4(s32 id, u8 *prog, Sub8004DE88 *pos, s32 vol, s32 range, s32 falloff, s32 pitch) {
    VECTOR *d = SND_D;
    VECTOR *sq = SND_SQ;
    s32 dist;
    s32 d2;
    s32 v;
    s32 ang;
    s32 l;
    s32 r;

    id &= 0xFFF;
    d->vx = (pos->unk0 - D_800441D8_s.unk0.vx) >> 1;
    d->vy = (pos->unk2 - D_800441D8_s.unk0.vy) >> 1;
    d->vz = (pos->unk4 - D_800441D8_s.unk0.vz) >> 1;
    gte_ldlvl(d);
    gte_sqr0();
    gte_stlvnl(sq);
    dist = func_80028E74(sq->vx + sq->vy + sq->vz);
    d2 = dist * 2;
    if (d2 >= range) {
        return 0;
    }
    d2 = ((falloff - d2) << 7) / falloff;
    v = (d2 * vol) >> 7;
    if (v < 30) {
        return 0;
    }
    if (v >= 128) {
        v = 127;
    }
    ang = (0x400 - func_8002A4B4(d->vx, d->vz) - D_800441D8_s.unk8.vy) & 0xFFF;
    if (ang >= 0x800) {
        ang = 0x1000 - ang;
    }
    ang >>= 1;
    v = v * 64 + v * 8 + v * 4 + v; /* 77 * v, spelled as retail's shift-adds */
    l = (v * func_80028B64(ang)) >> 18;
    if (l >= 128) {
        l = 127;
    }
    r = (v * func_80028C34(ang)) >> 18;
    if (r >= 128) {
        r = 127;
    }
    func_80053498(id, (s32)prog, l, r, pitch);
    return 1;
}

/* AC1 fdat202 func_8004CE44 */
void func_800530D4(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3) {
    func_80052EE4(arg0, NULL, arg1, (s16)arg2, 0x1F40, 0x2710, arg3);
}

/* AC1 fdat203 func_8004D090 plus a time-out: frees the voices whose key is off and that have nothing
   playing; a voice whose key stays in state 3 for 60 ticks (unkC) is stopped. */
void func_80053118(void) {
    u8 *status = (u8 *)0x1F800000;
    Elem80053690 *p;
    s32 i;

    func_8001BF88((char *)0x1F800000);
    p = D_80044428;
    for (i = 0x16; i != -1; p++, i--) {
        if (p->unk2 != -1) {
            if (status[p->unk2] == 3) {
                if (p->unkC == 0) {
                    p->unkC = func_80016710();
                } else if (func_800166FC(p->unkC) >= 60) {
                    func_80053210(p);
                }
            }
            if (p->unk0 == 0 && status[p->unk2] == 0) {
                p->unk2 = -1;
            }
        }
    }
}

/* Stops a voice (func_80022FBC on its channel) unless its program's VAB is -1 or 0xFE. */
void func_80053210(Elem80053690 *arg0) {
    BSndProg *p = &D_800441D8_s.progs[arg0->unk6];
    s16 v = D_800441D8_s.vabs[p->vab].unk0;

    if (v != -1 && v != 0xFE) {
        arg0->unk0 = 0;
        func_80022FBC(arg0->unk2);
    }
}

/* AC1 fdat202 func_8004CF7C */
void func_80053280(SVECTOR *cam) {
    D_800441D8 = cam[0];
    func_80014F28(&cam[0], &cam[1], &(&D_800441D8)[1]);
}

/* AC1 fdat202 func_8004CFC8 */
void func_800532D0(s32 arg0, s32 arg1) {
    func_80053498(arg0, 0, arg1, arg1, 0);
}

/* AC1 fdat203 func_8004D1FC */
void func_800532FC(s32 arg0, s32 arg1) {
    if (D_8003EAA0 == D_8003EAA4) {
        func_80053498(arg0, 0, arg1, arg1, 0);
    }
}

/* AC1 fdat202 func_8004D020 */
void func_80053344(s32 arg0, s32 arg1, s32 arg2) {
    func_80053498(arg0, arg1, arg2, arg2, 0);
}

/* AC1 fdat202 func_8004D044 on MOA's 16-byte voices (its dead louder-side code kept: it holds l and r in
   a1/a2): a free voice; else the one already playing id
   (stopped); else the lowest priority voice not held below id's (ties: the lowest sub), stopped. */
BSndSlot *func_80053368(s32 id, s32 l, s32 r) {
    BSndSlot *p;
    BSndSlot *q;
    s32 i;
    s32 prio;
    s32 best;

    p = (BSndSlot *)D_80044428;
    for (i = 0; i < 23; i++, p++) {
        if (p->voice == -1) {
            return p;
        }
    }
    p = (BSndSlot *)D_80044428;
    for (i = 0x16; i != -1; i--, p++) {
        if (p->id == id) {
            func_80053210((Elem80053690 *)p);
            return p;
        }
    }
    prio = D_800441D8_s.progs[id].prio;
    best = l;
    if (l < r) {
        best = r;
    }
    best = 0;
    q = NULL;
    p = (BSndSlot *)D_800441D8_s.voices;
    for (i = 0x16; i != -1; p++, i--) {
        if (p->unk0 == 0) {
            if (p->prio < prio) {
                prio = p->prio;
                q = p;
            } else if (p->prio == prio && p->sub < best) {
                best = p->sub;
                q = p;
            }
        }
    }
    if (q == NULL) {
        return NULL;
    }
    func_80053210((Elem80053690 *)q);
    return q;
}

/* AC1 fdat202 func_8004D178 on the camera/sound block's programs and VABs: plays sound id (key: the
   voice it holds, 0: none) at pitch with volumes l, r, once a frame (played); the voice's priority from the
   program's. */
void func_80053498(s32 id, s32 key, s32 l, s32 r, s32 pitch) {
    SndDef *def;
    Elem8004C7A8 *bank;
    s32 note;
    s32 fine;
    BSndSlot *p;
    s32 n;
    s32 i;

    if (id == 0xFF) {
        return;
    }
    if (D_800441D8_s.played[id / 32] & (1 << (id % 32))) {
        return;
    }
    D_800441D8_s.played[id / 32] |= 1 << (id % 32);
    def = (SndDef *)&D_800441D8_s.progs[id & 0xFF];
    if (def->vab == -1) {
        return;
    }
    bank = &D_800441D8_s.vabs[def->vab];
    if (bank->unk0 == -1 || bank->unk0 == 0xFE) {
        return;
    }
    pitch += def->note << 4;
    note = pitch >> 4;
    if (note < 0) {
        note = 0;
    } else if (note >= 0x80) {
        note = 0x7F;
    }
    fine = (pitch & 0xF) * 8;
    if (key != 0) {
        p = (BSndSlot *)D_80044428;
        for (n = 0x16; n != -1; n--, p++) {
            if (p->voice != -1 && (p->unk0 & ~0x8000) == key) {
                goto found;
            }
        }
        p = func_80053368(id, l, r);
        if (p == NULL) {
            return;
        }
        p->unk0 = key | 0x8000;
    } else {
        p = func_80053368(id, l, r);
        if (p == NULL) {
            return;
        }
        p->unk0 = 0;
    }
    i = p - (BSndSlot *)D_80044428;
    p->voice = func_80022C74(i, bank->unk0, def->prog, def->tone, note, fine, l, r);
    if (i == p->voice) {
        goto keyed;
    }
    p->voice = -1;
    return;
found:
    func_80023FD0(p->voice, l, r);
    func_80022344(p->voice, bank->unk0, def->prog, p->unk4[0], p->unk4[1], note, fine);
    p->unk0 |= 0x8000;
    goto prio;
keyed:
    p->unkC = 0;
    n = r;
    if (r < l) {
        n = l;
    }
    p->sub = n;
    p->unk4[0] = note;
    p->unk4[1] = fine;
    p->id = id;
prio:
    p->prio = (def->prio * (l + r)) >> 8;
}

/* AC1 fdat202 func_8004D424: keys voice 23 on with the note from pitch (offset by 0x3C0, in sixteenths)
   and the given volumes. */
void func_80053760(s32 tone, s32 l, s32 r, s32 pitch, s32 vab) {
    s32 note;

    pitch += 0x3C0;
    note = pitch >> 4;
    if (note < 0) {
        note = 0;
    } else if (note >= 0x80) {
        note = 0x7F;
    }
    func_80022C74(0x17, D_800441D8_s.vabs[vab].unk0, (tone >> 4) + 4, tone & 0xF, note, (pitch & 0xF) * 8, l, r);
}

/* AC1 fdat203 func_8004D6E4 */
void func_80053808(void) {
    Elem80053690 *p;
    s32 i;
    u16 v;

    p = D_80044428;
    for (i = 22; i != -1; i--) {
        if (p->unk2 != -1 && (v = p->unk0) != 0) {
            if (!(v & 0x8000)) {
                func_80053210(p);
            } else {
                p->unk0 = v & 0x7FFF;
            }
        }
        p++;
    }
    func_80053118();
}

/* AC1 fdat202 func_8004D558 */
void func_80053898(s32 id, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    SndReq *p;
    s32 i;
    s32 n = arg2 + arg3;

    p = D_80045158;
    i = 4;
    do {
        if (p->id == id && p->unk2 == arg1) {
            if (p->unk4 + p->unk5 < n) {
                goto set;
            }
            return;
        }
        p++;
    } while (--i != 0);
    p = D_80045158;
    i = 4;
    do {
        if (p->id == -1) {
            p->id = id;
            p->unk2 = arg1;
            goto set;
        }
        p++;
    } while (--i != 0);
    return;
set:
    p->unk4 = arg2;
    p->unk5 = arg3;
    p->unk6 = arg4;
}

/* AC1 fdat204 func_8004D710: sound id + 0x6E for a box min..max: full volume inside it, else faded over
   range from its nearest face and panned toward its centre (player 1's listener); wobble 1 shakes the
   pitch with the frame count. */
void func_8005394C(SVECTOR *min, SVECTOR *max, s32 range, s32 id, s32 key, s32 vol, s32 pitch, s32 wobble) {
    s32 d[6]; /* from min, then from max */
    s32 *pd;
    s32 *pe;
    s32 m;
    s32 v;
    s32 w;
    s32 i;
    s32 l;
    s32 r;
    s32 ang;

    if (key == 0xFF) {
        key = 0;
    } else {
        key += 0x4000;
    }
    d[0] = D_800441D8_s.unk0.vx - min->vx;
    d[1] = D_800441D8_s.unk0.vy - min->vy;
    d[2] = D_800441D8_s.unk0.vz - min->vz;
    d[3] = D_800441D8_s.unk0.vx - max->vx;
    d[4] = D_800441D8_s.unk0.vy - max->vy;
    d[5] = D_800441D8_s.unk0.vz - max->vz;
    if (d[0] < 0 || d[1] < 0 || d[2] < 0 || d[3] > 0 || d[4] > 0 || d[5] > 0) {
        goto outside;
    }
    l = vol;
    r = l;
play:
    if (wobble == 1) {
        pitch += func_80028B64((D_801CF8F8.unk23AC & 0x7F) << 5) >> 6;
        pitch += func_80028B64(*(u8 *)&D_801CF8F8.unk23AC << 4) >> 7;
    }
    func_80053898(id + 0x6E, key, l, r, pitch);
    return;
outside:
    if (d[0] < -range || d[1] < -range || d[2] < -range || range < d[3] || range < d[4] || range < d[5]) {
        return;
    }
    m = 0;
    pd = d;
    pe = &d[3];
    for (i = 3; i != 0; i--) {
        v = *pd++;
        w = *pe++;
        if (v < 0) {
            w = -v;
        } else if (w <= 0) {
            continue;
        }
        if (m < w) {
            m = w;
        }
    }
    vol = ((range - m) * vol) / range;
    if (vol < 10) {
        return;
    }
    ang = (0x400 - func_8002A4B4(((min->vx + max->vx) >> 1) - D_800441D8_s.unk0.vx,
                                 ((min->vz + max->vz) >> 1) - D_800441D8_s.unk0.vz) - D_800441D8_s.unk8.vy) & 0xFFF;
    if (ang >= 0x800) {
        ang = 0x1000 - ang;
    }
    ang = (((ang >> 1) - 0x200) * m) / range + 0x200;
    l = (vol * func_80028B64(ang)) >> 12;
    r = (vol * func_80028C34(ang)) >> 12;
    goto play;
}

/* AC1 fdat202 func_8004D948 */
void func_80053C74(s16 arg0) {
    func_800211A4(0, arg0, arg0);
}

/* The music's end: when the track playing (unk2E) has run its time, it fades out (bit 0 of unk31) or
   starts again. */
void func_80053CA0(void) {
    Sub800441D8 *c = &D_800441D8_s;

    if (c->unk2E != 0xFFFF && c->unk32 == 0) {
        if (c->unk34 - func_80016710() < 0) {
            if (!(c->unk31 & 1)) {
                func_80053E18(c->unk2E);
            } else {
                c->unk32 = 0xF0;
                func_80053C74(0);
            }
        }
    }
}

/* AC1 fdat202 func_8004DA1C: the CD sync callback; on the second completion the old callback goes back,
   then the volume and the track's end time from its length. */
void func_80053D34(u8 arg0) {
    if (arg0 == 2) {
        ++D_800441D8_s.unk32;
        if (D_800441D8_s.unk32 == 0) {
            u16 idx;
            BMusicRow *row;

            func_80017DD8(D_80090F94);
            D_80090F94 = NULL;
            while (func_8001AE84(200) == 0) {
            }
            func_80053C74(D_800441D8_s.unk2D);
            idx = D_800441D8_s.unk2E;
            row = &D_80036C74[idx >> 4];
            idx &= 0xF;
            D_800441D8_s.unk34 = func_80016710() + (row->len[idx] & 0xFFF) * 6;
        }
    }
}

/* AC1 fdat202 func_8004DB18: starts XA track arg0 (file arg0 >> 4, channel arg0 & 15, from D_80036C74):
   once the CD is idle, the filter, location and a seek (func_80053D34 as the sync callback); 0xFFFF stops
   it. */
void func_80053E18(s32 arg0) {
    u8 filter[4];
    BMusicRow *row;
    s32 chan;
    s32 file;

    D_800441D8_s.unk2E = arg0;
    D_800441D8_s.unk31 = 0;
    if (arg0 == 0xFFFF) {
        D_800441D8_s.unk30 = 0;
        return;
    }
    while (D_800441D8_s.unk32 == 0xFF) {
    }
    file = arg0 >> 4;
    chan = arg0 & 0xF;
    row = &D_80036C74[file];
    if ((s16)row->len[chan] & 0x8000) {
        D_800441D8_s.unk31 |= 1;
    }
    filter[0] = 1;
    filter[1] = chan;
    D_800441D8_s.unk32 = 0xFF;
    func_80053C74(0);
    while (func_80017E00(0xD, filter, 0) == 0) {
    }
    while (func_80017E00(2, row->loc, 0) == 0) {
    }
    if (D_80090F94 == NULL) {
        D_80090F94 = func_80017DD8(func_80053D34);
    }
    while (func_80017E00(0x16, row->loc, 0) == 0) {
    }
    if (row->len[chan] & 0x2000) {
        D_800441D8_s.unk2D = 0x7F;
    } else {
        D_800441D8_s.unk2D = D_800441D8_s.unk2A;
    }
    D_80044208 = 1;
}

void func_80053FA8(void) {
    if (D_80044208 == 0) {
        func_80053C74(0);
    } else {
        func_80053CA0();
    }
}

/* AC1 fdat202 func_8004DCF8: each frame, when the room (D_801A4894) changes to one with other reverb bits
   (flags bits 18-23, a row of the block's reverbs), sets that reverb (its type only when it differs),
   keeping it in unk38-unk3E; then plays the pending sound requests (D_80045158[4]) and clears them. */
void func_80053FE4(void) {
    RoomInfo *room;
    Reverb *r;
    SndReq *p;
    s32 i;

    func_80053FA8();
    room = D_801A4894;
    if (room != (RoomInfo *)D_800441D8_s.unk10) {
        if (D_800441D8_s.unk10 != 0) {
            goto check;
        }
    set:
            r = &D_800441D8_s.reverbs[(room->flags >> 18) & 0x3F];
            if (D_800441D8_s.unk38 != r->type) {
                func_80023AB4(r->type);
                func_80023C94();
            }
            func_80023A24(r->depth[0], r->depth[1]);
            func_80023C34(r->feedback);
            func_80023034(r->delay);
            func_8001FE04(r->vol[0], r->vol[1]);
            ((BCurReverb *)&D_800441D8_s)->cur = *r;
        goto done;
    check:
        if (((room->flags >> 18) & 0x3F) != ((((RoomInfo *)D_800441D8_s.unk10)->flags >> 18) & 0x3F)) {
            goto set;
        }
    done:
        D_800441D8_s.unk10 = (s32)room;
    }
    p = D_80045158;
    i = 4;
    do {
        if (p->id != -1) {
            func_80053498(p->id, p->unk2, p->unk4, p->unk5, p->unk6);
        }
        p->id = -1;
        p++;
    } while (--i != 0);
}

/* AC1 fdat202 func_8004DE88 */
void func_80054164(Sub8007618C *arg0, Sub8004DE88 *arg1) {
    arg1->unk0 = arg0->unk20.unk0;
    arg1->unk2 = arg0->unk28.unk0;
    arg1->unk4 = arg0->unk30.unk0;
}

/* Sets the motion channel's mode and starts its six oscillators toward a (translation) and b (angles). */
void func_80054188(Sub8007618C *arg0, s32 arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3) {
    arg0->unk2 = arg0->unk3 = arg1;
    func_800135DC(&arg0->unk20, arg0->unk3, arg2->unk0);
    func_800135DC(&arg0->unk28, arg0->unk3, arg2->unk2);
    func_800135DC(&arg0->unk30, arg0->unk3, arg2->unk4);
    func_800135DC(&arg0->unk38, arg0->unk3, arg3->unk0);
    func_800135DC(&arg0->unk40, arg0->unk3, arg3->unk2);
    func_800135DC(&arg0->unk48, arg0->unk3, arg3->unk4);
}

/* AC1 fdat202 func_8004DF54 */
void func_8005422C(Sub8007618C *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2) {
    arg0->unk3 = arg0->unk2;
    func_800135DC(&arg0->unk20, arg0->unk3, arg1->unk0);
    func_800135DC(&arg0->unk28, arg0->unk3, arg1->unk2);
    func_800135DC(&arg0->unk30, arg0->unk3, arg1->unk4);
    func_800135DC(&arg0->unk38, arg0->unk3, arg2->unk0);
    func_800135DC(&arg0->unk40, arg0->unk3, arg2->unk2);
    func_800135DC(&arg0->unk48, arg0->unk3, arg2->unk4);
}

/* AC1 fdat202 func_8004DFF8 */
void func_800542CC(MotionCh *m, s32 n, SVECTOR *v) {
    m->unk3 = m->unk2 = n;
    func_800135DC((Sub8004EFB8 *)&m->osc[0], n, v->vx);
    func_800135DC((Sub8004EFB8 *)&m->osc[1], n, v->vy);
    func_800135DC((Sub8004EFB8 *)&m->osc[2], n, v->vz);
}

/* AC1 fdat202 func_8004E06C */
s32 func_80054338(SVECTOR *v, SVECTOR *out, s32 w, s32 h, s32 max) {
    s32 nx;
    s32 nz;
    s32 ny;
    s32 n;

    if (v->vx == 0) {
        nx = 0xFFFF;
    } else {
        nx = w / v->vx;
        if (nx < 0) {
            nx = -nx;
        }
    }
    nz = 0xFFFF;
    if (v->vz != 0) {
        nz = w / v->vz;
        if (nz < 0) {
            nz = -nz;
        }
    }
    ny = 0xFFFF;
    if (v->vy != 0) {
        ny = h / v->vy;
        if (ny < 0) {
            ny = -ny;
        }
    }
    if (nx < nz) {
        n = nx;
    } else {
        n = nz;
    }
    if (ny < n) {
        n = ny;
    }
    if (n == 0) {
        *out = *v;
        if (nx == 0) {
            if (out->vx > 0) {
                out->vx = w;
            } else if (out->vx < 0) {
                out->vx = -w;
            } else {
                out->vx = 0;
            }
        }
        if (nz == 0) {
            if (out->vz > 0) {
                out->vz = w;
            } else if (out->vz < 0) {
                out->vz = -w;
            } else {
                out->vz = 0;
            }
        }
        if (ny == 0) {
            if (out->vy > 0) {
                out->vy = h;
            } else if (out->vy < 0) {
                out->vy = -h;
            } else {
                out->vy = 0;
            }
        }
        n = 1;
    } else {
        if (max < n) {
            n = max;
        }
        out->vx = v->vx * n;
        out->vy = v->vy * n;
        out->vz = v->vz * n;
    }
    return n;
}

s32 func_800544E8(Sub8007618C *arg0, Sub8004DE88 *rot, Sub8004DE88 *base, Sub8004DE88 *out, Sub8004DE88 *out2) {
    SVECTOR d;
    SVECTOR d2;
    SVECTOR r;
    MATRIX mat;
    SVECTOR save;
    MotionClip *c;
    u16 *p;
    MotionMark *k;
    MotionMark *kp;
    Vec3s *tr;
    Vec3s *q;
    s32 n;
    s32 two;
    s32 t;
    s32 i;
    s32 prev;
    s32 lim;
    s32 limy;
    s32 clamped;
    s32 l0;

    c = ((MotionCh *)arg0)->clip;
    p = (u16 *)((u8 *)c + (((MotionCh *)arg0)->mode[c->anims] + 0xC));
    n = p[3];
    k = (MotionMark *)(p + 4);
    two = n & 0x8000;
    n &= 0x7FFF;
    tr = (Vec3s *)(k + n);
    if (((MotionCh *)arg0)->val >= 0) {
        if (((MotionCh *)arg0)->frame == 0) {
            d.vx = k->x;
            d.vy = k->y;
            d.vz = k->z;
            if (two) {
                *rot = *base;
                d2.vx = tr->x;
                d2.vy = tr->y;
                d2.vz = tr->z;
            }
            t = k->frame;
            goto turn;
        }
    } else if (((MotionCh *)arg0)->frame == 0) {
        kp = (MotionMark *)tr - 1;
        d.vx = kp->x;
        d.vy = kp->y;
        d.vz = kp->z;
        if (two) {
            *rot = *base;
            q = tr + n - 1;
            d2.vx = q->x;
            d2.vy = q->y;
            d2.vz = q->z;
        }
        kp = (MotionMark *)tr - 2;
        goto delta;
    } else if (k->frame >= ((MotionCh *)arg0)->frame) {
        d.vx = -k->x;
        d.vy = -k->y;
        d.vz = -k->z;
        if (two) {
            d2.vx = -tr->x;
            d2.vy = -tr->y;
            d2.vz = -tr->z;
        }
        t = -k->frame;
        goto turn;
    }
    kp = k;
    for (i = 0; i < n; kp++, i++) {
        if (kp->frame >= ((MotionCh *)arg0)->frame) {
            if (((MotionCh *)arg0)->frame == kp->frame) {
                t = ((MotionCh *)arg0)->frame;
                d.vx = kp->x;
                d.vy = kp->y;
                d.vz = kp->z;
                if (two) {
                    q = &tr[i];
                    d2.vx = q->x;
                    d2.vy = q->y;
                    d2.vz = q->z;
                }
                goto next;
            }
            if (i >= n - 1) {
                kp--;
            }
            t = ((MotionCh *)arg0)->frame;
            prev = kp->frame;
            d.vx = kp->x;
            d.vy = kp->y;
            d.vz = kp->z;
            if (two) {
                q = &tr[i];
                d2.vx = q->x;
                d2.vy = q->y;
                d2.vz = q->z;
            }
            if (((MotionCh *)arg0)->val >= 0) {
                kp++;
            } else {
                kp--;
            }
            t = kp->frame - t;
            prev = kp->frame - prev;
            d.vx = kp->x - d.vx;
            d.vy = kp->y - d.vy;
            d.vz = kp->z - d.vz;
            d.vx = d.vx * t / prev;
            d.vy = d.vy * t / prev;
            d.vz = d.vz * t / prev;
            if (two) {
                q = &tr[i];
                d2.vx = q->x - d2.vx;
                d2.vy = q->y - d2.vy;
                d2.vz = q->z - d2.vz;
                d2.vx = d2.vx * t / prev;
                d2.vy = d2.vy * t / prev;
                d2.vz = d2.vz * t / prev;
            }
            save = d;
            lim = ((MotionCh *)arg0)->unk6 * 4;
            limy = ((MotionCh *)arg0)->unk8 * 2;
            clamped = 0;
            if (d.vx > lim) {
                d.vx = lim;
                clamped = 1;
            } else if (d.vx < -lim) {
                d.vx = -lim;
                clamped = 1;
            }
            if (d.vz > lim) {
                d.vz = lim;
                clamped = 1;
            } else if (d.vz < -lim) {
                d.vz = -lim;
                clamped = 1;
            }
            if (d.vy > limy) {
                d.vy = limy;
                clamped = 1;
            } else if (d.vy < -limy) {
                d.vy = -limy;
                clamped = 1;
            }
            if (clamped) {
                l0 = func_80028E74(save.vx * save.vx + save.vy * save.vy + save.vz * save.vz);
                t = t * func_80028E74(d.vx * d.vx + d.vy * d.vy + d.vz * d.vz) / l0;
            }
            goto turn;
        }
    }
next:
    if (((MotionCh *)arg0)->val >= 0) {
        kp++;
    } else {
        kp--;
    }
delta:
    d.vx = kp->x - d.vx;
    d.vy = kp->y - d.vy;
    d.vz = kp->z - d.vz;
    if (two) {
        q = &tr[i];
        d2.vx = q->x - d2.vx;
        d2.vy = q->y - d2.vy;
        d2.vz = q->z - d2.vz;
    }
    t = kp->frame - t;
turn:
    r.vx = rot->unk0;
    r.vy = 0x800 - rot->unk2;
    r.vz = rot->unk4;
    func_8002A224(&r, &mat);
    func_80029954(&mat, &d, (SVECTOR *)out);
    out->unk0 >>= 2;
    out->unk2 >>= 2;
    out->unk4 >>= 2;
    *(SVECTOR *)out2 = d2;
    if (t == 0) {
        t = 1;
    }
    return t;
}

/* AC1 fdat202 func_8004E98C: sets the motion channel's mode, step and aux and restarts it. */
void func_80054C40(Sub8007618C *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u16 *p;

    if (((MotionCh *)arg0)->mode != arg1) {
        p = (u16 *)((u8 *)((MotionCh *)arg0)->clip + (arg1[((MotionCh *)arg0)->clip->anims] + 0xC));
        ((MotionCh *)arg0)->unk6 = p[0] >> 2;
        ((MotionCh *)arg0)->unk8 = p[1] >> 2;
        ((MotionCh *)arg0)->aux = arg3;
    set:
        ((MotionCh *)arg0)->mode = arg1;
        ((MotionCh *)arg0)->val = arg2;
        if (arg2 >= 0) {
            ((MotionCh *)arg0)->frame = 0;
        } else {
            ((MotionCh *)arg0)->frame = ((MotionAnim *)(((MotionCh *)arg0)->mode[((MotionCh *)arg0)->clip->anims] + (s32)((MotionCh *)arg0)->clip))->nframes - 1;
        }
        ((MotionCh *)arg0)->key = 0;
        ((MotionCh *)arg0)->nkeys = 0;
        return;
    }
    if (((MotionCh *)arg0)->val != arg2) {
        goto set;
    }
}

/* AC1 fdat202 func_8004EA3C */
void func_80054CF0(Sub8007618C *arg0, s32 arg1, s32 arg2) {
    MotionKey *dst = ((MotionCh *)arg0)->keys;
    MotionKey *src = (MotionKey *)arg2;

    ((MotionCh *)arg0)->nkeys = arg1;
    ((MotionCh *)arg0)->key = 0;
    if (arg1 == 0xFF) {
        arg1 = 1;
    }
    while (--arg1 != -1) {
        *dst++ = *src++;
    }
}

/* AC1 fdat202 func_8004EA98 */
void func_80054D44(Sub8007618C *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (((MotionCh *)arg0)->mode != arg1) {
        ((MotionCh *)arg0)->aux = arg3;
    set:
        ((MotionCh *)arg0)->mode = arg1;
        ((MotionCh *)arg0)->val = arg2;
        return;
    }
    if (((MotionCh *)arg0)->val != arg2) {
        goto set;
    }
}

/* AC1 fdat202 func_8004EAD0 */
s32 func_80054D7C(Sub8007618C *arg0) {
    return arg0->unkA == 0;
}

/* AC1 fdat202 func_8004EADC: whether the channel is past the mode's first mark in its direction of play. */
s32 func_80054D88(Sub8007618C *arg0) {
    MotionClip *c = ((MotionCh *)arg0)->clip;
    u16 *p = (u16 *)((u8 *)c + (((MotionCh *)arg0)->mode[c->anims] + 0xC));
    MotionMarks *h = (MotionMarks *)(p + 2);
    s32 n = h->nframes;
    s32 half = (n + 1) >> 1;
    s32 nmarks = h->nmarks;
    s32 f;
    MotionMark *k;
    s32 prev;
    s32 i;

    if (((MotionCh *)arg0)->val > 0) {
        k = h->marks;
        prev = 0;
        for (i = 0; i < nmarks; i++, k++) {
            f = k->frame;
            if (f >= half) {
                return ((MotionCh *)arg0)->frame >= prev && f >= ((MotionCh *)arg0)->frame;
            }
            prev = f;
        }
    } else if (((MotionCh *)arg0)->val < 0) {
        k = h->marks + nmarks - 1;
        prev = n;
        for (i = 0; i < nmarks; i++, k--) {
            f = k->frame;
            if (f <= n) {
                return prev >= ((MotionCh *)arg0)->frame && f <= ((MotionCh *)arg0)->frame;
            }
            prev = f;
        }
    }
    return 0;
}

/* AC1 fdat202 func_8004EBF8: whether a motion channel has reached the end of its clip. */
s32 func_80054E9C(Sub8007618C *m) {
    Sub8004ECA8 *tbl;

    if (m->unkC > 0) {
        tbl = m->unk1C;
        return m->unkA >= ((Elem8004ECA8 *)(m->unk0[tbl->unkC] + (s32)tbl))->unk10 - 1;
    } else {
        return m->unkA <= 0;
    }
}

/* AC1 fdat202 func_8004EC4C: steps the motion channel's frame, wrapping it into [0, the clip's frame count). */
void func_80054EEC(Sub8007618C *arg0) {
    Sub8004ECA8 *tbl = arg0->unk1C;
    s32 len = ((Elem8004ECA8 *)(arg0->unk0[tbl->unkC] + (s32)tbl))->unk10;

    arg0->unkA += arg0->unkC;
    if (arg0->unkA >= len) {
        arg0->unkA -= len;
    } else if (arg0->unkA < 0) {
        arg0->unkA += len;
    }
}

/* AC1 fdat202 func_8004ECA8 */
void func_80054F4C(Sub8007618C *arg0) {
    s16 step;
    s16 cur;
    s16 cur2;
    Sub8004ECA8 *tbl;

    step = arg0->unkC;
    if (step > 0) {
        tbl = arg0->unk1C;
        cur = arg0->unkA;
        if (cur < ((Elem8004ECA8 *)(arg0->unk0[tbl->unkC] + (s32)tbl))->unk10 - 1) {
            arg0->unkA = cur + step;
        }
    } else {
        cur2 = arg0->unkA;
        if (cur2 > 0) {
            arg0->unkA = cur2 + step;
        }
    }
}

/* AC1 fdat202 func_8004ED1C */
s32 func_80054FB8(Sub8007618C *arg0) {
    Sub8004ECA8 *tbl;

    if (arg0->unkC > 0) {
        tbl = arg0->unk1C;
        return ((Elem8004ECA8 *)(arg0->unk0[tbl->unkC] + (s32)tbl))->unk10 - 1;
    }
    return 0;
}

/* AC1 fdat202 func_8004ED5C */
s32 func_80054FF8(Sub8007618C *arg0) {
#define M ((MotionCh *)arg0)
    s32 n;
    s32 t;

    t = ++M->time;
    n = *(u16 *)((u8 *)M->clip + M->clip->lenOff);
    n += M->unk1;
    if ((s16)t >= n) {
        M->unk1 = 0xFF;
        return 1;
    }
    return 0;
#undef M
}

/* AC1 fdat202 func_8004EDAC */
void func_80055048(Sub8007618C *arg0, Sub8004DE88 *arg1) {
    MotionCh *m = (MotionCh *)arg0;
    MotionKey *k;
    s32 v;

    if (m->nkeys == 0) {
        return;
    }
    k = &m->keys[m->key];
    if (m->nkeys == 0xFF) {
        if (k->unk3 < 0x40) {
            u8 *b;

            func_80052EE4(k->unk1, (u8 *)((k->unk0 << 8) + (s32)(b = D_801D1CA0->unk1000)), arg1, k->unk2, 0x1F40, 0x2710, k->unk3);
        } else {
            u8 *b;

            v = k->unk3 - 0x40;
            func_80052EE4(k->unk1, (u8 *)((k->unk0 << 8) + (s32)(b = D_801D1CA0->unk1000)), arg1, k->unk2, v * 250, (v * 625) >> 1, 0);
        }
        return;
    }
    if (m->frame == k->unk0) {
        if (k->unk3 < 0x40) {
            func_800530D4(k->unk1, arg1, k->unk2, k->unk3);
        } else {
            v = k->unk3 - 0x40;
            func_80052EE4(k->unk1, NULL, arg1, k->unk2, v * 250, (v * 625) >> 1, 0);
        }
        if (++m->key >= m->nkeys) {
            m->key = 0;
        }
    }
}

/* AC1 fdat202 func_8004EF74 */
s32 func_8005520C(Sub8004EFB8 *arg0, s32 arg1, s32 arg2) {
    Osc *o = (Osc *)arg0;
    s32 r;

    o->timer -= o->step;
    if ((s16)o->timer <= 0) {
        o->timer += arg2;
        r = arg1 + o->b;
    } else {
        r = arg1 + o->a;
    }
    return r;
}

/* AC1 fdat202 func_8004EFB8 */
s32 func_80055248(Sub8007618C *arg0, Sub8004DE88 *arg1) {
    arg1->unk0 = func_8005520C(&arg0->unk20, arg1->unk0, arg0->unk3);
    arg1->unk2 = func_8005520C(&arg0->unk28, arg1->unk2, arg0->unk3);
    arg1->unk4 = func_8005520C(&arg0->unk30, arg1->unk4, arg0->unk3);
}

/* AC1 fdat202 func_8004F024 */
s32 func_800552B0(Sub8007618C *arg0, Sub8004DE88 *arg1) {
    u8 n;

    func_80055048(arg0, arg1);
    func_80054EEC(arg0);
    func_80055248(arg0, arg1);
    n = arg0->unk2 - 1;
    arg0->unk2 = n;
    return n & 0xFF;
}

/* AC1 fdat202 func_8004F080 */
s32 func_80055308(Sub8007618C *arg0, Sub8004DE88 *arg1) {
    u8 n;

    func_80054F4C(arg0);
    func_80055248(arg0, arg1);
    n = arg0->unk2 - 1;
    arg0->unk2 = n;
    return n & 0xFF;
}

/* AC1 fdat202 func_8004F0D4 */
s32 func_80055358(Sub8007618C *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2) {
    func_80054EEC(arg0);
    arg1->unk0 = func_8005520C(&arg0->unk20, arg1->unk0, arg0->unk3);
    arg1->unk2 = func_8005520C(&arg0->unk28, arg1->unk2, arg0->unk3);
    arg1->unk4 = func_8005520C(&arg0->unk30, arg1->unk4, arg0->unk3);
    arg2->unk0 = func_8005520C(&arg0->unk38, arg2->unk0, arg0->unk3);
    arg2->unk2 = func_8005520C(&arg0->unk40, arg2->unk2, arg0->unk3);
    arg2->unk4 = func_8005520C(&arg0->unk48, arg2->unk4, arg0->unk3);
    return --arg0->unk2;
}

void func_80055420(void) {
}

/* Swaps n words with the other machine over the link cable: each goes out as 'R', the word, 'C' at 0x3B0
   (func_8002B504) while the other side's comes in at 0x3A4 (func_8002B4F4); waits for its 'R' or 'C' and
   gives up (D_80090F90) after 300 ticks. */
void func_80055428(s32 *out, s32 *in, s32 n) {
    while (--n != -1) {
        D_80043C70.rx.b[0] = D_80043C70.rx.b[9] = 0;
        D_80043C70.tx.b[0] = 0x52;
        D_80043C70.tx.b[9] = 0x43;
        D_80043C70.tx.w[1] = *out++;
        func_8002B4F4(D_80043C70.unk39C, D_80043C70.rx.b, 8);
        D_80090F8C = func_80016710();
        func_8002B504(D_80043C70.unk3A0, D_80043C70.tx.b, 8);
        if (D_80090F90 != 0) {
            return;
        }
        D_80090F8C = func_80016710();
        while (D_80043C70.rx.b[0] != 0x52) {
            if (D_80043C70.rx.b[9] == 0x43) {
                break;
            }
            if (func_800166FC(D_80090F8C) >= 0x12C) {
                D_80090F90 = 1;
                return;
            }
        }
        *in++ = D_80043C70.rx.w[1];
    }
}

/* AC1 fdat203 func_8004F4E0: sets up the link cable (unless D_8003EA91 says it is): both machines send
   'R', their side and 'C' until they disagree ('M' once this one has waited for the other), a random
   wait apart otherwise; the master's player block is D_80045198's first, the slave's the second (a copy
   of the first); then they swap 0x51 words of the blocks from 0x250 (func_80055428). Gives up after 1800
   ticks (D_80090F90). */
void func_80055578(void) {
    if (D_8003EA91 != 0) {
        goto linked;
    }
top:
    D_80043C70.rx.b[1] = 0;
    D_80043C70.rx.b[0] = D_80043C70.rx.b[7] = 0;
    D_80043C70.tx.b[1] = 'S';
    D_80043C70.tx.b[0] = 'R';
    D_80043C70.tx.b[7] = 'C';
    func_8002B4F4(D_80043C70.unk39C, D_80043C70.rx.b, 8);
    D_80090F8C = func_80016710();
    while (((s32 (*)())func_8002F7CC)(3, 1, 0) == 0) {
        if (func_800166FC(D_80090F8C) >= 0x708) {
            goto timeout;
        }
        D_80043C70.tx.b[1] = 'M';
    }
    D_80090F8C = func_80016710();
    func_8002B504(D_80043C70.unk3A0, D_80043C70.tx.b, 8);
    if (D_80090F90 != 0) {
        return;
    }
    if (func_80051F3C() == 0) {
        return;
    }
    if ((D_80043C70.rx.b[1] == 'M' || D_80043C70.rx.b[1] == 'S') && D_80043C70.rx.b[1] != D_80043C70.tx.b[1]) {
        goto agreed;
    }
    func_8002A714((func_8002C0F4() & 0xF) + 3);
    goto top;
linked:
    if (D_8003EA90 != 0) {
        goto master;
    }
    goto slave;
agreed:
    if (D_80043C70.tx.b[1] != 'M') {
        goto slave;
    }
master:
    D_8003EAA4 = &D_80045198;
    D_8003EAA8 = (Sub80045198 *)((u8 *)&D_80045198 + 0x3A0);
    D_8003EA90 = 1;
    goto swap;
timeout:
    D_80090F90 = 1;
    return;
slave:
    D_8003EAA4 = (Sub80045198 *)((u8 *)&D_80045198 + 0x3A0);
    D_8003EAA8 = &D_80045198;
    *(PlayerBlk3A0 *)D_8003EAA4 = *(PlayerBlk3A0 *)D_8003EAA8;
    D_8003EA90 = 0;
swap:
    func_80055428((s32 *)((u8 *)D_8003EAA4 + 0x250), (s32 *)((u8 *)D_8003EAA8 + 0x250), 0x51);
    D_80043C70.rx.w[0] = D_80043C70.rx.w[1] = D_80043C70.rx.w[2] = D_80043C70.tx.w[0] = D_80043C70.tx.w[1] =
        D_80043C70.tx.w[2] = 0;
    D_80043C70.rx.b[0] = 'R';
    D_80043C70.rx.b[7] = 'C';
}

/* Loads the player's model and the parts it wears (FDAT_203's func_8004F7C8); MOA's model sets for the parts
   differ, and arms (part 3) under 12 take the sixth part. */
void func_80055824(s32 slot) {
    s32 saved;
    s32 model;
    s32 base;

    D_80090F98[1] = D_8003EAA0->unk279 / 20 + '0';
    D_80090F98[5] = D_8003EAA0->unk279 / 10 + '0';
    D_80090F98[6] = D_8003EAA0->unk279 % 10 + '0';
    saved = D_8004411C;
    func_80016AE8(0, D_80090F98);
    func_80016A58(0, 1, D_80098E20.unk8);
    func_80078970(&D_801CF8F8.defs[slot], (s32 *)D_80098E20.unk8, slot);
    model = slot + 0x80;
    D_80098E20.unk8 += func_80059370((Obj80053908 *)D_80098E20.unk8, 0, 0, model);
    base = slot * 16;
    if (D_8003EAA0->unk27B[0] != 0xFF) {
        D_80098E20.unk8 += func_8005955C((Obj80053908 *)D_80098E20.unk8, 0, D_8003EAA0->unk27B[0] + 2, model, base + 0xE0);
    }
    if (D_8003EAA0->unk27B[1] != 0xFF) {
        D_80098E20.unk8 += func_8005955C((Obj80053908 *)D_80098E20.unk8, 0, D_8003EAA0->unk27B[1] + 0xF, model, base + 0xE1);
    }
    if (D_8003EAA0->unk27B[2] != 0xFF) {
        D_80098E20.unk8 += func_8005955C((Obj80053908 *)D_80098E20.unk8, 0, D_8003EAA0->unk27B[2] + 0x39, model, base + 0xE2);
    }
    if (D_8003EAA0->unk27B[3] != 0xFF) {
        D_80098E20.unk8 += func_8005955C((Obj80053908 *)D_80098E20.unk8, 0, D_8003EAA0->unk27B[3] + 0x7F, model, base + 0xE3);
    }
    if (D_8003EAA0->unk27B[4] != 0xFF) {
        D_80098E20.unk8 += func_8005955C((Obj80053908 *)D_80098E20.unk8, 0, D_8003EAA0->unk27B[4] + 0x51, model, base + 0xE4);
    }
    if (D_8003EAA0->unk27B[3] < 0xC && D_8003EAA0->unk27B[5] != 0xFF) {
        D_80098E20.unk8 += func_8005955C((Obj80053908 *)D_80098E20.unk8, 0, D_8003EAA0->unk27B[5] + 0x63, model, base + 0xE5);
    }
    if (D_8003EAA0->unk27B[6] != 0xFF) {
        D_80098E20.unk8 += func_8005955C((Obj80053908 *)D_80098E20.unk8, 0, D_8003EAA0->unk27B[6] + 0x9B, model, base + 0xE6);
    }
    if (D_8003EAA0->unk27B[7] != 0xFF) {
        D_80098E20.unk8 += func_8005955C((Obj80053908 *)D_80098E20.unk8, 0, D_8003EAA0->unk27B[7] + 0xD7, model, base + 0xE7);
    }
    *(s32 *)(D_8019D4F0.files[model] + ((s32 *)D_8019D4F0.files[model])[2] + 4) |= 1;
    D_8004411C = saved;
}

/* AC1 fdat203 func_8004FB8C */
void func_80055BE4(u16 *arg0, u16 *arg1) {
    u16 a;
    u16 b;

    a = *arg0;
    b = *arg1;
    if (a >= 0x7980 && a <= 0x7B80) {
        *arg0 = a + 0x240;
    } else if (a == 0x7F90) {
        *arg0 = a + 0x40;
    }
    if ((b & 0x1F) == 0x1B || (b & 0x1F) == 0x1C) {
        *arg1 = b & 0xFFEF;
    }
}

/* AC1 fdat203 func_8004FBDC: func_80055BE4, then a brighter colour for texture pages whose low bits are 0x18. */
void func_80055C34(u16 *clut, u16 *tpage, u8 *r, u8 *g, u8 *b) {
    func_80055BE4(clut, tpage);
    if ((*tpage & 0x1F) == 0x18) {
        *r += 0x40;
        *g += 0x40;
        *b += 0x40;
    }
}

/* AC1 fdat203 func_8004FC6C: func_80055C34 with a fourth byte to brighten. */
void func_80055CC0(u16 *clut, u16 *tpage, u8 *a, u8 *b, u8 *c, u8 *d) {
    func_80055BE4(clut, tpage);
    if ((*tpage & 0x1F) == 0x18) {
        *a += 0x40;
        *b += 0x40;
        *c += 0x40;
        *d += 0x40;
    }
}

/* AC1 fdat203 func_8004FD18: applies the texture tweaks to a TMD's textured flat primitives: func_80055C34 to
   the three-point ones, func_80055CC0 to the four-point ones, in every object's primitives and its extra
   ones (TmdObj's unkE). */
void func_80055D68(u8 *tmd) {
    TmdObj *o;
    s32 n;
    u32 *p;
    s32 cnt;
    u8 *pk;
    u32 w;

    n = *(s32 *)(tmd + 8);
    o = (TmdObj *)(tmd + 0xC);
    while (--n != -1) {
        cnt = o->nprim + (o->unkE & 0x1FF);
        p = o->prim;
        while (--cnt != -1) {
            pk = (u8 *)(p + 1);
            w = *p;
            p = (u32 *)(pk + ((u8 *)p)[1] * 4);
            switch ((s32)(w >> 24) & 0xBC) {
            case 0x24:
            case 0x34:
            case 0xA4:
            case 0xB4:
                func_80055C34((u16 *)(pk + 2), (u16 *)(pk + 6), pk, pk + 4, pk + 8);
                break;
            case 0x2C:
            case 0x3C:
            case 0xAC:
            case 0xBC:
                func_80055CC0((u16 *)(pk + 2), (u16 *)(pk + 6), pk, pk + 4, pk + 8, pk + 0xC);
                break;
            }
        }
        o++;
    }
}

/* fdat209's func_800558C0 (battleB) for the link game: the link set-up first (func_80055578; nothing more if
   it failed), the arena from the master's or the slave's block (D_8003EA94 bit 0), then the program's files
   from the CD, the two players' actors, the player's model's motion set. */
void func_80055ED0(void) {
    s32 *p;
    u32 *q;
    u32 *r;
    u8 *b;
    BActor *a;
    BActor *c;
    Sub80045198 *o;
    Sub80045198 *pl;

    D_80098E20.unk4 = D_80098E40;
    func_80055578();
    if (D_80090F90 != 0) {
        return;
    }
    if (!(D_8003EA94 & 1)) {
        D_80098E20.unk0 = D_80045198.unk255;
    } else {
        D_80098E20.unk0 = D_80045198.unk5F5;
    }
    D_80098E20.unk16 = 0x80;
    D_80098E20.unk1A = 0x40;
    D_80098E20.unk10 = 0;
    D_80098E20.unk12 = 0;
    D_80098E20.unkC = 0;
    D_80098E20.unk18 = 0;
    D_80098E20.unk8 = D_800AC4E8;
    if (D_8003EA91 == 0) {
        func_80016A58(1, 0x3D, D_800AC4E8);
        func_80011F28(D_800AC4E8);
    }
    func_80016A58(1, D_80098E20.unk0, D_800AC4E8);
    func_80011F28(D_800AC4E8);
    p = (s32 *)D_80098E20.unk8;
    func_80016A58(2, 0xCD, p);
    func_800595A4(0x28, p + 1);
    p = (s32 *)((u8 *)p + (*p + 4));
    D_80098E20.unk8 = (u8 *)(p + 1);
    q = (u32 *)(p + 1);
    p = (s32 *)((u8 *)p + (*p + 4));
    func_80052AA4(0, q, (u8 *)(p + 1));
    D_80098E20.unk8 = (u8 *)p;
    p = (s32 *)((u8 *)p + (*p + 4));
    func_8001586C(D_80044598, p + 1, (u32)*p >> 1);
    p = (s32 *)((u8 *)p + (*p + 4));
    p = (s32 *)((u8 *)p + (*p + 4));
    p = (s32 *)((u8 *)p + (*p + 4));
    p = (s32 *)((u8 *)p + (*p + 4));
    func_8001583C((u8 *)D_800ABF68, (u8 *)(p + 1), (u32)*p >> 2);
    func_8005C5EC();
    func_8005C6E8();
    func_80016A58(2, D_80098E20.unk0 * 5, D_80098E40);
    p = (s32 *)D_80098E20.unk8;
    func_80016A58(2, D_80098E20.unk0 * 5 + 4, p);
    func_800595A4(0x48, p + 1);
    p = (s32 *)((u8 *)p + (*p + 4));
    func_800595A4(0x104, p + 1);
    p = (s32 *)((u8 *)p + (*p + 4));
    func_800595A4(0x80, p + 1);
    p = (s32 *)((u8 *)p + (*p + 4));
    func_800595A4(0xA0, p + 1);
    p = (s32 *)((u8 *)p + (*p + 4));
    func_8005D5F4(0, (u8 *)(p + 1));
    p = (s32 *)((u8 *)p + (*p + 4));
    D_801E0150 = p + 1;
    p = (s32 *)((u8 *)p + (*p + 4));
    D_80098E20.unk8 = (u8 *)func_80052B4C(p + 1);
    p = (s32 *)((u8 *)p + (*p + 4));
    func_8001583C((u8 *)D_801A8DB8, (u8 *)(p + 1), (u32)*p >> 2);
    p = (s32 *)((u8 *)p + (*p + 4));
    func_80072D58();
    func_80076FB4((u8 *)(p + 1), *p);
    p = (s32 *)((u8 *)p + (*p + 4));
    func_8007850C(p + 1);
    p = (s32 *)((u8 *)p + (*p + 4));
    func_8007839C((u16 *)(p + 1));
    p = (s32 *)((u8 *)p + (*p + 4));
    func_8005C760((u8 *)(p + 1));
    p = (s32 *)((u8 *)p + (*p + 4));
    p = (s32 *)((u8 *)p + (*p + 4));
    func_80078A0C((u16 *)(p + 1));
    D_80098E20.unk4[5]();
    pl = &D_80045198;
    {
        u16 m = *(u16 *)&pl->unk5F0;
        u16 y = *(u16 *)&pl->unk250;

        if (m < y) {
            m = y;
        }
        D_80098E20.unk14 = m;
        D_80098E20.unk14 *= 22;
    }
    D_8003EAA0 = pl;
    func_80055824(0);
    b = (u8 *)D_801CF950;
    a = (BActor *)(b + 0x58);
    *(u16 *)(b + 0xA) = 0;
    func_8007DBE8(a, (SpawnRec *)b);
    func_80084198(a);
    o = D_8003EAA0;
    D_8003EAA0 = (Sub80045198 *)((u8 *)pl + 0x3A0);
    o->unk398 = a;
    a->unk36 = 1;
    func_80055824(1);
    c = (BActor *)(b + 0x1D0);
    r = (u32 *)(b + 0x2C);
    *(u16 *)((u8 *)r + 0xA) = 1;
    func_8007DBE8(c, (SpawnRec *)r);
    func_80084198(c);
    D_8003EAA0->unk398 = c;
    c->unk36 = 2;
    {
        u8 *m = D_8019D4F0.files[D_8003EAA4->unk398->unk8.unk6 + 0x80];

        func_80055D68(m + ((s32 *)m)[2]);
    }
}

/* AC1 fdat202 func_8004FA44 */
s32 func_80056354(s32 x0, s32 z0, s32 x1, s32 z1, s32 r2, s32 *ox0, s32 *oz0, s32 *ox1, s32 *oz1) {
    s32 dx;
    s32 dz;
    s32 adx;
    s32 adz;
    s32 m;
    s32 c;
    s32 a2;
    s32 b2;
    s32 d;
    s32 s;
    s32 t;
    s32 rx0;
    s32 rz0;
    s32 rx1;
    s32 rz1;

    dx = x1 - x0;
    adx = abs(dx);
    dz = z1 - z0;
    adz = abs(dz);
    if (adz < adx) {
    xmajor:
        m = (dz << 6) / dx;
        c = ((-m * x0) >> 6) + z0;
        a2 = m * m + 0x1000;
        b2 = (m * c) << 1;
        t = c * c - r2;
        d = (b2 >> 6) * (b2 >> 6) - (a2 >> 4) * (t >> 6);
        if (d < 0) {
            return 0;
        }
        s = func_80028E74(d) << 6;
        rx0 = ((-b2 + s) << 5) / a2;
        rx1 = ((-b2 - s) << 5) / a2;
        if (dx < 0) {
            t = x0;
            x0 = x1;
            x1 = t;
            t = z0;
            z0 = z1;
            z1 = t;
        }
        if (rx0 < x0) {
            rx0 = x0;
            rz0 = z0;
        } else if (x1 < rx0) {
            rx0 = x1;
            rz0 = z1;
        } else {
            rz0 = ((m * rx0) >> 6) + c;
        }
        if (rx1 < x0) {
            rx1 = x0;
            rz1 = z0;
        } else if (x1 < rx1) {
            rx1 = x1;
            rz1 = z1;
        } else {
            rz1 = ((m * rx1) >> 6) + c;
        }
    } else if (adx < adz) {
        m = (dx << 6) / dz;
        c = ((-m * z0) >> 6) + x0;
        a2 = m * m + 0x1000;
        b2 = (m * c) << 1;
        t = c * c - r2;
        d = (b2 >> 6) * (b2 >> 6) - (a2 >> 4) * (t >> 6);
        if (d < 0) {
            return 0;
        }
        s = func_80028E74(d) << 6;
        rz0 = ((-b2 + s) << 5) / a2;
        rz1 = ((-b2 - s) << 5) / a2;
        if (dz < 0) {
            t = z0;
            z0 = z1;
            z1 = t;
            t = x0;
            x0 = x1;
            x1 = t;
        }
        if (rz0 < z0) {
            rx0 = x0;
            rz0 = z0;
        } else if (z1 < rz0) {
            rx0 = x1;
            rz0 = z1;
        } else {
            rx0 = ((m * rz0) >> 6) + c;
        }
        if (rz1 < z0) {
            rx1 = x0;
            rz1 = z0;
        } else if (z1 < rz1) {
            rx1 = x1;
            rz1 = z1;
        } else {
            rx1 = ((m * rz1) >> 6) + c;
        }
    } else {
        if (dx != 0) {
            goto xmajor;
        }
        return 0;
    }
    *ox0 = rx0;
    *oz0 = rz0;
    *ox1 = rx1;
    *oz1 = rz1;
    return 1;
}

/* AC1 fdat203 func_800507B8 */
void func_800566A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4) {
    arg4->unk0 = (((-arg1 * arg2 - arg0 * arg3) >> 12) * 23) / D_8003EAA0->unk26E;
    arg4->unk2 = (((arg1 * arg3 - arg0 * arg2) >> 12) * 23) / D_8003EAA0->unk26E;
}

/* AC1 fdat202 func_8004FF48: the radar segment (x0, z0)-(x1, z1), clipped to its circle (radius squared
   0x1E4), as a LINE_F2 in *col around the radar's centre (0x11A, 0x50) at depth 10; the length and code
   set twice, as AC1. From battleB's fdat209 func_80056140. */
void func_80056744(s32 x0, s32 z0, s32 x1, s32 z1, s32 *col) {
    LineF2 *p;

    if (func_80056354(x0, z0, x1, z1, 0x1E4, &x0, &z0, &x1, &z1) != 0) {
        p = (LineF2 *)D_8019D4F0.draw->unk8;
        D_8019D4F0.draw->unk8 = (s32)p + sizeof(LineF2);
        if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
            return;
        }
        *(u32 *)&p->r0 = *col;
        p->x0 = x0 + 0x11A;
        p->y0 = z0 + 0x50;
        p->x1 = x1 + 0x11A;
        p->y1 = z1 + 0x50;
        setlen(p, 3);
        setcode(p, 0x40);
        setlen(p, 3);
        setcode(p, 0x40);
        addPrim(D_8019D4F0.ot + 10, p);
    }
}

/* AC1 fdat203 func_80050998: a box's outline on the radar, turned by (sn, cs) around the player. */
void func_8005686C(SVECTOR *box, s32 *col, s32 sn, s32 cs) {
    Sub8004DE88 a;
    Sub8004DE88 b;
    Sub8004DE88 c;
    Sub8004DE88 d;
    s32 x0;
    s32 z0;
    s32 x1;
    s32 z1;

    x0 = D_8003EAA0->unk398->unk8.unk0 - box[0].vx;
    x1 = D_8003EAA0->unk398->unk8.unk0 - box[1].vx;
    z0 = D_8003EAA0->unk398->unk8.unk4 - box[0].vz;
    z1 = D_8003EAA0->unk398->unk8.unk4 - box[1].vz;
    func_800566A8(x0, z0, sn, cs, &a);
    func_800566A8(x1, z0, sn, cs, &b);
    func_800566A8(x1, z1, sn, cs, &c);
    func_800566A8(x0, z1, sn, cs, &d);
    func_80056744(a.unk0, a.unk2, b.unk0, b.unk2, col);
    func_80056744(b.unk0, b.unk2, c.unk0, c.unk2, col);
    func_80056744(c.unk0, c.unk2, d.unk0, d.unk2, col);
    func_80056744(d.unk0, d.unk2, a.unk0, a.unk2, col);
}

/* FDAT_202's func_800501DC (a radar dot) as a sprite: arg0's position on the radar around the player's actor,
   coloured between arg2 and arg1 (above) or arg3 (below) by the height difference, arg6's sprite above or
   level, arg7's below; with the player block's bit 0x10 of 0x277 only in the forward cone. */
void func_800569C0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 *arg6, s32 *arg7) {
    s16 xy[2];
    s32 dx;
    s32 dz;
    s32 y;
    s32 t;
    s32 u;
    BActor *me = D_8003EAA0->unk398;
    SVECTOR *pos = (SVECTOR *)arg0;

    dx = me->unk8.unk0 - pos->vx;
    if (dx > D_8003EAA0->unk26E || dx < -D_8003EAA0->unk26E) {
        return;
    }
    dz = me->unk8.unk4 - pos->vz;
    if (dz > D_8003EAA0->unk26E || dz < -D_8003EAA0->unk26E) {
        return;
    }
    if (dx * dx + dz * dz > (s32)D_8003EAA0->unk1FC) {
        return;
    }
    y = me->unk8.unk2 - pos->vy;
    func_800566A8(dx, dz, arg4, arg5, xy);
    if (D_8003EAA0->unk275[2] & 0x10) {
        t = xy[0];
        u = xy[1];
        if (t > 0) {
            t = -t;
        }
        if (t < u) {
            return;
        }
    }
    xy[0] += 0x11A - ((((SprTex *)arg6)->w - 1) >> 1);
    xy[1] += 0x50 - ((((SprTex *)arg6)->h - 1) >> 1);
    if (y >= 0) {
        if (y > 0x1000) {
            y = 0x1000;
        }
        func_800293C4((u8 *)arg2, (u8 *)arg1, 0x1000 - y, y, (u8 *)&((SprTex *)arg6)->rgb);
        func_80066204(xy, (SprTex *)arg6, 0, (s32 *)&((SprTex *)arg6)->rgb, 0xF, 0);
    } else {
        y = -y;
        if (y > 0x1000) {
            y = 0x1000;
        }
        func_800293C4((u8 *)arg2, (u8 *)arg3, 0x1000 - y, y, (u8 *)&((SprTex *)arg7)->rgb);
        func_80066204(xy, (SprTex *)arg7, 0, (s32 *)&((SprTex *)arg7)->rgb, 0xF, 0);
    }
}

void func_80056BC0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    func_800569C0(a0, a1, a2, a3, a4, a5, &D_80090FA4, &D_80090FB0);
}

void func_80056C04(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    func_800569C0(a0, a1, a2, a3, a4, a5, &D_80090FBC, &D_80090FBC);
}

/* Marks every live effect of kind func_8008A3C8 that the other player owns. */
void func_80056C40(s32 arg0, s32 arg1) {
    s32 own = (s32)D_8003EAA0->unk398 & 0x7FFFFFFF;
    Elem801EAA64 *e = D_801D1D2C;
    s32 i = 0x100;

    do {
        if (e->unk6 == 0 && e->tick == func_8008A3C8 && e->unk16 > 0 && (e->unk8 & 0x7FFFFFFF) != own) {
            func_800569C0((s32)e, (s32)&D_80090FC8, (s32)&D_80090FC8, (s32)&D_80090FC8, arg0, arg1, &D_80090FCC,
                          &D_80090FCC);
        }
        e++;
    } while (--i != 0);
}

INCLUDE_RODATA("asm/USA/fdat208/nonmatchings/fdat208", D_80050DD8);

/* AC1 fdat203 func_80050D78: the status display, each part from its own frame of the round's opening
   (D_80098E20.unk12): the energy bar and its warnings and which player this is, hit points, the round timer,
   the other player's hit points, the hit flashes, the area warning, low hit points, overheating, the actor's
   unk3A warning, the radar with the other actor on it, the weapon rows and the compass (fdat211 func_80056694;
   fdat210 adds, with no round timer and out of a replay, the recorder's room left as a bar). */
void func_80056D58(void) {
    char hp[16];
    char tb[16];
    s32 e;
    s32 t;
    s32 low;
    s32 k;
    s32 sn;
    s32 cs;
    s32 w;

    low = 0;
    if (D_80098E20.unk12 >= 6) {
        func_80066204(&D_80091020, &D_80091014, 0, D_80091164, 0xA, 0);
        func_80057F88(8, 0x1C, 0xA, 0x38, 0, "ENERGY");
        e = 157 - D_8003EAA0->unk16 * 157 / D_8003EAA0->unk262;
        t = 157 - D_8003EAA0->unk268 * 157 / D_8003EAA0->unk262;
        if (e != 0) {
            func_80064058(8, 0x25, 0xF, e + 0x25, &D_80091024, 0xA, 2);
        }
        if (e != 157) {
            if (D_8003EAA0->unk18 & 1) {
                func_80064058(8, e + 0x25, 0xF, 0xC2, (CVECTOR *)&D_80091164[10], 0xA, -1);
            } else {
                if (e < t) {
                    s32 u = t + 0x25;

                    func_80064058(8, e + 0x25, 0xF, u, (CVECTOR *)&D_80091164[9], 0xA, -1);
                    func_80064058(8, u, 0xF, 0xC2, (CVECTOR *)&D_80091164[10], 0xA, -1);
                    D_8003EAA0->unk244 = 0;
                } else {
                    if (D_8003EAA0->unk246 < e) {
                        D_8003EAA0->unk244 -= e - t;
                        if (D_8003EAA0->unk244 <= 0) {
                            func_800532D0(0x29, 0x64);
                            D_8003EAA0->unk244 = (157 - t) * 2;
                        }
                    }
                    func_80064058(8, e + 0x25, 0xF, 0xC2, (CVECTOR *)&D_80091164[10], 0xA, -1);
                }
                D_8003EAA0->unk246 = e;
            }
        }
        if (D_8003EAA0 == D_8003EAA4) {
            func_80066204(&D_80091034, &D_80091028, 0, (s32 *)&D_80091028.rgb, 4, 2);
        }
    }
    if (D_80098E20.unk12 >= 0xB) {
        BActor *o = D_8003EAA0->unk398;
        s32 h = o->hp;

        if (h * 10 <= o->unk16A) {
            low = 1;
        }
        w = (h + 3) >> 2;
        func_80012990((u8 *)hp, w, 4);
        func_80057F88(0x20, 0x16, 0xA, 0xDC, low, hp);
    }
    if (D_80098E20.unk12 >= 0x10) {
        if (D_80098E20.unk14 != 0) {
            s32 v;
            s32 m;

            func_80057F88(0xEE, 0x10, 0xA, 0x38, 0, "MISSION TIMER");
            v = D_80098E20.unk14 * 100 / 22;
            m = v / 6000;
            func_80012990((u8 *)tb, m, 2);
            func_80012990((u8 *)tb + 3, v - m * 6000, 4);
            tb[8] = 0;
            tb[7] = tb[6];
            tb[6] = tb[5];
            tb[5] = 0;
            tb[2] = 'A';
            func_80057F88(0xE0, 0x18, 0xA, 0xDC, 0, tb);
            func_80057F88(0x128, 0x28, 0xA, 0x80, 0, tb + 6);
        } else if (D_8003EA92 == 0) {
            s32 k;
            s32 j;
            u8 *e;
            u8 *f;

            func_80066204(&D_80091044, &D_80091038, 0, D_80091198, 0xA, 2);
            e = D_801D1CB8.cur - 0x3000;
            k = D_801D1CB8.base - e;
            f = (&D_801D1CB8)[1].cur - 0x3000;
            j = (&D_801D1CB8)[1].base - f;
            if (j < k) {
                k = j;
            }
            if (k > 0) {
                D_80091048[1].unk0 = k * 78 / 0x3000 + 0xE4;
                func_8006674C(D_80091048, &D_80091198[1], 1, 0xA, -1);
            }
        }
    }
    func_80057F88(0x28, 0x32, 0xA, 0x38, 0, "ENEMY LIMIT");
    {
        s32 c = func_800128F4(tb, ((D_8003EAA0 == D_8003EAA4 ? D_8003EAA8->unk398 : D_8003EAA4->unk398)->hp + 3) >> 2);

        func_80057F88(c * 8 + 0x28, 0x38, 0xA, 0x80, 0, tb);
    }
    if (D_8003EAA0->unk24C != 0) {
        if ((D_8003EAA0->unk24C >> 2) & 3) {
            func_80066204(&D_8009105C, &D_80091050, 0, D_80091164, 0xA, 0);
        }
        D_8003EAA0->unk24C--;
    }
    if (D_8003EAA0->unk24E != 0) {
        if ((D_8003EAA0->unk24E >> 2) & 3) {
            func_80066204(&D_8009106C, &D_80091060, 0, &D_80091168, 0xA, 0);
        }
        D_8003EAA0->unk24E--;
    }
    if ((D_8003EAA0->unk8 & 3) == 1) {
        if (D_8003EAA0->unk248 >= D_8003EAA0->unk24A) {
            func_80066204(&D_8009107C, &D_80091070, 0, &D_80091168, 0xA, 0);
        }
        if (--D_8003EAA0->unk248 == -1) {
            Sub80045198 *p;
            BActor *o;
            s32 x;
            s32 z;
            s32 d;
            s32 m;

            func_800532D0(8, 0x5A);
            p = D_8003EAA0;
            o = p->unk398;
            x = o->unk8.unk0;
            m = p->unk21E[2].vx - x;
            if (m < 0) {
                m = x - p->unk21E[2].vx;
            }
            {
                s32 q = p->unk21E[2].vz;

                z = o->unk8.unk4;
                d = q - z;
                if (d < 0) {
                    d = z - q;
                }
            }
            if (d < m) {
                m = d;
            }
            d = p->unk21E[3].vx - x;
            if (d < 0) {
                d = x - p->unk21E[3].vx;
            }
            if (d < m) {
                m = d;
            }
            d = p->unk21E[3].vz - z;
            if (d < 0) {
                d = z - p->unk21E[3].vz;
            }
            if (d < m) {
                m = d;
            }
            m >>= 8;
            if (m < 3) {
                m = 3;
            }
            D_8003EAA0->unk248 = m;
            D_8003EAA0->unk24A = (m >> 1) - (m >> 3);
        }
    } else {
        D_8003EAA0->unk24A = 0;
        D_8003EAA0->unk248 = 0;
    }
    if (low) {
        k = D_801A3A44 & 7;
        if (k == 0) {
            func_800532D0(9, 0x5A);
        }
        if (k < 5) {
            func_80066204(&D_8009108C, &D_80091080, 0, &D_80091168, 0xA, 0);
        }
    }
    if (D_8003EAA0->unk18 & 1) {
        k = (D_801A3A44 + 3) & 7;
        if (k < 5) {
            func_80066204(&D_8009109C, &D_80091090, 0, &D_80091168, 0xA, 0);
            if (k == 0) {
                func_800532D0(0x28, 0x5A);
            }
        }
    }
    if ((u16)D_8003EAA0->unk398->unk3A != 0) {
        k = ((u16)D_8003EAA0->unk398->unk3A + 3) & 7;
        if (k < 5) {
            func_80066204(&D_800910AC, &D_800910A0, 0, &D_80091168, 0xA, 0);
            if (k == 0) {
                func_800532D0(0x3B, 0x7F);
            }
        }
    }
    if (D_80098E20.unk12 >= 0x15) {
        sn = func_80028B64(D_8003EAA0->unk398->unk10.unk2);
        cs = func_80028C34(D_8003EAA0->unk398->unk10.unk2);
        if (D_8003EAA0->unk26E != 0) {
            Sub8007BA2C pts[5];
            s32 h = 80000 / D_8003EAA0->unk26E;
            s32 x0 = 0x11A - h;
            s32 y0 = 0x4F - h;
            s32 x1 = h + 0x11B;
            s32 y1 = h + 0x4F;

            pts[0].unk0 = x0;
            pts[0].unk2 = y0;
            pts[1].unk0 = x1;
            pts[1].unk2 = y0;
            pts[2].unk0 = x1;
            pts[2].unk2 = y1;
            pts[3].unk0 = x0;
            pts[3].unk2 = y1;
            pts[4] = pts[0];
            func_8006674C(pts, D_800910C4, 4, 3, 0);
            func_80066204(&D_800910B0, &D_80090FD8[D_8003EAA0->unk275[2] & 0xF], 0, &D_800910B4, 0xF, 2);
            if ((D_8003EAA0 == D_8003EAA4 ? D_8003EAA8 : D_8003EAA4)->unk398->unk16E == 0) {
                func_80056BC0((s32)&(D_8003EAA0 == D_8003EAA4 ? D_8003EAA8->unk398 : D_8003EAA4->unk398)->unk8,
                              (s32)&D_800910B8, (s32)&D_800910BC, (s32)&D_800910C0, sn, cs);
            }
            if (D_8003EAA0->unk275[0] & 1) {
                func_80056C40(sn, cs);
            }
            if (D_8003EAA0->unk8 & 1) {
                func_8005686C(&D_8003EAA0->unk21E[0], &D_800910C8, sn, cs);
                func_8005686C(&D_8003EAA0->unk21E[2], &D_800910CC, sn, cs);
            }
        } else {
            func_80066204(&D_800910B0, &D_80091008, 0, &D_800910B4, 0xF, 2);
            if (D_8003EAA0->unk8 & 1) {
                D_8003EAA0->unk26E = 5000;
                func_8005686C(&D_8003EAA0->unk21E[0], &D_800910D0, sn, cs);
                func_8005686C(&D_8003EAA0->unk21E[2], &D_800910D4, sn, cs);
                D_8003EAA0->unk26E = 0;
            }
        }
    }
    if (D_80098E20.unk12 >= 0x1A && D_8003EAA0->unk2D7 != 0) {
        char buf[16];
        BPlayerRow *r = &D_8003EAA0->rows[D_8003EAA0->unk11];
        s32 col;
        s32 y;
        s32 n;
        s32 j;

        col = 8;
        if (r->unk10 == 0) {
            col = 1;
        }
        func_80057F88(0xD6, 0x70, 0xA, 0x80, col, (char *)r + 0x2A);
        w = func_800128F4(buf, r->unk10);
        y = 0x82;
        buf[w] = '/';
        buf[w + 1] = 0;
        func_80057F88((4 - w) * 6 + 0x100, 0x78, 0xA, 0x80, col, buf);
        {
            s32 v = 4 - func_800128F4(buf, r->unkE);

            r++;
            func_80057F88(v * 6 + 0x11E, 0x78, 0xA, 0x80, col, buf);
        }
        j = D_8003EAA0->unk11 + 1;
        n = D_8003EAA0->unk2D7;
        n--;
        for (; n > 0; n--) {
            if (j >= D_8003EAA0->unk2D7) {
                r = D_8003EAA0->rows;
                j = 0;
            }
            col = r->unk10 == 0;
            func_80057F88(0xE2, y, 0xA, 0x38, col, (char *)r + 0x2A);
            {
                s32 u = func_800128F4(buf, r->unk10) * 4;

                r++;
                func_80057F88(0x136 - u, y, 0xA, 0x38, col, buf);
            }
            y += 8;
            j++;
        }
    }
    if (D_80098E20.unk12 >= 0x1F) {
        SprTex *s;
        s32 d;

        func_80064058(0x60, 0x10, 0xE0, 0x1E, &D_800910D8, 0xA, 2);
        D_8009AE40 = func_800136E0(D_8009AE40, D_8003EAA0->unk398->unk10.unk2, 0x20);
        s = &D_800910DC;
        d = ((0x400 - D_8009AE40) & 0xFFF) >> 4;
        s->u = d;
        if (d < 0x81) {
            s->w = 0x7F;
            func_80066204(&D_800910E8, s, 0, D_80091164, 0xA, 0);
        } else {
            s32 *rgb = D_80091164;

            s->w = ~d;
            func_80066204(&D_800910E8, s, 0, rgb, 0xA, 0);
            s->u = 0;
            D_800910EC.x = s->w + 0x60;
            s->w = d & 0x7F;
            func_80066204(&D_800910EC, s, 0, rgb, 0xA, 0);
        }
    } else {
        D_8009AE40 = D_8003EAA0->unk398->unk10.unk2;
    }
}

/* AC1 fdat203 func_80051B84: the link game's error box (the program block's bits 8-9: the other side's
   checksum, its random byte, the cable) and the HUD prompts: the player's bits 4-5 (with the round under 2
   for one or the other alone), then bit 12 (by the block's unk12 count), bit 6 or bit 7. */
void func_80057CE4(void) {
    Sub800A0DB0 *s = &D_80098E20;
    Sub800A0DB0 *t;
    s32 k;

    if (s->unkC & 0x300) {
        func_80064058(0, 0, 0x13F, 0xEF, &D_800910F0, 0xA, 2);
        switch ((u32)s->unkC & 0x300) {
        case 0x100:
            func_80057F88(0x8C, 0x6E, 0xA, 0x38, 4, "REMOTE:ERROR:FRAME");
            break;
        case 0x200:
            func_80057F88(0x8C, 0x78, 0xA, 0x38, 8, "REMOTE:ERROR:RAND");
            break;
        case 0x300:
            func_80057F88(0x8C, 0x82, 0xA, 0x38, 0xF, "REMOTE:ERROR:HARD");
            break;
        }
    }
    if (!(D_80098E20.unkC & 0x40)) {
        switch (D_8003EAA0->unk8 & 0x30) {
        case 0x30:
            func_80066204(&D_80091100, &D_800910F4, 0, &D_80091178, 9, 0);
            break;
        case 0x10:
            if (D_801D1CDC < 2) {
                func_80066204(&D_80091104, &D_80091108, 0, &D_80091178, 9, 0);
            }
            break;
        case 0x20:
            if (D_801D1CDC < 2) {
                func_80066204(&D_80091114, &D_80091118, 0, &D_8009117C, 9, 0);
            }
            break;
        }
    }
    t = &D_80098E20;
    k = t->unkC;
    if (k & 0x1000) {
        if (t->unk12 < 0x17) {
            func_80066204(&D_80091130, &D_80091124, 0, &D_80091178, 9, 0);
        } else {
            func_80066204(&D_80091140, &D_80091134, 0, &D_80091178, 9, 0);
        }
    } else if (k & 0x40) {
        func_80066204(&D_80091150, &D_80091144, 0, &D_80091178, 9, 0);
    } else if (k & 0x80) {
        func_80066204(&D_80091160, &D_80091154, 0, &D_80091178, 9, 0);
    }
}

/* FDAT_202's func_80051150 (a string in the HUD font) for this unit, opaque (0x2C); MOA's glyph map starts at the space. */
s32 func_80057F88(s32 x, s32 y, s32 depth, s32 font, s32 col, char *str) {
    s32 *rgb;
    s32 w;
    u8 c;
    s32 g;
    POLY_FT4 *p;
    SprTex *e;

    w = 0;
    rgb = &D_80091164[col];
    while ((c = *str++) != 0) {
        if (c == '\\') {
            c = *str++;
            if (c >= '0' && c <= '9') {
                rgb = &D_80091164[c - '0'];
            }
        } else if (c >= '!' && c <= 0x7F) {
            g = D_800911A4[c - 0x20];
            if (g != -1) {
                p = (POLY_FT4 *)D_8019D4F0.draw->unk8;
                D_8019D4F0.draw->unk8 = (s32)p + sizeof(POLY_FT4);
                if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
                    break;
                }
                g += font;
                e = &D_80092D4C[g];
                *(u32 *)&p->r0 = *rgb;
                p->clut = e->clut;
                p->tpage = e->tpage;
                p->x0 = x;
                p->y0 = y;
                p->x1 = x + e->w;
                p->y1 = y;
                p->x2 = x;
                p->y2 = y + e->h;
                p->x3 = x + e->w;
                p->y3 = y + e->h;
                p->u0 = e->u;
                p->v0 = e->v;
                p->u1 = e->u + e->w;
                p->v1 = e->v;
                p->u2 = e->u;
                p->v2 = e->v + e->h;
                p->u3 = e->u + e->w;
                p->v3 = e->v + e->h;
                setlen(p, 9);
                setcode(p, 0x2C);
                addPrim(D_8019D4F0.ot + depth, p);
                x += e->w + 1;
                w += e->w + 1;
            }
        } else if (c == ' ') {
            x += D_80092D4C[font + 10].w + 1;
            w += D_80092D4C[font + 10].w + 1;
        }
    }
    return w;
}

/* AC1 fdat202 func_800513EC, stepping arg3 itself (a local copy put the step before the call): draws a
   list of n sprites at (arg0, arg1) plus each one's offset. */
void func_8005822C(s32 arg0, s32 arg1, s32 arg2, Elem80051CDC *arg3) {
    SVECTOR p;
    s32 i = arg2;

    while (--i != -1) {
        p.vx = ((SprItem *)arg3)->dx + arg0;
        p.vy = ((SprItem *)arg3)->dy + arg1;
        func_80066204(&p, &D_80092D4C[((SprItem *)arg3)->tex], ((SprItem *)arg3)->flip,
                      &D_80091164[((SprItem *)arg3)->col], 16, 2);
        arg3 = (Elem80051CDC *)((SprItem *)arg3 + 1);
    }
}

/* AC1 fdat202 func_800514C0 */
void func_80058308(s32 arg0, s32 arg1, s32 arg2, s32 arg3, ...) {
    Sub8007BA2C pts[16];
    Sub8007BA2C *p;
    s32 *ap;
    s32 *color;
    s32 n;

    ap = &arg3;
    p = pts;
    color = &D_80091164[arg0];
    for (n = arg3; n != -1; n--) {
        p->unk0 = arg1 + *++ap;
        p->unk2 = arg2 + *++ap;
        p++;
    }
    func_8006674C(pts, color, arg3, 16, 1);
}

/* A player's label over its actor: projects the actor's top (func_80029F64) at 320 per unit of depth; on screen
   (x 0..320, y within 120) it draws a pointer line (D_80091204's offsets for label n, the last scaled by the
   label's length) and the label str 5 above its end (at its far end for label 1). */
void func_80058394(Sub80045198 *p, s32 n, char *str, s32 len) {
    SVECTOR v;
    VECTOR out;
    Sub8007BA2C scr[3];
    long flag;
    s32 x;
    s32 y;
    s8 *e;

    v.vx = p->unk398->unk8.unk0;
    v.vz = p->unk398->unk8.unk4;
    v.vy = p->unk398->unk8.unk2 - p->unk398->height;
    func_80029F64(&v, &out, &flag);
    if (out.vz > 0) {
        x = out.vx * 320 / out.vz;
        y = out.vy * 320 / out.vz;
        x += 160;
        if ((u32)x <= 320 && y >= -120 && y <= 120) {
            y += 120;
            e = &D_80091204[n * 3];
            scr[0].unk0 = x;
            scr[0].unk2 = y;
            scr[1].unk0 = scr[0].unk0 + e[0];
            scr[1].unk2 = scr[2].unk2 = scr[0].unk2 + e[1];
            scr[2].unk0 = scr[1].unk0 + e[2] * len;
            func_8006674C(scr, D_80091164, 2, 0x10, 1);
            scr[1].unk2 -= 5;
            if (n != 0) {
                scr[1].unk0 = scr[2].unk0;
            }
            func_80057F88(scr[1].unk0, scr[1].unk2, 0x10, 0x38, 0xD, str);
        }
    }
}

/* AC1 fdat202 func_8005154C */
void func_80058540(SVECTOR *v0, long *sxy) {
    gte_ldv0(v0);
    gte_rtps();
    gte_stsxy(sxy);
}

/* AC1 fdat203 func_80052238: the aim box (row unkC bit 0: eight corners from the row's angles, in another
   colour while the marker t holds a lock) and the aim line toward t's target (bit 1). */
void func_80058560(BPlayerRow *r, Marker *t) {
    SVECTOR ang;
    SVECTOR rel;
    SVECTOR pts[8];
    Sub8007BA2C scr[9];
    MATRIX m;
    SVECTOR dir;
    SVECTOR rot;
    BActor *a;
    s32 c;
    s32 d;
    s32 i;
    s32 n;
    s16 w;

    a = D_8003EAA0->unk398;
    if (r->unkC != 0) {
        w = D_8019D4F0.view.t[0];
        rel.vx = a->unk8.unk0 - w;
        w = D_8019D4F0.view.t[1];
        rel.vy = a->unk8.unk2 - w;
        w = D_8019D4F0.view.t[2];
        rel.vz = a->unk8.unk4 - w;
        func_80029904(&D_8019D4F0.view, &rel, (VECTOR *)m.t);
        ang.vy = -a->unk10.unk2;
        ang.vx = -D_8003EAA0->unk218;
        ang.vz = 0;
        func_8002A224(&ang, &m);
        func_80029444(&D_8019D4F0.view, &m, &m);
        func_80029B24(&m);
        func_80029BB4(&m);
        if (r->unkC & 1) {
            c = func_80028B64(r->unk1E) * 4;
            d = func_80028B64(r->unk1C) * 4;
            pts[0].vx = pts[5].vx = -c + 0x200;
            pts[1].vx = pts[4].vx = c - 0x200;
            pts[2].vx = pts[3].vx = c;
            pts[6].vx = pts[7].vx = -c;
            pts[0].vy = pts[1].vy = -d;
            pts[2].vy = pts[7].vy = -d + 0x200;
            pts[4].vy = pts[5].vy = d;
            pts[3].vy = pts[6].vy = d - 0x200;
            pts[0].vz = pts[1].vz = pts[2].vz = pts[3].vz = pts[4].vz = pts[5].vz = pts[6].vz = pts[7].vz = 0x4000;
            func_80058540(&pts[0], (long *)&scr[0]);
            func_80058540(&pts[1], (long *)&scr[1]);
            func_80058540(&pts[2], (long *)&scr[2]);
            func_80058540(&pts[3], (long *)&scr[3]);
            func_80058540(&pts[4], (long *)&scr[4]);
            func_80058540(&pts[5], (long *)&scr[5]);
            func_80058540(&pts[6], (long *)&scr[6]);
            func_80058540(&pts[7], (long *)&scr[7]);
            scr[8] = scr[0];
            if (t != NULL && t->target != NULL && (t->pos.pad & 8)) {
                func_8006674C(scr, D_8009118C, 8, 0x10, -1);
            } else {
                func_8006674C(scr, D_80091188, 8, 0x10, -1);
            }
        }
        if ((r->unkC & 2) && t != NULL) {
            n = (D_801D1D1C & 3) + 1;
            if (t->target != NULL) {
                ang.vy = -a->unk10.unk2;
                ang.vx = 0;
                func_8002A224(&ang, &m);
                func_80029444(&D_8019D4F0.view, &m, &m);
                func_80029B24(&m);
                rot.vy = t->rel.vy;
                rot.vx = -t->rel.vx - D_8003EAA0->unk218;
                func_80014B30(&rot, &dir);
            } else {
                dir.vx = dir.vy = 0;
                dir.vz = 0x1000;
            }
            pts[0].vx = pts[1].vx = (dir.vx * n) >> 2;
            pts[0].vy = pts[1].vy = (dir.vy * n) >> 2;
            pts[0].vz = pts[1].vz = ((dir.vz * n) >> 2) + 0x400;
            pts[0].vx -= 0x96;
            pts[1].vx += 0x96;
            dir.vx >>= 1;
            dir.vy >>= 1;
            dir.vz >>= 1;
            for (i = 0; i < 3; i++) {
                func_80058540(&pts[0], (long *)&scr[0]);
                func_80058540(&pts[1], (long *)&scr[1]);
                func_8006674C(scr, D_80091194, 1, 0x10, 1);
                pts[0].vx += dir.vx;
                pts[0].vy += dir.vy;
                pts[0].vz += dir.vz;
                pts[1].vx += dir.vx;
                pts[1].vy += dir.vy;
                pts[1].vz += dir.vz;
            }
            while (--i != 0) {
            }
        }
    }
}

void func_800589C8(s32 arg0, s32 arg1, s32 arg2) {
    D_8009120C[3].unk8 = arg2;
    D_8009120C[2].unk8 = arg2;
    D_8009120C[1].unk8 = arg2;
    D_8009120C[0].unk8 = arg2;
    func_8005822C(arg0, arg1, 4, D_8009120C);
}

/* AC1 fdat202 func_800519F8 */
void func_80058A00(Marker *m) {
    VECTOR out;
    s32 flag;
    s32 x;
    s32 y;
    s32 d;

    if (m->target == NULL) {
        return;
    }
    func_80029F64(&m->pos, &out, &flag);
    if (out.vz <= 0) {
        return;
    }
    x = (out.vx * 320) / out.vz;
    y = (out.vy * 320) / out.vz;
    d = (x - m->x) >> 2;
    if (d == 0) {
        m->x = x;
    } else {
        m->x += d;
        x = m->x;
    }
    d = (y - m->y) >> 2;
    if (d == 0) {
        m->y = y;
    } else {
        m->y += d;
        y = m->y;
    }
    if (x >= -0xBC && x <= 0xBC && y >= -0x86 && y <= 0x86) {
        x += 0xA0;
        y += 0x78;
        if (m->pos.pad & 8) {
            func_800589C8(x, y, 0xC);
            func_80057F88(x + 0xE, y - 0xF, 0x10, 0x38, 0, D_80050E40);
            func_80058308(0xE, x, y, 2, 8, -6, 0xE, -0xA, 0x1E, -0xA);
        } else {
            char buf[0x10];
            s32 k;

            func_800589C8(x, y, 0xB);
            func_800128F4(buf, m->val);
            func_80058308(0xD, x, y, 2, 8, -6, 0xE, -0xA,
                          func_80057F88(x + 0xF, y - 0xF, 0x10, 0x38, 0, buf) + 0xE, -0xA);
            if (m->pos.pad & 4) {
                k = func_800128F4(buf, m->unk26) * 4 + 0xD;
                func_80058308(0xD, x, y, 2, -8, 6, -0xE, 0xA,
                              -0xE - func_80057F88(x - k, y + 5, 0x10, 0x38, 0, buf), 0xA);
            }
        }
    }
}

void func_80058CA0(s32 arg0, s32 arg1, s32 arg2) {
    D_80091234[3].unk8 = arg2;
    D_80091234[2].unk8 = arg2;
    D_80091234[1].unk8 = arg2;
    D_80091234[0].unk8 = arg2;
    func_8005822C(arg0, arg1, 4, D_80091234);
}

/* AC1 fdat202 func_80051CDC */
void func_80058CD8(s32 arg0, s32 arg1, s32 arg2) {
    func_8005822C(arg0, arg1, arg2 * 2, D_8009125C);
}

/* Draws a HUD target marker: its position projected (MOA inlines RotTrans: rtv0tr, 320 / z), eased toward by a
   quarter, then if on screen the frame, "LOCK" and its locks (returns 1), or the frame, the number and
   a box that fits it (returns 0). */
s32 func_80058D00(Marker *m) {
    VECTOR out;
    s32 flag;
    s32 x;
    s32 y;
    s32 d;

    if (m->target == NULL) {
        return;
    }
    gte_ldv0(&m->pos);
    gte_rtv0tr();
    gte_stlvnl(&out);
    gte_stflg(&flag);
    if (out.vz <= 0) {
        return;
    }
    x = (out.vx * 320) / out.vz;
    y = (out.vy * 320) / out.vz;
    d = (x - m->x) >> 2;
    if (d == 0) {
        m->x = x;
    } else {
        m->x += d;
        x = m->x;
    }
    d = (y - m->y) >> 2;
    if (d == 0) {
        m->y = y;
    } else {
        m->y += d;
        y = m->y;
    }
    if (x >= -0xBC && x <= 0xBC && y >= -0x86 && y <= 0x86) {
        x += 0xA0;
        y += 0x78;
        if (m->pos.pad & 8) {
            func_80058CA0(x, y, 0xC);
            func_80057F88(x + 0x16, y + 7, 0x10, 0x38, 0, D_80050E40);
            func_80058308(0xE, x, y, 2, 0x10, 4, 0x16, 0xC, 0x26, 0xC);
            func_80058CD8(x, y, m->unk26);
            return 1;
        } else {
            char buf[0x10];

            func_80058CA0(x, y, 0xB);
            func_800128F4(buf, m->val);
            func_80058308(0xD, x, y, 2, 0x10, 4, 0x16, 0xC,
                          func_80057F88(x + 0x17, y + 7, 0x10, 0x38, 0, buf) + 0x16, 0xC);
            return 0;
        }
    }
}

/* AC1 fdat202 func_80051F28: while *a is set and the aim marker is on (aim.pad), draws its sprite where
   aimAt projects, when that is on screen. */
void func_80058F60(s32 *a) {
    VECTOR v;
    Vec2s pos;
    s32 flag[2];
    s32 x;
    s32 y;

    if (*a == 0) {
        return;
    }
    if (D_8003EAA0->aim.pad == 0) {
        return;
    }
    func_80029F64(&D_8003EAA0->aimAt, &v, flag);
    if (v.vz <= 0) {
        return;
    }
    x = (v.vx * 320) / v.vz;
    y = (v.vy * 320) / v.vz;
    if ((u32)(x + 0xA8) < 0x151 && y >= -0x80 && y <= 0x80) {
        pos.x = x + 0x98;
        pos.y = y + 0x70;
        func_80066204(&pos, &D_80092FE0, 0, &D_80091168, 0x10, 2);
    }
}

void func_8005904C(s32 arg0, s32 arg1, s32 arg2) {
    D_800912D4.unk12 = arg2;
    D_800912D4.unk8 = arg2;
    func_8005822C(arg0, arg1, 2, (Elem80051CDC *)&D_800912D4);
}

/* AC1 fdat202 func_80052048 */
void func_8005907C(Marker *m) {
    VECTOR out;
    s32 flag;
    s32 x;
    s32 y;
    s32 d;

    if (m->target == NULL) {
        return;
    }
    func_80029F64(&m->pos, &out, &flag);
    if (out.vz <= 0) {
        return;
    }
    x = (out.vx * 320) / out.vz;
    y = (out.vy * 320) / out.vz;
    d = (x - m->x) >> 2;
    if (d == 0) {
        m->x = x;
    } else {
        m->x += d;
        x = m->x;
    }
    d = (y - m->y) >> 2;
    if (d == 0) {
        m->y = y;
    } else {
        m->y += d;
        y = m->y;
    }
    if (x >= -0xB5 && x <= 0xB5 && y >= -0x88 && y <= 0x88) {
        x += 0xA0;
        y += 0x78;
        if (m->pos.pad & 8) {
            func_8005904C(x, y, 0xC);
            func_80057F88(x - 8, y - 0x12, 0x10, 0x38, 0, D_80050E40);
            func_80058308(0xE, x, y, 1, -8, -0xD, 8, -0xD);
            func_80058308(0xE, x, y, 1, 0, -0xA, 0, -0xC);
        } else {
            char buf[0x10];
            s32 w;
            s32 k;
            s32 j;

            func_8005904C(x, y, 0xB);
            w = (func_800128F4(buf, m->val) * 4) >> 1;
            k = w - 1;
            func_80057F88(x - k, y - 0x12, 0x10, 0x38, 0, buf);
            func_80058308(0xD, x, y, 1, -w, -0xD, w, -0xD);
            func_80058308(0xD, x, y, 1, 0, -0xA, 0, -0xC);
            if (m->pos.pad & 4) {
                w = (func_800128F4(buf, m->unk26) * 4) >> 1;
                j = w - 1;
                func_80057F88(x - j, y + 0xE, 0x10, 0x38, 0, buf);
                func_80058308(0xD, x, y, 1, -w, 0xD, w, 0xD);
                func_80058308(0xD, x, y, 1, 0, 0xA, 0, 0xC);
            }
        }
    }
}

/* AC1 fdat202 func_8005360C */
s32 func_80059370(Obj80053908 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u16 x;
    u16 y;
    s32 ret;

    x = arg1;
    y = arg2;
    D_8019D4F0.files[arg3] = (u8 *)arg0;
    ret = func_800162A4(x, y);
    func_80016A58(x, y, arg0);
    func_8005D13C((u8 *)arg0 + arg0->unk8);
    return ret;
}

/* AC1 fdat202 func_80053688: copies model arg1's TMD objects into model arg0, row by row. */
void func_800593EC(s32 arg0, s32 arg1) {
    u8 *src;
    u8 *dst;
    u32 nrows;
    u32 n;
    s32 base;
    TmdObj *s;
    TmdObj *col;
    TmdObj *d;

    src = D_8019D4F0.files[arg1] + ((s32 *)D_8019D4F0.files[arg1])[2];
    nrows = ((u32 *)src)[2] / ((u32 *)src)[0];
    dst = D_8019D4F0.files[arg0] + ((s32 *)D_8019D4F0.files[arg0])[2];
    base = 0;
    s = (TmdObj *)(src + 0xC);
    while (nrows-- != 0) {
        col = (TmdObj *)(src + 0xC);
        n = ((u32 *)src)[0];
        while (n-- != 0) {
            d = (TmdObj *)(dst + 0xC) + col->pad16 + base;
            col++;
            func_8001583C((u8 *)d, (u8 *)s, 7);
            s->unkE |= 0x2000;
            d->unkE |= 0x8000;
            d->pad16 = arg1;
            s++;
        }
        base += ((u32 *)dst)[0];
    }
}

/* AC1 fdat202 func_800537FC */
s32 func_8005955C(Obj80053908 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 ret;

    ret = func_80059370(arg0, arg1, arg2, arg4);
    func_800593EC(arg3, arg4);
    return ret;
}

/* AC1 fdat202 func_80053848: a TMD file set: each file over 4 bytes goes into the render global's files[]
   from idx on and becomes the current TMD while func_8005D13C sets it up. */
void func_800595A4(u16 idx, s32 *arg1) {
    u16 n = *arg1++;

    while (n-- != 0) {
        u32 size = *arg1;

        if (size >= 5) {
            u8 *tmd;

            D_8019D4F0.files[idx] = (u8 *)arg1;
            tmd = (u8 *)arg1 + arg1[2];
            D_8019D4F0.tmd = tmd;
            func_8005D13C(tmd);
        }
        arg1 = (s32 *)((u8 *)arg1 + size);
        idx++;
    }
}

void func_80059664(u16 i, u8 *t) {
    D_8019D4F0.files[i] = t;
    t += ((s32 *)t)[2];
    D_8019D4F0.tmd = t;
    func_8005D13C(t);
}

/* AC1 fdat202 func_80053950 */
void func_800596AC(void *pose, AnimPart *parts) {
    u16 *s = pose;
    s32 n = *s++;

    while (--n != -1) {
        s32 cmd = *s++;
        s32 i = cmd >> 8;
        s32 sub = (cmd >> 4) & 0xF;
        AnimPart *p = &parts[i];

        cmd &= 0xF;

        switch (cmd) {
        case 2:
            p->obj = *s++;
            break;
        case 3: {
            s32 v = *s++;

            if (v != 0xFFFF) {
                p->parent = &parts[v];
            }
            break;
        }
        case 8:
            switch (sub) {
            case 0:
                p->obj = -2;
                p->parent = NULL;
                p->flags &= ~3;
                break;
            case 1:
                p->obj = -1;
                p->flags = 0;
                break;
            }
            break;
        }
    }
}

/* AC1 fdat202 func_80053A54 */
u16 *func_800597B0(u16 *stream, AnimPart *parts, s32 from, s32 to, s32 mask) {
    s32 n;
    s32 cmd;
    s32 k;
    AnimPart *p;

    for (; from <= to; from++) {
        n = *stream++;
        while (--n != -1) {
            cmd = *stream++;
            p = &parts[cmd >> 8];
            if (cmd & 1) {
                if (p->flags & mask) {
                    goto skip;
                }
                k = cmd & 0xC;
                if (k != 0) {
                    if (k == 4) {
                        p->brot[0] += *stream++;
                        p->brot[1] += *stream++;
                        p->brot[2] += *stream++;
                    } else if (k == 8) {
                        p->brot[0] += ((s8 *)stream)[0];
                        p->brot[1] += ((s8 *)stream)[1];
                        p->brot[2] += ((s8 *)stream)[2];
                        stream += 2;
                    }
                    p->flags |= 1;
                }
                k = cmd & 0x30;
                if (k != 0) {
                    if (k == 0x10) {
                        p->bscale[0] = (p->bscale[0] * *stream++) >> 12;
                        p->bscale[1] = (p->bscale[1] * *stream++) >> 12;
                        p->bscale[2] = (p->bscale[2] * *stream++) >> 12;
                    } else if (k == 0x20) {
                        p->bscale[0] = (p->bscale[0] * ((s8 *)stream)[0]) >> 12;
                        p->bscale[1] = (p->bscale[1] * ((s8 *)stream)[1]) >> 12;
                        p->bscale[2] = (p->bscale[2] * ((s8 *)stream)[2]) >> 12;
                        stream += 2;
                    }
                    p->flags |= 1;
                }
                k = cmd & 0xC0;
                if (k != 0) {
                    if (k == 0x40) {
                        p->btrans[0] += *stream++;
                        p->btrans[1] += *stream++;
                        p->btrans[2] += *stream++;
                    } else if (k == 0x80) {
                        p->btrans[0] += ((s8 *)stream)[0];
                        p->btrans[1] += ((s8 *)stream)[1];
                        p->btrans[2] += ((s8 *)stream)[2];
                        stream += 2;
                    }
                }
            } else {
                if (p->flags & mask) {
                    goto skip;
                }
                k = cmd & 0xC;
                if (k != 0) {
                    if (k == 4) {
                        p->brot[0] = *stream++;
                        p->brot[1] = *stream++;
                        p->brot[2] = *stream++;
                    } else if (k == 8) {
                        p->brot[0] = ((s8 *)stream)[0];
                        p->brot[1] = ((s8 *)stream)[1];
                        p->brot[2] = ((s8 *)stream)[2];
                        stream += 2;
                    } else if (k == 0xC) {
                        p->brot[0] = p->brot[1] = p->brot[2] = 0;
                    }
                    p->flags |= 1;
                }
                k = cmd & 0x30;
                if (k != 0) {
                    if (k == 0x10) {
                        p->bscale[0] = *stream++;
                        p->bscale[1] = *stream++;
                        p->bscale[2] = *stream++;
                    } else if (k == 0x20) {
                        p->bscale[0] = ((s8 *)stream)[0];
                        p->bscale[1] = ((s8 *)stream)[1];
                        p->bscale[2] = ((s8 *)stream)[2];
                        stream += 2;
                    } else if (k == 0x30) {
                        p->bscale[0] = p->bscale[1] = p->bscale[2] = 0x1000;
                    }
                    p->flags |= 1;
                }
                k = cmd & 0xC0;
                if (k != 0) {
                    if (k == 0x40) {
                        p->btrans[0] = *stream++;
                        p->btrans[1] = *stream++;
                        p->btrans[2] = *stream++;
                    } else if (k == 0x80) {
                        p->btrans[0] = ((s8 *)stream)[0];
                        p->btrans[1] = ((s8 *)stream)[1];
                        p->btrans[2] = ((s8 *)stream)[2];
                        stream += 2;
                    } else if (k == 0xC0) {
                        p->btrans[0] = p->btrans[1] = p->btrans[2] = 0;
                    }
                }
            }
            continue;
        skip:
            k = cmd & 0xC;
            if (k != 0) {
                if (k == 4) {
                    stream += 3;
                } else if (k == 8) {
                    stream += 2;
                }
            }
            k = cmd & 0x30;
            if (k != 0) {
                if (k == 0x10) {
                    stream += 3;
                } else if (k == 0x20) {
                    stream += 2;
                }
            }
            k = cmd & 0xC0;
            if (k != 0) {
                if (k == 0x40) {
                    stream += 3;
                } else if (k == 0x80) {
                    stream += 2;
                }
            }
        }
    }
    return stream;
}

/* AC1 fdat202 func_80053FAC */
void func_80059D04(u16 *p, AnimPart *parts, s32 blend, s32 mask) {
    AnimPart *part;
    s32 e;
    s32 t;
    AnimScratch *sp;

    sp = (AnimScratch *)0x1F800000;
    gte_lddp(blend);
    for (sp->n = *p++ - 1; sp->n != -1; sp->n--) {
        e = *p++;
        part = &parts[e >> 8];
        if ((e & 1) && !(part->flags & mask)) {
            t = e & 0xC;
            if (t != 0) {
                if (t == 4) {
                    sp->d[0] = *p++;
                    sp->d[1] = *p++;
                    sp->d[2] = *p++;
                pos:
                    gte_ldsv(sp->d);
                    gte_gpf12();
                    gte_stsv(sp->d);
                    part->rot[0] += sp->d[0];
                    part->rot[1] += sp->d[1];
                    part->rot[2] += sp->d[2];
                } else if (t == 8) {
                    sp->d[0] = (s8)((u8 *)p)[0];
                    sp->d[1] = (s8)((u8 *)p)[1];
                    sp->d[2] = (s8)((u8 *)p)[2];
                    p += 2;
                    goto pos;
                }
                part->flags |= 1;
            }
            t = e & 0x30;
            if (t != 0) {
                if (t == 0x10) {
                    part->scale[0] = (part->scale[0] * (((((s16)*p++ - 0x1000) * blend) + 0x1000) >> 12)) >> 12;
                    part->scale[1] = (part->scale[1] * (((((s16)*p++ - 0x1000) * blend) + 0x1000) >> 12)) >> 12;
                    part->scale[2] = (part->scale[2] * (((((s16)*p++ - 0x1000) * blend) + 0x1000) >> 12)) >> 12;
                } else if (t == 0x20) {
                    part->scale[0] = (part->scale[0] * (((((s8 *)p)[0] - 0x1000) * blend + 0x1000) >> 12)) >> 12;
                    part->scale[1] = (part->scale[1] * (((((s8 *)p)[1] - 0x1000) * blend + 0x1000) >> 12)) >> 12;
                    part->scale[2] = (part->scale[2] * (((((s8 *)p)[2] - 0x1000) * blend + 0x1000) >> 12)) >> 12;
                    p += 2;
                }
                part->flags |= 1;
            }
            t = e & 0xC0;
            if (t != 0) {
                if (t == 0x40) {
                    sp->d[0] = *p++;
                    sp->d[1] = *p++;
                    sp->d[2] = *p++;
                rot:
                    gte_ldsv(sp->d);
                    gte_gpf12();
                    gte_stsv(sp->d);
                    part->trans[0] += sp->d[0];
                    part->trans[1] += sp->d[1];
                    part->trans[2] += sp->d[2];
                } else if (t == 0x80) {
                    sp->d[0] = (s8)((u8 *)p)[0];
                    sp->d[1] = (s8)((u8 *)p)[1];
                    sp->d[2] = (s8)((u8 *)p)[2];
                    p += 2;
                    goto rot;
                }
            }
        } else {
            t = e & 0xC;
            if (t != 0) {
                if (t == 4) {
                    p += 3;
                } else if (t == 8) {
                    p += 2;
                }
            }
            t = e & 0x30;
            if (t != 0) {
                if (t == 0x10) {
                    p += 3;
                } else if (t == 0x20) {
                    p += 2;
                }
            }
            t = e & 0xC0;
            if (t != 0) {
                if (t == 0x40) {
                    p += 3;
                } else if (t == 0x80) {
                    p += 2;
                }
            }
        }
    }
}

/* AC1 fdat202 func_800543F0 */
void func_8005A148(Elem8005460C *arg0) {
    AnimPart *p = (AnimPart *)arg0;
    AnimPart *parent;

    if (!(p->flags & 2)) {
        return;
    }
    parent = p->parent;
    if (parent == NULL) {
        p->world.t[0] = (s16)p->trans[0];
        p->world.t[1] = (s16)p->trans[1];
        p->world.t[2] = (s16)p->trans[2];
        {
            u32 *s;
            u32 *d;
            s32 i;
            s = (u32 *)p->m;
            d = (u32 *)&p->world;
            for (i = 5; i != 0; i--) {
                *d++ = *s++;
            }
        }
    } else {
        func_8005A148((Elem8005460C *)parent);
        gte_SetRotMatrix(&parent->world);
        gte_SetTransMatrix(&parent->world);
        gte_ldv0(p->trans);
        gte_rtv0tr();
        gte_stlvnl(p->world.t);
        if (p->flags & 0x20) {
            {
                u32 *s;
                u32 *d;
                s32 i;
                s = (u32 *)p->m;
                d = (u32 *)&p->world;
                for (i = 5; i != 0; i--) {
                    *d++ = *s++;
                }
            }
        } else {
            gte_ldclmv(&p->m[0][0]);
            gte_rtir();
            gte_stclmv(&p->world.m[0][0]);
            gte_ldclmv(&p->m[0][1]);
            gte_rtir();
            gte_stclmv(&p->world.m[0][1]);
            gte_ldclmv(&p->m[0][2]);
            gte_rtir();
            gte_stclmv(&p->world.m[0][2]);
        }
    }
    p->flags &= ~2;
}

/* AC1 fdat202 func_8005460C */
void func_8005A360(Elem8005460C *arg0, s32 arg1) {
    s32 i;
    Elem8005460C *p;

    p = arg0;
    i = arg1 - 1;
    if (arg1 != 0) {
        do {
            func_8005A148(p);
            i--;
            p++;
        } while (i != -1);
    }
}

/* AC1 fdat202 func_80054660 */
void func_8005A3B0(s16 *anim, s32 time, s32 *frame, s32 *arg3) {
    u8 unused[1]; /* retail keeps an 8-byte frame it never touches */
    s32 n;
    s32 sum;
    s32 i;

    anim++;
    n = *anim++;
    sum = 0;
    for (i = 0; i < n; i++) {
        s32 len = *anim++;

        sum += len;
        if (time < sum) {
            *frame = i - 1;
            *arg3 = (((time - (sum - len)) << 12) + 0x800) / len;
            return;
        }
    }
    *frame = 0;
    *arg3 = 0;
}

/* An angle (base + delta, 12 bits) kept within the arc lo..hi: delta itself when it lies inside, else the
   nearer end; returned relative to base. */
s32 func_8005A424(s32 base, s32 lo, s32 hi, s32 delta) {
    s32 d1;
    s32 d2;

    delta += base;
    d1 = (delta - lo) & 0xFFF;
    if (((hi - lo) & 0xFFF) < d1) {
        if (d1 > 0x800) {
            d1 = 0x1000 - d1;
        }
        d2 = (delta - hi) & 0xFFF;
        if (d2 > 0x800) {
            d2 = 0x1000 - d2;
        }
        if (d1 >= d2) {
            return hi - base;
        }
        return lo - base;
    }
    return d1 + lo - base;
}

/* AC1 fdat202 func_80054750 (the parts' allocation retried by a goto loop: in a while, loop.c hoists the heap's
   address into a saved register) */
ModelInst *func_8005A498(ModelInst **slot, s32 idx, s32 anim, s32 time, s32 blendStep, s32 ovl,
                         s32 ovlTime, SVECTOR *aim) {
    SVECTOR ang;
    s32 frame;
    s32 x;
    s32 oframe;
    s32 ox;
    ModelInst *inst;
    ModelInfo *model;
    AnimPart *p;
    AnimChain *c;
    AnimChain *e;
    s16 *a;
    u16 *o;
    s32 n;
    s32 changed;
    s32 ovlChanged;
    s32 f;
    s32 g;

    ovlChanged = 0;
    inst = *slot;
    changed = 0;
    if (inst != NULL && inst->state == 2) {
        return inst;
    }
    model = (ModelInfo *)D_8019D4F0.files[idx];
    if (inst == NULL) {
        inst = (ModelInst *)func_8005B6F8();
        if (inst == NULL) {
            return NULL;
        }
    init:
        inst->model = idx;
        inst->slot = slot;
        {
            AnimPart *t;

        retry:
            if ((t = inst->parts = func_800164EC(D_8009BF48, model->nparts * sizeof(AnimPart), &inst->parts, 0)) == NULL) {
                func_8005B624();
                goto retry;
            }
            p = t;
        }
        func_8001589C(p, 0, model->nparts * (sizeof(AnimPart) / 4));
        {
            s32 i = model->nparts;
            while (--i != -1) {
                p->flags = 0;
                p++;
            }
        }
        func_800596AC((u8 *)model + model->init, inst->parts);
        *slot = inst;
        if (aim->pad != -1) {
            c = (AnimChain *)((u8 *)model + ((s32 *)((u8 *)model + model->chains))[aim->pad]);
            ang = *aim;
            n = c->n;
            e = c + 1;
            ang.vx = func_8005A424(c->a[0], c->lo[0], c->hi[0], aim->vx);
            ang.vy = func_8005A424(c->a[1], c->lo[1], c->hi[1], aim->vy);
            ang.vz = func_8005A424(c->a[2], c->lo[2], c->hi[2], aim->vz);
            while (--n != -1) {
                /* tested through t, used through its copy q: the copy is what gives retail's registers */
                AnimPart *t = &inst->parts[e->n];
                AnimPart *q;

                if (!(t->flags & 0x40)) {
                    q = t;
                    if ((g = ang.vx) < 0) {
                        f = e->lo[0];
                    } else {
                        f = e->hi[0];
                    }
                    q->smooth[0] = q->rot[0] = e->a[0] + ((g * f) >> 12);
                    if ((g = ang.vy) < 0) {
                        f = e->lo[1];
                    } else {
                        f = e->hi[1];
                    }
                    q->smooth[1] = q->rot[1] = e->a[1] + ((g * f) >> 12);
                    if ((g = ang.vz) < 0) {
                        f = e->lo[2];
                    } else {
                        f = e->hi[2];
                    }
                    q->smooth[2] = q->rot[2] = e->a[2] + ((g * f) >> 12);
                }
                e++;
            }
        }
        inst->chain = aim->pad;
        inst->info = NULL;
    } else if (inst->model != idx) {
        func_8005B5DC((Obj800558A8 *)inst);
        inst->anim = 0xFF;
        changed = 1;
        goto init;
    } else {
        if (inst->chain != aim->pad) {
            if (inst->chain != -1) {
                AnimChain *c = (AnimChain *)((u8 *)model + ((s32 *)((u8 *)model + model->chains))[inst->chain]);
                p = &inst->parts[c[1].n];
                n = c->n;
                e = c + 1;
                if (p->parent != NULL) {
                    func_800148D0(&p->parent->world, &ang);
                    p->smooth[0] = p->rot[0] -= ang.vx;
                    p->smooth[1] = p->rot[1] -= ang.vy;
                    p->smooth[2] = p->rot[2] -= ang.vz;
                } else {
                    p->smooth[0] = p->rot[0];
                    p->smooth[1] = p->rot[1];
                    p->smooth[2] = p->rot[2];
                }
                while (--n != -1) {
                    p = &inst->parts[e->n];
                    e++;
                    p->flags = (p->flags & ~0x38) | 4;
                }
                inst->chain = -1;
                changed = 1;
            }
            if (aim->pad != -1) {
                AnimChain *c = (AnimChain *)((u8 *)model + ((s32 *)((u8 *)model + model->chains))[aim->pad]);

                e = c + 1;
                n = c->n;
                p = &inst->parts[e->n];
                func_800148D0(&p->world, (SVECTOR *)p->rot);
                for (;;) {
                    p->smooth[0] = p->rot[0];
                    p->smooth[1] = p->rot[1];
                    p->smooth[2] = p->rot[2];
                    if (--n == 0) {
                        break;
                    }
                    e++;
                    p = &inst->parts[e->n];
                }
            }
            inst->chain = aim->pad;
        }
        if (inst->ovl != ovl) {
            if (inst->ovl != 0xFF) {
                u16 *l = (u16 *)((u8 *)model + ((s32 *)((u8 *)model + model->ovls))[inst->ovl]);
                s32 i = *l++;

                while (--i != -1) {
                    AnimPart *q = &inst->parts[*l++];

                    q->flags = (q->flags & ~0x48) | 4;
                }
                changed = 1;
            }
            if (ovl != 0xFF) {
                u16 *l = (u16 *)((u8 *)model + ((s32 *)((u8 *)model + model->ovls))[ovl]);
                s32 i = *l++;

                while (--i != -1) {
                    AnimPart *q = &inst->parts[*l++];

                    q->flags = (q->flags & ~4) | 0x48;
                    q->brot[0] = q->smooth[0] = q->rot[0];
                    q->brot[1] = q->smooth[1] = q->rot[1];
                    q->brot[2] = q->smooth[2] = q->rot[2];
                }
            } else {
                inst->ovl = 0xFF;
            }
            inst->ovl = ovl;
            ovlChanged = 1;
        }
        if (inst->anim != anim) {
            inst->blendStep = 0;
            if (blendStep != 0) {
                AnimPart *q = inst->parts;
                s32 i = model->nparts;

                while (--i != -1) {
                    if (!(q->flags & 0x50)) {
                        q->flags = (q->flags | 0x80) & ~0xC;
                        q->smooth[0] = q->rot[0];
                        q->smooth[1] = q->rot[1];
                        q->smooth[2] = q->rot[2];
                        q->tsnap[0] = q->trans[0];
                        q->tsnap[1] = q->trans[1];
                        q->tsnap[2] = q->trans[2];
                    }
                    q++;
                }
                inst->blendStep = blendStep;
                inst->blend = 0x1000;
            }
        }
    }
    {
        s32 *tbl = (s32 *)((u8 *)model + model->anims);

        a = (s16 *)((u8 *)tbl + tbl[anim]);
    }
    func_8005A3B0(a, time, &frame, &x);
    a += a[1] + 2;
    if (changed || inst->anim != anim || frame < inst->frame || inst->info != model) {
        AnimPart *q = inst->parts;
        s32 i = model->nparts;

        while (--i != -1) {
            q->flags &= ~3;
            q++;
        }
        inst->stream = (u16 *)a;
        inst->stream = func_800597B0(inst->stream, inst->parts, 0, frame, 8);
    } else if (inst->frame < frame) {
        inst->stream = func_800597B0(inst->stream, inst->parts, inst->frame + 1, frame, 8);
    }
    inst->anim = anim;
    inst->frame = frame;
    inst->unk8 = x;
    if (inst->ovl != 0xFF) {
        o = (u16 *)((u8 *)model + ((s32 *)((u8 *)model + model->ovls))[inst->ovl]);
        o += *o + 1;
        func_8005A3B0(o, ovlTime, &oframe, &ox);
        o += o[1] + 2;
        if (ovlChanged || oframe < inst->ovlFrame || inst->info != model) {
            inst->ovlStream = o;
            inst->ovlStream = func_800597B0(inst->ovlStream, inst->parts, 0, oframe, 0);
        } else if (inst->ovlFrame < oframe) {
            inst->ovlStream = func_800597B0(inst->ovlStream, inst->parts, inst->ovlFrame + 1, oframe, 0);
        }
        inst->ovlFrame = oframe;
    }
    {
        AnimPart *q = inst->parts;
        s32 i = model->nparts;

        while (--i != -1) {
            *(s32 *)&q->trans[0] = *(s32 *)&q->btrans[0];
            *(s32 *)&q->trans[2] = *(s32 *)&q->btrans[2];
            *(s32 *)&q->rot[1] = *(s32 *)&q->brot[1];
            *(s32 *)&q->scale[0] = *(s32 *)&q->bscale[0];
            q->scale[2] = q->bscale[2];
            q++;
        }
    }
    func_80059D04(inst->stream, inst->parts, x, 8);
    if (inst->chain != -1) {
        SVECTOR pang;

        c = (AnimChain *)((u8 *)model + ((s32 *)((u8 *)model + model->chains))[inst->chain]);
        ang = *aim;
        n = c->n;
        e = c + 1;
        if (inst->parts[e->n].parent != NULL) {
            func_800148D0(&inst->parts[e->n].parent->world, &pang);
            ang.vx = func_8005A424(c->a[0], c->lo[0] + pang.vx, c->hi[0] + pang.vx, aim->vx);
            ang.vy = func_8005A424(c->a[1], c->lo[1] + pang.vy, c->hi[1] + pang.vy, aim->vy);
            ang.vz = func_8005A424(c->a[2], c->lo[2] + pang.vz, c->hi[2] + pang.vz, aim->vz);
        } else {
            ang.vx = func_8005A424(c->a[0], c->lo[0], c->hi[0], aim->vx);
            ang.vy = func_8005A424(c->a[1], c->lo[1], c->hi[1], aim->vy);
            ang.vz = func_8005A424(c->a[2], c->lo[2], c->hi[2], aim->vz);
        }
        inst->parts[e->n].flags |= 0x20;
        while (--n != -1) {
            AnimPart *q = &inst->parts[e->n];

            if (!(q->flags & 0x40)) {
                q->flags |= 0x1C;
                if ((g = ang.vx) < 0) {
                    f = e->lo[0];
                } else {
                    f = e->hi[0];
                }
                q->rot[0] = e->a[0] + ((g * f) >> 12);
                if ((g = ang.vy) < 0) {
                    f = e->lo[1];
                } else {
                    f = e->hi[1];
                }
                q->rot[1] = e->a[1] + ((g * f) >> 12);
                if ((g = ang.vz) < 0) {
                    f = e->lo[2];
                } else {
                    f = e->hi[2];
                }
                q->rot[2] = e->a[2] + ((g * f) >> 12);
            }
            e++;
        }
    }
    if (inst->ovl != 0xFF) {
        func_80059D04(inst->ovlStream, inst->parts, ox, 0);
    }
    if (inst->blendStep != 0) {
        s32 b;

        if ((b = inst->blend -= inst->blendStep) <= 0) {
            AnimPart *q;
            s32 i;

            inst->blendStep = 0;
            q = inst->parts;
            i = model->nparts;
            while (--i != -1) {
                if (q->flags & 0x80) {
                    q->flags = (q->flags & ~0x80) | 1;
                }
                q++;
            }
        } else {
            SVECTOR *sv = (SVECTOR *)0x1F800000;
            AnimPart *q;
            s32 i;

            q = inst->parts;
            gte_lddp(b);
            i = model->nparts;
            while (--i != -1) {
                if (q->flags & 0x80) {
                    sv->vx = q->tsnap[0] - q->trans[0];
                    sv->vy = q->tsnap[1] - q->trans[1];
                    sv->vz = q->tsnap[2] - q->trans[2];
                    if (sv->vx != 0 || sv->vy != 0 || sv->vz != 0) {
                        gte_ldsv(sv);
                        gte_gpf12();
                        gte_stsv(sv);
                        q->trans[0] += sv->vx;
                        q->trans[1] += sv->vy;
                        q->trans[2] += sv->vz;
                    }
                    sv->vx = q->smooth[0] - q->rot[0];
                    sv->vy = q->smooth[1] - q->rot[1];
                    sv->vz = q->smooth[2] - q->rot[2];
                    if (sv->vx != 0 || sv->vy != 0 || sv->vz != 0) {
                        gte_ldsv(sv);
                        gte_gpf12();
                        gte_stsv(sv);
                        q->rot[0] += sv->vx;
                        q->rot[1] += sv->vy;
                        q->rot[2] += sv->vz;
                        q->flags |= 1;
                    }
                }
                q++;
            }
        }
    }
    {
    AnimPart *q = inst->parts;
    s32 i = model->nparts;

    while (--i != -1) {
        if (q->obj != -1) {
            if (q->flags & 4) {
                q->flags &= ~4;
                {
                    s32 d = (s16)q->rot[0] - q->smooth[0];

                    if (d >= -0x40 && d <= 0x40) {
                        q->smooth[0] = q->rot[0];
                    } else {
                        q->smooth[0] += d >> 3;
                        q->flags |= 4;
                    }
                    q->rot[0] = q->smooth[0];
                }
                {
                    s32 d = (s16)q->rot[1] - q->smooth[1];

                    if (d >= -0x40 && d <= 0x40) {
                        q->smooth[1] = q->rot[1];
                    } else {
                        q->smooth[1] += d >> 3;
                        q->flags |= 4;
                    }
                    q->rot[1] = q->smooth[1];
                }
                {
                    s32 d = (s16)q->rot[2] - q->smooth[2];

                    if (d >= -0x40 && d <= 0x40) {
                        q->smooth[2] = q->rot[2];
                    } else {
                        q->smooth[2] += d >> 3;
                        q->flags |= 4;
                    }
                    q->rot[2] = q->smooth[2];
                }
                goto mat;
            }
            if (q->flags & 1) {
            mat:
                func_80029F94((SVECTOR *)q->rot, (MATRIX *)q->m);
                if (q->scale[0] != 0x1000) {
                    q->m[0][0] = (q->m[0][0] * q->scale[0]) >> 12;
                    q->m[1][0] = (q->m[1][0] * q->scale[0]) >> 12;
                    q->m[2][0] = (q->m[2][0] * q->scale[0]) >> 12;
                }
                if (q->scale[1] != 0x1000) {
                    q->m[0][1] = (q->m[0][1] * q->scale[1]) >> 12;
                    q->m[1][1] = (q->m[1][1] * q->scale[1]) >> 12;
                    q->m[2][1] = (q->m[2][1] * q->scale[1]) >> 12;
                }
                if (q->scale[2] != 0x1000) {
                    q->m[0][2] = (q->m[0][2] * q->scale[2]) >> 12;
                    q->m[1][2] = (q->m[1][2] * q->scale[2]) >> 12;
                    q->m[2][2] = (q->m[2][2] * q->scale[2]) >> 12;
                }
                q->flags &= ~1;
            }
            q->flags |= 2;
        }
        q++;
    }
    }
    func_8005A360((Elem8005460C *)inst->parts, model->nparts);
    inst->state = 2;
    inst->info = model;
    return inst;
}

/* AC1 fdat202 func_8005583C */
void func_8005B570(void) {
    ModelInst *p;
    u16 i;

    p = D_8019DC20;
    i = 2;
    do {
        p->state = 0;
        p->parts = NULL;
        p++;
    } while (--i);
}

/* AC1 fdat202 func_8005586C */
void func_8005B5A0(void) {
    ModelInst *p;
    u16 i;

    p = D_8019DC20;
    i = 2;
    do {
        if (p->state != 0) {
            p->state = 1;
        }
        p++;
    } while (--i != 0);
}

/* AC1 fdat202 func_800558A8 */
void func_8005B5DC(Obj800558A8 *arg0) {
    arg0->unk0 = 0;
    *arg0->unk24 = 0;
    if (arg0->unk20 != NULL) {
        func_80016594(arg0->unk20);
        arg0->unk20 = NULL;
    }
}

/* AC1 fdat202 func_800558F4 */
void func_8005B624(void) {
    ModelInst *p;
    s16 i;

    p = D_8019DC20;
    i = 1;
    do {
        if (p->state != 0) {
            func_8005B5DC((Obj800558A8 *)p);
        }
        i--;
        p++;
    } while (i != -1);
}

/* AC1 fdat202 func_80055964 */
void func_8005B690(void) {
    ModelInst *p;
    u16 i;

    p = D_8019DC20;
    i = 2;
    do {
        if (p->state == 1) {
            func_8005B5DC((Obj800558A8 *)p);
        }
        p++;
    } while (--i != 0);
}

/* AC1 fdat202 func_800559D0: a free model instance (of 2), reset; NULL when none. */
ModelInst *func_8005B6F8(void) {
    ModelInst *p = D_8019DC20;
    u16 i = 2;

    do {
        if (p->state == 0) {
            p->anim = 0xFF;
            p->chain = -1;
            p->ovl = 0xFF;
            return p;
        }
        p++;
    } while (--i != 0);
    return NULL;
}

s32 func_8005B748(s32 arg0, s32 arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3, s32 arg4, s32 arg5,
                  s32 arg6, s32 arg7, s32 *arg8) {
    VECTOR t;
    MATRIX m;
    VECTOR o;
    u8 *model;
    u8 *pts;
    s32 k;

    model = (u8 *)D_8019D4F0.files[arg1];
    pts = (u8 *)((TmdObj *)(model + ((s32 *)model)[2] + (arg6 * 32 + 0xC) - arg6 * 4))->scale;
    if (arg0 != 0) {
        AnimPart *p = ((ModelInst *)arg0)->parts + arg5;

        func_80013EF8(0x800 - arg3->unk2, &m);
        m.m[0][0] >>= 2;
        m.m[0][2] >>= 2;
        m.m[1][1] >>= 2;
        m.m[2][0] >>= 2;
        m.m[2][2] >>= 2;
        m.t[0] = arg2->unk0;
        m.t[1] = arg2->unk2;
        m.t[2] = arg2->unk4;
        func_80029B24(&m);
        func_80029BB4(&m);
        gte_ldlv0(p->world.t);
        gte_rtv0tr();
        gte_stlvnl(&t);
        gte_ldclmv(&p->world.m[0][0]);
        gte_rtir();
        gte_stclmv(&m.m[0][0]);
        gte_ldclmv(&p->world.m[0][1]);
        gte_rtir();
        gte_stclmv(&m.m[0][1]);
        gte_ldclmv(&p->world.m[0][2]);
        gte_rtir();
        gte_stclmv(&m.m[0][2]);
        func_80029B24(&m);
        func_80029BB4((MATRIX *)((u8 *)&t - 0x14));
        k = 1;
    } else {
        func_80013EF8(0x800 - arg3->unk2, &m);
        m.m[0][0] >>= 2;
        m.m[0][2] >>= 2;
        m.m[1][1] >>= 2;
        m.m[2][0] >>= 2;
        m.m[2][2] >>= 2;
        m.t[0] = arg2->unk0;
        m.t[1] = arg2->unk2;
        m.t[2] = arg2->unk4;
        func_80029B24(&m);
        func_80029BB4(&m);
        k = 2;
    }
    for (arg7--; arg7 != -1; arg7--) {
        SVECTOR *v = (SVECTOR *)(pts + (*arg8++ << 4) + (k << 3));

        gte_ldv0(v);
        gte_rtv0tr();
        gte_stlvnl(&o);
        ((SVECTOR *)arg4)->vx = o.vx;
        ((SVECTOR *)arg4)->vy = o.vy;
        ((SVECTOR *)arg4)->vz = o.vz;
        arg4 += sizeof(SVECTOR);
    }
    return 1;
}

/* AC1 fdat202 func_80055DB8 */
void func_8005BADC(ModelInst *inst) {
    u8 unused[0x1];
    s32 n;
    AnimPart *p;

    if (inst != NULL && inst->info != NULL) {
        n = inst->info->nparts;
        p = inst->parts;
        while (--n != -1) {
            if (p->obj < -0x7FF) {
                p->obj += 0x1000;
            }
            p++;
        }
    }
}

/* AC1 fdat202 func_80055E20 */
void func_8005BB3C(Obj80055E20 *arg0, u8 *arg1) {
    u32 idx;
    s16 v;
    Elem8005460C *e;

    if (arg0 != NULL) {
        idx = *arg1++;
        if (idx != 0xFF) {
            do {
                e = &arg0->unk20[idx];
                v = e->unk12;
                if (v >= 0) {
                    e->unk12 = v - 0x1000;
                }
                idx = *arg1++;
            } while (idx != 0xFF);
        }
    }
}

/* AC1 fdat202 func_80055E84 */
void func_8005BB98(SVECTOR *v0, SVECTOR *v1) {
    gte_ldv0(v0);
    gte_rtv0tr();
    gte_stsv(v1);
}

/* AC1 fdat202 func_80055EB8 */
void func_8005BBCC(Obj800563DC *o, SVECTOR *out, s32 a, s32 b, s32 c) {
    func_8005BB98((SVECTOR *)(o->vtx + (a >> 1)), &o->quad[0]);
    func_8005BB98((SVECTOR *)(o->vtx + (b >> 1)), &o->quad[1]);
    func_8005BB98((SVECTOR *)(o->vtx + (c >> 1)), &o->quad[2]);
    out->vx = ((o->quad[0].vx + o->quad[1].vx + o->quad[2].vx) * 0x5555) >> 16;
    out->vy = ((o->quad[0].vy + o->quad[1].vy + o->quad[2].vy) * 0x5555) >> 16;
    out->vz = ((o->quad[0].vz + o->quad[1].vz + o->quad[2].vz) * 0x5555) >> 16;
}

/* AC1 fdat202 func_80055FD8 */
void func_8005BCE8(Obj800563DC *o, SVECTOR *out, s32 a, s32 b, s32 c, s32 d) {
    func_8005BB98((SVECTOR *)(o->vtx + (a >> 1)), &o->quad[0]);
    func_8005BB98((SVECTOR *)(o->vtx + (b >> 1)), &o->quad[1]);
    func_8005BB98((SVECTOR *)(o->vtx + (c >> 1)), &o->quad[2]);
    func_8005BB98((SVECTOR *)(o->vtx + (d >> 1)), &o->quad[3]);
    out->vx = (o->quad[0].vx + o->quad[1].vx + o->quad[2].vx + o->quad[3].vx) >> 2;
    out->vy = (o->quad[0].vy + o->quad[1].vy + o->quad[2].vy + o->quad[3].vy) >> 2;
    out->vz = (o->quad[0].vz + o->quad[1].vz + o->quad[2].vz + o->quad[3].vz) >> 2;
}

/* AC1 fdat202 func_800560F4 */
void func_8005BE00(s32 i) {
    Obj800563DC *sp = (Obj800563DC *)0x1F800000;
    PartTime *e;
    TmdObj *t;
    u32 *p;
    u32 *q;
    s32 n;

    e = (PartTime *)sp->unk88;
    t = (TmdObj *)sp->unk54 + i;
    sp->vtx = (u8 *)t->vert;
    n = t->nprim;
    p = t->prim;
    while (--n != -1) {
    again:
        sp->hdr.word = *p;
        if (e->t == sp->unk84) {
            e->prim = p;
            q = p + 1;
            switch (sp->hdr.b.mode & 0xBC) {
            case 0x24: {
                PktFT3 *k = (PktFT3 *)q;

                func_8005BBCC(sp, &e->centre, k->v[0], k->v[1], k->v[2]);
                e->uv0 = k->uv0;
                e->uv1 = k->uv1;
                e->uv2 = k->uv2;
                e->tri = 1;
                break;
            }
            case 0x2C: {
                PktFT4 *k = (PktFT4 *)q;

                func_8005BCE8(sp, &e->centre, k->v[0], k->v[1], k->v[2], k->v[3]);
                e->uv0 = k->uv0;
                e->uv1 = k->uv1;
                e->uv2 = k->uv2;
                e->uv3 = k->uv3;
                e->tri = 0;
                break;
            }
            case 0x34: {
                PktGT3 *k = (PktGT3 *)q;

                func_8005BBCC(sp, &e->centre, k->nv[0].v, k->nv[1].v, k->nv[2].v);
                e->uv0 = k->uv0;
                e->uv1 = k->uv1;
                e->uv2 = k->uv2;
                e->tri = 1;
                break;
            }
            case 0x3C: {
                PktGT4 *k = (PktGT4 *)q;

                func_8005BCE8(sp, &e->centre, k->nv[0].v, k->nv[1].v, k->nv[2].v, k->nv[3].v);
                e->uv0 = k->uv0;
                e->uv1 = k->uv1;
                e->uv2 = k->uv2;
                e->uv3 = k->uv3;
                e->tri = 0;
                break;
            }
            default:
                e->t = -1;
                break;
            }
            e++;
            goto again;
        }
        p += sp->hdr.b.ilen + 1;
        sp->unk84++;
    }
    sp->unk88 = (s32)e;
}

/* AC1 fdat202 func_80056304 */
void func_8005C008(Obj800563DC *obj, s32 n) {
    s32 cnt = obj->unk80;
    PartTime *e = (PartTime *)obj->unk88;
    s32 err = cnt >> 1;
    s32 acc;

    if (cnt < n) {
        s32 step = n / cnt;

        acc = 0;
        while (--cnt != -1) {
            e->t = acc + func_80015138(step);
            acc += step;
            e++;
        }
    } else {
        acc = 0;
        while (--cnt != -1) {
            e->t = acc;
            err -= n;
            if (err <= 0) {
                acc++;
                err += obj->unk80;
            }
            e++;
        }
    }
    e->t = -1;
}

/* AC1 fdat202 func_800563DC */
void func_8005C0DC(Obj800563DC *obj, s32 n) {
    Elem800563DC *e;
    s32 sum = 0;
    s32 i;

    obj->unk54 += 0xC;
    e = (Elem800563DC *)obj->unk54;
    for (i = n - 1; i != 0; i--) {
        sum += e->unk14;
        e++;
    }
    func_8005C008(obj, sum);
    gte_SetRotMatrix(obj);
    gte_SetTransMatrix(obj);
    for (i = 0; i < n; i++) {
        func_8005BE00(i);
    }
}

/* AC1 fdat204 func_800554F8 */
s32 func_8005C1A8(ModelInst *inst, s32 slot, Sub8004DE88 *pos, Sub8004DE88 *rot, s32 arg4, s32 arg5) {
    Obj800563DC *sp = (Obj800563DC *)0x1F800000;
    AnimPart *p;
    s32 n;
    s32 o;
    s32 sum;

    sp->model = D_8019D4F0.files[slot];
    if (sp->model == NULL) {
        return 0;
    }
    sp->unk80 = arg4;
    sp->unk88 = arg5;
    sp->unk84 = 0;
    if (sp->model[5] != 0) {
        func_80013EF8(0x800 - rot->unk2, &sp->m);
        sp->m.m[0][0] >>= 2;
        sp->m.m[0][2] >>= 2;
        sp->m.m[1][1] >>= 2;
        sp->m.m[2][0] >>= 2;
        sp->m.m[2][2] >>= 2;
        sp->m.t[0] = pos->unk0;
        sp->m.t[1] = pos->unk2;
        sp->m.t[2] = pos->unk4;
        sp->unk54 = sp->model + ((s32 *)sp->model)[2];
        if (inst == NULL) {
            func_8005C0DC(sp, *(s32 *)sp->unk54);
            return 1;
        }
        sp->unk54 += 0xC;
        sum = 0;
        p = inst->parts;
        n = sp->model[5];
        while (--n != -1) {
            o = p->obj;
            if (o >= 0) {
            add:
                {
                    TmdObj *t = (TmdObj *)sp->unk54 + o;

                    sum += t->nprim;
                }
            } else if (o < -0x800) {
                o += 0x1000;
                goto add;
            }
            p++;
        }
        func_8005C008(sp, sum);
        p = inst->parts;
        n = sp->model[5];
        while (--n != -1) {
            o = p->obj;
            if (o >= 0) {
            draw:
                gte_SetRotMatrix(&sp->m);
                gte_SetTransMatrix(&sp->m);
                gte_ldlv0(p->world.t);
                gte_rtv0tr();
                gte_stlvnl(&sp->t);
                gte_ldclmv(&p->world.m[0][0]);
                gte_rtir();
                gte_stclmv(&sp->r.m[0][0]);
                gte_ldclmv(&p->world.m[0][1]);
                gte_rtir();
                gte_stclmv(&sp->r.m[0][1]);
                gte_ldclmv(&p->world.m[0][2]);
                gte_rtir();
                gte_stclmv(&sp->r.m[0][2]);
                gte_SetRotMatrix(&sp->r);
                gte_SetTransMatrix((MATRIX *)((u8 *)&sp->t - 0x14));
                func_8005BE00(o);
            } else if (o < -0x800) {
                o += 0x1000;
                goto draw;
            }
            p++;
        }
        return 1;
    }
    func_80013EF8(0x800 - rot->unk2, &sp->m);
    sp->m.m[0][0] >>= 2;
    sp->m.m[0][2] >>= 2;
    sp->m.m[1][1] >>= 2;
    sp->m.m[2][0] >>= 2;
    sp->m.m[2][2] >>= 2;
    sp->m.t[0] = pos->unk0;
    sp->m.t[1] = pos->unk2;
    sp->m.t[2] = pos->unk4;
    sp->unk54 = sp->model + ((s32 *)sp->model)[2];
    func_8005C0DC(sp, 1);
    return 1;
}

/* AC1 fdat202 func_80056958 */
void func_8005C5EC(void) {
    Tmpl80056958 *s = D_800ABF68;
    Slot80056958 *d = (Slot80056958 *)D_801A3B90;
    s32 i = 0x1F;

    do {
        d->r = s->r;
        d->m = s->m;
        d->d = s->d;
        d->e = s->e;
        s++;
        d++;
        i--;
    } while (i != -1);
}

/* AC1 fdat202 func_80056A54 */
void func_8005C6E8(void) {
    Elem80056A54 *p;
    s32 i;

    p = D_801A3B90;
    i = 0x1F;
    do {
        func_800139F8(&p->unk0, &p->unk14, 1);
        func_800139F8(&p->unk0, &p->unk28, 2);
        func_800139F8(&p->unk0, &p->unk3C, 3);
        i--;
        p++;
    } while (i != -1);
}

/* AC1 fdat202 func_80056AD0: unpacks 1024 14-byte records into D_801A4A58. */
void func_8005C760(u8 *src) {
    Elem8005CB58 *d = D_801A4A58;
    s32 i = 0x400;
    u8 *p = src;

    do {
        d->unk0 = *(SVECTOR *)p;
        p += 8;
        d->unk8 = *(u16 *)p;
        p += 2;
        d->unkA = *p++;
        d->unkB = *p++;
        d->unkC = *p;
        p += 2;
        d->unkD = 0;
        d++;
    } while (--i != 0);
}

/* AC1 fdat202 func_80056B54: adds a light at pos (radius r, or strength when r is 0) when the area is
   drawn this frame and a slot is free. MOA's is variadic: the strength is read past col as va_start
   would (the address of col in a register, then 4 off it; a named strength loads 0x18(sp)). */
void func_8005C7E0(s32 owner, Obj80085580 *pos, s32 r, s32 area, s32 flags, u8 *col, ...) {
    VolLight *l;
    char *ap;

    if (D_8019D4F0.nvlight >= 16) {
        return;
    }
    if (!(D_8019D4F0.unkFrame[area >> 5] & (1 << (area & 0x1F)))) {
        return;
    }
    ap = (char *)&col + 4;
    l = D_8019D4F0.vlnext;
    if (r == 0) {
        if ((l->radius = *(s32 *)ap) == 0) {
            return;
        }
    }
    l->owner = (void *)owner;
    *(SVECTOR *)&l->x = *(SVECTOR *)pos;
    l->unkA = r;
    l->flags = flags;
    l->col = *(CVECTOR *)col;
    D_8019D4F0.vlnext++;
    D_8019D4F0.nvlight++;
}

/* AC1 fdat202 func_80056C30 */
Elem80057134 *func_8005C8C0(void) {
    Elem80057134 *p = D_801A3AD0;
    s32 i = 8;

    do {
        if ((u8)p->unk0 == 0xFF) {
            return p;
        }
        p++;
    } while (--i);
    return NULL;
}

/* AC1 fdat202 func_80056C6C (reworked): takes a capture slot for the rectangle (x, y, w, h) and moves it
   (func_8002C81C) down by h (mode 2) or left by w. */
void func_8005C8F8(s32 x, s32 y, s32 w, s32 h, s32 arg4, s32 arg5, s32 mode) {
    CapSlot *s = (CapSlot *)func_8005C8C0();

    if (s != NULL) {
        s->mode = mode;
        s->unkC = 0;
        s->unk1 = arg4;
        s->unk3 = arg5;
        s->unk2 = 0;
        s->rect.x = x;
        s->rect.y = y;
        s->rect.w = w;
        s->rect.h = h;
        if (mode == 2) {
            func_8002C81C(&s->rect, x, y + h);
        } else {
            func_8002C81C(&s->rect, x - w, y);
        }
    }
}

/* AC1 fdat202 func_80056DD4 reworked: the VRAM capture slots each time their timer runs out (reloaded from
   unk1): the slot's rectangle is first read back (StoreImage) from beside it (below for mode 2, to the left
   otherwise) into a buffer from the heap; mode 1 scrolls it down by unk3 (wrapping), mode 2 sideways
   (wrapping both ways), mode 3 waves its rows sideways into a second buffer. */
void func_8005C9B4(void) {
    CapSlot *s;
    s32 i;
    VramRect r;
    u32 *img;
    s32 ph;
    s32 n;
    s32 rows;
    u8 *src;
    u8 *dst;
    u8 *p;
    u8 *q;
    s32 k;

    s = (CapSlot *)D_801A3AD0;
    for (i = 7; i != -1; s++, i--) {
        if (s->unk2 == 0) {
            s->buf = func_80016610((s->rect.w * s->rect.h) << 2);
            r = s->rect;
            if (s->mode == 2) {
                r.y += r.h;
            } else {
                r.x -= r.w;
            }
            func_8002C7BC(&r, s->buf);
            s->unk2 = s->unk1;
            switch (s->mode) {
            case 1:
                s->unkC += (s8)s->unk3;
                if (s->unkC >= s->rect.h) {
                    s->unkC -= s->rect.h;
                }
                r.x = s->rect.x;
                r.y = s->rect.y + s->unkC;
                r.w = s->rect.w;
                r.h = s->rect.h - s->unkC;
                func_8002C75C(&r, s->buf);
                if (s->unkC != 0) {
                    img = s->buf + ((r.w * r.h) >> 1);
                    r.y = s->rect.y;
                    r.h = s->unkC;
                    func_8002C75C(&r, img);
                }
                break;
            case 2:
                r.x = s->rect.x + s->unkC;
                r.y = s->rect.y;
                r.w = s->rect.w - s->unkC;
                r.h = s->rect.h;
                func_8002C75C(&r, s->buf);
                if (s->unkC != 0) {
                    img = s->buf + (r.w >> 1);
                    r.x = s->rect.x;
                    r.w = s->unkC;
                    func_8002C75C(&r, img);
                }
                s->unkC += (s8)s->unk3;
                while (s->unkC > s->rect.w) {
                    s->unkC -= s->rect.w;
                }
                while (s->unkC < 0) {
                    s->unkC += s->rect.w;
                }
                break;
            case 3:
                s->buf2 = func_80016610((s->rect.w * s->rect.h) << 2);
                s->unkC += (s8)s->unk3;
                ph = s->unkC;
                r.y = s->rect.y;
                r.x = s->rect.x;
                r.w = s->rect.w;
                r.h = 1;
                n = r.w * 2;
                src = (u8 *)s->buf;
                dst = (u8 *)s->buf2;
                rows = s->rect.h;
                do {
                    p = src + (func_80028B64(ph) >> 10) + 4;
                    q = dst;
                    k = n;
                    do {
                        *q++ = *p++;
                    } while (--k != 0);
                    ph += 0x20;
                    src += s->rect.w * 2;
                    dst += s->rect.w * 2;
                    r.y++;
                } while (--rows != 0);
                func_8002C75C(&s->rect, s->buf2);
                func_80016658(s->buf2);
                break;
            }
            func_80016658(s->buf);
        } else {
            s->unk2--;
        }
    }
}

/* AC1 fdat202 func_80057134 */
void func_8005CE04(void) {
    s32 i;
    Elem80057134 *p;
    s32 ff;

    i = 8;
    p = D_801A3AD0;
    ff = 0xFF;
    do {
        p->unk0 = ff;
        i--;
        p++;
    } while (i != 0);
}

/* The draw buffers' flip (AC1 FDAT_202's per-frame swap): the render global's first word picks the buffer
   (they start at +4, 0x80 each: the OT pointer, the DRAWENV, the DISPENV, then the packet area); clears
   its OT and packet pointer, unk654C and unk6550, then func_80053FE4. */
void func_8005CE2C(void) {
    u8 *b;

    *(s32 *)D_8019D4F0.buf = *(s32 *)D_8019D4F0.buf == 0;
    b = (u8 *)D_8019D4F0.buf + 4 + (*(s32 *)D_8019D4F0.buf << 7);
    D_8019D4F0.cur = (MDrawBuf *)b;
    D_8019D4F0.draw = (DrawBuf *)(b + 0x74);
    D_8019D4F0.ot = *(u32 **)b;
    func_8002C99C(D_8019D4F0.ot, 0x2000);
    D_8019D4F0.draw->unk8 = D_8019D4F0.draw->unk0;
    D_8019D4F0.unk6550 = 0;
    D_8019D4F0.unk654C = 0;
    func_80053FE4();
}

/* AC1 fdat202 func_800571F0 */
void func_8005CEA4(void) {
    func_8002C4B0(0);
    func_80053808();
    while (func_80016724(D_8019D4F0.rcnt) < 0x2CB) {
    }
    func_8002CCE0((u8 *)D_8019D4F0.cur + 0x60);
    func_8002CB14((u8 *)D_8019D4F0.cur + 4);
    func_8002CAA4(D_8019D4F0.ot + 0x1FFF);
    D_8019D4F0.rcnt = func_8002B600(0xF2000001);
    func_8005CF44();
    func_8001589C(D_80045178, 0, 8);
}

/* AC1 fdat202 func_80057288 */
void func_8005CF44(void) {
    D_8019D4F0.vlnext = D_8019D4F0.vlight;
    D_8019D4F0.nvlight = 0;
}

/* AC1 fdat202 func_800572A8 (x4 with fdat207/209/211): the draw buffers' packet areas (0x21000 each, 0x23000
   apart) and ordering tables, dithering and background clearing on, then the model heap (func_800164CC). */
void func_8005CF68(void) {
    MRender *r = &D_8019D4F0;
    u8 *p;
    u8 *e;
    s32 size = 0x21000;
    s32 step = 0x23000;

    p = D_801474E8;
    e = p + size;
    r->pktBase = p;
    r->buf[0].pkt = p;
    r->buf[0].pktEnd = e;
    r->buf[1].pkt = p + step;
    r->buf[1].pktEnd = p + step + size;
    r->buf[0].unk4 = D_8018D4E8;
    r->buf[1].unk4 = D_801954E8;
    r->buf[1].unk1E = 1;
    r->buf[0].unk1E = 1;
    r->buf[1].unk20 = 1;
    r->buf[0].unk20 = 1;
    func_800164CC(D_8009BF48, 0x10000);
}

/* The render global's set-up: the geometry screen, both buffers' draw and display areas (buffer 0 draws the top
   half while the bottom one is shown) with black backgrounds, the buffers' packets (func_8005CF68), the lights,
   the TMDs and the volume lights cleared, the palette copy. */
void func_8005CFFC(void) {
    func_80029D24(0xA0, 0x78);
    func_80029D44(0x140);
    func_80011F94((BDrawEnv *)((u8 *)&D_8019D4F0 + 0x8), 0, 0, 0x140, 0xF0);
    func_80011FF0((BDispEnv *)((u8 *)&D_8019D4F0 + 0x64), 0, 0xF0, 0x140, 0xF0);
    func_80011F94((BDrawEnv *)((u8 *)&D_8019D4F0 + 0x88), 0, 0xF0, 0x140, 0xF0);
    func_80011FF0((BDispEnv *)((u8 *)&D_8019D4F0 + 0xE4), 0, 0, 0x140, 0xF0);
    ((BDrawEnv *)((u8 *)&D_8019D4F0 + 0x8))->r0 = 0;
    ((BDrawEnv *)((u8 *)&D_8019D4F0 + 0x8))->g0 = 0;
    ((BDrawEnv *)((u8 *)&D_8019D4F0 + 0x8))->b0 = 0;
    ((BDrawEnv *)((u8 *)&D_8019D4F0 + 0x88))->r0 = 0;
    ((BDrawEnv *)((u8 *)&D_8019D4F0 + 0x88))->g0 = 0;
    ((BDrawEnv *)((u8 *)&D_8019D4F0 + 0x88))->b0 = 0;
    func_8005CF68();
    func_80029D44(0x140);
    func_80029D04(0, 0, 0);
    *(s32 *)&D_8019D4F0 = -1;
    func_8005B570();
    func_8005CE04();
    D_8019D4F0.room = NULL;
    ((u8 *)&D_8019D4F0.visible[16])[3] = 0;
    ((u8 *)&D_8019D4F0.visible[16])[2] = 0;
    ((u8 *)&D_8019D4F0.visible[16])[1] = 0;
    ((u8 *)&D_8019D4F0.visible[16])[0] = 0;
    D_8019D4F0.frame = 0;
    D_8019D4F0.rcnt = 0;
    ((u8 *)&D_8019D4F0.visible[17])[0] = 0;
    func_8001583C(D_8009AF48, D_800913B8, 0x400);
    func_8005CF44();
    D_8019D4F0.unk6544 = 1;
}

INCLUDE_RODATA("asm/USA/fdat208/nonmatchings/fdat208", D_80050E40);

/* Relocates a TMD: its objects' offsets become pointers, and each primitive's vertex and normal
   indices become byte offsets (x16 and x8), found by its mode. */
void func_8005D13C(u8 *tmd) {
    TmdObj *o;
    s32 n;
    u32 *p;
    s32 cnt;
    u16 *h;
    u32 w;
    s32 t0;
    s32 t1;
    s32 t2;
    s32 t3;

    n = *(s32 *)(tmd + 8);
    o = (TmdObj *)(tmd + 0xC);
    while (--n != -1) {
        if (o->unkE & 0x8000) {
            o->pad16 = 0xFFFF;
        } else {
            t0 = *(s32 *)&o->vert + 0xC;
            *(s32 *)&o->vert = t0 + (s32)tmd;
            t1 = *(s32 *)&o->normal + 0xC;
            *(s32 *)&o->normal = t1 + (s32)tmd;
            t2 = *(s32 *)&o->prim + 0xC;
            *(s32 *)&o->prim = t2 + (s32)tmd;
            t3 = o->scale + 0xC;
            o->scale = t3 + (s32)tmd;
            if (!(o->unkE & 0x4000)) {
                cnt = o->nprim + (o->unkE & 0x1FF);
                p = o->prim;
                while (--cnt != -1) {
                    h = (u16 *)(p + 1);
                    w = *p;
                    p = (u32 *)((u8 *)h + ((u8 *)p)[1] * 4);
                    switch ((s32)(w >> 24) & 0xBC) {
                    case 0x20:
                        h[3] <<= 4;
                        h[4] <<= 4;
                        h[5] <<= 4;
                        h[2] <<= 3;
                        break;
                    case 0x30:
                        h[3] <<= 4;
                        h[5] <<= 4;
                        h[7] <<= 4;
                        h[2] <<= 3;
                        h[4] <<= 3;
                        h[6] <<= 3;
                        break;
                    case 0x24:
                        h[7] <<= 4;
                        h[8] <<= 4;
                        h[9] <<= 4;
                        h[6] <<= 3;
                        break;
                    case 0x34:
                        h[7] <<= 4;
                        h[9] <<= 4;
                        h[11] <<= 4;
                        h[6] <<= 3;
                        h[8] <<= 3;
                        h[10] <<= 3;
                        break;
                    case 0x28:
                        h[3] <<= 4;
                        h[4] <<= 4;
                        h[5] <<= 4;
                        h[6] <<= 4;
                        h[2] <<= 3;
                        break;
                    case 0x38:
                        h[3] <<= 4;
                        h[5] <<= 4;
                        h[7] <<= 4;
                        h[9] <<= 4;
                        h[2] <<= 3;
                        h[4] <<= 3;
                        h[6] <<= 3;
                        h[8] <<= 3;
                        break;
                    case 0x2C:
                        h[9] <<= 4;
                        h[10] <<= 4;
                        h[11] <<= 4;
                        h[12] <<= 4;
                        h[8] <<= 3;
                        break;
                    case 0x3C:
                        h[9] <<= 4;
                        h[11] <<= 4;
                        h[13] <<= 4;
                        h[15] <<= 4;
                        h[8] <<= 3;
                        h[10] <<= 3;
                        h[12] <<= 3;
                        h[14] <<= 3;
                        break;
                    case 0xA0:
                        h[2] <<= 4;
                        h[3] <<= 4;
                        h[4] <<= 4;
                        break;
                    case 0xB0:
                        h[6] <<= 4;
                        h[7] <<= 4;
                        h[8] <<= 4;
                        break;
                    case 0xA4:
                        h[8] <<= 4;
                        h[9] <<= 4;
                        h[10] <<= 4;
                        break;
                    case 0xB4:
                        h[12] <<= 4;
                        h[13] <<= 4;
                        h[14] <<= 4;
                        break;
                    case 0xA8:
                        h[2] <<= 4;
                        h[3] <<= 4;
                        h[4] <<= 4;
                        h[5] <<= 4;
                        break;
                    case 0xB8:
                        h[8] <<= 4;
                        h[9] <<= 4;
                        h[10] <<= 4;
                        h[11] <<= 4;
                        break;
                    case 0xAC:
                        h[10] <<= 4;
                        h[11] <<= 4;
                        h[12] <<= 4;
                        h[13] <<= 4;
                        break;
                    case 0xBC:
                        h[16] <<= 4;
                        h[17] <<= 4;
                        h[18] <<= 4;
                        h[19] <<= 4;
                        break;
                    }
                }
            }
        }
        o++;
    }
}

JTBL_PAD();

void func_8005D5F4(u16 i, u8 *tmd) {
    D_8019D4F0.tmds[i] = tmd;
    D_8019D4F0.tmd = tmd;
    func_8005D13C(tmd);
}

void func_8005D630(u16 i) {
    D_8019D4F0.tmd = D_8019D4F0.tmds[i];
}

/* AC1 fdat204 func_80056BB0 */
void func_8005D650(TmdObj *obj, s32 otOfs) {
    u32 *pkt;
    ProjVtx *v0;
    ProjVtx *v1;
    ProjVtx *v2;
    ProjVtx *v3;
    s32 otz;
    u8 *prim;
    u8 *vbase;
    RenderScratchC *sp = (RenderScratchC *)0x1F800000;

    sp->col.r = sp->col.g = sp->col.b = 10;
    sp->near = 0;
    sp->obj = obj;
    sp->shift3 = D_8019D4EC + 15;
    sp->shift4 = D_8019D4EC + 3;
    sp->ot = D_8019D4F0.ot + otOfs;
    vbase = (u8 *)D_8019D4F0.vtx;
    func_8005DB90(obj->nvert);
    pkt = sp->obj->prim;
    sp->nprim = sp->obj->nprim;
    sp->prim = (u8 *)D_8019D4F0.draw->unk8;
    sp->primEnd = D_8019D4F0.draw->unk4;
    if ((u32)sp->primEnd < (u32)(sp->prim + sp->nprim * 4 + sp->nprim * 16 + sp->nprim * 32)) {
        return;
    }
    while (sp->nprim-- != 0) {
        sp->hdr.word = *pkt++;
        if ((sp->hdr.b.mode & 0xFC) == 0x28) {
            PktF4N *k = (PktF4N *)pkt;

            prim = sp->prim;
            sp->prim += sizeof(POLY_F4);
            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            v3 = (ProjVtx *)(vbase + k->v[3]);
            *(u32 *)&((POLY_F4 *)prim)->x0 = v0->sxy;
            *(u32 *)&((POLY_F4 *)prim)->x1 = v1->sxy;
            *(u32 *)&((POLY_F4 *)prim)->x2 = v2->sxy;
            *(u32 *)&((POLY_F4 *)prim)->x3 = v3->sxy;
            *(u32 *)&((POLY_F4 *)prim)->r0 = *(u32 *)&sp->col;
            ((POLY_F4 *)prim)->code = sp->hdr.b.mode;
            setlen(prim, 5);
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (otz >= 0) {
                addPrim(sp->ot + otz, prim);
            }
        }
        pkt += sp->hdr.b.ilen;
    }
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* AC1 fdat204 func_80056DF4 */
void func_8005D874(ModelInst *model, ModelInfo *info, s32 arg2) {
    ModelScratch *sp = (ModelScratch *)0x1F800000;
    AnimPart *p;
    TmdObj *obj;
    s32 n;
    s32 base;
    s32 idx;
    s32 *hdr;

    p = model->parts;
    n = info->nparts;
    hdr = (s32 *)D_8019D4F0.tmd;
    {
        u32 *s;
        u32 *d;
        s32 i;
        s = (u32 *)&D_800ABF48;
        d = (u32 *)&sp->S;
        for (i = 5; i != 0; i--) {
            *d++ = *s++;
        }
    }
    n--;
    sp->F.m[1][0] = sp->F.m[1][1] = sp->F.m[1][2] = 0;
    sp->v.vy = 0;
    sp->S.t[0] = D_800ABF48.t[0];
    sp->S.t[1] = D_800ABF48.t[1];
    sp->S.t[2] = D_800ABF48.t[2];
    base = hdr[0];
    for (; n != -1; n--, p++) {
        if (p->obj >= 0) {
            idx = p->obj + base;
            obj = (TmdObj *)(D_8019D4F0.tmd + (idx * 32 + 0xC) - idx * 4);
            if (obj->nprim != 0) {
                gte_SetRotMatrix(&sp->S);
                gte_SetTransMatrix(&sp->S);
                sp->v.vx = p->world.t[0];
                sp->v.vz = p->world.t[2];
                gte_ldlv0(&sp->v);
                gte_rtv0tr();
                gte_stlvnl(&sp->t);
                sp->F.m[0][0] = p->world.m[0][0];
                sp->F.m[0][1] = p->world.m[0][1];
                sp->F.m[0][2] = p->world.m[0][2];
                sp->F.m[2][0] = p->world.m[2][0];
                sp->F.m[2][1] = p->world.m[2][1];
                sp->F.m[2][2] = p->world.m[2][2];
                gte_ldclmv(&sp->F.m[0][0]);
                gte_rtir();
                gte_stclmv(&sp->R.m[0][0]);
                gte_ldclmv(&sp->F.m[0][1]);
                gte_rtir();
                gte_stclmv(&sp->R.m[0][1]);
                gte_ldclmv(&sp->F.m[0][2]);
                gte_rtir();
                gte_stclmv(&sp->R.m[0][2]);
                gte_SetRotMatrix(&sp->R);
                gte_SetTransMatrix((MATRIX *)((u8 *)&sp->t - 0x14));
                D_8019D4F0.vtxSrc = obj->vert;
                func_8005D650(obj, arg2);
            }
        }
    }
}

/* AC1 fdat202 func_80057F74 */
void func_8005DB90(s32 n) {
    ProjVtx *p = D_8019D4F0.vtx;
    SVECTOR *v = D_8019D4F0.vtxSrc;

    if (D_8019D4F0.depthCue != 0) {
        do {
            gte_ldv0(v);
            gte_rtps();
            v++;
            gte_stsxy(&p->sxy);
            gte_stdp(&p->p);
            gte_stszotz(&p->sz);
            p++;
        } while (--n);
    } else {
        do {
            gte_ldv0(v);
            gte_rtps();
            v++;
            p->p = 0;
            gte_stsxy(&p->sxy);
            gte_stszotz(&p->sz);
            p++;
        } while (--n);
    }
}

/* AC1 fdat202 func_80058028 */
void func_8005DC40(long *opz, long sxy0, long sxy1, long sxy2) {
    gte_ldsxy3(sxy0, sxy1, sxy2);
    gte_nclip();
    gte_stopz(opz);
}

/* AC1 fdat204 func_800571F0 */
void func_8005DC64(u16 idx, s32 otOfs, s32 extra) {
    u32 *pkt;
    ProjVtx *v0;
    ProjVtx *v1;
    ProjVtx *v2;
    ProjVtx *v3;
    s32 otz;
    u8 *prim;
    u8 *vbase;
    RenderScratchC *sp = (RenderScratchC *)0x1F800000;

    sp->col.r = sp->col.g = sp->col.b = 0x40;
    gte_ldrgb(&sp->col);
    sp->near = 0;
    sp->shift3 = D_8019D4EC + 15;
    sp->shift4 = D_8019D4EC + 3;
    sp->ot = D_8019D4F0.ot + otOfs;
    vbase = (u8 *)D_8019D4F0.vtx;
    sp->obj = (TmdObj *)(D_8019D4F0.tmd + (idx * 32 + 0xC) - idx * 4);
    if (sp->obj->nvert == 0) {
        return;
    }
    if (extra != 0) {
        func_8005DB90(sp->obj->nvert + sp->obj->nextra);
        sp->nprim = sp->obj->nprim + (sp->obj->unkE & 0x1FF);
    } else {
        func_8005DB90(sp->obj->nvert);
        sp->nprim = sp->obj->nprim;
    }
    sp->normal = sp->obj->normal;
    pkt = sp->obj->prim;
    sp->prim = (u8 *)D_8019D4F0.draw->unk8;
    sp->primEnd = D_8019D4F0.draw->unk4;
    if ((u32)sp->primEnd < (u32)(sp->prim + sp->nprim * 4 + sp->nprim * 16 + sp->nprim * 32)) {
        return;
    }
    while (sp->nprim-- != 0) {
        sp->hdr.word = *pkt++;
        switch (sp->hdr.b.mode & 0xFC) {
        case 0x24: {
            PktFT3 *k = (PktFT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            func_8005DC40(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv0(sp->normal + k->n);
            gte_lddp(v0->p);
            gte_ncds();
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&FT3P->x0 = v0->sxy;
            *(u32 *)&FT3P->x1 = v1->sxy;
            *(u32 *)&FT3P->x2 = v2->sxy;
            *(u32 *)&FT3P->u0 = k->uv0;
            *(u32 *)&FT3P->u1 = k->uv1;
            *(u16 *)&FT3P->u2 = k->uv2;
            setlen(prim, 7);
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&FT3P->r0);
            FT3P->code = sp->hdr.b.mode & 0xFE;
            break;
        }
        case 0x2C: {
            PktFT4 *k = (PktFT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            func_8005DC40(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv0(sp->normal + k->n);
            gte_lddp(v0->p);
            gte_ncds();
            prim = sp->prim;
            v3 = (ProjVtx *)(vbase + k->v[3]);
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->u0 = k->uv0;
            *(u32 *)&FT4P->u1 = k->uv1;
            *(u16 *)&FT4P->u2 = k->uv2;
            *(u16 *)&FT4P->u3 = k->uv3;
            setlen(prim, 9);
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&FT4P->r0);
            FT4P->code = sp->hdr.b.mode & 0xFE;
            break;
        }
        case 0x34: {
            PktGT3 *k = (PktGT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->nv[0].v);
            v1 = (ProjVtx *)(vbase + k->nv[1].v);
            v2 = (ProjVtx *)(vbase + k->nv[2].v);
            func_8005DC40(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv3(sp->normal + k->nv[0].n, sp->normal + k->nv[1].n, sp->normal + k->nv[2].n);
            gte_lddp(v0->p);
            gte_ncdt();
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            *(u32 *)&GT3P->u0 = k->uv0;
            *(u32 *)&GT3P->u1 = k->uv1;
            *(u16 *)&GT3P->u2 = k->uv2;
            setlen(prim, 9);
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb3(&GT3P->r0, &GT3P->r1, &GT3P->r2);
            GT3P->code = sp->hdr.b.mode & 0xFE;
            break;
        }
        case 0x3C: {
            PktGT4 *k = (PktGT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->nv[0].v);
            v1 = (ProjVtx *)(vbase + k->nv[1].v);
            v2 = (ProjVtx *)(vbase + k->nv[2].v);
            func_8005DC40(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv3(sp->normal + k->nv[0].n, sp->normal + k->nv[1].n, sp->normal + k->nv[2].n);
            gte_lddp(v0->p);
            gte_ncdt();
            prim = sp->prim;
            v3 = (ProjVtx *)(vbase + k->nv[3].v);
            sp->prim += sizeof(POLY_GT4);
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            gte_strgb3(&GT4P->r0, &GT4P->r1, &GT4P->r2);
            gte_ldv0(sp->normal + k->nv[3].n);
            /* retail lights the fourth corner with corner 0's depth-cue value */
            gte_lddp(v0->p);
            gte_ncds();
            *(u32 *)&GT4P->u0 = k->uv0;
            *(u32 *)&GT4P->u1 = k->uv1;
            *(u16 *)&GT4P->u2 = k->uv2;
            *(u16 *)&GT4P->u3 = k->uv3;
            setlen(prim, 12);
            GT4P->code = sp->hdr.b.mode & 0xFE;
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT4P->r3);
            break;
        }
        case 0xA4: {
            PktF3U *k = (PktF3U *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&FT3P->x0 = v0->sxy;
            *(u32 *)&FT3P->x1 = v1->sxy;
            *(u32 *)&FT3P->x2 = v2->sxy;
            *(u32 *)&FT3P->r0 = k->rgb;
            *(u32 *)&FT3P->u0 = k->uv0;
            *(u32 *)&FT3P->u1 = k->uv1;
            *(u16 *)&FT3P->u2 = k->uv2;
            setlen(prim, 7);
            FT3P->code = sp->hdr.b.mode & 0x7F;
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            break;
        }
        case 0xAC: {
            PktF4U *k = (PktF4U *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            v3 = (ProjVtx *)(vbase + k->v[3]);
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->r0 = k->rgb;
            *(u32 *)&FT4P->u0 = k->uv0;
            *(u32 *)&FT4P->u1 = k->uv1;
            *(u16 *)&FT4P->u2 = k->uv2;
            *(u16 *)&FT4P->u3 = k->uv3;
            setlen(prim, 9);
            FT4P->code = sp->hdr.b.mode & 0x7F;
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            break;
        }
        }
        pkt += sp->hdr.b.ilen;
    }
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* AC1 fdat204 func_80057CA8 */
void func_8005E6EC(ModelInst *model, ModelInfo *info, s32 otOfs, u16 mask, s32 extra, s32 base) {
    ModelScratch *sp = (ModelScratch *)0x1F800000;
    AnimPart *p;
    s32 n;
    s32 idx;

    p = model->parts;
    n = info->nparts;
    {
        u32 *s;
        u32 *d;
        s32 i;
        s = (u32 *)&D_800ABF48;
        d = (u32 *)&sp->S;
        for (i = 5; i != 0; i--) {
            *d++ = *s++;
        }
    }
    sp->S.t[0] = D_800ABF48.t[0];
    sp->S.t[1] = D_800ABF48.t[1];
    sp->S.t[2] = D_800ABF48.t[2];
    for (n--; n != -1; p++, n--) {
        if (p->obj >= 0) {
            gte_SetRotMatrix(&sp->S);
            gte_SetTransMatrix(&sp->S);
            gte_ldlv0(p->world.t);
            gte_rtv0tr();
            gte_stlvnl(&sp->t);
            gte_ldclmv(&p->world.m[0][0]);
            gte_rtir();
            gte_stclmv(&sp->R.m[0][0]);
            gte_ldclmv(&p->world.m[0][1]);
            gte_rtir();
            gte_stclmv(&sp->R.m[0][1]);
            gte_ldclmv(&p->world.m[0][2]);
            gte_rtir();
            gte_stclmv(&sp->R.m[0][2]);
            gte_SetRotMatrix(&sp->R);
            gte_SetTransMatrix((MATRIX *)((u8 *)&sp->t - 0x14));
            idx = p->obj + base;
            D_8019D4F0.vtxSrc = ((TmdObj *)(D_8019D4F0.tmd + (idx * 32 + 0xC) - idx * 4))->vert;
            if (mask == 0) {
                func_8005DC64(idx, otOfs, (1 << p->obj) & extra);
            } else {
                func_8005ED90(idx, otOfs, mask, (1 << p->obj) & extra);
            }
        }
    }
}

/* AC1 fdat202 func_80058E04
 * Projects a mesh's vertices with depth cue and gives each a colour by its flag bits (v->pad & mask):
 * one nibble selects a ramp entry added to grey 0x40; mask 0xFFFF sums all four nibbles' ramps,
 * clamped to 255. Unflagged vertices take o->col. The extra vertices are projected without colour.
 */
void func_8005E9E4(ColorObj *o, u16 mask, s32 extra) {
    ProjVtx *p = D_8019D4F0.vtx;
    SVECTOR *v = D_8019D4F0.vtxSrc;
    s32 n = o->mesh->nvert;
    CVECTOR *ramp;
    CVECTOR *e;
    s32 shift;
    s32 f;
    s32 k;
    s8 nib;
    s32 r;
    s32 g;
    s32 b;
    u32 c;

    if (mask == 0xF) {
        ramp = D_8009AE48;
        shift = 0;
    single:
        do {
            gte_ldv0(v);
            gte_rtps();
            f = v->pad & mask;
            if (f != 0) {
                e = &ramp[f >> shift];
                c = *(u32 *)e + 0x404040;
            } else {
                c = *(u32 *)&o->col;
            }
            *(u32 *)&p->col = c;
            v++;
            gte_stsxy(&p->sxy);
            gte_stdp(&p->p);
            gte_stszotz(&p->sz);
            p++;
        } while (--n);
    } else if (mask == 0xF0) {
        ramp = D_8009AE88;
        shift = 4;
        goto single;
    } else if (mask == 0xF00) {
        ramp = D_8009AEC8;
        shift = 8;
        goto single;
    } else if (mask == 0xF000) {
        ramp = D_8009AF08;
        shift = 12;
        goto single;
    } else {
        do {
            gte_ldv0(v);
            gte_rtps();
            f = v->pad & mask;
            if (f != 0) {
                k = 4;
                b = 0x40;
                g = 0x40;
                r = 0x40;
                ramp = D_8009AE48;
                for (; k != 0; k--) {
                    nib = f & 0xF;
                    f >>= 4;
                    if (nib != 0) {
                        e = &ramp[nib];
                        r += e->r;
                        g += e->g;
                        b += e->b;
                    }
                    ramp += 0x10;
                }
                if (r >= 0x100) {
                    p->col.r = 0xFF;
                } else {
                    p->col.r = r;
                }
                if (g >= 0x100) {
                    p->col.g = 0xFF;
                } else {
                    p->col.g = g;
                }
                if (b >= 0x100) {
                    p->col.b = 0xFF;
                } else {
                    p->col.b = b;
                }
            } else {
                p->col = o->col;
            }
            v++;
            gte_stsxy(&p->sxy);
            gte_stdp(&p->p);
            gte_stszotz(&p->sz);
            p++;
        } while (--n);
    }
    if (D_8019D4F0.depthCue == 0) {
        p = D_8019D4F0.vtx;
        n = o->mesh->nvert;
        do {
            p->p = 0;
            p++;
        } while (--n);
    }
    if (extra != 0) {
        n = o->mesh->nextra;
        while (--n != -1) {
            gte_ldv0(v);
            gte_rtps();
            v++;
            gte_stsxy(&p->sxy);
            gte_stszotz(&p->sz);
            p++;
        }
    }
}

/* AC1 fdat202 func_80058028 */
void func_8005ECBC(long *opz, long sxy0, long sxy1, long sxy2) {
    gte_ldsxy3(sxy0, sxy1, sxy2);
    gte_nclip();
    gte_stopz(opz);
}

/* AC1 fdat202 func_800590E8 */
void func_8005ECE0(SVECTOR *v, CVECTOR *rgb, long p) {
    gte_ldsv(v);
    gte_ldrgb(rgb);
    gte_lddp(p);
    gte_dpcl();
}

/* AC1 fdat202 func_8005911C */
void func_8005ED14(SVECTOR *v0, CVECTOR *rgb, long p) {
    gte_ldv0(v0);
    gte_ldrgb(rgb);
    gte_lddp(p);
    gte_ncds();
}

/* AC1 fdat202 func_80059140 */
void func_8005ED38(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *rgb, long p) {
    gte_ldv3(v0, v1, v2);
    gte_ldrgb(rgb);
    gte_lddp(p);
    gte_ncdt();
}

/* AC1 fdat202 func_80059178 */
void func_8005ED70(SVECTOR *v) {
    gte_stsv(v);
}

/* AC1 fdat202 func_80059198 */
void func_8005ED90(u16 idx, s32 otOfs, u16 mask, s32 extra) {
    u32 *pkt;
    ProjVtx *v0;
    ProjVtx *v1;
    ProjVtx *v2;
    ProjVtx *v3;
    s32 otz;
    u8 *prim;
    u8 *vbase;
    RenderScratchC *sp = (RenderScratchC *)0x1F800000;

    sp->col.r = sp->col.g = sp->col.b = 0x40;
    sp->near = 0;
    sp->shift3 = D_8019D4EC + 15;
    sp->shift4 = D_8019D4EC + 3;
    sp->ot = D_8019D4F0.ot + otOfs;
    vbase = (u8 *)D_8019D4F0.vtx;
    sp->obj = (TmdObj *)(D_8019D4F0.tmd + (idx * 32 + 0xC) - idx * 4);
    if (sp->obj->nvert == 0) {
        return;
    }
    func_8005E9E4((ColorObj *)sp, mask, extra);
    sp->normal = sp->obj->normal;
    pkt = sp->obj->prim;
    if (extra != 0) {
        sp->nprim = sp->obj->nprim + (sp->obj->unkE & 0x1FF);
    } else {
        sp->nprim = sp->obj->nprim;
    }
    sp->prim = (u8 *)D_8019D4F0.draw->unk8;
    sp->primEnd = D_8019D4F0.draw->unk4;
    if ((u32)sp->primEnd < (u32)(sp->prim + sp->nprim * 4 + sp->nprim * 16 + sp->nprim * 32)) {
        return;
    }
    while (sp->nprim-- != 0) {
        sp->hdr.word = *pkt++;
        switch (sp->hdr.b.mode & 0xFD) {
        case 0x25: {
            PktFT3 *k = (PktFT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            func_8005ECBC(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv0(sp->normal + k->n);
            gte_ncs();
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            func_8005ED70(&sp->lit);
            func_8005ECE0(&sp->lit, &v0->col, v0->p);
            gte_strgb(&GT3P->r0);
            func_8005ECE0(&sp->lit, &v1->col, v1->p);
            *(u32 *)&GT3P->u0 = k->uv0;
            *(u32 *)&GT3P->u1 = k->uv1;
            *(u16 *)&GT3P->u2 = k->uv2;
            gte_strgb(&GT3P->r1);
            func_8005ECE0(&sp->lit, &v2->col, v2->p);
            setlen(prim, 9);
            GT3P->code = (sp->hdr.b.mode & 2) | 0x34;
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT3P->r2);
            break;
        }
        case 0x2D: {
            PktFT4 *k = (PktFT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            func_8005ECBC(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv0(sp->normal + k->n);
            gte_ncs();
            prim = sp->prim;
            v3 = (ProjVtx *)(vbase + k->v[3]);
            sp->prim += sizeof(POLY_GT4);
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            func_8005ED70(&sp->lit);
            func_8005ECE0(&sp->lit, &v0->col, v0->p);
            gte_strgb(&GT4P->r0);
            func_8005ECE0(&sp->lit, &v1->col, v1->p);
            gte_strgb(&GT4P->r1);
            func_8005ECE0(&sp->lit, &v2->col, v2->p);
            *(u32 *)&GT4P->u0 = k->uv0;
            *(u32 *)&GT4P->u1 = k->uv1;
            *(u16 *)&GT4P->u2 = k->uv2;
            *(u16 *)&GT4P->u3 = k->uv3;
            gte_strgb(&GT4P->r2);
            func_8005ECE0(&sp->lit, &v3->col, v3->p);
            setlen(prim, 12);
            GT4P->code = (sp->hdr.b.mode & 2) | 0x3C;
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT4P->r3);
            break;
        }
        case 0x35: {
            PktGT3 *k = (PktGT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->nv[0].v);
            v1 = (ProjVtx *)(vbase + k->nv[1].v);
            v2 = (ProjVtx *)(vbase + k->nv[2].v);
            func_8005ECBC(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_8005ED14((SVECTOR *)(sp->normal + k->nv[0].n), &v0->col, v0->p);
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            gte_strgb(&GT3P->r0);
            func_8005ED14((SVECTOR *)(sp->normal + k->nv[1].n), &v1->col, v1->p);
            gte_strgb(&GT3P->r1);
            func_8005ED14((SVECTOR *)(sp->normal + k->nv[2].n), &v2->col, v2->p);
            *(u32 *)&GT3P->u0 = k->uv0;
            *(u32 *)&GT3P->u1 = k->uv1;
            *(u16 *)&GT3P->u2 = k->uv2;
            setlen(prim, 9);
            GT3P->code = sp->hdr.b.mode & 0xFE;
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT3P->r2);
            break;
        }
        case 0x3D: {
            PktGT4 *k = (PktGT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->nv[0].v);
            v1 = (ProjVtx *)(vbase + k->nv[1].v);
            v2 = (ProjVtx *)(vbase + k->nv[2].v);
            func_8005ECBC(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_8005ED14((SVECTOR *)(sp->normal + k->nv[0].n), &v0->col, v0->p);
            v3 = (ProjVtx *)(vbase + k->nv[3].v);
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT4);
            gte_strgb(&GT4P->r0);
            func_8005ED14((SVECTOR *)(sp->normal + k->nv[1].n), &v1->col, v1->p);
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            gte_strgb(&GT4P->r1);
            func_8005ED14((SVECTOR *)(sp->normal + k->nv[2].n), &v2->col, v2->p);
            gte_strgb(&GT4P->r2);
            func_8005ED14((SVECTOR *)(sp->normal + k->nv[3].n), &v3->col, v3->p);
            *(u32 *)&GT4P->u0 = k->uv0;
            *(u32 *)&GT4P->u1 = k->uv1;
            *(u16 *)&GT4P->u2 = k->uv2;
            *(u16 *)&GT4P->u3 = k->uv3;
            setlen(prim, 12);
            GT4P->code = sp->hdr.b.mode & 0xFE;
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT4P->r3);
            break;
        }
        case 0x24: {
            PktFT3 *k = (PktFT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            func_8005ECBC(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_8005ED14((SVECTOR *)(sp->normal + k->n), &sp->col, v0->p);
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&FT3P->x0 = v0->sxy;
            *(u32 *)&FT3P->x1 = v1->sxy;
            *(u32 *)&FT3P->x2 = v2->sxy;
            *(u32 *)&FT3P->u0 = k->uv0;
            *(u32 *)&FT3P->u1 = k->uv1;
            *(u16 *)&FT3P->u2 = k->uv2;
            setlen(prim, 7);
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&FT3P->r0);
            FT3P->code = sp->hdr.b.mode;
            break;
        }
        case 0x2C: {
            PktFT4 *k = (PktFT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            func_8005ECBC(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_8005ED14((SVECTOR *)(sp->normal + k->n), &sp->col, v0->p);
            prim = sp->prim;
            v3 = (ProjVtx *)(vbase + k->v[3]);
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->u0 = k->uv0;
            *(u32 *)&FT4P->u1 = k->uv1;
            *(u16 *)&FT4P->u2 = k->uv2;
            *(u16 *)&FT4P->u3 = k->uv3;
            setlen(prim, 9);
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&FT4P->r0);
            FT4P->code = sp->hdr.b.mode;
            break;
        }
        case 0x34: {
            PktGT3 *k = (PktGT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->nv[0].v);
            v1 = (ProjVtx *)(vbase + k->nv[1].v);
            v2 = (ProjVtx *)(vbase + k->nv[2].v);
            func_8005ECBC(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_8005ED38((SVECTOR *)(sp->normal + k->nv[0].n), (SVECTOR *)(sp->normal + k->nv[1].n),
                          (SVECTOR *)(sp->normal + k->nv[2].n), &sp->col, v0->p);
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            *(u32 *)&GT3P->u0 = k->uv0;
            *(u32 *)&GT3P->u1 = k->uv1;
            *(u16 *)&GT3P->u2 = k->uv2;
            setlen(prim, 9);
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb3(&GT3P->r0, &GT3P->r1, &GT3P->r2);
            GT3P->code = sp->hdr.b.mode;
            break;
        }
        case 0x3C: {
            PktGT4 *k = (PktGT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->nv[0].v);
            v1 = (ProjVtx *)(vbase + k->nv[1].v);
            v2 = (ProjVtx *)(vbase + k->nv[2].v);
            func_8005ECBC(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_8005ED38((SVECTOR *)(sp->normal + k->nv[0].n), (SVECTOR *)(sp->normal + k->nv[1].n),
                          (SVECTOR *)(sp->normal + k->nv[2].n), &sp->col, v0->p);
            prim = sp->prim;
            v3 = (ProjVtx *)(vbase + k->nv[3].v);
            sp->prim += sizeof(POLY_GT4);
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            gte_strgb3(&GT4P->r0, &GT4P->r1, &GT4P->r2);
            /* retail lights the fourth corner with corner 0's depth-cue value */
            func_8005ED14((SVECTOR *)(sp->normal + k->nv[3].n), &sp->col, v0->p);
            *(u32 *)&GT4P->u0 = k->uv0;
            *(u32 *)&GT4P->u1 = k->uv1;
            *(u16 *)&GT4P->u2 = k->uv2;
            *(u16 *)&GT4P->u3 = k->uv3;
            setlen(prim, 12);
            GT4P->code = sp->hdr.b.mode;
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT4P->r3);
            break;
        }
        case 0xA4: {
            PktF3U *k = (PktF3U *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&FT3P->x0 = v0->sxy;
            *(u32 *)&FT3P->x1 = v1->sxy;
            *(u32 *)&FT3P->x2 = v2->sxy;
            *(u32 *)&FT3P->r0 = k->rgb;
            *(u32 *)&FT3P->u0 = k->uv0;
            *(u32 *)&FT3P->u1 = k->uv1;
            *(u16 *)&FT3P->u2 = k->uv2;
            setlen(prim, 7);
            FT3P->code = sp->hdr.b.mode & 0x7F;
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            break;
        }
        case 0xAC: {
            PktF4U *k = (PktF4U *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            v3 = (ProjVtx *)(vbase + k->v[3]);
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->r0 = k->rgb;
            *(u32 *)&FT4P->u0 = k->uv0;
            *(u32 *)&FT4P->u1 = k->uv1;
            *(u16 *)&FT4P->u2 = k->uv2;
            *(u16 *)&FT4P->u3 = k->uv3;
            setlen(prim, 9);
            FT4P->code = sp->hdr.b.mode & 0x7F;
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            break;
        }
        }
        pkt += sp->hdr.b.ilen;
    }
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* AC1 fdat202 func_8005A330 */
void func_8005FF88(SVECTOR *v0, long *sxy, long *p, long *otz) {
    gte_ldv0(v0);
    gte_rtps();
    gte_stsxy(sxy);
    gte_stdp(p);
    gte_stszotz(otz);
}

/* As FDAT_202 func_8005A364 (fdat209 func_8005F274 with the full screen, 320 by 240). */
void func_8005FFBC(s32 n) {
    ProjVtx *p = D_8019D4F0.vtx;
    SVECTOR *v = D_8019D4F0.vtxSrc;
    RenderScratchE *sp = (RenderScratchE *)0x1F800000;

    func_8005FF88(v, &sp->sxy.w, &sp->dq, &sp->sz);
    v++;
    while (--n != 0) {
        gte_ldv0(v);
        gte_rtps();
        p->p = sp->dq;
        p->sz = sp->sz;
        p->sxy = *(s32 *)&sp->sxy.w;
        if (sp->sxy.h.x < 0) {
            p->clip = 1;
        } else if (sp->sxy.h.x > 320) {
            p->clip = 2;
        } else {
            p->clip = 0;
        }
        if (sp->sxy.h.y < 0) {
            p->clip |= 4;
        } else if (sp->sxy.h.y > 240) {
            p->clip |= 8;
        }
        v++;
        p++;
        gte_stsxy(&sp->sxy.w);
        gte_stdp(&sp->dq);
        gte_stszotz(&sp->sz);
    }
    p->p = sp->dq;
    p->sz = sp->sz;
    p->sxy = *(s32 *)&sp->sxy.w;
    if (sp->sxy.h.x < 0) {
        p->clip = 1;
    } else if (sp->sxy.h.x > 320) {
        p->clip = 2;
    } else {
        p->clip = 0;
    }
    if (sp->sxy.h.y < 0) {
        p->clip |= 4;
    } else if (sp->sxy.h.y > 240) {
        p->clip |= 8;
    }
}

/* AC1 fdat204 func_80059720 */
void func_800601BC(u16 idx, s32 otOfs) {
    u32 *pkt;
    ProjVtx *v0;
    ProjVtx *v1;
    ProjVtx *v2;
    ProjVtx *v3;
    s32 otz;
    u8 *prim;
    u8 *vbase;
    DrawBuf *db;
    RenderScratchE *sp = (RenderScratchE *)0x1F800000;

    sp->col.r = sp->col.g = sp->col.b = 0x40;
    gte_ldrgb(&sp->col);
    sp->shift3 = 23;
    sp->shift4 = 11;
    sp->ot = D_8019D4F0.ot + otOfs;
    vbase = (u8 *)D_8019D4F0.vtx;
    sp->obj = (TmdObj *)(D_8019D4F0.tmd + (idx * 32 + 0xC) - idx * 4);
    func_8005FFBC(sp->obj->nvert);
    sp->normal = sp->obj->normal;
    pkt = sp->obj->prim;
    sp->nprim = sp->obj->nprim;
    db = D_8019D4F0.draw;
    sp->prim = (u8 *)db->unk8;
    sp->primEnd = db->unk4;
    if ((u32)sp->primEnd < (u32)(sp->prim + sp->nprim * 4 + sp->nprim * 16 + sp->nprim * 32)) {
        return;
    }
    while (sp->nprim-- != 0) {
        sp->hdr.word = *pkt++;
        switch (sp->hdr.b.mode & 0xFD) {
        case 0x2C: {
            PktFT4 *k = (PktFT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            v3 = (ProjVtx *)(vbase + k->v[3]);
            if (v0->sz == 0 || v1->sz == 0 || v2->sz == 0 || v3->sz == 0) break;
            if (v0->clip & v1->clip & v2->clip & v3->clip) break;
            func_8005DC40(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv0(sp->normal + k->n);
            gte_nccs();
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->u0 = k->uv0;
            *(u32 *)&FT4P->u1 = k->uv1;
            *(u16 *)&FT4P->u2 = k->uv2;
            *(u16 *)&FT4P->u3 = k->uv3;
            setlen(prim, 9);
            gte_strgb(&FT4P->r0);
            FT4P->code = sp->hdr.b.mode;
            goto quad;
        }
        case 0x24: {
            PktFT3 *k = (PktFT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            if (v0->sz == 0 || v1->sz == 0 || v2->sz == 0) break;
            if (v0->clip & v1->clip & v2->clip) break;
            func_8005DC40(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv0(sp->normal + k->n);
            gte_nccs();
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&FT3P->x0 = v0->sxy;
            *(u32 *)&FT3P->x1 = v1->sxy;
            *(u32 *)&FT3P->x2 = v2->sxy;
            *(u32 *)&FT3P->u0 = k->uv0;
            *(u32 *)&FT3P->u1 = k->uv1;
            *(u16 *)&FT3P->u2 = k->uv2;
            setlen(prim, 7);
            gte_strgb(&FT3P->r0);
            FT3P->code = sp->hdr.b.mode;
        tri:
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            addPrim(sp->ot + otz, prim);
            break;
        }
        case 0x34: {
            PktGT3 *k = (PktGT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->nv[0].v);
            v1 = (ProjVtx *)(vbase + k->nv[1].v);
            v2 = (ProjVtx *)(vbase + k->nv[2].v);
            if (v0->sz == 0 || v1->sz == 0 || v2->sz == 0) break;
            if (v0->clip & v1->clip & v2->clip) break;
            func_8005DC40(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv3(sp->normal + k->nv[0].n, sp->normal + k->nv[1].n, sp->normal + k->nv[2].n);
            gte_ncct();
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            *(u32 *)&GT3P->u0 = k->uv0;
            *(u32 *)&GT3P->u1 = k->uv1;
            *(u16 *)&GT3P->u2 = k->uv2;
            setlen(prim, 9);
            gte_strgb3(&GT3P->r0, &GT3P->r1, &GT3P->r2);
            GT3P->code = sp->hdr.b.mode;
            goto tri;
        }
        case 0x3C: {
            PktGT4 *k = (PktGT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->nv[0].v);
            v1 = (ProjVtx *)(vbase + k->nv[1].v);
            v2 = (ProjVtx *)(vbase + k->nv[2].v);
            v3 = (ProjVtx *)(vbase + k->nv[3].v);
            if (v0->sz == 0 || v1->sz == 0 || v2->sz == 0 || v3->sz == 0) break;
            if (v0->clip & v1->clip & v2->clip & v3->clip) break;
            func_8005DC40(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv3(sp->normal + k->nv[0].n, sp->normal + k->nv[1].n, sp->normal + k->nv[2].n);
            gte_ncct();
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT4);
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            gte_strgb3(&GT4P->r0, &GT4P->r1, &GT4P->r2);
            gte_ldv0(sp->normal + k->nv[3].n);
            gte_nccs();
            *(u32 *)&GT4P->u0 = k->uv0;
            *(u32 *)&GT4P->u1 = k->uv1;
            *(u16 *)&GT4P->u2 = k->uv2;
            *(u16 *)&GT4P->u3 = k->uv3;
            setlen(prim, 12);
            GT4P->code = sp->hdr.b.mode;
            gte_strgb(&GT4P->r3);
        quad:
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            addPrim(sp->ot + otz, prim);
            break;
        }
        case 0xA4: {
            PktF3U *k = (PktF3U *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            if (v0->sz == 0 || v1->sz == 0 || v2->sz == 0) break;
            if (v0->clip & v1->clip & v2->clip) break;
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&FT3P->x0 = v0->sxy;
            *(u32 *)&FT3P->x1 = v1->sxy;
            *(u32 *)&FT3P->x2 = v2->sxy;
            *(u32 *)&FT3P->u0 = k->uv0;
            *(u32 *)&FT3P->u1 = k->uv1;
            *(u16 *)&FT3P->u2 = k->uv2;
            *(u32 *)&FT3P->r0 = k->rgb;
            setlen(prim, 7);
            FT3P->code = sp->hdr.b.mode & 0x7F;
            goto tri;
        }
        case 0xAC: {
            PktF4U *k = (PktF4U *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            v3 = (ProjVtx *)(vbase + k->v[3]);
            if (v0->sz == 0 || v1->sz == 0 || v2->sz == 0 || v3->sz == 0) break;
            if (v0->clip & v1->clip & v2->clip & v3->clip) break;
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->u0 = k->uv0;
            *(u32 *)&FT4P->u1 = k->uv1;
            *(u16 *)&FT4P->u2 = k->uv2;
            *(u16 *)&FT4P->u3 = k->uv3;
            *(u32 *)&FT4P->r0 = k->rgb;
            setlen(prim, 9);
            FT4P->code = sp->hdr.b.mode & 0x7F;
            goto quad;
        }
        }
        pkt += sp->hdr.b.ilen;
    }
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* AC1 fdat204 func_8005A134 (fdat209's func_8005FE60 with 160 for its 80) */
void func_80060BA8(DrawPart *p) {
    Material *cur;
    void *e;

    cur = NULL;
    for (; p->mtx != -1; p++) {
        if (cur != p->mat) {
            cur = p->mat;
            func_80029B84((MATRIX *)cur->color);
            func_80029CE4(cur->back[0], cur->back[1], cur->back[2]);
            if (cur->fog != 0) {
                u32 f = cur->fog * 2;
                func_80028CD4(f >> 5, f >> 3, 160);
            }
            D_8019D4F0.depthCue = cur->fog;
        }
        gte_SetLightMatrix(&cur->light[p->mtx]);
        gte_SetRotMatrix(&D_8019D4F0.mats[p->mtx]);
        gte_SetTransMatrix((MATRIX *)((u8 *)p - 0x14));
        e = D_8019D4F0.files[p->model->unk1E + 0x104];
        func_80060DE8((u8 *)e + ((s32 *)e)[2] + 0xC, p->model->unk30 >> 28, 120);
    }
}

/* AC1 fdat202 func_8005B124 */
void func_80060D3C(SVECTOR *v, s32 n) {
    ProjVtx *p = D_8019D4F0.vtx;

    if (D_8019D4F0.depthCue != 0) {
        do {
            gte_ldv0(v);
            gte_rtps();
            v++;
            gte_stsxy(&p->sxy);
            gte_stdp(&p->p);
            gte_stszotz(&p->sz);
            p++;
        } while (--n);
    } else {
        do {
            gte_ldv0(v);
            gte_rtps();
            v++;
            gte_stsxy(&p->sxy);
            gte_stszotz(&p->sz);
            p->p = 0;
            p++;
        } while (--n);
    }
}

/* AC1 fdat204 func_8005A374 */
void func_80060DE8(TmdObj *obj, s32 palette, s32 otOfs) {
    u32 *pkt;
    u8 *vbase;
    PktFT3 *t;
    PktFT4 *q;
    ProjVtx *v0;
    ProjVtx *v1;
    ProjVtx *v2;
    ProjVtx *v3;
    s32 otz;
    RenderScratch *sp = (RenderScratch *)0x1F800000;

    sp->nprim = obj->nprim;
    if (obj->nprim == 0) {
        return;
    }
    sp->col.r = sp->col.g = sp->col.b = 0x40;
    sp->shift3 = D_8019D4EC + 15;
    sp->shift4 = D_8019D4EC + 3;
    sp->ot = D_8019D4F0.ot + otOfs;
    vbase = (u8 *)D_8019D4F0.vtx;
    func_80060D3C(obj->vert, obj->nvert);
    sp->vert = obj->vert;
    sp->normal = obj->normal;
    sp->clut = D_8009AF48 + palette * 256;
    pkt = obj->prim;
    sp->prim = (u8 *)D_8019D4F0.draw->unk8;
    sp->primEnd = D_8019D4F0.draw->unk4;
    do {
        sp->hdr.word = *pkt++;
        switch (sp->hdr.b.mode & 0xFD) {
        case 0x2C: {
            POLY_FT4 *prim;

            q = (PktFT4 *)pkt;
            v0 = (ProjVtx *)(vbase + q->v[0]);
            if (v0->sz == 0) break;
            v1 = (ProjVtx *)(vbase + q->v[1]);
            if (v1->sz == 0) break;
            v2 = (ProjVtx *)(vbase + q->v[2]);
            if (v2->sz == 0) break;
            v3 = (ProjVtx *)(vbase + q->v[3]);
            if (v3->sz == 0) break;
            func_80061998(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz < 0) break;
            func_800619BC((SVECTOR *)(sp->normal + q->n), &sp->col, v0->p);
            prim = (POLY_FT4 *)sp->prim;
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&prim->x0 = v0->sxy;
            *(u32 *)&prim->x1 = v1->sxy;
            *(u32 *)&prim->x2 = v2->sxy;
            *(u32 *)&prim->x3 = v3->sxy;
            *(u32 *)&prim->u0 = q->uv0;
            *(u32 *)&prim->u1 = q->uv1;
            *(u16 *)&prim->u2 = q->uv2;
            *(u16 *)&prim->u3 = q->uv3;
            setlen(prim, 9);
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            if (otz < 0) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&prim->r0);
            prim->code = sp->hdr.b.mode;
            break;
        }
        case 0x24: {
            POLY_FT3 *prim;

            t = (PktFT3 *)pkt;
            v0 = (ProjVtx *)(vbase + t->v[0]);
            if (v0->sz == 0) break;
            v1 = (ProjVtx *)(vbase + t->v[1]);
            if (v1->sz == 0) break;
            v2 = (ProjVtx *)(vbase + t->v[2]);
            if (v2->sz == 0) break;
            func_80061998(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz < 0) break;
            func_800619BC((SVECTOR *)(sp->normal + t->n), &sp->col, v0->p);
            prim = (POLY_FT3 *)sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&prim->x0 = v0->sxy;
            *(u32 *)&prim->x1 = v1->sxy;
            *(u32 *)&prim->x2 = v2->sxy;
            *(u32 *)&prim->u0 = t->uv0;
            *(u32 *)&prim->u1 = t->uv1;
            *(u16 *)&prim->u2 = t->uv2;
            setlen(prim, 7);
            otz = (((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3) + (s8)sp->hdr.b.zbias * 4;
            if (otz < 0) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&prim->r0);
            prim->code = sp->hdr.b.mode;
            break;
        }
        case 0x2D: {
            POLY_GT4 *prim;

            q = (PktFT4 *)pkt;
            v0 = (ProjVtx *)(vbase + q->v[0]);
            if (v0->sz == 0) break;
            v1 = (ProjVtx *)(vbase + q->v[1]);
            if (v1->sz == 0) break;
            v2 = (ProjVtx *)(vbase + q->v[2]);
            if (v2->sz == 0) break;
            v3 = (ProjVtx *)(vbase + q->v[3]);
            if (v3->sz == 0) break;
            func_80061998(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz < 0) break;
            gte_ldv0(sp->normal + q->n);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (q->v[0] >> 1)))->pad);
            gte_lddp(v0->p);
            gte_ncds();
            prim = (POLY_GT4 *)sp->prim;
            sp->prim += sizeof(POLY_GT4);
            gte_strgb(&prim->r0);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (q->v[1] >> 1)))->pad);
            gte_lddp(v1->p);
            gte_ncds();
            *(u32 *)&prim->x0 = v0->sxy;
            *(u32 *)&prim->x1 = v1->sxy;
            *(u32 *)&prim->x2 = v2->sxy;
            *(u32 *)&prim->x3 = v3->sxy;
            gte_strgb(&prim->r1);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (q->v[2] >> 1)))->pad);
            gte_lddp(v2->p);
            gte_ncds();
            *(u32 *)&prim->u0 = q->uv0;
            *(u32 *)&prim->u1 = q->uv1;
            *(u16 *)&prim->u2 = q->uv2;
            *(u16 *)&prim->u3 = q->uv3;
            gte_strgb(&prim->r2);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (q->v[3] >> 1)))->pad);
            gte_lddp(v3->p);
            gte_ncds();
            setlen(prim, 12);
            prim->code = (sp->hdr.b.mode & 2) | 0x3C;
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            if (otz < 0) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&prim->r3);
            break;
        }
        case 0x25: {
            POLY_GT3 *prim;

            t = (PktFT3 *)pkt;
            v0 = (ProjVtx *)(vbase + t->v[0]);
            if (v0->sz == 0) break;
            v1 = (ProjVtx *)(vbase + t->v[1]);
            if (v1->sz == 0) break;
            v2 = (ProjVtx *)(vbase + t->v[2]);
            if (v2->sz == 0) break;
            func_80061998(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz < 0) break;
            gte_ldv0(sp->normal + t->n);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (t->v[0] >> 1)))->pad);
            gte_lddp(v0->p);
            gte_ncds();
            prim = (POLY_GT3 *)sp->prim;
            sp->prim += sizeof(POLY_GT3);
            gte_strgb(&prim->r0);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (t->v[1] >> 1)))->pad);
            gte_lddp(v1->p);
            gte_ncds();
            *(u32 *)&prim->x0 = v0->sxy;
            *(u32 *)&prim->x1 = v1->sxy;
            *(u32 *)&prim->x2 = v2->sxy;
            gte_strgb(&prim->r1);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (t->v[2] >> 1)))->pad);
            gte_lddp(v2->p);
            gte_ncds();
            *(u32 *)&prim->u0 = t->uv0;
            *(u32 *)&prim->u1 = t->uv1;
            *(u16 *)&prim->u2 = t->uv2;
            setlen(prim, 9);
            prim->code = (sp->hdr.b.mode & 2) | 0x34;
            otz = (((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3) + (s8)sp->hdr.b.zbias * 4;
            if (otz < 0) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&prim->r2);
            break;
        }
        case 0x6C: {
            POLY_FT4 *prim;

            q = (PktFT4 *)pkt;
            v0 = (ProjVtx *)(vbase + q->v[0]);
            if (v0->sz == 0) break;
            func_800619BC((SVECTOR *)(sp->normal + q->n), &sp->col, v0->p);
            prim = (POLY_FT4 *)sp->prim;
            sp->prim += sizeof(POLY_FT4);
            v1 = (ProjVtx *)(vbase + q->v[1]);
            if (v1->sz == 0) break;
            v2 = (ProjVtx *)(vbase + q->v[2]);
            if (v2->sz == 0) break;
            v3 = (ProjVtx *)(vbase + q->v[3]);
            if (v3->sz == 0) break;
            *(u32 *)&prim->x0 = v0->sxy;
            *(u32 *)&prim->x1 = v1->sxy;
            *(u32 *)&prim->x2 = v2->sxy;
            *(u32 *)&prim->x3 = v3->sxy;
            *(u32 *)&prim->u0 = q->uv0;
            *(u32 *)&prim->u1 = q->uv1;
            *(u16 *)&prim->u2 = q->uv2;
            *(u16 *)&prim->u3 = q->uv3;
            setlen(prim, 9);
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            if (otz < 0) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&prim->r0);
            prim->code = sp->hdr.b.mode & 0xBF;
            break;
        }
        }
        pkt += sp->hdr.b.ilen;
    } while (--sp->nprim);
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* AC1 fdat202 func_80058028 */
void func_80061998(long *opz, long sxy0, long sxy1, long sxy2) {
    gte_ldsxy3(sxy0, sxy1, sxy2);
    gte_nclip();
    gte_stopz(opz);
}

/* AC1 fdat202 func_8005911C */
void func_800619BC(SVECTOR *v0, CVECTOR *rgb, long p) {
    gte_ldv0(v0);
    gte_ldrgb(rgb);
    gte_lddp(p);
    gte_ncds();
}

/* AC1 fdat202 func_8005BE04 */
void func_800619E0(CVECTOR *rgb, long p) {
    gte_ldrgb(rgb);
    gte_lddp(p);
    gte_ncds();
}

/* AC1 fdat204 func_8005AFC4 */
void func_800619FC(u16 idx, s32 otOfs) {
    u32 *pkt;
    u8 *vbase;
    ProjVtx *v0;
    ProjVtx *v1;
    ProjVtx *v2;
    ProjVtx *v3;
    u8 *prim;
    s32 otz;
    RenderScratchB *sp = (RenderScratchB *)0x1F800000;

    sp->obj = (TmdObj *)(D_8019D4F0.tmd + (idx * 32 + 0xC) - idx * 4);
    if (sp->obj->nprim == 0) {
        return;
    }
    sp->nprim = sp->obj->nprim;
    sp->col.r = sp->col.g = sp->col.b = 0x40;
    sp->shift3 = D_8019D4EC + 15;
    sp->shift4 = D_8019D4EC + 3;
    sp->ot = D_8019D4F0.ot + otOfs;
    vbase = (u8 *)D_8019D4F0.vtx;
    func_80060D3C(sp->obj->vert, sp->obj->nvert);
    sp->normal = sp->obj->normal;
    sp->vert = D_8019D4F0.vtxSrc;
    pkt = sp->obj->prim;
    sp->prim = (u8 *)D_8019D4F0.draw->unk8;
    sp->primEnd = D_8019D4F0.draw->unk4;
    do {
        sp->hdr.word = *pkt++;
        switch (sp->hdr.b.mode & 0xFC) {
        case 0x2C:
            v0 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[0]);
            if (v0->sz == 0) break;
            v1 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[1]);
            if (v1->sz == 0) break;
            v2 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[2]);
            if (v2->sz == 0) break;
            v3 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[3]);
            if (v3->sz == 0) break;
            func_80061998(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz < 0) break;
            if ((v0->col.cd | v1->col.cd | v2->col.cd | v3->col.cd) == 0) {
                func_800619BC((SVECTOR *)(sp->normal + ((PktFT4 *)pkt)->n), &sp->col, v0->p);
                prim = sp->prim;
                sp->prim += sizeof(POLY_FT4);
                *(u32 *)&FT4P->x0 = v0->sxy;
                *(u32 *)&FT4P->x1 = v1->sxy;
                *(u32 *)&FT4P->x2 = v2->sxy;
                *(u32 *)&FT4P->x3 = v3->sxy;
                *(u32 *)&FT4P->u0 = ((PktFT4 *)pkt)->uv0;
                *(u32 *)&FT4P->u1 = ((PktFT4 *)pkt)->uv1;
                *(u16 *)&FT4P->u2 = ((PktFT4 *)pkt)->uv2;
                *(u16 *)&FT4P->u3 = ((PktFT4 *)pkt)->uv3;
                setlen(prim, 9);
                gte_strgb(&FT4P->r0);
                FT4P->code = sp->hdr.b.mode & 0xFE;
            } else {
            quad_gt:
                func_800619BC((SVECTOR *)(sp->normal + ((PktFT4 *)pkt)->n), &v0->col, v0->p);
                prim = sp->prim;
                sp->prim += sizeof(POLY_GT4);
                gte_strgb(&GT4P->r0);
                func_800619E0(&v1->col, v1->p);
                *(u32 *)&GT4P->x0 = v0->sxy;
                *(u32 *)&GT4P->x1 = v1->sxy;
                *(u32 *)&GT4P->x2 = v2->sxy;
                *(u32 *)&GT4P->x3 = v3->sxy;
                gte_strgb(&GT4P->r1);
                func_800619E0(&v2->col, v2->p);
                *(u32 *)&GT4P->u0 = ((PktFT4 *)pkt)->uv0;
                *(u32 *)&GT4P->u1 = ((PktFT4 *)pkt)->uv1;
                *(u16 *)&GT4P->u2 = ((PktFT4 *)pkt)->uv2;
                *(u16 *)&GT4P->u3 = ((PktFT4 *)pkt)->uv3;
                gte_strgb(&GT4P->r2);
                func_800619E0(&v3->col, v3->p);
                setlen(prim, 12);
                GT4P->code = (sp->hdr.b.mode & 2) | 0x3C;
                gte_strgb(&GT4P->r3);
            }
        quad_otz:
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            if (otz < 0) break;
            addPrim(sp->ot + otz, prim);
            break;
        case 0x24:
            v0 = (ProjVtx *)(vbase + ((PktFT3 *)pkt)->v[0]);
            if (v0->sz == 0) break;
            v1 = (ProjVtx *)(vbase + ((PktFT3 *)pkt)->v[1]);
            if (v1->sz == 0) break;
            v2 = (ProjVtx *)(vbase + ((PktFT3 *)pkt)->v[2]);
            if (v2->sz == 0) break;
            func_80061998(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz < 0) break;
            if ((v0->col.cd | v1->col.cd | v2->col.cd) == 0) {
                func_800619BC((SVECTOR *)(sp->normal + ((PktFT3 *)pkt)->n), &sp->col, v0->p);
                prim = sp->prim;
                sp->prim += sizeof(POLY_FT3);
                *(u32 *)&FT3P->x0 = v0->sxy;
                *(u32 *)&FT3P->x1 = v1->sxy;
                *(u32 *)&FT3P->x2 = v2->sxy;
                *(u32 *)&FT3P->u0 = ((PktFT3 *)pkt)->uv0;
                *(u32 *)&FT3P->u1 = ((PktFT3 *)pkt)->uv1;
                *(u16 *)&FT3P->u2 = ((PktFT3 *)pkt)->uv2;
                setlen(prim, 7);
                gte_strgb(&FT3P->r0);
                FT3P->code = sp->hdr.b.mode & 0xFE;
            } else {
                func_800619BC((SVECTOR *)(sp->normal + ((PktFT3 *)pkt)->n), &v0->col, v0->p);
                prim = sp->prim;
                sp->prim += sizeof(POLY_GT3);
                gte_strgb(&GT3P->r0);
                func_800619E0(&v1->col, v1->p);
                *(u32 *)&GT3P->x0 = v0->sxy;
                *(u32 *)&GT3P->x1 = v1->sxy;
                *(u32 *)&GT3P->x2 = v2->sxy;
                gte_strgb(&GT3P->r1);
                func_800619E0(&v2->col, v2->p);
                *(u32 *)&GT3P->u0 = ((PktFT3 *)pkt)->uv0;
                *(u32 *)&GT3P->u1 = ((PktFT3 *)pkt)->uv1;
                *(u16 *)&GT3P->u2 = ((PktFT3 *)pkt)->uv2;
                setlen(prim, 9);
                GT3P->code = (sp->hdr.b.mode & 2) | 0x34;
                gte_strgb(&GT3P->r2);
            }
            otz = (((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3) + (s8)sp->hdr.b.zbias * 4;
            if (otz < 0) break;
            addPrim(sp->ot + otz, prim);
            break;
        case 0x6C:
            v0 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[0]);
            if (v0->sz == 0) break;
            v1 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[1]);
            if (v1->sz == 0) break;
            v2 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[2]);
            if (v2->sz == 0) break;
            v3 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[3]);
            if (v3->sz == 0) break;
            if ((v0->col.cd | v1->col.cd | v2->col.cd | v3->col.cd) != 0) {
            goto quad_gt;
            }
            func_800619BC((SVECTOR *)(sp->normal + ((PktFT4 *)pkt)->n), &sp->col, v0->p);
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->u0 = ((PktFT4 *)pkt)->uv0;
            *(u32 *)&FT4P->u1 = ((PktFT4 *)pkt)->uv1;
            *(u16 *)&FT4P->u2 = ((PktFT4 *)pkt)->uv2;
            *(u16 *)&FT4P->u3 = ((PktFT4 *)pkt)->uv3;
            setlen(prim, 9);
            gte_strgb(&FT4P->r0);
            FT4P->code = sp->hdr.b.mode & 0xBE;
            goto quad_otz;
        }
        pkt += sp->hdr.b.ilen;
    } while (--sp->nprim);
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* AC1 fdat202 func_8005C630 (MOA's near limit -0x4000): projects v; -1 when it is behind the camera past the
   limit, else its clip code (0x10 behind, 1/2 left/right, 4/8 above/below). */
s32 func_800621CC(SVECTOR *v) {
    u16 *sp = (u16 *)0x1F800000;
    s32 clip;

    gte_ldv0(v);
    gte_rtps();
    gte_stsxy((long *)0x1F800050);
    gte_stszotz((long *)0x1F800054);
    clip = 0;
    if (((s32 *)sp)[0x15] == 0) {
        gte_stlvnl((long *)0x1F800040);
        if (((s32 *)sp)[0x12] < -0x4000) {
            return -1;
        }
        clip = 0x10;
    }

    if ((s16)sp[0x28] < 0) {
        clip |= 1;
    } else if ((s16)sp[0x28] >= 320) {
        clip |= 2;
    }

    if ((s16)sp[0x29] < 0) {
        clip |= 4;
    } else if ((s16)sp[0x29] >= 240) {
        clip |= 8;
    }
    return clip;
}

/* AC1 fdat202 func_8005C710 */
s32 func_800622A8(SVECTOR *a, SVECTOR *b) {
    SVECTOR *v = (SVECTOR *)0x1F800000;
    s32 r;
    s32 all;
    s16 t;

    t = a->vz;
    v[3].vz = t;
    v[2].vz = t;
    v[1].vz = t;
    v[0].vz = t;
    t = a->vx;
    v[0].vx = t;
    v[4].vx = t;
    t = a->vy;
    v[0].vy = t;
    v[4].vy = t;
    if ((r = func_800621CC(&v[0])) < 0) {
        return 0;
    }
    all = r;
    if (all == 0) {
        return 1;
    }
    t = b->vx;
    v[1].vx = t;
    v[5].vx = t;
    t = b->vy;
    v[1].vy = t;
    v[5].vy = t;
    if ((r = func_800621CC(&v[1])) < 0) {
        return 0;
    }
    all &= r;
    if (all == 0) {
        return 1;
    }
    t = a->vx;
    v[2].vx = t;
    v[6].vx = t;
    t = b->vy;
    v[2].vy = t;
    v[6].vy = t;
    if ((r = func_800621CC(&v[2])) < 0) {
        return 0;
    }
    all &= r;
    if (all == 0) {
        return 1;
    }
    t = b->vx;
    v[3].vx = t;
    v[7].vx = t;
    t = a->vy;
    v[3].vy = t;
    v[7].vy = t;
    if ((r = func_800621CC(&v[3])) < 0) {
        return 0;
    }
    all &= r;
    if (all == 0) {
        return 1;
    }
    t = b->vz;
    v[7].vz = t;
    v[6].vz = t;
    v[5].vz = t;
    v[4].vz = t;
    if ((r = func_800621CC(&v[4])) < 0) {
        return 0;
    }
    all &= r;
    if (all == 0) {
        return 1;
    }
    if ((r = func_800621CC(&v[5])) < 0) {
        return 0;
    }
    all &= r;
    if (all == 0) {
        return 1;
    }
    if ((r = func_800621CC(&v[6])) < 0) {
        return 0;
    }
    all &= r;
    if (all == 0) {
        return 1;
    }
    if ((r = func_800621CC(&v[7])) < 0) {
        return 0;
    }
    all &= r;
    return all == 0;
}

/* FDAT_203's func_8005C2F4 at full resolution (the fog's screen distance is 160); MOA skips an area with flag
   bit 11 set. */
void func_80062448(Area *a, s32 flag, DrawPart **pA, DrawPart **pB, SVECTOR *cam) {
    VECTOR out;
    VECTOR rel;
    Material *mat;
    s32 m;
    s32 lod;
    s32 lights;
    s32 d;
    SVECTOR **o;
    s32 n;

    func_80029B24(&D_8019D4F0.view);
    func_80029BB4((MATRIX *)((u8 *)&D_8019D4F0.viewTrans - 0x14));
    if ((a->flags >> 11) & 1) {
        return;
    }
    if (func_800622A8((SVECTOR *)&a->unk18, (SVECTOR *)&a->unk20) != 0) {
        a->unk34 |= 0x1000000;
        mat = &D_8019D4F0.areas[*(u8 *)&a->flags];
        m = -a->unk16 & 3;
        rel.vx = (a->unk10 - cam->vx) << 2;
        rel.vy = (a->unk12 - cam->vy) << 2;
        rel.vz = (a->unk14 - cam->vz) << 2;
        if (flag == 0 && ((a->flags >> 13) & 1)) {
            d = (a->unk34 >> 8) & 0xFFF0;
            if (!(a->unk18 - d < cam->vx && cam->vx < a->unk20 + d && a->unk1A - d < cam->vy && cam->vy < a->unk22 + d
                  && a->unk1C - d < cam->vz && cam->vz < a->unk24 + d)) {
                flag = 1;
            }
        }
        n = a->tmd + 0x104;
        D_8019D4F0.tmd = D_8019D4F0.files[n] + ((s32 *)D_8019D4F0.files[n])[2];
        lod = flag;
        if (((u32 *)D_8019D4F0.tmd)[2] < 2) {
            lod = 0;
        }
        o = (SVECTOR **)D_8019D4F0.tmd + 3 + lod * 8 - lod;
        D_8019D4F0.vtxSrc = o[0];
        lights = func_8006C970((VolObj *)a, *(u16 *)&o[1]);
        if (flag == 0 && a->unk18 - 0x514 < cam->vx && cam->vx < a->unk20 + 0x514 && a->unk1A - 0x514 < cam->vy
            && cam->vy < a->unk22 + 0x514 && a->unk1C - 0x514 < cam->vz && cam->vz < a->unk24 + 0x514) {
            func_80029B84((MATRIX *)mat->color);
            func_80029CE4(mat->back[0], mat->back[1], mat->back[2]);
            func_80029B54((MATRIX *)&mat->light[m]);
            func_800297A4(&D_8019D4F0.mats[4], &rel, &out);
            func_80029B24(&D_8019D4F0.mats[4 + m]);
            func_80029BB4((MATRIX *)((u8 *)&out - 0x14));
            if (lights != 0) {
                func_8006D380((u16)lod);
            } else {
                func_8006E180((u16)lod, a->flags >> 28);
            }
            return;
        }
        func_800297A4(&D_8019D4F0.mats[0], &rel, &out);
        if (flag == 0) {
            if (lights != 0) {
                func_80029B84((MATRIX *)mat->color);
                func_80029CE4(mat->back[0], mat->back[1], mat->back[2]);
                func_80029B54((MATRIX *)&mat->light[m]);
                if (mat->fog != 0) {
                    u32 f = mat->fog * 2;

                    func_80028CD4(f >> 5, f >> 3, 160);
                }
                D_8019D4F0.depthCue = mat->fog;
                func_80029B24(&D_8019D4F0.mats[m]);
                func_80029BB4((MATRIX *)((u8 *)&out - 0x14));
                func_800619FC((u16)lod, 0x78);
            } else {
                DrawPart *p = *pA;

                p->t[0] = out.vx;
                p->t[1] = out.vy;
                p->t[2] = out.vz;
                p->mtx = m;
                p->mat = mat;
                p->model = (PartModel *)a;
                *pA = p + 1;
            }
        } else {
            if (lights != 0) {
                func_80029B84((MATRIX *)mat->color);
                func_80029CE4(mat->back[0], mat->back[1], mat->back[2]);
                func_80029B54((MATRIX *)&mat->light[m]);
                func_80029B24(&D_8019D4F0.mats[m]);
                if (mat->fog != 0) {
                    u32 f = mat->fog * 2;

                    func_80028CD4(f >> 5, f >> 3, 160);
                }
                D_8019D4F0.depthCue = mat->fog;
                func_80029BB4((MATRIX *)((u8 *)&out - 0x14));
                func_80069B2C((u16)lod, 0x78);
            } else {
                DrawPart *p = *pB;

                p->t[0] = out.vx;
                p->t[1] = out.vy;
                p->t[2] = out.vz;
                p->mtx = m;
                if (lod != 0) {
                    p->objOfs = 0x28;
                } else {
                    p->objOfs = 0xC;
                }
                p->mat = mat;
                p->model = (PartModel *)a;
                *pB = ++p;
            }
        }
    }
}

/* FDAT_202's func_8005CE3C (what the camera's area sees) for this unit. */
void func_80062984(void) {
    SVECTOR cam;
    u8 unused[0x20];
    DrawPart listA[129];
    DrawPart listB[193];
    DrawPart *pA;
    DrawPart *pB;
    Area *a;
    s32 n;
    u16 *links;
    u16 *extra;
    s32 l;
    s32 f;

    pA = listA;
    pB = listB;
    a = D_8019D4F0.room;
    if (a == NULL) {
        return;
    }
    cam.vx = D_8019D4F0.view.t[0];
    cam.vy = D_8019D4F0.view.t[1];
    cam.vz = D_8019D4F0.view.t[2];
    D_8019D4EC = -1;
    D_8019D4E8 = 2;
    func_80062448(a, 0, &pA, &pB, &cam);
    l = a - (Area *)D_801B8DB8;
    D_8019D4F0.unkFrame[l >> 5] = D_8019D4F0.visible[l >> 5] = 1 << (l & 0x1F);
    n = a->nlinks;
    links = a->links;
    extra = links + n - 1;
    while (--n != -1) {
        l = *links++;
        a = (Area *)&D_801B8DB8[l & 0x1FF];
        if ((a->flags >> 12) & 1) {
            VSCRATCH->vx = (cam.vx - a->unk10) >> 1;
            VSCRATCH->vy = (cam.vy - a->unk12) >> 1;
            VSCRATCH->vz = (cam.vz - a->unk14) >> 1;
            func_80029E2C(VSCRATCH, VSCRATCH);
            if ((VSCRATCH->vx + VSCRATCH->vy + VSCRATCH->vz) >> 18 >= (s32)(a->unk34 & 0xFFF)) {
                continue;
            }
        }
        D_8019D4F0.unkFrame[(l & 0x1FF) >> 5] |= 1 << (l & 0x1F);
        if ((l & 0x3800) && (((Area *)&D_801B8DB8[extra[(l & 0x3800) >> 11]])->flags >> 8) & 1) {
            continue;
        }
        D_8019D4F0.visible[(l & 0x1FF) >> 5] |= 1 << (l & 0x1F);
        f = l & 0x4000;
        func_80062448(a, f != 0, &pA, &pB, &cam);
    }
    pA->mtx = pB->mtx = -1;
    func_80060BA8(listA);
    func_80068EB0(listB);
}

/* AC1 fdat202 func_8005D0F0 */
void func_80062C00(ColorRampSrc *src) {
    s32 flags = src->flags;
    CVECTOR *col = src->col;
    CVECTOR *dst = D_8009AE48;
    s32 i, j, t;

    for (i = 4; i != 0; i--) {
        if (flags & 0xF) {
            dst++;
            for (t = 0, j = 15; j != 0; j--) {
                gte_lddp(0x1000 - t);
                gte_ldcv(col);
                gte_gpf12();
                gte_stcv(dst);
                dst++;
                t += 6 + (t >> 1);
            }
        } else {
            dst += 16;
        }
        flags >>= 4;
        col++;
    }
}

/* AC1 fdat202 func_8005D19C */
s32 func_80062CAC(u16 tmd, SVECTOR *pos, SVECTOR *rot, ModelInst **model, s32 part, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9,
                  ColorRampSrc *ramp, s32 mask, s32 area, s32 a13, s32 a14, s32 rxz, s32 ry) {
    SVECTOR rel;
    SVECTOR ang;
    MATRIX unused;
    VECTOR unused2;
    MATRIX m;
    s32 d;
    s16 w;
    AreaB *ab;
    u8 *t;
    Material *mat;
    s32 ret;
    s32 lights;

    d = a13;
    w = D_8019D4F0.view.t[0];
    rel.vx = pos->vx - w;
    w = D_8019D4F0.view.t[1];
    rel.vy = pos->vy - w;
    w = D_8019D4F0.view.t[2];
    rel.vz = pos->vz - w;
    if (rel.vy <= 0) {
        d = a14;
    }
    ab = &((AreaB *)D_801B8DB8)[area];
    mat = &D_8019D4F0.areas[ab->mat];
    t = D_8019D4F0.files[tmd];
    D_8019D4F0.tmd = t + ((s32 *)t)[2];
    func_80029B84((MATRIX *)mat->color);
    func_80029CE4(mat->back[0], mat->back[1], mat->back[2]);
    func_80029904(&D_8019D4F0.view, &rel, (VECTOR *)D_800ABF48.t);
    if (part & 0x80) {
        part &= 0x7F;
        func_80029B54(mat);
        if (rel.vx > 0x1000 || rel.vy > 0x1000 || rel.vz > 0x1000 || rel.vx < -0x1000 || rel.vy < -0x1000
            || rel.vz < -0x1000) {
            s32 *src = (s32 *)&D_8019D4F0.mats[8];
            s32 *dst = (s32 *)&D_800ABF48;
            s32 i;

            for (i = 5; i != 0; i--) {
                *dst++ = *src++;
            }
            D_800ABF48.t[0] <<= 1;
            D_8019D4EC = 1;
            ret = 1;
            D_800ABF48.t[1] <<= 1;
            D_800ABF48.t[2] <<= 1;
        } else {
            s32 *src = (s32 *)&D_8019D4F0.mats[9];
            s32 *dst = (s32 *)&D_800ABF48;
            s16 *h;
            s32 i;
            s32 j;

            for (i = 5; i != 0; i--) {
                *dst++ = *src++;
            }
            h = D_800ABF48.m[0];
            for (j = 9; j != 0; j--) {
                *h >>= 1;
                h++;
            }
            D_800ABF48.t[0] <<= 2;
            D_8019D4EC = 2;
            ret = 2;
            D_800ABF48.t[1] <<= 2;
            D_800ABF48.t[2] <<= 2;
        }
    } else {
        if (ramp->flags != 0) {
            func_80062C00(ramp);
        }
        ang.vx = rot->vx;
        ang.vz = rot->vz;
        ang.vy = 0x800 - rot->vy;
        func_8002A224(&ang, &D_800ABF48);
        func_80029444((MATRIX *)mat, &D_800ABF48, &m);
        func_80029B54(&m);
        if (rel.vx > 0x1000 || rel.vy > 0x1000 || rel.vz > 0x1000 || rel.vx < -0x1000 || rel.vy < -0x1000
            || rel.vz < -0x1000) {
            if (mat->fog != 0) {
                u32 f = mat->fog * 2;

                func_80028CD4(f >> 4, f >> 2, 160);
            }
            D_8019D4F0.depthCue = mat->fog;
            func_80029444(&D_8019D4F0.viewQ, &D_800ABF48, &D_800ABF48);
            ret = 1;
            D_8019D4EC = 0;
        } else {
            if (mat->fog != 0) {
                u32 f = mat->fog * 2;

                func_80028CD4(f >> 2, f, 160);
            }
            D_8019D4F0.depthCue = mat->fog;
            func_80029444(&D_8019D4F0.view, &D_800ABF48, &D_800ABF48);
            ret = 1;
            D_8019D4EC = 2;
            D_800ABF48.t[0] <<= 2;
            D_800ABF48.t[1] <<= 2;
            D_800ABF48.t[2] <<= 2;
        }
    }
    if (t[5] != 0) {
        lights = func_8006CF88(pos, rxz, ry);
        if (func_8005A498(model, tmd, part, a5, a6, a7, a8, a9) != 0) {
            if (lights == 0) {
                func_8005E6EC(*model, (ModelInfo *)t, d, ramp->flags, mask, 0);
            } else {
                func_8006AE3C(*model, (ModelInfo *)t, d, lights, ramp->flags, mask, 0);
            }
        }
    } else {
        lights = func_8006CF88(pos, rxz, ry);
        func_80029B24(&D_800ABF48);
        func_80029BB4(&D_800ABF48);
        D_8019D4F0.vtxSrc = *((SVECTOR **)D_8019D4F0.tmd + 3 + part * 8 - part);
        if (lights == 0) {
            if (ramp->flags == 0) {
                func_8005DC64((u16)part, d, mask & (1 << part));
            } else {
                func_8005ED90((u16)part, d, ramp->flags, mask & (1 << part));
            }
        } else {
            func_8006A0BC((u16)part, d, lights, ramp->flags, mask & (1 << part));
        }
    }
    return ret;
}

/* Draws a TMD object unlit in one colour (FDAT_203's func_8005D15C). */
void func_80063250(s32 idx, CVECTOR *col, s32 otOfs) {
    u32 *pkt;
    ProjVtx *v0;
    ProjVtx *v1;
    ProjVtx *v2;
    ProjVtx *v3;
    s32 otz;
    u8 *prim;
    u8 *vbase;
    RenderScratchC *sp = (RenderScratchC *)0x1F800000;

    sp->col = *col;
    sp->near = 0;
    sp->shift3 = D_8019D4EC + 15;
    sp->shift4 = D_8019D4EC + 3;
    sp->ot = D_8019D4F0.ot + otOfs;
    vbase = (u8 *)D_8019D4F0.vtx;
    sp->obj = (TmdObj *)(D_8019D4F0.tmd + (idx * 32 + 0xC) - idx * 4);
    func_8005DB90(sp->obj->nvert + sp->obj->nextra);
    sp->nprim = sp->obj->nprim + (sp->obj->unkE & 0x1FF);
    pkt = sp->obj->prim;
    sp->prim = (u8 *)D_8019D4F0.draw->unk8;
    sp->primEnd = D_8019D4F0.draw->unk4;
    if ((u32)sp->primEnd < (u32)(sp->prim + sp->nprim * 4 + sp->nprim * 16 + sp->nprim * 32)) {
        return;
    }
    while (sp->nprim-- != 0) {
        sp->hdr.word = *pkt++;
        switch (sp->hdr.b.mode & 0xFC) {
        case 0xA4: {
            PktUT3 *k = (PktUT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&FT3P->x0 = v0->sxy;
            *(u32 *)&FT3P->x1 = v1->sxy;
            *(u32 *)&FT3P->x2 = v2->sxy;
            *(u32 *)&FT3P->r0 = *(u32 *)&sp->col;
            *(u32 *)&FT3P->u0 = k->uv0;
            *(u32 *)&FT3P->u1 = k->uv1;
            *(u16 *)&FT3P->u2 = k->uv2;
            setlen(prim, 7);
            FT3P->code = sp->hdr.b.mode & 0x7F;
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            break;
        }
        case 0xAC: {
            PktUT4 *k = (PktUT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            v3 = (ProjVtx *)(vbase + k->v[3]);
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->r0 = *(u32 *)&sp->col;
            *(u32 *)&FT4P->u0 = k->uv0;
            *(u32 *)&FT4P->u1 = k->uv1;
            *(u16 *)&FT4P->u2 = k->uv2;
            *(u16 *)&FT4P->u3 = k->uv3;
            setlen(prim, 9);
            FT4P->code = sp->hdr.b.mode & 0x7F;
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            break;
        }
        }
        pkt += sp->hdr.b.ilen;
    }
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* AC1 fdat202 func_8005DB10 */
void func_800635D4(s32 tmd, s32 part, SVECTOR *pos, SVECTOR *rot, s32 a4, s32 a5, s32 a6, s32 a7) {
    MRender *r = &D_8019D4F0;
    SVECTOR rel;
    SVECTOR ang;
    MATRIX m;
    VECTOR v;
    s32 d;
    s16 w;
    u8 *t;

    d = a6;
    w = r->view.t[0];
    rel.vx = pos->vx - w;
    w = r->view.t[1];
    rel.vy = pos->vy - w;
    w = r->view.t[2];
    rel.vz = pos->vz - w;
    if (rel.vy <= 0) {
        d = a7;
    }
    t = r->files[tmd];
    r->tmd = t + ((s32 *)t)[2];
    func_80029904(&r->view, &rel, (VECTOR *)D_800ABF48.t);
    ang.vx = rot->vx;
    ang.vz = rot->vz;
    ang.vy = 0x800 - rot->vy;
    func_8002A224(&ang, &D_800ABF48);
    func_800149FC(&D_800ABF48, a4);
    func_80029444(&r->viewQ, &D_800ABF48, &D_800ABF48);
    D_8019D4EC = 0;
    func_80029B24(&D_800ABF48);
    func_80029BB4(&D_800ABF48);
    r->vtxSrc = *((SVECTOR **)r->tmd + 3 + part * 8 - part);
    func_80063250(part, (CVECTOR *)a5, d);
}

/* Sets up the matrices for a model drawn at a world position, or (flag) only a new position under the old
   rotation: the rotation under the view's, at a quarter scale when the object is within 0x1000 of the camera,
   the scale's shift kept in D_8019D4EC; then draws it (a4, func_8005D874) with the depth by which side of the
   camera's height it is on. */
void func_80063728(s8 flag, u16 tmd, SVECTOR *pos, SVECTOR *rot, s32 a4, s32 a5, s32 a6) {
    SVECTOR rel;
    SVECTOR ang;
    VECTOR unused;
    s32 d;
    s16 w;
    u8 *t;

    d = a5;
    w = D_8019D4F0.view.t[0];
    rel.vx = pos->vx - w;
    w = D_8019D4F0.view.t[1];
    rel.vy = pos->vy - w;
    w = D_8019D4F0.view.t[2];
    rel.vz = pos->vz - w;
    if (rel.vy <= 0) {
        d = a6;
    }
    t = D_8019D4F0.files[tmd];
    if (flag == 0) {
        D_8019D4F0.tmd = t + ((s32 *)t)[2];
        func_80029904(&D_8019D4F0.view, &rel, (VECTOR *)D_800ABF48.t);
        ang.vx = rot->vx;
        ang.vz = rot->vz;
        ang.vy = 0x800 - rot->vy;
        func_8002A224(&ang, &D_800ABF48);
        if (rel.vx > 0x1000 || rel.vy > 0x1000 || rel.vz > 0x1000 || rel.vx < -0x1000 || rel.vy < -0x1000
            || rel.vz < -0x1000) {
            func_80029444(&D_8019D4F0.viewQ, &D_800ABF48, &D_800ABF48);
            D_8019D4EC = 0;
        } else {
            func_80029444(&D_8019D4F0.view, &D_800ABF48, &D_800ABF48);
            D_8019D4EC = 2;
            D_800ABF48.t[0] <<= D_8019D4EC;
            D_800ABF48.t[1] <<= 2;
            D_800ABF48.t[2] <<= 2;
        }
    } else {
        func_80029904(&D_8019D4F0.view, &rel, (VECTOR *)D_800ABF48.t);
        D_800ABF48.t[0] <<= D_8019D4EC;
        D_800ABF48.t[1] <<= D_8019D4EC;
        D_800ABF48.t[2] <<= D_8019D4EC;
    }
    if (a4 != 0) {
        func_8005D874((ModelInst *)a4, (ModelInfo *)t, d);
    }
}

/* AC1 fdat202 func_8005DEC4 */
void func_80063948(u16 tmd, SVECTOR *pos, SVECTOR *rot, ModelInst *model, ColorRampSrc *ramp, s32 extra, s32 area, s32 a7, s32 a8,
                   s32 rxz, s32 ry) {
    SVECTOR rel;
    SVECTOR ang;
    VECTOR unused;
    MATRIX m;
    s32 d;
    s16 w;
    AreaB *ab;
    u8 *t;
    Material *mat;
    s32 base;
    s32 lights;

    d = a7;
    w = D_8019D4F0.view.t[0];
    rel.vx = pos->vx - w;
    w = D_8019D4F0.view.t[1];
    rel.vy = pos->vy - w;
    w = D_8019D4F0.view.t[2];
    rel.vz = pos->vz - w;
    if (rel.vy <= 0) {
        d = a8;
    }
    ab = &((AreaB *)D_801B8DB8)[area];
    mat = &D_8019D4F0.areas[ab->mat];
    t = D_8019D4F0.files[tmd];
    D_8019D4F0.tmd = t + ((s32 *)t)[2];
    func_80029B84((MATRIX *)mat->color);
    func_80029CE4(mat->back[0], mat->back[1], mat->back[2]);
    func_80029904(&D_8019D4F0.view, &rel, (VECTOR *)D_800ABF48.t);
    if (ramp->flags != 0) {
        func_80062C00(ramp);
    }
    ang.vx = rot->vx;
    ang.vz = rot->vz;
    ang.vy = 0x800 - rot->vy;
    func_8002A224(&ang, &D_800ABF48);
    func_80029444((MATRIX *)mat, &D_800ABF48, &m);
    func_80029B54(&m);
    if (rel.vx > 0x1000 || rel.vy > 0x1000 || rel.vz > 0x1000 || rel.vx < -0x1000 || rel.vy < -0x1000
        || rel.vz < -0x1000) {
        if (mat->fog != 0) {
            u32 f = mat->fog * 2;

            func_80028CD4(f >> 4, f >> 2, 160);
        }
        D_8019D4F0.depthCue = mat->fog;
        func_80029444(&D_8019D4F0.viewQ, &D_800ABF48, &D_800ABF48);
        D_8019D4EC = 0;
        if (((s32 *)D_8019D4F0.tmd)[1] & 2) {
            if (((s32 *)D_8019D4F0.tmd)[1] & 1) {
                base = ((s32 *)D_8019D4F0.tmd)[0] * 2;
            } else {
                base = ((s32 *)D_8019D4F0.tmd)[0];
            }
        } else {
            base = 0;
        }
    } else {
        if (mat->fog != 0) {
            u32 f = mat->fog * 2;

            func_80028CD4(f >> 2, f, 160);
        }
        D_8019D4F0.depthCue = mat->fog;
        func_80029444(&D_8019D4F0.view, &D_800ABF48, &D_800ABF48);
        base = 0;
        D_8019D4EC = 2;
        D_800ABF48.t[0] <<= 2;
        D_800ABF48.t[1] <<= 2;
        D_800ABF48.t[2] <<= 2;
    }
    lights = func_8006CF88(pos, rxz, ry);
    if (lights == 0) {
        func_8005E6EC(model, (ModelInfo *)t, d, ramp->flags, extra, base);
    } else {
        func_8006AE3C(model, (ModelInfo *)t, d, lights, ramp->flags, extra, base);
    }
}

/* AC1 fdat202 func_8005E22C (MulMatrix0 into m; the render global's TMD files) */
void func_80063CA4(u16 tmd, SVECTOR *rot, Material *mat) {
    MATRIX m;
    u8 *t;

    func_80013FD8(rot, &m);
    func_80029444(&D_8019D4F0.view, &m, &m);
    func_80029B24(&m);
    m.t[0] = 0;
    m.t[1] = 0x1F4;
    m.t[2] = 0;
    func_80029BB4(&m);
    func_80029B84((MATRIX *)mat->color);
    func_80029CE4(mat->back[0], mat->back[1], mat->back[2]);
    func_80029B54(mat);
    t = D_8019D4F0.files[tmd];
    D_8019D4F0.tmd = t + ((s32 *)t)[2];
    D_8019D4F0.vtxSrc = ((SVECTOR **)D_8019D4F0.tmd)[3];
    func_800601BC(0, 0x1F00);
}

/* AC1 fdat202 func_8005E300: sets up the GTE for TMD file tmd at pos (the camera's matrix with doubled
   rotation, mat's lights) and draws it with func_800601BC. */
void func_80063D74(u16 tmd, SVECTOR *pos, Material *mat) {
    MATRIX rm;
    VECTOR v;
    s32 flag[1];
    u16 *s;
    s16 *d;
    s32 i;

    func_80029B24(&D_8019D4F0.view);
    func_80029BB4((MATRIX *)((u8 *)&D_8019D4F0.viewTrans - 0x14));
    func_80029F64(pos, &v, flag);
    v.vx >>= 2;
    v.vy >>= 2;
    v.vz >>= 2;
    func_80029BB4((MATRIX *)((u8 *)&v - 0x14));
    s = (u16 *)D_8019D4F0.view.m[0];
    d = rm.m[0];
    i = 9;
    do {
        *d++ = *s++ * 2;
    } while (--i != 0);
    func_80029B24(&rm);
    func_80029B84((MATRIX *)mat->color);
    func_80029CE4(mat->back[0], mat->back[1], mat->back[2]);
    func_80029B54(mat);
    D_8019D4F0.tmd = D_8019D4F0.files[tmd] + ((s32 *)D_8019D4F0.files[tmd])[2];
    D_8019D4F0.vtxSrc = ((SVECTOR **)D_8019D4F0.tmd)[3];
    func_800601BC(0, 0x1E00);
}

/* AC1 fdat202 func_8005E604 */
void func_80063E94(s32 x0, s32 y0, s32 x1, s32 y1, CVECTOR *c0, CVECTOR *c1, CVECTOR *c2, CVECTOR *c3, s32 z,
                   s32 abr) {
    POLY_G4 *p;
    DR_MODE *dm;
    u32 *ot;

    p = (POLY_G4 *)D_8019D4F0.draw->unk8;
    ot = D_8019D4F0.ot + z;
    D_8019D4F0.draw->unk8 = (s32)p + sizeof(POLY_G4);
    if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
        return;
    }
    *(u32 *)&p->r0 = *(u32 *)c0;
    *(u32 *)&p->r1 = *(u32 *)c1;
    *(u32 *)&p->r2 = *(u32 *)c2;
    *(u32 *)&p->r3 = *(u32 *)c3;
    p->x0 = p->x2 = x0;
    p->x1 = p->x3 = x1;
    p->y0 = p->y1 = y0;
    p->y2 = p->y3 = y1;
    setlen(p, 8);
    setcode(p, 0x38);
    if (abr != -1) {
        setcode(p, 0x3A);
    }
    addPrim(ot, p);
    if (abr == -1) {
        return;
    }
    dm = (DR_MODE *)D_8019D4F0.draw->unk8;
    D_8019D4F0.draw->unk8 = (s32)dm + sizeof(DR_MODE);
    if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
        return;
    }
    func_8002D384(dm, 0, 0, (abr & 3) << 5, NULL);
    addPrim(ot, dm);
}

/* AC1 fdat202 func_8005E7D8 */
void func_80064058(s32 x0, s32 y0, s32 x1, s32 y1, CVECTOR *col, s32 z, s32 abr) {
    POLY_F4 *p;
    DR_MODE *dm;
    u32 *ot;

    p = (POLY_F4 *)D_8019D4F0.draw->unk8;
    ot = D_8019D4F0.ot + z;
    D_8019D4F0.draw->unk8 = (s32)p + sizeof(POLY_F4);
    if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
        return;
    }
    *(u32 *)&p->r0 = *(u32 *)col;
    p->x0 = p->x2 = x0;
    p->x1 = p->x3 = x1;
    p->y0 = p->y1 = y0;
    p->y2 = p->y3 = y1;
    setlen(p, 5);
    setcode(p, 0x28);
    if (abr != -1) {
        setcode(p, 0x2A);
    }
    addPrim(ot, p);
    if (abr == -1) {
        return;
    }
    dm = (DR_MODE *)D_8019D4F0.draw->unk8;
    D_8019D4F0.draw->unk8 = (s32)dm + sizeof(DR_MODE);
    if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
        return;
    }
    func_8002D384(dm, 0, 0, (abr & 3) << 5, NULL);
    addPrim(ot, dm);
}

/* AC1 fdat202 func_8005E97C */
u8 *func_800641E0(u8 *s, CVECTOR *c) {
    c->r = *s++;
    c->g = *s++;
    c->b = *s++;
    return s;
}

/* AC1 fdat204 func_8005D954 */
void func_8006420C(s16 *pos, SprTex *t, CVECTOR *col, s32 z, s32 flags, s32 w, s32 h) {
    POLY_FT4 *p;
    u32 *ot;

    ot = D_8019D4F0.ot + z;
    p = (POLY_FT4 *)D_8019D4F0.draw->unk8;
    D_8019D4F0.draw->unk8 = (s32)p + sizeof(POLY_FT4);
    if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
        return;
    }
    *(u32 *)&p->r0 = *(u32 *)col;
    p->clut = t->clut;
    p->tpage = t->tpage;
    p->x0 = pos[0];
    p->y0 = pos[1];
    p->x1 = pos[0] + w;
    p->y1 = pos[1];
    p->x2 = pos[0];
    p->y2 = pos[1] + h;
    p->x3 = pos[0] + w;
    p->y3 = pos[1] + h;
    p->u0 = t->u;
    p->v0 = t->v;
    p->u1 = t->u + t->w;
    p->v1 = t->v;
    p->u2 = t->u;
    p->v2 = t->v + t->h;
    p->u3 = t->u + t->w;
    p->v3 = t->v + t->h;
    setlen(p, 9);
    setcode(p, flags | 0x2C);
    addPrim(ot, p);
}

/* AC1 fdat202 func_8005EB50 (fdat209 func_80063648 on the full screen: 320 by 240, the projection's
   distance 320, the horizon 0x7A below the centre line): paints the sky behind everything. */
void func_800643B8(s32 arg0, u8 flags, u8 *colors) {
    VECTOR out;
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    s16 pos[2];
    s32 y;
    s32 horizon;
    s32 h;
    SprTex *t;
    s32 g;
    u8 *row;
    s32 frac;
    s32 ang;
    s32 k;
    s16 *p;
    CVECTOR *col;

    colors = func_800641E0(colors, &c0);
    colors = func_800641E0(colors, &c1);
    func_800641E0(colors, &c2);
    arg0 >>= 9;
    func_80029904(&D_8019D4F0.mats[9], &D_8009241C, &out);
    if (out.vz < 0x400) {
        y = -0x100;
        if (out.vy > 0) {
            y = 0x100;
        }
    } else {
        y = (out.vy * 320) / out.vz;
    }
    k = y + 0x7A;
    horizon = k + arg0;
    y = horizon;
    if (flags & 2) {
        if (flags & 8) {
            h = 0x40;
            t = &D_80092430;
            y = horizon - 0x3F;
        } else {
            h = 0x20;
            t = &D_80092424;
        }
    }
    g = y - 0x180;
    if (g > 0 && (flags & 1)) {
        if (g >= 0x200) {
            g = 0x1FF;
        }
        func_80064058(0, 0, 0x140, g, &c0, 0x1FFF, -1);
    }
    if (horizon > 0) {
        if (horizon - h < 0xF0 && (flags & 2)) {
            pos[1] = horizon - h;
            ang = func_8002A4B4(D_8019D4F0.cam.ang.vx - D_8019D4F0.cam.pos.vx,
                         D_8019D4F0.cam.ang.vz - D_8019D4F0.cam.pos.vz) >> 1;
            frac = ang & 0x1FF;
            row = &D_80092440[frac >> 7];
            frac = ang & 0x7F;
            pos[0] = 0;
            t->u = frac;
            t->w = -0x80 - frac;
            t->v = *row++;
            p = pos;
            col = &D_8009243C;
            func_8006420C(p, t, col, 0x1FFF, 0, t->w, h);
            pos[0] += t->w;
            t->u = 0;
            t->w = 0x80;
            t->v = *row;
            func_8006420C(p, t, col, 0x1FFF, 0, t->w, h);
            pos[0] += 0x80;
            row++;
            if (frac < 0x40) {
                t->w = frac + 0x40;
                t->v = *row;
                func_8006420C(p, t, col, 0x1FFF, 0, t->w, h);
            } else {
                t->v = *row++;
                func_8006420C(p, t, col, 0x1FFF, 0, t->w, h);
                pos[0] += 0x80;
                t->w = frac - 0x40;
                t->v = *row;
                func_8006420C(p, t, col, 0x1FFF, 0, t->w, h);
            }
        }
        if (g < 0xF0 && (flags & 1)) {
            if (g < 0) {
                g = 0;
            }
            func_80063E94(0, g, 0x140, y, &c0, &c0, &c1, &c1, 0x1FFF, -1);
        }
    }
    if (horizon < 0xF0 && (flags & 4)) {
        if (horizon < 0) {
            horizon = 0;
        }
        func_80064058(0, horizon, 0x140, 0xF0, &c2, 0x1FFF, -1);
    }
}

/* AC1 fdat204 func_8005DEE4 */
void func_80064794(LineNode *n) {
    LineScratch *sp = (LineScratch *)0x1F800000;
    LineNode *c;
    u8 *prim;
    s32 otz;

    if (sp->reuse == 0) {
        n->sxy = sp->sxyB;
        n->sz = sp->szB;
        gte_ldv0(&n->b);
        gte_rtps();
        gte_stsxy(&sp->sxyB);
        gte_stszotz(&sp->szB);
    } else {
        sp->sxyA = sp->sxyB;
        sp->szA = sp->szB;
        {
            long a = n->sxy;
            long b = n->sz;

            sp->sxyB = a;
            sp->szB = b;
        }
    }
    /* fdat209 halves these depths (0xA1, 8) */
    if (sp->szA < 0x141 || sp->szB < 0x141) {
        if (sp->depth == 0) {
            if (sp->szA >= 16 && sp->szB >= 16) {
                goto draw;
            }
            return;
        }
        sp->depth--;
        c = n + 1;
        c->a = n->a;
        c->b.vx = (n->a.vx + n->b.vx) >> 1;
        c->b.vy = (n->a.vy + n->b.vy) >> 1;
        c->b.vz = (n->a.vz + n->b.vz) >> 1;
        sp->reuse = 0;
        func_80064794(c);
        c->a = c->b;
        c->b = n->b;
        sp->reuse = 1;
        func_80064794(c);
        sp->depth++;
        return;
    }
draw:
    prim = (u8 *)D_8019D4F0.draw->unk8;
    D_8019D4F0.draw->unk8 = (s32)(prim + sizeof(LINE_F2));
    if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
        return;
    }
    ((LINE_F2 *)prim)->xy0 = sp->sxyA;
    ((LINE_F2 *)prim)->xy1 = sp->sxyB;
    *(u32 *)&((LINE_F2 *)prim)->r0 = sp->rgb;
    setlen(prim, 3);
    ((LINE_F2 *)prim)->code = 0x42;
    otz = (sp->szA + sp->szB) >> 2;
    if (otz >= 0) {
        addPrim(sp->ot + otz, prim);
    }
    {
        u8 *dm;

        dm = (u8 *)D_8019D4F0.draw->unk8;
        D_8019D4F0.draw->unk8 = (s32)(dm + sizeof(DR_MODE));
        if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
            return;
        }
        func_8002D384((DR_MODE *)dm, 0, 1, sp->tpage, NULL);
        if (otz >= 0) {
            addPrim(sp->ot + otz, dm);
        }
    }
}

/* As FDAT_202 func_8005F2CC, split at depth 0x141 (fdat209's func_80063D8C halves it). */
void func_80064AFC(SVECTOR *a, SVECTOR *b, SprTex *tex, u32 *rgb) {
    LineScratch *sp = (LineScratch *)0x1F800000;
    u8 *prim;
    s32 otz;
    u32 c;

    if (sp->szA < 0x141 || sp->szB < 0x141) {
        sp->depth = 2;
        c = *rgb;
        sp->node[0].a = *a;
        sp->node[0].b.vx = (a->vx + b->vx) >> 1;
        sp->node[0].b.vy = (a->vy + b->vy) >> 1;
        sp->node[0].b.vz = (a->vz + b->vz) >> 1;
        sp->tpage = tex->tpage;
        sp->rgb = c;
        sp->reuse = 0;
        func_80064794(&sp->node[0]);
        sp->node[0].a = sp->node[0].b;
        sp->node[0].b = *b;
        sp->reuse = 1;
        func_80064794(&sp->node[0]);
        return;
    }
    prim = (u8 *)D_8019D4F0.draw->unk8;
    D_8019D4F0.draw->unk8 = (s32)(prim + sizeof(LINE_F2));
    if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
        return;
    }
    ((LINE_F2 *)prim)->xy0 = sp->sxyA;
    ((LINE_F2 *)prim)->xy1 = sp->sxyB;
    *(u32 *)&((LINE_F2 *)prim)->r0 = *rgb;
    setlen(prim, 3);
    ((LINE_F2 *)prim)->code = 0x42;
    otz = (sp->szA + sp->szB) >> 2;
    if (otz >= 0) {
        addPrim(sp->ot + otz, prim);
    }
    {
        u8 *dm;

        dm = (u8 *)D_8019D4F0.draw->unk8;
        D_8019D4F0.draw->unk8 = (s32)(dm + sizeof(DR_MODE));
        if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
            return;
        }
        func_8002D384((DR_MODE *)dm, 0, 1, tex->tpage, NULL);
        if (otz >= 0) {
            addPrim(sp->ot + otz, dm);
        }
    }
}

/* AC1 fdat204 func_8005E588 (fdat209 func_80064054 at full distance: split at 0x141, stop at 16, width * 80) */
void func_80064DC4(LineNode *n) {
    LineScratch *sp = (LineScratch *)0x1F800000;
    LineNode *c;
    u8 *prim;
    s32 dx;
    s32 dy;
    s32 len;
    s32 px;
    s32 py;
    s32 qx;
    s32 qy;
    s32 rx;
    s32 ry;
    s32 sx;
    s32 sy;
    s32 otz;

    if (sp->reuse == 0) {
        n->sxy = sp->sxyB;
        n->sz = sp->szB;
        gte_ldv0(&n->b);
        gte_rtps();
        gte_stsxy(&sp->sxyB);
        gte_stszotz(&sp->szB);
    } else {
        sp->sxyA = sp->sxyB;
        sp->szA = sp->szB;
        {
            long a = n->sxy;
            long b = n->sz;

            sp->sxyB = a;
            sp->szB = b;
        }
    }
    if (sp->szA < 0x141 || sp->szB < 0x141) {
        if (sp->depth == 0) {
            if (sp->szA >= 16 && sp->szB >= 16) {
                goto draw;
            }
            return;
        }
        sp->depth--;
        c = n + 1;
        c->a = n->a;
        c->b.vx = (n->a.vx + n->b.vx) >> 1;
        c->b.vy = (n->a.vy + n->b.vy) >> 1;
        c->b.vz = (n->a.vz + n->b.vz) >> 1;
        c->ca = n->ca;
        c->cb = (n->ca + n->cb) >> 1;
        sp->reuse = 0;
        func_80064DC4(c);
        c->a = c->b;
        c->b = n->b;
        c->ca = c->cb;
        c->cb = n->cb;
        sp->reuse = 1;
        func_80064DC4(c);
        sp->depth++;
        return;
    }
draw:
    dx = (s16)SXY_X(sp->sxyB) - (s16)SXY_X(sp->sxyA);
    dy = (s16)SXY_Y(sp->sxyB) - (s16)SXY_Y(sp->sxyA);
    len = func_80028E74(dx * dx + dy * dy);
    if (len == 0) {
        len = 1;
    }
    prim = (u8 *)D_8019D4F0.draw->unk8;
    D_8019D4F0.draw->unk8 = (s32)(prim + sizeof(POLY_FT4));
    if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
        return;
    }
    if (sp->prev == NULL) {
        px = (dx * (((s16)sp->width * 80) / sp->szA)) / len;
        py = (dy * (((s16)sp->width * 80) / sp->szA)) / len;
        if (px > 0) {
            qx = px - 1;
        } else {
            qx = px;
            if (qx < 0) {
                qx++;
            }
        }
        if (py <= 0) {
            if (py < 0) {
                qy = py + 1;
            } else {
                qy = py;
            }
        } else {
            qy = py - 1;
        }
        FT4P->x0 = SXY_X(sp->sxyA) - qy;
        FT4P->y0 = SXY_Y(sp->sxyA) + px;
        FT4P->x1 = SXY_X(sp->sxyA) + py;
        FT4P->y1 = SXY_Y(sp->sxyA) - qx;
    } else {
        *(u32 *)&FT4P->x0 = *(u32 *)&((POLY_FT4 *)sp->prev)->x2;
        *(u32 *)&FT4P->x1 = *(u32 *)&((POLY_FT4 *)sp->prev)->x3;
    }
    px = (dx * (((s16)sp->width * 80) / sp->szB)) / len;
    ry = (dy * (((s16)sp->width * 80) / sp->szB)) / len;
    sp->prev = prim;
    if (px <= 0) {
        qx = px;
        if (qx < 0) {
            qx++;
        }
    } else {
        qx = px - 1;
    }
    if (ry <= 0) {
        if (ry < 0) {
            sy = ry + 1;
        } else {
            sy = ry;
        }
    } else {
        sy = ry - 1;
    }
    FT4P->x2 = SXY_X(sp->sxyB) - sy;
    FT4P->y2 = SXY_Y(sp->sxyB) + px;
    FT4P->x3 = SXY_X(sp->sxyB) + ry;
    FT4P->y3 = SXY_Y(sp->sxyB) - qx;
    *(u32 *)&FT4P->r0 = *(s32 *)&sp->rgb;
    FT4P->clut = sp->clut;
    FT4P->tpage = sp->tpage;
    FT4P->u0 = FT4P->u2 = sp->u0;
    FT4P->u1 = FT4P->u3 = sp->u1;
    FT4P->v0 = FT4P->v1 = n->ca;
    FT4P->v2 = FT4P->v3 = n->cb;
    setlen(prim, 9);
    FT4P->code = 0x2E;
    otz = (sp->szA + sp->szB) >> 2;
    if (otz >= 0) {
        addPrim(sp->ot + otz, prim);
    }
}

/*
 * FDAT_202 func_8005FB90 (fdat209 func_800645D8 at full distance: split depth 0x141, width * 80). Draws a textured beam
 * from a to b, width at z = 40 given by width (0 also draws func_80064AFC's
 * thin line). Near beams go through func_80064DC4 split in two levels (texture v runs down the
 * rectangle's height); far ones are one quad, at least a pixel wide. Sorted at OT depth 100 when
 * above the camera, else 120.
 */
void func_80065348(SVECTOR *a, SVECTOR *b, SprTex *tex, u32 *rgb, s32 width) {
    LineScratch *sp = (LineScratch *)0x1F800000;
    u8 *prim;
    s32 dx;
    s32 dy;
    s32 len;
    s32 px;
    s32 py;
    s32 qx;
    s32 qy;
    s32 rx;
    s32 ry;
    s32 sx;
    s32 sy;
    s32 otz;

    if (((a->vy + b->vy) >> 1) <= D_8019D4F0.view.t[1]) {
        sp->ot = D_8019D4F0.ot + 120;
    } else {
        sp->ot = D_8019D4F0.ot + 100;
    }
    gte_ldv0(a);
    gte_rtps();
    gte_stsxy(&sp->sxyA);
    gte_stszotz(&sp->szA);
    gte_ldv0(b);
    gte_rtps();
    gte_stsxy(&sp->sxyB);
    gte_stszotz(&sp->szB);
    if (sp->szA == 0 && sp->szB == 0) {
        return;
    }
    if (width == 0) {
        func_80064AFC(a, b, tex, rgb);
    }
    if (sp->szA < 0x141 || sp->szB < 0x141) {
        sp->prev = NULL;
        sp->depth = 2;
        sp->width = width;
        sp->clut = tex->clut;
        sp->tpage = tex->tpage;
        sp->u0 = tex->u;
        sp->u1 = tex->u + tex->w;
        sp->node[0].ca = tex->v;
        sp->node[0].cb = tex->v + (tex->h >> 1);
        *(s32 *)&sp->rgb = *rgb;
        sp->node[0].a = *a;
        sp->node[0].b.vx = (a->vx + b->vx) >> 1;
        sp->node[0].b.vy = (a->vy + b->vy) >> 1;
        sp->node[0].b.vz = (a->vz + b->vz) >> 1;
        sp->reuse = 0;
        func_80064DC4(&sp->node[0]);
        sp->node[0].ca = sp->node[0].cb;
        sp->node[0].cb = tex->v + tex->h;
        sp->node[0].a = sp->node[0].b;
        sp->node[0].b = *b;
        sp->reuse = 1;
        func_80064DC4(&sp->node[0]);
        return;
    }
    dx = (s16)SXY_X(sp->sxyB) - (s16)SXY_X(sp->sxyA);
    dy = (s16)SXY_Y(sp->sxyB) - (s16)SXY_Y(sp->sxyA);
    len = func_80028E74(dx * dx + dy * dy);
    if (len == 0) {
        len = 1;
    }
    px = (dx * ((width * 80) / sp->szA)) / len;
    py = (dy * ((width * 80) / sp->szA)) / len;
    if (px == 0 && py == 0) {
        if (ABS(dx) > ABS(dy)) {
            if (dx >= 0) {
                px = 1;
            } else {
                px = -1;
            }
        } else {
            if (dy >= 0) {
                py = 1;
            } else {
                py = -1;
            }
        }
    }
    if (px > 0) {
        qx = px - 1;
    } else {
        qx = px;
        if (qx < 0) {
            qx++;
        }
    }
    if (py <= 0) {
        if (py < 0) {
            qy = py + 1;
        } else {
            qy = py;
        }
    } else {
        qy = py - 1;
    }
    rx = (dx * ((width * 80) / sp->szB)) / len;
    ry = (dy * ((width * 80) / sp->szB)) / len;
    if (rx == 0 && ry == 0) {
        if (ABS(dx) > ABS(dy)) {
            if (dx >= 0) {
                rx = 1;
            } else {
                rx = -1;
            }
        } else {
            if (dy >= 0) {
                ry = 1;
            } else {
                ry = -1;
            }
        }
    }
    if (rx > 0) {
        sx = rx - 1;
    } else {
        sx = rx;
        if (sx < 0) {
            sx++;
        }
    }
    if (ry <= 0) {
        if (ry < 0) {
            sy = ry + 1;
        } else {
            sy = ry;
        }
    } else {
        sy = ry - 1;
    }
    prim = (u8 *)D_8019D4F0.draw->unk8;
    D_8019D4F0.draw->unk8 = (s32)(prim + sizeof(POLY_FT4));
    if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
        return;
    }
    FT4P->x0 = SXY_X(sp->sxyA) - qy;
    FT4P->y0 = SXY_Y(sp->sxyA) + px;
    FT4P->x1 = SXY_X(sp->sxyA) + py;
    FT4P->y1 = SXY_Y(sp->sxyA) - qx;
    FT4P->x2 = SXY_X(sp->sxyB) - sy;
    FT4P->y2 = SXY_Y(sp->sxyB) + rx;
    FT4P->x3 = SXY_X(sp->sxyB) + ry;
    FT4P->y3 = SXY_Y(sp->sxyB) - sx;
    *(u32 *)&FT4P->r0 = *rgb;
    FT4P->clut = tex->clut;
    FT4P->tpage = tex->tpage;
    FT4P->u0 = tex->u;
    FT4P->v0 = tex->v;
    FT4P->u1 = tex->u + tex->w;
    FT4P->v1 = tex->v;
    FT4P->u2 = tex->u;
    FT4P->v2 = tex->v + tex->h;
    FT4P->u3 = tex->u + tex->w;
    FT4P->v3 = tex->v + tex->h;
    setlen(prim, 9);
    FT4P->code = 0x2E;
    otz = (sp->szA + sp->szB) >> 2;
    if (otz >= 0) {
        addPrim(sp->ot + otz, prim);
    }
}

void func_800659D8(SVECTOR *pos, SprTex *tex, u32 *rgb, u32 size, s32 otOfs) {
    QuadScratch *sp = (QuadScratch *)0x1F800000;
    u8 *prim;
    s32 w;
    s32 h;
    s32 otz;

    sp->ot = D_8019D4F0.ot + otOfs;
    gte_ldv0(pos);
    gte_rtps();
    gte_stsxy(&sp->sx);
    gte_stszotz(&sp->sz);
    if (sp->sz == 0) {
        return;
    }
    if (size & 0x800) {
        w = (s32)((size & 0x7FF) * 80) / sp->sz;
        h = w >> 1;
    } else {
        h = (s32)(size * 80) / sp->sz;
        w = h;
    }
    prim = (u8 *)D_8019D4F0.draw->unk8;
    D_8019D4F0.draw->unk8 = (s32)(prim + sizeof(POLY_FT4));
    if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
        return;
    }
    FT4P->x0 = sp->sx - w;
    FT4P->y0 = sp->sy - h;
    FT4P->x1 = sp->sx + w;
    FT4P->y1 = sp->sy - h;
    FT4P->x2 = sp->sx - w;
    FT4P->y2 = sp->sy + h;
    FT4P->x3 = sp->sx + w;
    FT4P->y3 = sp->sy + h;
    *(u32 *)&FT4P->r0 = *rgb;
    FT4P->clut = tex->clut;
    FT4P->tpage = tex->tpage;
    FT4P->u0 = tex->u;
    FT4P->v0 = tex->v;
    FT4P->u1 = tex->u + tex->w;
    FT4P->v1 = tex->v;
    FT4P->u2 = tex->u;
    FT4P->v2 = tex->v + tex->h;
    FT4P->u3 = tex->u + tex->w;
    FT4P->v3 = tex->v + tex->h;
    setlen(prim, 9);
    FT4P->code = 0x2E;
    otz = sp->sz >> 1;
    if (otz < 0) {
        return;
    }
    addPrim(sp->ot + otz, prim);
}

/* AC1 fdat204 func_8005F464 */
void func_80065C54(SVECTOR *pos, SprTex *tex, s32 w, s32 h, s32 otOfs) {
    BoardScratch *sp = (BoardScratch *)0x1F800000;
    u8 *prim;
    s32 otz;

    sp->ot = D_8019D4F0.ot + otOfs;
    func_80029F64(pos, &sp->t, &sp->flag);
    func_80029BB4((MATRIX *)((u8 *)&sp->t - 0x14));
    func_80029B24(&D_8019D4F0.mats[8]);
    prim = (u8 *)D_8019D4F0.draw->unk8;
    D_8019D4F0.draw->unk8 = (s32)(prim + sizeof(POLY_FT4));
    if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
        return;
    }
    sp->c[0].vx = sp->c[2].vx = -w;
    sp->c[1].vx = sp->c[3].vx = w;
    sp->c[0].vy = sp->c[1].vy = -h;
    sp->c[0].vz = sp->c[1].vz = sp->c[2].vz = sp->c[3].vz = 0;
    sp->c[2].vy = sp->c[3].vy = 0;
    gte_ldv3(&sp->c[0], &sp->c[1], &sp->c[2]);
    gte_rtpt();
    FT4P->u0 = tex->u;
    FT4P->v0 = tex->v;
    FT4P->u1 = tex->u + tex->w;
    FT4P->v1 = tex->v;
    FT4P->u2 = tex->u;
    FT4P->v2 = tex->v + tex->h;
    FT4P->u3 = tex->u + tex->w;
    FT4P->v3 = tex->v + tex->h;
    gte_stszotz(&otz);
    if (otz != 0) {
        gte_stsxy3(&FT4P->x0, &FT4P->x1, &FT4P->x2);
        gte_ldv0(&sp->c[3]);
        gte_rtps();
        *(u32 *)&FT4P->r0 = tex->rgb;
        FT4P->clut = tex->clut;
        FT4P->tpage = tex->tpage;
        gte_stsxy(&FT4P->x3);
        setlen(prim, 9);
        FT4P->code = 0x2E;
        otz >>= 1;
        if (otz >= 0) {
            addPrim(sp->ot + otz, prim);
        }
    } else {
        D_8019D4F0.draw->unk8 -= sizeof(POLY_FT4);
    }
}

/* AC1 fdat202 func_800607C4 */
long func_80065F1C(SVECTOR *v0, long *sxy) {
    long otz;

    gte_ldv0(v0);
    gte_rtps();
    gte_stsxy(sxy);
    gte_stszotz(&otz);
    return otz;
}

/* Draws a flat textured square (or, with tex->tri set, a triangle) of half-size s at pos, turned by rot under
   the camera's view matrix (MulMatrix0 into itself), in mid-grey at OT depth 100 + z / 2. */
void func_80065F54(SVECTOR *pos, SVECTOR *rot, FaceTex *tex, s32 s) {
    FaceScratch *sp = (FaceScratch *)0x1F800000;
    s32 otz;

    sp->ot = D_8019D4F0.ot + 100;
    gte_ldv0(pos);
    gte_rtv0tr();
    gte_stlvnl(sp->m.t);
    func_8002A224(rot, &sp->m);
    func_80029444(&D_8019D4F0.view, &sp->m, &sp->m);
    func_80029B24(&sp->m);
    func_80029BB4(&sp->m);
    if (tex->tri == 0) {
        u8 *prim;

        prim = (u8 *)D_8019D4F0.draw->unk8;
        D_8019D4F0.draw->unk8 = (s32)(prim + sizeof(POLY_FT4));
        if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
            return;
        }
        *(u32 *)&((POLY_FT4 *)prim)->u0 = tex->uv0;
        *(u32 *)&((POLY_FT4 *)prim)->u1 = tex->uv1;
        *(u16 *)&((POLY_FT4 *)prim)->u2 = tex->uv2;
        *(u16 *)&((POLY_FT4 *)prim)->u3 = tex->uv3;
        *(u32 *)&((POLY_FT4 *)prim)->r0 = 0x808080;
        sp->v.vz = 0;
        sp->v.vx = sp->v.vy = -s;
        otz = func_80065F1C(&sp->v, (long *)&((POLY_FT4 *)prim)->x0) >> 1;
        sp->v.vx = s;
        func_80065F1C(&sp->v, (long *)&((POLY_FT4 *)prim)->x1);
        sp->v.vy = s;
        func_80065F1C(&sp->v, (long *)&((POLY_FT4 *)prim)->x3);
        sp->v.vx = -s;
        func_80065F1C(&sp->v, (long *)&((POLY_FT4 *)prim)->x2);
        setlen(prim, 9);
        ((POLY_FT4 *)prim)->code = 0x2C;
        if (otz >= 0) {
            addPrim(sp->ot + otz, prim);
        }
    } else {
        u8 *prim;

        prim = (u8 *)D_8019D4F0.draw->unk8;
        D_8019D4F0.draw->unk8 = (s32)(prim + sizeof(POLY_FT3));
        if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
            return;
        }
        *(u32 *)&((POLY_FT3 *)prim)->u0 = tex->uv0;
        *(u32 *)&((POLY_FT3 *)prim)->u1 = tex->uv1;
        *(u16 *)&((POLY_FT3 *)prim)->u2 = tex->uv2;
        *(u32 *)&((POLY_FT3 *)prim)->r0 = 0x808080;
        sp->v.vz = 0;
        sp->v.vx = 0;
        sp->v.vy = -s;
        otz = func_80065F1C(&sp->v, (long *)&((POLY_FT3 *)prim)->x0) >> 1;
        sp->v.vx = -s;
        sp->v.vy = s;
        func_80065F1C(&sp->v, (long *)&((POLY_FT3 *)prim)->x1);
        sp->v.vx = s;
        func_80065F1C(&sp->v, (long *)&((POLY_FT3 *)prim)->x2);
        setlen(prim, 7);
        ((POLY_FT3 *)prim)->code = 0x24;
        if (otz >= 0) {
            addPrim(sp->ot + otz, prim);
        }
    }
}

/* A sprite frame as a screen-space quad at pos: flip turns or mirrors its corners' UVs (0-3), rgb
   and arg5 set the colour and code, and it goes into the ordering table at depth. */
void func_80066204(void *pos, SprTex *tex, s32 flip, s32 *rgb, s32 depth, s32 arg5) {
    Vec2s *p = (Vec2s *)pos;
    u8 *prim;
    u32 *ot;

    prim = (u8 *)D_8019D4F0.draw->unk8;
    ot = D_8019D4F0.ot + depth;
    D_8019D4F0.draw->unk8 = (s32)(prim + sizeof(POLY_FT4));
    if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
        return;
    }
    *(u32 *)&FT4P->r0 = *rgb;
    FT4P->clut = tex->clut;
    FT4P->tpage = tex->tpage;
    switch (flip) {
    case 0:
        FT4P->x0 = p->x;
        FT4P->y0 = p->y;
        FT4P->x1 = p->x + tex->w;
        FT4P->y1 = p->y;
        FT4P->x2 = p->x;
        FT4P->y2 = p->y + tex->h;
        FT4P->x3 = p->x + tex->w;
        FT4P->y3 = p->y + tex->h;
        FT4P->u0 = tex->u;
        FT4P->v0 = tex->v;
        FT4P->u1 = tex->u + tex->w;
        FT4P->v1 = tex->v;
        FT4P->u2 = tex->u;
        FT4P->v2 = tex->v + tex->h;
        FT4P->u3 = tex->u + tex->w;
        FT4P->v3 = tex->v + tex->h;
        break;
    case 1:
        FT4P->x0 = p->x;
        FT4P->y0 = p->y;
        FT4P->x1 = p->x + tex->h;
        FT4P->y1 = p->y;
        FT4P->x2 = p->x;
        FT4P->y2 = p->y + tex->w;
        FT4P->x3 = p->x + tex->h;
        FT4P->y3 = p->y + tex->w;
        FT4P->u2 = tex->u - 1;
        FT4P->v2 = tex->v;
        FT4P->u0 = tex->u + tex->w - 1;
        FT4P->v0 = tex->v;
        FT4P->u3 = tex->u - 1;
        FT4P->v3 = tex->v + tex->h;
        FT4P->u1 = tex->u + tex->w - 1;
        FT4P->v1 = tex->v + tex->h;
        break;
    case 2:
        FT4P->x0 = p->x;
        FT4P->y0 = p->y;
        FT4P->x1 = p->x + tex->w;
        FT4P->y1 = p->y;
        FT4P->x2 = p->x;
        FT4P->y2 = p->y + tex->h;
        FT4P->x3 = p->x + tex->w;
        FT4P->y3 = p->y + tex->h;
        FT4P->u3 = tex->u - 1;
        FT4P->v3 = tex->v - 1;
        FT4P->u2 = tex->u + tex->w - 1;
        FT4P->v2 = tex->v - 1;
        FT4P->u1 = tex->u - 1;
        FT4P->v1 = tex->v + tex->h - 1;
        FT4P->u0 = tex->u + tex->w - 1;
        FT4P->v0 = tex->v + tex->h - 1;
        break;
    case 3:
        FT4P->x0 = p->x;
        FT4P->y0 = p->y;
        FT4P->x1 = p->x + tex->h;
        FT4P->y1 = p->y;
        FT4P->x2 = p->x;
        FT4P->y2 = p->y + tex->w;
        FT4P->x3 = p->x + tex->h;
        FT4P->y3 = p->y + tex->w;
        FT4P->u1 = tex->u;
        FT4P->v1 = tex->v - 1;
        FT4P->u3 = tex->u + tex->w;
        FT4P->v3 = tex->v - 1;
        FT4P->u0 = tex->u;
        FT4P->v0 = tex->v + tex->h - 1;
        FT4P->u2 = tex->u + tex->w;
        FT4P->v2 = tex->v + tex->h - 1;
        break;
    }
    setlen(prim, 9);
    FT4P->code = arg5 | 0x2C;
    addPrim(ot, prim);
}

/* AC1 fdat204 func_80060050 */
void func_8006674C(Sub8007BA2C *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    LINE_F3 *p;
    LINE_F2 *q;
    DR_MODE *dm;
    u32 *ot;
    s32 semi;
    s32 i;

    ot = D_8019D4F0.ot + arg3;
    semi = (arg4 != -1) << 1;
    i = arg2 >> 1;
    while (--i != -1) {
        p = (LINE_F3 *)D_8019D4F0.draw->unk8;
        D_8019D4F0.draw->unk8 = (s32)p + sizeof(LINE_F3);
        if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
            return;
        }
        *(s32 *)&p->r0 = *arg1;
        p->xy0 = *(s32 *)&arg0[0];
        p->xy1 = *(s32 *)&arg0[1];
        p->xy2 = *(s32 *)&arg0[2];
        arg0 += 2;
        setlen(p, 5);
        setcode(p, 0x48 | semi);
        p->pad = 0x55555555;
        addPrim(ot, p);
    }
    if (arg2 & 1) {
        q = (LINE_F2 *)D_8019D4F0.draw->unk8;
        D_8019D4F0.draw->unk8 = (s32)q + sizeof(LINE_F2);
        if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
            return;
        }
        *(s32 *)&q->r0 = *arg1;
        q->xy0 = *(s32 *)&arg0[0];
        q->xy1 = *(s32 *)&arg0[1];
        setlen(q, 3);
        setcode(q, 0x40 | semi);
        addPrim(ot, q);
    }
    if (arg4 != -1) {
        dm = (DR_MODE *)D_8019D4F0.draw->unk8;
        D_8019D4F0.draw->unk8 = (s32)dm + sizeof(DR_MODE);
        if ((u32)D_8019D4F0.draw->unk8 > (u32)D_8019D4F0.draw->unk4) {
            return;
        }
        func_8002D384(dm, 0, 0, (arg4 & 3) << 5, NULL);
        addPrim(ot, dm);
    }
}

void func_800669B4(void) {
    SVECTOR rel;
    s32 range;
    s32 i;
    BActor *a;
    WorldObj *o;
    EDraw800669B4 *e;
    s32 k;
    s32 seen;
    s16 n;
    s32 x;

    if (D_8019D4F0.room != NULL) {
        range = 0xFFFF;
        a = D_801CF9A8;
        for (i = 2; i != 0; i--) {
            if (a->rec != NULL) {
                k = a->unk10.unk6;
                seen = 0;
                if (D_8019D4F0.visible[k >> 5] & (1 << (k & 0x1F))) {
                    func_80029B24(&D_8019D4F0.view);
                    func_80029BB4((MATRIX *)((u8 *)&D_8019D4F0.viewTrans - 0x14));
                    if (func_800671EC(range, (SVECTOR *)&a->unk8, ((MotionCh *)&a->unk6C)->unk6,
                                      ((MotionCh *)&a->unk6C)->unk8) != 0) {
                        func_80063948(a->unk8.unk6 + 0x80, (SVECTOR *)&a->unk8, (SVECTOR *)&a->unk10, a->model,
                                      (ColorRampSrc *)&a->unk150, a->unk164, k, a->unk42 * 4 + 100, a->unk42 * 4 + 120,
                                      ((MotionCh *)&a->unk6C)->unk6, ((MotionCh *)&a->unk6C)->unk8);
                        seen = 1;
                    }
                }
                n = a->unk30;
                if (n != -1 && (D_8019D4F0.visible[n >> 5] & (1 << (n & 0x1F)))) {
                    func_80029B24(&D_8019D4F0.view);
                    func_80029BB4((MATRIX *)((u8 *)&D_8019D4F0.viewTrans - 0x14));
                    rel.vy = a->unk2C;
                    rel.vx = a->unk8.unk0;
                    rel.vz = a->unk8.unk4;
                    if (func_800671EC(range, &rel, ((MotionCh *)&a->unk6C)->unk6,
                                      (u32)((MotionCh *)&a->unk6C)->unk8 >> 2) != 0) {
                        func_80063728(seen, a->unk8.unk6 + 0x80, &rel, (SVECTOR *)&a->unk10, (s32)a->model,
                                      a->unk42 * 4 + 106, a->unk42 * 4 + 120);
                    }
                }
            }
            a++;
        }
        o = (WorldObj *)D_801CDCE0;
        for (i = 0x80; i != 0; i--) {
            s32 tmd;

            tmd = (u16)o->pos.pad;
            if (o->pos.pad == -1) {
                goto next;
            }
            if (!(o->flags & 0x8000)) {
                if (o->flags & 1) {
                    x = o->pos.vx;
                    if (D_8019D4F0.view.t[0] >= x + (o->box[0] << 8)
                        && x + (o->box[3] << 8) >= D_8019D4F0.view.t[0]
                        && D_8019D4F0.view.t[1] >= o->pos.vy + (o->box[1] << 8)
                        && o->pos.vy + (o->box[4] << 8) >= D_8019D4F0.view.t[1]
                        && D_8019D4F0.view.t[2] >= o->pos.vz + (o->box[2] << 8)
                        && o->pos.vz + (o->box[5] << 8) >= D_8019D4F0.view.t[2]) {
                        if (o->flags & 2) {
                            func_800643B8(o->pos.vy - D_8019D4F0.view.t[1], o->unk28, o->unk29);
                        } else if (o->flags & 8) {
                            func_80063D74(tmd + 0xA0, &o->pos, &D_8019D4F0.areas[((AreaB *)D_801B8DB8)[o->rot.pad].mat]);
                        } else if (o->flags & 0x20) {
                            k = o->rot.pad;
                            goto draw;
                        } else {
                            func_80063CA4(tmd + 0xA0, &o->rot, &D_8019D4F0.areas[((AreaB *)D_801B8DB8)[o->rot.pad].mat]);
                        }
                    }
                } else {
                    k = o->rot.pad;
                    if (D_8019D4F0.visible[k >> 5] & (1 << (k & 0x1F))) {
                        func_80029B24(&D_8019D4F0.view);
                        func_80029BB4((MATRIX *)((u8 *)&D_8019D4F0.viewTrans - 0x14));
                        if (func_800671EC(range, &o->pos, 500, 500) != 0) {
                        draw:
                            func_80062CAC(o->pos.pad + 0xA0, &o->pos, &o->rot, (ModelInst **)&o->model, o->part, o->unk1A,
                                          0, 0xFF, 0, (s32)D_8003EA3C, (ColorRampSrc *)D_80092408, 0, k, o->dz + 100,
                                          o->dz + 120, 0, 0);
                        }
                    }
                }
            }
        next:
            o++;
        }
        func_8006732C(range);
        range <<= 1;
        e = (EDraw800669B4 *)D_801D1D2C;
        for (i = 0x100; i != 0; i--) {
            if (e->pos.pad == 0) {
                k = e->area;
                if (D_8019D4F0.visible[k >> 5] & (1 << (k & 0x1F))) {
                    func_80029B24(&D_8019D4F0.view);
                    func_80029BB4((MATRIX *)((u8 *)&D_8019D4F0.viewTrans - 0x14));
                    x = e->kind;
                    switch (x) {
                    case 0:
                        if (func_800671EC(range, &e->pos, 500, 500) != 0) {
                            func_80062CAC(e->unkC4, &e->pos, (SVECTOR *)&e->unkBC, (ModelInst **)e->unkE0, e->unkC6,
                                          e->unkC8, 0, 0xFF, 0, (s32)D_8003EA3C, (ColorRampSrc *)e->unkCC, e->unkCA, k,
                                          100, 120, 0, 0);
                        }
                        break;
                    case 1:
                        if (!(func_800621CC(&e->pos) & func_800621CC((SVECTOR *)&e->unkBC))) {
                            func_80065348(&e->pos, (SVECTOR *)&e->unkBC, &D_80092D4C[(u16)e->unkC8], (u32 *)&e->unkC4,
                                          (s16)e->unkCA);
                        }
                        break;
                    case 2:
                        if (func_800671EC(range, &e->pos, e->unkBE, e->unkBE) != 0) {
                            func_800659D8(&e->pos, &D_80092D4C[e->unkBC], &D_80092D4C[e->unkBC].rgb, e->unkBE, e->unkC0);
                        }
                        break;
                    case 3:
                        if (func_800671EC(range, &e->pos, e->unkD2, e->unkD2) != 0) {
                            func_80065F54(&e->pos, (SVECTOR *)&e->unkCA, (FaceTex *)&e->unkBC, e->unkD2);
                        }
                        break;
                    case 4:
                        if (func_800671EC(range, &e->pos, 500, 500) != 0) {
                            func_800635D4(e->unkBC, (u16)e->unkBE, &e->pos, (SVECTOR *)&e->unkC0, (s32)&e->unkC8,
                                          (s32)e->unkD0, 100, 120);
                        }
                        break;
                    case 5:
                        if (func_800671EC(range, &e->pos, e->unkBE, e->unkC0) != 0) {
                            func_80065C54(&e->pos, &D_80092D4C[e->unkBC], e->unkBE, e->unkC0, e->unkC2);
                        }
                        break;
                    case 6:
                        if (func_800671EC(range, &e->pos, e->unkC2, e->unkC2) != 0) {
                            func_800659D8(&e->pos, &D_80092D4C[(u16)e->unkC0], (u32 *)&e->unkBC, e->unkC2, (s16)e->unkC4);
                        }
                        break;
                    }
                }
            }
            e++;
        }
    }
}

s32 func_800671AC(s32 x, s32 y) {
    s32 c;

    if (x < -0xA0) {
        c = 1;
    } else {
        c = (x >= 0xA0) << 1;
    }
    if (y < -0x78) {
        c |= 4;
    } else if (y >= 0x78) {
        c |= 8;
    }
    return c;
}

/* AC1 fdat202 func_80061F44 */
s32 func_800671EC(s32 far, SVECTOR *pos, s32 w, s32 h) {
    VECTOR *t = (VECTOR *)0x1F800300;
    s32 k;
    s32 x;
    s32 y;
    s32 sw;
    s32 sh;
    s32 out;

    gte_ldv0(pos);
    gte_rtv0tr();
    gte_stlvnl(t);
    t->vz += w;
    if (t->vz <= 0) {
        return 0;
    }
    if (far < t->vz) {
        return 0;
    }
    k = 0x1400000 / t->vz;
    x = (t->vx * k) >> 16;
    y = (t->vy * k) >> 16;
    sw = (w * k) >> 16;
    sh = (h * k) >> 16;
    out = func_800671AC(x - sw, y);
    out &= func_800671AC(x + sw, y);
    out &= func_800671AC(x - sw, y - sh);
    out &= func_800671AC(x + sw, y - sh);
    return out == 0;
}

/* AC1 fdat204 func_80060C54 */
void func_8006732C(s32 view) {
    SprEntry *e;
    SprFrame *f;
    Material *area;
    u8 *prim;
    s32 last;
    s32 otz;
    s32 id;
    AreaB *ab;
    SprScratch *sp = (SprScratch *)0x1F800000;

    last = -1;
    sp->ot = D_8019D4F0.ot;
    sp->prim = (u8 *)D_8019D4F0.draw->unk8;
    sp->primEnd = D_8019D4F0.draw->unk4;
    {
        u32 *s;
        u32 *d;
        s32 i;
        s = (u32 *)&D_8019D4F0.mats[8];
        d = (u32 *)&sp->local;
        for (i = 5; i != 0; i--) {
            *d++ = *s++;
        }
    }
    {
        u32 *s;
        u32 *d;
        s32 i;
        s = (u32 *)&D_8019D4F0.view;
        d = (u32 *)&sp->view;
        for (i = 5; i != 0; i--) {
            *d++ = *s++;
        }
    }
    sp->unit.vx = 0x1000;
    sp->unit.vy = sp->unit.vz = 0;
    sp->view.t[0] = D_8019D4F0.viewTrans.vx;
    sp->view.t[1] = D_8019D4F0.viewTrans.vy;
    sp->view.t[2] = D_8019D4F0.viewTrans.vz;
    sp->count = 0x400;
    sp->cam.vx = D_8019D4F0.view.t[0];
    sp->cam.vy = D_8019D4F0.view.t[1];
    sp->cam.vz = D_8019D4F0.view.t[2];
    e = D_8019D4F0.spr;
    do {
        if (e->type == -1) goto next;
        id = (s16)e->id;
        if (!(D_8019D4F0.visible[id >> 5] & (1 << (id & 0x1F)))) goto next;
        gte_SetRotMatrix(&sp->view);
        gte_SetTransMatrix(&sp->view);
        if (func_800671EC(view, (SVECTOR *)e, 500, 500) == 0) goto next;
        ab = &((AreaB *)D_801B8DB8)[(s16)e->id];
        if (ab->mat != last) {
            last = ab->mat;
            area = &D_8019D4F0.areas[last];
            func_80029CE4(area->back[0], area->back[1], area->back[2]);
            sp->fog = area->fog;
            if (sp->fog != 0) {
                u32 fg = sp->fog * 2;
                /* this build projects the fog with h = 160 */
                func_80028CD4(fg >> 4, fg >> 2, 160);
            }
        }
        sp->rel.vx = e->x - sp->cam.vx;
        sp->rel.vy = e->y - sp->cam.vy;
        sp->rel.vz = e->z - sp->cam.vz;
        gte_ldv0(&sp->rel);
        gte_rtv0();
        gte_stlvnl(sp->local.t);
        gte_SetRotMatrix(&sp->local);
        gte_SetTransMatrix(&sp->local);
        prim = sp->prim;
        sp->prim += sizeof(POLY_FT4);
        f = D_800913A8[e->type] + e->base + e->frame;
        gte_ldv3(&f->v[0], &f->v[1], &f->v[2]);
        gte_rtpt();
        *(u32 *)&FT4P->u0 = f->uv0;
        *(u32 *)&FT4P->u1 = f->uv1;
        gte_stsxy3(&FT4P->x0, &FT4P->x1, &FT4P->x2);
        gte_stszotz(&otz);
        if (otz != 0) {
            if (sp->fog == 0) {
                sp->dq = 0;
            } else {
                gte_stdp(&sp->dq);
            }
            gte_ldv0(&f->v[3]);
            gte_rtps();
            *(u16 *)&FT4P->u2 = f->uv2;
            *(u16 *)&FT4P->u3 = f->uv3;
            setlen(prim, 9);
            gte_stsxy(&FT4P->x3);
            gte_ldv0(&sp->unit);
            gte_ldrgb(&f->col);
            gte_lddp(sp->dq);
            gte_ncds();
            gte_strgb(&FT4P->r0);
            otz >>= 1;
            if (sp->rel.vy <= 0) {
                otz += 120;
            } else {
                otz += 100;
            }
            addPrim(sp->ot + otz, prim);
            if (e->period != 0 && D_8019D4F0.frame % e->period == 0) {
                if (++e->frame >= e->nframes) {
                    e->frame = 0;
                }
            }
        } else {
            sp->prim -= sizeof(POLY_FT4);
        }
    next:
        e++;
    } while (--sp->count);
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* The HUD's frame (fdat209 func_80066B10's two-player replay form): the fade, the status marks; while
   replaying (the player's flags bits 4-5 not both set) the view change and cancel marks with their text and a
   blinking "REPLAY"; then in the first round the radar and what the player's current row draws, from the
   second the two players' labels ("YOU", "ENEMY") when D_801CF8F0 asks for them; the replay marks only
   on a replay (D_8003EA92). From battleB's fdat211 func_80066FD0. */
void func_80067880(void) {
    MRender *g;
    MRender *h;
    BPlayerRow *r;
    Marker *m;
    Marker *last;
    s32 i;

    g = &D_8019D4F0;
    if (((u8 *)&g->visible[16])[3] != 0) {
        func_80064058(0, 0, 0x140, 0xF0, (CVECTOR *)&g->visible[16], 1, ((u8 *)&g->visible[16])[3]);
    }
    func_80057CE4();
    if (D_8003EA92 != 0 && (D_80045198.unk8 & 0x30) != 0x30) {
        if (g->frame != 0) {
            func_80066204(&D_80092460[0], &D_80092448[0], 0, (s32 *)&D_80092448[0].rgb, 0x10, 0);
            func_80066204(&D_80092460[1], &D_80092448[1], 0, (s32 *)&D_80092448[1].rgb, 0x10, 0);
            func_80057F88(0x46, 0xC8, 0xA, 0x80, 0xD, "VIEW CHANGE           REPLAY CANCEL");
        }
        if ((g->frame & 0xF) >= 6) {
            func_80057F88(0x8E, 0xD2, 0xA, 0x80, 0xD, "REPLAY");
        }
    }
    if (D_801D1CDC < 2) {
        h = &D_8019D4F0;
        if (h->unk6544 == 0) {
            return;
        }
        func_80056D58();
        if (D_8003EAA0->unk2D7 == 0 || D_8003EAA0->unk398->unk45 == 0x20) {
            return;
        }
        func_80029B24(&h->view);
        func_80029BB4((MATRIX *)((u8 *)&h->viewTrans - 0x14));
        r = &D_8003EAA0->rows[D_8003EAA0->unk10];
        switch (r->unk0) {
        case 0:
            if (!(r->unkC & 4)) {
                func_80058A00((Marker *)&D_8003EAA0->unk7C);
            }
            func_80058560(r, (Marker *)&D_8003EAA0->unk7C);
            return;
        case 1:
            if ((u16)D_8003EAA0->unk398->unk3A == 0) {
                i = 8;
                m = (Marker *)&D_8003EAA0->unk7C;
                last = NULL;
                do {
                    if (func_80058D00(m) != 0) {
                        last = m;
                    }
                    m++;
                } while (--i != 0);
                func_80058F60((s32 *)D_8003EAA0->unk78);
                func_80058560(r, last);
                return;
            }
        case 2:
            if (D_8003EAA0->unk398->unk45 != 0x22) {
                if (D_8003EAA0->unk278 != 1 && D_8003EAA0->unk278 != 3
                    && (D_8003EAA0->unk278 != 2 || D_8003EAA0->unk398->unk46 == 0xC0)) {
                    return;
                }
            }
            func_8005907C((Marker *)&D_8003EAA0->unk7C);
            func_80058560(r, (Marker *)&D_8003EAA0->unk7C);
            return;
        default:
            return;
        }
    } else if (D_801CF8F0 != 0) {
        func_80029B24(&D_8019D4F0.view);
        func_80029BB4((MATRIX *)((u8 *)&D_8019D4F0.viewTrans - 0x14));
        func_80058394(D_8003EAA4, 0, "YOU", 3);
        func_80058394(D_8003EAA8, 1, "ENEMY", 5);
    }
}

/* AC1 fdat202 func_8006280C: copies n colours of palette p from the source palettes back into the live ones. */
void func_80067C28(s32 arg0, s32 arg1, s32 arg2) {
    CVECTOR *dst = (CVECTOR *)&D_8009AF48[arg0 * 256] + arg1;
    CVECTOR *src = (CVECTOR *)&D_800913B8[arg0 * 256] + arg1;

    do {
        *dst++ = *src++;
    } while (--arg2 != 0);
}

/* AC1 fdat202 func_80062860 */
void func_80067C7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *src;
    u8 *dst;
    s32 v;

    dst = &D_8009AF48[arg0 * 256] + arg1 * 4;
    src = &D_800913B8[arg0 * 256] + arg1 * 4;
    do {
        v = ((src[0] * arg3) >> 12) + 64;
        if (v >= 256) {
            v = 255;
        }
        dst[0] = v;
        v = ((src[1] * arg3) >> 12) + 64;
        if (v >= 256) {
            v = 255;
        }
        dst[1] = v;
        v = ((src[2] * arg3) >> 12) + 64;
        if (v >= 256) {
            v = 255;
        }
        dst[2] = v;
        dst += 4;
        src += 4;
    } while (--arg2 != 0);
}

void func_80067D50(void) {
    func_80067C7C(0, 1, 8, (func_80028B64(D_801A3A44 << 9) + 0x1400) >> 1);
}

/* AC1 fdat204 func_80061508: the area's lamps; MOA's lit bits are byte 3's low nibble, the colour rows six
   wide (D_800923B8[flags >> 28]). */
void func_80067D90(Area *a, s32 arg1) {
    AreaLamp *e;
    SVECTOR p;
    s32 n;
    s32 bits;
    s32 lit;
    s32 turns;
    s32 i;

    lit = ((u8 *)&a->flags)[3] & 0xF;
    if (lit == 0) {
        return;
    }
    bits = lit;
    turns = a->unk16;
    n = a->tmd + 0x104;
    D_8019D4F0.tmd = D_8019D4F0.files[n] + ((s32 *)D_8019D4F0.files[n])[2];
    e = ((AreaLamp **)D_8019D4F0.tmd)[9];
    for (i = 4; i != 0; e++, i--) {
        if (bits & 1) {
            func_80013C18(&e->pos, &p, turns);
            p.vx = a->unk10 + (p.vx >> 2);
            p.vy = a->unk12 + (p.vy >> 2);
            p.vz = a->unk14 + (p.vz >> 2);
            func_8005C7E0((s32)a, &p, e->kind & 0xFF, arg1, (e->kind & 0x8000) ? 0xFFFF : -2,
                          D_800923B8[a->flags >> 28][e->col], e->pos.pad >> 2);
        }
        bits >>= 1;
    }
}

/* AC1 fdat202 func_80062B04: func_80067D90 for the camera's area and each linked area whose visible bit is set. */
void func_80067F20(void) {
    Area *a = D_8019D4F0.room;
    u16 *link;
    s32 n;
    s32 k;
    s32 x;

    if (a == NULL) {
        return;
    }
    func_80067D90(a, a - (Area *)D_801B8DB8);
    n = a->nlinks;
    link = a->links;
    while (--n != -1) {
        x = *link++;
        k = x & 0x1FF;
        if (D_8019D4F0.visible[k >> 5] & (1 << (x & 0x1F))) {
            func_80067D90((Area *)D_801B8DB8 + k, k);
        }
    }
}

/* AC1 fdat203 func_80062020: the frame's scene: the camera (cam if given; MOA shakes the look-at point by the
   byte at 0x65DC and runs the pad's actuators with it), the view matrix and its scaled copies, the view
   translation and the camera's room, the lights in camera space with their boxes, the per-frame clears, the
   two actors' animation and the scene passes; then the frame count. */
void func_80067FE4(CamPose *cam) {
    CamScratch *sp = (CamScratch *)0x1F800200;
    VolLight *l;
    s32 n;
    MATRIX m;
    SVECTOR ang;
    VECTOR d;
    MRender *g;

    if (cam != NULL) {
        D_8019D4F0.cam = *cam;
    }
    g = &D_8019D4F0;
    if (((u8 *)g)[0x65DC] != 0) {
        d.vx = g->cam.ang.vx - g->cam.pos.vx;
        d.vy = g->cam.ang.vy - g->cam.pos.vy;
        d.vz = g->cam.ang.vz - g->cam.pos.vz;
        ang.vx = (func_80015168(0x1000) * ((u8 *)g)[0x65DC]) >> 14;
        ang.vy = (func_80015168(0x1000) * ((u8 *)g)[0x65DC]) >> 16;
        ang.vz = 0;
        func_80029F94(&ang, &m);
        func_800297A4(&m, &d, &d);
        g->cam.ang.vx = g->cam.pos.vx + d.vx;
        g->cam.ang.vy = g->cam.pos.vy + d.vy;
        g->cam.ang.vz = g->cam.pos.vz + d.vz;
        func_800174E4(0, (((u8 *)g)[0x65DC] >> 1) + 0x40, 4);
    }
    func_80014344(&D_8019D4F0.cam.pos, &D_8019D4F0.cam.ang, &D_8019D4F0.mats[9], sp->unk10,
                  &D_8019D4F0.view);
    {
        s16 *s = &D_8019D4F0.mats[9].m[0][0];
        s16 *d = &D_8019D4F0.mats[8].m[0][0];
        s32 i = 9;

        do {
            *d++ = *s++ >> 2;
        } while (--i);
    }
    {
        s16 *s = &D_8019D4F0.view.m[0][0];
        s16 *d = &D_8019D4F0.viewQ.m[0][0];
        s32 i = 9;

        do {
            *d++ = *s++ >> 2;
        } while (--i);
    }
    {
        s16 *s = &D_8019D4F0.view.m[0][0];
        s16 *d = &D_8019D4F0.mats[0].m[0][0];
        s32 i = 9;

        do {
            *d++ = *s++ >> 3;
        } while (--i);
    }
    func_800139F8(&D_8019D4F0.mats[0], &D_8019D4F0.mats[1], 1);
    func_800139F8(&D_8019D4F0.mats[1], &D_8019D4F0.mats[2], 1);
    func_800139F8(&D_8019D4F0.mats[2], &D_8019D4F0.mats[3], 1);
    D_8019D4F0.mats[4] = D_8019D4F0.view;
    func_800139F8(&D_8019D4F0.mats[4], &D_8019D4F0.mats[5], 1);
    func_800139F8(&D_8019D4F0.mats[5], &D_8019D4F0.mats[6], 1);
    func_800139F8(&D_8019D4F0.mats[6], &D_8019D4F0.mats[7], 1);
    func_80067D50();
    sp->p.vx = D_8019D4F0.view.t[0] = D_8019D4F0.cam.pos.vx;
    sp->p.vy = D_8019D4F0.view.t[1] = D_8019D4F0.cam.pos.vy;
    sp->p.vz = D_8019D4F0.view.t[2] = D_8019D4F0.cam.pos.vz;
    sp->n.vx = -sp->p.vx;
    sp->n.vy = -sp->p.vy;
    sp->n.vz = -sp->p.vz;
    func_80029904(&D_8019D4F0.view, &sp->n, &D_8019D4F0.viewTrans);
    D_8019D4F0.room = (struct Area *)func_80073704((s32)D_8019D4F0.room, &sp->p);
    func_80067F20();
    func_80029BB4(&D_80036AC4);
    l = D_8019D4F0.vlight;
    n = D_8019D4F0.nvlight;
    while (--n != -1) {
        sp->n.vx = l->x - sp->p.vx;
        sp->n.vy = l->y - sp->p.vy;
        sp->n.vz = l->z - sp->p.vz;
        gte_ldv0(&sp->n);
        gte_rtv0tr();
        gte_stsv(&l->cpos);
        l->min.vx = l->cpos.vx - l->radius;
        l->max.vx = l->cpos.vx + l->radius;
        l->min.vy = l->cpos.vy - l->radius;
        l->max.vy = l->cpos.vy + l->radius;
        l->min.vz = l->cpos.vz - l->radius;
        l->max.vz = l->cpos.vz + l->radius;
        l++;
    }
    func_8001589C(D_8019D4F0.unkFrame, 0, 0x10);
    func_8001589C(D_8019D4F0.visible, 0, 0x10);
    func_8005CE2C();
    func_8005B5A0();
    {
        BActor *o = (BActor *)D_801CF9A8;
        s32 i = 2;

        do {
            if (o->rec != NULL) {
                MotionCh *mc = (MotionCh *)&o->unk6C;

                func_8005A498((ModelInst **)&o->model, o->unk8.unk6 + 0x80, mc->mode, mc->frame, mc->aux, mc->unk1,
                              (s16)mc->time, &mc->unk12);
            }
            o++;
        } while (--i);
    }
    func_80067880();
    func_80062984();
    func_800669B4();
    func_8005C9B4();
    func_8005CEA4();
    func_8005B690();
    D_8019D4F0.frame++;
}

/* AC1 fdat202 func_80062FFC */
void func_80068504(SVECTOR *v, s32 n) {
    ProjVtx *p = D_8019D150.vtx;

    do {
        gte_ldv0(v);
        gte_rtps();
        v++;
        gte_stsxy(&p->sxy);
        gte_stszotz(&p->sz);
        p++;
    } while (--n);
}

/* AC1 fdat202 func_80058028 */
void func_80068550(long *opz, long sxy0, long sxy1, long sxy2) {
    gte_ldsxy3(sxy0, sxy1, sxy2);
    gte_nclip();
    gte_stopz(opz);
}

/* AC1 fdat202 func_8006306C */
void func_80068574(SVECTOR *v0, CVECTOR *rgb) {
    gte_ldv0(v0);
    gte_ldrgb(rgb);
    gte_nccs();
}

/* AC1 fdat204 func_80062368 */
void func_80068594(TmdObj *obj, s32 palette, s32 otOfs) {
    u32 *pkt;
    u8 *vbase;
    ProjVtx *v0;
    ProjVtx *v1;
    ProjVtx *v2;
    ProjVtx *v3;
    s32 otz;
    u8 *prim;
    RenderScratch *sp = (RenderScratch *)0x1F800000;

    sp->nprim = obj->nprim;
    if (obj->nprim == 0) {
        return;
    }
    sp->col.r = sp->col.g = sp->col.b = 0x40;
    sp->shift3 = D_8019D4EC + 15;
    sp->shift4 = D_8019D4EC + 3;
    sp->ot = D_8019D4F0.ot + otOfs;
    vbase = (u8 *)D_8019D4F0.vtx;
    func_80068504(obj->vert, obj->nvert);
    sp->vert = obj->vert;
    sp->normal = obj->normal;
    sp->clut = D_8009AF48 + palette * 256;
    pkt = obj->prim;
    sp->prim = (u8 *)D_8019D4F0.draw->unk8;
    sp->primEnd = D_8019D4F0.draw->unk4;
    do {
        sp->hdr.word = *pkt++;
        switch (sp->hdr.b.mode & 0xFD) {
        case 0x24: {
            PktFT3 *t = (PktFT3 *)pkt;

            v0 = (ProjVtx *)(vbase + t->v[0]);
            v1 = (ProjVtx *)(vbase + t->v[1]);
            v2 = (ProjVtx *)(vbase + t->v[2]);
            func_80068550(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_80068574((SVECTOR *)(sp->normal + t->n), &sp->col);
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&FT3P->x0 = v0->sxy;
            *(u32 *)&FT3P->x1 = v1->sxy;
            *(u32 *)&FT3P->x2 = v2->sxy;
            *(u32 *)&FT3P->u0 = t->uv0;
            *(u32 *)&FT3P->u1 = t->uv1;
            *(u16 *)&FT3P->u2 = t->uv2;
            setlen(prim, 7);
            gte_strgb(&FT3P->r0);
            otz = (((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->ot + otz, prim);
            FT3P->code = (sp->hdr.b.mode & 2) | 0x24;
            break;
        }
        case 0x2C: {
            PktFT4 *q = (PktFT4 *)pkt;

            v0 = (ProjVtx *)(vbase + q->v[0]);
            v1 = (ProjVtx *)(vbase + q->v[1]);
            v2 = (ProjVtx *)(vbase + q->v[2]);
            func_80068550(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_80068574((SVECTOR *)(sp->normal + q->n), &sp->col);
        ft4:
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT4);
            v3 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[3]);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->u0 = ((PktFT4 *)pkt)->uv0;
            *(u32 *)&FT4P->u1 = ((PktFT4 *)pkt)->uv1;
            *(u16 *)&FT4P->u2 = ((PktFT4 *)pkt)->uv2;
            *(u16 *)&FT4P->u3 = ((PktFT4 *)pkt)->uv3;
            setlen(prim, 9);
            gte_strgb(&FT4P->r0);
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->ot + otz, prim);
            FT4P->code = (sp->hdr.b.mode & 2) | 0x2C;
            break;
        }
        case 0x25: {
            PktFT3 *t = (PktFT3 *)pkt;

            v0 = (ProjVtx *)(vbase + t->v[0]);
            v1 = (ProjVtx *)(vbase + t->v[1]);
            v2 = (ProjVtx *)(vbase + t->v[2]);
            func_80068550(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv0(sp->normal + t->n);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (t->v[0] >> 1)))->pad);
            gte_lddp(v0->p);
            gte_ncds();
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            gte_strgb(&GT3P->r0);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (t->v[1] >> 1)))->pad);
            gte_lddp(v1->p);
            gte_ncds();
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            gte_strgb(&GT3P->r1);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (t->v[2] >> 1)))->pad);
            gte_lddp(v2->p);
            gte_ncds();
            *(u32 *)&GT3P->u0 = t->uv0;
            *(u32 *)&GT3P->u1 = t->uv1;
            *(u16 *)&GT3P->u2 = t->uv2;
            setlen(prim, 9);
            GT3P->code = (sp->hdr.b.mode & 2) | 0x34;
            otz = (((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT3P->r2);
            break;
        }
        case 0x2D: {
            PktFT4 *q = (PktFT4 *)pkt;

            v0 = (ProjVtx *)(vbase + q->v[0]);
            v1 = (ProjVtx *)(vbase + q->v[1]);
            v2 = (ProjVtx *)(vbase + q->v[2]);
            func_80068550(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv0(sp->normal + q->n);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (q->v[0] >> 1)))->pad);
            gte_lddp(v0->p);
            gte_ncds();
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT4);
            gte_strgb(&GT4P->r0);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (q->v[1] >> 1)))->pad);
            gte_lddp(v1->p);
            gte_ncds();
            v3 = (ProjVtx *)(vbase + q->v[3]);
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            gte_strgb(&GT4P->r1);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (q->v[2] >> 1)))->pad);
            gte_lddp(v2->p);
            gte_ncds();
            *(u32 *)&GT4P->u0 = q->uv0;
            *(u32 *)&GT4P->u1 = q->uv1;
            *(u16 *)&GT4P->u2 = q->uv2;
            *(u16 *)&GT4P->u3 = q->uv3;
            gte_strgb(&GT4P->r2);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (q->v[3] >> 1)))->pad);
            gte_lddp(v3->p);
            gte_ncds();
            setlen(prim, 12);
            GT4P->code = (sp->hdr.b.mode & 2) | 0x3C;
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT4P->r3);
            break;
        }
        case 0x6C: {
            PktFT4 *q = (PktFT4 *)pkt;

            func_80068574((SVECTOR *)(sp->normal + q->n), &sp->col);
            v0 = (ProjVtx *)(vbase + q->v[0]);
            v1 = (ProjVtx *)(vbase + q->v[1]);
            v2 = (ProjVtx *)(vbase + q->v[2]);
            goto ft4;
        }
        }
        pkt += sp->hdr.b.ilen;
    } while (--sp->nprim);
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* AC1 fdat202 func_800639D8 (the model table as files[0x104 + k]) */
void func_80068EB0(DrawPart *p) {
    Material *cur;
    void *e;
    TmdObj *obj;

    cur = NULL;
    for (; p->mtx != -1; p++) {
        if (cur != p->mat) {
            cur = p->mat;
            func_80029B84((MATRIX *)cur->color);
            func_80029CE4(cur->back[0], cur->back[1], cur->back[2]);
            {
                u32 f = cur->fog * 2;
                func_80028CD4(f >> 5, f >> 3, 160);
            }
        }
        gte_SetLightMatrix(&cur->light[p->mtx]);
        gte_SetRotMatrix(&D_8019D4F0.mats[p->mtx]);
        gte_SetTransMatrix((MATRIX *)((u8 *)p - 0x14));
        e = D_8019D4F0.files[p->model->unk1E + 0x104];
        obj = (TmdObj *)((u8 *)e + ((s32 *)e)[2] + p->objOfs);
        if (cur->fog == 0) {
            func_80068594(obj, p->model->unk30 >> 28, 120);
        } else {
            func_800690C0(obj, p->model->unk30 >> 28, 120);
        }
    }
}

/* AC1 fdat202 func_80063B94 */
void func_8006906C(SVECTOR *v, s32 n) {
    ProjVtx *p = D_8019D150.vtx;

    do {
        gte_ldv0(v);
        gte_rtps();
        v++;
        gte_stsxy(&p->sxy);
        gte_stdp(&p->p);
        gte_stszotz(&p->sz);
        p++;
    } while (--n);
}

/* AC1 fdat204 func_80062EC4 */
void func_800690C0(TmdObj *obj, s32 palette, s32 otOfs) {
    u32 *pkt;
    u8 *vbase;
    ProjVtx *v0;
    ProjVtx *v1;
    ProjVtx *v2;
    ProjVtx *v3;
    s32 otz;
    u8 *prim;
    RenderScratch *sp = (RenderScratch *)0x1F800000;

    sp->nprim = obj->nprim;
    if (obj->nprim == 0) {
        return;
    }
    sp->col.r = sp->col.g = sp->col.b = 0x40;
    sp->shift3 = D_8019D4EC + 15;
    sp->shift4 = D_8019D4EC + 3;
    sp->ot = D_8019D4F0.ot + otOfs;
    vbase = (u8 *)D_8019D4F0.vtx;
    func_8006906C(obj->vert, obj->nvert);
    sp->vert = obj->vert;
    sp->normal = obj->normal;
    sp->clut = D_8009AF48 + palette * 256;
    pkt = obj->prim;
    sp->prim = (u8 *)D_8019D4F0.draw->unk8;
    sp->primEnd = D_8019D4F0.draw->unk4;
    do {
        sp->hdr.word = *pkt++;
        switch (sp->hdr.b.mode & 0xFD) {
        case 0x24: {
            PktFT3 *t = (PktFT3 *)pkt;

            v0 = (ProjVtx *)(vbase + t->v[0]);
            v1 = (ProjVtx *)(vbase + t->v[1]);
            v2 = (ProjVtx *)(vbase + t->v[2]);
            func_80069AD0(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_80069AF4((SVECTOR *)(sp->normal + t->n), &sp->col);
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            gte_strgb(&sp->lit);
            gte_ldrgb(&sp->lit);
            func_80069B14(v0->p);
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            gte_strgb(&GT3P->r0);
            func_80069B14(v1->p);
            *(u32 *)&GT3P->u0 = t->uv0;
            *(u32 *)&GT3P->u1 = t->uv1;
            *(u16 *)&GT3P->u2 = t->uv2;
            gte_strgb(&GT3P->r1);
            func_80069B14(v2->p);
            setlen(prim, 9);
            GT3P->code = (sp->hdr.b.mode & 2) | 0x34;
            otz = (((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT3P->r2);
            break;
        }
        case 0x2C: {
            PktFT4 *q = (PktFT4 *)pkt;

            v0 = (ProjVtx *)(vbase + q->v[0]);
            v1 = (ProjVtx *)(vbase + q->v[1]);
            v2 = (ProjVtx *)(vbase + q->v[2]);
            func_80069AD0(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_80069AF4((SVECTOR *)(sp->normal + q->n), &sp->col);
        ft4:
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT4);
            v3 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[3]);
            gte_strgb(&sp->lit);
            gte_ldrgb(&sp->lit);
            func_80069B14(v0->p);
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            gte_strgb(&GT4P->r0);
            func_80069B14(v1->p);
            *(u32 *)&GT4P->u0 = ((PktFT4 *)pkt)->uv0;
            *(u32 *)&GT4P->u1 = ((PktFT4 *)pkt)->uv1;
            *(u16 *)&GT4P->u2 = ((PktFT4 *)pkt)->uv2;
            *(u16 *)&GT4P->u3 = ((PktFT4 *)pkt)->uv3;
            gte_strgb(&GT4P->r1);
            func_80069B14(v2->p);
            setlen(prim, 12);
            gte_strgb(&GT4P->r2);
            func_80069B14(v3->p);
            GT4P->code = (sp->hdr.b.mode & 2) | 0x3C;
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT4P->r3);
            break;
        }
        case 0x25: {
            PktFT3 *t = (PktFT3 *)pkt;

            v0 = (ProjVtx *)(vbase + t->v[0]);
            v1 = (ProjVtx *)(vbase + t->v[1]);
            v2 = (ProjVtx *)(vbase + t->v[2]);
            func_80069AD0(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv0(sp->normal + t->n);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (t->v[0] >> 1)))->pad);
            gte_lddp(v0->p);
            gte_ncds();
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            gte_strgb(&GT3P->r0);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (t->v[1] >> 1)))->pad);
            gte_lddp(v1->p);
            gte_ncds();
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            gte_strgb(&GT3P->r1);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (t->v[2] >> 1)))->pad);
            gte_lddp(v2->p);
            gte_ncds();
            *(u32 *)&GT3P->u0 = t->uv0;
            *(u32 *)&GT3P->u1 = t->uv1;
            *(u16 *)&GT3P->u2 = t->uv2;
            setlen(prim, 9);
            GT3P->code = (sp->hdr.b.mode & 2) | 0x34;
            otz = (((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT3P->r2);
            break;
        }
        case 0x2D: {
            PktFT4 *q = (PktFT4 *)pkt;

            v0 = (ProjVtx *)(vbase + q->v[0]);
            v1 = (ProjVtx *)(vbase + q->v[1]);
            v2 = (ProjVtx *)(vbase + q->v[2]);
            func_80069AD0(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv0(sp->normal + q->n);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (q->v[0] >> 1)))->pad);
            gte_lddp(v0->p);
            gte_ncds();
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT4);
            gte_strgb(&GT4P->r0);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (q->v[1] >> 1)))->pad);
            gte_lddp(v1->p);
            gte_ncds();
            v3 = (ProjVtx *)(vbase + q->v[3]);
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            gte_strgb(&GT4P->r1);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (q->v[2] >> 1)))->pad);
            gte_lddp(v2->p);
            gte_ncds();
            *(u32 *)&GT4P->u0 = q->uv0;
            *(u32 *)&GT4P->u1 = q->uv1;
            *(u16 *)&GT4P->u2 = q->uv2;
            *(u16 *)&GT4P->u3 = q->uv3;
            gte_strgb(&GT4P->r2);
            gte_ldrgb(sp->clut + ((SVECTOR *)((u8 *)sp->vert + (q->v[3] >> 1)))->pad);
            gte_lddp(v3->p);
            gte_ncds();
            setlen(prim, 12);
            GT4P->code = (sp->hdr.b.mode & 2) | 0x3C;
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT4P->r3);
            break;
        }
        case 0x6C: {
            PktFT4 *q = (PktFT4 *)pkt;

            func_80069AF4((SVECTOR *)(sp->normal + q->n), &sp->col);
            v0 = (ProjVtx *)(vbase + q->v[0]);
            v1 = (ProjVtx *)(vbase + q->v[1]);
            v2 = (ProjVtx *)(vbase + q->v[2]);
            goto ft4;
        }
        }
        pkt += sp->hdr.b.ilen;
    } while (--sp->nprim);
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* AC1 fdat202 func_8005911C */
void func_80069A90(SVECTOR *v0, CVECTOR *rgb, long p) {
    gte_ldv0(v0);
    gte_ldrgb(rgb);
    gte_lddp(p);
    gte_ncds();
}

/* AC1 fdat202 func_8005BE04 */
void func_80069AB4(CVECTOR *rgb, long p) {
    gte_ldrgb(rgb);
    gte_lddp(p);
    gte_ncds();
}

/* AC1 fdat202 func_80058028 */
void func_80069AD0(long *opz, long sxy0, long sxy1, long sxy2) {
    gte_ldsxy3(sxy0, sxy1, sxy2);
    gte_nclip();
    gte_stopz(opz);
}

/* AC1 fdat202 func_8006306C */
void func_80069AF4(SVECTOR *v0, CVECTOR *rgb) {
    gte_ldv0(v0);
    gte_ldrgb(rgb);
    gte_nccs();
}

/* AC1 fdat202 func_8006466C */
void func_80069B14(long p) {
    gte_lddp(p);
    gte_dpcs();
}

/* AC1 fdat204 func_80063960 */
void func_80069B2C(u16 idx, s32 otOfs) {
    u32 *pkt;
    u8 *vbase;
    ProjVtx *v0;
    ProjVtx *v1;
    ProjVtx *v2;
    ProjVtx *v3;
    u8 *prim;
    s32 otz;
    RenderScratchB *sp = (RenderScratchB *)0x1F800000;

    sp->obj = (TmdObj *)(D_8019D4F0.tmd + (idx * 32 + 0xC) - idx * 4);
    if (sp->obj->nprim == 0) {
        return;
    }
    sp->nprim = sp->obj->nprim;
    sp->col.r = sp->col.g = sp->col.b = 0x40;
    sp->shift3 = D_8019D4EC + 15;
    sp->shift4 = D_8019D4EC + 3;
    sp->ot = D_8019D4F0.ot + otOfs;
    vbase = (u8 *)D_8019D4F0.vtx;
    if (D_8019D4F0.depthCue == 0) {
        func_8006A068(sp->obj->vert, sp->obj->nvert);
    } else {
        func_8006906C(sp->obj->vert, sp->obj->nvert);
    }
    sp->normal = sp->obj->normal;
    sp->vert = D_8019D4F0.vtxSrc;
    pkt = sp->obj->prim;
    sp->prim = (u8 *)D_8019D4F0.draw->unk8;
    sp->primEnd = D_8019D4F0.draw->unk4;
    do {
        sp->hdr.word = *pkt++;
        switch (sp->hdr.b.mode & 0xFC) {
        case 0x24: {
            PktFT3 *t = (PktFT3 *)pkt;

            v0 = (ProjVtx *)(vbase + t->v[0]);
            v1 = (ProjVtx *)(vbase + t->v[1]);
            v2 = (ProjVtx *)(vbase + t->v[2]);
            func_80069AD0(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_80069A90((SVECTOR *)(sp->normal + t->n), &v0->col, v0->p);
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            gte_strgb(&GT3P->r0);
            func_80069AB4(&v1->col, v1->p);
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            gte_strgb(&GT3P->r1);
            func_80069AB4(&v2->col, v2->p);
            *(u32 *)&GT3P->u0 = t->uv0;
            *(u32 *)&GT3P->u1 = t->uv1;
            *(u16 *)&GT3P->u2 = t->uv2;
            setlen(prim, 9);
            GT3P->code = (sp->hdr.b.mode & 2) | 0x34;
            otz = (((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT3P->r2);
            break;
        }
        case 0x2C: {
            PktFT4 *q = (PktFT4 *)pkt;

            v0 = (ProjVtx *)(vbase + q->v[0]);
            v1 = (ProjVtx *)(vbase + q->v[1]);
            v2 = (ProjVtx *)(vbase + q->v[2]);
            func_80069AD0(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_80069A90((SVECTOR *)(sp->normal + q->n), &v0->col, v0->p);
        gt4:
            prim = sp->prim;
            v3 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[3]);
            sp->prim += sizeof(POLY_GT4);
            gte_strgb(&GT4P->r0);
            func_80069AB4(&v1->col, v1->p);
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            gte_strgb(&GT4P->r1);
            func_80069AB4(&v2->col, v2->p);
            *(u32 *)&GT4P->u0 = ((PktFT4 *)pkt)->uv0;
            *(u32 *)&GT4P->u1 = ((PktFT4 *)pkt)->uv1;
            *(u16 *)&GT4P->u2 = ((PktFT4 *)pkt)->uv2;
            *(u16 *)&GT4P->u3 = ((PktFT4 *)pkt)->uv3;
            gte_strgb(&GT4P->r2);
            func_80069AB4(&v3->col, v3->p);
            setlen(prim, 12);
            GT4P->code = (sp->hdr.b.mode & 2) | 0x3C;
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT4P->r3);
            break;
        }
        case 0x6C: {
            PktFT4 *q = (PktFT4 *)pkt;

            v0 = (ProjVtx *)(vbase + q->v[0]);
            func_80069A90((SVECTOR *)(sp->normal + q->n), &v0->col, v0->p);
            v1 = (ProjVtx *)(vbase + q->v[1]);
            v2 = (ProjVtx *)(vbase + q->v[2]);
            goto gt4;
        }
        }
        pkt += sp->hdr.b.ilen;
    } while (--sp->nprim);
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* AC1 fdat202 func_80064BE8 */
void func_8006A068(SVECTOR *v, s32 n) {
    ProjVtx *p = D_8019D150.vtx;

    do {
        gte_ldv0(v);
        gte_rtps();
        v++;
        p->p = 0;
        gte_stsxy(&p->sxy);
        gte_stszotz(&p->sz);
        p++;
    } while (--n);
}

/* AC1 fdat202 func_80064C3C */
void func_8006A0BC(u16 arg0, s32 arg1, s32 arg2, u16 arg3, s32 arg4) {
    func_8006AD04(arg2);
    if (arg3 == 0) {
        func_8006A244(arg0, arg1, arg4);
    } else {
        func_8006B57C(arg0, arg1, arg3, arg4);
    }
}

/* AC1 fdat202 func_80064CB8: project n of the render global's source vertices into vtx, with IR0 when depth cue
   is on. The do/while (0) blocks weigh p's references as a nested loop's for global-alloc (p takes v1). */
void func_8006A134(s32 n) {
    ProjVtx *p = D_8019D4F0.vtx;
    SVECTOR *v = D_8019D4F0.vtxSrc;
    ProjVtx *q;

    do {
        if (D_8019D4F0.depthCue != 0) {
            gte_ldv0(v);
            gte_rtps();
            v++;
            do {
                gte_stsxy(&p->sxy);
            } while (0);
            gte_stdp(&p->p);
            gte_stszotz(&p->sz);
        } else {
            q = p;
            gte_ldv0(v);
            gte_rtps();
            v++;
            q->p = 0;
            do {
                gte_stsxy(&p->sxy);
            } while (0);
            gte_stszotz(&p->sz);
        }
        do {
            p++;
        } while (0);
    } while (--n);
}

/* AC1 fdat202 func_80058028 */
void func_8006A1E0(long *opz, long sxy0, long sxy1, long sxy2) {
    gte_ldsxy3(sxy0, sxy1, sxy2);
    gte_nclip();
    gte_stopz(opz);
}

/* AC1 fdat202 func_8005911C */
void func_8006A204(SVECTOR *v0, CVECTOR *rgb, long p) {
    gte_ldv0(v0);
    gte_ldrgb(rgb);
    gte_lddp(p);
    gte_ncds();
}

/* AC1 fdat202 func_8005BE04 */
void func_8006A228(CVECTOR *rgb, long p) {
    gte_ldrgb(rgb);
    gte_lddp(p);
    gte_ncds();
}

/* AC1 fdat204 func_800640A4 */
void func_8006A244(u16 arg0, s32 arg1, s32 arg2) {
    u32 *pkt;
    ProjVtx *v0;
    ProjVtx *v1;
    ProjVtx *v2;
    ProjVtx *v3;
    s32 otz;
    u8 *prim;
    u8 *vbase;
    RenderScratchL *sp = (RenderScratchL *)0x1F800000;

    sp->near = 0;
    sp->shift3 = D_8019D4EC + 15;
    sp->shift4 = D_8019D4EC + 3;
    sp->ot = D_8019D4F0.ot + arg1;
    vbase = (u8 *)D_8019D4F0.vtx;
    sp->obj = (TmdObj *)(D_8019D4F0.tmd + (arg0 * 32 + 0xC) - arg0 * 4);
    if (sp->obj->nvert == 0) {
        return;
    }
    func_8006C798();
    gte_ldrgb(&sp->acc);
    if (arg2 != 0) {
        func_8006A134(sp->obj->nvert + sp->obj->nextra);
        sp->nprim = sp->obj->nprim + (sp->obj->unkE & 0x1FF);
    } else {
        func_8006A134(sp->obj->nvert);
        sp->nprim = sp->obj->nprim;
    }
    sp->normal = sp->obj->normal;
    pkt = sp->obj->prim;
    sp->nprim = sp->obj->nprim;
    if (arg2 != 0) {
        sp->nprim += sp->obj->unkE & 0x1FF;
    }
    sp->prim = (u8 *)D_8019D4F0.draw->unk8;
    sp->primEnd = D_8019D4F0.draw->unk4;
    if ((u32)sp->primEnd < (u32)(sp->prim + sp->nprim * 4 + sp->nprim * 16 + sp->nprim * 32)) {
        return;
    }
    while (sp->nprim-- != 0) {
        sp->hdr.word = *pkt++;
        switch (sp->hdr.b.mode & 0xFC) {
        case 0x24: {
            PktFT3 *k = (PktFT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            func_8006A1E0(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv0(sp->normal + k->n);
            gte_lddp(v0->p);
            gte_ncds();
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&FT3P->x0 = v0->sxy;
            *(u32 *)&FT3P->x1 = v1->sxy;
            *(u32 *)&FT3P->x2 = v2->sxy;
            *(u32 *)&FT3P->u0 = k->uv0;
            *(u32 *)&FT3P->u1 = k->uv1;
            *(u16 *)&FT3P->u2 = k->uv2;
            setlen(prim, 7);
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&FT3P->r0);
            FT3P->code = sp->hdr.b.mode & 0xFE;
            break;
        }
        case 0x2C: {
            PktFT4 *k = (PktFT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            func_8006A1E0(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv0(sp->normal + k->n);
            gte_lddp(v0->p);
            gte_ncds();
            prim = sp->prim;
            v3 = (ProjVtx *)(vbase + k->v[3]);
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->u0 = k->uv0;
            *(u32 *)&FT4P->u1 = k->uv1;
            *(u16 *)&FT4P->u2 = k->uv2;
            *(u16 *)&FT4P->u3 = k->uv3;
            setlen(prim, 9);
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&FT4P->r0);
            FT4P->code = sp->hdr.b.mode & 0xFE;
            break;
        }
        case 0x34: {
            PktGT3 *k = (PktGT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->nv[0].v);
            v1 = (ProjVtx *)(vbase + k->nv[1].v);
            v2 = (ProjVtx *)(vbase + k->nv[2].v);
            func_8006A1E0(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv3(sp->normal + k->nv[0].n, sp->normal + k->nv[1].n, sp->normal + k->nv[2].n);
            gte_lddp(v0->p);
            gte_ncdt();
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            *(u32 *)&GT3P->u0 = k->uv0;
            *(u32 *)&GT3P->u1 = k->uv1;
            *(u16 *)&GT3P->u2 = k->uv2;
            setlen(prim, 9);
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb3(&GT3P->r0, &GT3P->r1, &GT3P->r2);
            GT3P->code = sp->hdr.b.mode & 0xFE;
            break;
        }
        case 0x3C: {
            PktGT4 *k = (PktGT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->nv[0].v);
            v1 = (ProjVtx *)(vbase + k->nv[1].v);
            v2 = (ProjVtx *)(vbase + k->nv[2].v);
            func_8006A1E0(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv3(sp->normal + k->nv[0].n, sp->normal + k->nv[1].n, sp->normal + k->nv[2].n);
            gte_lddp(v0->p);
            gte_ncdt();
            prim = sp->prim;
            v3 = (ProjVtx *)(vbase + k->nv[3].v);
            sp->prim += sizeof(POLY_GT4);
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            gte_strgb3(&GT4P->r0, &GT4P->r1, &GT4P->r2);
            gte_ldv0(sp->normal + k->nv[3].n);
            /* retail lights the fourth corner with corner 0's depth-cue value */
            gte_lddp(v0->p);
            gte_ncds();
            *(u32 *)&GT4P->u0 = k->uv0;
            *(u32 *)&GT4P->u1 = k->uv1;
            *(u16 *)&GT4P->u2 = k->uv2;
            *(u16 *)&GT4P->u3 = k->uv3;
            setlen(prim, 12);
            GT4P->code = sp->hdr.b.mode & 0xFE;
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT4P->r3);
            break;
        }
        case 0xA4: {
            PktF3U *k = (PktF3U *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&FT3P->x0 = v0->sxy;
            *(u32 *)&FT3P->x1 = v1->sxy;
            *(u32 *)&FT3P->x2 = v2->sxy;
            *(u32 *)&FT3P->r0 = k->rgb;
            *(u32 *)&FT3P->u0 = k->uv0;
            *(u32 *)&FT3P->u1 = k->uv1;
            *(u16 *)&FT3P->u2 = k->uv2;
            setlen(prim, 7);
            FT3P->code = sp->hdr.b.mode & 0x7F;
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            break;
        }
        case 0xAC: {
            PktF4U *k = (PktF4U *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            v3 = (ProjVtx *)(vbase + k->v[3]);
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->r0 = k->rgb;
            *(u32 *)&FT4P->u0 = k->uv0;
            *(u32 *)&FT4P->u1 = k->uv1;
            *(u16 *)&FT4P->u2 = k->uv2;
            *(u16 *)&FT4P->u3 = k->uv3;
            setlen(prim, 9);
            FT4P->code = sp->hdr.b.mode & 0x7F;
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            break;
        }
        }
        pkt += sp->hdr.b.ilen;
    }
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* AC1 fdat204 func_80064B94 */
void func_8006AD04(u32 arg0) {
    LightScratch *sc = (LightScratch *)0x1F800000;
    PointLight *sl = sc->light;
    VolLight *l = D_8019D4F0.vlight;
    s32 i = D_8019D4F0.nvlight;

    sc->nlights = 0;
    while (--i != -1) {
        if (arg0 & 1) {
            sl->x = l->cpos.vx << D_8019D4EC;
            sl->y = l->cpos.vy << D_8019D4EC;
            sl->z = l->cpos.vz << D_8019D4EC;
            sl->min.vx = l->min.vx << D_8019D4EC;
            sl->max.vx = l->max.vx << D_8019D4EC;
            sl->min.vy = l->min.vy << D_8019D4EC;
            sl->max.vy = l->max.vy << D_8019D4EC;
            sl->min.vz = l->min.vz << D_8019D4EC;
            sl->max.vz = l->max.vz << D_8019D4EC;
            *(u32 *)((u8 *)sl + 0x18) = *(u32 *)&l->col;
            sl->radius = l->radius << D_8019D4EC;
            sl++;
            if (++sc->nlights >= 4) {
                return;
            }
        }
        arg0 >>= 1;
        l++;
    }
}

/* AC1 fdat204 func_80064CC8 */
void func_8006AE3C(ModelInst *model, ModelInfo *info, s32 otOfs, s32 lights, u16 mask, s32 extra,
                   s32 base) {
    ModelScratchL *sp = (ModelScratchL *)0x1F800000;
    AnimPart *p;
    s32 n;
    s32 idx;

    p = model->parts;
    n = info->nparts;
    func_8006AD04(lights);
    {
        u32 *s;
        u32 *d;
        s32 i;
        s = (u32 *)&D_800ABF48;
        d = (u32 *)&sp->S;
        for (i = 5; i != 0; i--) {
            *d++ = *s++;
        }
    }
    sp->S.t[0] = D_800ABF48.t[0];
    sp->S.t[1] = D_800ABF48.t[1];
    sp->S.t[2] = D_800ABF48.t[2];
    for (n--; n != -1; p++, n--) {
        if (p->obj >= 0) {
            gte_SetRotMatrix(&sp->S);
            gte_SetTransMatrix(&sp->S);
            gte_ldlv0(p->world.t);
            gte_rtv0tr();
            gte_stlvnl(&sp->t);
            gte_ldclmv(&p->world.m[0][0]);
            gte_rtir();
            gte_stclmv(&sp->R.m[0][0]);
            gte_ldclmv(&p->world.m[0][1]);
            gte_rtir();
            gte_stclmv(&sp->R.m[0][1]);
            gte_ldclmv(&p->world.m[0][2]);
            gte_rtir();
            gte_stclmv(&sp->R.m[0][2]);
            gte_SetRotMatrix(&sp->R);
            gte_SetTransMatrix((MATRIX *)((u8 *)&sp->t - 0x14));
            idx = p->obj + base;
            D_8019D4F0.vtxSrc = ((TmdObj *)(D_8019D4F0.tmd + (idx * 32 + 0xC) - idx * 4))->vert;
            if (mask == 0) {
                func_8006A244(idx, otOfs, (1 << p->obj) & extra);
            } else {
                func_8006B57C(idx, otOfs, mask, (1 << p->obj) & extra);
            }
        }
    }
}

/* AC1 fdat204 func_80064FD4 */
void func_8006B140(ColorObj *o, u16 mask, s32 extra) {
    ProjVtx *p = D_8019D4F0.vtx;
    SVECTOR *v = D_8019D4F0.vtxSrc;
    s32 n = o->mesh->nvert;
    CVECTOR *ramp;
    CVECTOR *e;
    s32 shift;
    s32 f;
    s32 k;
    s32 nib;
    s32 r;
    s32 g;
    s32 b;

    if (mask == 0xF) {
        ramp = D_8009AE48;
        shift = 0;
    single:
        do {
            gte_ldv0(v);
            gte_rtps();
            f = v->pad & mask;
            if (f != 0) {
                e = &ramp[f >> shift];
                r = o->colL.r + e->r;
                if (r >= 0x100) {
                    p->col.r = 0xFF;
                } else {
                    p->col.r = r;
                }
                g = o->colL.g + e->g;
                if (g >= 0x100) {
                    p->col.g = 0xFF;
                } else {
                    p->col.g = g;
                }
                b = o->colL.b + e->b;
                if (b >= 0x100) {
                    p->col.b = 0xFF;
                } else {
                    p->col.b = b;
                }
            } else {
                p->col = o->colL;
            }
            v++;
            gte_stsxy(&p->sxy);
            gte_stdp(&p->p);
            gte_stszotz(&p->sz);
            p++;
        } while (--n);
    } else if (mask == 0xF0) {
        ramp = D_8009AE88;
        shift = 4;
        goto single;
    } else if (mask == 0xF00) {
        ramp = D_8009AEC8;
        shift = 8;
        goto single;
    } else if (mask == 0xF000) {
        ramp = D_8009AF08;
        shift = 12;
        goto single;
    } else {
        do {
            gte_ldv0(v);
            gte_rtps();
            f = v->pad & mask;
            if (f != 0) {
                k = 4;
                ramp = D_8009AE48;
                r = o->colL.r;
                g = o->colL.g;
                b = o->colL.b;
                for (; k != 0; k--) {
                    nib = f & 0xF;
                    f >>= 4;
                    if (nib != 0) {
                        e = &ramp[nib];
                        r += e->r;
                        g += e->g;
                        b += e->b;
                    }
                    ramp += 0x10;
                }
                if (r >= 0x100) {
                    p->col.r = 0xFF;
                } else {
                    p->col.r = r;
                }
                if (g >= 0x100) {
                    p->col.g = 0xFF;
                } else {
                    p->col.g = g;
                }
                if (b >= 0x100) {
                    p->col.b = 0xFF;
                } else {
                    p->col.b = b;
                }
            } else {
                p->col = o->colL;
            }
            v++;
            gte_stsxy(&p->sxy);
            gte_stdp(&p->p);
            gte_stszotz(&p->sz);
            p++;
        } while (--n);
    }
    if (D_8019D4F0.depthCue == 0) {
        p = D_8019D4F0.vtx;
        n = o->mesh->nvert;
        do {
            p->p = 0;
            p++;
        } while (--n);
    }
    if (extra != 0) {
        n = o->mesh->nextra;
        while (--n != -1) {
            gte_ldv0(v);
            gte_rtps();
            v++;
            gte_stsxy(&p->sxy);
            gte_stdp(&p->p);
            gte_stszotz(&p->sz);
            p++;
        }
    }
}

/* AC1 fdat202 func_80058028 */
void func_8006B4A8(long *opz, long sxy0, long sxy1, long sxy2) {
    gte_ldsxy3(sxy0, sxy1, sxy2);
    gte_nclip();
    gte_stopz(opz);
}

/* AC1 fdat202 func_800590E8 */
void func_8006B4CC(SVECTOR *v, CVECTOR *rgb, long p) {
    gte_ldsv(v);
    gte_ldrgb(rgb);
    gte_lddp(p);
    gte_dpcl();
}

/* AC1 fdat202 func_8005911C */
void func_8006B500(SVECTOR *v0, CVECTOR *rgb, long p) {
    gte_ldv0(v0);
    gte_ldrgb(rgb);
    gte_lddp(p);
    gte_ncds();
}

/* AC1 fdat202 func_80059140 */
void func_8006B524(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, CVECTOR *rgb, long p) {
    gte_ldv3(v0, v1, v2);
    gte_ldrgb(rgb);
    gte_lddp(p);
    gte_ncdt();
}

/* AC1 fdat202 func_80059178 */
void func_8006B55C(SVECTOR *v) {
    gte_stsv(v);
}

/* AC1 fdat202 func_8006611C */
void func_8006B57C(u16 idx, s32 otOfs, u16 mask, s32 extra) {
    u32 *pkt;
    ProjVtx *v0;
    ProjVtx *v1;
    ProjVtx *v2;
    ProjVtx *v3;
    s32 otz;
    u8 *prim;
    u8 *vbase;
    RenderScratchL *sp = (RenderScratchL *)0x1F800000;

    sp->near = 0;
    sp->shift3 = D_8019D4EC + 15;
    sp->shift4 = D_8019D4EC + 3;
    sp->ot = D_8019D4F0.ot + otOfs;
    vbase = (u8 *)D_8019D4F0.vtx;
    sp->obj = (TmdObj *)(D_8019D4F0.tmd + (idx * 32 + 0xC) - idx * 4);
    if (sp->obj->nvert == 0) {
        return;
    }
    func_8006C798();
    func_8006B140((ColorObj *)sp, mask, extra);
    sp->normal = sp->obj->normal;
    pkt = sp->obj->prim;
    if (extra != 0) {
        sp->nprim = sp->obj->nprim + (sp->obj->unkE & 0x1FF);
    } else {
        sp->nprim = sp->obj->nprim;
    }
    sp->prim = (u8 *)D_8019D4F0.draw->unk8;
    sp->primEnd = D_8019D4F0.draw->unk4;
    if ((u32)sp->primEnd < (u32)(sp->prim + sp->nprim * 4 + sp->nprim * 16 + sp->nprim * 32)) {
        return;
    }
    while (sp->nprim-- != 0) {
        sp->hdr.word = *pkt++;
        switch (sp->hdr.b.mode & 0xFD) {
        case 0x25: {
            PktFT3 *k = (PktFT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            func_8006B4A8(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv0(sp->normal + k->n);
            gte_ncs();
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            func_8006B55C(&sp->lit2);
            func_8006B4CC(&sp->lit2, &v0->col, v0->p);
            gte_strgb(&GT3P->r0);
            func_8006B4CC(&sp->lit2, &v1->col, v1->p);
            *(u32 *)&GT3P->u0 = k->uv0;
            *(u32 *)&GT3P->u1 = k->uv1;
            *(u16 *)&GT3P->u2 = k->uv2;
            gte_strgb(&GT3P->r1);
            func_8006B4CC(&sp->lit2, &v2->col, v2->p);
            setlen(prim, 9);
            GT3P->code = (sp->hdr.b.mode & 2) | 0x34;
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT3P->r2);
            break;
        }
        case 0x2D: {
            PktFT4 *k = (PktFT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            func_8006B4A8(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            gte_ldv0(sp->normal + k->n);
            gte_ncs();
            prim = sp->prim;
            v3 = (ProjVtx *)(vbase + k->v[3]);
            sp->prim += sizeof(POLY_GT4);
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            func_8006B55C(&sp->lit2);
            func_8006B4CC(&sp->lit2, &v0->col, v0->p);
            gte_strgb(&GT4P->r0);
            func_8006B4CC(&sp->lit2, &v1->col, v1->p);
            gte_strgb(&GT4P->r1);
            func_8006B4CC(&sp->lit2, &v2->col, v2->p);
            *(u32 *)&GT4P->u0 = k->uv0;
            *(u32 *)&GT4P->u1 = k->uv1;
            *(u16 *)&GT4P->u2 = k->uv2;
            *(u16 *)&GT4P->u3 = k->uv3;
            gte_strgb(&GT4P->r2);
            func_8006B4CC(&sp->lit2, &v3->col, v3->p);
            setlen(prim, 12);
            GT4P->code = (sp->hdr.b.mode & 2) | 0x3C;
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT4P->r3);
            break;
        }
        case 0x35: {
            PktGT3 *k = (PktGT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->nv[0].v);
            v1 = (ProjVtx *)(vbase + k->nv[1].v);
            v2 = (ProjVtx *)(vbase + k->nv[2].v);
            func_8006B4A8(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_8006B500((SVECTOR *)(sp->normal + k->nv[0].n), &v0->col, v0->p);
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            gte_strgb(&GT3P->r0);
            func_8006B500((SVECTOR *)(sp->normal + k->nv[1].n), &v1->col, v1->p);
            /* retail stores corner 1's colour into r0 as well */
            gte_strgb(&GT3P->r0);
            gte_strgb(&GT3P->r1);
            func_8006B500((SVECTOR *)(sp->normal + k->nv[2].n), &v2->col, v2->p);
            *(u32 *)&GT3P->u0 = k->uv0;
            *(u32 *)&GT3P->u1 = k->uv1;
            *(u16 *)&GT3P->u2 = k->uv2;
            setlen(prim, 9);
            GT3P->code = sp->hdr.b.mode & 0xFE;
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT3P->r2);
            break;
        }
        case 0x3D: {
            PktGT4 *k = (PktGT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->nv[0].v);
            v1 = (ProjVtx *)(vbase + k->nv[1].v);
            v2 = (ProjVtx *)(vbase + k->nv[2].v);
            func_8006B4A8(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_8006B500((SVECTOR *)(sp->normal + k->nv[0].n), &v0->col, v0->p);
            v3 = (ProjVtx *)(vbase + k->nv[3].v);
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT4);
            gte_strgb(&GT4P->r0);
            func_8006B500((SVECTOR *)(sp->normal + k->nv[1].n), &v1->col, v1->p);
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            gte_strgb(&GT4P->r1);
            func_8006B500((SVECTOR *)(sp->normal + k->nv[2].n), &v2->col, v2->p);
            gte_strgb(&GT4P->r2);
            func_8006B500((SVECTOR *)(sp->normal + k->nv[3].n), &v3->col, v3->p);
            *(u32 *)&GT4P->u0 = k->uv0;
            *(u32 *)&GT4P->u1 = k->uv1;
            *(u16 *)&GT4P->u2 = k->uv2;
            *(u16 *)&GT4P->u3 = k->uv3;
            setlen(prim, 12);
            GT4P->code = sp->hdr.b.mode & 0xFE;
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT4P->r3);
            break;
        }
        case 0x24: {
            PktFT3 *k = (PktFT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            func_8006B4A8(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_8006B500((SVECTOR *)(sp->normal + k->n), &sp->acc, v0->p);
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&FT3P->x0 = v0->sxy;
            *(u32 *)&FT3P->x1 = v1->sxy;
            *(u32 *)&FT3P->x2 = v2->sxy;
            *(u32 *)&FT3P->u0 = k->uv0;
            *(u32 *)&FT3P->u1 = k->uv1;
            *(u16 *)&FT3P->u2 = k->uv2;
            setlen(prim, 7);
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&FT3P->r0);
            FT3P->code = sp->hdr.b.mode;
            break;
        }
        case 0x2C: {
            PktFT4 *k = (PktFT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            func_8006B4A8(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_8006B500((SVECTOR *)(sp->normal + k->n), &sp->acc, v0->p);
            prim = sp->prim;
            v3 = (ProjVtx *)(vbase + k->v[3]);
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->u0 = k->uv0;
            *(u32 *)&FT4P->u1 = k->uv1;
            *(u16 *)&FT4P->u2 = k->uv2;
            *(u16 *)&FT4P->u3 = k->uv3;
            setlen(prim, 9);
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&FT4P->r0);
            FT4P->code = sp->hdr.b.mode;
            break;
        }
        case 0x34: {
            PktGT3 *k = (PktGT3 *)pkt;

            v0 = (ProjVtx *)(vbase + k->nv[0].v);
            v1 = (ProjVtx *)(vbase + k->nv[1].v);
            v2 = (ProjVtx *)(vbase + k->nv[2].v);
            func_8006B4A8(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_8006B524((SVECTOR *)(sp->normal + k->nv[0].n), (SVECTOR *)(sp->normal + k->nv[1].n),
                          (SVECTOR *)(sp->normal + k->nv[2].n), &sp->acc, v0->p);
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            *(u32 *)&GT3P->u0 = k->uv0;
            *(u32 *)&GT3P->u1 = k->uv1;
            *(u16 *)&GT3P->u2 = k->uv2;
            setlen(prim, 9);
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb3(&GT3P->r0, &GT3P->r1, &GT3P->r2);
            GT3P->code = sp->hdr.b.mode;
            break;
        }
        case 0x3C: {
            PktGT4 *k = (PktGT4 *)pkt;

            v0 = (ProjVtx *)(vbase + k->nv[0].v);
            v1 = (ProjVtx *)(vbase + k->nv[1].v);
            v2 = (ProjVtx *)(vbase + k->nv[2].v);
            func_8006B4A8(&sp->opz, v0->sxy, v1->sxy, v2->sxy);
            if (sp->opz <= 0) break;
            func_8006B524((SVECTOR *)(sp->normal + k->nv[0].n), (SVECTOR *)(sp->normal + k->nv[1].n),
                          (SVECTOR *)(sp->normal + k->nv[2].n), &sp->acc, v0->p);
            prim = sp->prim;
            v3 = (ProjVtx *)(vbase + k->nv[3].v);
            sp->prim += sizeof(POLY_GT4);
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            gte_strgb3(&GT4P->r0, &GT4P->r1, &GT4P->r2);
            /* retail lights the fourth corner with corner 0's depth-cue value */
            func_8006B500((SVECTOR *)(sp->normal + k->nv[3].n), &sp->acc, v0->p);
            *(u32 *)&GT4P->u0 = k->uv0;
            *(u32 *)&GT4P->u1 = k->uv1;
            *(u16 *)&GT4P->u2 = k->uv2;
            *(u16 *)&GT4P->u3 = k->uv3;
            setlen(prim, 12);
            GT4P->code = sp->hdr.b.mode;
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            gte_strgb(&GT4P->r3);
            break;
        }
        case 0xA4: {
            PktF3U *k = (PktF3U *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&FT3P->x0 = v0->sxy;
            *(u32 *)&FT3P->x1 = v1->sxy;
            *(u32 *)&FT3P->x2 = v2->sxy;
            *(u32 *)&FT3P->r0 = k->rgb;
            *(u32 *)&FT3P->u0 = k->uv0;
            *(u32 *)&FT3P->u1 = k->uv1;
            *(u16 *)&FT3P->u2 = k->uv2;
            setlen(prim, 7);
            FT3P->code = sp->hdr.b.mode & 0x7F;
            otz = ((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift3;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            break;
        }
        case 0xAC: {
            PktF4U *k = (PktF4U *)pkt;

            v0 = (ProjVtx *)(vbase + k->v[0]);
            v1 = (ProjVtx *)(vbase + k->v[1]);
            v2 = (ProjVtx *)(vbase + k->v[2]);
            v3 = (ProjVtx *)(vbase + k->v[3]);
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->r0 = k->rgb;
            *(u32 *)&FT4P->u0 = k->uv0;
            *(u32 *)&FT4P->u1 = k->uv1;
            *(u16 *)&FT4P->u2 = k->uv2;
            *(u16 *)&FT4P->u3 = k->uv3;
            setlen(prim, 9);
            FT4P->code = sp->hdr.b.mode & 0x7F;
            otz = (v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4;
            if (sp->near >= otz) break;
            addPrim(sp->ot + otz, prim);
            break;
        }
        }
        pkt += sp->hdr.b.ilen;
    }
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* AC1 fdat202 func_800672A4 */
void func_8006C770(SVECTOR *v0, VECTOR *v1) {
    gte_ldv0(v0);
    gte_rtv0tr();
    gte_stlvnl(v1);
}

/* AC1 fdat202 func_800672CC (its root table indexed from 64) */
void func_8006C798(void) {
    PointLight *l;
    s32 n;
    s32 sum;
    s32 lzc;
    s32 shift;
    s32 idx;
    LightScratch *sp = (LightScratch *)0x1F800000;

    func_8006C770(sp->obj->pos, &sp->pos);
    *(u32 *)&sp->acc = 0x404040;
    n = sp->nlights;
    l = sp->light;
    do {
        sp->d.vx = sp->pos.vx - l->x;
        sp->d.vy = sp->pos.vy - l->y;
        sp->d.vz = sp->pos.vz - l->z;
        gte_ldlvl(&sp->d);
        gte_sqr0();
        gte_stlvnl(&sp->sq);
        sum = sp->sq.vx + sp->sq.vy + sp->sq.vz;
        gte_ldlzc(sum);
        gte_nop();
        gte_stlzc(&lzc);
        lzc &= ~1;
        idx = lzc - 24;
        shift = (31 - lzc) >> 1;
        if (idx <= 0) {
            idx = sum >> (24 - lzc);
        } else {
            idx = sum << idx;
        }
        sum = D_80036AF4[idx - 64] << shift;
        sum = sum / l->radius;
        if (sum > 0x1000) {
            sum = 0x1000;
        }
        gte_lddp(0x1000 - sum);
        gte_ldcv(&l->col);
        gte_gpf12();
        gte_lddp(sum);
        gte_ldcv(&sp->acc);
        gte_gpl12();
        gte_stcv(&sp->acc);
        l++;
    } while (--n);
}

/* AC1 fdat204 func_8006678C: the volume lights on an object's vertices; MOA's bounds are VECTORs, its colour rows
   256 bytes, and D_80036AF4 the square-root table's start (idx - 0x40). */
s32 func_8006C970(VolObj *obj, s32 n) {
    VECTOR lo;
    VECTOR hi;
    s32 lzc;
    SVECTOR *v;
    ProjVtx *p;
    s32 i;
    s32 sum;
    s32 shift;
    s32 idx;
    VolScratch *sp = (VolScratch *)0x1F800000;

    sp->hit = 0;
    sp->count = D_8019D4F0.nvlight;
    if (sp->count != 0) {
        sp->l = D_8019D4F0.vlight;
        sp->box = obj->box;
        do {
            if ((sp->l->flags & 1) && sp->l->owner != obj && sp->l->unkA == 0 &&
                sp->box.min.vx < sp->l->x + sp->l->radius && sp->box.max.vx > sp->l->x - sp->l->radius &&
                sp->box.min.vy < sp->l->y + sp->l->radius && sp->box.max.vy > sp->l->y - sp->l->radius &&
                sp->box.min.vz < sp->l->z + sp->l->radius && sp->box.max.vz > sp->l->z - sp->l->radius) {
                if (sp->hit == 0) {
                    sp->coltab = D_8009AF48 + (obj->flags >> 28) * 256;
                    sp->pos = obj->pos;
                    p = D_8019D4F0.vtx;
                    v = D_8019D4F0.vtxSrc;
                    i = n;
                    do {
                        *(u32 *)&p->col = *(u32 *)(sp->coltab + v->pad);
                        if (v->pad != 0) {
                            p->col.cd = 1;
                        }
                        p++;
                        v++;
                    } while (--i);
                    func_80013EF8(sp->pos.pad << 10, &sp->m);
                    func_80029B24(&sp->m);
                    sp->m.t[0] = sp->m.t[1] = sp->m.t[2] = 0;
                    func_80029BB4(&sp->m);
                }
                sp->rel.vx = (sp->l->x - sp->pos.vx) << 2;
                sp->rel.vy = (sp->l->y - sp->pos.vy) << 2;
                sp->rel.vz = (sp->l->z - sp->pos.vz) << 2;
                gte_ldv0(&sp->rel);
                gte_rtv0tr();
                gte_stlvnl(&sp->t);
                lo.vx = sp->t.vx - (sp->l->radius << 2);
                hi.vx = sp->t.vx + (sp->l->radius << 2);
                lo.vy = sp->t.vy - (sp->l->radius << 2);
                hi.vy = sp->t.vy + (sp->l->radius << 2);
                lo.vz = sp->t.vz - (sp->l->radius << 2);
                hi.vz = sp->t.vz + (sp->l->radius << 2);
                sp->vtx = D_8019D4F0.vtx;
                v = D_8019D4F0.vtxSrc;
                sp->n = n;
                do {
                    if (v->vx > lo.vx && v->vx < hi.vx && v->vy > lo.vy && v->vy < hi.vy &&
                        v->vz > lo.vz && v->vz < hi.vz) {
                        sp->d.vx = v->vx - sp->t.vx;
                        sp->d.vy = v->vy - sp->t.vy;
                        sp->d.vz = v->vz - sp->t.vz;
                        gte_ldlvl(&sp->d);
                        gte_sqr0();
                        gte_stlvnl(&sp->sq);
                        sum = sp->sq.vx + sp->sq.vy + sp->sq.vz;
                        gte_ldlzc(sum);
                        gte_nop();
                        gte_stlzc(&lzc);
                        lzc &= ~1;
                        idx = lzc - 24;
                        shift = (31 - lzc) >> 1;
                        if (idx <= 0) {
                            idx = sum >> (24 - lzc);
                        } else {
                            idx = sum << idx;
                        }
                        sum = D_80036AF4[idx - 0x40] << shift;
                        sum = (sum >> 2) / sp->l->radius;
                        if (sum > 0x1000) {
                            sum = 0x1000;
                        }
                        gte_lddp(0x1000 - sum);
                        gte_ldcv(&sp->l->col);
                        gte_gpf12();
                        gte_lddp(sum);
                        gte_ldcv(&sp->vtx->col);
                        gte_gpl12();
                        gte_stcv(&sp->vtx->col);
                        sp->vtx->col.cd = 1;
                    }
                    v++;
                    sp->vtx++;
                } while (--sp->n);
                sp->hit = 1;
            }
            sp->l++;
        } while (--sp->count);
    }
    return sp->hit;
}

/* AC1 fdat202 func_80067AB4: which volume lights reach the box about p (rxz across, ry up): bit i for
   vlight[i] when the light is on and its cube overlaps. */
s32 func_8006CF88(SVECTOR *p, s32 rxz, s32 ry) {
    s32 n = D_8019D4F0.nvlight;
    s32 bits = 0;
    VolLight *l = &D_8019D4F0.vlight[n];
    s32 i = n;

    while (--i != -1) {
        l--;
        bits <<= 1;
        if (l->unkA == 0 && p->vx - rxz <= l->x + l->radius && p->vx + rxz >= l->x - l->radius &&
            p->vy - ry <= l->y + l->radius && p->vy >= l->y - l->radius &&
            p->vz - rxz <= l->z + l->radius && p->vz + rxz >= l->z - l->radius) {
            bits |= 1;
        }
    }
    return bits;
}

/* AC1 fdat202 func_8005A330 */
void func_8006D07C(SVECTOR *v0, long *sxy, long *p, long *otz) {
    gte_ldv0(v0);
    gte_rtps();
    gte_stsxy(sxy);
    gte_stdp(p);
    gte_stszotz(otz);
}

/* AC1 fdat202 func_80067BE0 (its distance steps 500 and 160) */
void func_8006D0B0(s32 n) {
    ProjVtx *p = D_8019D4F0.vtx;
    SVECTOR *v = D_8019D4F0.vtxSrc;
    ProjScratch *sc = (ProjScratch *)0x1F800000;

    func_8006D07C(v, &sc->s.sxy, &sc->p, &sc->otz);
    v++;
    if (--n != 0) {
        do {
            gte_ldv0(v);
            gte_rtps();
            do {
                p->sz = sc->otz;
                if (sc->otz < 500) {
                    if (sc->otz < 160) {
                        p->zcls = 2;
                        if (sc->otz == 0) {
                            p->clip = 0x1F;
                            break;
                        }
                    } else {
                        p->zcls = 1;
                    }
                } else {
                    p->zcls = 0;
                }
                p->sxy = sc->s.sxy;
                if ((s16)sc->s.h.x < 0) {
                    p->clip = 1;
                } else if ((s16)sc->s.h.x > 320) {
                    p->clip = 2;
                } else {
                    p->clip = 0;
                }
                if ((s16)sc->s.h.y < 0) {
                    p->clip |= 4;
                } else if ((s16)sc->s.h.y > 240) {
                    p->clip |= 8;
                }
            } while (0);
            v++;
            p++;
            gte_stsxy(&sc->s.sxy);
            gte_stszotz(&sc->otz);
        } while (--n);
    }
    do {
        p->sz = sc->otz;
        if (sc->otz < 500) {
            if (sc->otz < 160) {
                p->zcls = 2;
                if (sc->otz == 0) {
                    p->clip = 0x1F;
                    break;
                }
            } else {
                p->zcls = 1;
            }
        } else {
            p->zcls = 0;
        }
        p->sxy = sc->s.sxy;
        if ((s16)sc->s.h.x < 0) {
            p->clip = 1;
        } else if ((s16)sc->s.h.x > 320) {
            p->clip = 2;
        } else {
            p->clip = 0;
        }
        if ((s16)sc->s.h.y >= 0) {
            if ((s16)sc->s.h.y > 240) {
                p->clip |= 8;
            }
        } else {
            p->clip |= 4;
        }
    } while (0);
}

/* AC1 fdat202 func_80067E54 */
long func_8006D31C(long sxy0, long sxy1, long sxy2) {
    long opz;

    gte_ldsxy3(sxy0, sxy1, sxy2);
    gte_nclip();
    gte_stopz(&opz);
    return opz;
}

/* AC1 fdat202 func_8006306C */
void func_8006D348(SVECTOR *v0, CVECTOR *rgb) {
    gte_ldv0(v0);
    gte_ldrgb(rgb);
    gte_nccs();
}

/* AC1 fdat202 func_80067EA4 */
void func_8006D368(CVECTOR *rgb) {
    gte_ldrgb(rgb);
    gte_nccs();
}

void func_8006D380(u16 idx) {
    DivEntry q0[0x100];
    DivEntry q1[0x100];
    DivEntry q2[0x100];
    DivEntry q3[0x100];
    u32 *pkt;
    ProjVtx *v0;
    ProjVtx *v1;
    ProjVtx *v2;
    ProjVtx *v3;
    u8 *prim;
    u8 *vbase;
    u32 z;
    s32 n;
    s32 otz;
    DivScratch *sp = (DivScratch *)0x1F800000;

    sp->obj = (TmdObj *)(D_8019D4F0.tmd + (idx * 32 + 0xC) - idx * 4);
    if (sp->obj->nprim == 0) {
        return;
    }
    sp->nprim = sp->obj->nprim;
    sp->r2 = sp->g2 = sp->b2 = 0x40;
    sp->q[0] = q0;
    sp->q[1] = q1;
    sp->q[2] = q2;
    sp->q[3] = q3;
    sp->shift = D_8019D4E8 + 15;
    sp->shift4 = D_8019D4E8 + 3;
    sp->otbase = D_8019D4F0.ot + 120;
    vbase = (u8 *)D_8019D4F0.vtx;
    func_8006D0B0(sp->obj->nvert);
    sp->normal = sp->obj->normal;
    sp->vsrc = (u8 *)D_8019D4F0.vtxSrc;
    pkt = sp->obj->prim;
    sp->prim = (u8 *)D_8019D4F0.draw->unk8;
    sp->primEnd = D_8019D4F0.draw->unk4;
    do {
        sp->hdr.word = *pkt++;
        switch (sp->hdr.b.mode & 0xFC) {
        case 0x24:
            v0 = (ProjVtx *)(vbase + ((PktFT3 *)pkt)->v[0]);
            v1 = (ProjVtx *)(vbase + ((PktFT3 *)pkt)->v[1]);
            v2 = (ProjVtx *)(vbase + ((PktFT3 *)pkt)->v[2]);
            if (v0->clip & v1->clip & v2->clip) break;
            z = v0->zcls | v1->zcls | v2->zcls;
            if (z != 0) goto near3;
        ft3:
            if ((v0->clip | v1->clip | v2->clip) == 0x1F) break;
            if (func_8006D31C(v0->sxy, v1->sxy, v2->sxy) <= 0) break;
            if (v0->col.cd | v1->col.cd | v2->col.cd) goto gt3;
            gte_ldv0(sp->normal + ((PktFT3 *)pkt)->n);
            gte_ldrgb(&sp->r2);
            gte_nccs();
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&FT3P->x0 = v0->sxy;
            *(u32 *)&FT3P->x1 = v1->sxy;
            *(u32 *)&FT3P->x2 = v2->sxy;
            *(u32 *)&FT3P->u0 = ((PktFT3 *)pkt)->uv0;
            *(u32 *)&FT3P->u1 = ((PktFT3 *)pkt)->uv1;
            *(u16 *)&FT3P->u2 = ((PktFT3 *)pkt)->uv2;
            setlen(prim, 7);
            gte_strgb(&FT3P->r0);
            FT3P->code = sp->hdr.b.mode;
            otz = (((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->otbase + otz, prim);
            break;
        gt3:
            func_8006D348((SVECTOR *)(sp->normal + ((PktFT3 *)pkt)->n), &v0->col);
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            gte_strgb(&GT3P->r0);
            func_8006D368(&v1->col);
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            gte_strgb(&GT3P->r1);
            func_8006D368(&v2->col);
            *(u32 *)&GT3P->u0 = ((PktFT3 *)pkt)->uv0;
            *(u32 *)&GT3P->u1 = ((PktFT3 *)pkt)->uv1;
            *(u16 *)&GT3P->u2 = ((PktFT3 *)pkt)->uv2;
            setlen(prim, 9);
            GT3P->code = (sp->hdr.b.mode & 2) | 0x34;
            gte_strgb(&GT3P->r2);
            otz = (((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->otbase + otz, prim);
            break;
        near3:
            if (z < 2) {
                n = sp->hdr.b.flag & 7;
                if (n == 0) goto ft3;
                if (func_8006D31C(v0->sxy, v1->sxy, v2->sxy) <= 0) break;
            } else {
                n = sp->hdr.b.flag >> 3;
                if (n == 0) goto ft3;
            }
            if ((v0->col.cd | v1->col.cd | v2->col.cd) == 0) {
                DIV_QUEUE(1, n);
            } else {
                DIV_QUEUE(3, n);
            }
            break;
        case 0x2C:
            v0 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[0]);
            v1 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[1]);
            v2 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[2]);
            v3 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[3]);
            if (v0->clip & v1->clip & v2->clip & v3->clip) break;
            z = v0->zcls | v1->zcls | v2->zcls | v3->zcls;
            if (z != 0) goto near4;
        ft4:
            if ((v0->clip | v1->clip | v2->clip | v3->clip) == 0x1F) break;
            if (func_8006D31C(v0->sxy, v1->sxy, v2->sxy) <= 0) break;
            if (v0->col.cd | v1->col.cd | v2->col.cd | v3->col.cd) goto gt4;
            gte_ldv0(sp->normal + ((PktFT4 *)pkt)->n);
            gte_ldrgb(&sp->r2);
            gte_nccs();
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->u0 = ((PktFT4 *)pkt)->uv0;
            *(u32 *)&FT4P->u1 = ((PktFT4 *)pkt)->uv1;
            *(u16 *)&FT4P->u2 = ((PktFT4 *)pkt)->uv2;
            *(u16 *)&FT4P->u3 = ((PktFT4 *)pkt)->uv3;
            setlen(prim, 9);
            gte_strgb(&FT4P->r0);
            FT4P->code = sp->hdr.b.mode;
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->otbase + otz, prim);
            break;
        gt4:
            func_8006D348((SVECTOR *)(sp->normal + ((PktFT4 *)pkt)->n), &v0->col);
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT4);
            gte_strgb(&GT4P->r0);
            func_8006D368(&v1->col);
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            gte_strgb(&GT4P->r1);
            func_8006D368(&v2->col);
            *(u32 *)&GT4P->u0 = ((PktFT4 *)pkt)->uv0;
            *(u32 *)&GT4P->u1 = ((PktFT4 *)pkt)->uv1;
            *(u16 *)&GT4P->u2 = ((PktFT4 *)pkt)->uv2;
            *(u16 *)&GT4P->u3 = ((PktFT4 *)pkt)->uv3;
            gte_strgb(&GT4P->r2);
            func_8006D368(&v3->col);
            setlen(prim, 12);
            GT4P->code = (sp->hdr.b.mode & 2) | 0x3C;
            gte_strgb(&GT4P->r3);
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->otbase + otz, prim);
            break;
        near4:
            if (z < 2) {
                n = sp->hdr.b.flag & 7;
                if (n == 0) goto ft4;
                if (func_8006D31C(v0->sxy, v1->sxy, v2->sxy) <= 0) break;
            } else {
                n = sp->hdr.b.flag >> 3;
                if (n == 0) goto ft4;
            }
            if ((v0->col.cd | v1->col.cd | v2->col.cd | v3->col.cd) == 0) {
                DIV_QUEUE(0, n);
            } else {
                DIV_QUEUE(2, n);
            }
            break;
        case 0x6C:
            v0 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[0]);
            v1 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[1]);
            v2 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[2]);
            v3 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[3]);
            if (v0->clip & v1->clip & v2->clip & v3->clip) break;
            z = v0->zcls | v1->zcls | v2->zcls | v3->zcls;
            if (z != 0) goto near6c;
        ft4b:
            if ((v0->clip | v1->clip | v2->clip | v3->clip) == 0x1F) break;
            if (v0->col.cd | v1->col.cd | v2->col.cd | v3->col.cd) goto gt4;
            gte_ldv0(sp->normal + ((PktFT4 *)pkt)->n);
            gte_ldrgb(&sp->r2);
            gte_nccs();
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->u0 = ((PktFT4 *)pkt)->uv0;
            *(u32 *)&FT4P->u1 = ((PktFT4 *)pkt)->uv1;
            *(u16 *)&FT4P->u2 = ((PktFT4 *)pkt)->uv2;
            *(u16 *)&FT4P->u3 = ((PktFT4 *)pkt)->uv3;
            setlen(prim, 9);
            gte_strgb(&FT4P->r0);
            FT4P->code = sp->hdr.b.mode & 0xBF;
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->otbase + otz, prim);
            break;
        near6c:
            if (z < 2) {
                n = sp->hdr.b.flag & 7;
            } else {
                n = sp->hdr.b.flag >> 3;
            }
            if (n == 0) goto ft4b;
            if ((v0->col.cd | v1->col.cd | v2->col.cd | v3->col.cd) == 0) {
                DIV_QUEUE(0, n);
            } else {
                DIV_QUEUE(2, n);
            }
            break;
        }
        pkt += sp->hdr.b.ilen;
    } while (--sp->nprim);
    sp->shift -= 14;
    sp->q[1]->pkt = NULL;
    func_8006F2F4(q1);
    sp->q[0]->pkt = NULL;
    func_8006FB84(q0);
    sp->q[3]->pkt = NULL;
    func_80071828(q3);
    sp->q[2]->pkt = NULL;
    func_80072320(q2);
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* AC1 fdat202 func_8005A330 */
void func_8006DE80(SVECTOR *v0, long *sxy, long *p, long *otz) {
    gte_ldv0(v0);
    gte_rtps();
    gte_stsxy(sxy);
    gte_stdp(p);
    gte_stszotz(otz);
}

/* AC1 fdat202 func_80067BE0 (its distance steps 500 and 160) */
void func_8006DEB4(s32 n) {
    ProjVtx *p = D_8019D4F0.vtx;
    SVECTOR *v = D_8019D4F0.vtxSrc;
    ProjScratch *sc = (ProjScratch *)0x1F800000;

    func_8006DE80(v, &sc->s.sxy, &sc->p, &sc->otz);
    v++;
    if (--n != 0) {
        do {
            gte_ldv0(v);
            gte_rtps();
            do {
                p->sz = sc->otz;
                if (sc->otz < 500) {
                    if (sc->otz < 160) {
                        p->zcls = 2;
                        if (sc->otz == 0) {
                            p->clip = 0x1F;
                            break;
                        }
                    } else {
                        p->zcls = 1;
                    }
                } else {
                    p->zcls = 0;
                }
                p->sxy = sc->s.sxy;
                if ((s16)sc->s.h.x < 0) {
                    p->clip = 1;
                } else if ((s16)sc->s.h.x > 320) {
                    p->clip = 2;
                } else {
                    p->clip = 0;
                }
                if ((s16)sc->s.h.y < 0) {
                    p->clip |= 4;
                } else if ((s16)sc->s.h.y > 240) {
                    p->clip |= 8;
                }
            } while (0);
            v++;
            p++;
            gte_stsxy(&sc->s.sxy);
            gte_stszotz(&sc->otz);
        } while (--n);
    }
    do {
        p->sz = sc->otz;
        if (sc->otz < 500) {
            if (sc->otz < 160) {
                p->zcls = 2;
                if (sc->otz == 0) {
                    p->clip = 0x1F;
                    break;
                }
            } else {
                p->zcls = 1;
            }
        } else {
            p->zcls = 0;
        }
        p->sxy = sc->s.sxy;
        if ((s16)sc->s.h.x < 0) {
            p->clip = 1;
        } else if ((s16)sc->s.h.x > 320) {
            p->clip = 2;
        } else {
            p->clip = 0;
        }
        if ((s16)sc->s.h.y >= 0) {
            if ((s16)sc->s.h.y > 240) {
                p->clip |= 8;
            }
        } else {
            p->clip |= 4;
        }
    } while (0);
}

/* AC1 fdat202 func_80068CB8 */
long func_8006E120(long *opz, long sxy0, long sxy1, long sxy2) {
    gte_ldsxy3(sxy0, sxy1, sxy2);
    gte_nclip();
    gte_stopz(opz);
    return *opz;
}

/* AC1 fdat202 func_8006306C */
void func_8006E148(SVECTOR *v0, CVECTOR *rgb) {
    gte_ldv0(v0);
    gte_ldrgb(rgb);
    gte_nccs();
}

/* AC1 fdat202 func_80067EA4 */
void func_8006E168(CVECTOR *rgb) {
    gte_ldrgb(rgb);
    gte_nccs();
}

void func_8006E180(u16 idx, s32 palette) {
    DivEntry q0[0x100];
    DivEntry q1[0x100];
    DivEntry q2[0x100];
    DivEntry q3[0x100];
    u32 *pkt;
    ProjVtx *v0;
    ProjVtx *v1;
    ProjVtx *v2;
    ProjVtx *v3;
    u8 *prim;
    u8 *vbase;
    u32 z;
    s32 n;
    s32 otz;
    DivScratch *sp = (DivScratch *)0x1F800000;

    sp->r2 = sp->g2 = sp->b2 = 0x40;
    sp->q[0] = q0;
    sp->q[1] = q1;
    sp->q[2] = q2;
    sp->q[3] = q3;
    sp->shift = D_8019D4E8 + 15;
    sp->shift4 = D_8019D4E8 + 3;
    sp->otbase = D_8019D4F0.ot + 120;
    vbase = (u8 *)D_8019D4F0.vtx;
    sp->obj = (TmdObj *)(D_8019D4F0.tmd + (idx * 32 + 0xC) - idx * 4);
    func_8006DEB4(sp->obj->nvert);
    sp->normal = sp->obj->normal;
    sp->vsrc = (u8 *)D_8019D4F0.vtxSrc;
    sp->coltab = D_8009AF48 + palette * 256;
    pkt = sp->obj->prim;
    sp->nprim = sp->obj->nprim;
    sp->prim = (u8 *)D_8019D4F0.draw->unk8;
    sp->primEnd = D_8019D4F0.draw->unk4;
    while (sp->nprim-- != 0) {
        sp->hdr.word = *pkt++;
        switch (sp->hdr.b.mode & 0xFD) {
        case 0x24: {
            v0 = (ProjVtx *)(vbase + ((PktFT3 *)pkt)->v[0]);
            v1 = (ProjVtx *)(vbase + ((PktFT3 *)pkt)->v[1]);
            v2 = (ProjVtx *)(vbase + ((PktFT3 *)pkt)->v[2]);
            if (v0->clip & v1->clip & v2->clip) break;
            z = v0->zcls | v1->zcls | v2->zcls;
            if (z != 0) goto near3;
        ft3:
            if ((v0->clip | v1->clip | v2->clip) == 0x1F) break;
            if (func_8006E120(&sp->opz, v0->sxy, v1->sxy, v2->sxy) <= 0) break;
            gte_ldv0(sp->normal + ((PktFT3 *)pkt)->n);
            gte_ldrgb(&sp->r2);
            gte_nccs();
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT3);
            *(u32 *)&FT3P->x0 = v0->sxy;
            *(u32 *)&FT3P->x1 = v1->sxy;
            *(u32 *)&FT3P->x2 = v2->sxy;
            *(u32 *)&FT3P->u0 = ((PktFT3 *)pkt)->uv0;
            *(u32 *)&FT3P->u1 = ((PktFT3 *)pkt)->uv1;
            *(u16 *)&FT3P->u2 = ((PktFT3 *)pkt)->uv2;
            setlen(prim, 7);
            gte_strgb(&FT3P->r0);
            FT3P->code = sp->hdr.b.mode;
            otz = (((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->otbase + otz, prim);
            break;
        near3:
            if (z < 2) {
                n = sp->hdr.b.flag & 7;
                if (n == 0) goto ft3;
                if (func_8006E120(&sp->opz, v0->sxy, v1->sxy, v2->sxy) <= 0) break;
            } else {
                n = sp->hdr.b.flag >> 3;
                if (n == 0) goto ft3;
            }
            DIV_QUEUE(1, n);
            break;
        }
        case 0x2C: {
            v0 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[0]);
            v1 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[1]);
            v2 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[2]);
            v3 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[3]);
            if (v0->clip & v1->clip & v2->clip & v3->clip) break;
            z = v0->zcls | v1->zcls | v2->zcls | v3->zcls;
            if (z != 0) goto near4;
        ft4:
            if ((v0->clip | v1->clip | v2->clip | v3->clip) == 0x1F) break;
            if (func_8006E120(&sp->opz, v0->sxy, v1->sxy, v2->sxy) <= 0) break;
            gte_ldv0(sp->normal + ((PktFT4 *)pkt)->n);
            gte_ldrgb(&sp->r2);
            gte_nccs();
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->u0 = ((PktFT4 *)pkt)->uv0;
            *(u32 *)&FT4P->u1 = ((PktFT4 *)pkt)->uv1;
            *(u16 *)&FT4P->u2 = ((PktFT4 *)pkt)->uv2;
            *(u16 *)&FT4P->u3 = ((PktFT4 *)pkt)->uv3;
            setlen(prim, 9);
            gte_strgb(&FT4P->r0);
            FT4P->code = sp->hdr.b.mode;
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->otbase + otz, prim);
            break;
        near4:
            if (z < 2) {
                n = sp->hdr.b.flag & 7;
                if (n == 0) goto ft4;
                if (func_8006E120(&sp->opz, v0->sxy, v1->sxy, v2->sxy) <= 0) break;
            } else {
                n = sp->hdr.b.flag >> 3;
                if (n == 0) goto ft4;
            }
            DIV_QUEUE(0, n);
            break;
        }
        case 0x25: {
            v0 = (ProjVtx *)(vbase + ((PktFT3 *)pkt)->v[0]);
            v1 = (ProjVtx *)(vbase + ((PktFT3 *)pkt)->v[1]);
            v2 = (ProjVtx *)(vbase + ((PktFT3 *)pkt)->v[2]);
            if (v0->clip & v1->clip & v2->clip) break;
            z = v0->zcls | v1->zcls | v2->zcls;
            if (z != 0) goto neargt3;
        gt3:
            if ((v0->clip | v1->clip | v2->clip) == 0x1F) break;
            if (func_8006E120(&sp->opz, v0->sxy, v1->sxy, v2->sxy) <= 0) break;
            func_8006E148((SVECTOR *)(sp->normal + ((PktFT3 *)pkt)->n), DIV_PALCOL(((PktFT3 *)pkt)->v[0]));
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT3);
            gte_strgb(&GT3P->r0);
            func_8006E168(DIV_PALCOL(((PktFT3 *)pkt)->v[1]));
            *(u32 *)&GT3P->x0 = v0->sxy;
            *(u32 *)&GT3P->x1 = v1->sxy;
            *(u32 *)&GT3P->x2 = v2->sxy;
            gte_strgb(&GT3P->r1);
            func_8006E168(DIV_PALCOL(((PktFT3 *)pkt)->v[2]));
            *(u32 *)&GT3P->u0 = ((PktFT3 *)pkt)->uv0;
            *(u32 *)&GT3P->u1 = ((PktFT3 *)pkt)->uv1;
            *(u16 *)&GT3P->u2 = ((PktFT3 *)pkt)->uv2;
            setlen(prim, 9);
            GT3P->code = (sp->hdr.b.mode & 2) | 0x34;
            gte_strgb(&GT3P->r2);
            otz = (((v0->sz + v1->sz + v2->sz) * 0x1555) >> sp->shift) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->otbase + otz, prim);
            break;
        neargt3:
            if (z < 2) {
                n = sp->hdr.b.flag & 7;
                if (n == 0) goto gt3;
                if (func_8006E120(&sp->opz, v0->sxy, v1->sxy, v2->sxy) <= 0) break;
            } else {
                n = sp->hdr.b.flag >> 3;
                if (n == 0) goto gt3;
            }
            DIV_QUEUE(3, n);
            break;
        }
        case 0x2D: {
            v0 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[0]);
            v1 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[1]);
            v2 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[2]);
            v3 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[3]);
            if (v0->clip & v1->clip & v2->clip & v3->clip) break;
            z = v0->zcls | v1->zcls | v2->zcls | v3->zcls;
            if (z != 0) goto neargt4;
        gt4:
            if ((v0->clip | v1->clip | v2->clip | v3->clip) == 0x1F) break;
            if (func_8006E120(&sp->opz, v0->sxy, v1->sxy, v2->sxy) <= 0) break;
            func_8006E148((SVECTOR *)(sp->normal + ((PktFT4 *)pkt)->n), DIV_PALCOL(((PktFT4 *)pkt)->v[0]));
            prim = sp->prim;
            sp->prim += sizeof(POLY_GT4);
            gte_strgb(&GT4P->r0);
            func_8006E168(DIV_PALCOL(((PktFT4 *)pkt)->v[1]));
            *(u32 *)&GT4P->x0 = v0->sxy;
            *(u32 *)&GT4P->x1 = v1->sxy;
            *(u32 *)&GT4P->x2 = v2->sxy;
            *(u32 *)&GT4P->x3 = v3->sxy;
            gte_strgb(&GT4P->r1);
            func_8006E168(DIV_PALCOL(((PktFT4 *)pkt)->v[2]));
            *(u32 *)&GT4P->u0 = ((PktFT4 *)pkt)->uv0;
            *(u32 *)&GT4P->u1 = ((PktFT4 *)pkt)->uv1;
            *(u16 *)&GT4P->u2 = ((PktFT4 *)pkt)->uv2;
            *(u16 *)&GT4P->u3 = ((PktFT4 *)pkt)->uv3;
            gte_strgb(&GT4P->r2);
            func_8006E168(DIV_PALCOL(((PktFT4 *)pkt)->v[3]));
            setlen(prim, 12);
            GT4P->code = (sp->hdr.b.mode & 2) | 0x3C;
            gte_strgb(&GT4P->r3);
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->otbase + otz, prim);
            break;
        neargt4:
            if (z < 2) {
                n = sp->hdr.b.flag & 7;
                if (n == 0) goto gt4;
                if (func_8006E120(&sp->opz, v0->sxy, v1->sxy, v2->sxy) <= 0) break;
            } else {
                n = sp->hdr.b.flag >> 3;
                if (n == 0) goto gt4;
            }
            DIV_QUEUE(2, n);
            break;
        }
        case 0x6C: {
            v0 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[0]);
            v1 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[1]);
            v2 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[2]);
            v3 = (ProjVtx *)(vbase + ((PktFT4 *)pkt)->v[3]);
            if (v0->clip & v1->clip & v2->clip & v3->clip) break;
            z = v0->zcls | v1->zcls | v2->zcls | v3->zcls;
            if (z != 0) goto near6c;
        ft4b:
            if ((v0->clip | v1->clip | v2->clip | v3->clip) == 0x1F) break;
            gte_ldv0(sp->normal + ((PktFT4 *)pkt)->n);
            gte_ldrgb(&sp->r2);
            gte_nccs();
            prim = sp->prim;
            sp->prim += sizeof(POLY_FT4);
            *(u32 *)&FT4P->x0 = v0->sxy;
            *(u32 *)&FT4P->x1 = v1->sxy;
            *(u32 *)&FT4P->x2 = v2->sxy;
            *(u32 *)&FT4P->x3 = v3->sxy;
            *(u32 *)&FT4P->u0 = ((PktFT4 *)pkt)->uv0;
            *(u32 *)&FT4P->u1 = ((PktFT4 *)pkt)->uv1;
            *(u16 *)&FT4P->u2 = ((PktFT4 *)pkt)->uv2;
            *(u16 *)&FT4P->u3 = ((PktFT4 *)pkt)->uv3;
            setlen(prim, 9);
            gte_strgb(&FT4P->r0);
            FT4P->code = sp->hdr.b.mode & 0xBF;
            otz = ((v0->sz + v1->sz + v2->sz + v3->sz) >> sp->shift4) + (s8)sp->hdr.b.zbias * 4;
            addPrim(sp->otbase + otz, prim);
            break;
        near6c:
            if (z < 2) {
                n = sp->hdr.b.flag & 7;
            } else {
                n = sp->hdr.b.flag >> 3;
            }
            if (n == 0) goto ft4b;
            DIV_QUEUE(0, n);
            break;
        }
        }
        pkt += sp->hdr.b.ilen;
    }
    sp->shift -= 14;
    sp->q[1]->pkt = NULL;
    func_8006F2F4(q1);
    sp->q[0]->pkt = NULL;
    func_8006FB84(q0);
    sp->q[3]->pkt = NULL;
    func_80070400(q3);
    sp->q[2]->pkt = NULL;
    func_80070F20(q2);
    D_8019D4F0.draw->unk8 = (s32)sp->prim;
}

/* AC1 fdat202 func_80069A5C (the children written through t[1], the colour word read as a member) */
void func_8006EE78(DivTri *t, s32 depth) {
    POLY_FT3 *prim;

    if ((t->v[0]->sz | t->v[1]->sz | t->v[2]->sz) == 0) {
        return;
    }
    if (depth == 0) {
        if (t->v[0]->sz < 40 || t->v[1]->sz < 40 || t->v[2]->sz < 40) {
            return;
        }
        prim = (POLY_FT3 *)DSCRATCH->prim;
        DSCRATCH->prim += sizeof(POLY_FT3);
        *(u32 *)&prim->x0 = t->v[0]->sxy;
        *(u32 *)&prim->x1 = t->v[1]->sxy;
        *(u32 *)&prim->x2 = t->v[2]->sxy;
        *(u32 *)&prim->u0 = *(u16 *)&t->v[0]->u | DSCRATCH->clut.w;
        *(u32 *)&prim->u1 = *(u16 *)&t->v[1]->u | DSCRATCH->tpage.w;
        *(u16 *)&prim->u2 = *(u16 *)&t->v[2]->u;
        *(u32 *)&prim->r0 = ((DivScratchRgb *)DSCRATCH)->rgbc;
        setlen(prim, 7);
        prim->code = DSCRATCH->code2;
        addPrim(DSCRATCH->ot + (t->v[0]->sz >> DSCRATCH->shift), prim);
        return;
    }
    t->mid[0].x = (t->v[0]->x + t->v[1]->x) >> 1;
    t->mid[0].y = (t->v[0]->y + t->v[1]->y) >> 1;
    t->mid[0].z = (t->v[0]->z + t->v[1]->z) >> 1;
    gte_ldv0(&t->mid[0]);
    gte_rtps();
    t->mid[0].u = (t->v[0]->u + t->v[1]->u) >> 1;
    t->mid[0].v = (t->v[0]->v + t->v[1]->v) >> 1;
    gte_stsxy(&t->mid[0].sxy);
    gte_stszotz(&t->mid[0].sz);
    t->mid[1].x = (t->v[1]->x + t->v[2]->x) >> 1;
    t->mid[1].y = (t->v[1]->y + t->v[2]->y) >> 1;
    t->mid[1].z = (t->v[1]->z + t->v[2]->z) >> 1;
    gte_ldv0(&t->mid[1]);
    gte_rtps();
    t->mid[1].u = (t->v[1]->u + t->v[2]->u) >> 1;
    t->mid[1].v = (t->v[1]->v + t->v[2]->v) >> 1;
    gte_stsxy(&t->mid[1].sxy);
    gte_stszotz(&t->mid[1].sz);
    t->mid[2].x = (t->v[2]->x + t->v[0]->x) >> 1;
    t->mid[2].y = (t->v[2]->y + t->v[0]->y) >> 1;
    t->mid[2].z = (t->v[2]->z + t->v[0]->z) >> 1;
    gte_ldv0(&t->mid[2]);
    gte_rtps();
    t->mid[2].u = (t->v[2]->u + t->v[0]->u) >> 1;
    t->mid[2].v = (t->v[2]->v + t->v[0]->v) >> 1;
    gte_stsxy(&t->mid[2].sxy);
    gte_stszotz(&t->mid[2].sz);
    depth--;
    t[1].v[0] = &t->mid[0];
    t[1].v[1] = &t->mid[2];
    t[1].v[2] = t->v[0];
    func_8006EE78(t + 1, depth);
    t[1].v[2] = &t->mid[1];
    t[1].v[1] = t->v[1];
    func_8006EE78(t + 1, depth);
    t[1].v[1] = &t->mid[2];
    t[1].v[0] = t->v[2];
    func_8006EE78(t + 1, depth);
    t[1].v[0] = &t->mid[2];
    t[1].v[1] = &t->mid[0];
    func_8006EE78(t + 1, depth);
}

/* AC1 fdat202 func_80069F04: the last corner's sxy through a temp as func_800704C0; uv1 read as a scalar
   (`(u8 *)pkt + 4`) keeps its load behind the uv0 store */
void func_8006F2F4(DivEntry *e) {
    PktFT3 *pkt;
    ProjVtx *p0;
    ProjVtx *p1;
    ProjVtx *p2;
    u8 *vbase;
    s32 t;
    DivScratch *sp = (DivScratch *)0x1F800000;

    sp->root.v[0] = &sp->rv[0];
    sp->root.v[1] = &sp->rv[1];
    sp->root.v[2] = &sp->rv[2];
    sp->tpage.h[0] = 0;
    sp->clut.h[0] = 0;
    vbase = (u8 *)D_8019D4F0.vtx;
    for (; e->pkt != NULL; e++) {
        pkt = e->pkt;
        p0 = (ProjVtx *)(vbase + pkt->v[0]);
        p1 = (ProjVtx *)(vbase + pkt->v[1]);
        p2 = (ProjVtx *)(vbase + pkt->v[2]);
        gte_ldv0(sp->normal + pkt->n);
        gte_ldrgb(&sp->r2);
        gte_nccs();
        sp->rv[0].sxy = p0->sxy;
        sp->rv[1].sxy = p1->sxy;
        t = p2->sxy;
        sp->rv[0].sz = p0->sz;
        sp->rv[1].sz = p1->sz;
        sp->rv[2].sz = p2->sz;
        sp->rv[2].sxy = t;
        *(SVECTOR *)&sp->rv[0] = *(SVECTOR *)(sp->vsrc + (pkt->v[0] >> 1));
        *(SVECTOR *)&sp->rv[1] = *(SVECTOR *)(sp->vsrc + (pkt->v[1] >> 1));
        *(SVECTOR *)&sp->rv[2] = *(SVECTOR *)(sp->vsrc + (pkt->v[2] >> 1));
        *(u32 *)&sp->rv[0].u = pkt->uv0;
        *(u32 *)&sp->rv[1].u = *(u32 *)((u8 *)pkt + 4);
        *(u32 *)&sp->rv[2].u = *(u32 *)&pkt->uv2;
        sp->clut.h[1] = ((u16 *)pkt)[1];
        sp->tpage.h[1] = ((u16 *)pkt)[3];
        gte_strgb(&sp->r);
        sp->code2 = (e->mode & 2) | 0x24;
        sp->ot = sp->otbase + e->zbias * 4;
        func_8006EE78(&sp->root, e->depth);
    }
}

/* AC1 fdat202 func_8006A13C (the children written through t[1], the colour word read as a member) */
void func_8006F504(DivQuad *t, s32 depth) {
    POLY_FT4 *prim;

    if ((t->v[0]->sz | t->v[1]->sz | t->v[2]->sz | t->v[3]->sz) == 0) {
        return;
    }
    if (depth == 0) {
        if (t->v[0]->sz < 40 || t->v[1]->sz < 40 || t->v[2]->sz < 40 || t->v[3]->sz < 40) {
            return;
        }
        prim = (POLY_FT4 *)DSCRATCH->prim;
        DSCRATCH->prim += sizeof(POLY_FT4);
        *(u32 *)&prim->x0 = t->v[0]->sxy;
        *(u32 *)&prim->x1 = t->v[1]->sxy;
        *(u32 *)&prim->x2 = t->v[2]->sxy;
        *(u32 *)&prim->x3 = t->v[3]->sxy;
        *(u32 *)&prim->u0 = *(u16 *)&t->v[0]->u | DSCRATCH->clut.w;
        *(u32 *)&prim->u1 = *(u16 *)&t->v[1]->u | DSCRATCH->tpage.w;
        *(u16 *)&prim->u2 = *(u16 *)&t->v[2]->u;
        *(u16 *)&prim->u3 = *(u16 *)&t->v[3]->u;
        *(u32 *)&prim->r0 = ((DivScratchRgb *)DSCRATCH)->rgbc;
        setlen(prim, 9);
        prim->code = DSCRATCH->code2;
        addPrim(DSCRATCH->ot + ((t->v[0]->sz + t->v[1]->sz + t->v[2]->sz + t->v[3]->sz) >> DSCRATCH->shift4),
                prim);
        return;
    }
    DIV_MID_FLAT(t->mid[0], t->v[0], t->v[1]);
    DIV_MID_FLAT(t->mid[1], t->v[0], t->v[2]);
    DIV_MID_FLAT(t->mid[2], t->v[3], t->v[1]);
    DIV_MID_FLAT(t->mid[3], t->v[3], t->v[2]);
    t->mid[4].x = (t->mid[0].x + t->mid[3].x) >> 1;
    t->mid[4].y = (t->mid[0].y + t->mid[3].y) >> 1;
    t->mid[4].z = (t->mid[0].z + t->mid[3].z) >> 1;
    gte_ldv0(&t->mid[4]);
    gte_rtps();
    t->mid[4].u = (t->mid[0].u + t->mid[3].u) >> 1;
    t->mid[4].v = (t->mid[0].v + t->mid[3].v) >> 1;
    gte_stsxy(&t->mid[4].sxy);
    gte_stszotz(&t->mid[4].sz);
    depth--;
    t[1].v[0] = &t->mid[0];
    t[1].v[1] = &t->mid[4];
    t[1].v[2] = t->v[0];
    t[1].v[3] = &t->mid[1];
    func_8006F504(t + 1, depth);
    t[1].v[1] = t->v[1];
    t[1].v[2] = &t->mid[4];
    t[1].v[3] = &t->mid[2];
    func_8006F504(t + 1, depth);
    t[1].v[0] = &t->mid[3];
    t[1].v[1] = &t->mid[4];
    t[1].v[2] = t->v[3];
    func_8006F504(t + 1, depth);
    t[1].v[1] = t->v[2];
    t[1].v[2] = &t->mid[4];
    t[1].v[3] = &t->mid[1];
    func_8006F504(t + 1, depth);
}

/* AC1 fdat202 func_8006A7EC: the last corner's sxy goes through a temp stored after its sz (retail's
   delay-slot load and late store) */
void func_8006FB84(DivEntry *e) {
    PktFT4 *pkt;
    ProjVtx *p0;
    ProjVtx *p1;
    ProjVtx *p2;
    ProjVtx *p3;
    u8 *vbase;
    s32 t;
    DivScratchQ *sp = (DivScratchQ *)0x1F800000;

    sp->root.v[0] = &sp->rv[0];
    sp->root.v[1] = &sp->rv[1];
    sp->root.v[2] = &sp->rv[2];
    sp->root.v[3] = &sp->rv[3];
    sp->tpage.h[0] = 0;
    sp->clut.h[0] = 0;
    vbase = (u8 *)D_8019D4F0.vtx;
    for (; e->pkt != NULL; e++) {
        pkt = (PktFT4 *)e->pkt;
        p0 = (ProjVtx *)(vbase + pkt->v[0]);
        p1 = (ProjVtx *)(vbase + pkt->v[1]);
        p2 = (ProjVtx *)(vbase + pkt->v[2]);
        p3 = (ProjVtx *)(vbase + pkt->v[3]);
        gte_ldv0(sp->normal + pkt->n);
        gte_ldrgb(&sp->r2);
        gte_nccs();
        sp->rv[0].sxy = p0->sxy;
        sp->rv[1].sxy = p1->sxy;
        sp->rv[2].sxy = p2->sxy;
        t = p3->sxy;
        sp->rv[0].sz = p0->sz;
        sp->rv[1].sz = p1->sz;
        sp->rv[2].sz = p2->sz;
        sp->rv[3].sz = p3->sz;
        sp->rv[3].sxy = t;
        *(SVECTOR *)&sp->rv[0] = *(SVECTOR *)(sp->vsrc + (pkt->v[0] >> 1));
        *(SVECTOR *)&sp->rv[1] = *(SVECTOR *)(sp->vsrc + (pkt->v[1] >> 1));
        *(SVECTOR *)&sp->rv[2] = *(SVECTOR *)(sp->vsrc + (pkt->v[2] >> 1));
        *(SVECTOR *)&sp->rv[3] = *(SVECTOR *)(sp->vsrc + (pkt->v[3] >> 1));
        *(u32 *)&sp->rv[0].u = pkt->uv0;
        *(u32 *)&sp->rv[1].u = pkt->uv1;
        *(u32 *)&sp->rv[2].u = *(u32 *)&pkt->uv2;
        *(u32 *)&sp->rv[3].u = *(u32 *)&pkt->uv3;
        sp->clut.h[1] = ((u16 *)pkt)[1];
        sp->tpage.h[1] = ((u16 *)pkt)[3];
        gte_strgb(&sp->r);
        sp->code2 = (e->mode & 2) | 0x2C;
        sp->ot = sp->otbase + e->zbias * 4;
        func_8006F504(&sp->root, e->depth);
    }
}

/* AC1 fdat202 func_8006306C */
void func_8006FDFC(SVECTOR *v0, CVECTOR *rgb) {
    gte_ldv0(v0);
    gte_ldrgb(rgb);
    gte_nccs();
}

/* AC1 fdat202 func_80067EA4 */
void func_8006FE1C(CVECTOR *rgb) {
    gte_ldrgb(rgb);
    gte_nccs();
}

/* AC1 fdat202 func_8006AAC8 (the children written through t[1]) */
void func_8006FE34(DivTri *t, s32 depth) {
    POLY_GT3 *prim;

    if ((t->v[0]->sz | t->v[1]->sz | t->v[2]->sz) == 0) {
        return;
    }
    if (depth == 0) {
        if (t->v[0]->sz < 40 || t->v[1]->sz < 40 || t->v[2]->sz < 40) {
            return;
        }
        prim = (POLY_GT3 *)DSCRATCH->prim;
        DSCRATCH->prim += sizeof(POLY_GT3);
        *(u32 *)&prim->x0 = t->v[0]->sxy;
        *(u32 *)&prim->x1 = t->v[1]->sxy;
        *(u32 *)&prim->x2 = t->v[2]->sxy;
        *(u32 *)&prim->u0 = *(u16 *)&t->v[0]->u | DSCRATCH->clut.w;
        *(u32 *)&prim->u1 = *(u16 *)&t->v[1]->u | DSCRATCH->tpage.w;
        *(u16 *)&prim->u2 = *(u16 *)&t->v[2]->u;
        *(u32 *)&prim->r0 = *(u32 *)&t->v[0]->r;
        *(u32 *)&prim->r1 = *(u32 *)&t->v[1]->r;
        *(u32 *)&prim->r2 = *(u32 *)&t->v[2]->r;
        setlen(prim, 9);
        prim->code = DSCRATCH->code;
        addPrim(DSCRATCH->ot + (t->v[0]->sz >> DSCRATCH->shift), prim);
        return;
    }
    t->mid[0].x = (t->v[0]->x + t->v[1]->x) >> 1;
    t->mid[0].y = (t->v[0]->y + t->v[1]->y) >> 1;
    t->mid[0].z = (t->v[0]->z + t->v[1]->z) >> 1;
    gte_ldv0(&t->mid[0]);
    gte_rtps();
    t->mid[0].r = (t->v[0]->r + t->v[1]->r) >> 1;
    t->mid[0].g = (t->v[0]->g + t->v[1]->g) >> 1;
    t->mid[0].b = (t->v[0]->b + t->v[1]->b) >> 1;
    t->mid[0].u = (t->v[0]->u + t->v[1]->u) >> 1;
    t->mid[0].v = (t->v[0]->v + t->v[1]->v) >> 1;
    gte_stsxy(&t->mid[0].sxy);
    gte_stszotz(&t->mid[0].sz);
    t->mid[1].x = (t->v[1]->x + t->v[2]->x) >> 1;
    t->mid[1].y = (t->v[1]->y + t->v[2]->y) >> 1;
    t->mid[1].z = (t->v[1]->z + t->v[2]->z) >> 1;
    gte_ldv0(&t->mid[1]);
    gte_rtps();
    t->mid[1].r = (t->v[1]->r + t->v[2]->r) >> 1;
    t->mid[1].g = (t->v[1]->g + t->v[2]->g) >> 1;
    t->mid[1].b = (t->v[1]->b + t->v[2]->b) >> 1;
    t->mid[1].u = (t->v[1]->u + t->v[2]->u) >> 1;
    t->mid[1].v = (t->v[1]->v + t->v[2]->v) >> 1;
    gte_stsxy(&t->mid[1].sxy);
    gte_stszotz(&t->mid[1].sz);
    t->mid[2].x = (t->v[2]->x + t->v[0]->x) >> 1;
    t->mid[2].y = (t->v[2]->y + t->v[0]->y) >> 1;
    t->mid[2].z = (t->v[2]->z + t->v[0]->z) >> 1;
    gte_ldv0(&t->mid[2]);
    gte_rtps();
    t->mid[2].r = (t->v[2]->r + t->v[0]->r) >> 1;
    t->mid[2].g = (t->v[2]->g + t->v[0]->g) >> 1;
    t->mid[2].b = (t->v[2]->b + t->v[0]->b) >> 1;
    t->mid[2].u = (t->v[2]->u + t->v[0]->u) >> 1;
    t->mid[2].v = (t->v[2]->v + t->v[0]->v) >> 1;
    gte_stsxy(&t->mid[2].sxy);
    gte_stszotz(&t->mid[2].sz);
    depth--;
    t[1].v[0] = &t->mid[0];
    t[1].v[1] = &t->mid[2];
    t[1].v[2] = t->v[0];
    func_8006FE34(t + 1, depth);
    t[1].v[2] = &t->mid[1];
    t[1].v[1] = t->v[1];
    func_8006FE34(t + 1, depth);
    t[1].v[1] = &t->mid[2];
    t[1].v[0] = t->v[2];
    func_8006FE34(t + 1, depth);
    t[1].v[0] = &t->mid[2];
    t[1].v[1] = &t->mid[0];
    func_8006FE34(t + 1, depth);
}

/* AC1 fdat202 func_8006B0BC: the last corner's sxy and uv1 as func_8006FC30 */
void func_80070400(DivEntry *e) {
    PktFT3 *pkt;
    ProjVtx *p0;
    ProjVtx *p1;
    ProjVtx *p2;
    u8 *vbase;
    u32 o0;
    u32 o1;
    u32 o2;
    s32 t;
    DivScratch *sp = (DivScratch *)0x1F800000;

    sp->root.v[0] = &sp->rv[0];
    sp->root.v[1] = &sp->rv[1];
    sp->root.v[2] = &sp->rv[2];
    sp->tpage.h[0] = 0;
    sp->clut.h[0] = 0;
    vbase = (u8 *)D_8019D4F0.vtx;
    for (; e->pkt != NULL; e++) {
        pkt = e->pkt;
        o0 = pkt->v[0];
        *(SVECTOR *)&sp->rv[0] = *(SVECTOR *)(sp->vsrc + (o0 >> 1));
        p0 = (ProjVtx *)(vbase + o0);
        func_8006FDFC((SVECTOR *)(sp->normal + pkt->n), (CVECTOR *)(sp->coltab + (s16)sp->rv[0].pad));
        o1 = pkt->v[1];
        o2 = pkt->v[2];
        *(SVECTOR *)&sp->rv[1] = *(SVECTOR *)(sp->vsrc + (o1 >> 1));
        p1 = (ProjVtx *)(vbase + o1);
        p2 = (ProjVtx *)(vbase + o2);
        *(SVECTOR *)&sp->rv[2] = *(SVECTOR *)(sp->vsrc + (pkt->v[2] >> 1));
        gte_strgb(&sp->rv[0].r);
        func_8006FE1C((CVECTOR *)(sp->coltab + (s16)sp->rv[1].pad));
        sp->rv[0].sxy = p0->sxy;
        sp->rv[1].sxy = p1->sxy;
        t = p2->sxy;
        sp->rv[0].sz = p0->sz;
        sp->rv[1].sz = p1->sz;
        sp->rv[2].sz = p2->sz;
        sp->rv[2].sxy = t;
        gte_strgb(&sp->rv[1].r);
        func_8006FE1C((CVECTOR *)(sp->coltab + (s16)sp->rv[2].pad));
        *(u32 *)&sp->rv[0].u = pkt->uv0;
        *(u32 *)&sp->rv[1].u = *(u32 *)((u8 *)pkt + 4);
        *(u32 *)&sp->rv[2].u = *(u32 *)&pkt->uv2;
        sp->clut.h[1] = ((u16 *)pkt)[1];
        sp->tpage.h[1] = ((u16 *)pkt)[3];
        gte_strgb(&sp->rv[2].r);
        sp->code = (e->mode & 2) | 0x34;
        sp->ot = sp->otbase + e->zbias * 4;
        func_8006FE34(&sp->root, e->depth);
    }
}

/* AC1 fdat202 func_8006306C */
void func_80070668(SVECTOR *v0, CVECTOR *rgb) {
    gte_ldv0(v0);
    gte_ldrgb(rgb);
    gte_nccs();
}

/* AC1 fdat202 func_80067EA4 */
void func_80070688(CVECTOR *rgb) {
    gte_ldrgb(rgb);
    gte_nccs();
}

/* AC1 fdat202 func_8006B384 (the children written through t[1]) */
void func_800706A0(DivQuad *t, s32 depth) {
    POLY_GT4 *prim;

    if ((t->v[0]->sz | t->v[1]->sz | t->v[2]->sz | t->v[3]->sz) == 0) {
        return;
    }
    if (depth == 0) {
        if (t->v[0]->sz < 40 || t->v[1]->sz < 40 || t->v[2]->sz < 40 || t->v[3]->sz < 40) {
            return;
        }
        prim = (POLY_GT4 *)DSCRATCH->prim;
        DSCRATCH->prim += sizeof(POLY_GT4);
        *(u32 *)&prim->x0 = t->v[0]->sxy;
        *(u32 *)&prim->x1 = t->v[1]->sxy;
        *(u32 *)&prim->x2 = t->v[2]->sxy;
        *(u32 *)&prim->x3 = t->v[3]->sxy;
        *(u32 *)&prim->u0 = *(u16 *)&t->v[0]->u | DSCRATCH->clut.w;
        *(u32 *)&prim->u1 = *(u16 *)&t->v[1]->u | DSCRATCH->tpage.w;
        *(u16 *)&prim->u2 = *(u16 *)&t->v[2]->u;
        *(u16 *)&prim->u3 = *(u16 *)&t->v[3]->u;
        *(u32 *)&prim->r0 = *(u32 *)&t->v[0]->r;
        *(u32 *)&prim->r1 = *(u32 *)&t->v[1]->r;
        *(u32 *)&prim->r2 = *(u32 *)&t->v[2]->r;
        *(u32 *)&prim->r3 = *(u32 *)&t->v[3]->r;
        setlen(prim, 12);
        prim->code = DSCRATCH->code;
        addPrim(DSCRATCH->ot + ((t->v[0]->sz + t->v[1]->sz + t->v[2]->sz + t->v[3]->sz) >> DSCRATCH->shift4),
                prim);
        return;
    }
    DIV_MID(t->mid[0], t->v[0], t->v[1]);
    DIV_MID(t->mid[1], t->v[0], t->v[2]);
    DIV_MID(t->mid[2], t->v[3], t->v[1]);
    DIV_MID(t->mid[3], t->v[3], t->v[2]);
    t->mid[4].x = (t->mid[0].x + t->mid[3].x) >> 1;
    t->mid[4].y = (t->mid[0].y + t->mid[3].y) >> 1;
    t->mid[4].z = (t->mid[0].z + t->mid[3].z) >> 1;
    gte_ldv0(&t->mid[4]);
    gte_rtps();
    t->mid[4].r = (t->mid[0].r + t->mid[3].r) >> 1;
    t->mid[4].g = (t->mid[0].g + t->mid[3].g) >> 1;
    t->mid[4].b = (t->mid[0].b + t->mid[3].b) >> 1;
    t->mid[4].u = (t->mid[0].u + t->mid[3].u) >> 1;
    t->mid[4].v = (t->mid[0].v + t->mid[3].v) >> 1;
    gte_stsxy(&t->mid[4].sxy);
    gte_stszotz(&t->mid[4].sz);
    depth--;
    t[1].v[0] = &t->mid[0];
    t[1].v[1] = &t->mid[4];
    t[1].v[2] = t->v[0];
    t[1].v[3] = &t->mid[1];
    func_800706A0(t + 1, depth);
    t[1].v[1] = t->v[1];
    t[1].v[2] = &t->mid[4];
    t[1].v[3] = &t->mid[2];
    func_800706A0(t + 1, depth);
    t[1].v[0] = &t->mid[3];
    t[1].v[1] = &t->mid[4];
    t[1].v[2] = t->v[3];
    func_800706A0(t + 1, depth);
    t[1].v[1] = t->v[2];
    t[1].v[2] = &t->mid[4];
    t[1].v[3] = &t->mid[1];
    func_800706A0(t + 1, depth);
}

/* AC1 fdat202 func_8006BC30: uv1 as func_8006FC30 */
void func_80070F20(DivEntry *e) {
    PktFT4 *pkt;
    ProjVtx *p0;
    ProjVtx *p1;
    ProjVtx *p2;
    ProjVtx *p3;
    u8 *vbase;
    u32 o0;
    u32 o1;
    u32 o2;
    u32 o3;
    DivScratchQ *sp = (DivScratchQ *)0x1F800000;

    sp->root.v[0] = &sp->rv[0];
    sp->root.v[1] = &sp->rv[1];
    sp->root.v[2] = &sp->rv[2];
    sp->root.v[3] = &sp->rv[3];
    sp->tpage.h[0] = 0;
    sp->clut.h[0] = 0;
    vbase = (u8 *)D_8019D4F0.vtx;
    for (; e->pkt != NULL; e++) {
        pkt = (PktFT4 *)e->pkt;
        o0 = pkt->v[0];
        *(SVECTOR *)&sp->rv[0] = *(SVECTOR *)(sp->vsrc + (o0 >> 1));
        p0 = (ProjVtx *)(vbase + o0);
        func_80070668((SVECTOR *)(sp->normal + pkt->n), (CVECTOR *)(sp->coltab + (s16)sp->rv[0].pad));
        o1 = pkt->v[1];
        o2 = pkt->v[2];
        o3 = pkt->v[3];
        *(SVECTOR *)&sp->rv[1] = *(SVECTOR *)(sp->vsrc + (o1 >> 1));
        p1 = (ProjVtx *)(vbase + o1);
        p2 = (ProjVtx *)(vbase + o2);
        p3 = (ProjVtx *)(vbase + o3);
        *(SVECTOR *)&sp->rv[2] = *(SVECTOR *)(sp->vsrc + (pkt->v[2] >> 1));
        *(SVECTOR *)&sp->rv[3] = *(SVECTOR *)(sp->vsrc + (pkt->v[3] >> 1));
        gte_strgb(&sp->rv[0].r);
        func_80070688((CVECTOR *)(sp->coltab + (s16)sp->rv[1].pad));
        sp->rv[0].sxy = p0->sxy;
        sp->rv[1].sxy = p1->sxy;
        sp->rv[2].sxy = p2->sxy;
        sp->rv[3].sxy = p3->sxy;
        gte_strgb(&sp->rv[1].r);
        func_80070688((CVECTOR *)(sp->coltab + (s16)sp->rv[2].pad));
        sp->rv[0].sz = p0->sz;
        sp->rv[1].sz = p1->sz;
        sp->rv[2].sz = p2->sz;
        sp->rv[3].sz = p3->sz;
        *(u32 *)&sp->rv[0].u = pkt->uv0;
        *(u32 *)&sp->rv[1].u = *(u32 *)((u8 *)pkt + 4);
        gte_strgb(&sp->rv[2].r);
        func_80070688((CVECTOR *)(sp->coltab + (s16)sp->rv[3].pad));
        *(u32 *)&sp->rv[2].u = *(u32 *)&pkt->uv2;
        *(u32 *)&sp->rv[3].u = *(u32 *)&pkt->uv3;
        sp->clut.h[1] = ((u16 *)pkt)[1];
        sp->tpage.h[1] = ((u16 *)pkt)[3];
        gte_strgb(&sp->rv[3].r);
        sp->code = (e->mode & 2) | 0x3C;
        sp->ot = sp->otbase + e->zbias * 4;
        func_800706A0(&sp->root, e->depth);
    }
}

/* AC1 fdat202 func_8006306C */
void func_80071224(SVECTOR *v0, CVECTOR *rgb) {
    gte_ldv0(v0);
    gte_ldrgb(rgb);
    gte_nccs();
}

/* AC1 fdat202 func_80067EA4 */
void func_80071244(CVECTOR *rgb) {
    gte_ldrgb(rgb);
    gte_nccs();
}

/* AC1 fdat202 func_8006AAC8 (the children written through t[1]) */
void func_8007125C(DivTri *t, s32 depth) {
    POLY_GT3 *prim;

    if ((t->v[0]->sz | t->v[1]->sz | t->v[2]->sz) == 0) {
        return;
    }
    if (depth == 0) {
        if (t->v[0]->sz < 40 || t->v[1]->sz < 40 || t->v[2]->sz < 40) {
            return;
        }
        prim = (POLY_GT3 *)DSCRATCH->prim;
        DSCRATCH->prim += sizeof(POLY_GT3);
        *(u32 *)&prim->x0 = t->v[0]->sxy;
        *(u32 *)&prim->x1 = t->v[1]->sxy;
        *(u32 *)&prim->x2 = t->v[2]->sxy;
        *(u32 *)&prim->u0 = *(u16 *)&t->v[0]->u | DSCRATCH->clut.w;
        *(u32 *)&prim->u1 = *(u16 *)&t->v[1]->u | DSCRATCH->tpage.w;
        *(u16 *)&prim->u2 = *(u16 *)&t->v[2]->u;
        *(u32 *)&prim->r0 = *(u32 *)&t->v[0]->r;
        *(u32 *)&prim->r1 = *(u32 *)&t->v[1]->r;
        *(u32 *)&prim->r2 = *(u32 *)&t->v[2]->r;
        setlen(prim, 9);
        prim->code = DSCRATCH->code;
        addPrim(DSCRATCH->ot + (t->v[0]->sz >> DSCRATCH->shift), prim);
        return;
    }
    t->mid[0].x = (t->v[0]->x + t->v[1]->x) >> 1;
    t->mid[0].y = (t->v[0]->y + t->v[1]->y) >> 1;
    t->mid[0].z = (t->v[0]->z + t->v[1]->z) >> 1;
    gte_ldv0(&t->mid[0]);
    gte_rtps();
    t->mid[0].r = (t->v[0]->r + t->v[1]->r) >> 1;
    t->mid[0].g = (t->v[0]->g + t->v[1]->g) >> 1;
    t->mid[0].b = (t->v[0]->b + t->v[1]->b) >> 1;
    t->mid[0].u = (t->v[0]->u + t->v[1]->u) >> 1;
    t->mid[0].v = (t->v[0]->v + t->v[1]->v) >> 1;
    gte_stsxy(&t->mid[0].sxy);
    gte_stszotz(&t->mid[0].sz);
    t->mid[1].x = (t->v[1]->x + t->v[2]->x) >> 1;
    t->mid[1].y = (t->v[1]->y + t->v[2]->y) >> 1;
    t->mid[1].z = (t->v[1]->z + t->v[2]->z) >> 1;
    gte_ldv0(&t->mid[1]);
    gte_rtps();
    t->mid[1].r = (t->v[1]->r + t->v[2]->r) >> 1;
    t->mid[1].g = (t->v[1]->g + t->v[2]->g) >> 1;
    t->mid[1].b = (t->v[1]->b + t->v[2]->b) >> 1;
    t->mid[1].u = (t->v[1]->u + t->v[2]->u) >> 1;
    t->mid[1].v = (t->v[1]->v + t->v[2]->v) >> 1;
    gte_stsxy(&t->mid[1].sxy);
    gte_stszotz(&t->mid[1].sz);
    t->mid[2].x = (t->v[2]->x + t->v[0]->x) >> 1;
    t->mid[2].y = (t->v[2]->y + t->v[0]->y) >> 1;
    t->mid[2].z = (t->v[2]->z + t->v[0]->z) >> 1;
    gte_ldv0(&t->mid[2]);
    gte_rtps();
    t->mid[2].r = (t->v[2]->r + t->v[0]->r) >> 1;
    t->mid[2].g = (t->v[2]->g + t->v[0]->g) >> 1;
    t->mid[2].b = (t->v[2]->b + t->v[0]->b) >> 1;
    t->mid[2].u = (t->v[2]->u + t->v[0]->u) >> 1;
    t->mid[2].v = (t->v[2]->v + t->v[0]->v) >> 1;
    gte_stsxy(&t->mid[2].sxy);
    gte_stszotz(&t->mid[2].sz);
    depth--;
    t[1].v[0] = &t->mid[0];
    t[1].v[1] = &t->mid[2];
    t[1].v[2] = t->v[0];
    func_8007125C(t + 1, depth);
    t[1].v[2] = &t->mid[1];
    t[1].v[1] = t->v[1];
    func_8007125C(t + 1, depth);
    t[1].v[1] = &t->mid[2];
    t[1].v[0] = t->v[2];
    func_8007125C(t + 1, depth);
    t[1].v[0] = &t->mid[2];
    t[1].v[1] = &t->mid[0];
    func_8007125C(t + 1, depth);
}

/* AC1 fdat202 func_8006C580: p2 is set after the first corner's sxy, uv1 read as in func_8006FC30 */
void func_80071828(DivEntry *e) {
    PktFT3 *pkt;
    ProjVtx *p0;
    ProjVtx *p1;
    ProjVtx *p2;
    u8 *vbase;
    DivScratch *sp = (DivScratch *)0x1F800000;

    sp->root.v[0] = &sp->rv[0];
    sp->root.v[1] = &sp->rv[1];
    sp->root.v[2] = &sp->rv[2];
    sp->tpage.h[0] = 0;
    sp->clut.h[0] = 0;
    vbase = (u8 *)D_8019D4F0.vtx;
    for (; e->pkt != NULL; e++) {
        pkt = e->pkt;
        p0 = (ProjVtx *)(vbase + pkt->v[0]);
        func_80071224((SVECTOR *)(sp->normal + pkt->n), &p0->col);
        p1 = (ProjVtx *)(vbase + pkt->v[1]);
        sp->rv[0].sxy = p0->sxy;
        p2 = (ProjVtx *)(vbase + pkt->v[2]);
        sp->rv[1].sxy = p1->sxy;
        sp->rv[2].sxy = p2->sxy;
        gte_strgb(&sp->rv[0].r);
        func_80071244(&p1->col);
        sp->rv[0].sz = p0->sz;
        sp->rv[1].sz = p1->sz;
        sp->rv[2].sz = p2->sz;
        *(SVECTOR *)&sp->rv[0] = *(SVECTOR *)(sp->vsrc + (pkt->v[0] >> 1));
        *(SVECTOR *)&sp->rv[1] = *(SVECTOR *)(sp->vsrc + (pkt->v[1] >> 1));
        *(SVECTOR *)&sp->rv[2] = *(SVECTOR *)(sp->vsrc + (pkt->v[2] >> 1));
        gte_strgb(&sp->rv[1].r);
        func_80071244(&p2->col);
        *(u32 *)&sp->rv[0].u = pkt->uv0;
        *(u32 *)&sp->rv[1].u = *(u32 *)((u8 *)pkt + 4);
        *(u32 *)&sp->rv[2].u = *(u32 *)&pkt->uv2;
        sp->clut.h[1] = ((u16 *)pkt)[1];
        sp->tpage.h[1] = ((u16 *)pkt)[3];
        gte_strgb(&sp->rv[2].r);
        sp->code = (e->mode & 2) | 0x34;
        sp->ot = sp->otbase + e->zbias * 4;
        func_8007125C(&sp->root, e->depth);
    }
}

/* AC1 fdat202 func_8006306C */
void func_80071A68(SVECTOR *v0, CVECTOR *rgb) {
    gte_ldv0(v0);
    gte_ldrgb(rgb);
    gte_nccs();
}

/* AC1 fdat202 func_80067EA4 */
void func_80071A88(CVECTOR *rgb) {
    gte_ldrgb(rgb);
    gte_nccs();
}

/* AC1 fdat202 func_8006B384 (the children written through t[1]) */
void func_80071AA0(DivQuad *t, s32 depth) {
    POLY_GT4 *prim;

    if ((t->v[0]->sz | t->v[1]->sz | t->v[2]->sz | t->v[3]->sz) == 0) {
        return;
    }
    if (depth == 0) {
        if (t->v[0]->sz < 40 || t->v[1]->sz < 40 || t->v[2]->sz < 40 || t->v[3]->sz < 40) {
            return;
        }
        prim = (POLY_GT4 *)DSCRATCH->prim;
        DSCRATCH->prim += sizeof(POLY_GT4);
        *(u32 *)&prim->x0 = t->v[0]->sxy;
        *(u32 *)&prim->x1 = t->v[1]->sxy;
        *(u32 *)&prim->x2 = t->v[2]->sxy;
        *(u32 *)&prim->x3 = t->v[3]->sxy;
        *(u32 *)&prim->u0 = *(u16 *)&t->v[0]->u | DSCRATCH->clut.w;
        *(u32 *)&prim->u1 = *(u16 *)&t->v[1]->u | DSCRATCH->tpage.w;
        *(u16 *)&prim->u2 = *(u16 *)&t->v[2]->u;
        *(u16 *)&prim->u3 = *(u16 *)&t->v[3]->u;
        *(u32 *)&prim->r0 = *(u32 *)&t->v[0]->r;
        *(u32 *)&prim->r1 = *(u32 *)&t->v[1]->r;
        *(u32 *)&prim->r2 = *(u32 *)&t->v[2]->r;
        *(u32 *)&prim->r3 = *(u32 *)&t->v[3]->r;
        setlen(prim, 12);
        prim->code = DSCRATCH->code;
        addPrim(DSCRATCH->ot + ((t->v[0]->sz + t->v[1]->sz + t->v[2]->sz + t->v[3]->sz) >> DSCRATCH->shift4),
                prim);
        return;
    }
    DIV_MID(t->mid[0], t->v[0], t->v[1]);
    DIV_MID(t->mid[1], t->v[0], t->v[2]);
    DIV_MID(t->mid[2], t->v[3], t->v[1]);
    DIV_MID(t->mid[3], t->v[3], t->v[2]);
    t->mid[4].x = (t->mid[0].x + t->mid[3].x) >> 1;
    t->mid[4].y = (t->mid[0].y + t->mid[3].y) >> 1;
    t->mid[4].z = (t->mid[0].z + t->mid[3].z) >> 1;
    gte_ldv0(&t->mid[4]);
    gte_rtps();
    t->mid[4].r = (t->mid[0].r + t->mid[3].r) >> 1;
    t->mid[4].g = (t->mid[0].g + t->mid[3].g) >> 1;
    t->mid[4].b = (t->mid[0].b + t->mid[3].b) >> 1;
    t->mid[4].u = (t->mid[0].u + t->mid[3].u) >> 1;
    t->mid[4].v = (t->mid[0].v + t->mid[3].v) >> 1;
    gte_stsxy(&t->mid[4].sxy);
    gte_stszotz(&t->mid[4].sz);
    depth--;
    t[1].v[0] = &t->mid[0];
    t[1].v[1] = &t->mid[4];
    t[1].v[2] = t->v[0];
    t[1].v[3] = &t->mid[1];
    func_80071AA0(t + 1, depth);
    t[1].v[1] = t->v[1];
    t[1].v[2] = &t->mid[4];
    t[1].v[3] = &t->mid[2];
    func_80071AA0(t + 1, depth);
    t[1].v[0] = &t->mid[3];
    t[1].v[1] = &t->mid[4];
    t[1].v[2] = t->v[3];
    func_80071AA0(t + 1, depth);
    t[1].v[1] = t->v[2];
    t[1].v[2] = &t->mid[4];
    t[1].v[3] = &t->mid[1];
    func_80071AA0(t + 1, depth);
}

/* AC1 fdat202 func_8006D0C0: each corner pointer set after the previous corner's sxy, uv1 as func_8006FC30 */
void func_80072320(DivEntry *e) {
    PktFT4 *pkt;
    ProjVtx *p0;
    ProjVtx *p1;
    ProjVtx *p2;
    ProjVtx *p3;
    u8 *vbase;
    DivScratchQ *sp = (DivScratchQ *)0x1F800000;

    sp->root.v[0] = &sp->rv[0];
    sp->root.v[1] = &sp->rv[1];
    sp->root.v[2] = &sp->rv[2];
    sp->root.v[3] = &sp->rv[3];
    sp->tpage.h[0] = 0;
    sp->clut.h[0] = 0;
    vbase = (u8 *)D_8019D4F0.vtx;
    for (; e->pkt != NULL; e++) {
        pkt = (PktFT4 *)e->pkt;
        p0 = (ProjVtx *)(vbase + pkt->v[0]);
        func_80071A68((SVECTOR *)(sp->normal + pkt->n), &p0->col);
        p1 = (ProjVtx *)(vbase + pkt->v[1]);
        sp->rv[0].sxy = p0->sxy;
        p2 = (ProjVtx *)(vbase + pkt->v[2]);
        sp->rv[1].sxy = p1->sxy;
        p3 = (ProjVtx *)(vbase + pkt->v[3]);
        sp->rv[2].sxy = p2->sxy;
        sp->rv[3].sxy = p3->sxy;
        gte_strgb(&sp->rv[0].r);
        func_80071A88(&p1->col);
        sp->rv[0].sz = p0->sz;
        sp->rv[1].sz = p1->sz;
        sp->rv[2].sz = p2->sz;
        sp->rv[3].sz = p3->sz;
        *(SVECTOR *)&sp->rv[0] = *(SVECTOR *)(sp->vsrc + (pkt->v[0] >> 1));
        *(SVECTOR *)&sp->rv[1] = *(SVECTOR *)(sp->vsrc + (pkt->v[1] >> 1));
        gte_strgb(&sp->rv[1].r);
        func_80071A88(&p2->col);
        *(SVECTOR *)&sp->rv[2] = *(SVECTOR *)(sp->vsrc + (pkt->v[2] >> 1));
        *(SVECTOR *)&sp->rv[3] = *(SVECTOR *)(sp->vsrc + (pkt->v[3] >> 1));
        *(u32 *)&sp->rv[0].u = pkt->uv0;
        *(u32 *)&sp->rv[1].u = *(u32 *)((u8 *)pkt + 4);
        gte_strgb(&sp->rv[2].r);
        func_80071A88(&p3->col);
        *(u32 *)&sp->rv[2].u = *(u32 *)&pkt->uv2;
        *(u32 *)&sp->rv[3].u = *(u32 *)&pkt->uv3;
        sp->clut.h[1] = ((u16 *)pkt)[1];
        sp->tpage.h[1] = ((u16 *)pkt)[3];
        gte_strgb(&sp->rv[3].r);
        sp->code = (e->mode & 2) | 0x3C;
        sp->ot = sp->otbase + e->zbias * 4;
        func_80071AA0(&sp->root, e->depth);
    }
}

/* AC1 fdat202 func_8006D39C: resets an area: func_8007306C first, then its triples to 0x7FFF, no
   handler, and its flags. */
void func_800725DC(Area *a) {
    u32 t;

    func_8007306C((Sub8004DE88 *)a, a - (Area *)D_801B8DB8);
    a->unk6 = -1;
    a->unk10 = a->unk12 = a->unk14 = a->unk0 = a->unk2 = a->unk4 = a->unk8 = a->unkA = a->unkC =
        a->unk18 = a->unk1A = a->unk1C = a->unk20 = a->unk22 = a->unk24 = 0x7FFF;
    a->ops = NULL;
    a->unk34 &= ~0x01000000;
    a->flags = (a->flags & ~0x10000) | 0x1000;
    a->unk34 &= ~0xFFF;
}

/* AC1 fdat202 func_8006D45C */
s32 func_80072694(Area *a) {
    s32 n = a->nlinks;
    u16 *p = a->links;

    while (--n != -1) {
        a = &((Area *)D_801B8DB8)[*p++];
        if (a->ops != NULL) {
            return 0;
        }
    }
    return 1;
}

/* The target with the smallest d.vy among the tracked objects on the sides in mask (NULL: none). */
Target *func_800726F0(s32 mask) {
    s32 min = 0x7FFFFFFF;
    Target *r = NULL;
    Target *p;

    for (p = D_801C8DC4; p->obj != NULL; p++) {
        if ((p->obj->flags & 7) & mask) {
            if (p->d.vy < min) {
                min = p->d.vy;
                r = p;
            }
        }
    }
    return r;
}

/* What a box hits first: an area or map object (func_8007875C), an actor (func_80079270), else an effect
   (func_8008E304, which is then flagged); arg3->unk6 is set on a hit. */
s32 func_80072768(s32 arg0, s32 arg1, s32 arg2, Sub8004DE88 *arg3) {
    s32 r;

    if ((r = func_8007875C(arg0, arg1, arg2, arg3)) != 0) {
        arg3->unk6 = 1;
        return r;
    }
    if ((r = func_80079270(arg0, arg1, arg2, arg3)) != 0) {
        arg3->unk6 = 1;
        return r;
    }
    if ((r = func_8008E304(arg0, arg1, arg2, arg3)) != 0) {
        arg3->unk6 = 1;
        ((u8 *)r)[0x15] = 1;
        return r;
    }
    return 0;
}

/* What a box hits first: an area or map object (func_80078598), an actor (func_8007916C), else an effect
   (func_8008E200), which is then flagged. */
s32 func_80072818(Elem80074728 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 r;

    r = func_80078598(arg0, arg1, arg2, arg3, 0);
    if (r != 0) {
        return r;
    }
    r = (s32)func_8007916C((BActor *)arg0, arg1, arg2, arg3, 0);
    if (r != 0) {
        return r;
    }
    r = func_8008E200(arg0, arg1, arg2, arg3, 0);
    if (r != 0) {
        ((u8 *)r)[0x15] = 1;
    }
    return r;
}

/* AC1 fdat202 func_8006D628 with MOA's fourth list: the next thing func_8007358C's walk takes, its score in
   *score: the actors (but D_801A8DB0, D_801A8D84 and empty slots) at their middle, the map list, the areas
   in use and flagged 0x20000 at their box (func_80012ABC), then the effects boxes hit (unk11 bit 0, which
   are flagged hit); one is taken when func_800129F8 scores it at least D_801A8DA0. NULL once all are done. */
void *func_800728B8(s32 arg0) {
    SVECTOR c;
    s32 *score = (s32 *)arg0;
    s32 *p;
    s32 r;

    for (; D_801A8D88 != 0; D_801A8D74++, D_801A8D88--) {
        if (D_801A8DB0 != (s32)D_801A8D74 && D_801A8D84 != (s32)D_801A8D74 && D_801A8D74->rec != NULL) {
            c.vx = D_801A8D74->unk8.unk0;
            c.vy = D_801A8D74->unk8.unk2 - (((MotionCh *)&D_801A8D74->unk6C)->unk8 >> 1);
            c.vz = D_801A8D74->unk8.unk4;
            r = func_800129F8(&D_801A8DA8, D_801A8D9C, D_801A8DA4, &c);
            if (r >= 0 && r >= D_801A8DA0) {
                *score = r;
                D_801A8D88--;
                return D_801A8D74++;
            }
        }
    }
    for (; D_801A8D8C != 0; D_801A8D8C--) {
        if (D_801A8D84 != (s32)D_801A8D78) {
            p = (s32 *)*D_801A8D78++;
            r = func_800129F8(&D_801A8DA8, D_801A8D9C, D_801A8DA4, (SVECTOR *)p);
            if (r >= 0 && r >= D_801A8DA0) {
                *score = r;
                D_801A8D8C--;
                return p;
            }
        }
    }
    for (; D_801A8D90 != 0; D_801A8D7C++, D_801A8D90--) {
        if (((Area *)D_801A8D7C)->unk6 != -1 && D_801A8D84 != (s32)D_801A8D7C
            && ((((Area *)D_801A8D7C)->flags >> 17) & 1)) {
            r = func_80012ABC(&D_801A8DA8, D_801A8D9C, D_801A8DA4, (SVECTOR *)&((Area *)D_801A8D7C)->unk18);
            if (r >= 0 && r >= D_801A8DA0) {
                *score = r;
                D_801A8D90--;
                return D_801A8D7C++;
            }
        }
    }
    for (; D_801A8D94 != 0; D_801A8D80++, D_801A8D94--) {
        if (D_801A8D80->unk6 != -1 && D_801A8D84 != (s32)D_801A8D80 && (D_801A8D80->unk11 & 1)) {
            r = func_800129F8(&D_801A8DA8, D_801A8D9C, D_801A8DA4, (SVECTOR *)D_801A8D80);
            if (r >= 0 && r >= D_801A8DA0) {
                *score = r;
                D_801A8D94--;
                D_801A8D80->unk15 = 1;
                return D_801A8D80++;
            }
        }
    }
    return NULL;
}

/* Sets up a sweep query (the context func_800728B8 walks): the actors, the map list, the areas and the
   effects, the box (w, h) around pos; returns the first thing found. */
void *func_80072C50(s32 arg0, s32 arg1, SVECTOR *pos, s32 w, s32 h, s32 arg5) {
    s32 hw = w >> 1;
    s32 hh = h >> 1;

    D_801A8D84 = arg0;
    D_801A8DB0 = arg1;
    D_801A8D98 = w;
    D_801A8D74 = D_801CF9A8;
    D_801A8D88 = 2;
    D_801A8D78 = D_801CD9E0_s.list;
    D_801A8D7C = D_801B8DB8;
    D_801A8D90 = 0x200;
    D_801A8D80 = D_801D1D2C;
    D_801A8D94 = 0x100;
    D_801A8D9C = h;
    D_801A8D8C = (s16)D_801CD9E0_s.count;
    D_801A8DA0 = hw * hw;
    D_801A8DA4 = hh * hh;
    D_801A8DA8 = *pos;
    return func_800728B8(arg5);
}

/* AC1 fdat202 func_8006D9DC */
void func_80072D58(void) {
    s32 i = 0x400;
    RelPair *p = D_801A8DB8;

    do {
        i--;
        p->a += (u32)D_801A8DB8;
        p->b += (u32)D_801A8DB8;
        p++;
    } while (i != 0);
}

/* AC1 fdat202 func_8006DA20 */
void func_80072D9C(void) {
    func_8001589C(D_801CA9E0[0], 0, 0x400);
    func_8001589C(D_801CA9E0[1], 0, 0x400);
    do { } while (0);
    func_8001589C(D_801CA9E0[2], 0, 0x400);
}

/* AC1 fdat202 func_8006DA78 */
void func_80072DF0(void) {
    func_80072D9C();
}

/* AC1 fdat202 func_8006DA98: the nearest tracked object off side mask (|dx| + |dy| + |dz| less 64 per size
   step); then func_80074C94 on it. NULL when none. */
Target *func_80072E10(s32 mask) {
    s32 best = 0x7FFFFFFF;
    Target *r = NULL;
    Target *t = D_801C8DC4;
    s32 d;

    while (t->obj != NULL) {
        if (!((t->obj->flags & 7) & mask)) {
            d = abs(t->d.vx) + abs(t->d.vy) + abs(t->d.vz) - (t->obj->unk12 & 7) * 64;
            if (d < best) {
                best = d;
                r = t;
            }
        }
        t++;
    }
    if (r != NULL) {
        func_80074C94((Sub8004DE88 *)&r->d, (Sub8004DE88 *)&r->unk14, ((Area *)r->unk4)->unk16);
    }
    return r;
}

/* AC1 fdat202 func_8006DB90 */
void func_80072F00(u32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 n = arg2 - arg1;
    u32 *p = arg0 + arg1 * 16 + ((u32)arg3 >> 5);
    u32 bit = 1 << (arg3 & 0x1F);

    while (n-- >= 0) {
        *p |= bit;
        p += 16;
    }
}

/* AC1 fdat202 func_8006DBE4 */
void func_80072F54(u32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 n;
    u32 mask;

    n = arg2 - arg1;
    arg0 = arg0 + arg1 * 16 + ((u32)arg3 >> 5);
    mask = ~(1 << (arg3 & 0x1F));
    while (n-- >= 0) {
        *arg0 &= mask;
        arg0 += 16;
    }
}

/* AC1 fdat202 func_8006DC3C */
void func_80072FAC(Sub8004DE88 *arg0, s32 arg1) {
    func_80072F00(D_801CA9E0[0], (arg0[0].unk0 >> 10) + 0x20, (arg0[1].unk0 >> 10) + 0x20, arg1);
    func_80072F00(D_801CA9E0[1], (arg0[0].unk2 >> 10) + 0x20, (arg0[1].unk2 >> 10) + 0x20, arg1);
    func_80072F00(D_801CA9E0[2], (arg0[0].unk4 >> 10) + 0x20, (arg0[1].unk4 >> 10) + 0x20, arg1);
}

/* AC1 fdat202 func_8006DC3C */
void func_8007306C(Sub8004DE88 *arg0, s32 arg1) {
    func_80072F54(D_801CA9E0[0], (arg0[0].unk0 >> 10) + 0x20, (arg0[1].unk0 >> 10) + 0x20, arg1);
    func_80072F54(D_801CA9E0[1], (arg0[0].unk2 >> 10) + 0x20, (arg0[1].unk2 >> 10) + 0x20, arg1);
    func_80072F54(D_801CA9E0[2], (arg0[0].unk4 >> 10) + 0x20, (arg0[1].unk4 >> 10) + 0x20, arg1);
}

/* The areas a point may be in: the AND of the bitsets of its x, y and z slabs (1024 units each). */
void func_8007312C(Sub8004DE88 *pos, u32 *out) {
    u32 *x;
    u32 *y;
    u32 *z;
    s32 n;

    n = D_801B8DB8_s.nwords;
    x = D_801CB1E0[0][pos->unk0 >> 10];
    y = D_801CB1E0[1][pos->unk2 >> 10];
    z = D_801CB1E0[2][pos->unk4 >> 10];
    do {
        *out++ = *x++ & *y++ & *z++;
    } while (--n);
}

/* AC1 fdat202 func_8006DE54 */
void func_800731C8(u32 *map, s16 y0, s16 y1, u32 *out) {
    MaskScratch *sc = MSCRATCH;
    u32 *d;
    s32 n;
    s32 rows;

    map += (y0 >> 10) * 16 + 0x200;
    d = out;
    n = sc->w;
    do {
        *d++ = *map++;
    } while (--n != 0);
    rows = (y1 >> 10) - (y0 >> 10);
    map += sc->stride;
    while (rows-- > 0) {
        d = out;
        n = sc->w;
        do {
            *d++ |= *map++;
        } while (--n != 0);
        map += sc->stride;
    }
}

/* AC1 fdat202 func_8006DEF4: the mask of areas a box touches: the x, y and z row masks (D_801CA9E0 and the
   two after it, named apart: as rows of one array they share a base register) over the box's range on
   each axis, ANDed together into sc->z. */
void func_80073264(SVECTOR *box, MaskScratch *sc) {
    u32 *x;
    u32 *y;
    u32 *z;
    s32 n;

    sc->stride = 16 - (sc->w = D_801B8DB8_s.nwords);
    func_800731C8(D_801CA9E0[0], box[0].vx, box[1].vx, sc->x);
    func_800731C8(D_801CB9E0, box[0].vy, box[1].vy, sc->y);
    func_800731C8(D_801CC9E0, box[0].vz, box[1].vz, sc->z);
    x = sc->x;
    y = sc->y;
    z = sc->z;
    n = D_801B8DB8_s.nwords;
    do {
        *z &= *x++ & *y++;
        z++;
    } while (--n != 0);
}

/* AC1 fdat202 func_8006DFCC */
void func_8007334C(MaskScratch *sc, u32 x, u32 y, u32 z) {
    u32 *px;
    u32 *py;
    u32 *pz;
    u32 *s;
    u32 *d;
    u32 *dx;
    s32 n;

    if (x < 64 && y < 64 && z < 64) {
        px = &D_801CA9E0[0][x * 16];
        py = &D_801CA9E0[1][y * 16];
        pz = &D_801CA9E0[2][z * 16];
        s = px;
        d = sc->x;
        dx = d;
        n = sc->w;
        do {
            *d++ = *s++;
        } while (--n != 0);
        s = py;
        d = dx;
        n = sc->w;
        do {
            *d++ &= *s++;
        } while (--n != 0);
        s = pz;
        d = dx;
        n = sc->w;
        do {
            *d++ &= *s++;
        } while (--n != 0);
        s = dx;
        d = sc->z;
        n = sc->w;
        do {
            *d++ |= *s++;
        } while (--n != 0);
    }
}

/* AC1 fdat202 func_8006E0C0 */
void func_80073440(s32 *seg, MaskScratch *sc) {
    u32 *p;
    s32 n;
    s32 x;
    s32 y;
    s32 z;
    s32 d;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 i;
    s32 sx;
    s32 sy;
    s32 sz;
    s32 m;
    s32 ex;
    s32 ey;
    s32 ez;

    n = D_801B8DB8_s.nwords;
    sc->w = n;
    p = sc->z;
    do {
        *p++ = 0;
    } while (--n != 0);
    x = (seg[0] >> 10) + 0x20;
    d = (seg[3] >> 10) - (seg[0] >> 10);
    if (d > 0) {
        dx = d;
        sx = 1;
    } else {
        dx = -d;
        sx = -1;
    }
    y = (seg[1] >> 10) + 0x20;
    d = (seg[4] >> 10) - (seg[1] >> 10);
    if (d > 0) {
        dy = d;
        sy = 1;
    } else {
        dy = -d;
        sy = -1;
    }
    z = (seg[2] >> 10) + 0x20;
    d = (seg[5] >> 10) - (seg[2] >> 10);
    if (d > 0) {
        dz = d;
        sz = 1;
    } else {
        dz = -d;
        sz = -1;
    }
    m = dx;
    if (m < dy) {
        m = dy;
    }
    if (m < dz) {
        m = dz;
    }
    ez = m >> 1;
    ey = ez;
    ex = ez;
    i = m;
    for (;;) {
        func_8007334C(sc, x, y, z);
        if (sx != 0) {
            func_8007334C(sc, x + sx, y, z);
        }
        if (sy != 0) {
            func_8007334C(sc, x, y + sy, z);
        }
        if (sz != 0) {
            func_8007334C(sc, x, y, z + sz);
        }
        if (i-- <= 0) {
            break;
        }
        ex -= dx;
        if (ex <= 0) {
            x += sx;
            ex += m;
        }
        ey -= dy;
        if (ey <= 0) {
            y += sy;
            ey += m;
        }
        ez -= dz;
        if (ez <= 0) {
            z += sz;
            ez += m;
        }
    }
}

/* AC1 fdat202 func_8006E308 */
void func_8007368C(u32 *bits, s32 i) {
    bits += i >> 5;
    *bits |= 1 << (i & 0x1F);
}

/* AC1 fdat202 func_8006E330 */
void func_800736B4(u32 *bits, s32 i) {
    bits += i >> 5;
    *bits &= ~(1 << (i & 0x1F));
}

/* AC1 fdat202 func_8006E35C */
s32 func_800736E0(u32 *bits, s32 i) {
    bits += i >> 5;
    return *bits & (1 << (i & 0x1F));
}

/* AC1 fdat202 func_8006E380 */
s32 func_80073704(s32 area, SVECTOR *pos) {
    Area *ar;
    Area *best;
    s32 bestScore;
    s32 bestd2;
    s32 d;
    s32 dy;
    s32 dz;
    s32 i;
    s32 k;
    s32 score;
    u16 *link;
    u16 *next;

    func_8007312C(pos, MSCRATCH);
    i = func_80074DC4((u32 *)MSCRATCH, ((AreaTab *)D_801B8DB8)->nwords);
    best = NULL;
    bestScore = 0x10000;
    for (; i != -1; i = func_80074DC4(NULL)) {
        ar = &((Area *)D_801B8DB8)[i];
        if ((ar->flags >> 9) & 1) {
            continue;
        }
        if (pos->vx < ar->unk0 || ar->unk8 < pos->vx || pos->vy < ar->unk2 || ar->unkA < pos->vy
            || pos->vz < ar->unk4 || ar->unkC < pos->vz) {
            continue;
        }
        if (area == 0) {
            goto ret_ar;
        }
        score = 0x400;
        if (!((ar->flags >> 14) & 1)) {
            score = 0;
            if (ar == (Area *)area) {
                goto ret_ar;
            }
        }
        link = ((Area *)area)->links;
        for (k = 1; k <= ((Area *)area)->nlinks; k++) {
            if ((*link & 0x1FF) == i) {
                score += k;
                goto found;
            }
            link++;
        }
        score = 0x4000;
    found:
        if (score < bestScore) {
            bestScore = score;
            best = ar;
        }
    }
    if (best != NULL) {
        return (s32)best;
    }
    if (area != 0) {
        ar = (Area *)area;
        bestd2 = 0x7FFFFFFF;
        k = ar->nlinks;
        next = ar->links;
        do {
            if (!((ar->flags >> 9) & 1)) {
                i = ar->unk10 - pos->vx;
                if (i < 0) {
                    i = -i;
                }
                dy = ar->unk12 - pos->vy;
                if (dy < 0) {
                    dy = -dy;
                }
                dz = ar->unk14 - pos->vz;
                if (dz < 0) {
                    dz = -dz;
                }
                d = i + dy + dz;
                if (d < bestd2) {
                    best = ar;
                    bestd2 = d;
                }
            }
            ar = &((Area *)D_801B8DB8)[*next++ & 0x1FF];
        } while (--k != -1);
        goto ret_best;
    ret_ar:
        return (s32)ar;
    }
    k = ((AreaTab *)D_801B8DB8)->count;
    link = (u16 *)0x7FFFFFFF;
    ar = (Area *)D_801B8DB8;
    do {
        if (ar->unk6 != -1 && !((ar->flags >> 9) & 1)) {
            i = ar->unk10 - pos->vx;
            if (i < 0) {
                i = -i;
            }
            dy = ar->unk12 - pos->vy;
            if (dy < 0) {
                dy = -dy;
            }
            dz = ar->unk14 - pos->vz;
            if (dz < 0) {
                dz = -dz;
            }
            d = i + dy + dz;
            if (d < (s32)link) {
                best = ar;
                link = (u16 *)d;
            }
        }
        ar++;
    } while (--k != 0);
ret_best:
    return (s32)best;
}

/* AC1 fdat202 func_8006E6B4 */
s32 func_80073A50(s32 arg0, Obj800895B0 *arg1) {
    Elem800730DC *r;

    if (arg0 == -1) {
        r = (Elem800730DC *)func_80073704(0, (SVECTOR *)arg1);
    } else {
        r = (Elem800730DC *)func_80073704((s32)&D_801B8DB8[arg0], (SVECTOR *)arg1);
    }
    if (r == NULL) {
        return -1;
    }
    return r - D_801B8DB8;
}

/* AC1 fdat202 func_8006E718 */
void func_80073AB0(mask, a)
    s32 *mask;
    Area *a;
{
    s32 i;
    u16 *p;
    s32 n;

    if (a != NULL) {
        i = a - (Area *)D_801B8DB8;
        p = a->links;
        n = a->nlinks;
        do {
            mask[i >> 5] |= 1 << (i & 0x1F);
            i = *p++ & 0x1FF;
        } while (--n != -1);
    }
}

/* AC1 fdat202 func_8006E780 */
void func_80073B18(s32 *arg0) {
    s32 *p;
    s32 i;

    p = arg0;
    i = 0x10;
    do {
        *p = 0;
        i--;
        p++;
    } while (i != 0);
    func_80073AB0(arg0);
}

/* AC1 fdat202 func_8006E8D4 */
s32 func_80073B50(BoxObj *q, s32 a, s32 b) {
    u8 unused[8]; /* retail keeps an 8-byte frame it never touches, as func_80071244 does */
    s32 y;
    s32 p;
    s32 r;

    y = -(q->unkFE * a + q->unk100 * b + q->poly.d) / q->unkFC;
    p = b & 0xFFFF;
    p |= a << 16;
    if (q->unkFC > 0) {
        goto facing;
    }
    if (y < q->unk102 || q->unk104 < y) {
        return 0;
    }
    r = 1;
edges:
    if (q->poly.i0_0 != 1) {
        return r;
    }
    func_8007429C(*(s32 *)q->pt[0], *(s32 *)q->pt[1], p, &q->side[0]);
    func_8007429C(*(s32 *)q->pt[2], *(s32 *)q->pt[0], p, &q->side[1]);
    if (q->poly.v3 == 0xFFF) {
        func_8007429C(*(s32 *)q->pt[1], *(s32 *)q->pt[2], p, &q->side[2]);
        if ((q->side[0] >= 0 && q->side[1] >= 0 && q->side[2] >= 0)
            || (q->side[0] <= 0 && q->side[1] <= 0 && q->side[2] <= 0)) {
            return r;
        }
    } else {
        func_8007429C(*(s32 *)q->pt[1], *(s32 *)q->pt[3], p, &q->side[2]);
        func_8007429C(*(s32 *)q->pt[3], *(s32 *)q->pt[2], p, &q->side[3]);
        if ((q->side[0] >= 0 && q->side[1] >= 0 && q->side[2] >= 0 && q->side[3] >= 0)
            || (q->side[0] <= 0 && q->side[1] <= 0 && q->side[2] <= 0 && q->side[3] <= 0)) {
            return r;
        }
    }
    return 0;
facing:
    if (y < q->unk102 || q->unk104 < y) {
        return 0;
    }
    r = 2;
    goto edges;
}

/* AC1 fdat202 func_8006EB10 */
s32 func_80073D8C(SVECTOR *base, BoxObj *q) {
    u16 a0;
    u16 a1;
    u16 b0;
    u16 b1;
    s32 kind;
    s32 r;

    if (q->dir != NULL) {
        func_800742C0((Sub8006F234 *)q->unk58, (s16 *)&q->poly + 1, &q->unkD0);
        if (q->unkD0 < 0) {
            return 0;
        }
    }
    switch ((s32)((q->poly.hdr >> 2) & 3)) {
    case 0:
        q->pt[0][0] = q->v[0]->vz;
        q->pt[0][1] = q->v[0]->vy;
        q->pt[1][0] = q->v[1]->vz;
        q->pt[1][1] = q->v[1]->vy;
        q->pt[2][0] = q->v[2]->vz;
        q->pt[2][1] = q->v[2]->vy;
        if (q->poly.v3 != 0xFFF) {
            q->pt[3][0] = q->v[3]->vz;
            q->pt[3][1] = q->v[3]->vy;
        }
        a0 = q->lo.vy;
        a1 = q->hi.vy;
        b0 = q->lo.vz;
        b1 = q->hi.vz;
        kind = 0;
        q->unkFC = ((s16 *)&q->poly)[1];
        q->unkFE = q->poly.unk4;
        q->unk100 = q->poly.unk6;
        q->unk102 = q->lo.vx;
        q->unk104 = q->hi.vx;
    test:
        if ((r = func_80073B50(q, (s16)a0, (s16)b0)) != 0) {
            return r + kind;
        }
        if ((r = func_80073B50(q, (s16)a1, (s16)b0)) != 0) {
            return r + kind + 4;
        }
        if ((r = func_80073B50(q, (s16)a0, (s16)b1)) != 0) {
            return r + kind + 8;
        }
        if ((r = func_80073B50(q, (s16)a1, (s16)b1)) != 0) {
            return r + kind + 0xC;
        }
        return -1;
    case 1:
        q->pt[0][0] = q->v[0]->vz;
        q->pt[0][1] = q->v[0]->vx;
        q->pt[1][0] = q->v[1]->vz;
        q->pt[1][1] = q->v[1]->vx;
        q->pt[2][0] = q->v[2]->vz;
        q->pt[2][1] = q->v[2]->vx;
        if (q->poly.v3 != 0xFFF) {
            q->pt[3][0] = q->v[3]->vz;
            q->pt[3][1] = q->v[3]->vx;
        }
        a0 = q->lo.vx;
        a1 = q->hi.vx;
        b0 = q->lo.vz;
        b1 = q->hi.vz;
        kind = 0x10;
        q->unkFC = q->poly.unk4;
        q->unkFE = ((s16 *)&q->poly)[1];
        q->unk100 = q->poly.unk6;
        q->unk102 = q->lo.vy;
        q->unk104 = q->hi.vy;
        goto test;
    case 2:
        q->pt[0][0] = q->v[0]->vy;
        q->pt[0][1] = q->v[0]->vx;
        q->pt[1][0] = q->v[1]->vy;
        q->pt[1][1] = q->v[1]->vx;
        q->pt[2][0] = q->v[2]->vy;
        q->pt[2][1] = q->v[2]->vx;
        if (q->poly.v3 != 0xFFF) {
            q->pt[3][0] = q->v[3]->vy;
            q->pt[3][1] = q->v[3]->vx;
        }
        a0 = q->lo.vx;
        a1 = q->hi.vx;
        b0 = q->lo.vy;
        b1 = q->hi.vy;
        kind = 0x20;
        q->unkFC = q->poly.unk6;
        q->unkFE = ((s16 *)&q->poly)[1];
        q->unk100 = q->poly.unk4;
        q->unk102 = q->lo.vz;
        q->unk104 = q->hi.vz;
        goto test;
    default:
        return -1;
    }
}

/* AC1 fdat202 func_8006EE8C */
s32 func_80074100(BoxObj *q) {
    SVECTOR *base = q->mesh->verts;
    s32 r;

    q->v[0] = &base[q->poly.v0];
    q->v[1] = &base[q->poly.v1];
    q->v[2] = &base[q->poly.v2];
    if (q->poly.hdr & 1) {
        q->v[3] = &base[q->poly.v3];
    }
    if (func_8007426C(q->lo.vx, q->hi.vx, q->v[(q->poly.hdr >> 4) & 3]->vx, q->v[(q->poly.hdr >> 10) & 3]->vx) != 0
        && func_8007426C(q->lo.vy, q->hi.vy, q->v[(q->poly.hdr >> 6) & 3]->vy, q->v[(q->poly.hdr >> 12) & 3]->vy) != 0
        && func_8007426C(q->lo.vz, q->hi.vz, q->v[(q->poly.hdr >> 8) & 3]->vz, q->v[(q->poly.hdr >> 14) & 3]->vz) != 0) {
        r = func_80073D8C(base, q);
        if (r != 0) {
            if (r != -1) {
                return r;
            }
        }
    }
    return 0;
}

/* AC1 fdat202 func_8006EFFC */
s32 func_8007426C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0 < arg2) {
        return !(arg1 < arg2);
    }
    if (arg2 < arg0) {
        return !(arg3 < arg0);
    }
    return 1;
}

/* AC1 fdat202 func_8006F028 */
void func_8007429C(long sxy0, long sxy1, long sxy2, long *opz) {
    gte_ldsxy3(sxy0, sxy1, sxy2);
    gte_nclip();
    gte_stopz(opz);
}

/* AC1 fdat202 func_8006F04C */
void func_800742C0(Sub8006F234 *arg0, s16 *arg1, s32 *arg2) {
    gte_ldsvrtrow0(arg0);
    gte_ldsv(arg1);
    gte_rtir_sf0();
    gte_stlvnl0(arg2);
}

/* AC1 fdat202 func_8006F08C */
void func_80074300(BoxObj *q) {
    s32 r;

    do {
        if (q->groups & 1) {
            q->gend = q->cur + q->nper;
            if (q->end < q->gend) {
                q->gend = q->end;
            }
            do {
                q->poly = *q->cur;
                r = func_80074100(q);
                if (r != 0) {
                    if (q->mode == 0) {
                        func_8007456C(r, q);
                    copy:
                        q->out->unkC = q->unk50;
                    rec:
                        q->out->area = q->area;
                        q->out->poly = q->cur;
                        q->out->mesh = q->mesh;
                        q->out++;
                    } else if (q->mode == 1) {
                        func_80074650((Obj8006F234 *)q);
                        goto copy;
                    } else {
                        goto rec;
                    }
                }
                q->cur++;
            } while (q->cur < q->gend);
        } else {
            q->cur += q->nper;
        }
        q->groups >>= 1;
    } while (q->cur < q->end);
}

/* AC1 fdat202 func_8006F234 */
void func_800744A4(Obj8006F234 *arg0) {
    s32 temp;

    func_800742C0(&arg0->unkE4, arg0->unk9E, &arg0->unkD0);
    temp = (-(arg0->unkD0 + arg0->unkA4) >> 10) - 0x10;
    arg0->unk50 = (u32)(arg0->unk9E[0] * temp) >> 14;
    arg0->unk52 = (u32)(arg0->unk9E[1] * temp) >> 14;
    arg0->unk54 = (u32)(arg0->unk9E[2] * temp) >> 14;
    if (arg0->unk60 != 0) {
        arg0->unk50 += arg0->unk58;
        arg0->unk52 += arg0->unk5A;
        arg0->unk54 += arg0->unk5C;
    }
}

/* AC1 fdat202 func_8006F300 */
void func_8007456C(s32 code, BoxObj *o) {
    switch (code) {
    case 1:
    case 17:
    case 33:
        o->corner.vx = o->lo.vx;
        o->corner.vy = o->lo.vy;
        o->corner.vz = o->lo.vz;
        func_800744A4((void *)o);
        break;
    case 2:
    case 21:
    case 37:
        o->corner.vx = o->hi.vx;
        o->corner.vy = o->lo.vy;
        o->corner.vz = o->lo.vz;
        func_800744A4((void *)o);
        break;
    case 5:
    case 18:
    case 41:
        o->corner.vx = o->lo.vx;
        o->corner.vy = o->hi.vy;
        o->corner.vz = o->lo.vz;
        func_800744A4((void *)o);
        break;
    case 6:
    case 22:
    case 45:
        o->corner.vx = o->hi.vx;
        o->corner.vy = o->hi.vy;
        o->corner.vz = o->lo.vz;
        func_800744A4((void *)o);
        break;
    case 9:
    case 25:
    case 34:
        o->corner.vx = o->lo.vx;
        o->corner.vy = o->lo.vy;
        o->corner.vz = o->hi.vz;
        func_800744A4((void *)o);
        break;
    case 10:
    case 29:
    case 38:
        o->corner.vx = o->hi.vx;
        o->corner.vy = o->lo.vy;
        o->corner.vz = o->hi.vz;
        func_800744A4((void *)o);
        break;
    case 13:
    case 26:
    case 42:
        o->corner.vx = o->lo.vx;
        o->corner.vy = o->hi.vy;
        o->corner.vz = o->hi.vz;
        func_800744A4((void *)o);
        break;
    case 14:
    case 30:
    case 46:
        o->corner.vx = o->hi.vx;
        o->corner.vy = o->hi.vy;
        o->corner.vz = o->hi.vz;
        func_800744A4((void *)o);
        break;
    default:
        return;
    }
}

/* AC1 fdat202 func_8006F3E0 */
void func_80074650(Obj8006F234 *arg0) {

    if (arg0->unk60 == 0) {
        arg0->unk50 = 0;
        arg0->unk52 = 0;
        arg0->unk54 = 0;
        return;
    }
    func_800742C0((Sub8006F234 *)&arg0->unk58, arg0->unk9E, &arg0->unkD0);
    arg0->unkD0 >>= 12;
    /* retail loads the address of unkD0, not its value, into IR0 */
    gte_lddp(&arg0->unkD0);
    gte_ldsv(arg0->unk9E);
    gte_gpf12();
    gte_stsv(&arg0->unk50);
    arg0->unk50 = arg0->unk58 - arg0->unk50 * 2;
    arg0->unk52 = arg0->unk5A - arg0->unk52 * 2;
    arg0->unk54 = arg0->unk5C - arg0->unk54 * 2;
}

/* AC1 fdat202 func_8006F4D8: func_800776D0's area loop with func_80077EC0's box test (a direction and a
   mode) on each area the box's mask bits select. */
s32 func_80074744(SVECTOR *box, SVECTOR *dir, s32 mode) {
    BoxObj *q = (BoxObj *)0x1F800000;

    func_80073264(box, MSCRATCH);
    q->out = (BoxHit *)D_801C8DC4;
    q->mode = mode;
    q->meshes = (CollMesh *)D_801A8DB8;
    q->areaIdx = func_80074DC4((u32 *)MSCRATCH, D_801B8DB8_s.nwords);
    while (q->areaIdx != -1) {
        q->area = (Area *)&D_801B8DB8[q->areaIdx];
        if (func_8007426C(box[0].vx, box[1].vx, q->area->unk18, q->area->unk20) != 0
            && func_8007426C(box[0].vy, box[1].vy, q->area->unk1A, q->area->unk22) != 0
            && func_8007426C(box[0].vz, box[1].vz, q->area->unk1C, q->area->unk24) != 0) {
            if (dir == NULL) {
                q->dir = NULL;
            } else {
                q->dir = (SVECTOR *)q->unk58;
            }
            func_80074AA4(q, box, dir);
            q->mesh = &q->meshes[q->area->tmd];
            q->polys = q->mesh->polys;
            q->groups = func_80074A0C((s32 *)(q->polys + 4), q->lo.vx - q->alo.vx, q->hi.vx - q->alo.vx,
                                      q->ahi.vx - q->alo.vx);
            q->groups &= func_80074A0C((s32 *)(q->polys + 0x24), q->lo.vy - q->alo.vy, q->hi.vy - q->alo.vy,
                                       q->ahi.vy - q->alo.vy);
            q->groups &= func_80074A0C((s32 *)(q->polys + 0x44), q->lo.vz - q->alo.vz, q->hi.vz - q->alo.vz,
                                       q->ahi.vz - q->alo.vz);
            if (q->groups != 0) {
                q->cur = (CollPoly *)(q->polys + 0x64);
                q->end = q->cur + *(u16 *)q->polys;
                q->nper = (*(u16 *)q->polys >> 5) + 1;
                func_80074300(q);
            }
        }
        q->areaIdx = func_80074DC4(NULL);
    }
    q->out->poly = NULL;
    return q->out != (BoxHit *)D_801C8DC4;
}

/* AC1 fdat202 func_8006F7A0 */
s32 func_80074A0C(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 result;
    s32 n;

    if (arg1 < 0) {
        arg1 = 0;
    } else if (arg1 == arg3) {
        arg1--;
    }
    if (arg2 >= arg3) {
        arg2 = arg3 - 1;
    }
    if (arg3 == 0) {
        return *arg0;
    }
    arg1 = (arg1 * 8) / arg3;
    arg2 = (arg2 * 8) / arg3;
    arg0 += arg1;
    result = *arg0++;
    n = arg2 - arg1;
    while (n-- > 0) {
        result |= *arg0++;
    }
    return result;
}

/* AC1 fdat202 func_8006F83C */
void func_80074AA4(BoxObj *q, SVECTOR *box, SVECTOR *dir) {
    s32 turns = -q->area->unk16 & 3;

    q->corner.vx = (box[0].vx - q->area->unk10) << 2;
    q->corner.vy = (box[0].vy - q->area->unk12) << 2;
    q->corner.vz = (box[0].vz - q->area->unk14) << 2;
    func_80074C94((Sub8004DE88 *)&q->corner, (Sub8004DE88 *)&q->lo, turns);
    q->corner.vx = (box[1].vx - q->area->unk10) << 2;
    q->corner.vy = (box[1].vy - q->area->unk12) << 2;
    q->corner.vz = (box[1].vz - q->area->unk14) << 2;
    func_80074C94((Sub8004DE88 *)&q->corner, (Sub8004DE88 *)&q->hi, turns);
    func_80074D74((Obj8006FB14 *)&q->lo);
    q->corner.vx = (q->area->unk18 - q->area->unk10) << 2;
    q->corner.vy = (q->area->unk1A - q->area->unk12) << 2;
    q->corner.vz = (q->area->unk1C - q->area->unk14) << 2;
    func_80074C94((Sub8004DE88 *)&q->corner, (Sub8004DE88 *)&q->alo, turns);
    q->corner.vx = (q->area->unk20 - q->area->unk10) << 2;
    q->corner.vy = (q->area->unk22 - q->area->unk12) << 2;
    q->corner.vz = (q->area->unk24 - q->area->unk14) << 2;
    func_80074C94((Sub8004DE88 *)&q->corner, (Sub8004DE88 *)&q->ahi, turns);
    func_80074D74((Obj8006FB14 *)&q->alo);
    if (dir != NULL) {
        func_80074C94((Sub8004DE88 *)dir, (Sub8004DE88 *)q->dir, turns);
    }
}

/* AC1 fdat202 func_8006FA30 */
void func_80074C94(Sub8004DE88 *arg0, Sub8004DE88 *arg1, s32 arg2) {
    switch (arg2) {
    case 0:
        arg1->unk0 = arg0->unk0;
        arg1->unk2 = arg0->unk2;
        arg1->unk4 = arg0->unk4;
        break;
    case 1:
        arg1->unk0 = -arg0->unk4;
        arg1->unk2 = arg0->unk2;
        arg1->unk4 = arg0->unk0;
        break;
    case 2:
        arg1->unk0 = -arg0->unk0;
        arg1->unk2 = arg0->unk2;
        arg1->unk4 = -arg0->unk4;
        break;
    case 3:
        arg1->unk0 = arg0->unk4;
        arg1->unk2 = arg0->unk2;
        arg1->unk4 = -arg0->unk0;
        break;
    }
}

/* AC1 fdat202 func_8006FB14 */
void func_80074D74(Obj8006FB14 *arg0) {
    s16 t;

    if (arg0->unk0 > arg0->unk8) {
        t = arg0->unk0;
        arg0->unk0 = arg0->unk8;
        arg0->unk8 = t;
    }
    if (arg0->unk4 > arg0->unkC) {
        t = arg0->unk4;
        arg0->unk4 = arg0->unkC;
        arg0->unkC = t;
    }
}

/* AC1 fdat202 func_8006FB6C: the set bits of a mask, one per call, strtok-style: (mask, words) starts
   over, NULL continues after the last bit returned; -1 when there are no more. */
s32 func_80074DC4(u32 *bits, ...) {
    if (bits != NULL) {
        D_801A8D68 = 0;
        D_801A8D60 = bits;
        D_801A8D6C = ((s32 *)&bits)[1];
    } else {
        goto next;
    }
    do {
        D_801A8D64 = *D_801A8D60++;
        if (D_801A8D64 != 0) {
            D_801A8D70 = 32;
            while (1) {
                if (D_801A8D64 & 1) {
                    return D_801A8D68;
                }
            next:
                D_801A8D64 >>= 1;
                D_801A8D68++;
                D_801A8D70--;
                if (D_801A8D70 == 0) {
                    break;
                }
            }
        } else {
            D_801A8D68 += 32;
        }
    } while (--D_801A8D6C != 0);
    return -1;
}

/* AC1 fdat202 func_8006FC88 */
void func_80074EC0(VECTOR *in, VECTOR *out, s32 rot) {
    switch (rot) {
    case 0:
        out->vx = in->vx;
        out->vy = in->vy;
        out->vz = in->vz;
        break;
    case 1:
        out->vx = -in->vz;
        out->vy = in->vy;
        out->vz = in->vx;
        break;
    case 2:
        out->vx = -in->vx;
        out->vy = in->vy;
        out->vz = -in->vz;
        break;
    case 3:
        out->vx = in->vz;
        out->vy = in->vy;
        out->vz = -in->vx;
        break;
    }
}

/* AC1 fdat202 func_8006FD6C */
void func_80074FA0(SegQuery *q, s32 *seg) {
    s32 turns = -q->area->unk16 & 3;

    q->tmp.vx = (seg[0] - q->area->unk10) << 2;
    q->tmp.vy = (seg[1] - q->area->unk12) << 2;
    q->tmp.vz = (seg[2] - q->area->unk14) << 2;
    func_80074EC0(&q->tmp, (VECTOR *)q->a, turns);
    q->tmp.vx = (seg[3] - q->area->unk10) << 2;
    q->tmp.vy = (seg[4] - q->area->unk12) << 2;
    q->tmp.vz = (seg[5] - q->area->unk14) << 2;
    func_80074EC0(&q->tmp, (VECTOR *)q->b, turns);
    q->tmp2.vx = (q->area->unk18 - q->area->unk10) << 2;
    q->tmp2.vy = (q->area->unk1A - q->area->unk12) << 2;
    q->tmp2.vz = (q->area->unk1C - q->area->unk14) << 2;
    func_80074C94((Sub8004DE88 *)&q->tmp2, (Sub8004DE88 *)&q->alo, turns);
    q->tmp2.vx = (q->area->unk20 - q->area->unk10) << 2;
    q->tmp2.vy = (q->area->unk22 - q->area->unk12) << 2;
    q->tmp2.vz = (q->area->unk24 - q->area->unk14) << 2;
    func_80074C94((Sub8004DE88 *)&q->tmp2, (Sub8004DE88 *)&q->ahi, turns);
    func_80074D74((Obj8006FB14 *)&q->alo);
}

/* AC1 fdat202 func_8006F028 */
void func_80075164(long sxy0, long sxy1, long sxy2, long *opz) {
    gte_ldsxy3(sxy0, sxy1, sxy2);
    gte_nclip();
    gte_stopz(opz);
}

/* AC1 fdat202 func_8006FF58 */
s32 func_80075188(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 a;
    s32 b;
    s32 c;
    s32 ret;

    func_80075164(arg1, arg2, arg0, &a);
    func_80075164(arg2, arg3, arg0, &b);
    func_80075164(arg3, arg1, arg0, &c);
    ret = 0;
    if ((a >= 0 && b >= 0 && c >= 0) || (a <= 0 && b <= 0 && c <= 0)) {
        ret = 1;
    }
    return ret;
}

/* AC1 fdat202 func_8007003C */
s32 func_80075268(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 ret;

    func_80075164(arg1, arg2, arg0, &a);
    func_80075164(arg2, arg4, arg0, &b);
    func_80075164(arg4, arg3, arg0, &c);
    func_80075164(arg3, arg1, arg0, &d);
    ret = 0;
    if ((a >= 0 && b >= 0 && c >= 0 && d >= 0) || (a <= 0 && b <= 0 && c <= 0 && d <= 0)) {
        ret = 1;
    }
    return ret;
}

/* AC1 fdat202 func_80070168: the segment against a collision polygon: the plane's hit point (stored in out, each axis range-checked and kept
   within the segment), packed with the polygon's vertices into 2D points on the plane the hdr bits pick, then the
   triangle (func_80075188) or quad (func_80075268) test. The dead compares only shape the allocation: AC1's plus
   MOA's `(u32)(h + 0x8000) > 0xFFFF` tests; the msk compares against two values each, so local-alloc's
   update_equiv_regs (set once, used once: moved next to its use) leaves the lui before the fourth-vertex branch,
   where jump2's delete_computation can't reach it (retail's dead `lui v1, 0xFFFF` in the branch's delay slot);
   the dead test after hy's range check is on t (one ref fewer for hy, one more for t: retail's t6/t7/t8). */
s32 func_80075390(SVECTOR *verts, CollPoly *poly, s32 *seg, SVECTOR *out) {
    s32 nx;
    s32 ny;
    s32 nz;
    s32 den;
    s32 t;
    s32 q;
    s32 hx;
    s32 hy;
    s32 hz;
    s32 p;
    s32 a;
    s32 b;
    s32 c;
    SVECTOR *v;
    s32 d;
    u32 msk0;
    u32 msk1;
    u32 msk2;
    s32 k;
    u32 e;
    s32 n;

    nx = ((s16 *)poly)[1];
    ny = poly->unk4;
    nz = poly->unk6;
    den = nx * seg[3] + ny * seg[4] + nz * seg[5];
    if (den == 0) {
        return 0;
    }
    den >>= 12;
    if (den == 0) {
        den = 1;
    }
    q = nz * seg[2];
    t = -(nx * seg[0] + ny * seg[1] + q + poly->d) >> 12;
    hx = (seg[3] * t) / den + seg[0];
    out->vx = hx;
    if ((u32)(hx + 0x8000) > 0xFFFF) {
        return 0;
    }
    if (seg[3] > 0) {
        e = hx - seg[0];
        if ((u32)seg[3] < e) {
            return 0;
        }
    } else {
        e = seg[0] - hx;
        if ((u32)-seg[3] < e) {
            return 0;
        }
    }
    k = q;
    if (q < 0) {
        k = 0;
    }
    k = 0;
    hy = (seg[4] * t) / den + seg[1];
    out->vy = hy;
    if ((u32)(hy + 0x8000) > 0xFFFF) {
        return 0;
    }
    k = t;
    if (t < 0) {
        k = 0;
    }
    k = 0;
    if (seg[4] > 0) {
        e = hy - seg[1];
        if ((u32)seg[4] < e) {
            return 0;
        }
    } else {
        e = seg[1] - hy;
        if ((u32)-seg[4] < e) {
            return 0;
        }
    }
    hz = (seg[5] * t) / den + seg[2];
    out->vz = hz;
    if ((u32)(hz + 0x8000) > 0xFFFF) {
        return 0;
    }
    if (seg[5] > 0) {
        e = hz - seg[2];
        if ((u32)seg[5] < e) {
            return 0;
        }
    } else {
        e = seg[2] - hz;
        if ((u32)-seg[5] < e) {
            return 0;
        }
    }
    switch ((s32)((poly->hdr >> 2) & 3)) {
    case 0:
        p = hz & 0xFFFF;
        p |= hy << 16;
        v = &verts[poly->v0];
        a = (u16)v->vz;
        a |= (u16)v->vy << 16;
        v = &verts[poly->v1];
        b = (u16)v->vz;
        b |= (u16)v->vy << 16;
        v = &verts[poly->v2];
        n = poly->v3;
        c = (u16)v->vz;
        c |= (u16)v->vy << 16;
        if ((u8)(u32)v & 0x100) {
            v = 0;
        }
        msk0 = 0xFFFF0000;
        if (n == 0xFFF) {
            return func_80075188(p, a, b, c);
        }
        k = c;
        if (c < msk0) {
            k = msk0;
        }
        k = 0;
        k = b;
        if (b < msk0) {
            k = msk0;
        }
        k = 0;
        v = &verts[n];
        d = (u16)v->vz;
        d |= (u16)v->vy << 16;
        return func_80075268(p, a, b, c, d);
    case 1:
        p = hz & 0xFFFF;
        p |= hx << 16;
        v = &verts[poly->v0];
        a = (u16)v->vz;
        a |= (u16)v->vx << 16;
        v = &verts[poly->v1];
        b = (u16)v->vz;
        b |= (u16)v->vx << 16;
        v = &verts[poly->v2];
        n = poly->v3;
        c = (u16)v->vz;
        c |= (u16)v->vx << 16;
        if ((u8)(u32)v & 0x100) {
            v = 0;
        }
        msk1 = 0xFFFF0000;
        if (n == 0xFFF) {
            return func_80075188(p, a, b, c);
        }
        k = c;
        if (c < msk1) {
            k = msk1;
        }
        k = 0;
        k = b;
        if (b < msk1) {
            k = msk1;
        }
        k = 0;
        v = &verts[n];
        d = (u16)v->vz;
        d |= (u16)v->vx << 16;
        return func_80075268(p, a, b, c, d);
    case 2:
        p = hy & 0xFFFF;
        p |= hx << 16;
        v = &verts[poly->v0];
        a = (u16)v->vy;
        a |= (u16)v->vx << 16;
        v = &verts[poly->v1];
        b = (u16)v->vy;
        b |= (u16)v->vx << 16;
        v = &verts[poly->v2];
        n = poly->v3;
        c = (u16)v->vy;
        c |= (u16)v->vx << 16;
        if ((u8)(u32)v & 0x100) {
            v = 0;
        }
        msk2 = 0xFFFF0000;
        if (n == 0xFFF) {
            return func_80075188(p, a, b, c);
        }
        k = c;
        if (c < msk2) {
            k = msk2;
        }
        k = 0;
        k = b;
        if (b < msk2) {
            k = msk2;
        }
        k = 0;
        v = &verts[n];
        d = (u16)v->vy;
        d |= (u16)v->vx << 16;
        return func_80075268(p, a, b, c, d);
    default:
        k = p;
        if (p < a) {
            k = a;
        }
        k = 0;
        k = b;
        if (b < c) {
            k = c;
        }
        k = 0;
        k = d;
        if (d < p) {
            k = p;
        }
        k = 0;
        k = p;
        if (p < c) {
            k = c;
        }
        k = 0;
        k = a;
        if (a < b) {
            k = b;
        }
        k = 0;
        k = p;
        if (p < b) {
            k = b;
        }
        k = 0;
        k = a;
        if (a < c) {
            k = c;
        }
        k = 0;
        k = a;
        if (a < 0) {
            k = 0;
        }
        k = 0;
        k = p;
        if (p < 0) {
            k = 0;
        }
        k = 0;
        return k;
    }
    return 0;
}

void *func_80075838(s32 *seg, Sub8004DE88 *out, s32 mask) {
    SegQuery *q = (SegQuery *)0x1F800000;
    s32 d;

    func_80073440(seg, MSCRATCH);
    q->dist = 0x7FFFFFFF;
    q->bpoly = NULL;
    q->meshes = (CollMesh *)D_801A8DB8;
    q->areaIdx = func_80074DC4((u32 *)MSCRATCH, D_801B8DB8_s.nwords);
    while (q->areaIdx != -1) {
        q->area = (Area *)&D_801B8DB8[q->areaIdx];
        func_80074FA0(q, seg);
        q->mesh = &q->meshes[q->area->tmd];
        q->polys = q->mesh->polys;
        if (*(u16 *)q->polys < 0x10) {
            q->b[0] -= q->a[0];
            q->b[1] -= q->a[1];
            q->b[2] -= q->a[2];
            q->cur = (CollPoly *)(q->polys + 0x64);
            q->end = q->gend = q->cur + *(u16 *)q->polys;
            goto walk;
        }
        q->groups = func_80075CB8(q->polys, q->a, &q->alo);
        if (q->groups != 0) {
            q->b[0] -= q->a[0];
            q->b[1] -= q->a[1];
            q->b[2] -= q->a[2];
            q->cur = (CollPoly *)(q->polys + 0x64);
            q->end = q->cur + *(u16 *)q->polys;
            q->nper = (*(u16 *)q->polys >> 5) + 1;
            do {
                if (q->groups & 1) {
                    q->gend = q->cur + q->nper;
                    if (q->end < q->gend) {
                        q->gend = q->end;
                    }
                walk:
                    do {
                        if ((((u16 *)q->cur)[7] & 7 & mask) == 0
                            && func_80075390(q->mesh->verts, q->cur, q->a, &q->hit) != 0) {
                            d = (q->a[0] >= q->hit.vx ? q->a[0] - q->hit.vx : q->hit.vx - q->a[0])
                                + (q->a[1] >= q->hit.vy ? q->a[1] - q->hit.vy : q->hit.vy - q->a[1])
                                + (q->a[2] >= q->hit.vz ? q->a[2] - q->hit.vz : q->hit.vz - q->a[2]);
                            if (d < q->dist) {
                                q->dist = d;
                                q->best = q->hit;
                                q->barea = q->area;
                                q->bpoly = q->cur;
                                q->bmesh = q->mesh;
                            }
                        }
                        q->cur++;
                    } while (q->cur < q->gend);
                } else {
                    q->cur += q->nper;
                }
                q->groups >>= 1;
            } while (q->cur < q->end);
        }
        q->areaIdx = func_80074DC4(NULL);
    }
    if (q->bpoly != NULL) {
        func_80074C94((Sub8004DE88 *)&q->best, (Sub8004DE88 *)&q->hit, q->barea->unk16);
        out->unk0 = q->barea->unk10 + (q->hit.vx >> 2);
        out->unk2 = q->barea->unk12 + (q->hit.vy >> 2);
        out->unk4 = q->barea->unk14 + (q->hit.vz >> 2);
        D_801B8DB8_s.hit.poly = q->bpoly;
        D_801B8DB8_s.hit.area = q->barea;
        return D_801C8DC4;
    }
    return NULL;
}

/* AC1 fdat202 func_80070A00 */
s32 func_80075C64(Obj80070A00 *arg0, u32 arg1, u32 arg2, u32 arg3) {
    if (arg1 < 8 && arg2 < 8 && arg3 < 8) {
        return arg0->unk4[arg1] & arg0->unk24[arg2] & arg0->unk44[arg3];
    }
    return 0;
}

/* AC1 fdat202 func_80070A58 */
u32 func_80075CB8(Obj80070A00 *g, s32 *a, SVECTOR *box) {
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    s32 z0;
    s32 z1;
    s32 w;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 adx;
    s32 ady;
    s32 adz;
    s32 ex;
    s32 ey;
    s32 ez;
    s32 sx;
    s32 sy;
    s32 sz;
    s32 m;
    s32 axis;
    s32 n;
    s32 k;
    u32 mask;

    x0 = a[0] - box[0].vx;
    x1 = a[3] - box[0].vx;
    w = box[1].vx - box[0].vx;
    if (w == 0) {
        x1 = 0;
        x0 = 0;
    } else {
        x0 = (x0 * 8) / w;
        x1 = (x1 * 8) / w;
    }
    y0 = a[1] - box[0].vy;
    y1 = a[4] - box[0].vy;
    w = box[1].vy - box[0].vy;
    if (w == 0) {
        y1 = 0;
        y0 = 0;
    } else {
        y0 = (y0 * 8) / w;
        y1 = (y1 * 8) / w;
    }
    z0 = a[2] - box[0].vz;
    z1 = a[5] - box[0].vz;
    w = box[1].vz - box[0].vz;
    if (w == 0) {
        z1 = 0;
        z0 = 0;
    } else {
        z0 = (z0 * 8) / w;
        z1 = (z1 * 8) / w;
    }
    dx = x1 - x0;
    if (dx > 0) {
        adx = dx;
        sx = 1;
    } else {
        adx = -dx;
        sx = -1;
    }
    dy = y1 - y0;
    if (dy > 0) {
        ady = dy;
        sy = 1;
    } else {
        ady = -dy;
        sy = -1;
    }
    dz = z1 - z0;
    if (dz > 0) {
        adz = dz;
        sz = 1;
    } else {
        adz = -dz;
        sz = -1;
    }
    m = adx;
    axis = 0;
    if (m < ady) {
        m = ady;
        axis = 1;
    }
    if (m < adz) {
        m = adz;
        axis = 2;
    }
    ez = m >> 1;
    ey = ez;
    ex = ez;
    n = m;
    if (m > 0) {
        switch (axis) {
        case 0:
            if (x0 < 0) {
                k = -x0;
                x0 = 0;
            clip0:
                y0 += (dy * k) / m;
                z0 += (dz * k) / m;
                n -= k;
            } else if (x0 >= 8) {
                k = x0 - 7;
                x0 = 7;
                goto clip0;
            }
            if (x1 < 0) {
                n += x1;
            } else if (x1 >= 8) {
                n = 7 - x1 + n;
            }
            break;
        case 1:
            if (y0 < 0) {
                k = -y0;
                y0 = 0;
            clip1:
                x0 += (dx * k) / m;
                z0 += (dz * k) / m;
                n -= k;
            } else if (y0 >= 8) {
                k = y0 - 7;
                y0 = 7;
                goto clip1;
            }
            if (y1 < 0) {
                n += y1;
            } else if (y1 >= 8) {
                n = 7 - y1 + n;
            }
            break;
        case 2:
            if (z0 < 0) {
                k = -z0;
                z0 = 0;
            clip2:
                x0 += (dx * k) / m;
                y0 += (dy * k) / m;
                n -= k;
            } else if (z0 >= 8) {
                k = z0 - 7;
                z0 = 7;
                goto clip2;
            }
            if (z1 < 0) {
                n += z1;
            } else if (z1 >= 8) {
                n = 7 - z1 + n;
            }
            break;
        }
    }
    mask = 0;
    for (;;) {
        mask |= func_80075C64(g, x0, y0, z0);
        mask |= func_80075C64(g, x0 + sx, y0, z0);
        mask |= func_80075C64(g, x0, y0 + sy, z0);
        mask |= func_80075C64(g, x0, y0, z0 + sz);
        if (n-- <= 0) {
            break;
        }
        ex -= adx;
        if (ex <= 0) {
            x0 += sx;
            ex += m;
        }
        ey -= ady;
        if (ey <= 0) {
            y0 += sy;
            ey += m;
        }
        ez -= adz;
        if (ez <= 0) {
            z0 += sz;
            ez += m;
        }
    }
    return mask;
}

/* AC1 fdat202 func_80070F30: after func_80074744, the nearest target off side mask (func_80072E10), its
   unk14 copied to out if given; with arg3 == -1, the first tracked object off the side. NULL when none. */
Target *func_80076184(s32 arg0, s32 arg1, SVECTOR *out, s32 arg3, s32 mask) {
    Target *t;
    Target *p;

    func_80074744(arg0, arg1, arg3);
    if (arg3 != -1) {
        t = func_80072E10(mask);
        if (t == NULL) {
            return NULL;
        }
        if (out != NULL) {
            *out = t->unk14;
        }
        return t;
    } else {
        for (p = D_801C8DC4; p->obj != NULL; p++) {
            if (!((p->obj->flags & 7) & mask)) {
                return p;
            }
        }
    }
    return NULL;
}

/* AC1 fdat202 func_80071014 */
Target *func_80076258(SVECTOR *c, s32 w, s32 h, SVECTOR *dir, SVECTOR *out, s32 arg5, s32 mask) {
    SVECTOR box[2];
    SVECTOR v;
    SVECTOR hit;
    Target *t;

    box[0].vx = c->vx - w;
    box[1].vx = c->vx + w;
    box[0].vz = c->vz - w;
    box[1].vz = c->vz + w;
    box[0].vy = c->vy - h;
    box[1].vy = c->vy;
    if (dir != NULL) {
        v.vx = dir->vx << 2;
        v.vy = dir->vy << 2;
        v.vz = dir->vz << 2;
        t = func_80076184((s32)box, (s32)&v, &hit, arg5, mask);
        out->vx = hit.vx >= 0 ? (u32)(hit.vx + 3) >> 2 : -((-hit.vx + 3) >> 2);
        out->vy = hit.vy >= 0 ? (u32)(hit.vy + 3) >> 2 : -((-hit.vy + 3) >> 2);
        out->vz = hit.vz >= 0 ? (u32)(hit.vz + 3) >> 2 : -((-hit.vz + 3) >> 2);
    } else {
        t = func_80076184((s32)box, 0, NULL, arg5, mask);
    }
    return t;
}

/* AC1 fdat202 func_8006F028 */
void func_800763C8(long sxy0, long sxy1, long sxy2, long *opz) {
    gte_ldsxy3(sxy0, sxy1, sxy2);
    gte_nclip();
    gte_stopz(opz);
}

/* AC1 fdat202 func_80071244 */
void func_800763EC(Obj80071610 *arg0, s32 x, s32 z) {
    u8 unused[8]; /* retail keeps an 8-byte frame it never touches */
    CollQuery *q = (CollQuery *)arg0;
    s32 y;
    s32 p;

    y = -(q->unk10E * x + q->unk110 * z + q->poly.d) / q->unk10C;
    p = z & 0xFFFF;
    p |= x << 16;
    if (y < q->unk112 || q->unk114 < y) {
        return;
    }
    if (q->poly.i0_0 == 1) {
        func_800763C8(*(s32 *)q->corner[0], *(s32 *)q->corner[1], p, &q->side[0]);
        func_800763C8(*(s32 *)q->corner[2], *(s32 *)q->corner[0], p, &q->side[1]);
        if (q->poly.v3 == 0xFFF) {
            func_800763C8(*(s32 *)q->corner[1], *(s32 *)q->corner[2], p, &q->side[2]);
            if ((q->side[0] >= 0 && q->side[1] >= 0 && q->side[2] >= 0)
                || (q->side[0] <= 0 && q->side[1] <= 0 && q->side[2] <= 0)) {
                goto record;
            }
            return;
        } else {
            func_800763C8(*(s32 *)q->corner[1], *(s32 *)q->corner[3], p, &q->side[2]);
            func_800763C8(*(s32 *)q->corner[3], *(s32 *)q->corner[2], p, &q->side[3]);
            if ((q->side[0] >= 0 && q->side[1] >= 0 && q->side[2] >= 0 && q->side[3] >= 0)
                || (q->side[0] <= 0 && q->side[1] <= 0 && q->side[2] <= 0 && q->side[3] <= 0)) {
                goto record;
            }
            return;
        }
    }
record:
    q->out->unkC.vy = q->area->unk12 + (y >> 2);
    q->out->unkC.vx = x;
    q->out->unkC.vz = z;
    q->out->area = q->area;
    q->out->poly = q->cur;
    q->out->mesh = q->mesh;
    q->out++;
}

/* AC1 fdat202 func_800714C4 */
void func_8007666C(Sub8004DE88 *arg0, Obj80071610 *arg1) {
    CollQuery *q = (CollQuery *)arg1;
    s32 x0;
    s32 z0;
    u16 x1;
    u16 z1;

    q->corner[0][0] = q->v[0]->vz;
    q->corner[0][1] = q->v[0]->vx;
    q->corner[1][0] = q->v[1]->vz;
    q->corner[1][1] = q->v[1]->vx;
    q->corner[2][0] = q->v[2]->vz;
    q->corner[2][1] = q->v[2]->vx;
    if (q->poly.v3 != 0xFFF) {
        q->corner[3][0] = q->v[3]->vz;
        q->corner[3][1] = q->v[3]->vx;
    }
    q->unk10C = q->poly.unk4;
    q->unk10E = q->poly.hdr >> 16;
    q->unk110 = q->poly.unk6;
    q->unk112 = q->lo[1];
    q->unk114 = q->hi[1];
    x0 = q->lo[0];
    z0 = q->lo[2];
    x1 = q->hi[0];
    z1 = q->hi[2];
    func_800763EC(arg1, (s16)x0, (s16)z0);
    func_800763EC(arg1, (s16)x1, (s16)z0);
    func_800763EC(arg1, (s16)x0, (s16)z1);
    func_800763EC(arg1, (s16)x1, (s16)z1);
}

/* AC1 fdat202 func_80071610 */
void func_800767B4(Obj80071610 *arg0) {
    Sub8004DE88 *base;

    base = arg0->unk94->unk0;
    arg0->unkC0[0] = &base[arg0->unkA8_3];
    arg0->unkC0[1] = &base[arg0->unkA8_19];
    arg0->unkC0[2] = &base[arg0->unkAC_3];
    if (arg0->unk9C & 1) {
        arg0->unkC0[3] = &base[arg0->unkAC_19];
    }
    if (func_8007426C(arg0->unk5C, arg0->unk68, arg0->unkC0[(arg0->unk9C >> 4) & 3]->unk0, arg0->unkC0[(arg0->unk9C >> 10) & 3]->unk0) != 0
        && func_8007426C(arg0->unk60, arg0->unk6C, arg0->unkC0[(arg0->unk9C >> 6) & 3]->unk2, arg0->unkC0[(arg0->unk9C >> 12) & 3]->unk2) != 0
        && func_8007426C(arg0->unk64, arg0->unk70, arg0->unkC0[(arg0->unk9C >> 8) & 3]->unk4, arg0->unkC0[(arg0->unk9C >> 14) & 3]->unk4) != 0) {
        func_8007666C(base, arg0);
    }
}

/* AC1 fdat202 func_80071768 */
void func_80076908(Obj80071610 *arg0) {
    CollQuery *q = (CollQuery *)arg0;

    do {
        if (q->groups & 1) {
            q->gend = q->cur + q->nper;
            if (q->end < q->gend) {
                q->gend = q->end;
            }
            do {
                if ((q->dir <= 0 || q->cur->unk4 > 0) && (q->dir >= 0 || q->cur->unk4 < 0)) {
                    q->poly = *q->cur;
                    func_800767B4((Obj80071610 *)q);
                }
                q->cur++;
            } while (q->cur < q->gend);
        } else {
            q->cur += q->nper;
        }
        q->groups >>= 1;
    } while (q->cur < q->end);
}

/* AC1 fdat202 func_800718B4 (reworked): orders a box's x and z corners (lo <= hi). */
void func_80076A50(Obj800718B4 *arg0) {
    s16 t;

    if (arg0->unk0 > arg0->unkC) {
        t = arg0->unk0;
        arg0->unk0 = arg0->unkC;
        arg0->unkC = t;
    }
    if (arg0->unk8 > arg0->unk14) {
        t = arg0->unk8;
        arg0->unk8 = arg0->unk14;
        arg0->unk14 = t;
    }
}

/* AC1 fdat202 func_80071904 */
void func_80076AB0(CollQuery *q, SVECTOR *box) {
    s32 turns = -q->area->unk16 & 3;

    q->tmp.vx = (box[0].vx - q->area->unk10) << 2;
    q->tmp.vy = (box[0].vy - q->area->unk12) << 2;
    q->tmp.vz = (box[0].vz - q->area->unk14) << 2;
    func_80074EC0(&q->tmp, (VECTOR *)q->lo, turns);
    q->tmp.vx = (box[1].vx - q->area->unk10) << 2;
    q->tmp.vy = (box[1].vy - q->area->unk12) << 2;
    q->tmp.vz = (box[1].vz - q->area->unk14) << 2;
    func_80074EC0(&q->tmp, (VECTOR *)q->hi, turns);
    func_80076A50((Obj800718B4 *)q->lo);
    q->tmp2.vx = (q->area->unk18 - q->area->unk10) << 2;
    q->tmp2.vy = (q->area->unk1A - q->area->unk12) << 2;
    q->tmp2.vz = (q->area->unk1C - q->area->unk14) << 2;
    func_80074C94((Sub8004DE88 *)&q->tmp2, (Sub8004DE88 *)&q->alo, turns);
    q->tmp2.vx = (q->area->unk20 - q->area->unk10) << 2;
    q->tmp2.vy = (q->area->unk22 - q->area->unk12) << 2;
    q->tmp2.vz = (q->area->unk24 - q->area->unk14) << 2;
    func_80074C94((Sub8004DE88 *)&q->tmp2, (Sub8004DE88 *)&q->ahi, turns);
    func_80074D74((Obj8006FB14 *)&q->alo);
}

/* AC1 fdat202 func_80071ADC */
s32 func_80076C84(s32 arg0, s32 arg1) {
    CollQuery *q = CSCRATCH;

    func_80073264((SVECTOR *)arg0, MSCRATCH);
    q->out = (struct BoxHit *)D_801C8DC4;
    q->dir = arg1;
    q->meshes = (CollMesh *)D_801A8DB8;
    q->areaIdx = func_80074DC4((u32 *)MSCRATCH, D_801B8DB8_s.nwords);
    while (q->areaIdx != -1) {
        q->area = (Area *)&D_801B8DB8[q->areaIdx];
        if (func_8007426C(((SVECTOR *)arg0)[0].vx, ((SVECTOR *)arg0)[1].vx, q->area->unk18, q->area->unk20) != 0
            && func_8007426C(((SVECTOR *)arg0)[0].vy, ((SVECTOR *)arg0)[1].vy, q->area->unk1A, q->area->unk22) != 0
            && func_8007426C(((SVECTOR *)arg0)[0].vz, ((SVECTOR *)arg0)[1].vz, q->area->unk1C, q->area->unk24) != 0) {
            func_80076AB0(q, (SVECTOR *)arg0);
            q->mesh = &q->meshes[q->area->tmd];
            q->polys = q->mesh->polys;
            q->groups = func_80074A0C((s32 *)(q->polys + 4), q->lo[0] - q->alo.vx,
                                             q->hi[0] - q->alo.vx, q->ahi.vx - q->alo.vx);
            q->groups &= func_80074A0C((s32 *)(q->polys + 0x24), q->lo[1] - q->alo.vy,
                                              q->hi[1] - q->alo.vy, q->ahi.vy - q->alo.vy);
            q->groups &= func_80074A0C((s32 *)(q->polys + 0x44), q->lo[2] - q->alo.vz,
                                              q->hi[2] - q->alo.vz, q->ahi.vz - q->alo.vz);
            if (q->groups != 0) {
                q->cur = (CollPoly *)(q->polys + 0x64);
                q->end = q->cur + *(u16 *)q->polys;
                q->nper = (*(u16 *)q->polys >> 5) + 1;
                func_80076908((Obj80071610 *)q);
            }
        }
        q->areaIdx = func_80074DC4(NULL);
    }
    q->out->poly = NULL;
    return q->out != (struct BoxHit *)D_801C8DC4;
}

/* The target with the smallest d.vy among the tracked objects off the sides in mask (NULL: none). */
Target *func_80076EF4(s32 mask) {
    s32 min = 0x7FFFFFFF;
    Target *r = NULL;
    Target *p;

    for (p = D_801C8DC4; p->obj != NULL; p++) {
        if (!((p->obj->flags & 7) & mask)) {
            if (p->d.vy < min) {
                min = p->d.vy;
                r = p;
            }
        }
    }
    return r;
}

/* AC1 fdat203 func_80071148 */
void *func_80076F6C(s32 arg0, s32 arg1) {
    void *p;

    if (func_80076C84(arg0, 1) != 0) {
        p = func_80076EF4(arg1);
        if (p != NULL) {
            return p;
        }
        return NULL;
    }
    return NULL;
}

void func_80076FB4(u8 *data, u32 size) {
    u32 *s;
    u32 *d;
    u32 *row;
    s32 n;
    s32 i;
    s32 j;
    Area *a;
    u8 *p;
    u8 *q;
    u16 *heap;
    u32 flags;
    u32 w;
    s32 c0;
    s32 c1;

    D_801B8DB8_s.count = 0;
    func_80072D9C();
    p = data;
    size = (size + 3) & ~3;
    n = (size - 0x6800) >> 2;
    q = p + 0x6800;
    s = (u32 *)q + n;
    d = D_801C0DB8 + n;
    while (--n != -1) {
        *--d = *--s;
    }
    data = p + 0x6800;
    row = D_801C0DB8;
    n = 0x200;
    do {
        data -= 0x34;
        row -= 16;
        s = (u32 *)(data + 0x34);
        d = row + 13;
        j = 13;
        do {
            *--d = *--s;
        } while (--j != 0);
    } while (--n != 0);
    a = (Area *)D_801B8DB8;
    p = (u8 *)a;
    heap = (u16 *)D_801C0DB8;
    for (i = 0; i < 0x200; a++, i++) {
        p += 0x28;
        flags = *(u32 *)p;
        p += 4;
        w = *(u32 *)p;
        p += 4;
        c0 = *p;
        p += 1;
        c1 = *p;
        p += 0xF;
        a->flags = flags;
        a->unk34 = w;
        if ((a->flags >> 15) & 1) {
            a->unk34 = (w & ~0xFFF) | (((w & 0xFFF) * (w & 0xFFF)) >> 12);
        }
        a->unk3C = c0;
        a->kind = c1;
        if (a->unk6 != -1 && a->tmd != -1) {
            a->links = heap;
            heap += a->nlinks + a->unkE;
            a->unk16 = ((u16)a->unk16 >> 10) & 3;
            if (c0 == 0) {
                a->unk38 = NULL;
            } else {
                a->unk38 = heap;
                heap += c0;
            }
            func_80072FAC(((a->flags >> 9) & 1) ? (Sub8004DE88 *)&a->unk18 : (Sub8004DE88 *)a, i);
            D_801B8DB8_s.count = i + 1;
            a->ops = NULL;
        } else {
            a->unk6 = -1;
            a->ops = NULL;
            a->links = NULL;
        }
    }
    D_801B8DB8_s.nwords = (D_801B8DB8_s.count + 31) / 32;
    D_801B8DB8_s.alloc = (s32 *)(((u32)heap + 3) & ~3);
    a = (Area *)D_801B8DB8_s.area;
    for (i = 0x200; i != 0; a++, i--) {
        if (a->unk6 != -1) {
            if (a->kind != 0xFF) {
                (*(void (**)())((u8 *)D_80098E20.unk4 + 0x60 + a->kind * 4))(a);
            }
            if ((a->flags >> 9) & 1) {
                a->unk0 = a->unk18;
                a->unk2 = a->unk1A;
                a->unk4 = a->unk1C;
                a->unk8 = a->unk20;
                a->unkA = a->unk22;
                a->unkC = a->unk24;
            }
        }
    }
}

/* A record of size bytes from the area table's allocator, 8 more for a cleared header and the zero vector
   after it. */
s32 *func_800772DC(s32 size) {
    s32 unused[36];
    s32 *p = D_801B8DB8_s.alloc;

    D_801B8DB8_s.alloc = (s32 *)((u8 *)p + ((size + 0x13) & ~3));
    p[0] = 0;
    p[1] = 0;
    *(SVECTOR *)&p[2] = D_8003EA48;
    return p;
}

/* AC1 fdat202 func_80072180 */
void func_80077340(Obj80072180 *arg0) {
    Obj80072180 *parent = arg0->unk2C;

    arg0->unk10.unk0 += parent->unk8.unk0;
    arg0->unk10.unk2 += parent->unk8.unk2;
    arg0->unk10.unk4 += parent->unk8.unk4;
    arg0->unk0.unk0 += parent->unk8.unk0;
    arg0->unk0.unk2 += parent->unk8.unk2;
    arg0->unk0.unk4 += parent->unk8.unk4;
    arg0->unk8.unk0 += parent->unk8.unk0;
    arg0->unk8.unk2 += parent->unk8.unk2;
    arg0->unk8.unk4 += parent->unk8.unk4;
    arg0->unk18.unk0 += parent->unk8.unk0;
    arg0->unk18.unk2 += parent->unk8.unk2;
    arg0->unk18.unk4 += parent->unk8.unk4;
    arg0->unk20.unk0 += parent->unk8.unk0;
    arg0->unk20.unk2 += parent->unk8.unk2;
    arg0->unk20.unk4 += parent->unk8.unk4;
}

/* AC1 fdat202 func_800722B4 (the z test's return 0 is a goto to the end) */
s32 func_80077474(Area *area, SVECTOR *box, SVECTOR *dir, s32 mode) {
    BoxObj *q = (BoxObj *)0x1F800000;

    if (func_8007426C(box[0].vx, box[1].vx, area->unk18, area->unk20) == 0) {
        return 0;
    }
    if (func_8007426C(box[0].vy, box[1].vy, area->unk1A, area->unk22) == 0) {
        return 0;
    }
    if (func_8007426C(box[0].vz, box[1].vz, area->unk1C, area->unk24) == 0) {
        goto ret0;
    }
    q->out = (BoxHit *)D_801C8DC4;
    q->mode = mode;
    q->meshes = (CollMesh *)D_801A8DB8;
    q->area = area;
    if (dir == NULL) {
        q->dir = NULL;
    } else {
        q->dir = (SVECTOR *)q->unk58;
    }
    func_80074AA4(q, box, dir);
    q->mesh = &q->meshes[q->area->tmd];
    q->polys = q->mesh->polys;
    q->groups = func_80074A0C((s32 *)(q->polys + 4), q->lo.vx - q->alo.vx, q->hi.vx - q->alo.vx,
                              q->ahi.vx - q->alo.vx);
    q->groups &= func_80074A0C((s32 *)(q->polys + 0x24), q->lo.vy - q->alo.vy, q->hi.vy - q->alo.vy,
                               q->ahi.vy - q->alo.vy);
    q->groups &= func_80074A0C((s32 *)(q->polys + 0x44), q->lo.vz - q->alo.vz, q->hi.vz - q->alo.vz,
                               q->ahi.vz - q->alo.vz);
    if (q->groups != 0) {
        q->cur = (CollPoly *)(q->polys + 0x64);
        q->end = q->cur + *(u16 *)q->polys;
        q->nper = (*(u16 *)q->polys >> 5) + 1;
        func_80074300(q);
    }
    q->out->poly = NULL;
    return q->out != (BoxHit *)D_801C8DC4;
ret0:
    return 0;
}

/* AC1 fdat202 func_80072548 */
void func_800776EC(Area *a) {
    SVECTOR pos0;
    SVECTOR pos1;
    SBox box0;
    SBox box1;
    SBox box;
    SVECTOR d;
    SVECTOR v;
    AreaOps *m;
    s32 idx;
    BActor *t;
    s32 i;

    idx = a - (Area *)D_801B8DB8;
    m = a->ops;
    func_8007306C((void *)a, idx);
    pos0 = *(SVECTOR *)&a->unk10;
    pos1 = pos0;
    pos1.vx += m->vel.vx;
    pos1.vy += m->vel.vy;
    pos1.vz += m->vel.vz;
    box0 = *(SBox *)&a->unk18;
    box1 = box0;
    box1.lo.vx += m->vel.vx;
    box1.hi.vx += m->vel.vx;
    box1.lo.vy += m->vel.vy;
    box1.hi.vy += m->vel.vy;
    box1.lo.vz += m->vel.vz;
    box1.hi.vz += m->vel.vz;
    t = D_801CF9A8;
    i = 2;
    do {
        if (t->rec != NULL && t->width != 0 && !(((SpawnRec *)t->rec)->flags & 4)) {
            box.lo.vx = t->unk8.unk0 - t->width;
            box.hi.vx = t->unk8.unk0 + t->width;
            box.lo.vz = t->unk8.unk4 - t->width;
            box.hi.vz = t->unk8.unk4 + t->width;
            box.lo.vy = t->unk8.unk2 - t->height;
            box.hi.vy = t->unk8.unk2 + 0x18;
            *(SVECTOR *)&a->unk10 = pos0;
            *(SBox *)&a->unk18 = box0;
            if (func_80077474(a, &box.lo, NULL, 0) != 0) {
            hit:
                v = m->vel;
                func_800794E0(t, &t->unk8, (Sub8004DE88 *)&d, (Sub8004DE88 *)&v);
                t->unk8.unk0 = d.vx;
                t->unk8.unk2 = d.vy;
                t->unk8.unk4 = d.vz;
            } else {
                *(SVECTOR *)&a->unk10 = pos1;
                *(SBox *)&a->unk18 = box1;
                if (func_80077474(a, &box.lo, NULL, 0) != 0) {
                    goto hit;
                }
            }
        }
        t++;
    } while (--i != 0);
    *(SVECTOR *)&a->unk10 = pos1;
    *(SBox *)&a->unk18 = box1;
    a->unk0 += m->vel.vx;
    a->unk2 += m->vel.vy;
    a->unk4 += m->vel.vz;
    a->unk8 += m->vel.vx;
    a->unkA += m->vel.vy;
    a->unkC += m->vel.vz;
    func_80072FAC((void *)a, idx);
}

/* AC1 fdat204 func_80071BC0: a lift's step: each actor standing on or under it is moved along (a move that
   comes out much shorter, or against the lift's vertical direction, stops the lift: 0 with the area put
   back); then the area moves and the moved actors get their new areas (func_80073A50, func_8007D200). */
s32 func_80077B9C(Area *a) {
    SVECTOR pos0;
    SVECTOR pos1;
    SBox box0;
    SBox box1;
    struct {
        BActor *t;
        Vec3s pos;
    } rec[2], *r;
    SBox box;
    SVECTOR d;
    SVECTOR v;
    AreaOps *m;
    BActor *t;
    BActor *q;
    s32 i;
    s32 k;
    s32 ax;
    u16 up;
    s32 ay;
    s32 idx;
    s32 ret;
    s16 o;

    idx = a - (Area *)D_801B8DB8;
    m = a->ops;
    func_8007306C((void *)a, idx);
    pos0 = *(SVECTOR *)&a->unk10;
    pos1 = pos0;
    pos1.vx += m->vel.vx;
    pos1.vy += m->vel.vy;
    pos1.vz += m->vel.vz;
    box0 = *(SBox *)&a->unk18;
    box1 = box0;
    box1.lo.vx += m->vel.vx;
    box1.hi.vx += m->vel.vx;
    box1.lo.vy += m->vel.vy;
    box1.hi.vy += m->vel.vy;
    box1.lo.vz += m->vel.vz;
    box1.hi.vz += m->vel.vz;
    ret = 1;
    o = 0;
    ax = abs(m->vel.vx);
    ay = abs(m->vel.vy);
    if (m->vel.vy >= -0xF) {
        up = m->vel.vy + 0x10;
    } else {
        up = 0x10;
        o = (m->vel.vy >> 1) - 8;
    }
    r = rec;
    t = D_801CF9A8;
    i = 2;
    do {
        if (t->rec != NULL && t->width != 0 && !(((SpawnRec *)t->rec)->flags & 4)) {
            box.lo.vx = t->unk8.unk0 - t->width;
            box.hi.vx = t->unk8.unk0 + t->width;
            box.lo.vz = t->unk8.unk4 - t->width;
            box.hi.vz = t->unk8.unk4 + t->width;
            box.lo.vy = t->unk8.unk2 - t->height - 0x32;
            box.hi.vy = t->unk8.unk2 + o;
            *(SVECTOR *)&a->unk10 = pos1;
            *(SBox *)&a->unk18 = box1;
            if (func_80077474(a, &box.lo, NULL, 0) != 0) {
                v = m->vel;
                t->height += 0x32;
                k = func_800794E0(t, &t->unk8, (Sub8004DE88 *)&r->pos, (Sub8004DE88 *)&v);
                t->height -= 0x32;
                if (k != 0) {
                    if (abs(v.vx) * 2 < ax || abs(v.vy) * 2 < ay || abs(v.vz) * 2 < ax) {
                    revert:
                        ret = 0;
                        *(SVECTOR *)&a->unk10 = pos0;
                        *(SBox *)&a->unk18 = box0;
                        goto end;
                    }
                    if (m->vel.vy > 0 && v.vy < 0) {
                        goto revert;
                    }
                    if (m->vel.vy < 0 && v.vy > 0) {
                        goto revert;
                    }
                }
                r->t = t;
                r++;
            } else {
                *(SVECTOR *)&a->unk10 = pos0;
                *(SBox *)&a->unk18 = box0;
                box.hi.vy += up;
                if (func_80077474(a, &box.lo, NULL, 0) != 0) {
                    v = m->vel;
                    func_800794E0(t, &t->unk8, (Sub8004DE88 *)&r->pos, (Sub8004DE88 *)&v);
                    r->t = t;
                    r++;
                }
            }
        }
        t++;
    } while (--i != 0);
    r->t = NULL;
    *(SVECTOR *)&a->unk10 = pos1;
    *(SBox *)&a->unk18 = box1;
    a->unk0 += m->vel.vx;
    a->unk2 += m->vel.vy;
    a->unk4 += m->vel.vz;
    a->unk8 += m->vel.vx;
    a->unkA += m->vel.vy;
    a->unkC += m->vel.vz;
    func_80072FAC((void *)a, idx);
    r = rec;
    while (r->t != NULL) {
        q = r->t;
        q->unk8.unk0 = r->pos.x;
        q->unk8.unk2 = r->pos.y;
        q->unk8.unk4 = r->pos.z;
        q->unk10.unk6 = func_80073A50(q->unk10.unk6, (Obj800895B0 *)&q->unk8);
        func_8007D200(q);
        r++;
    }
    return ret;
end:
    func_80072FAC((void *)a, idx);
    return ret;
}

void func_8007828C(void) {
    Elem800730DC *p = D_801B8DB8_s.area;
    s32 n = D_801B8DB8_s.count;

    do {
        p->unk2C = NULL;
        p++;
    } while (--n);
}

/* Runs each area's handler (its ops' first word). */
void func_800782B8(void) {
    Area *a = (Area *)D_801B8DB8_s.area;
    s32 n = D_801B8DB8_s.count;

    do {
        if (a->ops != NULL && ((AreaOps *)a->ops)->unk0 != NULL) {
            ((void (*)(Area *))((AreaOps *)a->ops)->unk0)(a);
        }
        a++;
    } while (--n);
}

/* Lists the map objects in use and not flagged 0x4000 (D_801CD9E0_s.list, count). */
void func_80078324(void) {
    Elem800736AC *p = D_801CD9E0_s.objs;
    Elem800736AC **q = D_801CD9E0_s.list;
    s32 i = 0x80;

    D_801CD9E0_s.count = 0;
    do {
        if (p->unk6 != -1 && !(p->unk1C & 0x4000)) {
            D_801CD9E0_s.count++;
            *q++ = p;
        }
        p++;
    } while (--i != 0);
}

/* AC1 fdat202 func_800731E8: loads the map's 0x80 objects from arg0 (position, rotation, 8 halfwords each),
   their kind's three halfwords and init handler (the program's MapOps), then lists the drawn ones. */
void func_8007839C(u16 *arg0) {
    MapObj *o;
    u16 *src;
    s32 i;
    s32 j;
    u16 *d;
    Elem8007334C *k;
    void (*fn)();

    o = (MapObj *)D_801CD9E0_s.objs;
    i = 0x80;
    src = arg0;
    do {
        o->pos = *(SVECTOR *)src;
        src += 4;
        o->rot = *(SVECTOR *)src;
        src += 4;
        d = o->unk22;
        j = 8;
        do {
            *d++ = *src++;
        } while (--j != 0);
        o->unk18 = 0;
        o->unk19 = 0;
        o->unk1A = 0;
        o->unk10 = 0;
        o->unk14 = 0;
        if (o->pos.pad != -1) {
            k = &D_801CD9E0_s.recs[o->pos.pad];
            o->unk1C = k->unk0;
            o->unk1E = k->unk2;
            o->unk20 = k->unk4;
            fn = o->pos.pad[((MapOps *)D_80098E20.unk4)->init];
            if (fn != NULL) {
                fn(o);
            }
        } else {
            o->unk1C = 0xC000;
        }
        o++;
    } while (--i != 0);
    func_80078324();
}

/* AC1 fdat202 func_8007334C */
void func_8007850C(s32 *arg0) {
    Elem8007334C *e = D_801CD9E0;
    s32 n = *arg0++;
    u16 *p = (u16 *)arg0;

    while (--n != -1) {
        u16 *q;
        s32 i;

        e->unk0 = *p++;
        i = 8;
        q = e->unk8;
        e->unk2 = *p++;
        e->unk4 = *p++;
        e->unk6 = *p++;
        do {
            *q++ = *p++;
        } while (--i != 0);
        e++;
    }
}

/* The first active map object (D_801CF6E0.obj[], skipping arg0) whose box meets the arg2-wide, arg3-tall
   one at arg1 (func_80012BAC); with an output arg4, the last such, a solid one (unk1C bit 13)
   putting arg1 and arg4 back as they were. */
s32 func_80078598(Elem80074728 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    MapObj **list;
    MapObj *p;
    MapObj *best;
    SVECTOR pos;
    SVECTOR out;
    s32 i;

    best = NULL;
    list = (MapObj **)D_801CF6E0.obj;
    i = D_801CF6E0.count;
    pos = *(SVECTOR *)arg1;
    out = *(SVECTOR *)arg4;
    while (--i != -1) {
        p = *list++;
        if ((s32)p == (s32)arg0) {
            continue;
        }
        if (func_80012BAC(arg1, arg2, arg3, arg4, (Sub8004DE88 *)p, p->unk1E, p->unk20) == 0) {
            continue;
        }
        if (arg4 == 0) {
            return (s32)p;
        }
        if (p->unk1C & 0x2000) {
            *(SVECTOR *)arg1 = pos;
            *(SVECTOR *)arg4 = out;
        } else {
            pos = *(SVECTOR *)arg1;
            out = *(SVECTOR *)arg4;
        }
        best = p;
    }
    return (s32)best;
}

/* The map object in use (other than arg0) that the segment arg1-arg2 hits, or 0 (func_80013270 against
   its half sizes at 0x1E/0x20). */
s32 func_8007875C(s32 arg0, s32 arg1, s32 arg2, Sub8004DE88 *arg3) {
    Elem800736AC **q = D_801CD9E0_s.list;
    s32 i = (s16)D_801CD9E0_s.count;

    while (--i != -1) {
        Elem800736AC *o = *q++;

        if ((s32)o != arg0) {
            if (func_80013270(arg1, arg2, arg3, (Sub8004DE88 *)o, ((u16 *)o)[0xF], ((u16 *)o)[0x10]) != 0) {
                return (s32)o;
            }
        }
    }
    return 0;
}

s32 *func_80078830(s32 size) {
    s32 unused[10];
    s32 *p = D_801B8DB8_s.alloc;

    D_801B8DB8_s.alloc = (s32 *)((u8 *)p + ((size + 0xB) & ~3));
    p[0] = 0;
    p[1] = 0;
    return p;
}

/* AC1 fdat202 func_800736AC */
void func_8007886C(void) {
    Elem800736AC *p;
    s32 i;

    i = 0x80;
    p = D_801CDCE0;
    do {
        if (p->unk14 != NULL && p->unk14->unk0 != NULL) {
            p->unk14->unk0(p);
        }
        i--;
        p++;
    } while (i != 0);
}

/* AC1 fdat202 func_80073904 */
u16 func_800788D0(void) {
    return func_80016710();
}

/* AC1 fdat202 func_80073924 */
s32 func_800788F0(s32 arg0) {
    return (func_80016710() & 0xFFFF) - (arg0 & 0xFFFF);
}

/* AC1 fdat203 func_80072AEC: clears the handlers of the actors after the two players (a count of 0:
   the loop ends when the counter wraps). */
void func_80078920(void) {
    BActor *a = &D_801CF9A8[2];
    s32 i = 0;

    do {
        a->unk54 = 0;
        a->unk58 = NULL;
        a->unk5C = NULL;
        a->unk60 = NULL;
        a->unk64 = NULL;
        a++;
    } while (--i != 0);
}

void func_80078958(s32 arg0) {
    D_801D1CAC = arg0;
}

void func_80078964(s32 arg0) {
    D_801D1CB0 = arg0;
}

/* Loads an actor kind's first motion clip (its size, then the data) into the actor block's heap; the
   kind's size is the clip's (width, height) / 4. */
void func_80078970(ActorDef *def, s32 *src, s16 arg2) {
    s32 n = *src;

    func_8002C0D4(D_801CF8F8.unk23A0, src + 1, n);
    def->clip = D_801CF8F8.unk23A0;
    def->width = ((u16 *)def->clip)[2] >> 2;
    def->height = ((u16 *)def->clip)[3] >> 2;
    def->unk4 = arg2;
    D_801CF8F8.unk23A0 = (s32 *)D_801CF8F8.unk23A0 + ((n + 3) >> 2);
}

/* AC1 fdat203 func_80072BDC: func_80079774 for this unit's two records, from the data's second 20 halfwords on. */
void func_80078A0C(u16 *src) {
    Elem80073B74 *r = D_801CF950;
    s32 i = 2;

    src += 20;
    do {
        u16 *d;
        s32 j;

        r->unk0 = 0;
        d = r->unk4;
        j = 20;
        do {
            *d++ = *src++;
        } while (--j != 0);
        r->unk2 = r->unk4[11];
        r++;
    } while (--i != 0);
}

/* Clears the two actors and the counters after them. */
void func_80078A64(void) {
    func_8001589C(D_801CF8F8_s.actors, 0, 0xBC);
    D_801CF8F8_s.unk23A0 = &D_801CF8F8_s.actors[2];
    D_801CF8F8_s.unk23AC = 0;
    func_80078958(0);
    D_801CF8F8_s.unk23B0 = 0;
    func_80078964(0);
}

/* AC1 fdat203 func_80072C98 */
s32 func_80078AC4(SVECTOR *pos, s16 rotY, s16 rotX, u16 mask, s32 side, s32 range, s16 lox, s16 hix, s16 loy, s16 hiy,
                  Marker *out) {
    SVECTOR ang;
    BActor *a;
    s32 i;
    s32 count;
    s32 r2;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 d2;

    a = D_801CF9A8;
    i = 2;
    count = 0;
    mask |= 0x10;
    side &= 7;
    r2 = range * range;
    do {
        if (a->rec != NULL && (a->unk36 & 7) != side && !(a->unk38 & mask)) {
            out->pos.vx = a->unk8.unk0;
            out->pos.vz = a->unk8.unk4;
            out->pos.vy = a->unk8.unk2 - (((MotionCh *)&a->unk6C)->unk8 >> 1);
            dx = out->pos.vx - pos->vx;
            dy = out->pos.vy - pos->vy;
            dz = out->pos.vz - pos->vz;
            if (dx <= range && dx >= -range && dy <= range && dy >= -range && dz <= range && dz >= -range) {
                d2 = dx * dx + dz * dz;
                if (d2 <= r2) {
                    out->target = a;
                    out->val = func_80028E74(d2 + dy * dy);
                    out->pos.pad = 1;
                    func_80014E9C(dx, dy, dz, &ang);
                    ang.vx = (ang.vx - rotX) & 0xFFF;
                    if (ang.vx >= 0x800) {
                        ang.vx -= 0x1000;
                    }
                    if (ang.vx >= lox && ang.vx <= hix) {
                        ang.vy = (ang.vy - rotY) & 0xFFF;
                        if (ang.vy >= 0x800) {
                            ang.vy -= 0x1000;
                        }
                        if (ang.vy >= loy && ang.vy <= hiy) {
                            out->pos.pad |= 2;
                        }
                    }
                    out->rel = ang;
                    out++;
                    count++;
                }
            }
        }
        a++;
    } while (--i != 0);
    return count;
}

/* AC1 fdat202 func_80074280: where thing is: an actor's position (its unk8), a map object itself, else NULL. */
void *func_80078DD4(void *thing) {
    if ((BActor *)thing >= D_801CF9A8 && (BActor *)thing <= &D_801CF9A8[1]) {
        return (u8 *)thing + 8;
    }
    if ((Elem800736AC *)thing >= D_801CDCE0 && (Elem800736AC *)thing <= &D_801CDCE0[0x7F]) {
        return thing;
    }
    return NULL;
}

/* Where thing is, into out: an actor's position (raised by half its motion height; 0 for a free slot),
   a map object's own; 0 if it is neither. */
s32 func_80078E30(void *thing, SVECTOR *out) {
    if ((BActor *)thing >= D_801CF9A8 && (BActor *)thing <= &D_801CF9A8[1]) {
        BActor *a = thing;

        if (a->rec != NULL) {
            *out = *(SVECTOR *)&a->unk8;
            out->vy -= ((MotionCh *)&a->unk6C)->unk8 >> 1;
            return 1;
        }
    } else if ((Elem800736AC *)thing >= D_801CDCE0 && (Elem800736AC *)thing <= &D_801CDCE0[0x7F]) {
        *out = *(SVECTOR *)thing;
        return 1;
    }
    return 0;
}

/* AC1 fdat202 func_800743A0 */
s32 func_80078EE4(void *arg0, void *arg1, void *c) {
    Contact *a = arg0;
    Contact *b = arg1;
    s32 va;
    s32 vb;

    if (b->obj == NULL) {
        if (a->obj == NULL) {
            return 0;
        }
        return -1;
    }
    if (a->obj == NULL) {
        return 1;
    }
    vb = (abs(b->dx) * 2 + abs(b->dy) * 4 + (b->dist >> 6)) << 4;
    if (b->flags & 2) {
        vb >>= 2;
    }
    if (b->obj == c) {
        vb >>= 1;
    }
    va = (abs(a->dx) * 2 + abs(a->dy) * 4 + (a->dist >> 6)) << 4;
    if (a->flags & 2) {
        va >>= 2;
    }
    if (a->obj == c) {
        va >>= 1;
    }
    return va - vb;
}

/* AC1 fdat202 func_8007449C */
s32 func_80078FE4(Contact *a, Contact *b, Contact *c) {
    s32 va;
    s32 vb;

    if (b->obj == NULL) {
        if (a->obj == NULL) {
            return 0;
        }
        return -1;
    }
    if (a->obj == NULL) {
        return 1;
    }
    vb = (abs(b->dx) * 2 + abs(b->dy) * 4 + (b->dist >> 8)) << 4;
    if (b->flags & 2) {
        vb >>= 2;
    }
    if (b->obj == c->obj) {
        if (c->dist != 0) {
            return 1;
        }
        vb -= vb >> 2;
    }
    va = (abs(a->dx) * 2 + abs(a->dy) * 4 + (a->dist >> 6)) << 4;
    if (a->flags & 2) {
        va >>= 2;
    }
    if (a->obj == c->obj) {
        if (c->dist != 0) {
            return -1;
        }
        va -= va >> 2;
    }
    return va - vb;
}

/* AC1 fdat203 func_800732FC */
void func_8007911C(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, ...) {
    func_8005B748(arg0->model, arg0->unk8.unk6 + 0x80, &arg0->unk8, &arg0->unk10, arg1, arg2, arg3, arg4, (s32 *)(&arg4 + 1));
}

/* AC1 fdat202 func_80074620, for this unit's two actors */
void *func_8007916C(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    BActor *p;
    BActor *q;
    BActor *found;
    s32 i;

    p = D_801CF9A8;
    found = NULL;
    i = 2;
    q = p;
    do {
        if (arg0 != p && p->rec != 0 && !(q->unk32 & 4)
            && func_80012BAC(arg1, arg2, arg3, arg4, &p->unk8, ((MotionCh *)&q->unk6C)->unk6, ((MotionCh *)&q->unk6C)->unk8) != 0) {
            found = q;
            if (arg4 == 0) {
                return p;
            }
        }
        q++;
        p++;
    } while (--i != 0);
    return found;
}

/* AC1 fdat202 func_80074728, for this unit's two actors */
s32 func_80079270(s32 arg0, s32 arg1, s32 arg2, Sub8004DE88 *arg3) {
    BActor *p;
    s32 i;

    p = D_801CF9A8;
    for (i = 2; i != 0; i--) {
        if (p->rec != 0 && (s32)p != arg0 && !(p->unk32 & 4)
            && func_80013270(arg1, arg2, arg3, &p->unk8, ((MotionCh *)&p->unk6C)->unk6, ((MotionCh *)&p->unk6C)->unk8) != 0) {
            return (s32)p;
        }
        p++;
    }
    return 0;
}

/* AC1 fdat202 func_80074800 */
Target *func_80079344(BActor *a, SVECTOR *pos, SVECTOR *dir, s32 arg3) {
    SVECTOR box[2];
    SVECTOR v;
    SVECTOR hit;
    Target *t;

    box[0].vx = pos->vx - (a->width >> D_801D1CA8);
    box[1].vx = pos->vx + (a->width >> D_801D1CA8);
    box[0].vz = pos->vz - (a->width >> D_801D1CA8);
    box[1].vz = pos->vz + (a->width >> D_801D1CA8);
    box[0].vy = pos->vy - a->height;
    box[1].vy = pos->vy;
    if (dir != NULL) {
        v.vx = dir->vx << 2;
        v.vy = dir->vy << 2;
        v.vz = dir->vz << 2;
        t = func_80076184((s32)box, (s32)&v, &hit, arg3, a->side);
        if (t != NULL) {
            dir->vx = hit.vx >= 0 ? (u32)(hit.vx + 3) >> 2 : -((-hit.vx + 3) >> 2);
            dir->vy = hit.vy >= 0 ? (u32)(hit.vy + 3) >> 2 : -((-hit.vy + 3) >> 2);
            dir->vz = hit.vz >= 0 ? (u32)(hit.vz + 3) >> 2 : -((-hit.vz + 3) >> 2);
        }
    } else {
        t = func_80076184((s32)box, 0, NULL, arg3, a->side);
    }
    return t;
}

s32 func_800794E0(BActor *arg0, Sub8004DE88 *arg1, Sub8004DE88 *arg2, Sub8004DE88 *arg3) {
    Sub8004DE88 d;
    Sub8004DE88 probe;
    s32 res = 0;
    s32 n = 6;
    Target *t;
    MapObj *m;
    s32 r;
    Sub8004DE88 *pp = &probe;
    BActBlk *blk = &D_801CF8F8;

    do {
        d = *arg3;
        arg2->unk0 = arg1->unk0 + d.unk0;
        arg2->unk2 = arg1->unk2 + d.unk2;
        arg2->unk4 = arg1->unk4 + d.unk4;
        t = func_80079344(arg0, (SVECTOR *)arg2, (SVECTOR *)arg3, 0);
        if (t == NULL) {
            probe.unk0 = arg1->unk0 + arg3->unk0;
            probe.unk2 = arg1->unk2 + arg3->unk2;
            probe.unk4 = arg1->unk4 + arg3->unk4;
            m = (MapObj *)func_80078598(NULL, (s32)pp, ((MotionCh *)&arg0->unk6C)->unk6,
                                        ((MotionCh *)&arg0->unk6C)->unk8, (s32)arg3);
            if (m != NULL) {
                if (m->unk1C & 0x2000) {
                    if (m->unk14 != NULL && ((AreaOps *)m->unk14)->offer != NULL) {
                        ((AreaOps *)m->unk14)->offer(m, &D_80092468, arg3, pp, D_80092468.val);
                    }
                } else {
                    res = (s32)m;
                }
            }
            r = (s32)func_8007916C(arg0, (s32)&probe, ((MotionCh *)&arg0->unk6C)->unk6,
                                   ((MotionCh *)&arg0->unk6C)->unk8, (s32)arg3);
            if (r != 0) {
                res = r;
            }
            if (m == NULL && r == 0) {
                return res;
            }
            if (blk->unk23B4 == 1) {
                *(SVECTOR *)arg3 = D_8003EA48;
                return res;
            }
            if (d.unk0 == arg3->unk0 && d.unk2 == arg3->unk2 && d.unk4 == arg3->unk4) {
                break;
            }
        } else {
            res = (s32)t;
            if (blk->unk23B8 != 0 && (u32)((((TargetObjK *)t->obj)->kind & 7) - 2) < 2) {
                blk->unk23BC = t;
                if (arg0->unk5C != NULL) {
                    ((void (*)(BActor *, s32))arg0->unk5C)(arg0, 7);
                }
            }
        }
    } while (--n != 0);
    arg3->unk4 = 0;
    arg3->unk2 = 0;
    arg3->unk0 = 0;
    arg2->unk0 = arg1->unk0;
    arg2->unk2 = arg1->unk2;
    arg2->unk4 = arg1->unk4;
    return res;
}

/* AC1 fdat204 func_80073808: func_80078C4C keeping the step's height when it gives up (out = pos with
   step's vy); an area that takes hits gets D_80092470. */
s32 func_800797D0(BActor *a, SVECTOR *pos, SVECTOR *out, SVECTOR *step) {
    SVECTOR d;
    SVECTOR probe;
    s32 res = 0;
    s32 n = 6;
    Target *t;
    MapObj *m;
    s32 r;
    SVECTOR *pp = &probe;
    BActBlk *blk = &D_801CF8F8;

    do {
        d = *step;
        out->vx = pos->vx + d.vx;
        out->vy = pos->vy + d.vy;
        out->vz = pos->vz + d.vz;
        t = func_80079344(a, out, step, 0);
        if (t == NULL) {
            probe.vx = pos->vx + step->vx;
            probe.vy = pos->vy + step->vy;
            probe.vz = pos->vz + step->vz;
            m = (MapObj *)func_80078598(NULL, (s32)pp, ((MotionCh *)&a->unk6C)->unk6,
                                        ((MotionCh *)&a->unk6C)->unk8, (s32)step);
            if (m != NULL) {
                if (m->unk1C & 0x2000) {
                    if (m->unk14 != NULL && ((AreaOps *)m->unk14)->offer != NULL) {
                        ((AreaOps *)m->unk14)->offer(m, &D_80092470, step, pp, D_80092470.val);
                    }
                } else {
                    res = (s32)m;
                }
            }
            r = (s32)func_8007916C(a, (s32)&probe, ((MotionCh *)&a->unk6C)->unk6,
                                   ((MotionCh *)&a->unk6C)->unk8, (s32)step);
            if (r != 0) {
                res = r;
            }
            if (m == NULL && r == 0) {
                return res;
            }
            if (blk->unk23B4 == 1) {
                *step = D_8003EA48;
                return res;
            }
            if (d.vx == step->vx && d.vy == step->vy && d.vz == step->vz) {
                break;
            }
        } else {
            res = (s32)t;
            if (blk->unk23B8 != 0 && (u32)((((TargetObjK *)t->obj)->kind & 7) - 2) < 2) {
                blk->unk23BC = t;
                if (a->unk5C != NULL) {
                    ((void (*)(BActor *, s32))a->unk5C)(a, 7);
                }
            }
        }
    } while (--n != 0);
    step->vz = 0;
    step->vx = 0;
    out->vx = pos->vx;
    out->vy = pos->vy + step->vy;
    out->vz = pos->vz;
    return res;
}

/* AC1 fdat202 func_80074FA4: the first hit along the actor's way; 0 when none. */
s32 func_80079AC4(BActor *arg0, s32 arg1) {
    s32 r;

    r = (s32)func_80079344(arg0, (SVECTOR *)arg1, NULL, -1);
    if (r != 0) {
        return r;
    }
    r = (s32)func_8007916C(arg0, arg1, ((MotionCh *)&arg0->unk6C)->unk6, ((MotionCh *)&arg0->unk6C)->unk8, 0);
    if (r != 0) {
        return r;
    }
    r = func_80078598(NULL, arg1, ((MotionCh *)&arg0->unk6C)->unk6, ((MotionCh *)&arg0->unk6C)->unk8, 0);
    if (r != 0) {
        return r;
    }
    return 0;
}

/* AC1 fdat202 func_80075030: the lowest target in a box around the actor: its unk6 wide (halved while
   D_801D1CA8 is set), from its height above its feet to range below; a target above the actor's feet is
   clamped to them. */
Target *func_80079B50(BActor *a, s32 range) {
    SVECTOR box[2];
    Target *r;

    box[0].vx = a->unk8.unk0 - (((MotionCh *)&a->unk6C)->unk6 >> D_801D1CA8);
    box[1].vx = a->unk8.unk0 + (((MotionCh *)&a->unk6C)->unk6 >> D_801D1CA8);
    box[0].vz = a->unk8.unk4 - (((MotionCh *)&a->unk6C)->unk6 >> D_801D1CA8);
    box[1].vz = a->unk8.unk4 + (((MotionCh *)&a->unk6C)->unk6 >> D_801D1CA8);
    box[0].vy = a->unk8.unk2 - a->height;
    box[1].vy = a->unk8.unk2 + range;
    r = (Target *)func_80076F6C((s32)box, a->side);
    if (r != NULL) {
        if (r->d.vy < a->unk8.unk2) {
            r->d.vy = a->unk8.unk2;
        }
    }
    return r;
}

/* AC1 fdat202 func_80075108: lifts arg1 by half its level length and moves the actor along it (func_800794E0);
   coming down short, it retries along the level part and reports the result to unk5C with code 5. */
void func_80079C24(BActor *arg0, Sub8004DE88 *arg1) {
    Sub8004DE88 want;
    Sub8004DE88 hit;
    s32 r;

    arg1->unk2 += func_80028E74(arg1->unk0 * arg1->unk0 + arg1->unk4 * arg1->unk4) >> 1;
    want = *arg1;
    func_800794E0(arg0, &arg0->unk8, &hit, arg1);
    if (arg1->unk2 <= 0) {
        if (abs(arg1->unk0) < abs(want.unk0) >> 1 || abs(arg1->unk4) < abs(want.unk4) >> 1) {
            *arg1 = want;
            arg1->unk2 = 0;
            r = func_800794E0(arg0, &arg0->unk8, &hit, arg1);
            if (arg0->unk5C != NULL) {
                arg0->unk5C(arg0, 5, r);
            }
        }
    }
}

/* AC1 fdat203 func_80073FAC */
s32 func_80079D94(u8 *p) {
    s32 v = *(u16 *)(p + 2);

    switch (p[0] & 0x30) {
    case 0x10:
        v = (v * D_8003EAA0->unk272) >> 6;
        break;
    case 0x20:
        v = (v * D_8003EAA0->unk273) >> 6;
        break;
    }
    return (v * 2) / 3;
}

/* AC1 fdat202 func_800752F4 */
s32 func_80079E14(u16 arg0, Obj80075280 *arg1) {
    s32 r = arg1->val;

    if ((arg1->flags & 0x30) == 0x20) {
        s32 k;

        if (r == 0) {
            return 0;
        }
        k = (arg0 & 0xF00) >> 8;
        if (k >= 8) {
            k -= 16;
        }
        r = ((r * (8 - k)) >> 3) + 1;
    }
    return r;
}

/* AC1 fdat204 func_80073EC8 (fdat209's func_800795DC on the players' blocks through D_8003EAA4/A8): takes
   a hit off an actor's armour points: a player's actor works out the damage with its player block current,
   anything else from its record's armour bits; a hit flagged 0x40 knocks it back (halved unless the
   player's unk284 bit 0 is set), one flagged 0x80 stuns it; then its unk64 callback gets the result. */
void func_80079E70(BActor *a, Obj80075280 *hit, s32 b, s32 c) {
    Sub80045198 *p;
    Sub80045198 *save;
    s32 r;
    s32 n;

    p = D_8003EAA4;
    if (a == p->unk398 || (p = D_8003EAA8, a == p->unk398)) {
        save = D_8003EAA0;
        D_8003EAA0 = p;
        r = func_80079D94((u8 *)hit);
        D_8003EAA0 = save;
    } else {
        r = func_80079E14(((SpawnRec *)a->rec)->flags, hit);
    }
    r <<= 2;
    if (hit->flags & 0x40) {
        s32 v = hit->val;

        if (a == D_8003EAA4->unk398 && !(D_8003EAA4->unk284 & 1)) {
            v >>= 1;
        }
        if (a == D_8003EAA8->unk398 && !(D_8003EAA8->unk284 & 1)) {
            v >>= 1;
        }
        a->unk3A = v;
    }
    if (hit->flags & 0x80) {
        a->unk3E = r >> 4;
        a->unk3C = 100;
    }
    n = a->hp - r;
    if (n < 0) {
        a->hp = 0;
    } else {
        a->hp = n;
    }
    if (a->unk64 != NULL) {
        a->unk64(a, hit, b, c, r);
    }
}

/* Wears down the actor's unk49 (0xFF: start from arg3) by a hit's damage: scaled by 256 - arg3 when
   arg4 is -1, else divided by its unk16A * arg4 / 256; a hit flagged 8 counts an eighth. Kept 0..0xFE. */
void func_8007A014(BActor *a, u8 *hit, s32 dmg, s32 arg3, s32 arg4) {
    s32 v = a->unk49;

    if (v == 0xFF) {
        v = arg3;
    }
    if (hit[0] & 8) {
        dmg >>= 3;
    }
    if (dmg != 0) {
        if (arg4 == -1) {
            if (arg3 < 0x100) {
                v -= (((dmg * (0x100 - arg3)) >> 8) + 7) >> 3;
            }
        } else {
            s32 k = (a->unk16A * arg4) >> 8;

            v -= (dmg << 4) / k;
        }
    }
    if (v <= 0) {
        a->unk49 = 0;
    } else if (v >= 0xFE) {
        a->unk49 = 0xFE;
    } else {
        a->unk49 = v;
    }
}

/* AC1 fdat202 func_800754D0: the actor's burst as it is destroyed: at 0 the sparks, debris, growth and
   sound (and the settling dust when it stands on the ground), 1 back; before that, every other frame a
   small spark at a random point of it. */
s32 func_8007A0C8(BActor *a, BurstSpec *s) {
    SVECTOR v;
    SVECTOR w;

    if (a->unk49 == 0) {
        v.vx = a->unk8.unk0;
        v.vy = a->unk8.unk2 - (((MotionCh *)&a->unk6C)->unk8 >> 1);
        v.vz = a->unk8.unk4;
        if (s->growScale != 0) {
            func_8008CBE8(0, (s32)&v, s->growArg, s->growRow, s->growScale);
        }
        func_8008CB04(0, &v, ((MotionCh *)&a->unk6C)->unk6 << 1, s->n, &s->spark.spec);
        func_8008D4B0((s32)a, (Sub8004DE88 *)&v, s->settle[0], s->settle[1], s->settle[2], 0);
        func_80052EE4(s->snd, NULL, (Sub8004DE88 *)&v, s->sndArg, 0x4E20, 0x4650, s->sndPan);
        if (a->unk2E <= a->unk8.unk2 && a->unk8.unk2 - a->height <= a->unk2E) {
            v.vy = a->unk2E;
            func_8008CEC4(0, &v, ((MotionCh *)&a->unk6C)->unk6, s->n, 0x28, s->spark.b.size, s->spark.b.size << 2,
                          s->spark.b.size >> 1, s->spark.b.size << 1, 0x40);
        }
        return 1;
    }
    if (!(a->unk49 & 1)) {
        w.vx = a->unk8.unk0 + func_80015138(((MotionCh *)&a->unk6C)->unk6 << 1) - ((MotionCh *)&a->unk6C)->unk6;
        w.vz = a->unk8.unk4 + func_80015138(((MotionCh *)&a->unk6C)->unk6 << 1) - ((MotionCh *)&a->unk6C)->unk6;
        w.vy = a->unk8.unk2 - func_80015138(((MotionCh *)&a->unk6C)->unk8);
        func_8008C958(0, (void *)&w, &s->spark2);
        func_8008D4B0((s32)a, (Sub8004DE88 *)&w, s->settle2[0], s->settle2[1], s->settle2[2], 1);
        if (!(a->unk49 & 3)) {
            func_80052EE4(s->snd2, NULL, (Sub8004DE88 *)&w, s->snd2Arg, 0x3E80, 0x4650, s->snd2Pan);
        }
    }
    a->unk49--;
    return 0;
}

s32 func_8007A344(BActor *o, s32 a) {
    a = (a << 8) / o->unk16C;
    if (a < 0) {
        a = 0;
    } else if (a > 5) {
        a = 5;
    }
    return a;
}

/* AC1 fdat202 func_80075798 */
s32 func_8007A37C(Actor *a, u8 *spec, SVECTOR *dir, SVECTOR *target, s32 speed, SVECTOR *out) {
    SVECTOR n2;
    SVECTOR d;
    SVECTOR n1;
    s32 s;
    s32 ang;
    s32 ret;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 lim;
    s32 limy;

    s = ((speed << 3) * spec[4]) >> 12;
    d.vx = a->unk8.vx - target->vx;
    d.vy = 0;
    d.vz = a->unk8.vz - target->vz;
    func_80028FD4(&d, &n1);
    func_80028FD4(dir, &n2);
    n2.vz += n1.vz >> 4;
    n2.vx += n1.vx >> 4;
    ang = func_8002A4B4(n2.vz, n2.vx);
    ret = 0x800 - (a->unk10.vy - ang);
    n2.vx = (n2.vx * s) >> 13;
    n2.vy = (n2.vy * s) >> 12;
    n2.vz = (n2.vz * s) >> 13;
    lim = a->width;
    dx = n2.vx + a->unk8.vx - a->prev.vx;
    if (dx > 0) {
        if (dx > lim) {
            dx = lim;
        }
    } else if (dx < -lim) {
        dx = -lim;
    }
    dz = n2.vz + a->unk8.vz - a->prev.vz;
    if (dz > 0) {
        if (dz > lim) {
            dz = lim;
        }
    } else if (dz < -lim) {
        dz = -lim;
    }
    dy = n2.vy + a->unk8.vy - a->prev.vy;
    limy = a->height >> 1;
    if (dy > 0) {
        if (dy > limy) {
            dy = limy;
        }
    } else {
        limy = -limy;
        if (dy < limy) {
            dy = limy;
        }
    }
    out->vx = dx;
    out->vy = dy;
    out->vz = dz;
    return ret;
}

void func_8007A588(BActor *o, s32 mode, SVECTOR *pos) {
    o->mode = mode;
    o->goal.kind = 0;
    o->goal.link = o->link;
    o->goal.pos = *pos;
}

void func_8007A5C0(BActor *o, s32 mode, SVECTOR *pos) {
    o->mode = mode;
    o->goal.kind = 1;
    o->goal.link = o->link;
    o->goal.pos = *pos;
}

void func_8007A5FC(BActor *o, s32 mode, SVECTOR *pos) {
    o->mode = mode;
    o->goal.kind = 2;
    o->goal.link = o->link;
    o->goal.pos = *pos;
}

void func_8007A638(BActor *o, s32 mode, SVECTOR *pos) {
    o->mode = mode;
    o->goal.kind = 3;
    o->goal.link = o->link;
    o->goal.pos = *pos;
}

void func_8007A674(BActor *o, s32 mode, SVECTOR *pos) {
    o->mode = mode;
    o->goal.kind = 4;
    o->goal.link = o->link;
    o->goal.pos = *pos;
}

void func_8007A6B0(BActor *o, s32 mode, SVECTOR *pos) {
    o->mode = mode;
    o->goal.kind = 5;
    o->goal.link = o->link;
    o->goal.pos = *pos;
}

void func_8007A6EC(BActor *o, s32 mode, SVECTOR *pos) {
    o->mode = mode;
    o->goal.kind = 6;
    o->goal.pos = *pos;
}

/* AC1 fdat202 func_80075B3C */
void func_8007A720(BActor *arg0) {
    s32 unused[2];

    if (arg0->unkD4 > 0) {
        if (arg0->unkD4 > 0x100) {
            arg0->unkD4 -= 0x100;
        } else {
            arg0->unkD4 = 0;
        }
    } else if (arg0->unkD4 < -0x100) {
        arg0->unkD4 += 0x100;
    } else {
        arg0->unkD4 = 0;
    }
    if (arg0->unkD8 > 0) {
        if (arg0->unkD8 > 0x100) {
            arg0->unkD8 -= 0x100;
        } else {
            arg0->unkD8 = 0;
        }
    } else if (arg0->unkD8 < -0x100) {
        arg0->unkD8 += 0x100;
    } else {
        arg0->unkD8 = 0;
    }
}

void func_8007A7A0(BActor *a, SVECTOR *out) {
    SVECTOR d;
    BActor *t;
    BActor *t4;
    BActor *t5;
    s32 y;

    if (a->aim.kind < 4) {
        t = a->aim.link;
        if (t != NULL && t->rec != NULL) {
            d.vx = t->unk8.unk0 + a->aim.pos.vx - a->unk8.unk0;
            d.vy = t->unk8.unk2 + a->aim.pos.vy - a->unk8.unk2;
            d.vz = t->unk8.unk4 + a->aim.pos.vz - a->unk8.unk4;
            switch (a->aim.kind) {
            case 0:
                *out = d;
                return;
            case 1:
                out->vx = -d.vx;
                out->vy = -d.vy;
                out->vz = -d.vz;
                return;
            case 2:
                func_80013C18(&d, out, 1);
                return;
            case 3:
                func_80013C18(&d, out, 3);
                return;
            }
        }
    } else if (a->aim.kind < 6) {
        switch (a->aim.kind) {
        case 4:
            t4 = a->aim.link;
            if (t4 != NULL && t4->rec != NULL) {
                out->vx = t4->unk8.unk0 + a->aim.pos.vx - a->unk8.unk0;
                out->vz = t4->unk8.unk4 + a->aim.pos.vz - a->unk8.unk4;
                y = a->aim.pos.vy - a->unk8.unk2;
                if (y > 0x7FFF) {
                    out->vy = 0x7FFF;
                } else if (y < -0x8000) {
                    out->vy = -0x8000;
                } else {
                    out->vy = y;
                }
                return;
            }
            break;
        case 5:
            t5 = a->aim.link;
            if (t5 != NULL && t5->rec != NULL) {
                out->vx = a->unk8.unk0 - (t5->unk8.unk0 + a->aim.pos.vx);
                out->vz = a->unk8.unk4 - (t5->unk8.unk4 + a->aim.pos.vz);
                y = a->aim.pos.vy - a->unk8.unk2;
                if (y > 0x7FFF) {
                    out->vy = 0x7FFF;
                } else if (y < -0x8000) {
                    out->vy = -0x8000;
                } else {
                    out->vy = y;
                }
                return;
            }
            break;
        }
    } else {
        switch (a->aim.kind) {
        case 6:
            out->vx = a->aim.pos.vx - a->unk8.unk0;
            out->vz = a->aim.pos.vz - a->unk8.unk4;
            y = a->aim.pos.vy - a->unk8.unk2;
            if (y > 0x7FFF) {
                out->vy = 0x7FFF;
            } else if (y < -0x8000) {
                out->vy = -0x8000;
            } else {
                out->vy = y;
            }
            return;
        }
    }
    *out = D_8003EA48;
}

/* AC1 fdat202 func_80075EB4: the heading to a's aim: kinds 0-5 at the linked actor offset by aim.pos (kinds
   1/5, 2, 3 turned a half, a quarter, three quarters), kind 6 at aim.pos; with no live link, its yaw. */
s32 func_8007AA84(BActor *a) {
    s32 r;

    if (a->aim.kind < 6) {
        BActor *t = a->aim.link;

        if (t == NULL || t->rec == NULL) {
            return a->unk10.unk2;
        }
        r = -func_8002A4B4(t->unk8.unk0 + a->aim.pos.vx - a->unk8.unk0, t->unk8.unk4 + a->aim.pos.vz - a->unk8.unk4);
        switch (a->aim.kind) {
        case 1:
        case 5:
            r += 0x800;
            break;
        case 2:
            r += 0x400;
            break;
        case 3:
            r += 0xC00;
            break;
        }
    } else {
        switch (a->aim.kind) {
        case 6:
            r = -func_8002A4B4(a->aim.pos.vx - a->unk8.unk0, a->aim.pos.vz - a->unk8.unk4);
            break;
        }
    }
    return r;
}

/* AC1 fdat202 func_80075FC0 */
s32 func_8007AB9C(Obj8007618C *arg0) {
    Actor *a = (Actor *)arg0;
    s32 r = func_8007AA84(arg0);

    a->unk10.vy = func_800136E0(a->unk10.vy, (s16)r, a->def->unk8);
    return r;
}

/* AC1 fdat202 func_80076014 */
void func_8007ABEC(BActor *arg0) {
    func_80054EEC(&arg0->unk6C);
    if (--arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
}

/* AC1 fdat202 func_80076014 */
void func_8007AC4C(BActor *arg0) {
    func_80054F4C(&arg0->unk6C);
    if (--arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
}

/* AC1 fdat014 func_801C4F7C */
void func_8007ACAC(BActor *arg0) {
    func_8007AB9C((Obj8007618C *)arg0);
    if (func_800552B0(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
}

/* AC1 fdat202 func_80076134 */
void func_8007AD00(BActor *arg0) {
    if (func_80055358(&arg0->unk6C, &arg0->unk8, &arg0->unk10) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
}

/* AC1 fdat014 func_801C4F7C */
void func_8007AD54(BActor *arg0) {
    func_8007AB9C((Obj8007618C *)arg0);
    if (func_80055308(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
}

/* AC1 fdat202 func_800761E4 */
void func_8007ADA8(BActor *arg0) {
    func_8007AB9C((Obj8007618C *)arg0);
    func_8007A720(arg0);
    if (func_80055308(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
}

/* AC1 fdat014 func_801C4D98 */
void func_8007AE04(BActor *arg0) {
    func_8007AB9C((Obj8007618C *)arg0);
    func_80054EEC(&arg0->unk6C);
    arg0->unk6C.unk2--;
    if (arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
}

/* AC1 fdat202 func_800762AC */
void func_8007AE68(BActor *arg0) {
    func_80054F4C(&arg0->unk6C);
    if (--arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
    arg0->unkD4 += arg0->unkD6;
    if (arg0->unkD4 > 0x40) {
        arg0->unkD4 = 0x40;
    }
    arg0->unk10.unk2 += arg0->unkD4;
}

/* AC1 fdat202 func_80076350 */
void func_8007AF08(BActor *arg0) {
    func_80054F4C(&arg0->unk6C);
    if (--arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
    arg0->unkD4 += arg0->unkD6;
    if (arg0->unkD4 < -0x40) {
        arg0->unkD4 = -0x40;
    }
    arg0->unk10.unk2 += arg0->unkD4;
}

/* AC1 fdat202 func_800763F4 */
void func_8007AFA8(BActor *arg0) {
    func_80054F4C(&arg0->unk6C);
    if (--arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
    arg0->unkD4 += arg0->unkD6;
    if (arg0->unkD6 >= 0) {
        if (arg0->unkD4 > arg0->unkD8) {
            arg0->unkD4 = arg0->unkD8;
        }
    } else {
        if (arg0->unkD4 < arg0->unkD8) {
            arg0->unkD4 = arg0->unkD8;
        }
    }
    arg0->unk10.unk2 += arg0->unkD4;
}

/* AC1 fdat202 func_800764C4 */
void func_8007B078(BActor *arg0) {
    func_8007AB9C((Obj8007618C *)arg0);

    if (arg0->timer == 0) {
        arg0->unk36 &= 0xFFEF;
    } else {
        arg0->timer--;
    }
    if (func_80055308(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
}

void func_8007B0F4(BActor *o, s32 arg1, s32 arg2) {
    o->unk46 = arg1;
    o->unk54 = arg2;
    o->aim = o->goal;
}

/* AC1 fdat202 func_80076578 */
void func_8007B124(BActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->unk6C.unk30.unk0 = 0;
    arg0->unk6C.unk28.unk0 = 0;
    arg0->unk6C.unk20.unk0 = 0;
    func_8007B0F4(arg0, 0, arg3);
    func_80054C40(&arg0->unk6C, arg1, arg2, 0);
    arg0->unk6C.unk2 = 2;
}

/* AC1 fdat202 func_800765E8 */
void func_8007B190(BActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->unk6C.unk30.unk0 = 0;
    arg0->unk6C.unk28.unk0 = 0;
    arg0->unk6C.unk20.unk0 = 0;
    func_8007B0F4(arg0, 1, arg3);
    func_80054C40(&arg0->unk6C, arg1, arg2, 0);
    arg0->unk6C.unk2 = 2;
}

/* AC1 fdat202 func_80076658: motion mode 0x200 with a velocity (0, arg4, arg5) in unkD4. */
void func_8007B1FC(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    func_8007B0F4(arg0, arg3, arg6);
    func_80054C40(&arg0->unk6C, arg1, arg2, 0x200);
    arg0->unkD4 = 0;
    arg0->unkD6 = arg4;
    arg0->unkD8 = arg5;
    arg0->unk6C.unk2 = 2;
}

/* AC1 fdat202 func_800766E0 */
void func_8007B280(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Sub8004DE88 sp18;
    Sub8004DE88 sp20;
    s32 temp;

    if (arg0->unk46 != 0x10) {
        arg0->unk1C = 0;
        arg0->unk1A = 0;
        arg0->unk18 = 0;
    }
    func_8007B0F4(arg0, 0x10, arg6);
    if (arg3 != 0) {
        func_80054D44(&arg0->unk6C, arg1, arg2, 0);
    } else {
        func_80054C40(&arg0->unk6C, arg1, arg2, 0);
        func_80054CF0(&arg0->unk6C, arg4, arg5);
    }
    temp = func_800544E8(&arg0->unk6C, &arg0->unk10, &arg0->unk10, &sp18, &sp20);
    func_80079C24(arg0, &sp18);
    func_80054188(&arg0->unk6C, temp, &sp18, &sp20);
}

void func_8007B374(BActor *a, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    SVECTOR v;
    SVECTOR x;
    SVECTOR w;
    SVECTOR u;
    SVECTOR box[2];
    s32 n;
    s32 r;

    if (a->unk46 != 0x10) {
        a->unk18 = a->unk1A = a->unk1C = 0;
    }
    func_8007B0F4(a, 0x10, arg6);
    if (arg3 != 0) {
        func_80054D44(&a->unk6C, arg1, arg2, 0);
    } else {
        func_80054C40(&a->unk6C, arg1, arg2, 0);
        func_80054CF0(&a->unk6C, arg4, arg5);
    }
    n = func_800544E8(&a->unk6C, &a->unk10, &a->unk10, (Sub8004DE88 *)&v, (Sub8004DE88 *)&w);
    x = v;
    v.vy += func_80028E74(v.vx * v.vx + v.vz * v.vz) >> 1;
    r = func_800794E0(a, &a->unk8, (Sub8004DE88 *)&u, (Sub8004DE88 *)&v);
    if ((u16)(v.vy + 2) < 5) {
        func_80014714(&v, ((MotionCh *)&a->unk6C)->unk6, &box[0]);
        box[1].vx = box[0].vx += a->unk8.unk0;
        box[0].vy += a->unk8.unk2;
        box[1].vy = box[0].vy + 0x40;
        box[0].vy -= ((MotionCh *)&a->unk6C)->unk8;
        box[1].vz = box[0].vz += a->unk8.unk4;
        if (func_80076F6C((s32)box, a->side) != 0) {
            func_80054188(&a->unk6C, n, (Sub8004DE88 *)&v, (Sub8004DE88 *)&w);
            if (ABS(v.vx) < ABS(x.vx) >> 1 || ABS(v.vz) < ABS(x.vz) >> 1) {
                goto tick;
            }
            return;
        }
    }
    func_80054188(&a->unk6C, n, (Sub8004DE88 *)&D_8003EA48, (Sub8004DE88 *)&w);
tick:
    if (a->unk5C != NULL) {
        a->unk5C(a, 5, r);
    }
}

/* AC1 fdat202 func_80076A84 */
void func_8007B61C(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Sub8004DE88 sp18;
    Sub8004DE88 sp20;
    Sub8004DE88 sp28;
    s32 temp;
    s32 result;

    if (arg0->unk46 != 0x10) {
        arg0->unk1C = 0;
        arg0->unk1A = 0;
        arg0->unk18 = 0;
    }
    func_8007B0F4(arg0, 0x10, arg5);
    func_80054C40(&arg0->unk6C, arg1, arg2, 0);
    func_80054CF0(&arg0->unk6C, arg3, arg4);
    temp = func_800544E8(&arg0->unk6C, &arg0->unk10, &arg0->unk10, &sp18, &sp20);
    result = func_800794E0(arg0, &arg0->unk8, &sp28, &sp18);
    func_80054188(&arg0->unk6C, temp, &sp18, &sp20);
    if (result != 0) {
        if (arg0->unk5C != NULL) {
            arg0->unk5C(arg0, 5, result);
        }
    }
}

/* AC1 fdat202 func_80076B94 */
void func_8007B728(BActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Sub8004DE88 sp18;
    Sub8004DE88 sp20;

    if (arg0->unk46 != 0x10) {
        arg0->unk1C = 0;
        arg0->unk1A = 0;
        arg0->unk18 = 0;
    }
    func_8007B0F4(arg0, 0x10, arg3);
    func_80054C40(&arg0->unk6C, arg1, arg2, 0);
    func_80054188(&arg0->unk6C, func_800544E8(&arg0->unk6C, &arg0->unk10, &arg0->unk10, &sp18, &sp20), &sp18, &sp20);
}

/* AC1 fdat202 func_80076C48: enters motion mode 0x11: unk18 takes unk10 if the actor was in another mode,
   then the channel is set and run once. */
void func_8007B7D8(BActor *a, s32 mode, s32 step, s32 arg3) {
    Sub8004DE88 v0;
    Sub8004DE88 v1;
    s32 r;

    if (a->unk46 != 0x11) {
        *(Sub8004DE88 *)&a->unk18 = a->unk10;
    }
    func_8007B0F4(a, 0x11, arg3);
    func_80054C40(&a->unk6C, mode, step, 0);
    r = func_800544E8(&a->unk6C, (Sub8004DE88 *)&a->unk18, &a->unk10, &v0, &v1);
    func_80079C24(a, &v0);
    func_80054188(&a->unk6C, r, &v0, &v1);
}

/* AC1 fdat202 func_80076D20 */
void func_8007B8AC(BActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0->unk46 != 0x12) {
        func_80054164((Sub80053FEC *)&arg0->unk6C, (u16 *)&arg0->unkD4);
        arg0->unkD6 = 0;
        arg0->unkD4 <<= 6;
        arg0->unkD8 <<= 6;
    }
    if ((u16)(arg0->unkD4 + 1) < 3) {
        arg0->unkD4 = 0;
    } else {
        arg0->unkD4 -= arg0->unkD4 >> 1;
    }
    if ((u16)(arg0->unkD8 + 1) < 3) {
        arg0->unkD8 = 0;
    } else {
        arg0->unkD8 -= arg0->unkD8 >> 1;
    }
    func_8007B0F4(arg0, 0x13, arg3);
    func_80054C40(&arg0->unk6C, arg1, arg2, 0);
}

/* AC1 fdat202 func_80076E20: enters motion mode 0x13 through func_8007B8AC, launching like func_800801B8;
   when func_800794E0 reports a hit the velocity becomes the launch vector over its length. */
void func_8007B9A8(BActor *a, s32 arg1, s32 arg2, s32 arg3) {
    SVECTOR v;
    SVECTOR w;
    SVECTOR u;
    s32 r;

    func_8007B8AC(a, arg1, arg2, arg3);
    v.vx = a->unkD4 >> 6;
    v.vy = a->unkD6 >> 6;
    v.vz = a->unkD8 >> 6;
    v.vy += func_80028E74(v.vx * v.vx + v.vz * v.vz) >> 1;
    r = func_80054338(&v, &w, a->width >> 1, a->height >> 1, ((MotionCh *)&a->unk6C)->unk4[0]);
    if (func_800794E0(a, &a->unk8, (Sub8004DE88 *)&u, (Sub8004DE88 *)&w) != 0) {
        a->unkD4 = (w.vx << 6) / r;
        a->unkD6 = (w.vy << 6) / r;
        a->unkD8 = (w.vz << 6) / r;
    }
    func_800542CC((MotionCh *)&a->unk6C, r, &w);
}

void func_8007BAE4(BActor *a, s32 arg1, s32 arg2, s32 arg3) {
    SVECTOR v;
    SVECTOR w;
    SVECTOR u;
    SVECTOR box[2];
    s32 r;

    func_8007B8AC(a, arg1, arg2, arg3);
    v.vx = a->unkD4 >> 6;
    v.vy = a->unkD6 >> 6;
    v.vz = a->unkD8 >> 6;
    v.vy += func_80028E74(v.vx * v.vx + v.vz * v.vz) >> 1;
    r = func_80054338(&v, &w, a->width >> 1, a->height >> 1, ((MotionCh *)&a->unk6C)->unk4[0]);
    func_800794E0(a, &a->unk8, (Sub8004DE88 *)&u, (Sub8004DE88 *)&w);
    if ((u16)(w.vy + 2) < 5) {
        func_80014714(&w, ((MotionCh *)&a->unk6C)->unk6, &box[0]);
        box[1].vx = box[0].vx += a->unk8.unk0;
        box[0].vy += a->unk8.unk2;
        box[1].vy = box[0].vy + 0x40;
        box[0].vy -= ((MotionCh *)&a->unk6C)->unk8;
        box[1].vz = box[0].vz += a->unk8.unk4;
        if (func_80076F6C((s32)box, a->side) != 0) {
            a->unkD4 = (w.vx << 6) / r;
            a->unkD6 = (w.vy << 6) / r;
            a->unkD8 = (w.vz << 6) / r;
            func_800542CC((MotionCh *)&a->unk6C, r, &w);
            return;
        }
    }
    *(SVECTOR *)&a->unkD4 = D_8003EA48;
    func_800542CC((MotionCh *)&a->unk6C, 2, &D_8003EA48);
}

/* AC1 fdat202 func_80077170: enters motion mode 0x12 (a fresh entry stops the actor: D_8003EA48), with clip
   arg1 or, for -1, just its value, then launches along vel like func_8007C9B8. */
void func_8007BCF4(BActor *a, s32 arg1, s32 arg2, SVECTOR *vel, s32 arg4) {
    SVECTOR v;
    SVECTOR w;
    SVECTOR u;
    s32 r;

    if (a->unk46 != 0x12) {
        *(SVECTOR *)&a->unkD4 = D_8003EA48;
    }
    func_8007B0F4(a, 0x12, arg4);
    if (arg1 != -1) {
        func_80054C40(&a->unk6C, arg1, arg2, 0);
    } else {
        ((MotionCh *)&a->unk6C)->val = arg2;
    }
    v.vx = vel->vx >> 6;
    v.vy = vel->vy >> 6;
    v.vz = vel->vz >> 6;
    v.vy += func_80028E74(v.vx * v.vx + v.vz * v.vz) >> 1;
    r = func_80054338(&v, &w, a->width >> 1, a->height >> 1, ((MotionCh *)&a->unk6C)->unk4[0]);
    if (func_800794E0(a, &a->unk8, (Sub8004DE88 *)&u, (Sub8004DE88 *)&w) != 0) {
        vel->vx = (w.vx << 6) / r;
        vel->vy = (w.vy << 6) / r;
        vel->vz = (w.vz << 6) / r;
    }
    func_800542CC((MotionCh *)&a->unk6C, r, &w);
}

/* AC1 fdat202 func_80081088: motion mode 0xB0 (tick arg5) with clip arg1 or, for -1, just its value,
   launched along arg4 lifted by a quarter its horizontal length; a hit sends message 5 with the hit (in a2,
   which is why the hit lives there) to the actor's unk5C. */
void func_8007BEAC(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4, void (*arg5)()) {
    SVECTOR v;
    u8 unused[8];
    SVECTOR w;
    SVECTOR u;
    SVECTOR p;
    s32 r;
    s32 hit;

    func_8007B0F4(arg0, 0xB0, (s32)arg5);
    if (arg1 != -1) {
        func_80054C40(&arg0->unk6C, arg1, arg2, arg3);
    } else {
        ((MotionCh *)&arg0->unk6C)->val = arg2;
    }
    v.vx = arg4->unk0 >> 6;
    v.vz = arg4->unk4 >> 6;
    v.vy = func_80028E74(v.vx * v.vx + v.vz * v.vz) >> 2;
    r = func_80054338(&v, &w, arg0->width - (arg0->width >> 2),
                      arg0->height - (arg0->height >> 2), ((MotionCh *)&arg0->unk6C)->unk4[0]);
    v = w;
    p.vx = arg0->unk8.unk0 + w.vx;
    p.vy = arg0->unk8.unk2 + w.vy;
    p.vz = arg0->unk8.unk4 + w.vz;
    if (func_80079344(arg0, &p, &v, 0) != NULL) {
        if (v.vy <= 0) {
            w.vy = 0;
        }
        v = w;
    }
    hit = func_800794E0(arg0, &arg0->unk8, (Sub8004DE88 *)&u, (Sub8004DE88 *)&w);
    if (hit != 0) {
        if (ABS(v.vx - w.vx) >= 7) {
            arg4->unk0 = (w.vx << 6) / r;
        }
        if (ABS(v.vz - w.vz) >= 7) {
            arg4->unk4 = (w.vz << 6) / r;
        }
        arg4->unk2 = (w.vy << 6) / r;
    }
    if (hit != 0 && arg0->unk5C != NULL) {
        ((void (*)(BActor *, s32, s32))arg0->unk5C)(arg0, 5, hit);
    }
    func_800542CC((MotionCh *)&arg0->unk6C, r, &w);
}

/* AC1 fdat202 func_800775B8 (MOA: a landing hard enough to set unk45 shakes the player's pad, unless
   D_8003EA92 is set) */
void func_8007C150(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4, void (*arg5)()) {
    SVECTOR v;
    SVECTOR w;
    SVECTOR u;
    SVECTOR p;
    s32 r;
    s32 a1;
    s32 a2;

    func_8007B0F4(arg0, 0xC0, (s32)arg5);
    if (arg1 != -1) {
        func_80054C40(&arg0->unk6C, arg1, arg2, arg3);
    } else {
        ((MotionCh *)&arg0->unk6C)->val = arg2;
    }
    if (arg4->unk0 == 0 && arg4->unk4 == 0 && arg4->unk2 >= 0 && arg4->unk2 < 0xC81) {
        D_801D1CA8 = 1;
    }
    v.vx = arg4->unk0 >> 6;
    v.vy = arg4->unk2 >> 6;
    v.vz = arg4->unk4 >> 6;
    r = func_80054338(&v, &w, arg0->width - (arg0->width >> 2), arg0->height - (arg0->height >> 2),
                      ((MotionCh *)&arg0->unk6C)->unk4[0]);
    v = w;
    if (func_800797D0(arg0, (SVECTOR *)&arg0->unk8, &u, &w) != 0) {
        if (ABS(w.vy) < (ABS(arg4->unk2) >> 7) + (ABS(arg4->unk2) >> 8)) {
            p.vx = arg0->unk8.unk0;
            p.vz = arg0->unk8.unk4;
            p.vy = arg0->unk8.unk2 + 0x32;
            if (func_80079AC4(arg0, (s32)&p) != 0) {
                if (arg4->unk2 >= 0x1181) {
                    arg0->unk45 = 0x61;
                } else {
                    arg0->unk45 = 0x60;
                }
                if (D_8003EA92 == 0) {
                    a1 = arg4->unk2 / 64 + 0x40;
                    a2 = 4;
                    if (arg0->unk45 == 0x61) {
                        a2 = 8;
                    }
                    if (arg0 == D_8003EAA4->unk398) {
                        func_800174E4(0, a1, a2);
                    }
                }
                arg0->unk36 |= 0x10;
                if (arg0->unk5C != NULL) {
                    ((void (*)(BActor *, s32))arg0->unk5C)(arg0, 4);
                }
            }
        }
        if (ABS(v.vx - w.vx) >= 7) {
            arg4->unk0 = (w.vx << 6) / r;
        }
        if (ABS(v.vz - w.vz) >= 7) {
            arg4->unk4 = (w.vz << 6) / r;
        }
        if (v.vy < 0 && v.vy < w.vy) {
            arg4->unk2 = (w.vy << 6) / r;
        }
    }
    D_801D1CA8 = 0;
    func_800542CC((MotionCh *)&arg0->unk6C, r, &w);
}

/* AC1 fdat202 func_800778B8 */
void func_8007C4B8(BActor *arg0, s32 arg1, s32 arg2, Sub8004DE88 *arg3, s32 arg4, void (*arg5)()) {
    func_8007C150(arg0, arg1, 0, arg2, arg3, arg5);
    if (arg4 >= 0) {
        arg0->timer = arg4;
    }
}

/* AC1 fdat202 func_8007790C */
void func_8007C508(BActor *a, s32 mode, s32 arg2, s32 arg3, SVECTOR *vel, s32 t, s32 arg6) {
    SVECTOR v;
    SVECTOR w;
    SVECTOR u;
    s32 len;
    s32 n;
    s32 c;
    s32 r;
    s32 f;

    *(SVECTOR *)&a->unkD4 = *vel;
    a->unkD6 = 0;
    n = func_80028E74(a->unkD4 * a->unkD4 + a->unkD8 * a->unkD8);
    if (n != 0) {
        len = n;
        f = n < 0x80;
        n -= 0x80;
        if (f) {
            n = 0;
        }
        a->unkD4 = a->unkD4 * n / len;
        a->unkD8 = a->unkD8 * n / len;
        n = 0;
    }
    func_8007B0F4(a, 0x80, arg6);
    func_80054C40(&a->unk6C, mode, arg2, arg3);
    if (t != -1) {
        c = func_80054FB8(&a->unk6C);
        if (c < t) {
            t = c;
        }
        a->timer = t;
    }
    v.vx = a->unkD4 >> 6;
    v.vy = a->unkD6 >> 6;
    v.vz = a->unkD8 >> 6;
    v.vy += func_80028E74(v.vx * v.vx + v.vz * v.vz) >> 1;
    r = func_80054338(&v, &w, a->width >> 1, a->height >> 1, ((MotionCh *)&a->unk6C)->unk4[0]);
    if (func_800794E0(a, &a->unk8, (Sub8004DE88 *)&u, (Sub8004DE88 *)&w) != 0) {
        a->unkD4 = (w.vx << 6) / r;
        a->unkD6 = (w.vy << 6) / r;
        a->unkD8 = (w.vz << 6) / r;
    }
    func_800542CC((MotionCh *)&a->unk6C, r, &w);
}

void func_8007C770(BActor *a, s32 arg1, s32 arg2, s32 arg3, ShotSpec *s, s32 n, ...) {
    SVECTOR seg[2];
    SVECTOR unused; /* retail keeps these bytes and never touches them */
    SVECTOR d;
    SVECTOR r;
    struct {
        u8 unk0;
        s16 unk2;
        u8 unk4;
    } rec;
    s32 *p;
    s32 snd;
    s32 x;
    s32 y;
    s32 k;

    p = &n;
    rec.unk0 = arg1;
    rec.unk2 = arg2;
    rec.unk4 = arg3;
    while (--n != -1) {
        if ((s->flags & 0x8000) || a->model == NULL) {
            goto straight;
        }
        x = *++p;
        y = *++p;
        if (((s32 (*)())func_8007911C)(a, seg, s->flags & 0xFF, s->unk2, 2, x, y) == 0) {
            goto next;
        }
        d.vx = seg[1].vx - seg[0].vx;
        d.vy = seg[1].vy - seg[0].vy;
        d.vz = seg[1].vz - seg[0].vz;
    shoot:
        switch (s->flags & 0x7000) {
        case 0:
            if (snd != 0xFF) {
                snd = s->snd;
            }
            switch (s->flags & 0xF00) {
            case 0xC00:
                func_8008BF7C((s32)a, &rec, seg, &d, s->speed, s->unk6, s->unkC, (CVECTOR *)s->col, s->unk8,
                              s->unkA, s->unkE, &s->unk18, &s->unk1C, 0x1FF, snd);
                break;
            case 0:
                func_8008BF7C((s32)a, &rec, seg, &d, s->speed, s->unk6, s->unkC, (CVECTOR *)s->col, s->unk8,
                              s->unkA, s->unkE, &s->unk18, &s->unk1C, 0, snd);
                break;
            case 0x100:
                func_8008C1D0((s32)a, &rec, seg, &d, s->speed, s->unk6, s->unkC, s->unk8, s->unkA, s->unkE,
                              &s->unk18, &s->unk1C, 0, snd);
                break;
            case 0x800:
                func_80014E9C(d.vx, d.vy, d.vz, &r);
                r.vx += *++p;
                r.vy += *++p;
                func_8008C3BC((s32)a, &rec, (s32)seg, &r, &d, s->unkA, s->unkE, *++p);
                break;
            case 0x900:
                func_8008DF18((s32)a, seg, (s32)&d, &rec, s->unkA, 0x34, NULL);
                break;
            case 0xA00:
                func_80014E9C(d.vx, d.vy, d.vz, &r);
                func_80014714(&d, s->speed, &d);
                func_8008C50C((s32)a, &rec, seg, &r, &d, s->unkC, s->unkA, s->unkE);
                break;
            }
            snd = 0xFF;
            break;
        case 0x2000:
            func_8008F20C((s32)a, seg, &d, &rec, s->unk6, (s->flags & 0xF00) >> 8);
            break;
        case 0x4000:
            func_80014E9C(d.vx, d.vy, d.vz, &r);
            func_8008F9B0((s32)a, seg, &d, &rec, s->unk6, (s->flags & 0xF00) >> 8, 0, &r, 0);
            break;
        case 0x5000:
            func_80014E9C(d.vx, d.vy, d.vz, &r);
            func_8008FEF8((s32)a, seg, &d, &rec, 0, 0, &r);
            break;
        case 0x6000:
            func_8008EC18((s32)a, seg, &d, &rec, s->unk6, (s->flags & 0xF00) >> 8);
            break;
        case 0x7000:
            k = (s16)(s->unk6 / 600);
            func_80028FD4(&d, &seg[1]);
            seg[1].vx = (seg[1].vx * 75) >> 9;
            seg[1].vy = (seg[1].vy * 75) >> 9;
            seg[1].vz = (seg[1].vz * 75) >> 9;
            func_80014E9C(d.vx, d.vy, d.vz, &r);
            func_8008C50C((s32)a, &rec, seg, &r, &seg[1], 0x31, 0, k);
            break;
        }
        goto next;
    straight:
        x = *++p;
        p++;
        if (((s32 (*)())func_8007911C)(a, seg, s->flags & 0xFF, s->unk2, 1, x) != 0) {
            r.vx = -((MotionCh *)&a->unk6C)->unk12.vx;
            if (((MotionCh *)&a->unk6C)->unk12.vz != 0) {
                r.vy = a->unk10.unk2 - ((MotionCh *)&a->unk6C)->unk12.vz;
            } else {
                r.vy = a->unk10.unk2 - ((MotionCh *)&a->unk6C)->unk12.vy;
            }
            func_80014B30(&r, &d);
            goto shoot;
        }
    next:
    }
}

/* AC1 fdat202 func_8007816C: what lies on the line between the two actors' centres (mask 5), or NULL. */
void *func_8007CDF0(BActor *arg0, BActor *arg1, Sub8004DE88 *arg2) {
    s32 seg[8];

    seg[0] = arg0->unk8.unk0;
    seg[2] = arg0->unk8.unk4;
    seg[1] = arg0->unk8.unk2 - (arg0->height >> 1);
    seg[3] = arg1->unk8.unk0;
    seg[5] = arg1->unk8.unk4;
    seg[4] = arg1->unk8.unk2 - (arg1->height >> 1);
    return func_80075838(seg, arg2, 5);
}

/* Whether the actor's link is out of sight: 1 when nothing stands between them (func_8007CDF0), else
   whether what does is an area of kind 0x30; 0 without a live link. */
s32 func_8007CE6C(BActor *a) {
    Sub8004DE88 pos;
    Target *t;

    if (a->link == NULL || ((BActor *)a->link)->rec == NULL) {
        return 0;
    }
    t = func_8007CDF0(a, a->link, &pos);
    if (t != NULL) {
        return ((Area *)t->unk4)->unk6 == 0x30;
    }
    return 1;
}

/* AC1 fdat202 func_80078250: debris from the point the actor's model gives (func_8007911C), at the height in unk2E. */
void func_8007CED4(BActor *a, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u8 *arg7) {
    SVECTOR v;

    if (a->model == NULL) {
        return;
    }
    if (((s32 (*)())func_8007911C)(a, &v, arg1, arg2, 1, arg3) == 0) {
        return;
    }
    v.vy = a->unk2E;
    func_8008CD8C(0, (void *)&v, 0x28, arg4, arg5, arg4 >> 2, arg5 >> 2, -arg4 >> 5, -arg5 >> 3, arg5 >> 2,
                  arg6, arg7);
}

/* AC1 fdat202 func_8007832C: one time in four, a spark near where the actor's model puts the point. */
void func_8007CF9C(BActor *arg0, s32 arg1, s32 arg2) {
    SVECTOR v;
    EObj8008BA68 *obj;

    if (func_8002C0F4() < 0x2000 && ((s32 (*)())func_8007911C)(arg0, &v, arg1, arg2, 1, 0) != 0) {
        v.vx += (func_8002C0F4() & 0x1F) - 0x10;
        v.vz += (func_8002C0F4() & 0x1F) - 0x10;
        obj = func_8008C958(0, (void *)&v, &D_80092478);
        obj->unkBC = (func_8002C0F4() & 1) + 0x20;
    }
}

/* AC1 fdat202 func_800783F8 */
void func_8007D064(Obj8007618C *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4) {
    Sub8004DE88 pos;

    pos.unk0 = arg0->unk8.unk0;
    pos.unk4 = arg0->unk8.unk4;
    pos.unk2 = arg0->unk2E;
    func_8008CD8C(0, &pos, 0x28, arg1, arg2, arg1 >> 2, arg2 >> 2, -arg1 >> 5, -arg2 >> 3, arg2 >> 2, arg3, arg4);
}

/* AC1 fdat202 func_8007847C */
void func_8007D0E8(Obj8007618C *a, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    Sub8004DE88 pos;

    pos.unk0 = a->unk8.unk0;
    pos.unk4 = a->unk8.unk4;
    pos.unk2 = a->unk2E;
    func_8008CEC4(0, &pos, arg1, arg2, 0x28, arg3, arg4, arg5, arg6, arg7);
}

/* AC1 fdat202 func_800784F8: starts effect 0x42 when the actor's clock has crossed its mark in this step. */
void func_8007D164(Obj8007618C *a, s32 step, s32 arg2, s32 arg3) {
    s32 t = a->unk8.unk2;
    s32 m = a->unk2E;

    if (t + step >= m && m >= t - (u16)a->unk2A) {
        if (t < m) {
            arg3 -= m - t;
        }
        func_8007D064(a, arg2, arg3 + func_80015138(arg3 >> 2), 0x42, (u8 *)D_801D1CA0 + 0x1F00);
    }
}

void func_8007D200(BActor *a) {
    Target *t;

    D_801D1CA8 = 1;
    t = func_80079B50(a, 0x1000);
    if (t != NULL) {
        a->unk2C = t->d.vy;
        a->unk30 = (Area *)t->unk4 - (Area *)D_801B8DB8;
    } else {
        a->unk2C = 0x7FFF;
        a->unk30 = -1;
    }
    t = (Target *)func_800726F0(1);
    if (t != NULL) {
        a->unk2E = t->d.vy;
    } else {
        a->unk2E = 0x7FFF;
    }
    D_801D1CA8 = 0;
}

/* The two-player pause over the link cable (fdat209 func_8007CA00 with the link): if either player pressed start
   and the link is up (func_80051F3C), the packets' pad halves and both players' pad words are saved, player 1's
   pose bit (unk250 bit 16) and the camera hold (D_801D1CE8.unk8 bit 0) cleared, "PAUSE" drawn on the shown
   buffer, the music silenced and the CD stopped; while start is held player 1 can set them again (0x9008,
   0x6008) and player 2 its pose bit; then it waits for start again (a player's unk6 == 1 with nothing held ends
   the round: D_80098E20.unk10 = 30, unk8 bits 4-5) and its release. A lost link (D_80090F90) leaves at once. On
   leaving, the CD resumes, the volume returns and, if the link is still up, the pads are restored with start
   cleared in the packets. */
void func_8007D29C(void) {
    POLY_FT4 poly;
    POLY_FT4 *p;
    POLY_FT4 *q;
    u8 *e;
    s32 start;
    u16 track;
    s32 rx;
    s32 tx;
    s32 h0;
    s32 a0;
    s32 a2;
    s32 b0;
    s32 b2;
    s32 l0;
    s32 h1;
    s32 l1;

    p = &poly;
    track = 0xFFFF;
    if (!(D_8003EAA4->unk4 & 8) && !(D_8003EAA8->unk4 & 8)) {
        return;
    }
    if (func_80051F3C() == 0) {
        return;
    }
    tx = D_80043C70.tx.h[1];
    rx = D_80043C70.rx.h[1];
    a0 = D_8003EAA4->unk0;
    a2 = D_8003EAA4->unk2;
    b0 = D_8003EAA8->unk0;
    b2 = D_8003EAA8->unk2;
    h0 = D_8003EAA4->unk4;
    l0 = D_8003EAA4->unk6;
    h1 = D_8003EAA8->unk4;
    l1 = D_8003EAA8->unk6;
    if (h0 & 8) {
        D_8003EAA4->unk250 &= 0xFFFEFFFF;
        D_801D1CE8.unk8 &= ~1;
    }
    func_8002C4B0(0);
    e = (u8 *)&D_8019D4F0 + 4;
    if (*(s32 *)&D_8019D4F0 == 0) {
        e += 0x80;
    }
    e[0x1C] = 0;
    func_8002CB14(e + 4);
    e[0x1C] = 1;
    q = p;
    q->r0 = 0;
    q->g0 = 0xFA;
    q->b0 = 0;
    q->tpage = 0x1E;
    q->clut = 0x7D50;
    q->x0 = 0x79;
    q->y0 = 0x65;
    q->x1 = 0xC7;
    q->y1 = 0x65;
    q->x2 = 0x79;
    q->y2 = 0x8B;
    q->x3 = 0xC7;
    q->y3 = 0x8B;
    q->u0 = 0x31;
    q->v0 = 0x51;
    q->u1 = 0x7F;
    q->v1 = 0x51;
    q->u2 = 0x31;
    q->v2 = 0x77;
    q->u3 = 0x7F;
    q->v3 = 0x77;
    setlen(q, 9);
    q->code = 0x2E;
    func_8002CA48(q);
    func_8002C4B0(0);
    func_8001FDB4(0, 0);
    while (D_800441D8_s.unk32 == 0xFF) {
    }
    if (D_800441D8_s.unk2E != 0xFFFF) {
        start = func_80016710();
        while (func_80017E00(9, 0, 0) == 0) {
        }
    }
    while (1) {
        func_80017594();
        func_8002A714(2);
        func_8007E4C8();
        if (D_80090F90 != 0) {
            return;
        }
        if (!(D_8003EAA4->unk4 & 8) && !(D_8003EAA8->unk4 & 8)) {
            break;
        }
        if (D_8003EAA4->unk4 == 0x9008) {
            D_8003EAA4->unk250 |= 0x10000;
        }
        if (D_8003EAA4->unk4 == 0x6008) {
            D_801D1CE8.unk8 |= 1;
        }
        if (D_8003EAA8->unk4 == 0x9008) {
            D_8003EAA8->unk250 |= 0x10000;
        }
    }
    while (1) {
        u16 a;
        u16 b;

        func_80017594();
        func_8002A714(2);
        func_8007E4C8();
        if (D_80090F90 != 0) {
            return;
        }
        a = D_8003EAA4->unk4;
        if (a & 8) {
            break;
        }
        b = D_8003EAA8->unk4;
        if (b & 8) {
            break;
        }
        if (a != 0) {
            continue;
        }
        if (b != 0) {
            continue;
        }
        if (D_8003EAA4->unk6 == 1 || D_8003EAA8->unk6 == 1) {
            D_80045198.unk8 |= 0x30;
            D_80045198.unk3A8 |= 0x30;
            D_80098E20.unk10 = 0x1E;
            goto done;
        }
    }
    do {
        func_80017594();
        func_8002A714(2);
        func_8007E4C8();
        if (D_80090F90 != 0) {
            return;
        }
    } while ((D_8003EAA4->unk4 & 8) || (D_8003EAA8->unk4 & 8));
done:
    if (track != 0xFFFF) {
        func_80053E18(track);
    } else if (D_800441D8_s.unk2E != 0xFFFF) {
        while (func_8001AE84(0xC8) == 0) {
        }
        D_800441D8_s.unk34 += func_80016710() - start;
    }
    func_8001FDB4(D_800441D8_s.unk2B, D_800441D8_s.unk2B);
    if (func_80051F3C() != 0) {
        D_80043C70.tx.h[1] = tx & ~8;
        D_80043C70.rx.h[1] = rx & ~8;
        D_8003EAA4->unk0 = a0;
        D_8003EAA4->unk2 = a2;
        D_8003EAA8->unk0 = b0;
        D_8003EAA8->unk2 = b2;
        D_8003EAA4->unk4 = h0;
        D_8003EAA4->unk6 = l0;
        D_8003EAA8->unk4 = h1;
        D_8003EAA8->unk6 = l1;
    }
}

void func_8007D830(BActor *a, s32 i) {
    Sub8004DE88 old;
    Sub8004DE88 p1;
    Sub8004DE88 p2;
    Hit8007E6A8 hit;
    s32 r;
    s32 r2;
    s32 n;

    old = a->unk8;
    D_801CF8F8.unk23A4 = a;
    D_801CF8F8.unk23A8 = (u8 *)i;
    if (a->unk54 != 0) {
        ((void (*)())a->unk54)();
        a->unk10.unk6 = func_80073A50(a->unk10.unk6, (Obj800895B0 *)&a->unk8);
    }
    if (a->unk60 != NULL) {
        a->unk60(a);
    }
    *(Sub8004DE88 *)&a->prev = old;
    if ((u16)a->unk3A != 0) {
        EObj8008D0C4 *e;

        p1 = a->unk8;
        p1.unk2 -= a->height >> 1;
        p1.unk0 += -0x10 + (func_8002C0F4() & 0x1F);
        p1.unk2 += -0x10 + (func_8002C0F4() & 0x1F);
        p1.unk4 += -0x10 + (func_8002C0F4() & 0x1F);
        if (a->height > a->width) {
            r = a->height;
        } else {
            r = a->width;
        }
        e = func_8008D008(0, (s32)&p1, (func_8002C0F4() & 3) | 0x11C, r, 0, &D_8003EA48, &D_80098E36, &D_80092480,
                          &D_80092480);
        e->h.life = 0;
        e->unkC4 = 0x58;
        a->unk3A--;
    }
    if ((u16)a->unk3C != 0) {
        EObj8008D0C4 *e;

        p2 = a->unk8;
        hit = (Hit8007E6A8){0x17, (u16)a->unk3E, 0, 0};
        p2.unk2 -= a->height >> 1;
        p2.unk0 += -0x10 + (func_8002C0F4() & 0x1F);
        p2.unk2 += -0x10 + (func_8002C0F4() & 0x1F);
        p2.unk4 += -0x10 + (func_8002C0F4() & 0x1F);
        if (a->height > a->width) {
            r2 = a->height;
        } else {
            r2 = a->width;
        }
        e = func_8008D008(0, (s32)&p2, 0x128, r2, r2 >> 3, &D_80092484, &D_80098E36, &D_8009248C, &D_80092490);
        e->h.life = 5;
        e->unkC4 = 0x58;
        func_8008D4B0((s32)a, &a->unk8, 0xA, 0xA, 1, 1);
        n = a->hp - (u16)a->unk3E;
        if (n < 0) {
            a->hp = 0;
        } else {
            a->hp = n;
        }
        if (a->unk64 != NULL) {
            a->unk64(a, &hit, &D_8003EA48, &a->unk8, (u16)a->unk3E);
        }
        a->unk3C--;
    }
}

/* AC1 fdat203 func_80077854 */
void *func_8007DBAC(void) {
    return NULL;
}

/* AC1 fdat202 func_80078ADC: the actor (of the 2 from D_801CF9A8) whose first word is key, or 0. */
s32 func_8007DBB4(key)
s32 key;
{
    s32 *p = (s32 *)D_801CF9A8;
    s32 i = 2;

    do {
        if (*p == key) {
            return (s32)p;
        }
        p += 0x5E;
    } while (--i != 0);
    return 0;
}

/* AC1 fdat202 func_80078B14 (the two-actor block): sets up an actor slot from its spawn record: the record
   marked live with the slot's index, the kind's ActorDef (the block's defs), size, clip, hit points,
   position and angles from the record, everything else cleared. */
void func_8007DBE8(BActor *a, SpawnRec *rec) {
    ActorDef *def;

    def = &D_801CF8F8.defs[rec->def];
    rec->state = 1;
    rec->unk1 = a - D_801CF8F8.actors;
    a->rec = rec;
    a->def = def;
    a->side = 1;
    a->unk38 = 0;
    a->unk16A = a->unk16C = rec->unk1A;
    a->hp = rec->hp;
    a->unk16E = 0;
    a->unk3A = 0;
    a->unk3C = 0;
    ((MotionCh *)&a->unk6C)->unk6 = def->width;
    a->width = ((MotionCh *)&a->unk6C)->unk6;
    ((MotionCh *)&a->unk6C)->unk8 = def->height;
    a->height = ((MotionCh *)&a->unk6C)->unk8;
    a->unk1E = def->unk4;
    ((MotionCh *)&a->unk6C)->clip = def->clip;
    a->unk32 = (rec->flags >> 4) & 2;
    a->unk8.unk0 = rec->x;
    a->unk8.unk2 = rec->y - 1;
    a->unk8.unk4 = rec->z;
    a->unk8.unk6 = rec->def;
    a->unk104 = rec->unk22;
    *(SVECTOR *)&a->unk10 = rec->rot;
    a->unk2E = 0x7FFF;
    a->link = NULL;
    ((MotionCh *)&a->unk6C)->mode = 0;
    ((MotionCh *)&a->unk6C)->frame = 0;
    ((MotionCh *)&a->unk6C)->unk1 = 0xFF;
    ((MotionCh *)&a->unk6C)->unk4[0] = 4;
    a->unk2C = a->unk8.unk2;
    a->unk30 = a->unk10.unk6;
    ((MotionCh *)&a->unk6C)->unk12 = D_8003EA48;
    ((MotionCh *)&a->unk6C)->unk12.pad = -1;
    ((MotionCh *)&a->unk6C)->aux = 0;
    a->model = NULL;
    a->unk150 = 0;
    a->unk164 = 0;
    a->unk47 = 0;
    a->unk48 = 0;
    a->unk49 = 0xFF;
    a->unk46 = 0;
    a->unk45 = 0;
    a->mode = 0;
    a->unk54 = 0;
    a->unk58 = NULL;
    a->unk5C = NULL;
    a->unk60 = NULL;
    a->unk64 = NULL;
    a->unk42 = 0;
}

/* AC1 fdat202 func_80078CFC (this program's free-slot search is a stub returning NULL, so it takes no
   argument) */
void func_8007DDD4(u8 *arg0) {
    BActor *obj;

    if (arg0 >= D_801CFA00) {
        obj = func_8007DBAC();
        if (obj != NULL) {
            func_8007DBE8(obj, arg0);
            obj->unk8.unk6[D_80098E24->unk20]((Obj80078CFC *)obj);
        }
    }
}

/* AC1 fdat202 func_80078D78: retires an actor: its record keeps its hit points, position and angles
   (unless flagged not to), its model is freed and the slot is cleared. */
void func_8007DE50(s32 arg0, s32 arg1) {
    BActor *a = (BActor *)arg0;
    SpawnRec *r = (SpawnRec *)arg1;

    r->state = 0;
    if (!(r->flags & 0x10)) {
        r->hp = a->hp;
        r->x = a->unk8.unk0;
        r->y = a->unk8.unk2;
        r->z = a->unk8.unk4;
        *(Sub8004DE88 *)&r->rot = a->unk10;
    }
    if (a->model != NULL) {
        func_8005B5DC(a->model);
    }
    a->rec = NULL;
}

/* AC1 fdat202 func_80078E1C (reworked): removes an actor: its record's unk1A / 200 is added to the
   score word if it counts, its kind's remove handler runs, and the record is marked removed unless it
   keeps nothing. */
void func_8007DEEC(BActor *a) {
    SpawnRec *r = a->rec;

    if (a->unk36 & 2) {
        D_8003EC48[3] += (u16)(r->unk1A / 200);
    }
    ((ActorOps *)D_80098E24)->remove(a);
    func_8007DE50((s32)a, (s32)r);
    if (!(r->flags & 0x10)) {
        r->state = 3;
    }
}

/* AC1 fdat202 func_80078EC8 */
void func_8007DF94(s32 arg0) {
    s32 temp;

    temp = func_8007DBB4();
    if (temp != 0) {
        func_8007DE50(temp, arg0);
    }
}

/* The player's aim pitch: both aim keys centre it (and hold it 10 frames); one speeds unk21A
   by 8 up to 48 that way, else unk21A eases back to 0 by 16; unk218 turns by it within +-0x300. */
void func_8007DFC8(void) {
    s32 m = D_8003EAA0->unk2A4 | D_8003EAA0->unk2A0;

    if ((D_8003EAA0->unk4 & m) != (D_8003EAA0->unk6 & m)) {
        D_8003EAA0->unk21C = 0;
    }
    if (D_8003EAA0->unk21C == 0) {
        if ((D_8003EAA0->unk4 & (D_8003EAA0->unk2A4 | D_8003EAA0->unk2A0)) == (D_8003EAA0->unk2A4 | D_8003EAA0->unk2A0)) {
            D_8003EAA0->unk21A = 0;
            D_8003EAA0->unk218 = 0;
            D_8003EAA0->unk21C = 10;
            return;
        }
        if (D_8003EAA0->unk4 & D_8003EAA0->unk2A4) {
            D_8003EAA0->unk21A += 8;
            if (D_8003EAA0->unk21A > 0x30) {
                D_8003EAA0->unk21A = 0x30;
            }
        } else if (D_8003EAA0->unk4 & D_8003EAA0->unk2A0) {
            D_8003EAA0->unk21A -= 8;
            if (D_8003EAA0->unk21A < -0x30) {
                D_8003EAA0->unk21A = -0x30;
            }
        } else if (D_8003EAA0->unk21A > 0) {
            D_8003EAA0->unk21A -= 0x10;
            if (D_8003EAA0->unk21A < 0) {
                D_8003EAA0->unk21A = 0;
            }
        } else if (D_8003EAA0->unk21A < 0) {
            D_8003EAA0->unk21A += 0x10;
            if (D_8003EAA0->unk21A > 0) {
                D_8003EAA0->unk21A = 0;
            }
        }
        D_8003EAA0->unk218 += D_8003EAA0->unk21A;
        if (D_8003EAA0->unk218 > 0x300) {
            D_8003EAA0->unk218 = 0x300;
            D_8003EAA0->unk21A = 0;
        } else if (D_8003EAA0->unk218 < -0x300) {
            D_8003EAA0->unk218 = -0x300;
            D_8003EAA0->unk21A = 0;
        }
    } else {
        D_8003EAA0->unk21C--;
    }
}

/* Counts the rounds while neither player has flag bit 20: by the mode for the state byte, mode 0 resets the
   count at 3, mode 1 jumps 2 to 3 and resets at 5, mode 2 resets at 2. */
void func_8007E160(void) {
    Sub80045198 *p = &D_80045198;
    s32 n;

    if ((p->unk250 >> 20) & 1) {
        return;
    }
    if ((p->unk5F0 >> 20) & 1) {
        return;
    }
    n = ++D_801D1CDC;
    switch (D_80092494[D_80098E20.unk0]) {
    case 0:
        if (n >= 3) {
            D_801D1CDC = 0;
        }
        break;
    case 1:
        if (n == 2) {
            D_801D1CDC = 3;
        } else if (n >= 5) {
            D_801D1CDC = 0;
        }
        break;
    case 2:
        if (n == 2) {
            D_801D1CDC = 0;
        }
        break;
    }
}

/* Starts a pad recording (D_801D1CB8 into 0x801FB000, any other into 0x801F8000); with D_8003EA92 clear
   the recorder waits for its first word. */
void func_8007E230(BRec *r) {
    if (r == &D_801D1CB8) {
        D_801D1CB8.base = (u8 *)0x801FB000;
    } else {
        r->base = (u8 *)0x801F8000;
    }
    D_801D1CDC = 0;
    D_801D1CD8 = 0;
    r->val = 0;
    r->count = 0;
    D_801CF8F0 = 1;
    r->cur = r->base;
    if (D_8003EA92 == 0) {
        r->count = -1;
    }
}

/* Ends a pad recording: the last word and its repeats, then 0xFF 0xFF 0. */
void func_8007E2A0(BRec *r) {
    u8 *p = r->cur;

    if (p < r->base + 0x3000) {
        p[0] = r->val;
        r->cur = p + 1;
        p[1] = r->val >> 8;
        r->cur = p + 2;
        p[2] = r->count;
        r->cur = p + 3;
        if (r->cur < r->base + 0x3000) {
            p[3] = 0xFF;
            r->cur = p + 4;
            p[4] = 0xFF;
            r->cur = p + 5;
            p[5] = 0;
            r->cur = p + 6;
        }
    }
}

/* Records pad word v: counts its repeats up to 0xFF, else writes out the word before (low,
   high, repeats) and starts counting v. */
void func_8007E32C(BRec *r, s32 v) {
    u8 *p;

    if (r->count == -1) {
        r->val = v;
        r->count = 0;
        return;
    }
    if (r->val != v || r->count >= 0xFF) {
        p = r->cur;
        if (p < r->base + 0x3000) {
            p[0] = r->val;
            r->cur = p + 1;
            p[1] = r->val >> 8;
            r->cur = p + 2;
            p[2] = r->count;
            r->cur = p + 3;
        }
        r->val = v;
        r->count = 0;
        return;
    }
    r->count++;
}

/* Plays a pad recording back: the word for this frame; at the end (or the buffer's) both players get
   flags 0x30 and the state countdown unk10 starts at 30. */
s32 func_8007E3B8(BRec *r) {
    if (r->count == 0) {
        if (r->cur >= r->base + 0x2F00) {
            D_8003EA92 = 2;
        end:
            r->val = 0;
            D_80098E20.unk10 = 0x1E;
            D_80045198.unk8 |= 0x30;
            D_80045198.unk3A8 |= 0x30;
        } else {
            r->val = *r->cur++;
            r->val |= *r->cur++ << 8;
            if (r->val == 0xFFFF) {
                goto end;
            }
            r->count = *r->cur++;
        }
    } else {
        r->count--;
    }
    return r->val;
}

/* Once the countdown unk10 has run out (or was not running), restarts it at 30 and sets bits 4-5 of
   both players' flags. */
void func_8007E47C(void) {
    if ((u16)(D_80098E20.unk10 - 1) >= 0x1E) {
        D_80098E20.unk10 = 0x1E;
        D_80045198.unk8 |= 0x30;
        D_80045198.unk3A8 |= 0x30;
    }
}

/* AC1 fdat203 func_80077E10 (MOA's 16-bit pads): a frame of the link game's pad swap: each machine's pad
   goes out with 'R', 'C' and a checksum of both pads and the frame count (byte 1), the other's comes in;
   a mismatched checksum (0x100) or byte 6 (0x200) flags the program block (and starts its 80-frame
   count); without the link (or when the swap fails, 0x300) both pads read 0. Then each block's unk4 is
   its pad (0 under the block's bit 10) and unk6 last frame's. Byte 6 is the pad's high half (0, as a
   register: retail's `addu v0, zero, zero`). */
void func_8007E4C8(void) {
    Sub80045198 *p1;
    Sub80045198 *p2;
    Sub800A0DB0 *s;
    u16 pad;

    if (D_80090F90 != 0) {
        goto off;
    }
    pad = func_8001767C();
    if (func_80051F3C() == 0) {
        goto fail;
    }
    if (D_80043C70.rx.b[1] != D_80043C70.tx.b[1]) {
        s = &D_80098E20;
        s->unkC |= 0x100;
        if (s->unk10 == 0) {
            s->unk10 = 0x50;
        }
    }
    if (D_80043C70.rx.b[6] != D_80043C70.tx.b[6]) {
        s = &D_80098E20;
        s->unkC |= 0x200;
        if (s->unk10 == 0) {
            s->unk10 = 0x50;
        }
    }
    p1 = D_8003EAA4;
    p1->unk2 = p1->unk0;
    p1->unk0 = D_80043C70.tx.h[1];
    p2 = D_8003EAA8;
    p2->unk2 = p2->unk0;
    p2->unk0 = D_80043C70.rx.h[1];
    D_80043C70.tx.h[1] = pad;
    D_80043C70.tx.b[0] = 'R';
    D_80043C70.tx.b[7] = 'C';
    D_80043C70.tx.b[6] = pad >> 16;
    D_80043C70.tx.b[1] = D_8009247C + p1->unk4 + (p1->unk4 >> 8) + p2->unk4 + (p2->unk4 >> 8);
    D_80043C70.rx.b[0] = D_80043C70.rx.b[7] = 0;
    func_8002B4F4(D_80043C70.unk39C, D_80043C70.rx.b, 8);
    D_80090F8C = func_80016710();
    func_8002B504(D_80043C70.unk3A0, D_80043C70.tx.b, 8);
    if (D_80090F90 == 0) {
        goto done;
    }
fail:
    s = &D_80098E20;
    s->unkC |= 0x300;
    if (s->unk10 == 0) {
        s->unk10 = 0x50;
    }
off:
    D_8003EAA4->unk4 = D_8003EAA8->unk4 = 0;
done:
    D_8003EAA4->unk6 = D_8003EAA4->unk4;
    D_8003EAA8->unk6 = D_8003EAA8->unk4;
    if (!(D_80098E20.unkC & 0x400)) {
        D_8003EAA4->unk4 = D_8003EAA4->unk0;
        D_8003EAA8->unk4 = D_8003EAA8->unk0;
    } else {
        D_8003EAA8->unk4 = 0;
        D_8003EAA4->unk4 = 0;
    }
    D_8009247C++;
}

/* The link game's frame of input and actors: the pad swap (func_8007E4C8); while linked, either the pads are
   recorded (func_8007D29C, then each pad but bits 0 and 3 into its recorder) or, on a replay (D_8003EA92), played
   back (a fresh press of bit 15 steps the round counter, bit 12 from round 2 toggles D_801CF8F0, a release of
   bit 14 on either pad ends it, func_8007E47C); then for each player its block's input (func_8007DFC8), its
   actor's unk5C callback and tick. */
void func_8007E714(void) {
    BActor *a;

    func_8007E4C8();
    if (D_80090F90 == 0) {
        if (D_8003EA92 == 0) {
            func_8007D29C();
            if (!(D_80098E20.unkC & 0x400)) {
                func_8007E32C(&D_801D1CB8, D_8003EAA4->unk4 & ~9);
                func_8007E32C(&D_801D1CB8 + 1, D_8003EAA8->unk4 & ~9);
            }
        } else {
            if (*(s32 *)D_8003EAA4 == 0x8000) {
                func_8007E160();
            }
            if (D_801D1CDC >= 2 && *(s32 *)D_8003EAA4 == 0x1000) {
                D_801CF8F0 ^= 1;
            }
            if (*(s32 *)D_8003EAA4 == 0x40000000 || *(s32 *)D_8003EAA8 == 0x40000000) {
                func_8007E47C();
            }
            if (!(D_80098E20.unkC & 0x400)) {
                D_8003EAA4->unk4 = func_8007E3B8(&D_801D1CB8);
                D_8003EAA8->unk4 = func_8007E3B8(&D_801D1CB8 + 1);
            }
        }
    }
    D_8003EAA0 = &D_80045198;
    func_8007DFC8();
    a = D_8003EAA0->unk398;
    if (a->unk5C != NULL) {
        ((void (*)(BActor *, s32))a->unk5C)(a, 0);
    }
    if (a->rec != NULL) {
        func_8007D830(a, 0);
    }
    D_8003EAA0 = (Sub80045198 *)((u8 *)&D_80045198 + 0x3A0);
    func_8007DFC8();
    a = D_8003EAA0->unk398;
    if (a->unk5C != NULL) {
        ((void (*)(BActor *, s32))a->unk5C)(a, 0);
    }
    if (a->rec != NULL) {
        func_8007D830(a, 1);
    }
}

void func_8007E960(void) {
    func_8007E714();
    D_801CF8F8_s.unk23AC++;
}

/* AC1 fdat203 func_800781F0 */
void func_8007E998(void) {
    u16 r;

    if (D_8003EAA0 == D_8003EAA4) {
        r = D_8003EAA0->unk28A;
        func_8008840C(D_8003EAA0->unk286, D_8003EAA0->unk288, r, r * r, D_8003EAA0->unk28C,
                      D_8003EAA0->unk2AA, D_8003EAA0->unk2AB, (s32)&D_8003EAA0->unk2BE);
    }
}

/* The player's turn rate unk1A: the pad's turn masks (unk292, unk294) speed it up by step,
   else it eases back to 0; it stays within max, then unk10 turns by unk18/unk1A. */
void func_8007EA00(BActor *a, s32 step, s32 max) {
    if (D_8003EAA0->unk4 & D_8003EAA0->unk292) {
        a->unk1A += step;
    } else if (D_8003EAA0->unk4 & D_8003EAA0->unk294) {
        a->unk1A -= step;
    } else if (a->unk1A > 0) {
        if (step < a->unk1A) {
            a->unk1A -= step;
        } else {
            a->unk1A = 0;
        }
    } else if (a->unk1A >= -step) {
        a->unk1A = 0;
    } else {
        a->unk1A += step;
    }
    if (a->unk1A > max) {
        a->unk1A = max;
    }
    if (a->unk1A < -max) {
        a->unk1A = -max;
    }
    a->unk10.unk0 += a->unk18;
    a->unk10.unk2 += a->unk1A;
}

/* AC1 fdat202 func_80079888 */
void func_8007EAE0(BActor *arg0) {
    func_80055048(&arg0->unk6C, &arg0->unk8);
    func_80054EEC(&arg0->unk6C);
    if (--arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
}

/* AC1 fdat202 func_80079888 */
void func_8007EB58(BActor *arg0) {
    func_80055048(&arg0->unk6C, &arg0->unk8);
    func_80054F4C(&arg0->unk6C);
    if (--arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
}

/* AC1 fdat203 func_8007843C */
void func_8007EBD0(BActor *a) {
    func_8007EA00(a, D_8003EAA0->unk20C, D_8003EAA0->unk20E);
    if (a->unk2E <= a->unk8.unk2 && a->unk2E >= a->unk8.unk2 - a->height) {
        if (((MotionCh *)&a->unk6C)->mode == 0x16) {
            if (((MotionCh *)&a->unk6C)->frame == 6) {
                func_8007D0E8((Obj8007618C *)a, 0x64, 5, 0x12C, 0x2BC, 0x64, 0x12C, 0x40);
            }
        } else if (((MotionCh *)&a->unk6C)->frame == D_8003EAA0->unk44->unk4 + 1) {
            func_8007CED4(a, D_8003EAA0->parts[0][0], D_8003EAA0->parts[0][1], 0,
                          0x50, 0xC8, 0x41, NULL);
        } else if (((MotionCh *)&a->unk6C)->frame == D_8003EAA0->unk44->unk0 + 1) {
            func_8007CED4(a, D_8003EAA0->parts[1][0], D_8003EAA0->parts[1][1], 0,
                          0x50, 0xC8, 0x41, NULL);
        }
    }
    if (func_800552B0(&a->unk6C, &a->unk8) == 0) {
        if (a->unk58 != NULL) {
            a->unk58(a, a->mode);
        }
    }
}

/* AC1 fdat203 func_800785AC: damps the turn rates unkD4 and unkD8 toward 0 by the player's unk25E. */
void func_8007ED40(BActor *arg0) {
    s32 unused[2];
    s16 v;
    s16 v2;

    v = arg0->unkD4;
    if (v > 0) {
        if (D_8003EAA0->unk25E < v) {
            arg0->unkD4 = v - D_8003EAA0->unk25E;
        } else {
            arg0->unkD4 = 0;
        }
    } else if (v < -D_8003EAA0->unk25E) {
        arg0->unkD4 = v + D_8003EAA0->unk25E;
    } else {
        arg0->unkD4 = 0;
    }
    v2 = arg0->unkD8;
    if (v2 > 0) {
        if (D_8003EAA0->unk25E < v2) {
            arg0->unkD8 = v2 - D_8003EAA0->unk25E;
        } else {
            arg0->unkD8 = 0;
        }
    } else if (v2 < -D_8003EAA0->unk25E) {
        arg0->unkD8 = v2 + D_8003EAA0->unk25E;
    } else {
        arg0->unkD8 = 0;
    }
}

/* AC1 fdat202 func_80076134 */
void func_8007EE40(BActor *arg0) {
    if (func_80055358(&arg0->unk6C, &arg0->unk8, &arg0->unk10) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
}

/* AC1 fdat203 func_800786E0 */
void func_8007EE94(BActor *arg0) {
    func_8007EA00(arg0, D_8003EAA0->unk20C, D_8003EAA0->unk20E);
    if (func_80055308(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
}

/* AC1 fdat203 func_800786E0 */
void func_8007EEF8(BActor *arg0) {
    func_8007EA00(arg0, D_8003EAA0->unk20C, D_8003EAA0->unk20E);
    if (func_80055308(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
}

/* AC1 fdat203 func_800787B0 */
void func_8007EF5C(BActor *arg0) {
    if (--arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
    arg0->unkD4 += arg0->unkD6;
    if (arg0->unkD4 > D_8003EAA0->unk20E) {
        arg0->unkD4 = D_8003EAA0->unk20E;
    }
    arg0->unk10.unk2 += arg0->unkD4;
    func_80052EE4(D_8003EAA0->unk44->unk11, (u8 *)D_801D1CA0 + 0x1200, &arg0->unk8, 0x28, 0x1F40, 0x2710, 0);
}

void func_8007F02C(BActor *o) {
    func_80054F4C(&o->unk6C);
    func_8007EF5C(o);
}

/* AC1 fdat203 func_800788C0 */
void func_8007F05C(BActor *arg0) {
    if (--arg0->unk6C.unk2 == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
    arg0->unkD4 += arg0->unkD6;
    if (arg0->unkD4 < -D_8003EAA0->unk20E) {
        arg0->unkD4 = -D_8003EAA0->unk20E;
    }
    arg0->unk10.unk2 += arg0->unkD4;
    func_80052EE4(D_8003EAA0->unk44->unk11, (u8 *)D_801D1CA0 + 0x1200, &arg0->unk8, 0x28, 0x1F40, 0x2710, 0);
}

void func_8007F130(BActor *o) {
    func_80054F4C(&o->unk6C);
    func_8007F05C(o);
}

/* The player's turn step: the turn (a sound while a turn key is held), unkD4/unkD8 damped by
   an eighth (0 within 0x200), the motion; unk58 when it ends. */
void func_8007F160(BActor *a) {
    s32 v;
    s16 x;
    s16 y;

    func_8007EA00(a, D_8003EAA0->unk210, D_8003EAA0->unk212);
    if (D_8003EAA0->unk4 & (D_8003EAA0->unk292 | D_8003EAA0->unk294)) {
        func_80052EE4(D_8003EAA0->unk44->unk11, (u8 *)D_801D1CA0 + 0x1200, &a->unk8, 0x28, 0x1F40, 0x2710, 0);
    }
    x = a->unkD4;
    v = x;
    if (v < 0) {
        v = -v;
    }
    a->unkD6 = 0;
    if (v <= 0x200) {
        a->unkD4 = 0;
    } else {
        a->unkD4 = x - (x >> 3);
    }
    y = a->unkD8;
    v = y;
    if (v < 0) {
        v = -v;
    }
    if (v <= 0x200) {
        a->unkD8 = 0;
    } else {
        a->unkD8 = y - (y >> 3);
    }

    if (func_80055308(&a->unk6C, &a->unk8) == 0) {
        if (a->unk58 != NULL) {
            a->unk58(a, a->mode);
        }
    }
}

void func_8007F294(u8 *arg0) {
    Sub80045198 *p = D_8003EAA0;

    *(u16 *)(arg0 + 0x150) &= 0xFFF0;
    *(s32 *)(arg0 + 0x164) &= ~p->unk2BC;
}

/* AC1 fdat203 func_80078B38 */
void func_8007F2C0(u8 *a) {
    Sub80045198 *pl = D_8003EAA0;
    u32 bits = *(u32 *)(a + 0x164);
    u16 mask;

    *(u16 *)(a + 0x150) |= 0xF;
    mask = pl->unk2BC;
    if (bits & mask) {
        *(u32 *)(a + 0x164) = bits & ~mask;
        a[0x152] = 0x3C;
        a[0x153] = 0x28;
        a[0x154] = 0x14;
    } else {
        *(u32 *)(a + 0x164) = bits | mask;
        a[0x152] = 0xB4;
        a[0x153] = 0xA0;
        a[0x154] = 0x8C;
    }
}

void func_8007F334(u8 *arg0) {
    *(s32 *)(arg0 + 0x164) ^= 1 << D_8003EAA0->unk2A9;
}

void func_8007F358(u8 *arg0) {
    *(s32 *)(arg0 + 0x164) &= ~(1 << D_8003EAA0->unk2A9);
}

void func_8007F384(u8 *arg0, u8 *arg1) {
    *(s32 *)(arg0 + 0x164) |= 1 << arg1[3];
}

void func_8007F3A0(u8 *arg0, u8 *arg1) {
    *(s32 *)(arg0 + 0x164) ^= 1 << arg1[3];
}

void func_8007F3BC(u8 *arg0, u8 *arg1) {
    *(s32 *)(arg0 + 0x164) &= ~(1 << arg1[3]);
}

void func_8007F3DC(u8 *arg0, u8 *arg1) {
    *(s32 *)(arg0 + 0x164) ^= 1 << arg1[6];
}

void func_8007F3F8(u8 *arg0, u8 *arg1) {
    *(s32 *)(arg0 + 0x164) &= ~(1 << arg1[6]);
}

/* AC1 fdat202 func_8007A19C */
void func_8007F418(BActor *arg0) {
    if (!(arg0->unk150 & 0xF)) {
        func_800530D4(1, &arg0->unk8, 0x50, -0x50);
        return;
    }
    func_80052EE4(0xB, D_801D1CA0->unk1000, &arg0->unk8, 0x50, 0x1F40, 0x2710, -0x30);
}

/* AC1 fdat202 func_8007A218: enters motion mode 0x12 (mode -1: keep the mode, step 1): a launch from the
   actor's velocity (unkD4 / 64, lifted by half its horizontal length). */
void func_8007F494(BActor *a, s32 mode, s32 arg2) {
    SVECTOR v;
    SVECTOR w;
    SVECTOR u;
    s32 r;

    func_8007B0F4(a, 0x12, arg2);
    if (mode != -1) {
        func_80054C40(&a->unk6C, mode, 1, 0);
    } else {
        ((MotionCh *)&a->unk6C)->val = 1;
    }
    v.vx = a->unkD4 >> 6;
    v.vy = a->unkD6 >> 6;
    v.vz = a->unkD8 >> 6;
    v.vy += func_80028E74(v.vx * v.vx + v.vz * v.vz) >> 1;
    r = func_80054338(&v, &w, a->width >> 1, a->height >> 1, ((MotionCh *)&a->unk6C)->unk4[0]);
    func_800794E0(a, &a->unk8, (Sub8004DE88 *)&u, (Sub8004DE88 *)&w);
    func_800542CC((MotionCh *)&a->unk6C, r, &w);
}

/* AC1 fdat202 func_8007A334 */
void func_8007F5AC(s32 owner, SVECTOR *seg, s16 *arg2) {
    SVECTOR d;
    SVECTOR hit;
    s32 v[6];
    s32 spec[1];
    s32 g;
    Target *t;
    Area *o;
    s32 k;

    k = 10;
    spec[0] = 0xFA581C4A;
    d.vx = seg[1].vx - seg[0].vx;
    d.vy = seg[1].vy - seg[0].vy;
    d.vz = seg[1].vz - seg[0].vz;
    g = func_80072768(owner, (s32)seg, (s32)&d, (Sub8004DE88 *)&hit);
    if (g != 0) {
        func_80089554(owner, g, arg2, &d.vx, (Sub8004DE88 *)&hit);
        func_8008D4B0(g, (Sub8004DE88 *)&hit, 0x14, 0x14, k, 1);
        func_8008CB04(0, &hit, 0x1F4, 6, spec);
    }
    v[0] = seg[0].vx;
    v[1] = seg[0].vy;
    v[2] = seg[0].vz;
    v[3] = seg[1].vx;
    v[4] = seg[1].vy;
    v[5] = seg[1].vz;
    t = func_80075838(v, (Sub8004DE88 *)&hit, 7);
    if (t == NULL) {
        return;
    }
    o = t->unk4;
    if ((o->flags >> 17) & 1) {
        func_8008D4B0(g, (Sub8004DE88 *)&hit, 0x14, 0x14, k, 1);
        func_8008CB04(0, &hit, 0x1F4, 6, spec);
    }
    func_80089554(owner, (s32)o, arg2, &d.vx, (Sub8004DE88 *)&hit);
}

/* AC1 fdat203 func_80078FE4: the blade's sweep: the segment between two parts now and its midpoint with
   last frame's, each tested (func_8007F5AC); the segment is kept for the next frame. */
void func_8007F76C(BActor *a, s16 *arg1) {
    SVECTOR seg[2];
    SVECTOR mid[2];

    if (((s32 (*)())func_8007911C)(a, seg, D_8003EAA0->unk2A8,
                                   D_8003EAA0->unk2A9, 2, 0, 1) != 0) {
        mid[0].vx = (D_8003EAA0->seg[0].vx + seg[0].vx) >> 1;
        mid[0].vy = (D_8003EAA0->seg[0].vy + seg[0].vy) >> 1;
        mid[0].vz = (D_8003EAA0->seg[0].vz + seg[0].vz) >> 1;
        mid[1].vx = (D_8003EAA0->seg[1].vx + seg[1].vx) >> 1;
        mid[1].vy = (D_8003EAA0->seg[1].vy + seg[1].vy) >> 1;
        mid[1].vz = (D_8003EAA0->seg[1].vz + seg[1].vz) >> 1;
        func_8007F5AC((s32)a, mid, arg1);
        func_8007F5AC((s32)a, seg, arg1);
        D_8003EAA0->seg[0] = seg[0];
        D_8003EAA0->seg[1] = seg[1];
    }
}

void func_8007F8C8(BActor *a) {
    SVECTOR dir[3];
    BActor *t;
    s32 ang;
    s32 i;

    t = (BActor *)((Marker *)&D_8003EAA0->unk7C)->target;
    if (t != NULL) {
        a->unk10.unk2 = func_800136E0(a->unk10.unk2, (s16)-func_8002A4B4(t->unk8.unk0 - a->unk8.unk0,
                                                                          t->unk8.unk4 - a->unk8.unk4),
                                      (s16)D_8003EAA0->unk20E);
    }
    if (((MotionCh *)&a->unk6C)->frame == 0) {
        D_8003EAA0->_pad40[0] = 1;
    }
    if (((MotionCh *)&a->unk6C)->frame >= 3 && ((MotionCh *)&a->unk6C)->frame < 0xC) {
        func_8007F418(a);
        func_8007F2C0((u8 *)a);
    } else {
        func_8007F294((u8 *)a);
    }
    if ((u16)((MotionCh *)&a->unk6C)->frame < 0x15) {
        if (((MotionCh *)&a->unk6C)->frame == 8) {
            func_800530D4(0xF, &a->unk8, 0x78, 0);
        }
        if (D_8003EAA0->unk283 != 4) {
            func_8007F334((u8 *)a);
        }
    } else {
        func_8007F358((u8 *)a);
    }
    if (((MotionCh *)&a->unk6C)->frame >= 7 && ((MotionCh *)&a->unk6C)->frame < 0xC) {
        if (D_8003EAA0->unk283 != 4) {
            func_8007F76C(a, (s16 *)&D_8003EAA0->blade);
            if (((u8 *)&D_8003EAA0->unk250)[3] == 0 || !(D_8003EAA0->unk4 & D_8003EAA0->unk298)) {
                goto tail;
            }
        }
        if (D_8003EAA0->_pad40[0] == 1) {
            ang = a->unk10.unk2;
            func_80014AE8(ang, &dir[1]);
            switch (D_8003EAA0->unk283) {
            case 0: {
                Vec3s c = {7, 0x400, 0x10};

                dir[1].pad = 0;
                func_8008F9B0((s32)a, D_8003EAA0->seg, &dir[1], &c, 0xE10, 7, 0x31, &a->unk10, 0);
                break;
            }
            case 1: {
                Vec3s c = {7, 0x700, 0x10};

                dir[1].pad = 1;
                func_8008F9B0((s32)a, D_8003EAA0->seg, &dir[1], &c, 0xE10, 7, 0x31, &a->unk10, 0);
                break;
            }
            case 2: {
                Vec3s c = {7, 0x400, 0x10};

                func_80014AE8(ang - 0x80, &dir[0]);
                func_80014AE8(ang + 0x80, &dir[2]);
                i = 2;
                do {
                    dir[i].pad = 2;
                    func_8008F9B0((s32)a, D_8003EAA0->seg, &dir[i], &c, 0xE10, 7, 0x31, &a->unk10, 0);
                    i--;
                } while (i != -1);
                break;
            }
            case 3: {
                Vec3s c = {7, 0x1400, 0x20};

                dir[1].pad = 3;
                func_8008F9B0((s32)a, D_8003EAA0->seg, &dir[1], &c, 0x2710, 6, 0x31, &a->unk10, 0);
                break;
            }
            case 4:
                dir[1].pad = 4;
                func_8008F9B0((s32)a, D_8003EAA0->seg, &dir[1], &D_8003EAA0->blade, 0xE10, 0xB, 0x31, &a->unk10, 0);
                break;
            }
            D_8003EAA0->_pad40[0] = 0;
        }
    } else if (((MotionCh *)&a->unk6C)->frame == 6) {
        ((s32 (*)())func_8007911C)(a, D_8003EAA0->seg, D_8003EAA0->unk2A8, D_8003EAA0->unk2A9, 2, 0, 1);
    } else if (((MotionCh *)&a->unk6C)->frame >= 0xC && a->mode != 0) {
        ((MotionCh *)&a->unk6C)->unk2 = 1;
        a->unk36 &= ~0x10;
        func_80080E04();
        func_8007F358((u8 *)a);
    }
tail:
    if (((MotionCh *)&a->unk6C)->frame >= 0xC) {
        *(SVECTOR *)&a->unkD4 = D_8003EA48;
    } else if (((MotionCh *)&a->unk6C)->frame >= 7 && !(D_8003EAA0->unk4 & D_8003EAA0->unk28E)) {
        func_80014790(&a->unkD4, 0x500, 0x1E00, &a->unkD4);
    }
    if (func_80055308(&a->unk6C, &a->unk8) == 0) {
        if (a->unk58 != NULL) {
            a->unk58(a, a->mode);
        }
    }
}

JTBL_PAD();

/* AC1 fdat203 func_80079624: func_8007F76C's sweep held level at the actor's middle and twice as long. */
void func_8007FE40(BActor *a, s16 *arg1) {
    SVECTOR seg[2];
    SVECTOR mid[2];

    if (((s32 (*)())func_8007911C)(a, seg, D_8003EAA0->unk2A8,
                                   D_8003EAA0->unk2A9, 2, 0, 1) != 0) {
        seg[0].vy = seg[1].vy = a->unk8.unk2 - (a->height >> 1);
        seg[1].vx = seg[0].vx + ((seg[1].vx - seg[0].vx) << 1);
        seg[1].vz = seg[0].vz + ((seg[1].vz - seg[0].vz) << 1);
        mid[0].vx = (D_8003EAA0->seg[0].vx + seg[0].vx) >> 1;
        mid[0].vy = (D_8003EAA0->seg[0].vy + seg[0].vy) >> 1;
        mid[0].vz = (D_8003EAA0->seg[0].vz + seg[0].vz) >> 1;
        mid[1].vx = (D_8003EAA0->seg[1].vx + seg[1].vx) >> 1;
        mid[1].vy = (D_8003EAA0->seg[1].vy + seg[1].vy) >> 1;
        mid[1].vz = (D_8003EAA0->seg[1].vz + seg[1].vz) >> 1;
        func_8007F5AC((s32)a, mid, arg1);
        func_8007F5AC((s32)a, seg, arg1);
        D_8003EAA0->seg[0] = seg[0];
        D_8003EAA0->seg[1] = seg[1];
    }
}

/* AC1 fdat204 func_80079480: the blade's lunge: toward the target of marker 0 (led by func_800155DC, turned
   to it, the velocity capped at unk206), else the boost or a fall; the blade's sweep on frames 6-7 (an arm
   of kind 4 throws a wave on frame 6 instead), the segment noted on frame 5. */
void func_8007FFE4(BActor *a) {
    SVECTOR v;
    SVECTOR from;
    SVECTOR to;
    SVECTOR del;
    SVECTOR out;
    Vec3s blade;
    Vec3s blade2;
    SVECTOR unused; /* retail keeps these bytes and never touches them */
    SVECTOR v2;
    SVECTOR unused2;
    BActor *t;
    s32 ang;
    s32 r;
    s32 d;
    s32 k;
    s32 e;

    t = (BActor *)((Marker *)&D_8003EAA0->unk7C)->target;
    func_8007D164((Obj8007618C *)a, 0x190, 0xA0, 0x1F4);
    if (t != NULL) {
        from.vx = a->unk8.unk0;
        from.vy = a->unk8.unk2 - (a->height >> 1);
        from.vz = a->unk8.unk4;
        to.vx = t->unk8.unk0;
        to.vy = t->unk8.unk2 - (t->height >> 1);
        to.vz = t->unk8.unk4;
        del.vx = to.vx - ((Marker *)&D_8003EAA0->unk7C)->pos.vx;
        del.vy = to.vy - ((Marker *)&D_8003EAA0->unk7C)->pos.vy;
        del.vz = to.vz - ((Marker *)&D_8003EAA0->unk7C)->pos.vz;
        func_800155DC(&from, 0, D_8003EAA0->unk206 >> 6, &to, &del, &out, 0, 5);
        ((Marker *)&D_8003EAA0->unk7C)->pos = to;
        ang = -func_8002A4B4(out.vx - a->unk8.unk0, out.vz - a->unk8.unk4);
        a->unk10.unk2 = func_800136E0(a->unk10.unk2, (s16)ang, (s16)(D_8003EAA0->unk20E << 2));
        func_80014AE8(ang, &v);
        r = a->width + t->width;
        r += r >> 2;
        out.vx -= (v.vx * r) >> 12;
        out.vz -= (v.vz * r) >> 12;
        d = (out.vx - from.vx) << 6;
        if (D_8003EAA0->unk206 < d) {
            a->unkD4 = D_8003EAA0->unk206;
        } else if (d < -D_8003EAA0->unk206) {
            a->unkD4 = -D_8003EAA0->unk206;
        } else {
            a->unkD4 = d;
        }
        e = (out.vz - from.vz) << 6;
        if (D_8003EAA0->unk206 < e) {
            a->unkD8 = D_8003EAA0->unk206;
        } else if (e < -D_8003EAA0->unk206) {
            a->unkD8 = -D_8003EAA0->unk206;
        } else {
            a->unkD8 = e;
        }
        e = (out.vy - from.vy) << 6;
        if (e <= 0x100) {
            if (e < -D_8003EAA0->unk200 * 4) {
                a->unkD6 -= D_8003EAA0->unk200 * 4;
                goto thrust;
            } else {
                a->unkD6 = e;
            }
        } else {
            a->unkD6 += 0x100;
            if (a->unkD6 > 0x2580) {
                a->unkD6 = 0x2580;
            }
            func_8007F294((u8 *)a);
        }
    } else if ((D_8003EAA0->unk4 & D_8003EAA0->unk298) && !(D_8003EAA0->unk18 & 1)) {
        a->unkD6 -= D_8003EAA0->unk200;
    thrust:
        func_8007F418(a);
        func_8007F2C0((u8 *)a);
    } else {
        a->unkD6 += 0x100;
        if (a->unkD6 > 0x2580) {
            a->unkD6 = 0x2580;
        }
        func_8007F294((u8 *)a);
    }
    if (a->unkD6 < -D_8003EAA0->unk202) {
        a->unkD6 = -D_8003EAA0->unk202;
    }
    if ((u16)((MotionCh *)&a->unk6C)->frame < 0xB) {
        if (((MotionCh *)&a->unk6C)->frame == 5) {
            func_800530D4(0xF, &a->unk8, 0x78, 0);
        }
        if (D_8003EAA0->unk283 != 4) {
            func_8007F334((u8 *)a);
        }
    } else {
        func_8007F358((u8 *)a);
    }
    if (((MotionCh *)&a->unk6C)->frame == 6 || ((MotionCh *)&a->unk6C)->frame == 7) {
        k = D_8003EAA0->unk283;
        if (k != 4) {
            blade = D_8003EAA0->blade;
            blade.y = (u16)blade.y * 3;
            func_8007FE40(a, (s16 *)&blade);
        } else if (((MotionCh *)&a->unk6C)->frame == 6) {
            blade2 = D_8003EAA0->blade;
            func_80014AE8(a->unk10.unk2, &v2);
            v2.pad = 4;
            blade2.y = (u16)blade2.y * 3;
            func_8008F9B0((s32)a, D_8003EAA0->seg, &v2, &blade2, 0xE10, 0xB, 0x31, &a->unk10, 0);
        }
    } else if (((MotionCh *)&a->unk6C)->frame == 5) {
        ((s32 (*)())func_8007911C)(a, D_8003EAA0->seg, D_8003EAA0->unk2A8, D_8003EAA0->unk2A9, 2, 0, 1);
        D_8003EAA0->seg[0].vy = D_8003EAA0->seg[1].vy = a->unk8.unk2 - (a->height >> 1);
    }
    if (func_80055308(&a->unk6C, &a->unk8) == 0) {
        if (a->unk58 != NULL) {
            a->unk58(a, a->mode);
        }
    }
}

/* AC1 fdat203 func_80079C94: the walk: thrust effects at two pairs of parts (on the ground) and the
   velocity unkD4/unkD8 pushed along the heading the motion names (0x30-0x37), capped at the top speed;
   0x38 brakes. */
void func_8008053C(BActor *a) {
    SVECTOR v;
    s32 d;
    s32 e;
    s32 k;

    if (a->unk45 != 0x20) {
        a->unk36 &= ~0x10;
    }
    func_8007EA00(a, D_8003EAA0->unk20C, D_8003EAA0->unk20E);
    if (!(D_8003EAA0->unk18 & 1)) {
        func_8007F418(a);
        func_8007F2C0((u8 *)a);
    } else {
        func_8007F294(a);
    }
    if (a->unk2E <= a->unk8.unk2 && a->unk2E >= a->unk8.unk2 - a->height) {
        func_8007CED4(a, D_8003EAA0->parts[0][0], D_8003EAA0->parts[0][1], 0, 0xA0, (func_8002C0F4() & 0x7F) + 0x12C, 0x42,
                      (u8 *)D_801D1CA0 + 0x1F00);
        func_8007CED4(a, D_8003EAA0->parts[1][0], D_8003EAA0->parts[1][1], 0, 0xA0, (func_8002C0F4() & 0x7F) + 0x12C, -1, NULL);
    } else {
        func_8007CF9C(a, D_8003EAA0->parts[0][0], D_8003EAA0->parts[0][1]);
        func_8007CF9C(a, D_8003EAA0->parts[1][0], D_8003EAA0->parts[1][1]);
    }
    switch (a->unk45) {
    case 0x30:
        func_80014AE8(a->unk10.unk2, &v);
    accel:
        a->unkD4 += (v.vx * D_8003EAA0->unk208) >> 12;
        a->unkD8 += (v.vz * D_8003EAA0->unk208) >> 12;
        d = func_80028E74(a->unkD4 * a->unkD4 + a->unkD8 * a->unkD8);
        if (D_8003EAA0->unk20A < d) {
            a->unkD4 = (a->unkD4 * D_8003EAA0->unk20A) / d;
            a->unkD8 = (a->unkD8 * D_8003EAA0->unk20A) / d;
        }
        break;
    case 0x31:
        func_80014AE8(a->unk10.unk2 + 0x200, &v);
        goto accel;
    case 0x32:
        func_80014AE8(a->unk10.unk2 - 0x200, &v);
        goto accel;
    case 0x35:
        func_80014AE8(a->unk10.unk2 + 0x800, &v);
        goto accel;
    case 0x36:
        func_80014AE8(a->unk10.unk2 + 0x600, &v);
        goto accel;
    case 0x37:
        func_80014AE8(a->unk10.unk2 + 0xA00, &v);
        goto accel;
    case 0x33:
        func_80014AE8(a->unk10.unk2 + 0x400, &v);
        goto accel;
    case 0x34:
        func_80014AE8(a->unk10.unk2 - 0x400, &v);
        goto accel;
    case 0x38:
        e = func_80028E74(a->unkD4 * a->unkD4 + a->unkD8 * a->unkD8);
        k = e - D_8003EAA0->unk208;
        if (k <= 0) {
            a->unkD8 = 0;
            a->unkD4 = 0;
        } else {
            a->unkD4 = (a->unkD4 * k) / e;
            a->unkD8 = (a->unkD8 * k) / e;
        }
        break;
    }
    if (func_80055308(&a->unk6C, &a->unk8) == 0) {
        if (a->unk58 != NULL) {
            a->unk58(a, a->mode);
        }
    }
}

JTBL_PAD();

/* AC1 fdat204 func_80079D4C: the boost: up while the boost mask is held (unless the charge locks it),
   else falling, capped by unk202; the velocity unkD4/unkD8 pushed along the heading the motion names
   (0x41-0x48), else eased toward 0. Mode 0x81 holds the fall for its timer. */
void func_8008092C(BActor *a) {
    SVECTOR v;
    s32 d;

    func_8007D164((Obj8007618C *)a, 0x190, 0xA0, 0x1F4);
    if (a->unk45 == 0x81) {
        if (a->timer != 0) {
            a->timer--;
            goto fall;
        }
        a->unk36 &= ~0x10;
    }
    func_8007EA00(a, D_8003EAA0->unk20C, D_8003EAA0->unk20E);
    if ((D_8003EAA0->unk4 & D_8003EAA0->unk298) && !(D_8003EAA0->unk18 & 1)) {
        a->unkD6 -= D_8003EAA0->unk200;
        func_8007F418(a);
        func_8007F2C0((u8 *)a);
    } else {
    fall:
        a->unkD6 += 0x100;
        if (a->unkD6 > 0x2580) {
            a->unkD6 = 0x2580;
        }
        func_8007F294((u8 *)a);
    }
    if (a->unkD6 < -D_8003EAA0->unk202) {
        a->unkD6 = -D_8003EAA0->unk202;
    }
    switch (a->unk45) {
    case 0x41:
        func_80014AE8(a->unk10.unk2, &v);
    accel:
        a->unkD4 += (v.vx * D_8003EAA0->unk204) >> 12;
        a->unkD8 += (v.vz * D_8003EAA0->unk204) >> 12;
        d = func_80028E74(a->unkD4 * a->unkD4 + a->unkD8 * a->unkD8);
        if (D_8003EAA0->unk206 < d) {
            a->unkD4 = (a->unkD4 * D_8003EAA0->unk206) / d;
            a->unkD8 = (a->unkD8 * D_8003EAA0->unk206) / d;
        }
        break;
    case 0x42:
        func_80014AE8(a->unk10.unk2 + 0x200, &v);
        goto accel;
    case 0x43:
        func_80014AE8(a->unk10.unk2 - 0x200, &v);
        goto accel;
    case 0x44:
        func_80014AE8(a->unk10.unk2 + 0x800, &v);
        goto accel;
    case 0x45:
        func_80014AE8(a->unk10.unk2 + 0x600, &v);
        goto accel;
    case 0x46:
        func_80014AE8(a->unk10.unk2 + 0xA00, &v);
        goto accel;
    case 0x47:
        func_80014AE8(a->unk10.unk2 + 0x400, &v);
        goto accel;
    case 0x48:
        func_80014AE8(a->unk10.unk2 - 0x400, &v);
        goto accel;
    default:
        func_80014790(&a->unkD4, D_8003EAA0->unk204 >> 2, D_8003EAA0->unk206, &a->unkD4);
        break;
    }
    if (func_80055308(&a->unk6C, &a->unk8) == 0) {
        if (a->unk58 != NULL) {
            a->unk58(a, a->mode);
        }
    }
}

/* AC1 fdat202 func_8007B868 */
void func_80080C4C(BActor *arg0) {
    if (arg0->timer == 0) {
        arg0->unk36 &= 0xFFEF;
    } else {
        arg0->timer--;
    }
    if (func_80055308(&arg0->unk6C, &arg0->unk8) == 0) {
        if (arg0->unk58 != NULL) {
            arg0->unk58(arg0, arg0->mode);
        }
    }
}

/* AC1 fdat203 func_8007A448 */
void func_80080CC4(BActor *arg0, s32 arg1) {
    if (arg0->unk46 != 0xB0) {
        func_80054164(&arg0->unk6C, (Sub8004DE88 *)&arg0->unkD4);
        arg0->unkD6 = 0;
        arg0->unkD4 <<= 7;
        arg0->unkD8 <<= 7;
    }
    arg0->unk164 &= D_8003EAA0->unk2BC;
    func_8007C150(arg0, arg1, 1, 0x200, (Sub8004DE88 *)&arg0->unkD4, func_8008092C);
    arg0->unk45 = 0x41;
    arg0->mode = 0x41;
}

/* AC1 fdat202 func_8007B994 */
void func_80080D70(BActor *arg0, s32 arg1, s8 arg2) {
    Sub8004DE88 *rect;
    s32 val;

    rect = (Sub8004DE88 *)&arg0->unkD4;
    func_80054164((Sub80053FEC *)&arg0->unk6C, (u16 *)rect);
    arg0->unkD4 <<= 6;
    arg0->unkD8 <<= 6;
    func_8007BEAC(arg0, arg1, 1, 0x200, rect, func_8008053C);
    val = arg2;
    arg0->unk45 = val;
    arg0->mode = arg2;
}

/* Resets the player's HUD markers, its locked marker and tracked shot, and its sight. */
void func_80080E04(void) {
    Marker *m = (Marker *)&D_8003EAA0->unk7C;
    s32 i = 8;

    do {
        m->target = NULL;
        m->y = 0;
        m->x = 0;
        m->pos.pad = 0;
        m++;
    } while (--i);
    D_8003EAA0->unk78 = NULL;
    D_8003EAA0->unk1C = NULL;
    D_8003EAA0->aim.pad = 0;
    D_8003EAA0->aim.vz = 0;
    D_8003EAA0->aim.vy = 0;
    D_8003EAA0->aim.vx = D_8003EAA0->unk218;
}

/* AC1 fdat204 func_8007A29C: a held gun's sight: the best contact in its sweep becomes marker 0; while it
   stays on one target its lead (func_800155DC) builds up into a lock (pos.pad bit 3, sound 0x2A) within
   the gun's lock angles; the motion's aim follows the marker. A knocked-back actor (unk3A) has none. */
void func_80080E64(BActor *a, WeaponSpec *w, s32 arg2, s32 arg3, s32 arg4) {
    Marker buf[2];
    SVECTOR c;
    Sub80045198 *P;
    Marker *m;
    Marker *best;
    SVECTOR *pos;
    SVECTOR *lead;
    u16 old;
    s32 n;
    s32 k;
    u16 u;
    s32 t;
    s32 d;

    P = D_8003EAA0;
    P->unk78 = m = (Marker *)&P->unk7C;
    old = m->pos.pad;
    if ((u16)a->unk3A == 0 && ((s32 (*)())func_8007911C)(a, &c, w->parts[0], w->parts[1], 1, 0) != 0) {
        n = func_80078AC4(&c, a->unk10.unk2, D_8003EAA0->unk218, arg4, a->unk36, w->unk14, -w->unk18, w->unk18,
                          -w->unk1A, w->unk1A, buf);
        if (n != 0) {
            best = func_800157AC(buf, n, 0x30, func_80078EE4, m->target);
            if (m->target == best->target) {
                best->vel.vx = best->pos.vx - m->pos.vx;
                best->vel.vy = best->pos.vy - m->pos.vy;
                best->vel.vz = best->pos.vz - m->pos.vz;
                m->pos.vx = best->pos.vx;
                m->pos.vy = best->pos.vy;
                m->pos.vz = best->pos.vz;
                m->rel.vx = best->rel.vx;
                m->rel.vy = best->rel.vy;
                m->rel.vz = best->rel.vz;
                *(SVECTOR *)m->unk20 = m->pos;
                lead = (SVECTOR *)m->unk20;
                m->pos.pad = best->pos.pad;
                m->val = best->val;
                pos = &m->pos;
                if (m->rel.pad < 0x4000) {
                    m->rel.pad++;
                }
                if ((m->pos.pad & 2) && best->rel.vx >= -w->unk1C && best->rel.vx <= w->unk1C
                    && best->rel.vy >= -w->unk1E && best->rel.vy <= w->unk1E) {
                    m->pos.pad |= 4;
                    d = func_80028E74(best->vel.vx * best->vel.vx + best->vel.vy * best->vel.vy
                                      + best->vel.vz * best->vel.vz);
                    t = (d * w->unk20) >> 8;
                    t = (t * m->val) >> 15;
                    m->unk26 = t - m->unk8;
                    if (m->unk26 <= 0) {
                        m->unk8 = t + 0x20;
                        k = m->unkA >> 2;
                        if (k > 8) {
                            k = 8;
                        }
                        func_800155DC(&c, (SVECTOR *)&a->unk10, arg2, pos, &best->vel, lead, &m->rel, k);
                        u = D_8003EAA0->unk218;
                        m->unk26 = t - m->unkA;
                        m->rel.vx -= u;
                        if (m->unkA < 0x4000) {
                            m->unkA++;
                        }
                        if (m->unkA >= t) {
                            m->pos.pad |= 8;
                            if (!(old & 8)) {
                                func_800532FC(0x2A, 0x64);
                            }
                            goto done;
                        }
                    } else {
                        m->unk26 += t;
                        if (m->unk8 < 0x4000) {
                            m->unk8++;
                        }
                        m->unkA = 0;
                    }
                } else {
                    m->unkA = 0;
                    m->unk8 = 0;
                }
                if (!(D_801CF8F8.unk23AC & 1)) {
                    func_800532FC(0x2E, 0x64);
                }
            } else {
                *m = *best;
                m->vel = D_8003EA48;
                *(SVECTOR *)m->unk20 = m->pos;
                m->y = 0;
                m->x = 0;
                m->unkA = 0;
                m->unk8 = 0;
                m->rel.pad = 0;
                m->pos.pad &= ~8;
            }
        done:
            if (m->pos.pad & 2) {
                if (arg3 != 0) {
                    ((MotionCh *)&a->unk6C)->unk12.vx = m->rel.vx + D_8003EAA0->unk218;
                    ((MotionCh *)&a->unk6C)->unk12.vy = -m->rel.vy;
                    ((MotionCh *)&a->unk6C)->unk12.vz = 0;
                } else {
                    ((MotionCh *)&a->unk6C)->unk12.vx = m->rel.vx + D_8003EAA0->unk218;
                    ((MotionCh *)&a->unk6C)->unk12.vz = -m->rel.vy;
                    ((MotionCh *)&a->unk6C)->unk12.vy = 0;
                }
                return;
            }
        }
    }
    ((MotionCh *)&a->unk6C)->unk12.vx = D_8003EAA0->unk218;
    ((MotionCh *)&a->unk6C)->unk12.vy = ((MotionCh *)&a->unk6C)->unk12.vz = 0;
    m->target = NULL;
}

void func_800813B8(BActor *a, WeaponSpec *w, WeaponRow *t) {
    Marker buf[2];
    SVECTOR c;
    SVECTOR unused; /* retail keeps these bytes and never touches them */
    s32 key[2];
    SVECTOR ang;
    SVECTOR dir;
    Marker *m;
    Marker *p;
    s32 n;
    s32 i;
    s32 j;
    s32 total;
    s32 turn;
    s32 d;

    if (((s32 (*)())func_8007911C)(a, &c, w->parts[0], w->parts[1], 1, 0) != 0) {
        n = func_80078AC4(&c, a->unk10.unk2, D_8003EAA0->unk218, D_8003EAA0->unk284, a->unk36, w->unk14, -w->unk1C,
                          w->unk1C, -w->unk1E, w->unk1E, buf);
        if (n != 0) {
            for (i = 8, m = (Marker *)&D_8003EAA0->unk7C; i != 0; i--) {
                if (m->target != NULL) {
                    if (m->rel.vy < -w->unk1A || m->rel.vy > w->unk1A || m->rel.vx < -w->unk18 || m->rel.vx > w->unk18) {
                        m->target = NULL;
                    }
                }
                m++;
            }
            for (i = 8, m = (Marker *)&D_8003EAA0->unk7C; i != 0; i--) {
                if (m->target != NULL) {
                    p = buf;
                    j = n;
                    do {
                        if (m->target == p->target) {
                            m->val = p->val;
                            m->pos.vx = p->pos.vx;
                            m->pos.vy = p->pos.vy;
                            m->pos.vz = p->pos.vz;
                            m->rel.vx = p->rel.vx;
                            m->rel.vy = p->rel.vy;
                            m->rel.vz = p->rel.vz;
                            m->pos.pad = (m->pos.pad & ~3) | (p->pos.pad & 3);
                            p->target = NULL;
                            goto next;
                        }
                        p++;
                    } while (--j != 0);
                    m->target = NULL;
                }
            next:
                m++;
            }
            p = buf;
            j = n;
            do {
                if (p->target != NULL && (p->pos.pad & 2)) {
                    for (i = 8, m = (Marker *)&D_8003EAA0->unk7C; i != 0; i--) {
                        if (m->target == NULL) {
                            m->target = p->target;
                            m->val = p->val;
                            m->pos = p->pos;
                            m->rel = p->rel;
                            m->y = 0;
                            m->x = 0;
                            m->unk26 = 0;
                            m->unkA = 0;
                            m->unk8 = 0;
                        }
                        m++;
                    }
                    break;
                }
                p++;
            } while (--j != 0);
            total = 0;
            for (i = 8, p = (Marker *)&D_8003EAA0->unk7C; i != 0; i--) {
                if (p->target != NULL) {
                    if (func_8002C0F4() < 0x667 && (BActor *)p->target >= D_801CF9A8 && (BActor *)p->target <= &D_801CF9A8[1]
                        && (((BActor *)p->target)->unk38 & 8)) {
                        p->unk26 = 0;
                        p->pos.pad &= ~0x18;
                    }
                    if (p->pos.pad & 8) {
                        total += p->unk26;
                    }
                }
                p++;
            }
            if (total >= w->unk22 || total >= w->ammo) {
                D_8003EAA0->aim.pad = 0;
                D_8003EAA0->unk1A = 0;
                return;
            }
            D_8003EAA0->unk1A = w->unk22 - total;
            key[0] = (s32)((Marker *)D_8003EAA0->unk78)->target;
            key[1] = (s32)D_8003EAA0->unk1C;
            p = func_800157AC((Marker *)&D_8003EAA0->unk7C, 8, 0x30, func_80078FE4, key);
            if (((Marker *)D_8003EAA0->unk78)->target != p->target) {
                D_8003EAA0->unk1C = NULL;
            }
            D_8003EAA0->unk78 = p;
            if (p->target != NULL && (p->pos.pad & 2) && p->unk26 < 6) {
                turn = (w->unk20 * 3) >> 4;
                D_8003EAA0->aim.vx = func_800136E0(D_8003EAA0->aim.vx, p->rel.vx, turn);
                D_8003EAA0->aim.vy = func_800136E0(D_8003EAA0->aim.vy, p->rel.vy, turn);
                ang.vx = -D_8003EAA0->unk218 - D_8003EAA0->aim.vx;
                ang.vy = a->unk10.unk2 + D_8003EAA0->aim.vy;
                func_80014B30(&ang, &dir);
                d = func_80028E74((p->pos.vx - c.vx) * (p->pos.vx - c.vx) + (p->pos.vy - c.vy) * (p->pos.vy - c.vy)
                                  + (p->pos.vz - c.vz) * (p->pos.vz - c.vz));
                D_8003EAA0->aimAt.vx = c.vx + ((d * dir.vx) >> 12);
                D_8003EAA0->aimAt.vy = c.vy + ((d * dir.vy) >> 12);
                D_8003EAA0->aimAt.vz = c.vz + ((d * dir.vz) >> 12);
                D_8003EAA0->aim.pad = 1;
                if ((*(s32 *)&D_8003EAA0->aim & 0x0FFF0FFF) == (*(s32 *)&p->rel & 0x0FFF0FFF)) {
                    if (p->unk8 > w->unk9) {
                        p->pos.pad |= 0x18;
                        if (p->unk26 < 6) {
                            p->unk26++;
                            func_800532FC(D_8003EAA0->unk1A == 1 ? 0x2C : 0x2B, 0x64);
                        }
                        D_8003EAA0->aim.vx = D_8003EAA0->unk218;
                        D_8003EAA0->aim.vy = D_8003EAA0->aim.vz = D_8003EAA0->aim.pad = 0;
                        p->unk8 = 0;
                    } else {
                        *(s16 *)((u8 *)p + 8) = p->unk8 + 1;
                        if (!(D_801CF8F8.unk23AC & 3)) {
                            func_800532FC(0x2F, 0x64);
                        }
                    }
                }
            } else {
                D_8003EAA0->aim.pad = 0;
            }
        } else {
            func_80080E04();
            D_8003EAA0->unk1A = w->unk22;
        }
    } else {
        func_80080E04();
        D_8003EAA0->unk1A = w->unk22;
    }
}

/* AC1 fdat203 func_8007B27C: charges c's cost from the player's unk16 when c's flags ask for it: 1 when
   charged (or free), 0 when the count is locked or short. */
s32 func_80081ADC(Charge8007B27C *c) {
    Sub80045198 *n;

    if (c->flags & 0x20) {
        n = D_8003EAA0;
        if (n->unk18 & 1) {
            return 0;
        }
        if (n->unk16 < c->cost) {
            return 0;
        }
        n->unk16 -= c->cost;
    }
    return 1;
}

/* AC1 fdat203 func_8007B2DC */
void func_80081B38(BActor *arg0) {
    arg0->unk164 &= D_8003EAA0->unk2BC;
    func_80054FF8(&arg0->unk6C);
}

/* AC1 fdat203 func_8007B318 reworked: a gun's tick (fdat207 twin func_800826AC). It sights unless the build
   skips it (flags 4), then while the trigger is held and rounds remain fires n shots (unk9 & 3: 1, 2 or 4; an
   alternating burst with unk9 & 0x30 fires from the side a->unk47 & 1 picks), each from a part pair: by kind
   (row) a missile, a homing shot, a bolt (row 0x42 twice), a piece volley, a volley (row 0x1E at a quarter
   range) or the row's coloured shots (row 8 spends four rounds, five shots); the marked target is told.
   Matching: `m` set after each inner if/else (the four arms' tails then differ at jump2, and reorg
   moves each `m` into the inner branch's delay slot), the volley's range in its own block-local `q`, `n = 1`
   between the two flag clears; the idx switch's table ends in a pad word (JTBL_PAD after it). */
void func_80081B74(BActor *a, WeaponSpec *w) {
    SVECTOR seg[2];
    SVECTOR unused;
    SVECTOR ang;
    SVECTOR r;
    Sub80045198 *P;
    Marker *mk;
    GunKind *t;
    s32 n;
    s32 row;
    s32 idx;
    s32 speed;
    s32 snd;
    s32 p0;
    s32 p1;
    s32 m;
    s32 alt;
    s32 once;
    s32 j;
    s32 k;

    alt = 0;
    n = 1;
    once = 0;
    row = w->row;
    switch (w->unk9 & 3) {
    case 1:
        n = 2;
        break;
    case 2:
        n = 4;
        break;
    case 3:
        if (w->unk9 & 0x30) {
            alt = 1;
        }
        break;
    }
    idx = row >= 0x14;
    if (row >= 0x28) {
        idx = 2;
    }
    if (row >= 0x3C) {
        idx = 3;
    }
    if (row >= 0x5A) {
        idx = 4;
    }
    switch (idx) {
    case 0:
        t = &D_800924BC[row];
        speed = t->speed;
        break;
    case 1:
        speed = D_80093CA4[row - 0x14].speed;
        break;
    case 2:
        speed = D_80093F44[row - 0x28].speed;
        break;
    case 3:
        speed = D_80093B48[row - 0x3C].speed;
        break;
    case 4:
        speed = (s16)D_80093C08[row - 0x5A].speed;
        break;
    }
    if (!(w->flags & 4)) {
        func_80080E64(a, w, speed, w->unk9 & 8, D_8003EAA0->unk284);
    } else {
        ((MotionCh *)&a->unk6C)->unk12.vx = D_8003EAA0->unk218;
        ((MotionCh *)&a->unk6C)->unk12.vy = ((MotionCh *)&a->unk6C)->unk12.vz = 0;
        ((Marker *)&D_8003EAA0->unk7C)->target = NULL;
    }
    ((MotionCh *)&a->unk6C)->unk12.pad = (s8)w->unkA;
    a->unk150 &= 0xFF0F;
    a->unk164 &= ~((1 << w->parts[1]) | (1 << w->parts[3]));
    if (((MotionCh *)&a->unk6C)->unk1 == 0xFF) {
        if (a->unk48 == 0) {
            if (((D_8003EAA0->unk4 & D_8003EAA0->unk29A) || a->unk47 != 0) && w->ammo != 0) {
                snd = 0;
                while (--n != -1) {
                    if (func_80081ADC((Charge8007B27C *)w) == 0) {
                        return;
                    }
                    if (alt == 1) {
                        if (!(a->unk47 & 1)) {
                            p0 = w->parts[0];
                            p1 = w->parts[1];
                        } else {
                            p0 = w->parts[2];
                            p1 = w->parts[3];
                        }
                        m = 0;
                    } else {
                        if (!(n & 1)) {
                            p0 = w->parts[0];
                            p1 = w->parts[1];
                        } else {
                            p0 = w->parts[2];
                            p1 = w->parts[3];
                        }
                        m = n & 2;
                    }
                    a->unk164 |= 1 << p1;
                    P = D_8003EAA0;
                    mk = (Marker *)&P->unk7C;
                    if ((w->unk9 & 4) || (mk->target != NULL && (mk->pos.pad & 8))) {
                        if (((s32 (*)())func_8007911C)(a, seg, p0, p1, 1, m) == 0) {
                            goto next;
                        }
                        ang.vx = -D_8003EAA0->unk218 - mk->rel.vx;
                        ang.vy = a->unk10.unk2 + mk->rel.vy;
                        func_80014B30(&ang, &seg[1]);
                    } else {
                    again:
                        if (((s32 (*)())func_8007911C)(a, seg, p0, p1, 2, m, m + 1) == 0) {
                            goto next;
                        }
                        seg[1].vx -= seg[0].vx;
                        seg[1].vy -= seg[0].vy;
                        seg[1].vz -= seg[0].vz;
                    }
                    if (row >= 0x5A) {
                        func_8008E6D8((s32)a, (s32)seg, &seg[1], row - 0x5A, &w->unk24);
                        func_800530D4(0x35, (Sub8004DE88 *)seg, 0x64, 0);
                    } else if (row >= 0x46) {
                        func_80014E9C(seg[1].vx, seg[1].vy, seg[1].vz, &ang);
                        func_8008DF18((s32)a, (Sub8004DE88 *)seg, (s32)&seg[1], &w->unk24, row - 0x46, 0x34, &ang);
                    } else if (row >= 0x3C) {
                        func_8008EC18((s32)a, (Sub8004DE88 *)seg, &seg[1], &w->unk24, w->unk16, row - 0x3C);
                        if (row == 0x42 && once == 0) {
                            m += 2;
                            once = 1;
                            goto again;
                        }
                    } else if (row >= 0x28) {
                        func_80014E9C(seg[1].vx, seg[1].vy, seg[1].vz, &r);
                        if (row == 0x34) {
                            seg[1].pad = 5;
                        }
                        func_8008F9B0((s32)a, (Sub8004DE88 *)seg, &seg[1], &w->unk24, w->unk16, row - 0x28, 0x31, &r,
                                      0);
                    } else if (row >= 0x14) {
                        s32 q;

                        q = w->unk16;
                        if (row == 0x1E) {
                            q >>= 2;
                        }
                        func_8008F20C((s32)a, (Sub8004DE88 *)seg, &seg[1], &w->unk24, q, row - 0x14);
                    } else {
                        j = 1;
                        if (snd != 0xFF) {
                            snd = t->snd;
                        }
                        if (row == 8) {
                            k = w->ammo - 4;
                            if (k <= 0) {
                                k = 1;
                            }
                            w->ammo = k;
                            j = 5;
                        }
                        do {
                            func_8008BF7C((s32)a, &w->unk24, seg, &seg[1], t->speed, w->unk16, t->unk10, &t->col,
                                          t->unkC, t->unkE, 0x40, &t->unk0, &t->unk4, t->jitter, snd);
                            snd = -1;
                        } while (--j != 0);
                        snd = 0xFF;
                    }
                    func_80090714(((Marker *)&D_8003EAA0->unk7C)->target, 1, a);
                next:
                    if (a->unk47 == 0) {
                        k = (w->unk9 & 0x30) >> 4;
                        a->unk47 = k;
                        if (alt != 0) {
                            a->unk47 = k * 2 + 1;
                        }
                    } else {
                        a->unk47--;
                    }
                    if (--w->ammo == 0) {
                        break;
                    }
                }
                ((MotionCh *)&a->unk6C)->unk1 = w->unkB;
                ((MotionCh *)&a->unk6C)->time = 0;
                if (a->unk47 == 0) {
                    a->unk48 = w->wait;
                } else {
                    a->unk48 = w->unk9 >> 6;
                }
                a->unk156 = 0xB4;
                a->unk157 = 0xA0;
                a->unk158 = 0x8C;
                a->unk150 |= 0xF0;
            }
        } else {
            a->unk48--;
        }
    }
}

JTBL_PAD();

Marker *func_80082324(BActor *a, WeaponSpec *w, WeaponRow *t, s32 n, s32 arg4, s32 arg5) {
    SVECTOR seg[2];
    SVECTOR d;
    SVECTOR r;
    SVECTOR ang;
    SVECTOR dir;
    SVECTOR pos;
    Marker *m;
    s32 i;
    s32 first;
    void *shot;

    first = 1;
    if (n == 0) {
        return NULL;
    }
    m = (Marker *)&D_8003EAA0->unk7C;
    for (i = 8; i != 0; i--) {
        if (m->target != NULL && (m->pos.pad & 8) && m->unk26 != 0) {
            goto found;
        }
        m++;
    }
    return NULL;
found:
    while (--n != -1) {
        if (w->ammo != 0) {
            w->ammo--;
            if (((s32 (*)())func_8007911C)(a, seg, arg4, arg5, 2, n * 2, n * 2 + 1) != 0) {
                func_80014E9C(seg[1].vx - seg[0].vx, seg[1].vy - seg[0].vy, seg[1].vz - seg[0].vz, &r);
                d.vx = a->unk8.unk0 - a->prev.vx;
                d.vy = (a->unk8.unk2 - a->prev.vy) >> 2;
                d.vz = a->unk8.unk4 - a->prev.vz;
                ang.vx = (t->spreadX >> 1) - (r.vx + (m->rel.vx >> 2) + func_80015138(t->spreadX));
                ang.vy = r.vy + (m->rel.vy >> 2) + func_80015138(t->spreadY) - (t->spreadY >> 1);
                ang.vz = 0;
                if (w->row == 6) {
                    ang.vx += 0xC0;
                }
                func_80014B30(&ang, &dir);
                func_80014714(&dir, 0x64, &pos);
                pos.vx += d.vx;
                pos.vy += d.vy;
                pos.vz += d.vz;
                ang.pad = first;
                ang.vx = -ang.vx;
                shot = func_8008C3BC(a, &w->unk24, seg, &ang, &pos, t->kind, t->unk1, m->target);
                first = 0;
                if (D_8003EAA0->unk78 == m) {
                    D_8003EAA0->unk1C = shot;
                }
            } else {
                return NULL;
            }
        }
    }
    return m;
}

/* AC1 fdat202 func_8007D068: a missile launcher's tick: the aim follows the motion; while it waits (unk48)
   it counts down; with no volley under way, the sights (func_800813B8) and, on the fire mask or a lone
   0x80 launcher, a volley of the locked markers' counts (unk47, x4, the best marker in unk78); during a
   volley every fourth frame fires both racks (func_80082324) at marker 0's target. */
void func_80082608(BActor *a, WeaponSpec *w) {
    WeaponRow *t;
    Marker *m;
    Marker *r;
    Marker *best;
    s32 max;
    s32 i;

    t = &D_800925D4[w->row];
    ((MotionCh *)&a->unk6C)->unk12 = D_8003EA48;
    ((MotionCh *)&a->unk6C)->unk12.pad = (s8)w->unkA;
    if (a->unk48 == 0) {
        if (a->unk47 == 0) {
            if (D_8003EAA0->unk1C != NULL && ((SVECTOR *)D_8003EAA0->unk1C)->pad == -1) {
                D_8003EAA0->unk1C = NULL;
            }
            func_800813B8(a, w, t);
            if ((D_8003EAA0->unk4 & D_8003EAA0->unk29A) || (D_8003EAA0->unk1A == 0 && (w->flags & 0x80))) {
                best = NULL;
                max = 0;
                for (i = 8, m = (Marker *)&D_8003EAA0->unk7C; i != 0; i--) {
                    if (m->target != NULL && (m->pos.pad & 8)) {
                        if (max < m->unk26) {
                            best = m;
                            max = m->unk26;
                        }
                        a->unk47 += m->unk26;
                    }
                    m++;
                }
                if (a->unk47 != 0) {
                    D_8003EAA0->unk1C = NULL;
                    D_8003EAA0->unk78 = best;
                    a->unk47 *= 4;
                }
            }
        } else {
            if ((a->unk47 & 3) == 0) {
                r = func_80082324(a, w, t, t->n[0], w->parts[0], w->parts[1]);
                func_80082324(a, w, t, t->n[1], w->parts[2], w->parts[3]);
                if (r != NULL) {
                    func_80090714((s32)((Marker *)&D_8003EAA0->unk7C)[0].target, 2, a);
                    if (--r->unk26 == 0) {
                        r->pos.pad &= ~8;
                    }
                }
            }
            if (--a->unk47 == 0) {
                a->unk48 = w->wait;
            }
        }
    } else {
        a->unk48--;
    }
}

/* fdat207 func_800833B4 (parked there), AC1 fdat202 func_8007D2F8: a shoulder cannon's step. Unless the build
   stands to fire (unk278), the player kneels first (motion unk12, set from unkA once the fire button is pressed). Then, its chain aimed, it sights
   (func_80080E64) and fires by its row: it spends a round, kicks the actor back by its recoil (a rumble for the
   player's own actor unless D_8003EA92), and starts the wait. MOA: rows 3 and 7 are the guided shells (their
   speed from the row, launch sounds 0 and 0x35), and every shot tells the marked target (func_80090714).
   fdat208: the rumble's strength is worked out before the own-actor test (an inlined helper's argument?), and
   the do { } while (0) blocks around `kicked` raise its global-alloc priority over the guided shells' `kind`. */
void func_80082898(MActor *a, WeaponSpec *w) {
    SVECTOR seg[2];
    SVECTOR r;
    SVECTOR lead;
    CannonRow *t;
    ModelInst *inst;
    ModelInfo *model;
    AnimChain *c;
    AnimPart *part;
    s32 recoil;
    s32 kicked;
    s32 amp;
    s32 life;
    s32 kind;
    Sub80045198 *P;

    t = &D_80092634[w->row];
    a->motion.unk12.pad = -1;
    func_8007F3BC((u8 *)a, (u8 *)w);
    if (D_8003EAA0->unk278 != 1 && D_8003EAA0->unk278 != 3 && a->unk3D == 0xC0) {
        func_80080E04();
        a->motion.unk12.vx = a->motion.unk12.vy = a->motion.unk12.vz = 0;
        if (D_8003EAA0->unk278 == 2) {
            a->motion.unk12.pad = (s8)w->unkA;
        }
    } else if (D_8003EAA0->unk278 != 0
               || (a->unk3C == 0x22 && a->motion.mode == D_8003EAA0->unk12
                   && func_80054E9C((void *)&a->motion) != 0)) {
        a->motion.unk12.pad = (s8)w->unkA;
        func_8007F3BC((u8 *)a, (u8 *)w);
        inst = a->model;
        if (inst != NULL && inst->chain == (s8)w->unkA) {
            model = (ModelInfo *)D_8019D4F0.files[a->unk8.pad + 0x80];
            c = (AnimChain *)((u8 *)model + ((s32 *)((u8 *)model + model->chains))[(s8)w->unkA]);
            part = &inst->parts[c[3].n];
            if (!(part->flags & 4)) {
                func_80080E64((BActor *)a, w, t->speed, 1, D_8003EAA0->unk284);
                if ((a->motion.mode == D_8003EAA0->unk12 && func_80054E9C((void *)&a->motion) != 0)
                    || D_8003EAA0->unk278 != 0) {
                    if (a->motion.unk1 == 0xFF && a->unk3F == 0 && w->ammo != 0
                        && ((t->trigger == 0 && (D_8003EAA0->unk4 & D_8003EAA0->unk29A) && !(D_8003EAA0->unk6 & D_8003EAA0->unk29A))
                            || (t->trigger == 1 && (D_8003EAA0->unk4 & D_8003EAA0->unk29A)))
                        && func_80081ADC((Charge8007B27C *)w) != 0) {
                        w->ammo--;
                        if (((s32 (*)())func_8007911C)(a, seg, w->parts[0], w->parts[1], 2, 0, 1) != 0) {
                            seg[1].vx -= seg[0].vx;
                            seg[1].vy -= seg[0].vy;
                            seg[1].vz -= seg[0].vz;
                            func_80028FD4(&seg[1], &seg[1]);
                            if (D_8003EAA0->unk278 != 3 || a->unk3D != 0x10) {
                                recoil = (D_8003EAA0->unk214 * t->recoil) >> 8;
                                do { kicked = 1; } while (0);
                                if (recoil != 0) {
                                    if (D_8003EA92 == 0) {
                                        amp = recoil * 2 + 0x80;
                                        if (a == (MActor *)D_8003EAA4->unk398) {
                                            func_800174E4(0, amp, 5);
                                        }
                                    }
                                    a->unkCC[0] -= (seg[1].vx * recoil) >> 6;
                                    a->unkCC[1] -= (seg[1].vy * recoil) >> 6;
                                    a->unkCC[2] -= (seg[1].vz * recoil) >> 6;
                                    if (a->unk3D == 2 || a->unk3D == 3) {
                                        func_80086760((BActor *)a, 0, 0, 0x100, (Sub8004DE88 *)a->unkCC);
                                    }
                                }
                            } else {
                                do { do { kicked = 0; } while (0); } while (0);
                            }
                            switch (w->row) {
                            case 0:
                                func_8008BF7C((s32)a, &w->unk24, seg, &seg[1], t->speed, w->unk16, 7, &D_80092C04, 0x14,
                                              3, 0x78, &D_80092C08, &D_80092C0C, 0, 4);
                                func_80090714(((Marker *)&D_8003EAA0->unk7C)->target, 1, a);
                                break;
                            case 1:
                                func_8008F20C((s32)a, (void *)seg, &seg[1], &w->unk24, w->unk16, 6);
                                func_80090714(((Marker *)&D_8003EAA0->unk7C)->target, 1, a);
                                break;
                            case 2:
                                func_8008F20C((s32)a, (void *)seg, &seg[1], &w->unk24, w->unk16, 7);
                                func_80090714(((Marker *)&D_8003EAA0->unk7C)->target, 3, a);
                                break;
                            case 3:
                                func_800530D4(0, (Sub8004DE88 *)seg, 0x78, 0);
                                kind = 0x31;
                                goto guided;
                            case 7:
                                func_800530D4(0x35, (Sub8004DE88 *)seg, 0x78, 0);
                                kind = 0x38;
                            guided:
                                seg[1].vx = (seg[1].vx * t->speed) >> 12;
                                seg[1].vy = (seg[1].vy * t->speed) >> 12;
                                seg[1].vz = (seg[1].vz * t->speed) >> 12;
                                if (D_8003EAA0->unk7C != 0) {
                                    life = func_800155DC(seg, 0, t->speed, &((Marker *)&D_8003EAA0->unk7C)->pos,
                                                         &((Marker *)&D_8003EAA0->unk7C)->vel, &lead, 0, 8);
                                } else {
                                    life = w->unk16 / t->speed;
                                }
                                func_80014E9C(seg[1].vx, seg[1].vy, seg[1].vz, &r);
                                func_8008C50C((s32)a, &w->unk24, (void *)seg, &r, &seg[1], kind, 0, life);
                                func_80090714(((Marker *)&D_8003EAA0->unk7C)->target, 3, a);
                                break;
                            case 4:
                                func_8008F20C((s32)a, (void *)seg, &seg[1], &w->unk24, w->unk16, 5);
                                func_80090714(((Marker *)&D_8003EAA0->unk7C)->target, 1, a);
                                break;
                            case 5:
                                func_8008EC18((s32)a, (void *)seg, &seg[1], &w->unk24, w->unk16, 1);
                                func_80090714(((Marker *)&D_8003EAA0->unk7C)->target, 3, a);
                                break;
                            case 6:
                                func_80014E9C(seg[1].vx, seg[1].vy, seg[1].vz, &r);
                                func_8008F9B0((s32)a, (void *)seg, &seg[1], &w->unk24, w->unk16, 3, 0x31, &r, 0);
                                func_80090714(((Marker *)&D_8003EAA0->unk7C)->target, 3, a);
                                break;
                            default:
                                goto shot;
                            }
                            do {
                                do {
                                    if (kicked != 0 && a->unk50 != NULL) {
                                        a->unk50(a, a->mode);
                                    }
                                } while (0);
                            } while (0);
                            func_8007F384((u8 *)a, (u8 *)w);
                        }
                    shot:
                        a->motion.unk1 = w->unkB;
                        a->motion.time = 0;
                        a->unk3F = w->wait;
                    }
                }
                if (a->unk3F == 0 && D_8003EAA0->unk278 == 0
                    && (D_8003EAA0->unk4 & (D_8003EAA0->unk298 | D_8003EAA0->unk28E | D_8003EAA0->unk290 | D_8003EAA0->unk29E | D_8003EAA0->unk2A2))) {
                    a->unk3C = 0x23;
                    a->unk36 |= 0x10;
                }
            }
        }
    } else if (a->unk3C != 0x22) {
        D_8003EAA0->unk7C = 0;
        if ((D_8003EAA0->unk4 & D_8003EAA0->unk29A) && !(D_8003EAA0->unk6 & D_8003EAA0->unk29A) && a->unk3D != 0xC0 && a->unk3D != 0xB0) {
            D_8003EAA0->unk12 = w->unkA + 0x2A;
            a->unk18.vx = a->unk18.vy = a->unk18.vz = 0;
            a->unk3C = 0x22;
            a->unk36 |= 0x10;
        }
    }
    if (a->unk3F != 0) {
        if (a->unk3F >= 0x14) {
            func_8007F3DC((u8 *)a, (u8 *)w);
        } else {
            func_8007F3F8((u8 *)a, (u8 *)w);
        }
        if (a->motion.unk1 == 0xFF) {
            a->unk3F--;
        }
    }
}

/* AC1 fdat204 func_8007C3F0 reworked: an actor takes a hit: the pad shakes for the player's actor (by the
   damage, unless D_8003EAA4), the damage is taken (or, with D_800A0DB0's bit 10, given back), the player
   block's unk24E flags it; a hit with a knock-back (hit[4], scaled by func_8007A344) throws it: along its
   boost while boosting (0x22), else into one of four stagger (0x80) or knock-down (0x81, airborne or
   falling) motions by the side it came from. */
void func_800831A8(BActor *a, u8 *hit, SVECTOR *dir, SVECTOR *target, s32 dmg) {
    SVECTOR v;
    s32 m;
    s32 k;
    s32 n;
    Sub80045198 *save;

    save = D_8003EAA0;
    if (a == D_8003EAA4->unk398) {
        D_8003EAA0 = D_8003EAA4;
    } else {
        D_8003EAA0 = D_8003EAA8;
    }
    if (D_8003EA92 == 0) {
        s32 shake = (dmg << 7) / 1000 + 0x80;

        if (a == D_8003EAA4->unk398) {
            func_800174E4(0, shake, 5);
        }
    }
    if (D_80098E20.unkC & 0x400) {
        if (a->hp != 0) {
            a->hp += dmg;
        }
    } else {
        D_8003EAA0->unk24E = 0x28;
        if (a->hp == 0 && a->unk49 != 0xFE) {
            func_8007A014(a, hit, dmg, 0x28, 0x100);
        }
    }
    if (hit[4] != 0) {
        n = func_8007A344(a, hit[4]);
        if (n != 0) {
            a->unk150 = 0;
            a->unk164 = 0;
            k = func_8007A37C((Actor *)a, hit, dir, target, 0xCCC, &v);
            v.vx <<= 6;
            v.vy <<= 6;
            v.vz <<= 6;
            if (a->unk45 == 0x22) {
                *(SVECTOR *)&a->unkD4 = v;
                func_8007BCF4(a, D_8003EAA0->unk12, 1, (SVECTOR *)&a->unkD4, (s32)func_8007F160);
            } else {
                k = ((k - 0x200) & 0xFFF) >> 10;
                if (a->unk46 == 0xC0 || v.vy < -0x1D) {
                    switch (k) {
                    case 0:
                        m = 0x29;
                        break;
                    case 1:
                        m = 0x2B;
                        break;
                    case 2:
                        m = 0x2A;
                        break;
                    case 3:
                        m = 0x2C;
                        break;
                    }
                    a->unk45 = 0x81;
                    a->unk36 |= 0x10;
                    a->unkD4 += v.vx;
                    a->unkD6 += v.vy >> 1;
                    a->unkD8 += v.vz;
                    func_8007C4B8(a, m, 0x400, (Sub8004DE88 *)&a->unkD4, n, func_8008092C);
                } else {
                    switch (k) {
                    case 0:
                        m = 0x25;
                        break;
                    case 1:
                        m = 0x27;
                        break;
                    case 2:
                        m = 0x26;
                        break;
                    case 3:
                        m = 0x28;
                        break;
                    }
                    a->unk45 = 0x80;
                    ((MotionCh *)&a->unk6C)->mode = 0xFF;
                    a->unk36 |= 0x10;
                    v.vx = a->unkD4 + v.vx;
                    v.vy = a->unkD6 + v.vy;
                    v.vz = a->unkD8 + v.vz;
                    func_8007C508(a, m, 1, 0x400, &v, n, (s32)func_80080C4C);
                }
            }
        }
    }
    D_8003EAA0 = save;
}

/* AC1 fdat203 func_8007CB08 */
void func_800835A0(void) {
    Sub80045198 *p = D_8003EAA0;
    BPlayerRow *row = &p->rows[p->unk10];

    p->unk210 = ((u32)(row->unk7 * 5) >> 5) + 1;
    p->unk212 = ((row->unk8 * 15) >> 5) + 1;
    p->unk214 = ((row->unk9 * 75) >> 5) + 1;
}

static const CVECTOR D_8005127C = {0xFA, 0x32, 0, 0};

/* AC1 fdat202 func_8007DF98: the player actor's step, each frame: dying, it bursts (func_8007A0C8). Alive, its
   interceptor may shoot down the nearest homing shot in its view; its charge burns while boosting and recovers
   otherwise; the change button cycles its weapons; its weapon steps by kind (gun, launcher, cannon); and the
   blade button aims at the nearest target and starts the lunge (motion 0x20, or 0x21 in the air). MOA: the
   chance and cone from unk25F/unk260 (cone x 4), a change clears unk3E, m3A re-reads the rows (func_80080E04),
   and a locked lunge target is told (func_80090714). */
void func_80083628(a) MActor *a; {
    union {
        u8 parts[0x60];
        struct {
            SVECTOR pos;
            SVECTOR c;
            SVECTOR ang;
            SVECTOR r;
            SVECTOR out;
        } v;
    } u;
    Marker buf[2];
    EffHead8008B934 *o;
    s32 d;
    WeaponSpec *row;
    s32 rate;
    s32 use;
    s32 k;

    func_8007D200((BActor *)a);
    if (a->unk40 != 0xFF) {
        D_8003EAA0->unk250 &= 0xFFFEFFFF;
        a->unk148 = 0;
        a->unk15C = 0;
        if (func_8005C1A8(a->model, a->unk8.pad + 0x80, (Sub8004DE88 *)&a->unk8, (Sub8004DE88 *)&a->unk10, 2,
                          (s32)u.parts) != 0) {
            o = (void *)u.parts;
            for (d = 2; d != 0; d--) {
                func_8008D008(0, (s32)((u8 *)o + 4), 0x29, 0x14, (func_8002C0F4() & 1) + 3, &D_80092C34, &D_80098E36,
                              &D_80092C3C, &D_80092C40)->h.life = 0x50;
                o = (void *)((u8 *)o + 0x20);
            }
        }
        if (a->unk40 != 0xFE && func_8007A0C8((BActor *)a, &D_80092C10) != 0) {
            a->unk40 = 0xFE;
        }
    } else {
        if (!(D_80098E20.unkC & 0x400)) {
            if ((func_8002C0F4() & 0x7F) < D_8003EAA0->unk25F || (a->unk110 & 1)) {
                EffHead8008B934 *hit;
                s32 min;
                s32 k0;
                s32 k1;
                s16 t0;
                s16 t1;

                hit = NULL;
                min = 0x7FFFFFFF;
                if (((s32 (*)())func_8007911C)(a, &u.v.pos, D_8003EAA0->unk2A6, D_8003EAA0->unk2A7, 1, 0) != 0) {
                    SVECTOR *q;
                    s32 lim;
                    s32 i;
                    s32 dx;
                    s32 dy;
                    s32 dz;
                    s32 t;

                    q = (SVECTOR *)D_801D1D2C;
                    i = 0x100;
                    lim = D_8003EAA0->unk260 << 2;
                    o = (void *)q;
                    do {
                        if (o->pos.pad == 0 && o->tick == func_8008A3C8 && o->life > 0
                            && (o->unk8 & 0x7FFFFFFF) != ((s32)a & 0x7FFFFFFF)) {
                            dx = q->vx - u.v.pos.vx;
                            dy = o->pos.vy - u.v.pos.vy;
                            dz = o->pos.vz - u.v.pos.vz;
                            if (dx >= -5000 && dx <= 5000 && dy <= 5000 && dy >= -5000 && dz <= 5000 && dz >= -5000) {
                                d = dx * dx + dz * dz;
                                if (d <= 25000000 && d < min) {
                                    func_80014E9C(dx, dy, dz, &u.v.r);
                                    t = (u.v.r.vx - D_8003EAA0->unk218) & 0xFFF;
                                    if (t >= 0x800) {
                                        t -= 0x1000;
                                    }
                                    if (t >= -lim && t <= lim) {
                                        t = (u.v.r.vy - a->unk10.vy) & 0xFFF;
                                        if (t >= 0x800) {
                                            t -= 0x1000;
                                        }
                                        if (t >= -lim && t <= lim) {
                                            min = d;
                                            u.v.ang = u.v.r;
                                            hit = o;
                                        }
                                    }
                                }
                            }
                        }
                        o = (void *)((u8 *)o + 0xE4);
                        q = (SVECTOR *)((u8 *)q + 0xE4);
                    } while (--i != 0);
                }
                if (hit != NULL) {
                    *(CVECTOR *)&u.v.r = D_8005127C;
                    if (a->unk110 == 0) {
                        a->unk110 = 0xF;
                    }
                    if (func_8002C0F4() < 0x400) {
                        ((EffHead8008B934 *)func_8008BB0C(0, (s32)&u.v.pos, (SVECTOR *)hit, 4, (Vec2s *)&u.v.r, 0xA))->life = 0;
                        hit->life = 0;
                    } else {
                        k0 = func_8002C0F4() & 0x1F;
                        t0 = u.v.ang.vx + 0x10;
                        u.v.ang.vx = k0 - t0;
                        k1 = func_8002C0F4() & 0x1F;
                        t1 = u.v.ang.vy - 0x10;
                        u.v.ang.vy = t1 + k1;
                        func_80014B30(&u.v.ang, &u.v.out);
                        u.v.out.vx = u.v.pos.vx + ((u.v.out.vx * 625) >> 9);
                        u.v.out.vy = u.v.pos.vy + ((u.v.out.vy * 625) >> 9);
                        u.v.out.vz = u.v.pos.vz + ((u.v.out.vz * 625) >> 9);
                        ((EffHead8008B934 *)func_8008BB0C(0, (s32)&u.v.pos, &u.v.out, 4, (Vec2s *)&u.v.r, 0xA))->life = 0;
                    }
                }
                a->unk110--;
            }
        }
        use = D_8003EAA0->unk264;
        switch (a->unk3D) {
        case 0:
        case 1:
            rate = D_8003EAA0->unk266;
            break;
        default:
            if (D_8003EAA0->unk278 == 0 || D_8003EAA0->unk278 == 3) {
                if (a->unk3D != 0x10 && a->unk3D != 0xB0) {
                    rate = D_8003EAA0->unk266;
                } else {
                    rate = D_8003EAA0->unk26A;
                }
            } else {
                switch (a->unk3D) {
                default:
                    rate = D_8003EAA0->unk266;
                    break;
                case 0xB0:
                    if (a->unkCC[0] != 0 || a->unkCC[2] != 0) {
                        rate = D_8003EAA0->unk26A;
                        break;
                    }
                case 0x10:
                    rate = D_8003EAA0->unk266;
                    break;
                }
            }
            break;
        }
        if (D_8003EAA0->unk18 & 1) {
            rate >>= 1;
        } else {
            if (D_8003EAA0->unk16 < D_8003EAA0->unk268) {
                rate >>= 2;
                use >>= 2;
            }
            if ((D_8003EAA0->unk4 & D_8003EAA0->unk298) && a->unk3C != 0x81 && (a->unk3D == 0xC0 || a->unk3D == 0xB0)) {
                if (a->unk3D == 0xB0) {
                    use >>= 1;
                }
                if (use < D_8003EAA0->unk16) {
                    D_8003EAA0->unk16 -= use;
                } else {
                    D_8003EAA0->unk16 = 0;
                    D_8003EAA0->unk18 |= 1;
                }
                goto weapons;
            }
        }
        if (D_8003EAA0->unk16 < D_8003EAA0->unk262) {
            D_8003EAA0->unk16 += rate;
        } else {
            D_8003EAA0->unk16 = D_8003EAA0->unk262;
            D_8003EAA0->unk18 &= ~1;
        }
    weapons:
        if (D_8003EAA0->unk2D7 != 0 && (D_8003EAA0->unk4 & D_8003EAA0->unk296) && !(D_8003EAA0->unk6 & D_8003EAA0->unk296)) {
            k = D_8003EAA0->unk2D7;
        next:
            D_8003EAA0->unk11++;
            if (D_8003EAA0->unk11 >= D_8003EAA0->unk2D7) {
                D_8003EAA0->unk11 = 0;
            }
            if (((WeaponSpec *)&D_8003EAA0->rows[D_8003EAA0->unk11])->ammo == 0 && --k != 0) {
                goto next;
            }
            func_800532FC(0x2D, 0x64);
            func_80080E04();
            a->unk3E = 0;
        }
        if (a->unk3F == 0 && D_8003EAA0->unk10 != D_8003EAA0->unk11) {
            D_8003EAA0->unk10 = D_8003EAA0->unk11;
            a->unk15C &= D_8003EAA0->unk2BC;
            if (a->unk3C == 0x22 && D_8003EAA0->unk278 == 0) {
                a->unk3C = 0x23;
                a->unk36 |= 0x10;
            }
            func_800835A0();
            func_80080E04();
        }
        if (a->m3A != 0) {
            func_80080E04();
        }
        if (a->motion.unk1 != 0xFF) {
            func_80081B38((BActor *)a);
        }
        a->motion.unk12.pad = -1;
        if (a->unk3C != 0x20 && a->unk3C != 0x21) {
            if (D_8003EAA0->unk2D7 != 0) {
                if (D_80098E20.unkC & 0x400) {
                    goto clear;
                }
                row = (WeaponSpec *)&D_8003EAA0->rows[D_8003EAA0->unk10];
                switch (row->unk0) {
                case 0:
                    func_80081B74(a, row);
                    break;
                case 1:
                    func_80082608((BActor *)a, row);
                    break;
                case 2:
                    func_80082898(a, row);
                    break;
                }
            } else if (D_80098E20.unkC & 0x400) {
            clear:
                a->unk148 = 0;
                a->unk15C = 0;
                if (a->unk3C == 0x22 && D_8003EAA0->unk278 == 0) {
                    a->unk3C = 0x23;
                    a->unk36 |= 0x10;
                }
            }
            if ((D_8003EAA0->unk4 & D_8003EAA0->unk29C) && !(D_8003EAA0->unk6 & D_8003EAA0->unk29C)
                && ((s32 (*)(SVECTOR *, SVECTOR *))func_80090C04)(&a->unk8, &a->unk10) == 0 && (u16)D_8003EAA0->blade.y != 0
                && !(D_8003EAA0->unk18 & 1) && !(a->unk36 & 0x10) && D_8003EAA0->unk16 > D_8003EAA0->unk26C) {
                Marker *best;
                s32 n;

                D_8003EAA0->unk16 -= D_8003EAA0->unk26C;
                u.v.c.vx = a->unk8.vx;
                u.v.c.vz = a->unk8.vz;
                u.v.c.vy = a->unk8.vy - (a->motion.unk8 >> 1);
                n = func_80078AC4(&u.v.c, a->unk10.vy, D_8003EAA0->unk218, 0, a->unk36, 0xBB8, -0x200, 0x200, -0x200,
                                  0x200, buf);
                func_80080E04();
                ((Marker *)&D_8003EAA0->unk7C)->target = NULL;
                if (n != 0) {
                    best = (Marker *)func_800157AC(buf, n, 0x30, func_80078EE4, 0);
                    if ((best->pos.pad & 2) && (BActor *)best->target >= D_801CF9A8
                        && (BActor *)best->target <= &D_801CF9A8[1]) {
                        ((Marker *)&D_8003EAA0->unk7C)->target = best->target;
                        ((Marker *)&D_8003EAA0->unk7C)->pos = best->pos;
                        func_80090714(((Marker *)&D_8003EAA0->unk7C)->target, 0xA, a);
                    }
                }
                if (a->unk3D == 0xC0) {
                    a->unk3C = 0x21;
                    a->unk36 |= 0x10;
                } else {
                    a->unk3C = 0x20;
                    a->unk36 |= 0x10;
                }
            }
        }
    }
}

void func_80084198(BActor *a) {
    s32 n;
    BPlayerRow *r;

    D_8003EAA0->unk10 = D_8003EAA0->unk11 = 0;
    func_800835A0();
    func_8007E998();
    D_8003EAA0->unk16 = D_8003EAA0->unk262;
    D_8003EAA0->unk18 = 0;
    D_8003EAA0->unk200 = D_8003EAA0->unk256 * 2;
    D_8003EAA0->unk202 = D_8003EAA0->unk257 * 200;
    D_8003EAA0->unk204 = D_8003EAA0->unk258 * 14;
    D_8003EAA0->unk206 = D_8003EAA0->unk259 * 140;
    D_8003EAA0->unk208 = D_8003EAA0->unk25A * 14;
    D_8003EAA0->unk20A = D_8003EAA0->unk25B * 140;
    D_8003EAA0->unk20C = (u32)(D_8003EAA0->unk25C * 5) >> 4;
    D_8003EAA0->unk20E = (D_8003EAA0->unk25D * 15) >> 4;
    D_8003EAA0->unk1FC = D_8003EAA0->unk26E * D_8003EAA0->unk26E;
    D_8003EAA0->unk216 = D_8003EAA0->unk25E * 4;
    D_8003EAA0->unk44 = (BPlayerDef *)D_80092664[D_8003EAA0->unk279];
    if (((u8 *)&D_8003EAA0->unk250)[3] >= 6) {
        D_8003EAA0->unk264 >>= 1;
        D_8003EAA0->unk266 <<= 1;
        D_8003EAA0->unk26A <<= 1;
        if (D_8003EAA0->unk264 < D_8003EAA0->unk266) {
            D_8003EAA0->unk266 = D_8003EAA0->unk264;
        }
        if (D_8003EAA0->unk264 < D_8003EAA0->unk26A) {
            D_8003EAA0->unk26A = D_8003EAA0->unk264;
        }
    }
    n = D_8003EAA0->unk2D7;
    r = D_8003EAA0->rows;
    while (--n != -1) {
        r->unk10 = r->unkE;
        r++;
    }
    D_8003EAA0->unk10 = 0;
    func_80080E04();
    a->side = 5;
    a->unk36 = 1;
    a->hp = a->unk16A = D_8003EAA0->unk270;
    a->unk16C = (u32)(D_8003EAA0->unk274 * 25) >> 2;
    a->unk16E = D_8003EAA0->unk2D6;
    a->unk38 = D_8003EAA0->unk284 & 0xFFFC;
    D_8003EAA0->unk284 &= 0xFFF7;
    ((MotionCh *)&a->unk6C)->unk4[0] = 2;
    a->unk118 = 0;
    switch (D_8003EAA0->unk278) {
    case 0:
    case 3:
        if (((u8 *)&D_8003EAA0->unk250)[3] >= 4) {
            D_8003EAA0->unk278 = 3;
        }
        func_800863F4(a);
        break;
    case 1:
    case 2:
        func_80088334(a);
        break;
    }
    func_8005A498((ModelInst **)&a->model, a->unk8.unk6 + 0x80, ((MotionCh *)&a->unk6C)->mode, ((MotionCh *)&a->unk6C)->frame, 0, 0xFF, 0,
                  (SVECTOR *)&((MotionCh *)&a->unk6C)->unk12);
}

s32 func_800844B8(BActor *arg0) {
    switch (arg0->unk6C.unk0) {
    case 2:
    case 4:
    case 6:
        func_8007B9A8(arg0, 7, 1, (s32)func_8007EE94);
    land:
        ((MotionCh *)&arg0->unk6C)->aux = 0x200;
        break;
    case 7:
        if (func_80054E9C(&arg0->unk6C) == 0) {
            func_8007B9A8(arg0, 7, 1, (s32)func_8007EE94);
        wait:
            return 1;
        }
        return 1;
    case 15:
    case 17:
    case 19:
        func_8007B9A8(arg0, 0x14, 1, (s32)func_8007EE94);
        goto land;
    case 20:
        if (func_80054E9C(&arg0->unk6C) == 0) {
            func_8007B9A8(arg0, 0x14, 1, (s32)func_8007EE94);
            goto wait;
        }
        return 1;
    case 9:
        func_8007B9A8(arg0, 0xA, 1, (s32)func_8007EE94);
        goto land;
    case 10:
        if (func_80054E9C(&arg0->unk6C) == 0) {
            func_8007B9A8(arg0, 0xA, 1, (s32)func_8007EE94);
            goto wait;
        }
        return 1;
    case 12:
        func_8007B9A8(arg0, 0xD, 1, (s32)func_8007EE94);
        goto land;
    case 13:
        if (func_80054E9C(&arg0->unk6C) == 0) {
            func_8007B9A8(arg0, 0xD, 1, (s32)func_8007EE94);
            goto wait;
        }
        return 1;
    case 21:
        func_80054C40(&arg0->unk6C, 0, 1, 0x200);
        arg0->unk6C.unk2 = 4;
        arg0->unkD6 = 0;
        arg0->unkD4 = 0;
        return 1;
    }
    return 1;
}

/* AC1 fdat202 func_8007EF94 */
void func_80084608(MActor *a, s32 mode) {
    SVECTOR v;
    s32 orig;
    s32 k;
    s32 t;

    orig = mode;
    if (a->unk36 & 0x10) {
        mode = a->unk3C;
    }
    if (a->motion.mode == 0x16) {
        if (func_80054D7C((void *)&a->motion) != 0) {
            func_80054164((void *)&a->motion, (Sub8004DE88 *)a->unkCC);
            a->unkCC[0] <<= 6;
            a->unkCC[1] <<= 6;
            a->unkCC[2] <<= 6;
            goto air;
        }
    } else if (a->unk3D != 0xC0 && mode != 0x60 && mode != 0x61) {
        if (a->mode != 0x40 || a->unk3D != 0xB0) {
            if (a->unk2C - a->unk8.vy < 0x32) {
                goto boost;
            }
            {
                BActBlk *p;

                p = &D_801CF8F8;
                v.vx = a->unk8.vx;
                v.vy = a->unk8.vy + 0x32;
                v.vz = a->unk8.vz;
                p->unk23B0 = 1;
                k = func_80079AC4((void *)a, (s32)&v);
                p->unk23B0 = 0;
            }
            if (k != 0) {
                goto boost;
            }
            mode = 0x4B;
            a->unkCC[2] = 0;
            a->unkCC[0] = 0;
            a->unkCC[1] = 0x100;
            a->unk3C = 0x4B;
            a->mode = 0x4B;
            a->unk36 &= ~0x10;
        }
        a->unk15C = 0;
        a->unk148 = 0;
        D_8003EAA0->unk18 &= ~2;
        switch (a->motion.mode) {
        case 0x1:
        case 0x2:
        case 0x30:
            func_80080CC4((void *)a, 0x1A);
            return;
        case 0x3:
        case 0x4:
        case 0x34:
            func_80080CC4((void *)a, 0x20);
            return;
        case 0x5:
        case 0x6:
        case 0x35:
            func_80080CC4((void *)a, 0x21);
            return;
        case 0xE:
        case 0xF:
        case 0x31:
            func_80080CC4((void *)a, 0x1B);
            return;
        case 0x10:
        case 0x11:
        case 0x36:
            func_80080CC4((void *)a, 0x22);
            return;
        case 0x12:
        case 0x13:
        case 0x37:
            func_80080CC4((void *)a, 0x23);
            return;
        case 0x8:
        case 0x9:
        case 0x32:
            func_80080CC4((void *)a, 0x1C);
            return;
        case 0xB:
        case 0xC:
        case 0x33:
            func_80080CC4((void *)a, 0x1D);
            return;
        case 0x15:
            *(SVECTOR *)a->unkCC = D_8003EA48;
            if (a->unk3D == 2) {
                func_8007C150((void *)a, 0x1E, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008092C);
                k = 0x49;
            } else {
                func_8007C150((void *)a, 0x1F, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008092C);
                k = 0x4A;
            }
            a->unk3C = k;
            a->mode = k;
            return;
        case 0x2D:
        case 0x2E: {
            Actor *b = a;

            b->unk36 &= ~0x10;
            func_80080CC4((void *)b, 0x18);
            return;
        }
        }
        JTBL_PAD();
    boost:
        if ((D_8003EAA0->unk4 & D_8003EAA0->unk298) && a->unk3D != 0xB0 && D_8003EAA0->unk208 != 0
            && !(*(s32 *)&D_8003EAA0->unk18 & 3)) {
            D_8003EAA0->unkA = 5;
            switch (a->motion.mode) {
            case 0x1:
            case 0x2:
                func_80080D70(a, 0x30, 0x30);
                return;
            case 0x3:
            case 0x4:
                func_80080D70(a, 0x34, 0x31);
                return;
            case 0x5:
            case 0x6:
                func_80080D70(a, 0x35, 0x32);
                return;
            case 0xE:
            case 0xF:
                func_80080D70(a, 0x31, 0x35);
                return;
            case 0x10:
            case 0x11:
                func_80080D70(a, 0x36, 0x36);
                return;
            case 0x12:
            case 0x13:
                func_80080D70(a, 0x37, 0x37);
                return;
            case 0x8:
            case 0x9:
                func_80080D70(a, 0x32, 0x33);
                return;
            case 0xB:
            case 0xC:
                func_80080D70(a, 0x33, 0x34);
                return;
            }
            JTBL_PAD();
        }
    }
    switch (mode) {
    case 1:
        switch (a->motion.mode) {
        case 0x2:
        case 0x4:
        case 0x6:
        case 0x9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_8007B280((void *)a, 0x2, 1, 1, 0, 0, (s32)func_8007EBD0);
            a->motion.aux = 0x200;
            break;
        case 0x1:
            if (func_80054D7C((void *)&a->motion) != 0) {
                func_8007B280((void *)a, 0x2, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            } else {
                func_8007B280((void *)a, 0x1, 1, 0, 0, 0, (s32)func_8007EBD0);
            }
            break;
        case 0x3:
        case 0x5:
            func_8007B280((void *)a, 0x1, 1, 1, 0, 0, (s32)func_8007EBD0);
            a->motion.aux = 0x200;
            break;
        default:
            if (func_800844B8((void *)a) != 0) {
                func_8007B280((void *)a, 0x1, 1, 0, 0, 0, (s32)func_8007EBD0);
                a->motion.aux = 0x200;
            }
            break;
        }
        break;
    case 2:
        JTBL_PAD();
        switch (a->motion.mode) {
        case 0x2:
        case 0x4:
        case 0x6:
        case 0x9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_8007B280((void *)a, 0x4, 1, 1, 0, 0, (s32)func_8007EBD0);
            a->motion.aux = 0x200;
            break;
        case 0x3:
            if (func_80054D7C((void *)&a->motion) != 0) {
                func_8007B280((void *)a, 0x4, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            } else {
                func_8007B280((void *)a, 0x3, 1, 0, 0, 0, (s32)func_8007EBD0);
            }
            break;
        case 0x1:
        case 0x5:
            func_8007B280((void *)a, 0x3, 1, 1, 0, 0, (s32)func_8007EBD0);
            a->motion.aux = 0x200;
            break;
        default:
            if (func_800844B8((void *)a) != 0) {
                func_8007B280((void *)a, 0x3, 1, 0, 0, 0, (s32)func_8007EBD0);
                a->motion.aux = 0x200;
            }
            break;
        }
        break;
    case 3:
        JTBL_PAD();
        switch (a->motion.mode) {
        case 0x2:
        case 0x4:
        case 0x6:
        case 0x9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_8007B280((void *)a, 0x6, 1, 1, 0, 0, (s32)func_8007EBD0);
            a->motion.aux = 0x200;
            break;
        case 0x5:
            if (func_80054D7C((void *)&a->motion) != 0) {
                func_8007B280((void *)a, 0x6, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            } else {
                func_8007B280((void *)a, 0x5, 1, 0, 0, 0, (s32)func_8007EBD0);
            }
            break;
        case 0x1:
        case 0x3:
            func_8007B280((void *)a, 0x5, 1, 1, 0, 0, (s32)func_8007EBD0);
            a->motion.aux = 0x200;
            break;
        default:
            if (func_800844B8((void *)a) != 0) {
                func_8007B280((void *)a, 0x5, 1, 0, 0, 0, (s32)func_8007EBD0);
                a->motion.aux = 0x200;
            }
            break;
        }
        break;
    case 6:
        JTBL_PAD();
        switch (a->motion.mode) {
        case 0x2:
        case 0x4:
        case 0x6:
        case 0x9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_8007B280((void *)a, 0xF, 1, 1, 0, 0, (s32)func_8007EBD0);
            a->motion.aux = 0x200;
            break;
        case 0xE:
            if (func_80054D7C((void *)&a->motion) != 0) {
                func_8007B280((void *)a, 0xF, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            } else {
                func_8007B280((void *)a, 0xE, 1, 0, 0, 0, (s32)func_8007EBD0);
            }
            break;
        case 0x10:
        case 0x12:
            func_8007B280((void *)a, 0xE, 1, 1, 0, 0, (s32)func_8007EBD0);
            a->motion.aux = 0x200;
            break;
        default:
            if (func_800844B8((void *)a) != 0) {
                func_8007B280((void *)a, 0xE, 1, 0, 0, 0, (s32)func_8007EBD0);
                a->motion.aux = 0x200;
            }
            break;
        }
        break;
    case 7:
        switch (a->motion.mode) {
        case 0x2:
        case 0x4:
        case 0x6:
        case 0x9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_8007B280((void *)a, 0x11, 1, 1, 0, 0, (s32)func_8007EBD0);
            a->motion.aux = 0x200;
            break;
        case 0x10:
            if (func_80054D7C((void *)&a->motion) != 0) {
                func_8007B280((void *)a, 0x11, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            } else {
                func_8007B280((void *)a, 0x10, 1, 0, 0, 0, (s32)func_8007EBD0);
            }
            break;
        case 0xE:
        case 0x12:
            func_8007B280((void *)a, 0x10, 1, 1, 0, 0, (s32)func_8007EBD0);
            a->motion.aux = 0x200;
            break;
        default:
            if (func_800844B8((void *)a) != 0) {
                func_8007B280((void *)a, 0x10, 1, 0, 0, 0, (s32)func_8007EBD0);
                a->motion.aux = 0x200;
            }
            break;
        }
        break;
    case 8:
        switch (a->motion.mode) {
        case 0x2:
        case 0x4:
        case 0x6:
        case 0x9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_8007B280((void *)a, 0x13, 1, 1, 0, 0, (s32)func_8007EBD0);
            a->motion.aux = 0x200;
            break;
        case 0x12:
            if (func_80054D7C((void *)&a->motion) != 0) {
                func_8007B280((void *)a, 0x13, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            } else {
                func_8007B280((void *)a, 0x12, 1, 0, 0, 0, (s32)func_8007EBD0);
            }
            break;
        case 0xE:
        case 0x10:
            func_8007B280((void *)a, 0x12, 1, 1, 0, 0, (s32)func_8007EBD0);
            a->motion.aux = 0x200;
            break;
        default:
            if (func_800844B8((void *)a) != 0) {
                func_8007B280((void *)a, 0x12, 1, 0, 0, 0, (s32)func_8007EBD0);
                a->motion.aux = 0x200;
            }
            break;
        }
        break;
    case 4:
        switch (a->motion.mode) {
        case 0x2:
        case 0x4:
        case 0x6:
        case 0x9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_8007B280((void *)a, 0x9, 1, 1, 0, 0, (s32)func_8007EBD0);
            a->motion.aux = 0x200;
            break;
        case 0x8:
            if (func_80054D7C((void *)&a->motion) != 0) {
                func_8007B280((void *)a, 0x9, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            } else {
                func_8007B280((void *)a, 0x8, 1, 0, 0, 0, (s32)func_8007EBD0);
            }
            break;
        default:
            if (func_800844B8((void *)a) != 0) {
                func_8007B280((void *)a, 0x8, 1, 0, 0, 0, (s32)func_8007EBD0);
                a->motion.aux = 0x200;
            }
            break;
        }
        break;
    case 5:
        switch (a->motion.mode) {
        case 0x2:
        case 0x4:
        case 0x6:
        case 0x9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_8007B280((void *)a, 0xC, 1, 1, 0, 0, (s32)func_8007EBD0);
            a->motion.aux = 0x200;
            break;
        case 0xB:
            if (func_80054D7C((void *)&a->motion) != 0) {
                func_8007B280((void *)a, 0xC, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            } else {
                func_8007B280((void *)a, 0xB, 1, 0, 0, 0, (s32)func_8007EBD0);
            }
            break;
        default:
            if (func_800844B8((void *)a) != 0) {
                func_8007B280((void *)a, 0xB, 1, 0, 0, 0, (s32)func_8007EBD0);
                a->motion.aux = 0x200;
            }
            break;
        }
        break;
    case 0:
        if (func_800844B8((void *)a) != 0) {
            func_8007B124((void *)a, 0, 1, (s32)func_8007EAE0);
            a->motion.aux = 0x200;
        }
        break;
    case 9:
        if (a->unk3D == 3) {
            func_8007B1FC((void *)a, 0x15, 1, 2, D_8003EAA0->unk20C, D_8003EAA0->unk20E, (s32)func_8007F02C);
            break;
        }
        if (a->motion.mode == 0x15) {
            func_8007B0F4((void *)a, 2, (s32)func_8007F02C);
            a->motion.val = 1;
            a->motion.unk2 = 1;
            break;
        }
        if (func_800844B8((void *)a) == 0) {
            break;
        }
        func_8007B1FC((void *)a, 0x15, 1, 2, D_8003EAA0->unk20C, D_8003EAA0->unk20E, (s32)func_8007F02C);
        break;
    case 0xA:
        if (a->unk3D != 2) {
            if (a->motion.mode == 0x15) {
                func_8007B0F4((void *)a, 3, (s32)func_8007F130);
                a->motion.val = 1;
                a->motion.unk2 = 1;
                break;
            }
            if (func_800844B8((void *)a) == 0) {
                break;
            }
        }
        func_8007B1FC((void *)a, 0x15, 1, 3, -D_8003EAA0->unk20C, -D_8003EAA0->unk20E, (s32)func_8007F130);
        break;
    case 0x40:
        if (a->unk3D != 0xC0) {
            if (func_800844B8((void *)a) == 0) {
                break;
            }
            if (a->motion.mode == 0x38) {
                func_8007B61C((void *)a, 0x16, 1, 0xFF, (s32)((u8 *)D_8003EAA0->unk44 + 0xC), (s32)func_8007EBD0);
                a->motion.aux = 0x400;
            } else {
                func_8007B61C((void *)a, 0x16, 1, 0xFF, (s32)((u8 *)D_8003EAA0->unk44 + 0xC), (s32)func_8007EBD0);
            }
            break;
        }
    air:
        func_8007C150((void *)a, 0x19, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008092C);
        break;
    case 0x41:
        func_8007C150((void *)a, 0x1A, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008092C);
        break;
    case 0x42:
        func_8007C150((void *)a, 0x20, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008092C);
        break;
    case 0x43:
        func_8007C150((void *)a, 0x21, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008092C);
        break;
    case 0x44:
        func_8007C150((void *)a, 0x1B, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008092C);
        break;
    case 0x45:
        func_8007C150((void *)a, 0x22, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008092C);
        break;
    case 0x46:
        func_8007C150((void *)a, 0x23, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008092C);
        break;
    case 0x47:
        func_8007C150((void *)a, 0x1C, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008092C);
        break;
    case 0x48:
        func_8007C150((void *)a, 0x1D, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008092C);
        break;
    case 0x49:
        func_8007C150((void *)a, 0x1E, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008092C);
        break;
    case 0x4A:
        func_8007C150((void *)a, 0x1F, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008092C);
        break;
    case 0x4B:
        func_8007C150((void *)a, 0x18, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008092C);
        break;
    case 0x60:
        func_8007F294((void *)a);
        if (a->motion.mode != 0x17) {
            a->unk15C = 0;
            a->unk148 = 0;
            func_800530D4(0xE, (void *)&a->unk8, 0x3C, 0);
        }
        switch (orig) {
        case 1:
            func_8007B280((void *)a, 2, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            mode = orig;
            a->motion.aux = 0x200;
            a->unk36 &= ~0x10;
            break;
        case 2:
            func_8007B280((void *)a, 4, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            mode = orig;
            a->motion.aux = 0x200;
            a->unk36 &= ~0x10;
            break;
        case 3:
            func_8007B280((void *)a, 6, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            mode = orig;
            a->motion.aux = 0x200;
            a->unk36 &= ~0x10;
            break;
        case 6:
            func_8007B280((void *)a, 0xF, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            mode = orig;
            a->motion.aux = 0x200;
            a->unk36 &= ~0x10;
            break;
        case 7:
            func_8007B280((void *)a, 0x11, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            mode = orig;
            a->motion.aux = 0x200;
            a->unk36 &= ~0x10;
            break;
        case 8:
            func_8007B280((void *)a, 0x13, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            mode = orig;
            a->motion.aux = 0x200;
            a->unk36 &= ~0x10;
            break;
        case 4:
            func_8007B280((void *)a, 9, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            mode = orig;
            a->motion.aux = 0x200;
            a->unk36 &= ~0x10;
            break;
        case 5:
            func_8007B280((void *)a, 0xC, 1, 0, 2, (s32)D_8003EAA0->unk44, (s32)func_8007EBD0);
            mode = orig;
            a->motion.aux = 0x200;
            a->unk36 &= ~0x10;
            break;
        case 9:
            func_8007B1FC((void *)a, 0x15, 1, 2, D_8003EAA0->unk20C, D_8003EAA0->unk20E, (s32)func_8007F02C);
            mode = orig;
            a->unk36 &= ~0x10;
            break;
        case 0xA:
            func_8007B1FC((void *)a, 0x15, 1, 3, -D_8003EAA0->unk20C, -D_8003EAA0->unk20E, (s32)func_8007F130);
            mode = orig;
            a->unk36 &= ~0x10;
            break;
        default:
            if (a->motion.mode == 0x17) {
                if (func_80054E9C((void *)&a->motion) != 0) {
                    a->unk36 &= ~0x10;
                    func_8007B124((void *)a, 0, 1, (s32)func_8007EAE0);
                    a->motion.aux = 0x200;
                } else {
                    func_8007B190((void *)a, 0x17, 1, (s32)func_8007EB58);
                    a->motion.aux = 0x200;
                }
            } else {
                func_8007B190((void *)a, 0x17, 1, (s32)func_8007EB58);
                *(SVECTOR *)a->unkCC = D_8003EA48;
                a->motion.aux = 0x200;
            }
            break;
        }
        break;
    case 0x61:
        if (a->motion.mode == 0x24) {
            if (func_80054E9C((void *)&a->motion) != 0) {
                a->unk36 &= ~0x10;
                func_8007B124((void *)a, 0, 1, (s32)func_8007EAE0);
            } else {
                func_8007B190((void *)a, 0x24, 1, (s32)func_8007EB58);
            }
        } else {
            a->unk15C = 0;
            a->unk148 = 0;
            func_8007B190((void *)a, 0x24, 1, (s32)func_8007EB58);
            func_80054CF0((void *)&a->motion, 1, (s32)((u8 *)D_8003EAA0->unk44 + 8));
            *(SVECTOR *)a->unkCC = D_8003EA48;
            if (a->unk2E <= a->unk8.vy && a->unk2E >= a->unk8.vy - a->height) {
                func_8007D0E8((void *)a, 0x64, 5, 0x12C, 0x2BC, 0x64, 0x12C, 0x40);
            }
        }
        break;
    case 0x30:
        func_8007BEAC((void *)a, 0x30, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
        break;
    case 0x31:
        func_8007BEAC((void *)a, 0x34, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
        break;
    case 0x32:
        func_8007BEAC((void *)a, 0x35, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
        break;
    case 0x35:
        func_8007BEAC((void *)a, 0x31, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
        break;
    case 0x36:
        func_8007BEAC((void *)a, 0x36, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
        break;
    case 0x37:
        func_8007BEAC((void *)a, 0x37, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
        break;
    case 0x33:
        func_8007BEAC((void *)a, 0x32, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
        break;
    case 0x34:
        func_8007BEAC((void *)a, 0x33, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
        break;
    case 0x38:
        if (abs(a->unkCC[0]) >= 0x15 || abs(a->unkCC[2]) >= 0x15) {
            k = -func_8002A4B4(a->unkCC[0], a->unkCC[2]);
            t = k - a->unk10.vy;
            k = t + 0x100;
            k >>= 9;
            switch (k & 7) {
            case 0:
                func_8007BEAC((void *)a, 0x31, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
                break;
            case 1:
                func_8007BEAC((void *)a, 0x37, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
                break;
            case 2:
                func_8007BEAC((void *)a, 0x33, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
                break;
            case 3:
                func_8007BEAC((void *)a, 0x35, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
                break;
            case 4:
                func_8007BEAC((void *)a, 0x30, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
                break;
            case 5:
                func_8007BEAC((void *)a, 0x34, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
                break;
            case 6:
                func_8007BEAC((void *)a, 0x32, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
                break;
            case 7:
                func_8007BEAC((void *)a, 0x36, 1, 0x200, (Sub8004DE88 *)a->unkCC, func_8008053C);
                break;
            }
        } else {
            func_8007B124((void *)a, 0, 1, (s32)func_8007EAE0);
            func_8007F294((void *)a);
            a->motion.aux = 0x200;
        }
        break;
    case 0x20:
        if (a->motion.mode == 0x38 && func_80054E9C((void *)&a->motion) != 0) {
            a->unk36 &= ~0x10;
            func_80080E04();
        }
        func_80078958(1);
        if (a->motion.mode != 0x38 || a->motion.frame < 7) {
            func_8007B280((void *)a, 0x38, 1, 0, 0, 0, (s32)func_8007F8C8);
        } else {
            if (a->motion.frame == 7) {
                func_80014AE8(a->unk10.vy, a->unkCC);
            }
            func_8007F494(a, 0x38, func_8007F8C8);
        }
        func_80078958(0);
        a->motion.aux = 0x400;
        break;
    case 0x21:
        if (a->motion.mode == 0x2F && func_80054E9C((void *)&a->motion) != 0) {
            a->unk36 &= ~0x10;
            func_80080E04();
        }
        func_8007C150((void *)a, 0x2F, 1, 0x400, (Sub8004DE88 *)a->unkCC, func_8007FFE4);
        break;
    case 0x22:
        if (a->motion.mode != 0x2D && a->motion.mode != 0x2E) {
            *(SVECTOR *)a->unkCC = D_8003EA48;
        }
        func_8007BCF4(a, D_8003EAA0->unk12, 1, a->unkCC, func_8007F160);
        break;
    case 0x23:
        if (a->motion.val < 0) {
            if (func_80054E9C((void *)&a->motion) != 0) {
                a->unk36 &= ~0x10;
            }
            func_8007BCF4(a, D_8003EAA0->unk12, -1, a->unkCC, func_8007F160);
        } else {
            func_8007BCF4(a, D_8003EAA0->unk12, 1, a->unkCC, func_8007F160);
            a->motion.val = -1;
            a->motion.unk6 = a->width;
            a->motion.unk8 = a->height;
        }
        break;
    case 0x80:
        func_8007C508(a, a->motion.mode, 1, 0x400, a->unkCC, -1, func_80080C4C);
        break;
    case 0x81:
        func_8007C4B8((void *)a, a->motion.mode, 0x400, (Sub8004DE88 *)a->unkCC, -1, func_8008092C);
        break;
    }
    if (!(a->unk36 & 0x10)) {
        a->unk3C = mode;
    }
}

/* AC1 fdat203 func_8007F414: the player actor's message handler with its boost (a sibling of func_80080FE4): on message 0 it
   picks the next motion from the direction buttons. Boosting (0xB0) it counts unk12 down while the
   button is held (0x30-0x37 reset it to 5; at 0 it coasts, 0x38), and up from -6 once let go; pressed
   again, it takes off (0x40). In the air (0xC0) it picks 0x41-0x4B; on foot 1-0xA, or takes off. */
s32 func_80085EEC(MActor *a, s32 msg, ...) {
    if (msg != 0) {
        return 0;
    }
    if (!(D_8003EAA0->unk4 & D_8003EAA0->unk298)) {
        D_8003EAA0->unk18 &= ~2;
    }
    if (a->motion.mode == 0x16) {
        return 0;
    }
    if (a->unk3D == 0xB0) {
        if (D_8003EAA0->unkA >= 0) {
            if ((D_8003EAA0->unk4 & D_8003EAA0->unk298) && !(D_8003EAA0->unk18 & 1)) {
                if ((D_8003EAA0->unk4 & (D_8003EAA0->unk28E | D_8003EAA0->unk29E)) == (D_8003EAA0->unk28E | D_8003EAA0->unk29E)) {
                    a->mode = 0x31;
                set:
                    D_8003EAA0->unkA = 5;
                    return 0;
                }
                if ((D_8003EAA0->unk4 & (D_8003EAA0->unk28E | D_8003EAA0->unk2A2)) == (D_8003EAA0->unk28E | D_8003EAA0->unk2A2)) {
                    a->mode = 0x32;
                    goto set;
                }
                if ((D_8003EAA0->unk4 & (D_8003EAA0->unk290 | D_8003EAA0->unk29E)) == (D_8003EAA0->unk290 | D_8003EAA0->unk29E)) {
                    a->mode = 0x36;
                    goto set;
                }
                if ((D_8003EAA0->unk4 & (D_8003EAA0->unk290 | D_8003EAA0->unk2A2)) == (D_8003EAA0->unk290 | D_8003EAA0->unk2A2)) {
                    a->mode = 0x37;
                    goto set;
                }
                if (D_8003EAA0->unk4 & D_8003EAA0->unk28E) {
                    a->mode = 0x30;
                    goto set;
                }
                if (D_8003EAA0->unk4 & D_8003EAA0->unk290) {
                    a->mode = 0x35;
                    goto set;
                }
                if (D_8003EAA0->unk4 & D_8003EAA0->unk29E) {
                    a->mode = 0x33;
                    goto set;
                }
                if (D_8003EAA0->unk4 & D_8003EAA0->unk2A2) {
                    a->mode = 0x34;
                    goto set;
                }
                if (D_8003EAA0->unkA == 0) {
                    D_8003EAA0->unk18 |= 2;
                    a->mode = 0x38;
                    return 0;
                }
                D_8003EAA0->unkA--;
            } else {
                D_8003EAA0->unkA = -6;
                goto end;
            }
        } else if ((D_8003EAA0->unk4 & D_8003EAA0->unk298) && !(D_8003EAA0->unk18 & 1)) {
            a->unkCC[1] = -D_8003EAA0->unk202 / 4;
            a->mode = 0x40;
            D_8003EAA0->unkA = 0;
            return 0;
        } else if (D_8003EAA0->unkA == -1) {
            a->mode = 0x38;
            goto ret;
        } else {
            D_8003EAA0->unkA++;
        }
        return 0;
    } else if (a->unk3D == 0xC0) {
        if ((D_8003EAA0->unk4 & (D_8003EAA0->unk28E | D_8003EAA0->unk29E)) == (D_8003EAA0->unk28E | D_8003EAA0->unk29E)) {
            a->mode = 0x42;
        ret:
            return 0;
        } else if ((D_8003EAA0->unk4 & (D_8003EAA0->unk28E | D_8003EAA0->unk2A2)) == (D_8003EAA0->unk28E | D_8003EAA0->unk2A2)) {
            a->mode = 0x43;
            return 0;
        } else if ((D_8003EAA0->unk4 & (D_8003EAA0->unk290 | D_8003EAA0->unk29E)) == (D_8003EAA0->unk290 | D_8003EAA0->unk29E)) {
            a->mode = 0x45;
            return 0;
        } else if ((D_8003EAA0->unk4 & (D_8003EAA0->unk290 | D_8003EAA0->unk2A2)) == (D_8003EAA0->unk290 | D_8003EAA0->unk2A2)) {
            a->mode = 0x46;
            return 0;
        } else if (D_8003EAA0->unk4 & D_8003EAA0->unk28E) {
            a->mode = 0x41;
            return 0;
        } else if (D_8003EAA0->unk4 & D_8003EAA0->unk290) {
            a->mode = 0x44;
            return 0;
        } else if (D_8003EAA0->unk4 & D_8003EAA0->unk29E) {
            a->mode = 0x47;
            return 0;
        } else if (D_8003EAA0->unk4 & D_8003EAA0->unk2A2) {
            a->mode = 0x48;
            return 0;
        } else if (D_8003EAA0->unk4 & D_8003EAA0->unk292) {
            a->mode = 0x49;
            return 0;
        } else if (D_8003EAA0->unk4 & D_8003EAA0->unk294) {
            a->mode = 0x4A;
            return 0;
        } else if (D_8003EAA0->unk4 & D_8003EAA0->unk298) {
        fire:
            a->mode = 0x40;
            return 0;
        } else {
            a->mode = 0x4B;
            return 0;
        }
    } else {
        if ((D_8003EAA0->unk4 & (D_8003EAA0->unk28E | D_8003EAA0->unk29E)) == (D_8003EAA0->unk28E | D_8003EAA0->unk29E)) {
            a->mode = 2;
            return 0;
        } else if ((D_8003EAA0->unk4 & (D_8003EAA0->unk28E | D_8003EAA0->unk2A2)) == (D_8003EAA0->unk28E | D_8003EAA0->unk2A2)) {
            a->mode = 3;
            return 0;
        } else if ((D_8003EAA0->unk4 & (D_8003EAA0->unk290 | D_8003EAA0->unk29E)) == (D_8003EAA0->unk290 | D_8003EAA0->unk29E)) {
            a->mode = 7;
            return 0;
        } else if ((D_8003EAA0->unk4 & (D_8003EAA0->unk290 | D_8003EAA0->unk2A2)) == (D_8003EAA0->unk290 | D_8003EAA0->unk2A2)) {
            a->mode = 8;
            return 0;
        } else if (D_8003EAA0->unk4 & D_8003EAA0->unk28E) {
            a->mode = 1;
            return 0;
        } else if (D_8003EAA0->unk4 & D_8003EAA0->unk290) {
            a->mode = 6;
            return 0;
        } else if (D_8003EAA0->unk4 & D_8003EAA0->unk29E) {
            a->mode = 4;
            return 0;
        } else if (D_8003EAA0->unk4 & D_8003EAA0->unk2A2) {
            a->mode = 5;
            return 0;
        } else if (D_8003EAA0->unk4 & D_8003EAA0->unk292) {
            a->mode = 9;
            return 0;
        } else if (D_8003EAA0->unk4 & D_8003EAA0->unk294) {
            a->mode = 0xA;
            return 0;
        } else if (a->unk3C != 0x60 && !(D_8003EAA0->unk18 & 2) && (D_8003EAA0->unk4 & D_8003EAA0->unk298)) {
            goto fire;
        } else {
            D_8003EAA0->unkA = 0;
            a->mode = 0;
            return 0;
        }
    }
end:
    return 0;
}

/* AC1 fdat202 func_8006DA78 */
void func_800863D4(void) {
    func_80083628();
}

/* AC1 fdat202 func_80080D20 */
void func_800863F4(BActor *arg0) {
    arg0->unk58 = func_80084608;
    arg0->unk5C = func_80085EEC;
    arg0->unk64 = func_800831A8;
    arg0->unk60 = func_800863D4;
    if (arg0->unk5C != NULL) {
        ((void (*)())arg0->unk5C)(arg0, 0);
    }
    if (arg0->unk58 != NULL) {
        arg0->unk58(arg0, arg0->mode);
    }
}

/* AC1 fdat204 func_8007F684: the walk on the ground: the velocity unkD4/unkD8 pushed along the heading
   the motion names (1-8, capped at the top speed) or eased toward 0; unk116 eases to the speed; a
   thrust effect at one of the player's part pairs while moving on the ground. */
void func_80086470(BActor *a) {
    SVECTOR v;
    s32 d;
    u8 *t;

    func_8007EA00(a, D_8003EAA0->unk20C, D_8003EAA0->unk20E);
    switch (a->unk45) {
    case 1:
        func_80014AE8(a->unk10.unk2, &v);
    accel:
        a->unkD4 += (v.vx * D_8003EAA0->unk208) >> 12;
        a->unkD8 += (v.vz * D_8003EAA0->unk208) >> 12;
        d = func_80028E74(a->unkD4 * a->unkD4 + a->unkD8 * a->unkD8);
        if (D_8003EAA0->unk20A < d) {
            a->unkD4 = (a->unkD4 * D_8003EAA0->unk20A) / d;
            a->unkD8 = (a->unkD8 * D_8003EAA0->unk20A) / d;
        }
        break;
    case 2:
        func_80014AE8(a->unk10.unk2 + 0x200, &v);
        goto accel;
    case 3:
        func_80014AE8(a->unk10.unk2 - 0x200, &v);
        goto accel;
    case 6:
        func_80014AE8(a->unk10.unk2 + 0x800, &v);
        goto accel;
    case 7:
        func_80014AE8(a->unk10.unk2 + 0x600, &v);
        goto accel;
    case 8:
        func_80014AE8(a->unk10.unk2 + 0xA00, &v);
        goto accel;
    case 4:
        func_80014AE8(a->unk10.unk2 + 0x400, &v);
        goto accel;
    case 5:
        func_80014AE8(a->unk10.unk2 - 0x400, &v);
        goto accel;
    default:
        d = func_80014790(&a->unkD4, D_8003EAA0->unk208, D_8003EAA0->unk20A, &a->unkD4);
        break;
    }
    a->unk116 = func_800137A8(a->unk116, d, 0x200);
    if (d != 0 && a->unk2E <= a->unk8.unk2 && a->unk2E >= a->unk8.unk2 - a->height && D_8003EAA0->unk2AD != 0) {
        t = D_8003EAA0->parts[D_801CF8F8.unk23AC % D_8003EAA0->unk2AD];
        func_8007CED4(a, t[0], t[1], 0, 0x8C, (func_8002C0F4() & 0x7F) + 0xFA, 0x42, D_801CF8F8.unk23A8 + 0x1F00);
    }
    if (func_80055308(&a->unk6C, &a->unk8) == 0) {
        if (a->unk58 != NULL) {
            a->unk58(a, a->mode);
        }
    }
}

/* AC1 fdat202 func_80081088: motion mode 0xB0 (tick func_80086470) with clip arg1 or, for -1, just its value,
   launched along arg4 lifted by half its horizontal length. */
void func_80086760(BActor *arg0, s32 arg1, s32 arg2, s32 arg3, Sub8004DE88 *arg4) {
    SVECTOR v;
    u8 unused[8];
    SVECTOR w;
    SVECTOR u;
    SVECTOR p;
    s32 r;

    func_8007B0F4(arg0, 0xB0, (s32)func_80086470);
    if (arg1 != -1) {
        func_80054C40(&arg0->unk6C, arg1, arg2, arg3);
    } else {
        ((MotionCh *)&arg0->unk6C)->val = arg2;
    }
    v.vx = arg4->unk0 >> 6;
    v.vz = arg4->unk4 >> 6;
    v.vy = func_80028E74(v.vx * v.vx + v.vz * v.vz) >> 1;
    r = func_80054338(&v, &w, arg0->width - (arg0->width >> 2),
                      arg0->height - (arg0->height >> 2), ((MotionCh *)&arg0->unk6C)->unk4[0]);
    v = w;
    p.vx = arg0->unk8.unk0 + w.vx;
    p.vy = arg0->unk8.unk2 + w.vy;
    p.vz = arg0->unk8.unk4 + w.vz;
    if (func_80079344(arg0, &p, &v, 0) != NULL) {
        if (v.vy <= 0) {
            w.vy = 0;
        }
        v = w;
    }
    if (func_800794E0(arg0, &arg0->unk8, (Sub8004DE88 *)&u, (Sub8004DE88 *)&w) != 0) {
        if (ABS(v.vx - w.vx) >= 7) {
            arg4->unk0 = (w.vx << 6) / r;
        }
        if (ABS(v.vz - w.vz) >= 7) {
            arg4->unk4 = (w.vz << 6) / r;
        }
        arg4->unk2 = (w.vy << 6) / r;
    }
    func_800542CC((MotionCh *)&arg0->unk6C, r, &w);
}

/* AC1 fdat202 func_80081318 */
s32 func_800869EC(BActor *arg0) {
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
        if (arg0->unkD4 != 0 || arg0->unkD8 != 0) {
            func_80086760(arg0, 0, 0, 0x100, (Sub8004DE88 *)&arg0->unkD4);
            return 0;
        }
        break;
    case 21:
        func_80054C40(&arg0->unk6C, 0, 1, 0x200);
        arg0->unk6C.unk2 = 4;
        arg0->unkD6 = 0;
        arg0->unkD4 = 0;
        return 1;
    }
    return 1;
}

/* AC1 fdat204 func_8007FCC8: the player actor's motion selector (case 9 has its call twice in MOA). */
void func_80086AAC(BActor *a, s32 mode) {
    SVECTOR v;
    s32 k;

    if (a->unk36 & 0x10) {
        mode = a->unk45;
    }
    if (((MotionCh *)&a->unk6C)->mode == 0x16) {
        if (func_80054D7C(&a->unk6C) != 0) {
            func_80054164(&a->unk6C, &a->unkD4);
            a->unkD4 <<= 6;
            a->unkD6 <<= 6;
            a->unkD8 <<= 6;
            goto air;
        }
    } else if (a->unk46 != 0xC0 && mode != 0x60 && mode != 0x61) {
        if (a->mode != 0x40) {
            if (a->unk2C - a->unk8.unk2 >= 0x32) {
                v.vx = a->unk8.unk0;
                v.vy = a->unk8.unk2 + 0x32;
                v.vz = a->unk8.unk4;
                if (a->unk46 != 0xB0 || (a->unkD4 == 0 && a->unkD8 == 0)) {
                    D_801CF8F8.unk23B0 = 1;
                }
                k = func_80079AC4(a, (s32)&v);
                D_801CF8F8.unk23B0 = 0;
                if (k != 0) {
                    goto modes;
                }
                mode = 0x4B;
                a->unkD8 = 0;
                a->unkD4 = 0;
                a->unkD6 = 0x100;
                a->unk45 = 0x4B;
                a->mode = 0x4B;
                a->unk36 &= ~0x10;
            } else {
                goto modes;
            }
        }
        a->unk150 = 0;
        a->unk164 = 0;
        D_8003EAA0->unk18 &= ~2;
        switch (((MotionCh *)&a->unk6C)->mode) {
        case 0:
            break;
        case 2:
            a->unkD6 = 0;
            func_80080CC4(a, 0x1A);
            return;
        case 4:
            a->unkD6 = 0;
            func_80080CC4(a, 0x20);
            return;
        case 6:
            a->unkD6 = 0;
            func_80080CC4(a, 0x21);
            return;
        case 0xF:
            a->unkD6 = 0;
            func_80080CC4(a, 0x1B);
            return;
        case 0x11:
            a->unkD6 = 0;
            func_80080CC4(a, 0x22);
            return;
        case 0x13:
            a->unkD6 = 0;
            func_80080CC4(a, 0x23);
            return;
        case 9:
            a->unkD6 = 0;
            func_80080CC4(a, 0x1C);
            return;
        case 0xC:
            a->unkD6 = 0;
            func_80080CC4(a, 0x1D);
            return;
        case 0x15:
            *(SVECTOR *)&a->unkD4 = D_8003EA48;
            if (a->unk46 == 2) {
                func_8007C150(a, 0x1E, 1, 0x200, &a->unkD4, func_8008092C);
                k = 0x49;
            } else {
                func_8007C150(a, 0x1F, 1, 0x200, &a->unkD4, func_8008092C);
                k = 0x4A;
            }
            a->unk45 = k;
            a->mode = k;
            return;
        }
    }
modes:
    switch (mode) {
    case 1:
        switch (((MotionCh *)&a->unk6C)->mode) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_80086760(a, 2, 0, 0x100, &a->unkD4);
            break;
        default:
            if (func_800869EC(a) != 0) {
                func_80086760(a, 2, 0, 0x100, &a->unkD4);
            }
            break;
        }
        break;
    case 2:
        switch (((MotionCh *)&a->unk6C)->mode) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_80086760(a, 4, 0, 0x100, &a->unkD4);
            break;
        default:
            if (func_800869EC(a) != 0) {
                func_80086760(a, 4, 0, 0x100, &a->unkD4);
            }
            break;
        }
        break;
    case 3:
        switch (((MotionCh *)&a->unk6C)->mode) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_80086760(a, 6, 0, 0x100, &a->unkD4);
            break;
        default:
            if (func_800869EC(a) != 0) {
                func_80086760(a, 6, 0, 0x100, &a->unkD4);
            }
            break;
        }
        break;
    case 6:
        switch (((MotionCh *)&a->unk6C)->mode) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_80086760(a, 0xF, 0, 0x100, &a->unkD4);
            break;
        default:
            if (func_800869EC(a) != 0) {
                func_80086760(a, 0xF, 0, 0x100, &a->unkD4);
            }
            break;
        }
        break;
    case 7:
        switch (((MotionCh *)&a->unk6C)->mode) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_80086760(a, 0x11, 0, 0x100, &a->unkD4);
            break;
        default:
            if (func_800869EC(a) != 0) {
                func_80086760(a, 0x11, 0, 0x100, &a->unkD4);
            }
            break;
        }
        break;
    case 8:
        switch (((MotionCh *)&a->unk6C)->mode) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_80086760(a, 0x13, 0, 0x100, &a->unkD4);
            break;
        default:
            if (func_800869EC(a) != 0) {
                func_80086760(a, 0x13, 0, 0x100, &a->unkD4);
            }
            break;
        }
        break;
    case 4:
        switch (((MotionCh *)&a->unk6C)->mode) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_80086760(a, 9, 0, 0x100, &a->unkD4);
            break;
        default:
            if (func_800869EC(a) != 0) {
                func_80086760(a, 9, 0, 0x100, &a->unkD4);
            }
            break;
        }
        break;
    case 5:
        switch (((MotionCh *)&a->unk6C)->mode) {
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_80086760(a, 0xC, 0, 0x100, &a->unkD4);
            break;
        default:
            if (func_800869EC(a) != 0) {
                func_80086760(a, 0xC, 0, 0x100, &a->unkD4);
            }
            break;
        }
        break;
    case 0:
        switch (((MotionCh *)&a->unk6C)->mode) {
        default:
            if (func_800869EC(a) == 0) {
                break;
            }
        case 0:
        case 2:
        case 4:
        case 6:
        case 9:
        case 0xC:
        case 0xF:
        case 0x11:
        case 0x13:
            func_80086760(a, 0, 0, 0x100, &a->unkD4);
            break;
        }
        break;
    case 9:
        if (a->unk46 == 3) {
            func_8007B1FC(a, 0x15, 1, 2, D_8003EAA0->unk20C, D_8003EAA0->unk20E, (s32)func_8007F02C);
        } else if (((MotionCh *)&a->unk6C)->mode == 0x15) {
            func_8007B0F4(a, 2, (s32)func_8007F02C);
            ((MotionCh *)&a->unk6C)->val = 1;
            ((MotionCh *)&a->unk6C)->unk2 = 1;
        } else if (func_800869EC(a) != 0) {
            func_8007B1FC(a, 0x15, 1, 2, D_8003EAA0->unk20C, D_8003EAA0->unk20E, (s32)func_8007F02C);
        }
        break;
    case 0xA:
        if (a->unk46 != 2) {
            if (((MotionCh *)&a->unk6C)->mode == 0x15) {
                func_8007B0F4(a, 3, (s32)func_8007F130);
                ((MotionCh *)&a->unk6C)->val = 1;
                ((MotionCh *)&a->unk6C)->unk2 = 1;
                break;
            }
            if (func_800869EC(a) == 0) {
                break;
            }
        }
        func_8007B1FC(a, 0x15, 1, 3, -D_8003EAA0->unk20C, -D_8003EAA0->unk20E, (s32)func_8007F130);
        break;
    case 0x40:
        if (a->unk46 != 0xC0) {
            if (D_8003EAA0->unk278 == 1) {
                a->unkD6 = 0;
            } else {
                if (func_800869EC(a) == 0) {
                    break;
                }
                if (((MotionCh *)&a->unk6C)->mode == 0x38) {
                    func_8007B61C(a, 0x16, 1, 0xFF, (s32)((u8 *)D_8003EAA0->unk44 + 0xC), (s32)func_8007EBD0);
                    ((MotionCh *)&a->unk6C)->aux = 0x400;
                } else {
                    func_8007B61C(a, 0x16, 1, 0xFF, (s32)((u8 *)D_8003EAA0->unk44 + 0xC), (s32)func_8007EBD0);
                }
                break;
            }
        }
    air:
        func_8007C150(a, 0x19, 1, 0x200, &a->unkD4, func_8008092C);
        break;
    case 0x41:
        func_8007C150(a, 0x1A, 1, 0x200, &a->unkD4, func_8008092C);
        break;
    case 0x42:
        func_8007C150(a, 0x20, 1, 0x200, &a->unkD4, func_8008092C);
        break;
    case 0x43:
        func_8007C150(a, 0x21, 1, 0x200, &a->unkD4, func_8008092C);
        break;
    case 0x44:
        func_8007C150(a, 0x1B, 1, 0x200, &a->unkD4, func_8008092C);
        break;
    case 0x45:
        func_8007C150(a, 0x22, 1, 0x200, &a->unkD4, func_8008092C);
        break;
    case 0x46:
        func_8007C150(a, 0x23, 1, 0x200, &a->unkD4, func_8008092C);
        break;
    case 0x47:
        func_8007C150(a, 0x1C, 1, 0x200, &a->unkD4, func_8008092C);
        break;
    case 0x48:
        func_8007C150(a, 0x1D, 1, 0x200, &a->unkD4, func_8008092C);
        break;
    case 0x49:
        func_8007C150(a, 0x1E, 1, 0x200, &a->unkD4, func_8008092C);
        break;
    case 0x4A:
        func_8007C150(a, 0x1F, 1, 0x200, &a->unkD4, func_8008092C);
        break;
    case 0x4B:
        func_8007C150(a, 0x18, 1, 0x200, &a->unkD4, func_8008092C);
        break;
    case 0x60:
        func_8007F294(a);
        if (((MotionCh *)&a->unk6C)->mode != 0x17) {
            a->unk164 = 0;
            a->unk150 = 0;
            func_800530D4(0xE, &a->unk8, 0x3C, 0);
        }
        switch (((MotionCh *)&a->unk6C)->mode) {
        case 0x18:
        case 0x19:
            func_80086760(a, 0, 0, 0x100, &a->unkD4);
            mode = 0;
            a->unk36 &= ~0x10;
            break;
        case 0x1A:
            func_80086760(a, 2, 0, 0x100, &a->unkD4);
            mode = 1;
            a->unk36 &= ~0x10;
            break;
        case 0x20:
            func_80086760(a, 4, 0, 0x100, &a->unkD4);
            mode = 2;
            a->unk36 &= ~0x10;
            break;
        case 0x21:
            func_80086760(a, 6, 0, 0x100, &a->unkD4);
            mode = 3;
            a->unk36 &= ~0x10;
            break;
        case 0x1B:
            func_80086760(a, 0xF, 0, 0x100, &a->unkD4);
            mode = 6;
            a->unk36 &= ~0x10;
            break;
        case 0x22:
            func_80086760(a, 0x11, 0, 0x100, &a->unkD4);
            mode = 7;
            a->unk36 &= ~0x10;
            break;
        case 0x23:
            func_80086760(a, 0x13, 0, 0x100, &a->unkD4);
            mode = 8;
            a->unk36 &= ~0x10;
            break;
        case 0x1C:
            func_80086760(a, 9, 0, 0x100, &a->unkD4);
            mode = 4;
            a->unk36 &= ~0x10;
            break;
        case 0x1D:
            func_80086760(a, 0xC, 0, 0x100, &a->unkD4);
            mode = 5;
            a->unk36 &= ~0x10;
            break;
        case 0x1E:
            func_8007B1FC(a, 0x15, 1, 2, D_8003EAA0->unk20C, D_8003EAA0->unk20E, (s32)func_8007F02C);
            mode = 9;
            a->unk36 &= ~0x10;
            break;
        case 0x1F:
            func_8007B1FC(a, 0x15, 1, 3, -D_8003EAA0->unk20C, -D_8003EAA0->unk20E, (s32)func_8007F130);
            mode = 0xA;
            a->unk36 &= ~0x10;
            break;
        default:
            if (((MotionCh *)&a->unk6C)->mode == 0x17) {
                if (func_80054E9C(&a->unk6C) != 0) {
                    a->unk36 &= ~0x10;
                    func_80086760(a, 0, 0, 0x100, &a->unkD4);
                    ((MotionCh *)&a->unk6C)->aux = 0x200;
                } else {
                    func_8007B190(a, 0x17, 1, (s32)func_8007EB58);
                    ((MotionCh *)&a->unk6C)->aux = 0x200;
                }
            } else {
                func_8007B190(a, 0x17, 1, (s32)func_8007EB58);
                *(SVECTOR *)&a->unkD4 = D_8003EA48;
                ((MotionCh *)&a->unk6C)->aux = 0x200;
            }
            break;
        }
        break;
    case 0x61:
        func_8007F294(a);
        if (((MotionCh *)&a->unk6C)->mode == 0x24) {
            if (func_80054E9C(&a->unk6C) != 0) {
                mode = 0;
                a->unk36 &= ~0x10;
                func_80086760(a, 0, 0, 0x200, &a->unkD4);
            } else {
                func_8007B190(a, 0x24, 1, (s32)func_8007EB58);
                ((MotionCh *)&a->unk6C)->aux = 0x200;
            }
        } else {
            a->unk164 = 0;
            a->unk150 = 0;
            func_8007B190(a, 0x24, 1, (s32)func_8007EB58);
            ((MotionCh *)&a->unk6C)->aux = 0x200;
            func_80054CF0(&a->unk6C, 1, (s32)((u8 *)D_8003EAA0->unk44 + 8));
            *(SVECTOR *)&a->unkD4 = D_8003EA48;
            if (a->unk2E <= a->unk8.unk2 && a->unk2E >= a->unk8.unk2 - a->height) {
                func_8007D0E8(a, 0x64, 5, 0x12C, 0x2BC, 0x64, 0x12C, 0x40);
            }
        }
        break;
    case 0x20:
        if (((MotionCh *)&a->unk6C)->mode == 0x38 && func_80054E9C(&a->unk6C) != 0) {
            a->unk36 &= ~0x10;
            func_80080E04();
        }
        func_8007B280(a, 0x38, 1, 0, 0, 0, (s32)func_8007F8C8);
        ((MotionCh *)&a->unk6C)->aux = 0x400;
        break;
    case 0x21:
        if (((MotionCh *)&a->unk6C)->mode == 0x2F && func_80054E9C(&a->unk6C) != 0) {
            a->unk36 &= ~0x10;
            func_80080E04();
        }
        func_8007C150(a, 0x2F, 1, 0x400, &a->unkD4, func_8007FFE4);
        break;
    case 0x80:
        func_8007C508(a, ((MotionCh *)&a->unk6C)->mode, 1, 0x400, &a->unkD4, -1, func_80080C4C);
        break;
    case 0x81:
        func_8007C4B8(a, ((MotionCh *)&a->unk6C)->mode, 0x400, &a->unkD4, -1, func_8008092C);
        break;
    }
    if (!(a->unk36 & 0x10)) {
        a->unk45 = mode;
    }
}

/* AC1 fdat202 func_8008238C: the move picked by the pad masks held (MOA's player block offsets) */
s32 func_80087AB4(BActor *a, s32 msg, ...) {
    if (msg == 4 && D_8003EAA0->unk278 == 1) {
        a->unk45 = 0x60;
    }
    if (msg != 0) {
        return 0;
    }
    if (!(D_8003EAA0->unk4 & D_8003EAA0->unk298)) {
        D_8003EAA0->unk18 &= ~2;
    }
    if (((MotionCh *)&a->unk6C)->mode == 0x16) {
        return 0;
    }
    if (a->unk46 == 0xC0) {
        if ((D_8003EAA0->unk4 & (D_8003EAA0->unk28E | D_8003EAA0->unk29E)) == (D_8003EAA0->unk28E | D_8003EAA0->unk29E)) {
            a->mode = 0x42;
            return 0;
        }
        if ((D_8003EAA0->unk4 & (D_8003EAA0->unk28E | D_8003EAA0->unk2A2)) == (D_8003EAA0->unk28E | D_8003EAA0->unk2A2)) {
            a->mode = 0x43;
            return 0;
        }
        if ((D_8003EAA0->unk4 & (D_8003EAA0->unk290 | D_8003EAA0->unk29E)) == (D_8003EAA0->unk290 | D_8003EAA0->unk29E)) {
            a->mode = 0x45;
            return 0;
        }
        if ((D_8003EAA0->unk4 & (D_8003EAA0->unk290 | D_8003EAA0->unk2A2)) == (D_8003EAA0->unk290 | D_8003EAA0->unk2A2)) {
            a->mode = 0x46;
            return 0;
        }
        if (D_8003EAA0->unk4 & D_8003EAA0->unk28E) {
            a->mode = 0x41;
            return 0;
        }
        if (D_8003EAA0->unk4 & D_8003EAA0->unk290) {
            a->mode = 0x44;
            return 0;
        }
        if (D_8003EAA0->unk4 & D_8003EAA0->unk29E) {
            a->mode = 0x47;
            return 0;
        }
        if (D_8003EAA0->unk4 & D_8003EAA0->unk2A2) {
            a->mode = 0x48;
            return 0;
        }
        if (D_8003EAA0->unk4 & D_8003EAA0->unk292) {
            a->mode = 0x49;
            return 0;
        }
        if (D_8003EAA0->unk4 & D_8003EAA0->unk294) {
            a->mode = 0x4A;
            return 0;
        }
        if (D_8003EAA0->unk4 & D_8003EAA0->unk298) {
            a->mode = 0x40;
            return 0;
        }
        a->mode = 0x4B;
        return 0;
    }
    if (a->unk45 != 0x60 && !(D_8003EAA0->unk18 & 2) && (!(D_8003EAA0->unk18 & 1) || D_8003EAA0->unk278 != 1)
        && (D_8003EAA0->unk4 & D_8003EAA0->unk298)) {
        a->mode = 0x40;
        return 0;
    }
    if ((D_8003EAA0->unk4 & (D_8003EAA0->unk28E | D_8003EAA0->unk29E)) == (D_8003EAA0->unk28E | D_8003EAA0->unk29E)) {
        a->mode = 2;
        return 0;
    }
    if ((D_8003EAA0->unk4 & (D_8003EAA0->unk28E | D_8003EAA0->unk2A2)) == (D_8003EAA0->unk28E | D_8003EAA0->unk2A2)) {
        a->mode = 3;
        return 0;
    }
    if ((D_8003EAA0->unk4 & (D_8003EAA0->unk290 | D_8003EAA0->unk29E)) == (D_8003EAA0->unk290 | D_8003EAA0->unk29E)) {
        a->mode = 7;
        return 0;
    }
    if ((D_8003EAA0->unk4 & (D_8003EAA0->unk290 | D_8003EAA0->unk2A2)) == (D_8003EAA0->unk290 | D_8003EAA0->unk2A2)) {
        a->mode = 8;
        return 0;
    }
    if (D_8003EAA0->unk4 & D_8003EAA0->unk28E) {
        a->mode = 1;
        return 0;
    }
    if (D_8003EAA0->unk4 & D_8003EAA0->unk290) {
        a->mode = 6;
        return 0;
    }
    if (D_8003EAA0->unk4 & D_8003EAA0->unk29E) {
        a->mode = 4;
        return 0;
    }
    if (D_8003EAA0->unk4 & D_8003EAA0->unk2A2) {
        a->mode = 5;
        return 0;
    }
    if (D_8003EAA0->unk4 & D_8003EAA0->unk292) {
        a->mode = 9;
        return 0;
    }
    if (D_8003EAA0->unk4 & D_8003EAA0->unk294) {
        a->mode = 0xA;
        return 0;
    }
    D_8003EAA0->unkA = 0;
    a->mode = 0;
    return 0;
}

/* AC1 fdat202 func_80082654: the height of what lies under the point off (turned by the actor's heading)
   from the actor, on a line from its centre to 200 below its feet; 0x7FFF when nothing does. */
s32 func_80087DD0(BActor *a, SVECTOR *off) {
    SVECTOR d;
    SVECTOR seg[2];
    Hit80088644 *r;

    func_80013CF8(off, &d, a->unk10.unk2);
    seg[0].vx = seg[1].vx = a->unk8.unk0 + d.vx;
    seg[0].vz = seg[1].vz = a->unk8.unk4 + d.vz;
    seg[0].vy = a->unk8.unk2 - (a->height >> 1);
    seg[1].vy = a->unk8.unk2 + 200;
    r = (Hit80088644 *)func_80076F6C((s32)seg, a->side);
    if (r != NULL) {
        return r->unkE;
    }
    return 0x7FFF;
}

/* AC1 fdat203 func_80081358: the landing: its sound fading with unk116, then the lean part of the model
   eased toward the ground's normal under the highest three of four probe points. */
void func_80087E74(BActor *a) {
    SVECTOR n;
    SVECTOR p[3];
    AnimPart *part;
    s32 max;
    s32 i;
    s32 min;
    s16 m;

    func_80083628();
    func_80052EE4(D_8003EAA0->unk44->unk1, (u8 *)D_801D1CA0 + 0x1300, &a->unk8, (a->unk116 >> 7) + 0x32,
                  0x1F40, 0x2710, a->unk116 >> 7);
    a->unk116 -= 0x100;
    if (a->unk116 < 0) {
        a->unk116 = 0;
    }
    if (a->model != NULL) {
        part = &((ModelInst *)a->model)->parts[D_8003EAA0->unk2AC];
        D_80092C48.vy = func_80087DD0(a, &D_80092C48);
        D_80092C50.vy = func_80087DD0(a, &D_80092C50);
        D_80092C58.vy = func_80087DD0(a, &D_80092C58);
        D_80092C60.vy = func_80087DD0(a, &D_80092C60);
        if (D_80092C48.vy > D_80092C50.vy) {
            max = D_80092C48.vy;
            i = 0;
        } else {
            max = D_80092C50.vy;
            i = 1;
        }
        if (max < D_80092C58.vy) {
            max = D_80092C58.vy;
            i = 2;
        }
        if (max < D_80092C60.vy) {
            i = 3;
        }
        if (max == 0x7FFF) {
            n.vx = n.vz = 0;
            n.vy = a->unk112;
        } else {
            switch (i) {
            case 0:
                p[0] = D_80092C50;
                p[1] = D_80092C58;
                p[2] = D_80092C60;
                break;
            case 1:
                p[0] = D_80092C48;
                p[1] = D_80092C58;
                p[2] = D_80092C60;
                break;
            case 2:
                p[0] = D_80092C48;
                p[1] = D_80092C60;
                p[2] = D_80092C50;
                break;
            case 3:
                p[0] = D_80092C48;
                p[1] = D_80092C58;
                p[2] = D_80092C50;
                break;
            }
            if (p[0].vy < p[1].vy) {
                min = p[0].vy;
            } else {
                min = p[1].vy;
            }
            if (p[2].vy < min) {
                min = p[2].vy;
            }
            p[0].vy -= min;
            if (p[0].vy > 0x78) {
                p[0].vy = 0x78;
            }
            p[1].vy -= min;
            if (p[1].vy > 0x78) {
                p[1].vy = 0x78;
            }
            p[2].vy -= min;
            if (p[2].vy > 0x78) {
                p[2].vy = 0x78;
            }
            func_80014A3C(&p[0], &p[1], &p[2], &n);
            n.vy = -n.vy;
            m = abs(n.vx) + abs(n.vz);
            if (n.vy < m) {
                n.vy = m;
            }
        }
        a->unk110 = func_800137A8(a->unk110, n.vx, 0x20);
        a->unk112 = func_800137A8(a->unk112, n.vy, 0x20);
        a->unk114 = func_800137A8(a->unk114, n.vz, 0x20);
        func_800140B8((Vec3s *)&a->unk110, part->m);
        part->flags = 0x3A;
    }
}

/* AC1 fdat202 func_80082BC4 */
void func_80088334(BActor *arg0) {
    arg0->unk58 = func_80086AAC;
    arg0->unk5C = func_80087AB4;
    arg0->unk64 = func_800831A8;
    arg0->unk60 = func_80087E74;
    arg0->unk110 = arg0->unk114 = 0;
    arg0->unk112 = 500;
    arg0->unk116 = 0;
    if (arg0->unk5C != NULL) {
        ((void (*)())arg0->unk5C)(arg0, 0);
    }
    if (arg0->unk58 != NULL) {
        arg0->unk58(arg0, arg0->mode);
    }
}

void func_800883C4(void) {
    D_801D1CE8.unk0 = 0xFF;
    D_801D1CE8.unk8 = 0;
    D_801D1CE8.unk18 = 0;
    D_801D1CE8.unk2C = D_8003EA48;
}

void func_8008840C(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    D_801D1CE8.unkA = a0;
    D_801D1CE8.unkC = a1;
    D_801D1CE8.unk10 = a2;
    D_801D1CE8.unk14 = a3;
    D_801D1CE8.unkE = a4;
    D_801D1CE8.unk1 = a5;
    D_801D1CE8.unk2 = a6;
    D_801D1CE8.unk4 = a7;
}

/* Eases a player's look offset (the camera block D_801D1CE8's unk2C): toward three quarters of the marker's angles when the
   launcher is on (bit 17 of unk250) and tracking, half when the marker is in view, otherwise toward rest. */
void func_80088448(void) {
    Marker *m;
    SVECTOR v;

    m = D_8003EAA0->unk78;
    if (((D_8003EAA0->unk250 >> 17) & 1) && D_8003EAA0->unk1C != NULL) {
        if (m != NULL && m->target != NULL) {
            v.vx = m->rel.vx - (m->rel.vx >> 2);
            v.vy = m->rel.vy - (m->rel.vy >> 2);
            D_801D1CE8.unk2C.vx = func_800136E0(D_801D1CE8.unk2C.vx, v.vx, 0x40);
            D_801D1CE8.unk2C.vy = func_800136E0(D_801D1CE8.unk2C.vy, v.vy, 0x40);
            return;
        }
        v = D_8003EA48;
    } else if (m != NULL && m->target != NULL && (m->pos.pad & 2)) {
        v.vx = m->rel.vx >> 1;
        v.vy = m->rel.vy >> 1;
    } else {
        v = D_8003EA48;
    }
    D_801D1CE8.unk2C.vx = func_800136E0(D_801D1CE8.unk2C.vx, v.vx, 0x14);
    D_801D1CE8.unk2C.vy = func_800136E0(D_801D1CE8.unk2C.vy, v.vy, 0x14);
}

/* AC1 fdat204 func_8008181C */
void func_800885AC(SVECTOR *pos, SVECTOR *rot, s32 *seg, SVECTOR *dir) {
    SVECTOR v;
    SVECTOR r;

    *(s32 *)((u8 *)seg + 0) = pos->vx;
    *(s32 *)((u8 *)seg + 4) = pos->vy;
    *(s32 *)((u8 *)seg + 8) = pos->vz;
    if (!(D_80098E20.unkC & 0x2000)) {
        func_80088448();
    }
    r.vx = rot->vx + D_801D1CE8.unk2C.vx;
    r.vy = rot->vy + D_801D1CE8.unk2C.vy - 0x800;
    if (r.vx >= 0x800) {
        r.vx -= 0x1000;
    }
    if (r.vx > 0x320) {
        r.vx = 0x320;
    }
    if (r.vx < -0x320) {
        r.vx = -0x320;
    }
    func_80014B30(&r, &v);
    v.vx = (v.vx * (u16)D_801D1CE8.unkA) >> 12;
    v.vy = (v.vy * (u16)D_801D1CE8.unkA) >> 12;
    v.vz = (v.vz * (u16)D_801D1CE8.unkA) >> 12;
    *(s32 *)((u8 *)seg + 0xC) = seg[0] + (v.vx >> 1);
    *(s32 *)((u8 *)seg + 0x14) = seg[2] + (v.vz >> 1);
    *(s32 *)((u8 *)seg + 0x10) = seg[1] + (v.vy >> 1) - D_801D1CE8.unkC;
    *dir = v;
}

/* The nearest map object of kind 0xE6 seen from the player's area (its bitset, func_80073B18) to the
   player's actor; the target block's current one (unk38) counts as 1000000 nearer. NULL: none. */
MapObj *func_80088764(void) {
    u32 bits[16];
    MapObj *n;
    MapObj *m;
    MapObj *best;
    s32 bestD;
    s32 i;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 d;
    u16 bit;

    best = NULL;
    bestD = 0x7FFFFFFF;
    ((void (*)())func_80073B18)(bits, &D_801B8DB8[D_8003EAA0->unk398->unk10.unk6]);
    m = n = (MapObj *)D_801CD9E0_s.objs;
    for (i = 0x80; i != 0; i--) {
        if (n->pos.pad != -1 && (s16)D_801CD9E0_s.recs[n->pos.pad].unk6 == 0xE6) {
            bit = n->rot.pad;
            if (bits[(s16)bit >> 5] & (1 << (bit & 0x1F))) {
                dx = (m->pos.vx - D_8003EAA0->unk398->unk8.unk0) >> 1;
                dy = (n->pos.vy - D_8003EAA0->unk398->unk8.unk2) >> 1;
                dz = (n->pos.vz - D_8003EAA0->unk398->unk8.unk4) >> 1;
                d = dx * dx + dy * dy + dz * dz;
                if (m == D_801D1CE8.unk38) {
                    d -= 1000000;
                }
                if (d < bestD) {
                    bestD = d;
                    best = n;
                }
            }
        }
        n++;
        m++;
    }
    return best;
}

/* A point dist along direction rot from base (func_80014B30's unit vector), its y kept above -0x6D60. */
void func_800888D8(SVECTOR *rot, SVECTOR *base, s32 dist, SVECTOR *out) {
    s32 y;

    func_80014B30(rot, out);
    out->vx = base->vx + ((out->vx * dist) >> 12);
    out->vy = y = base->vy + ((out->vy * dist) >> 12);
    if (y < -0x6D60) {
        out->vy = -0x6D60;
    }
    out->vz = base->vz + ((out->vz * dist) >> 12);
}

/* fdat211 func_800878A8 (battleB): the chase camera with the two-player views (out[0] the eye, out[1] the point
   looked at, both kept in the camera block D_801D1CE8.unk1C). D_801D1CDC == 2 frames both players from above their
   midpoint, turning with them (D_801D1CD8); >= 3 puts the eye on the nearest map object of kind 0xE6
   (func_80088764), or between it and the players' midpoint when the other player's area can see it. */
void func_80088988(SVECTOR *out) {
    SVECTOR a;
    SVECTOR v;
    SVECTOR b;
    SVECTOR ang;
    s32 seg[6];
    SVECTOR box[2];
    SVECTOR hit;
    SVECTOR r;
    SVECTOR rot;
    u32 mask[16];
    MapObjPos *obj;
    BActor *p;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 d;
    s32 e;
    s32 n;
    s32 sx;
    s32 sy;
    s32 sz;
    s32 dist;
    s32 flat;
    s32 yaw;
    s16 area;

    a.vx = D_8003EAA0->unk398->unk8.unk0;
    a.vz = D_8003EAA0->unk398->unk8.unk4;
    a.vy = D_8003EAA0->unk398->unk8.unk2 - ((MotionCh *)&D_8003EAA0->unk398->unk6C)->unk8
           + ((u16)((MotionCh *)&D_8003EAA0->unk398->unk6C)->unk8 >> 3);
    func_8005BADC(D_8003EAA0->unk398->model);
    if (((u16 *)&D_8003EAA0->unk250)[1] & 1) {
        func_8005BB3C(D_8003EAA0->unk398->model, (u8 *)D_801D1CE8.unk4);
        func_8007911C(D_8003EAA0->unk398, (s32)&b, D_801D1CE8.unk1, D_801D1CE8.unk2, 1, 0);
        func_80088448();
        r.vx = D_8003EAA0->unk218 + D_801D1CE8.unk2C.vx;
        r.vy = D_8003EAA0->unk398->unk10.unk2 + D_801D1CE8.unk2C.vy - 0x800;
        if (r.vx >= 0x800) {
            r.vx -= 0x1000;
        }
        if (r.vx > 0x190) {
            r.vx = 0x190;
        }
        if (r.vx < -0x190) {
            r.vx = -0x190;
        }
        func_80014B30(&r, &v);
        D_801D1CE8.unk0 = 1;
        v.vx = b.vx - (v.vx >> 4);
        v.vy = b.vy - (v.vy >> 4);
        v.vz = b.vz - (v.vz >> 4);
    } else if (D_801D1CDC == 2) {
        sx = D_801CF8F8.actors[0].unk8.unk0 - D_801CF8F8.actors[1].unk8.unk0;
        sy = D_801CF8F8.actors[0].unk8.unk2 - D_801CF8F8.actors[1].unk8.unk2;
        v.vx = (D_801CF8F8.actors[0].unk8.unk0 + D_801CF8F8.actors[1].unk8.unk0) >> 1;
        v.vz = (D_801CF8F8.actors[0].unk8.unk4 + D_801CF8F8.actors[1].unk8.unk4) >> 1;
        sz = D_801CF8F8.actors[0].unk8.unk4 - D_801CF8F8.actors[1].unk8.unk4;
        v.vy = (D_801CF8F8.actors[0].unk8.unk2 - ((u16)D_801CF8F8.actors[0].height >> 1)
                + D_801CF8F8.actors[1].unk8.unk2 - ((u16)D_801CF8F8.actors[1].height >> 1)) >> 1;
        dist = func_80028E74(sx * sx + sy * sy + sz * sz);
        flat = func_80028E74(sx * sx + sz * sz);
        yaw = -func_8002A4B4(sx, sz);
        if (D_801D1CE0 == D_801D1CDC) {
            D_801D1CD8 = func_800136E0(D_801D1CD8, yaw, 0x20);
        } else {
            D_801D1CD8 = yaw;
        }
        if (((D_8003EAA4->unk250 >> 20) & 1) || ((D_8003EAA8->unk250 >> 20) & 1)) {
            b.vx = D_801D1CE8.unk1C[0];
            b.vy = D_801D1CE8.unk1C[1];
            b.vz = D_801D1CE8.unk1C[2];
        } else {
            dist += dist >> 3;
            rot.vx = flat >> 5;
            rot.vy = D_801D1CD8 + 0x400;
            if (rot.vx > 0x400) {
                rot.vx = 0x400;
            }
            func_800888D8(&rot, &v, dist, &b);
            if (b.vx > 0x6D60 || b.vx < -0x6D60 || b.vz > 0x6D60 || b.vz < -0x6D60) {
                rot.vy = D_801D1CD8 - 0x400;
                func_800888D8(&rot, &v, dist, &b);
            }
        ease:
            b.vx = D_801D1CE8.unk1C[0] + ((b.vx - D_801D1CE8.unk1C[0]) >> (u16)D_801D1CE8.unkE);
            b.vy = D_801D1CE8.unk1C[1] + ((b.vy - D_801D1CE8.unk1C[1]) >> (u16)D_801D1CE8.unkE);
            b.vz = D_801D1CE8.unk1C[2] + ((b.vz - D_801D1CE8.unk1C[2]) >> (u16)D_801D1CE8.unkE);
        }
        v.vx = D_801D1CE8.unk1C[4] + ((v.vx - D_801D1CE8.unk1C[4]) >> 1);
        v.vy = D_801D1CE8.unk1C[5] + ((v.vy - D_801D1CE8.unk1C[5]) >> 1);
        v.vz = D_801D1CE8.unk1C[6] + ((v.vz - D_801D1CE8.unk1C[6]) >> 1);
    } else if (D_801D1CDC >= 3) {
        if (D_801D1CE0 != D_801D1CDC) {
            D_801D1D20 = 0;
        }
        obj = func_80088764();
        ((void (*)(s32 *, Elem800730DC *))func_80073B18)((s32 *)mask, &D_801B8DB8[(s16)obj->area]);
        p = &D_801CF8F8.actors[0];
        if (D_8003EAA0->unk398 == &D_801CF8F8.actors[0]) {
            p = &D_801CF8F8.actors[1];
        }
        area = p->unk10.unk6;
        if ((mask[area >> 5] & (1 << (area & 0x1F)))) {
            dx = D_801CF8F8.actors[0].unk8.unk0 - D_801CF8F8.actors[1].unk8.unk0;
            dy = D_801CF8F8.actors[0].unk8.unk2 - D_801CF8F8.actors[1].unk8.unk2;
            dz = D_801CF8F8.actors[0].unk8.unk4 - D_801CF8F8.actors[1].unk8.unk4;
            v.vx = (D_801CF8F8.actors[0].unk8.unk0 + D_801CF8F8.actors[1].unk8.unk0) >> 1;
            v.vz = (D_801CF8F8.actors[0].unk8.unk4 + D_801CF8F8.actors[1].unk8.unk4) >> 1;
            v.vy = (D_801CF8F8.actors[0].unk8.unk2 - ((u16)D_801CF8F8.actors[0].height >> 1)
                    + D_801CF8F8.actors[1].unk8.unk2 - ((u16)D_801CF8F8.actors[1].height >> 1)) >> 1;
            d = dx * dx + dy * dy + dz * dz;
            dx = obj->x - v.vx;
            dy = obj->y - v.vy;
            dz = obj->z - v.vz;
            e = dx * dx + dy * dy + dz * dz;
            if (d < e) {
                d = func_80028E74(d);
                e = func_80028E74(e);
                d += d >> 3;
                b.vx = v.vx + (dx * d) / e;
                b.vy = v.vy + (dy * d) / e;
                b.vz = v.vz + (dz * d) / e;
                goto lock;
            }
        }
        v.vx = D_8003EAA0->unk398->unk8.unk0;
        v.vz = D_8003EAA0->unk398->unk8.unk4;
        v.vy = D_8003EAA0->unk398->unk8.unk2 - ((u16)D_8003EAA0->unk398->height >> 1);
        b.vx = obj->x;
        b.vy = obj->y;
        b.vz = obj->z;
    lock:
        if (D_801D1CE8.unk38 == obj) {
            goto ease;
        }
        D_801D1CE8.unk38 = obj;
    } else {
        ang.vx = D_8003EAA0->unk218;
        ang.vy = D_8003EAA0->unk398->unk10.unk2;
        func_800885AC(&a, &ang, seg, &v);
        if (func_80075838(seg, (Sub8004DE88 *)&hit, 5) != NULL) {
            seg[3] = hit.vx;
            seg[4] = hit.vy;
            seg[5] = hit.vz;
        }
        n = 6;
        v.vx = a.vx - (v.vx >> 3);
        v.vy = a.vy - (v.vy >> 3);
        v.vz = a.vz - (v.vz >> 3);
        do {
            box[0].vx = seg[3] - 0x3C;
            box[0].vy = seg[4] - 0x64;
            box[0].vz = seg[5] - 0x3C;
            box[1].vx = seg[3] + 0x3C;
            box[1].vy = seg[4] + 0x64;
            box[1].vz = seg[5] + 0x3C;
            if (func_80076184((s32)box, 0, &hit, 0, 5) == NULL) {
                break;
            }
            n--;
            seg[3] += hit.vx >> 2;
            seg[4] += hit.vy >> 2;
            seg[5] += hit.vz >> 2;
        } while (n != 0);
        b.vx = seg[3];
        b.vy = seg[4];
        b.vz = seg[5];
        if ((D_801D1CE8.unk8 & 1) || ((D_8003EAA0->unk250 >> 20) & 1)) {
            b.vx = D_801D1CE8.unk1C[0];
            b.vy = D_801D1CE8.unk1C[1];
            b.vz = D_801D1CE8.unk1C[2];
            if (D_801D1CE8.unk0 == 0) {
                goto ease2;
            }
            D_801D1CE8.unk0 = 0;
            goto walk;
        }
        if (D_801D1CE8.unk0 != 0) {
            D_801D1CE8.unk0 = 0;
            goto walk;
        }
        b.vx = D_801D1CE8.unk1C[0] + ((b.vx - D_801D1CE8.unk1C[0]) >> (u16)D_801D1CE8.unkE);
        b.vy = D_801D1CE8.unk1C[1] + ((b.vy - D_801D1CE8.unk1C[1]) >> (u16)D_801D1CE8.unkE);
        b.vz = D_801D1CE8.unk1C[2] + ((b.vz - D_801D1CE8.unk1C[2]) >> (u16)D_801D1CE8.unkE);
    ease2:
        if (D_801D1CE8.unk8 & 2) {
            v.vx = D_801D1CE8.unk1C[4];
            v.vy = D_801D1CE8.unk1C[5];
            v.vz = D_801D1CE8.unk1C[6];
        } else {
            v.vx = D_801D1CE8.unk1C[4] + ((v.vx - D_801D1CE8.unk1C[4]) >> 1);
            v.vy = D_801D1CE8.unk1C[5] + ((v.vy - D_801D1CE8.unk1C[5]) >> 1);
            v.vz = D_801D1CE8.unk1C[6] + ((v.vz - D_801D1CE8.unk1C[6]) >> 1);
        }
    walk:
        n = 6;
        do {
            box[0].vx = b.vx - 0x3C;
            box[0].vy = b.vy - 0x3C;
            box[0].vz = b.vz - 0x3C;
            box[1].vx = b.vx + 0x3C;
            box[1].vy = b.vy + 0x3C;
            box[1].vz = b.vz + 0x3C;
            if (func_80076184((s32)box, 0, &hit, 0, 5) == NULL) {
                break;
            }
            n--;
            b.vx += hit.vx >> 2;
            b.vy += hit.vy >> 2;
            b.vz += hit.vz >> 2;
        } while (n != 0);
    }
    out->vx = D_801D1CE8.unk1C[0] = b.vx;
    out->vy = D_801D1CE8.unk1C[1] = b.vy;
    out->vz = D_801D1CE8.unk1C[2] = b.vz;
    out[1].vx = D_801D1CE8.unk1C[4] = v.vx;
    out[1].vy = D_801D1CE8.unk1C[5] = v.vy;
    out[1].vz = D_801D1CE8.unk1C[6] = v.vz;
    D_801D1CE0 = D_801D1CDC;
    D_801D1CE8.unk34++;
}

void func_80089508(void) {
    Elem801EAA64 *p = D_801D1D2C;
    s32 i = 0x100;

    D_80092F2E = D_80094A18[D_80098E20.unk0];
    do {
        p->unk6 = -1;
        p++;
    } while (--i);
}

/* AC1 fdat204 func_80082018 (fdat209's func_8008821C on the players' blocks through D_8003EAA4/A8): delivers a
   hit to whatever it landed on, by the address's range: an actor (a shot from one player's actor at the
   other's arms that player's alarm, unk24C), a map object's handler, an area's handler. */
void func_80089554(s32 arg0, s32 arg1, s16 *arg2, s16 *arg3, Sub8004DE88 *arg4) {
    void (**v)();

    if ((u8 *)arg1 >= (u8 *)D_801CF9A8 && (u8 *)arg1 <= (u8 *)D_801CF9A8 + 0x178) {
        if ((u8 *)arg1 != (u8 *)D_8003EAA4->unk398
            && (arg0 & 0x7FFFFFFF) == ((s32)D_8003EAA4->unk398 & 0x7FFFFFFF)) {
            D_8003EAA4->unk24C = 0x28;
        }
        if ((u8 *)arg1 != (u8 *)D_8003EAA8->unk398
            && (arg0 & 0x7FFFFFFF) == ((s32)D_8003EAA8->unk398 & 0x7FFFFFFF)) {
            D_8003EAA8->unk24C = 0x28;
        }
        func_80079E70((BActor *)arg1, (Obj80075280 *)arg2, (s32)arg3, (s32)arg4);
    } else if ((u8 *)arg1 >= (u8 *)D_801CDCE0 && (u8 *)arg1 <= (u8 *)D_801CDCE0 + 0x19CC) {
        v = *(void (***)())((u8 *)arg1 + 0x14);
        if (v != NULL && v[1] != NULL) {
            v[1](arg1, arg2, arg3, arg4, *(u16 *)((u8 *)arg2 + 2));
        }
    } else if ((u8 *)arg1 >= (u8 *)D_801B8DB8_s.area
               && (u8 *)arg1 <= (u8 *)&D_801B8DB8_s.area[D_801B8DB8_s.count - 1]) {
        v = *(void (***)())((u8 *)arg1 + 0x2C);
        if (v != NULL && v[1] != NULL) {
            v[1](arg1, 0x8000, 0, arg2, arg3, arg4);
        }
    }
}

s32 func_800896E8(EffHead8008B934 *arg0, s32 arg1, s32 arg2, s32 arg3, Hit *arg4, s32 *arg5, u32 *arg6,
                  s32 arg7) {
    SVECTOR aim;
    SVECTOR d;
    Hit hit;
    s32 score;
    void *t;
    s32 bit;
    s32 k;
    u32 w;

    t = func_80072C50((s32)arg0, arg0->unk8, &arg0->pos, arg1, arg2, (s32)&score);
    hit.flags = arg4->flags;
    while (t != NULL) {
        if ((BActor *)t >= D_801CF9A8 && (BActor *)t <= &D_801CF9A8[1]) {
            bit = 1 << ((BActor *)t - D_801CF9A8);
            if (arg7 & bit) {
                goto next;
            }
            arg7 |= bit;
        }
        if (func_80078E30(t, &aim) != 0) {
            d.vx = aim.vx - arg0->pos.vx;
            d.vy = aim.vy - arg0->pos.vy;
            d.vz = aim.vz - arg0->pos.vz;
            w = *arg6;
            func_8008D4B0((s32)t, (Sub8004DE88 *)&aim, w & 0x3FF, (w >> 10) & 0xFF, (w >> 18) & 0x1F, 1);
            func_8008C958(0, &aim, arg5);
        }
        k = 0x1000 - (func_80028E74(score) << 12) / arg3;
        hit.val = (arg4->val * k) >> 12;
        hit.unk4 = (arg4->unk4 * k) >> 12;
        func_80089554(arg0->unk8, (s32)t, (s16 *)&hit, (s16 *)&d, (u16 *)&aim);
    next:
        t = func_800728B8((s32)&score);
    }
    return arg7;
}

/* AC1 fdat202 func_80083928 */
void func_800898DC(EObj80089A08 *arg0) {
    u8 count;

    count = arg0->count;
    if ((count % arg0->every) == 0) {
        func_8008D858(arg0->unk8, arg0, (s16 *)&arg0->pos, arg0->kind, count == arg0->last);
    }
    arg0->count++;
}

/* AC1 fdat202 func_8008399C: starts an effect that fires n times, every `every` frames, from pos. */
void func_8008994C(EObj80089A08 *o, Vec3s *pos, s32 n, s32 kind, s32 every, s32 last) {
    o->unk6 = 1;
    o->pos = *pos;
    o->kind = kind;
    o->count = 0;
    o->tick = func_800898DC;
    o->every = every;
    o->last = last;
    o->life = (n - 1) * every + 1;
    func_800898DC(o);
}

/* AC1 fdat202 func_80083A10: the kind-1 velocity projectile's tick: func_80089D9C's flight and burst while
   vel.pad (its phase) is under 0x100, then it jumps to unk2C and restarts its life at unk22 less the phase;
   past 0x100, unkBC drifts by vel as the phase runs down. */
void func_800899C0(EObj80089A7C *o) {
    SVECTOR d;
    s32 g;
    s32 n;

    if (o->vel.pad >= 0x100) {
        goto slow;
    }
    if (o->h.life < 2) {
        if (o->unk32 == 0) {
            goto end;
        }
        d.vx = o->unk2C.x - o->h.pos.vx;
        d.vy = o->unk2C.y - o->h.pos.vy;
        d.vz = o->unk2C.z - o->h.pos.vz;
        g = func_80072768(o->h.unk8, (s32)o, (s32)&d, (Sub8004DE88 *)&o->unk2C);
        if (g != 0) {
            goto hit;
        }
    burst:
        if (o->unk32 != 0) {
            if (o->unk32 == 2) {
                n = ((u32)o->unk34 >> 17) & 0x3FF;
                func_8008CD8C(0, (Sub8004DE88 *)&o->unk2C, 0x28, n, n << 2, n >> 4, n >> 2, -n >> 8, -n >> 3,
                              n >> 2, 0x41, NULL);
            } else {
                func_8008C958(0, (void *)&o->unk2C, &o->unk34);
            }
            o->h.pos = *(SVECTOR *)&o->unk2C;
            o->h.area = func_80073A50(o->h.area, (Obj800895B0 *)o);
            func_8008D4B0(o->unk3C, (Sub8004DE88 *)&o->unk2C, o->unk38 & 0x3FF, ((u32)o->unk38 >> 10) & 0xFF,
                          ((u32)o->unk38 >> 18) & 0x1F, 1);
            func_80089554(o->h.unk8, o->unk3C, &o->pos.x, &o->vel.vx, (Sub8004DE88 *)&o->unk2C);
        }
    end:
        o->h.life = o->unk22 - o->vel.pad;
        o->vel.pad = o->h.life + 0x100;
        goto slow;
    }
    g = func_80072768(o->h.unk8, (s32)o, (s32)&o->vel, (Sub8004DE88 *)&o->unk2C);
    if (g != 0) {
    hit:
        func_8008D4B0(g, (Sub8004DE88 *)&o->unk2C, o->unk38 & 0x3FF, ((u32)o->unk38 >> 10) & 0xFF,
                      ((u32)o->unk38 >> 18) & 0x1F, 1);
        func_80089554(o->h.unk8, g, &o->pos.x, &o->vel.vx, (Sub8004DE88 *)&o->unk2C);
        goto burst;
    }
    if (o->vel.pad == 0) {
        o->unkBC.vx += o->vel.vx;
        o->unkBC.vy += o->vel.vy;
        o->unkBC.vz += o->vel.vz;
    } else {
        o->vel.pad--;
    }
    o->h.pos.vx += o->vel.vx;
    o->h.pos.vy += o->vel.vy;
    o->h.pos.vz += o->vel.vz;
    o->h.area = func_80073A50(o->h.area, (Obj800895B0 *)o);
    return;
slow:
    if (o->vel.pad > 0x100) {
        o->unkBC.vx += o->vel.vx;
        o->unkBC.vy += o->vel.vy;
        o->unkBC.vz += o->vel.vz;
        o->vel.pad--;
    }
}

void func_80089CE0(EObj80089D9C *o) {
    SVECTOR d;
    s32 g;
    s32 n;

    if (o->h.life < 2) {
        if (o->unk32 == 0) {
            goto end;
        }
        d.vx = o->unk2C.x - o->h.pos.vx;
        d.vy = o->unk2C.y - o->h.pos.vy;
        d.vz = o->unk2C.z - o->h.pos.vz;
        g = func_80072768(o->h.unk8, (s32)o, (s32)&d, (Sub8004DE88 *)&o->unk2C);
        if (g != 0) {
            goto hit;
        }
    burst:
        if (o->unk32 != 0) {
            if (o->unk32 == 2) {
                n = ((u32)o->unk34 >> 17) & 0x3FF;
                func_8008CD8C(0, (Sub8004DE88 *)&o->unk2C, 0x28, n, n << 2, n >> 4, n >> 2, -n >> 8, -n >> 3,
                              n >> 2, 0x41, NULL);
            } else {
                func_8008C958(0, (void *)&o->unk2C, &o->unk34);
            }
            func_8008D4B0(o->unk3C, (Sub8004DE88 *)&o->unk2C, o->unk38 & 0x3FF, ((u32)o->unk38 >> 10) & 0xFF,
                          ((u32)o->unk38 >> 18) & 0x1F, 1);
            func_80089554(o->h.unk8, o->unk3C, &o->pos.x, &o->vel.vx, (Sub8004DE88 *)&o->unk2C);
        }
    end:
        o->h.life = 0;
        return;
    }
    g = func_80072768(o->h.unk8, (s32)o, (s32)&o->vel, (Sub8004DE88 *)&o->unk2C);
    if (g != 0) {
    hit:
        func_8008D4B0(g, (Sub8004DE88 *)&o->unk2C, o->unk38 & 0x3FF, ((u32)o->unk38 >> 10) & 0xFF,
                      ((u32)o->unk38 >> 18) & 0x1F, 1);
        func_80089554(o->h.unk8, g, &o->pos.x, &o->vel.vx, (Sub8004DE88 *)&o->unk2C);
        goto burst;
    }
    func_8008CCC8(0, (s32)o, o->unkBC, o->unkBE, o->unkBE >> 8, o->unk22, o->unkBE >> 3);
    o->h.pos.vx += o->vel.vx;
    o->h.pos.vy += o->vel.vy;
    o->h.pos.vz += o->vel.vz;
    o->h.area = func_80073A50(o->h.area, (Obj800895B0 *)o);
}

s32 func_80089F44(EffHead8008B934 *o, s32 n, s32 max, SVECTOR *vel, SVECTOR *dir, Sub8004DE88 *hit) {
    SVECTOR old;
    SVECTOR acc;
    u8 unused[8];
    s32 seg[6];
    s32 len;
    Target *t;
    s32 g;

    if (n == 0) {
        acc = D_8003EA48;
    } else {
        func_80014714(dir, n, &acc);
    }
    do {
        *dir = acc;
    } while (0);
    vel->vx += acc.vx;
    vel->vy += acc.vy;
    vel->vz += acc.vz;
    len = func_80014D40(vel->vx, vel->vy, vel->vz);
    if (max < len) {
        vel->vx = vel->vx * max / len;
        vel->vy = vel->vy * max / len;
        vel->vz = vel->vz * max / len;
    }
    old = o->pos;
    o->pos.vx += vel->vx;
    o->pos.vy += vel->vy;
    o->pos.vz += vel->vz;
    seg[0] = old.vx;
    seg[1] = old.vy;
    seg[2] = old.vz;
    seg[3] = o->pos.vx;
    seg[4] = o->pos.vy;
    seg[5] = o->pos.vz;
    t = func_80075838(seg, hit, 6);
    if (t != NULL) {
        return (s32)t->unk4;
    }
    do {
        g = func_80072768(o->unk8, (s32)&old, (s32)vel, hit);
    } while (0);
    if (g == 0) {
        o->area = func_80073A50(o->area, (Obj800895B0 *)o);
        return 0;
    }
    return g;
}

/* AC1 fdat202 func_800841F8: reverses vel and lays the trail's next segment from the last one's position
   (plus its velocity when the last is past o), its life the spec's col.cd. */
void func_8008A198(BTrailEff *o, TrailSpec *p, SVECTOR *out, s32 arg3, SVECTOR *vel) {
    BTrailEff *last;
    SVECTOR *lv;

    vel->vx = -vel->vx;
    vel->vy = -vel->vy;
    vel->vz = -vel->vz;
    last = o->last;
    if (last == NULL) {
        lv = vel;
    } else {
        lv = &last->vel;
        *out = last->h.pos;
        if (o < last) {
            out->vx += lv->vx;
            out->vy += lv->vy;
            out->vz += lv->vz;
        }
    }
    o->last = func_8008C808(0, o, out, p->unk4, p->unk6, &p->col, &p->col2, vel, lv, o->h.area);
    o->last->h.life = p->col.cd;
}

/* Steers the homing projectile toward aim: the aim's motion since the last tick leads it (func_800155DC with its
   kind's speed and turn), and out gets the angles toward the point it should head for. */
void func_8008A2AC(EObj8008C478 *o, SVECTOR *aim, SVECTOR *out) {
    SVECTOR d;
    SVECTOR p;
    HomingKind *row;

    row = &D_80094438[o->kind];
    d.vx = aim->vx - o->aim.vx;
    d.vy = aim->vy - o->aim.vy;
    d.vz = aim->vz - o->aim.vz;
    o->aim = *aim;
    func_800155DC((SVECTOR *)o, NULL, row->unkE, aim, &d, &p, NULL, row->unk14);
    p.vx -= o->h.pos.vx;
    p.vy -= o->h.pos.vy;
    p.vz -= o->h.pos.vz;
    func_80014E9C(p.vx, p.vy, p.vz, out);
}

/* AC1 fdat202 func_80084314 reworked: the homing projectile's tick (func_8008C3BC). Kind 5 trails without its
   glow (mode 2) and kinds 5 and 11 never give up (unk42 bit 1 cleared). Until unk3E it rises (kind 4 homes
   from the start, with its launch sound at tick 0); past its kind's unk0 it tips over. Kind 3 splits into
   four at unk3E + 6. Otherwise it steers at the target's lead (func_8008A2AC) while that stays in its cone
   (unk42 bit 0; bit 1 once it leaves it), else wanders; it moves (func_80089F44) and on a hit settles,
   sparks, leaves debris, a blast for kinds 2-7 and a last trail segment; in the open it blinks, glows and
   trails every other tick, and tells the target every eighth (func_80090714). */
void func_8008A3C8(EObj8008C478 *o) {
    SVECTOR old;
    SVECTOR tp;
    SVECTOR ang;
    SVECTOR v;
    SVECTOR hit;
    SVECTOR d;
    ShotRec t;
    SVECTOR r;
    HomingKind *k;
    s32 trail;
    s32 mode;
    s32 i;
    s32 n;
    void *g;

    mode = 1;
    if (o->kind == 5) {
        mode = 2;
        o->unk42 &= ~2;
    }
    if (o->kind == 11) {
        o->unk42 &= ~2;
    }
    k = &D_80094438[o->kind];
    if (o->unk3C == 10) {
        o->h.unk8 &= 0x7FFFFFFF;
    }
    if (o->unk3C >= k->unk0) {
        o->rot.vx = func_800136E0(o->rot.vx, 0x400, 0x10);
        goto rise;
    }
    if (o->unk3C < o->unk3E) {
        if (o->kind == 4) {
            trail = 0;
            if (o->unk3C == 0) {
                func_800530D4(2, (Sub8004DE88 *)o, 0x6E, 0);
            } else {
                func_80052C80(0xC, ((Elem801EAA64 *)o - D_801D1D2C) + 0x2000, (SVECTOR *)o, &o->dir, 0x3C, 0xFA0,
                              0x10CC, 0, 0x1F4);
            }
            if (func_80078E30(o->target, &tp) != 0) {
                func_8008A2AC(o, &tp, &ang);
                goto turn;
            }
        }
    rise:
        mode = 0;
        trail = 0;
        o->dir.vy += 8;
        if (o->dir.vy > k->unkE) {
            o->dir.vy = k->unkE;
        }
        goto move;
    }
    if (o->unk3C == o->unk3E) {
        if (o->rot.pad != 0) {
            func_800530D4(2, (Sub8004DE88 *)o, 0x6E, 0);
        }
    } else {
        func_80052C80(0xC, ((Elem801EAA64 *)o - D_801D1D2C) + 0x2000, (SVECTOR *)o, &o->dir, 0x3C, 0xFA0, 0x10CC, 0,
                      0x1F4);
    }
    if (o->unk3C == o->unk3E + 6 && o->kind == 3) {
        for (i = 3; i != -1; i--) {
            r = o->rot;
            if (i < 2) {
                r.vy = (r.vy + 0x1C0) % 0x1000;
            } else {
                r.vy = (r.vy - 0x1C0) % 0x1000;
            }
            if (i & 1) {
                r.vx = (r.vx - 0x200) % 0x1000;
            }
            d = o->dir;
            func_8008C3BC(o->h.unk8, &o->pos, (s32)o, &r, &d, 0, 1, o->target)->rot.pad = 0;
        }
        o->h.life = 0;
        return;
    }
    trail = k->trail;
    if (func_80078E30(o->target, &tp) != 0 && !(o->unk42 & 2)) {
        func_8008A2AC(o, &tp, &ang);
        if (func_80014C98(o->rot.vx, ang.vx, k->cone) != 0 && func_80014C98(o->rot.vy, ang.vy, k->cone) != 0) {
            o->unk42 |= 1;
        } else if (o->unk42 & 1) {
            o->unk42 |= 2;
        }
    } else {
        ang.vx = o->rot.vx;
        ang.vy = o->rot.vy;
        if (func_8002C0F4() < 0xCCD) {
            ang.vx += (func_8002C0F4() & 0x3F) - 0x20;
            ang.vy += (func_8002C0F4() & 0x3F) - 0x20;
        }
    }
turn:
    o->rot.vx = func_800136E0(o->rot.vx, ang.vx, k->turn);
    o->rot.vy = func_800136E0(o->rot.vy, ang.vy, k->turn);
    ang.vx = -o->rot.vx;
    ang.vy = o->rot.vy;
    func_80014B30(&ang, &v);
move:
    old = o->h.pos;
    g = (void *)func_80089F44(&o->h, trail, k->unkE, &o->dir, &v, (Sub8004DE88 *)&hit);
    if (g != NULL) {
        func_8008D4B0((s32)g, (Sub8004DE88 *)&hit, k->unk24 & 0x3FF, ((u32)k->unk24 >> 10) & 0xFF,
                      ((u32)k->unk24 >> 18) & 0x1F, 1);
        func_80089554(o->h.unk8, (s32)g, &o->pos.x, &o->dir.vx, (Sub8004DE88 *)&hit);
        if ((Target *)g >= D_801C8DC4 && (Target *)g <= &D_801C8DC4[255] && (((Target *)g)->obj->flags & 1)) {
            n = ((u32)k->spark >> 17) & 0x3FF;
            func_8008CEC4(0, &hit, n >> 2, *(u8 *)&k->unk16, 0x28, n >> 2, (n >> 2) << 2, n >> 3, (n >> 2) << 1,
                          0x40);
        }
        func_8008C958(0, &hit, &k->spark);
        if (o->kind >= 2 && o->kind < 8) {
            t = *(ShotRec *)&o->pos;
            t.unk2 >>= 3;
            t.unk4 >>= 2;
            if (o->kind == 5) {
                func_8008D858(o->h.unk8, (void *)&hit, (s16 *)&t, 0x12, 1);
            } else {
                func_8008D858(o->h.unk8, (void *)&hit, (s16 *)&t, 5, 1);
            }
        }
        if (mode == 1) {
            func_8008A198((BTrailEff *)o, (TrailSpec *)k, &old, (s32)&hit, &v);
        }
        o->h.life = 0;
    } else {
        if (o->h.life == 0) {
            func_8008C958(0, o, &k->spark);
            o->h.life = 0;
        }
        if (mode != 0) {
            o->blink = o->blink == 0;
            if (mode == 1) {
                ((EffHead8008B934 *)func_8008B9AC(0, (s32)o, k->unk8, k->unkA, 0, o->h.area))->life = 0;
                if (D_801CF8F8.unk23AC & 1) {
                    func_8008A198((BTrailEff *)o, (TrailSpec *)k, &old, (s32)o, &v);
                }
                if ((D_801CF8F8.unk23AC & 7) == 0) {
                    func_80090714(o->target, 1, o->h.unk8 | 0x80000000);
                }
            }
        } else {
            o->blink = 0;
        }
    }
    o->unk3C++;
}

/* AC1 fdat202 func_80084A98 */
void func_8008ABA8(SVECTOR *v, s32 h, s32 vert, SVECTOR *out) {
    s32 x;
    s32 y;
    s32 z;
    s32 n;
    s32 m;

    x = abs(v->vx);
    y = abs(v->vy);
    z = abs(v->vz);
    if (x < z) {
        x = z;
    }
    n = (x >> 1) / h;
    m = y / vert;
    if (n < m) {
        n = m;
    }
    n++;
    out->pad = n;
    out->vx = v->vx / n;
    out->vy = v->vy / n;
    out->vz = v->vz / n;
}

/* AC1 fdat202 func_80084B58 */
s32 func_8008AC68(EffHead *o, SVECTOR *move, SVECTOR *step, s32 w, s32 h) {
    SVECTOR box[2];
    SVECTOR c;
    s32 n;
    s32 r;

    box[0].vx = o->pos.vx - w;
    box[0].vz = o->pos.vz - w;
    box[0].vy = o->pos.vy - (h >> 1);
    box[1].vx = o->pos.vx + w;
    box[1].vz = o->pos.vz + w;
    box[1].vy = o->pos.vy + (h >> 1);
    c = o->pos;
    c.vy += h >> 1;
    n = step->pad;
    do {
        box[0].vx += step->vx;
        box[1].vx += step->vx;
        c.vx += step->vx;
        box[0].vy += step->vy;
        box[1].vy += step->vy;
        c.vy += step->vy;
        box[0].vz += step->vz;
        box[1].vz += step->vz;
        c.vz += step->vz;
        if (func_80076184((s32)box, (s32)step, NULL, -1, 6) != 0) {
            r = -1;
            goto hit;
        }
        r = func_80072818((Elem80074728 *)o->unk8, (s32)&c, w, h);
        if (r != 0) {
        hit:
            o->pos = c;
            o->pos.vy -= h >> 1;
            return r;
        }
    } while (--n != 0);
    o->pos.vx += move->vx;
    o->pos.vy += move->vy;
    o->pos.vz += move->vz;
    o->area = func_80073A50(o->area, (Obj800895B0 *)o);
    return 0;
}

/* AC1 fdat202 func_80084DAC (MOA bursts at once when unk22.pad is -1): a projectile's tick: blinks, moves;
   on a hit or at the end of its life a sound and its burst, else a light and its trail sprite. */
void func_8008AEB0(BShotEff *o) {
    u8 unused[0x28];
    ShotKind *k;

    k = &D_80094640[o->kind];
    if (o->unk22.pad == -1) {
        goto hit;
    }
    o->blink = o->blink == 0;
    if (func_8008AC68((EffHead *)&o->h, &o->unk22, &o->unk2A, k->unk0, k->unk2) != 0) {
    hit:
        func_80052EE4(7, NULL, (void *)o, 0x7F, 0x2EE0, 0x36B0, 0);
        o->h.unk8 &= 0x7FFFFFFF;
        func_8008994C((void *)o, &o->pos, k->unk6, k->unk7, k->unk8, 0);
        return;
    }
    if (o->h.life == 0) {
        goto hit;
    }
    func_8005C7E0(0, (void *)o, 0, o->h.area, 0xFFFF, k->unk9, k->unk4);
    ((EffHead8008B934 *)func_8008B9AC(0, (s32)o, 0x23, 0x1F4, 0, o->h.area))->life = 0;
}

void func_8008AFF4(EObj8008C780 *o) {
    u8 unused[8];
    SVECTOR w;
    ShotRec t;
    s32 spec;
    s32 g;
    s32 n;
    s32 r;

    o->unkC0 += 0x80;
    if (o->h.life == 0 && o->unk2A.pad != 0) {
        goto burst;
    }
    g = func_80072768(o->h.unk8, (s32)o, (s32)&o->dir, (Sub8004DE88 *)&o->unk2A);
    if (g != 0) {
        func_8008D4B0(g, (Sub8004DE88 *)&o->unk2A, o->unk38 & 0x3FF, ((u32)o->unk38 >> 10) & 0xFF,
                      ((u32)o->unk38 >> 18) & 0x1F, 1);
        func_80089554(o->h.unk8, g, &o->pos.x, &o->dir.vx, (Sub8004DE88 *)&o->unk2A);
        func_8008D4B0(o->unk3C, (Sub8004DE88 *)&o->unk2A, o->unk38 & 0x3FF, ((u32)o->unk38 >> 10) & 0xFF,
                      ((u32)o->unk38 >> 18) & 0x1F, 1);
        t = *(ShotRec *)&o->pos;
        t.unk2 >>= 3;
        t.unk4 >>= 2;
        func_8008D858(0, (void *)&o->unk2A, (s16 *)&t, 5, 1);
    burst:
        spec = o->unk34;
        func_8008C958(0, (void *)o, &spec);
        spec |= 0xF8001C00;
        n = 4;
        do {
            w.vx = o->h.pos.vx + func_80015138(1000) - 500;
            w.vy = o->h.pos.vy + func_80015138(1000) - 500;
            r = func_80015138(1000);
            spec = (spec & ~0x1E000) | ((n * 2 & 0xF) << 13);
            w.vz = o->h.pos.vz + r - 500;
            func_8008C958(0, (void *)&w, &spec);
        } while (--n != 0);
        o->h.life = 0;
        return;
    }
    o->h.pos.vx += o->dir.vx;
    o->h.pos.vy += o->dir.vy;
    o->h.pos.vz += o->dir.vz;
    o->h.area = func_80073A50(o->h.area, (Obj800895B0 *)o);
    if (o->unkC2 != 0) {
        ((EffHead8008B934 *)func_8008B9AC(0, (s32)o, 0x24, 0xB4, 100, o->h.area))->life = 0;
        ((EffHead8008B934 *)func_8008B9AC(0, (s32)o, 0x24, 0xDC, 100, o->h.area))->life = 0;
    } else if (!(o->h.life & 3)) {
        func_8008C958(0, (void *)o, &D_80094A6C);
    }
}

/* AC1 fdat202 func_800851A8 */
void func_8008B2B8(Obj8008B374 *arg0) {
    arg0->unk0 += arg0->unk20;
    arg0->unk2 += arg0->unk22;
    arg0->unk4 += arg0->unk24;
    arg0->unkBC += arg0->unk28;
    arg0->unkBE += arg0->unk2A;
    arg0->unkC0 += arg0->unk2C;
    arg0->unkC4 += arg0->unk1C;
    arg0->unkC5 += arg0->unk1D;
    arg0->unkC6 += arg0->unk1E;
}

/* AC1 fdat202 func_8008523C: a spark's tick: after its delay, draws it (unless its colour is 7) at its kind's
   size for this frame, then steps the frame and its size. */
void func_8008B34C(Spark8008B408 *s) {
    SparkKind *k;

    if (s->delay == 0) {
        s->h.pos.pad = 0;
        k = &D_80094400[s->kind];
        if (s->col != 7) {
            func_8005C7E0(0, (void *)s, 0, s->h.area, D_80093B38[s->col].cd, (u8 *)&D_80093B38[s->col],
                          (k->sizes[s->frame] * s->unkBE) >> 10);
        }
        s->frame += s->step;
        s->unkBC += s->step;
    } else {
        s->delay--;
    }
}

/* AC1 fdat202 func_80085328: grows an effect; it ends when the size runs out. */
void func_8008B43C(EObj8008B4F8 *o) {
    o->unkBE = (o->scale * o->size) >> 12;
    o->size += o->grow;
    if (o->size <= 0) {
        o->life = 0;
    } else {
        o->grow += D_80094A10[o->row].accel;
    }
}

void func_8008B4A8(Obj8008B564 *o) {
    o->unkBE += o->unk1C;
    o->unk1C += o->unk1E;
    if ((s16)o->unkBE <= o->unk20) {
        o->unk16 = 0;
    }
}

/* AC1 fdat202 func_800853D4: the debris tick; the piece dies when unkC0 falls below unk24 or unkBE runs out. */
void func_8008B4E4(EObj8008B5A0 *o) {
    o->unkC0 += o->unk1E;
    if (o->unkC0 < o->unk24) {
    kill:
        o->life = 0;
        return;
    }
    o->unkBE += o->unk1C;
    if (o->unkBE <= 0) {
        goto kill;
    }
    o->unk1E += o->unk22;
    o->unk1C += o->unk20;
}

/* AC1 fdat202 func_80085454 */
void func_8008B55C(Obj8008DBC0 *arg0) {
    arg0->unkC2 += arg0->unk22;
    arg0->unkBC += arg0->unk2C;
    arg0->unkBD += arg0->unk2D;
    arg0->unkBE += arg0->unk2E;
    arg0->unk0 += arg0->unk1C >> 8;
    arg0->unk2 += arg0->unk1E >> 8;
    arg0->unk4 += arg0->unk20 >> 8;
    arg0->unk1C += arg0->unk24;
    arg0->unk1E += arg0->unk26;
    arg0->unk20 += arg0->unk28;
}

/* AC1 fdat202 func_80085510 */
void func_8008B618(Obj8008B6D4 *arg0) {
    arg0->unk0 += arg0->unk1C;
    arg0->unk2 += arg0->unk1E;
    arg0->unk4 += arg0->unk20;
    arg0->unkCA += arg0->unk24;
    arg0->unkCC += arg0->unk26;
    arg0->unkCE += arg0->unk28;
    arg0->unk1E += 6;
}

/* AC1 fdat202 func_80085580: the blast's tick: it grows, its colour steps by its kind's, it rolls along when
   given a position (func_800896E8), and while unk2A is positive it lights its area and leaves a kind-unk2C
   effect (none when that is -1). */
void func_8008B688(EObj8008B744 *arg0) {
    u8 col[4];
    Elem80085580 *e;
    s32 t;
    s32 old;
    u16 pos;

    arg0->size[0] += arg0->grow;
    arg0->size[1] += arg0->grow;
    arg0->size[2] += arg0->grow;
    e = &D_80094650[arg0->kind];
    arg0->col.r += e->unk26;
    arg0->col.g += e->unk27;
    pos = arg0->size[0];
    arg0->col.b += e->unk28;
    arg0->grow += e->unk6;
    old = arg0->unk2E << 16;
    arg0->unk2E = pos;
    if (arg0->at.given != 0) {
        arg0->unk24 = func_800896E8(&arg0->h, old >> 18, (s16)pos >> 2, (s16)e->unk8 >> 2, (Hit *)&arg0->at,
                                    (s32 *)e->unkC, (u32 *)e->unk10, arg0->unk24);
    }
    if (arg0->unk2A > 0) {
        if (e->unk1D != 0xFF) {
            t = (arg0->h.life << 12) / arg0->life;
            func_800293C4(e->unk1A, e->unk1E, t, 0x1000 - t, col);
            func_8005C7E0(0, (Obj80085580 *)arg0, 0, arg0->h.area, 0xFFFF, col, arg0->unk2A);
        }
        arg0->unk2A += arg0->unk2C;
        arg0->unk2C += e->unk18;
        if (e->unk2C != -1) {
            ((EffHead8008B934 *)func_8008B9AC(0, (s32)arg0, e->unk2C, arg0->unk2A >> 1, 0, arg0->h.area))->life = 0;
        }
    }
}

/* AC1 fdat202 func_80085764: sets up an effect object's head: owner, position and area (arg3, or looked up). */
void func_8008B878(EffHead8008B934 *o, s32 arg1, s32 arg2, s32 arg3) {
    o->unk8 = arg1;
    o->pos = *(SVECTOR *)arg2;
    o->pos.pad = 0;
    o->unkC = -1;
    o->unk12 = 0xFF;
    o->kind = 0;
    o->life = -1;
    o->tick = NULL;
    if (arg3 == -1) {
        o->area = func_80073A50(-1, (Obj800895B0 *)o);
    } else {
        o->area = arg3;
    }
}

/* AC1 fdat202 func_800857EC */
void func_8008B8FC(EObj8008B9B8 *o, s32 a, s32 b, SVECTOR *v) {
    o->unk10 = 0;
    o->unkE0 = 0;
    o->unkBC = *v;
    o->unkC4 = a;
    o->unkC6 = b;
    o->unkC8 = o->unkCA = o->unkCC = 0;
}

/* AC1 fdat202 func_8008582C: makes the effect a kind-4 one: a value, two vectors and a colour. */
void func_8008B93C(EObj8008B9F8 *o, s32 a, SVECTOR *p, SVECTOR *q, CVECTOR *c) {
    o->kind = 4;
    o->unkBC = a;
    o->unkBE = 0;
    o->unkC0 = *p;
    o->unkC8 = *q;
    o->unkD0 = *c;
}

/* AC1 fdat202 func_8008589C */
EObj8008BA68 *func_8008B9AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    EObj8008BA68 *obj;

    obj = func_80090678(0);
    if (obj == &D_80092C68) {
        return obj;
    }
    func_8008B878((EffHead8008B934 *)obj, arg0, arg1, arg5);
    obj->kind = 2;
    obj->unkBC = arg2;
    obj->unkBE = arg3;
    obj->unkC0 = arg4;
    obj->tick = NULL;
    return obj;
}

/* AC1 fdat202 func_80085948: spawns a kind-6 effect (no tick); D_80092C68 if the pool is full. */
EObj8008BB08 *func_8008BA4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, CVECTOR *arg6) {
    EObj8008BB08 *obj = (EObj8008BB08 *)func_80090678(0);

    if (obj == (EObj8008BB08 *)&D_80092C68) {
        return obj;
    }
    func_8008B878((EffHead8008B934 *)obj, arg0, arg1, arg5);
    obj->kind = 6;
    obj->unkC0 = arg2;
    obj->unkC2 = arg3;
    obj->unkC4 = arg4;
    obj->col = *arg6;
    obj->tick = NULL;
    return obj;
}

/* AC1 fdat202 func_80085A14: spawns a kind-1 effect (no tick) with a vector, a pair and two values. */
EObj8008BBC8 *func_8008BB0C(s32 arg0, s32 arg1, SVECTOR *arg2, s32 arg3, Vec2s *arg4, s32 arg5) {
    EObj8008BBC8 *obj = (EObj8008BBC8 *)func_80090678(0);

    if (obj == (EObj8008BBC8 *)&D_80092C68) {
        return obj;
    }
    func_8008B878((EffHead8008B934 *)obj, arg0, arg1, -1);
    obj->kind = 1;
    obj->unkBC = *arg2;
    obj->unkC4 = *arg4;
    obj->unkC8 = arg3;
    obj->unkCA = arg5;
    obj->tick = NULL;
    return obj;
}

/* AC1 fdat202 func_80085AFC: traces an effect's way along dir for its range c (from b back along a): a hit
   sets out.pad (1 or 2 by the target's flags) and the effect's life to the ticks it takes to reach it along
   the major axis, and gives the target's unk4; a miss gives 0 and a life of the whole way. */
s32 func_8008BBE4(void *o, SVECTOR *dir, SVECTOR *a, s32 b, s32 c, SVECTOR *out) {
    u8 unused[8];
    s32 seg[6];
    s32 len;
    s32 n;
    s32 hx;
    s32 hy;
    s32 hz;
    s32 m;
    s32 ax;
    s32 k;
    s32 num;
    s32 den;
    Target *t;

    len = func_80028E74(dir->vx * dir->vx + dir->vy * dir->vy + dir->vz * dir->vz);
    if (len == 0) {
        ((EffHead8008B934 *)o)->life = 0;
        return;
    }
    n = c / len + 1;
    seg[0] = ((EffHead8008B934 *)o)->pos.vx;
    seg[1] = ((EffHead8008B934 *)o)->pos.vy;
    seg[2] = ((EffHead8008B934 *)o)->pos.vz;
    if (b != 0) {
        seg[0] -= (a->vx * b) >> 12;
        seg[1] -= (a->vy * b) >> 12;
        seg[2] -= (a->vz * b) >> 12;
    }
    if (c >= 0x3A99) {
        hx = dir->vx * n;
        hy = dir->vy * n;
        hz = dir->vz * n;
        seg[3] = ((EffHead8008B934 *)o)->pos.vx + (hx >> 1);
        seg[4] = ((EffHead8008B934 *)o)->pos.vy + (hy >> 1);
        seg[5] = ((EffHead8008B934 *)o)->pos.vz + (hz >> 1);
        t = func_80075838(seg, (Sub8004DE88 *)out, 6);
        if (t != NULL) {
            goto hit;
        }
        seg[0] = seg[3];
        seg[1] = seg[4];
        seg[2] = seg[5];
        seg[3] = ((EffHead8008B934 *)o)->pos.vx + hx;
        seg[4] = ((EffHead8008B934 *)o)->pos.vy + hy;
        seg[5] = ((EffHead8008B934 *)o)->pos.vz + hz;
        t = func_80075838(seg, (Sub8004DE88 *)out, 6);
        if (t != NULL) {
            goto hit;
        }
        goto miss;
    } else {
        seg[3] = ((EffHead8008B934 *)o)->pos.vx + dir->vx * n;
        seg[4] = ((EffHead8008B934 *)o)->pos.vy + dir->vy * n;
        seg[5] = ((EffHead8008B934 *)o)->pos.vz + dir->vz * n;
        t = func_80075838(seg, (Sub8004DE88 *)out, 6);
        if (t == NULL) {
            goto miss;
        }
    }
hit:
    if ((t->obj->flags & 1) == 0) {
        out->pad = 1;
    } else {
        out->pad = 2;
    }
    if (dir->vx < 0) {
        k = -dir->vx;
    } else {
        k = dir->vx;
    }
    m = k;
    ax = 0;
    if (dir->vy >= 0) {
        k = dir->vy;
    } else {
        k = -dir->vy;
    }
    if (m < k) {
        m = k;
        ax = 1;
    }
    if (dir->vz < 0) {
        k = -dir->vz;
    } else {
        k = dir->vz;
    }
    if (m < k) {
        num = out->vz - ((EffHead8008B934 *)o)->pos.vz;
        den = dir->vz;
    div:
        ((EffHead8008B934 *)o)->life = num / den;
        if (((EffHead8008B934 *)o)->life < 0) {
            ((EffHead8008B934 *)o)->life = 0;
        }
    } else if (ax != 0) {
        num = out->vy - ((EffHead8008B934 *)o)->pos.vy;
        den = dir->vy;
        goto div;
    } else {
        num = out->vx - ((EffHead8008B934 *)o)->pos.vx;
        den = dir->vx;
        goto div;
    }
    return (s32)t->unk4;
miss:
    out->pad = 0;
    ((EffHead8008B934 *)o)->life = n;
    return 0;
}

/* AC1 fdat202 func_80085E98 on MOA's + 4 view: fires the coloured projectile (ticked by func_800899C0) from pos
   along dir; no sound for snd -1. */
EObj8008C038 *func_8008BF7C(s32 arg0, Vec3s *pos, SVECTOR *arg2, SVECTOR *dir, s32 speed, s32 arg5,
                            s32 arg6, CVECTOR *col, s32 arg8, s32 arg9, s32 arg10, s32 *arg11, s32 *arg12,
                            s32 jitter, s32 snd) {
    EObj8008C038 *obj = (EObj8008C038 *)func_80090678(1);
    SVECTOR v;
    s32 half;

    if (obj != (EObj8008C038 *)&D_80092C68) {
        func_8008B878(&obj->h, arg0, (s32)arg2, -1);
        obj->h.kind = 1;
        obj->unkBC = *arg2;
        obj->col = *col;
        obj->unkC8 = arg6;
        obj->unkCA = arg8;
        func_80028FD4(dir, &v);
        if (jitter != 0) {
            half = jitter >> 1;
            v.vx += (func_8002C0F4() & jitter) - half;
            v.vy += (func_8002C0F4() & jitter) - half;
            v.vz += (func_8002C0F4() & jitter) - half;
        }
        obj->vel.vx = (v.vx * speed) >> 12;
        obj->vel.vy = (v.vy * speed) >> 12;
        obj->vel.vz = (v.vz * speed) >> 12;
        obj->pos = *pos;
        obj->unk34 = *arg11;
        obj->unk38 = *arg12;
        obj->unk22 = obj->vel.pad = arg9;
        obj->unk32 = 0;
        if (arg9 == 0) {
            obj->h.pos.pad = 1;
        }
        obj->h.tick = func_800899C0;
        obj->unk3C = func_8008BBE4(obj, &obj->vel, &v, arg10, arg5, (SVECTOR *)&obj->unk2C);
        func_800899C0(obj);
        if (snd != -1) {
            func_800530D4(snd, (Sub8004DE88 *)arg2, 0x5A, 0);
        }
    }
    return obj;
}

/* AC1 fdat202 func_800860EC: fires a projectile along dir (normalised, jittered by up to jitter, times speed
   >> 12; ticked by func_80089CE0, which runs once at once) from pos, with sound snd (func_800530D4). */
EObj80089D9C *func_8008C1D0(s32 arg0, Vec3s *pos, Sub8004DE88 *arg2, SVECTOR *dir, s32 speed, s32 arg5,
                            s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 *arg10, s32 *arg11, s32 jitter,
                            s32 snd) {
    EObj80089D9C *obj = (EObj80089D9C *)func_80090678(1);
    SVECTOR v;
    s32 half;

    if (obj != (EObj80089D9C *)&D_80092C68) {
        func_8008B878(&obj->h, arg0, (s32)arg2, -1);
        obj->h.kind = 2;
        obj->unkBC = arg6;
        obj->unkBE = arg7;
        obj->unkC0 = 100;
        func_80028FD4(dir, &v);
        if (jitter != 0) {
            half = jitter >> 1;
            v.vx += (func_8002C0F4() & jitter) - half;
            v.vy += (func_8002C0F4() & jitter) - half;
            v.vz += (func_8002C0F4() & jitter) - half;
        }
        obj->vel.vx = (v.vx * speed) >> 12;
        obj->vel.vy = (v.vy * speed) >> 12;
        obj->vel.vz = (v.vz * speed) >> 12;
        obj->pos = *pos;
        obj->unk34 = *arg10;
        obj->unk38 = *arg11;
        obj->unk22 = arg8;
        obj->unk32 = 0;
        obj->h.tick = func_80089CE0;
        obj->unk3C = func_8008BBE4(obj, &obj->vel, &v, arg9, arg5, (SVECTOR *)&obj->unk2C);
        func_80089CE0(obj);
        func_800530D4(snd, arg2, 0x5A, 0);
    }
    return obj;
}

/* AC1 fdat202 func_800862E8 on MOA's + 4 view: fires the homing projectile (ticked by func_8008A3C8) at
   target; MOA takes func_8008B8FC's argument from the kind's row (byte 0x17) instead of a parameter, and
   reads the table through a local (base before index). */
EObj8008C478 *func_8008C3BC(s32 arg0, Vec3s *pos, s32 arg2, SVECTOR *arg3, SVECTOR *dir, s32 kind, s32 arg7,
                            void *target) {
    EObj8008C478 *obj = (EObj8008C478 *)func_80090678(1);
    HomingKind *row;
    HomingKind *tbl;

    if (obj == (EObj8008C478 *)&D_80092C68) {
        return obj;
    }
    func_8008B878(&obj->h, arg0, arg2, -1);
    tbl = D_80094438;
    row = &tbl[kind];
    func_8008B8FC((EObj8008B9B8 *)obj, ((u8 *)&row->unk16)[1], 0, arg3);
    obj->dir = *dir;
    obj->pos = *pos;
    obj->kind = kind;
    obj->target = target;
    obj->unk34 = 0;
    obj->unk3C = 0;
    obj->unk3E = arg7;
    obj->unk42 = 0;
    func_80078E30(target, &obj->aim);
    obj->blink = func_8002C0F4() & 1;
    obj->h.life = row->life;
    obj->h.tick = func_8008A3C8;
    return obj;
}

/* Fires the projectile effect ticked by func_8008AEB0 (BShotEff) from pos along dir: a step of its kind's
   speed (func_8008ABA8) unless a segment 0x40 long either side of at hits something at once (unk22.pad -1). */
BShotEff *func_8008C50C(s32 arg0, Vec3s *pos, SVECTOR *at, SVECTOR *arg3, SVECTOR *dir, s32 arg5, s32 kind,
                        s32 life) {
    SVECTOR v;
    Sub8004DE88 hit;
    s32 seg[6];
    BShotEff *obj = (BShotEff *)func_80090678(1);
    ShotKind *row;

    if (obj != (BShotEff *)&D_80092C68) {
        func_8008B878(&obj->h, arg0, (s32)at, -1);
        func_8008B8FC((EObj8008B9B8 *)obj, arg5, 0, arg3);
        obj->unk22 = *dir;
        obj->pos = *pos;
        obj->kind = kind;
        obj->h.life = life;
        obj->blink = func_8002C0F4() & 1;
        row = &D_80094640[kind];
        func_80014714(dir, 0x40, &v);
        seg[0] = at->vx - v.vx;
        seg[1] = at->vy - v.vy;
        seg[2] = at->vz - v.vz;
        seg[3] = at->vx + v.vx;
        seg[4] = at->vy + v.vy;
        seg[5] = at->vz + v.vz;
        if (func_80075838(seg, &hit, 6) != NULL) {
            obj->unk22.pad = -1;
        } else {
            func_8008ABA8(dir, row->unk0, row->unk2, &obj->unk2A);
        }
        obj->h.tick = func_8008AEB0;
    }
    return obj;
}

/* AC1 fdat202 func_80086598: fires the second projectile (ticked by func_8008AFF4) from pos along dir. */
EObj8008C780 *func_8008C6C4(s32 arg0, Vec3s *pos, s32 *arg2, s32 *arg3, s32 arg4, SVECTOR *arg5, SVECTOR *dir,
                            s32 arg7, s32 arg8) {
    EObj8008C780 *obj = (EObj8008C780 *)func_80090678(1);

    if (obj == (EObj8008C780 *)&D_80092C68) {
        return obj;
    }
    func_8008B878(&obj->h, arg0, arg4, -1);
    func_8008B8FC((EObj8008B9B8 *)obj, arg7, 0, arg5);
    obj->blink = func_8002C0F4() & 1;
    obj->unkC2 = arg7 != 0x37;
    obj->pos = *pos;
    obj->unk34 = *arg2;
    obj->unk38 = *arg3;
    obj->dir.pad = 0;
    obj->dir = *dir;
    obj->unk3C = func_8008BBE4(obj, &obj->dir, 0, 0, arg8, &obj->unk2A);
    obj->h.tick = func_8008AFF4;
    return obj;
}

/* AC1 fdat202 func_800866F0: spawns a trail segment (ticked by func_8008B2B8) with its colours, velocity and
   arg8. */
void *func_8008C808(s32 arg0, void *arg1, SVECTOR *arg2, s32 arg3, s32 arg4, CVECTOR *arg5,
                    CVECTOR *arg6, SVECTOR *arg7, SVECTOR *arg8, s32 arg9) {
    TrailSeg8008C8C4 *obj = (TrailSeg8008C8C4 *)func_80090678(0);

    if (obj == (TrailSeg8008C8C4 *)&D_80092C68) {
        return obj;
    }
    func_8008B878(&obj->h, arg0, (s32)arg1, arg9);
    obj->h.kind = 1;
    obj->unkBC = *arg2;
    obj->unkC8 = arg3;
    obj->unkCA = arg4;
    obj->col2 = *arg5;
    obj->col = *arg6;
    obj->vel = *arg7;
    obj->unk28 = *arg8;
    obj->h.tick = func_8008B2B8;
    return obj;
}

/* AC1 fdat202 func_80086854: spawns a kind-2 spark (ticked by func_8008B34C) from the packed word *arg2: bits 0-2
   its kind (7: none), 3-4 its step, 5-9 its life, 10-12 its colour, 13-16 its delay, 17-26 its scale, 27-31 the
   sound to play at it (0x1F: none). */
EObj8008BA68 *func_8008C958(s32 arg0, void *arg1, s32 *arg2) {
    Spark8008B408 *obj;
    Elem80086854 *e;
    SparkKind *kind;

    if ((*arg2 & 7) == 7) {
        return &D_80092C68;
    }
    obj = (Spark8008B408 *)func_80090678(0);
    if (obj == (Spark8008B408 *)&D_80092C68) {
        return &D_80092C68;
    }
    if (((u32)*arg2 >> 27) != 0x1F) {
        e = &D_800943C4[(u32)*arg2 >> 27];
        func_800530D4(e->unk0, (Sub8004DE88 *)arg1, e->unk4, e->unk6);
    }
    kind = &D_80094400[*arg2 & 7];
    func_8008B878(&obj->h, arg0, (s32)arg1, -1);
    obj->h.kind = 2;
    obj->unkBC = kind->unk0;
    obj->kind = ((SparkWord *)arg2)->kind;
    obj->unkBE = ((SparkWord *)arg2)->scale;
    obj->unkC0 = 100;
    obj->col = ((SparkWord *)arg2)->col;
    obj->step = ((SparkWord *)arg2)->step;
    obj->delay = ((SparkWord *)arg2)->delay;
    obj->h.life = ((SparkWord *)arg2)->life + obj->delay - 1;
    if (obj->delay != 0) {
        obj->h.pos.pad = 1;
    }
    obj->h.tick = func_8008B34C;
    obj->frame = 0;
    return (EObj8008BA68 *)obj;
}

/* AC1 fdat202 func_800869F0 */
void func_8008CB04(s32 arg0, SVECTOR *pos, s32 spread, s32 n, s32 *spec) {
    SVECTOR v;
    s32 spec2;
    s32 d = spread * 2;

    if (n == 0) {
        return;
    }
    func_8008C958(arg0, (void *)pos, spec);
    if (n > 0) {
        spec2 = *spec | 0xF8001C00;
        do {
            v.vx = pos->vx + func_80015138(d) - spread;
            v.vy = pos->vy + func_80015138(d) - spread;
            v.vz = pos->vz + func_80015138(d) - spread;
            func_8008C958(arg0, (void *)&v, &spec2);
        } while (--n != 0);
    }
}

/* AC1 fdat202 func_80086AD8: spawns a growth effect from row of the growth table (ticked by func_8008B43C,
   which runs once now). */
EObj8008B4F8 *func_8008CBE8(s32 arg0, s32 arg1, s32 arg2, s32 row, s32 scale) {
    EObj8008B4F8 *obj = (EObj8008B4F8 *)func_80090678(0);
    Grow80098C94 *g;

    if (obj != (EObj8008B4F8 *)&D_80092C68) {
        func_8008B878((EffHead8008B934 *)obj, arg0, arg1, -1);
        ((EObj8008BA68 *)obj)->kind = 2;
        g = &D_80094A10[row];
        obj->unkBC = arg2;
        obj->unkBE = 0;
        obj->unkC0 = 0;
        obj->unk1C = 0;
        obj->scale = scale;
        obj->row = row;
        obj->size = g->size;
        obj->grow = g->grow;
        obj->life = g->life;
        obj->tick = func_8008B43C;
        func_8008B43C(obj);
    }
    return obj;
}

/* AC1 fdat202 func_80086BC4 */
Obj8008B564 *func_8008CCC8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Obj8008B564 *obj;

    obj = (Obj8008B564 *)func_80090678(0);
    if (obj != (Obj8008B564 *)&D_80092C68) {
        func_8008B878((EffHead8008B934 *)obj, arg0, arg1, -1);
        obj->kind = 2;
        obj->unkBC = arg2;
        obj->unkBE = arg3;
        obj->unkC0 = 0;
        obj->unk20 = arg6;
        obj->unk1C = arg4;
        obj->unk1E = arg5;
        obj->tick = func_8008B4A8;
        func_8008B4A8(obj);
    }
    return obj;
}

/* AC1 fdat202 func_80086C9C: spawns a kind-5 debris effect (ticked by func_8008B4E4), with sound arg10
   (-1: none) loudest for small pieces; D_80092C68 if the pool is full. */
EObj8008B5A0 *func_8008CD8C(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                            s32 arg8, s32 arg9, s32 arg10, u8 *arg11) {
    EObj8008B5A0 *obj = (EObj8008B5A0 *)func_80090678(0);

    if (obj == (EObj8008B5A0 *)&D_80092C68) {
        return obj;
    }
    func_8008B878((EffHead8008B934 *)obj, arg0, (s32)arg1, -1);
    if (arg10 != -1) {
        func_80052EE4(arg10, arg11, arg1, (arg6 >> 3) + 0x32, 0x14D5, 0x1A0A, 0x10 - (arg6 >> 3));
    }
    obj->kind = 5;
    obj->unkBC = arg2;
    obj->unkBE = arg3;
    obj->unkC0 = arg4;
    obj->unkC2 = 100;
    obj->unk1C = arg5;
    obj->unk1E = arg6;
    obj->unk20 = arg7;
    obj->unk22 = arg8;
    obj->unk24 = arg9;
    obj->tick = func_8008B4E4;
    return obj;
}

/* AC1 fdat202 func_80086DDC */
void func_8008CEC4(s32 arg0, SVECTOR *pos, s32 spread, s32 n, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8,
                   s32 snd) {
    SVECTOR v;
    s32 d;
    s32 a;
    s32 b;

    v.vy = pos->vy;
    d = spread * 2;
    while (--n != -1) {
        v.vx = pos->vx + func_80015138(d) - spread;
        v.vz = pos->vz + func_80015138(d) - spread;
        a = arg5 + func_80015138(arg7);
        b = arg6 + func_80015138(arg8);
        func_8008CD8C(arg0, (void *)&v, arg4, a, b, a >> 3, b >> 2, -a >> 6, -(b / ((func_8002C0F4() & 7) + 0x1B)), b >> 2,
                      snd, NULL);
        snd = -1;
    }
}

/* AC1 fdat202 func_80086F20: spawns a kind-6 drifting particle (ticked by func_8008B55C) turning at rate from
   angle, with its velocity, acceleration, colour and colour step. */
EObj8008D0C4 *func_8008D008(s32 arg0, s32 arg1, s32 arg2, s32 angle, s32 rate, SVECTOR *vel, SVECTOR *acc,
                            CVECTOR *col, CVECTOR *dcol) {
    EObj8008D0C4 *obj = (EObj8008D0C4 *)func_80090678(0);

    if (obj == (EObj8008D0C4 *)&D_80092C68) {
        return obj;
    }
    func_8008B878(&obj->h, arg0, arg1, -1);
    obj->h.kind = 6;
    obj->unkC0 = arg2;
    obj->angle = angle;
    obj->unkC4 = 100;
    obj->col = *col;
    obj->vel = *vel;
    obj->vel.pad = rate;
    obj->acc = *acc;
    obj->dcol = *dcol;
    obj->h.tick = func_8008B55C;
    return obj;
}

/* AC1 fdat202 func_80087070: spawns a kind-3 falling piece (ticked by func_8008B618) at rot, with its velocity
   and spin. */
EObj8008D200 *func_8008D144(s32 arg0, s32 arg1, SVECTOR *rot, Blk14 *arg3, SVECTOR *vel, SVECTOR *spin, s32 arg6,
                            s32 arg7) {
    EObj8008D200 *obj = (EObj8008D200 *)func_80090678(0);

    if (obj == (EObj8008D200 *)&D_80092C68) {
        return obj;
    }
    func_8008B878(&obj->h, arg0, arg1, arg7);
    obj->h.kind = 3;
    obj->unkBC = *arg3;
    obj->rot = *rot;
    obj->unkD2 = arg6;
    obj->vel = *vel;
    obj->spin = *spin;
    obj->h.tick = func_8008B618;
    return obj;
}

/* AC1 fdat202 func_800871CC */
s32 func_8008D290(s32 arg0) {
    return ((func_8002C0F4() * arg0) >> 15) - (arg0 >> 1);
}

/* AC1 fdat202 func_80087208 */
void func_8008D2C8(u8 *r, u8 *g, u8 *b) {
    s32 cr = *r;
    s32 cg = *g;
    s32 cb = *b;
    s32 avg = (cr + cg + cb) / 3;
    s32 hi;
    s32 lo;

    if (cg < cr) {
        hi = cr;
        lo = cg;
    } else {
        hi = cg;
        lo = cr;
    }
    if (hi < cb) {
        hi = cb;
    }
    if (cb < lo) {
        lo = cb;
    }
    hi -= lo;
    *r = func_8008D290(hi) + avg;
    *g = func_8008D290(hi) + avg;
    *b = func_8008D290(hi) + avg;
}

/* AC1 fdat202 func_800872EC */
void func_8008D3A8(u8 *r, u8 *g, u8 *b, u8 *a) {
    s32 cr = *r;
    s32 cg = *g;
    s32 cb = *b;
    s32 ca = *a;
    s32 avg = (cr + cg + cb + ca) >> 2;
    s32 hi;
    s32 lo;

    if (cg >= cr) {
        hi = cg;
        lo = cr;
    } else {
        hi = cr;
        lo = cg;
    }
    if (hi < cb) {
        hi = cb;
    }
    if (hi < ca) {
        hi = ca;
    }
    if (cb < lo) {
        lo = cb;
    }
    if (ca < lo) {
        lo = ca;
    }
    hi -= lo;
    *r = func_8008D290(hi) + avg;
    *g = func_8008D290(hi) + avg;
    *b = func_8008D290(hi) + avg;
    *a = func_8008D290(hi) + avg;
}

/* fdat207 func_8008D56C (parked there): AC1 fdat202 func_800873F8, the shatter spawner. The random angles go
   through a cast of func_8002C0F4 to a u64 return (found by decomp-permuter): the DImode temporaries shift
   global-alloc so the counter i takes s3 behind the area loop's &e->uv1 pointer, as retail (with the plain
   call i outranks it). The cast changes no instruction. */
void func_8008D4B0(s32 arg0, Sub8004DE88 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    PartTime buf[0x41];
    u8 unused[8]; /* retail keeps 8 bytes here it never touches */
    SVECTOR ang;
    SVECTOR vel;
    SVECTOR spin;
    SVECTOR rot;
    PartTime *e;
    s32 i;
    s32 area;
    EObj8008D200 *obj;

    if (arg4 > 0x40) {
        arg4 = 0x40;
    }
    if ((BActor *)arg0 >= D_801CF9A8 && (BActor *)arg0 <= &D_801CF9A8[1]) {
        if (!(((BActor *)arg0)->unk32 & 9)
            && func_8005C1A8(((BActor *)arg0)->model, ((BActor *)arg0)->unk8.unk6 + 0x80, &((BActor *)arg0)->unk8,
                             &((BActor *)arg0)->unk10, arg4, (s32)buf) != 0) {
        spawn:
            area = func_80073A50(-1, (void *)arg1);
            e = buf;
            i = arg4;
            while (--i != -1) {
                if (e->t != -1) {
                    vel.vx = func_80015168(0x32);
                    vel.vy = func_80015168(0x32) - 0x23;
                    vel.vz = func_80015168(0x32);
                    spin.vx = func_80015168(0x80);
                    spin.vy = func_80015168(0x80);
                    spin.vz = func_80015168(0x80);
                    ang.vx = ((u64 (*)(void))func_8002C0F4)() & 0xFFF;
                    ang.vy = ((u64 (*)(void))func_8002C0F4)() & 0xFFF;
                    ang.vz = ((u64 (*)(void))func_8002C0F4)() & 0xFFF;
                    if (!(arg5 & 1)) {
                        arg1 = (void *)&e->centre;
                    }
                    obj = func_8008D144(arg0, (s32)arg1, &ang, (Blk14 *)&e->uv0, &vel, &spin, arg2, area);
                    obj->h.life = func_80015168(arg3 >> 2) + arg3;
                }
                e++;
            }
        }
        return;
    }
    if ((MapObj *)arg0 >= (MapObj *)D_801CDCE0 && (MapObj *)arg0 <= &((MapObj *)D_801CDCE0)[0x7F]) {
        if (func_8005C1A8((ModelInst *)((MapObj *)arg0)->unk10, ((MapObj *)arg0)->pos.pad + 0xA0,
                          (Sub8004DE88 *)&((MapObj *)arg0)->pos, (Sub8004DE88 *)&((MapObj *)arg0)->rot, arg4, (s32)buf) != 0) {
            goto spawn;
        }
        return;
    }
    if ((Area *)arg0 >= (Area *)D_801B8DB8 && (Area *)arg0 <= &((Area *)D_801B8DB8)[((AreaTab *)D_801B8DB8)->count - 1]
        && ((((Area *)arg0)->flags >> 17) & 1)) {
        rot.vz = 0;
        rot.vx = 0;
        rot.vy = ((Area *)arg0)->unk16 << 10;
        if (func_8005C1A8(NULL, ((Area *)arg0)->tmd + 0x104, (Sub8004DE88 *)&((Area *)arg0)->unk10,
                          (Sub8004DE88 *)&rot, arg4, (s32)buf) != 0) {
            e = buf;
            i = arg4;
            while (--i != -1) {
                if (e->t != -1) {
                    if (e->tri == 0) {
                        func_8008D3A8((u8 *)&e->uv0, (u8 *)&e->uv1, (u8 *)&e->uv2, (u8 *)&e->uv3);
                        func_8008D3A8((u8 *)&e->uv0 + 1, (u8 *)&e->uv1 + 1, (u8 *)&e->uv2 + 1, (u8 *)&e->uv3 + 1);
                    } else {
                        func_8008D2C8((u8 *)&e->uv0, (u8 *)&e->uv1, (u8 *)&e->uv2);
                        func_8008D2C8((u8 *)&e->uv0 + 1, (u8 *)&e->uv1 + 1, (u8 *)&e->uv2 + 1);
                    }
                }
                e++;
            }
            goto spawn;
        }
    }
}

/* AC1 fdat202 func_80087798: spawns an expanding blast of kind arg3 (ticked by func_8008B688) with random turns
   (kind 0x13: a yaw only), starting from its kind's size and colour, at arg2 (copied when arg4) or with none;
   D_80092C68 if the pool is full. */
void *func_8008D858(s32 arg0, void *arg1, s16 *arg2, s32 arg3, s32 arg4) {
    EObj8008B744 *obj = (EObj8008B744 *)func_80090678(1);
    BlastKind *k;

    if (obj == (EObj8008B744 *)&D_80092C68) {
        return obj;
    }
    func_8008B878(&obj->h, arg0, (s32)arg1, -1);
    obj->h.kind = 4;
    k = (BlastKind *)&D_80094650[arg3];
    obj->unkBC = k->unk0;
    if (k->unk0 == 0xFF) {
        obj->h.pos.pad = 1;
    }
    obj->unkBE = 0;
    if (arg3 == 0x13) {
        obj->rot[2] = 0;
        obj->rot[0] = 0;
        obj->rot[1] = func_8002C0F4() & 0xFFF;
    } else {
        obj->rot[0] = func_8002C0F4() & 0xFFF;
        obj->rot[1] = func_8002C0F4() & 0xFFF;
        obj->rot[2] = func_8002C0F4() & 0xFFF;
    }
    obj->size[0] = obj->size[1] = obj->size[2] = k->size;
    obj->col = k->col;
    if (arg4 != 0) {
        obj->at.pos = *(Vec3s *)arg2;
        obj->unk2A = k->unk14;
        obj->unk2C = k->unk16;
    } else {
        obj->at.given = 0;
        obj->unk2C = 0;
        obj->unk2A = 0;
    }
    obj->unk24 = 0;
    obj->kind = arg3;
    obj->grow = k->grow;
    obj->unk2E = 0;
    obj->life = obj->h.life = k->life;
    obj->h.tick = func_8008B688;
    return obj;
}

/* AC1 fdat202 func_8008792C: ticks every live effect, then counts down their lives (an effect whose life
   reaches -1 frees its slot) and latches each slot's state into unkC for the next frame. */
void func_8008DA10(void) {
    Elem801EAA64 *p;
    s32 i;

    p = D_801D1D2C;
    i = 0x100;
    do {
        if (p->unk6 >= 0 && ((EffHead8008B934 *)p)->unkC >= 0 && ((EffHead8008B934 *)p)->tick != NULL) {
            ((EffHead8008B934 *)p)->tick(p);
        }
        p++;
    } while (--i != 0);
    p = D_801D1D2C;
    i = 0x100;
    do {
        if (((EffHead8008B934 *)p)->unkC >= 0 && p->unk6 >= 0 && ((EffHead8008B934 *)p)->life != -1) {
            if (--((EffHead8008B934 *)p)->life == -1) {
                p->unk6 = -1;
            }
        }
        ((EffHead8008B934 *)p)->unkC = p->unk6;
        p++;
    } while (--i != 0);
}

/* AC1 fdat202 func_80087A24 */
void func_8008DB04(Obj8008DBC0 *arg0) {
    arg0->unkC2 += arg0->unk22;
    arg0->unkBC -= arg0->unk2C;
    arg0->unkBD -= arg0->unk2D;
    arg0->unkBE -= arg0->unk2E;
}

/* AC1 fdat202 func_80087A68: spawns a kind-6 particle (ticked by func_8008DB04) turning at rate from angle,
   for life ticks, with its colour and colour step, jittered by up to jitter on each axis. */
EObj8008D0C4 *func_8008DB48(s32 arg0, s32 arg1, s32 angle, s32 rate, s32 life, CVECTOR *col, CVECTOR *dcol,
                            s32 jitter) {
    EObj8008D0C4 *obj = (EObj8008D0C4 *)func_80090678(0);
    s32 half;

    if (obj == (EObj8008D0C4 *)&D_80092C68) {
        return obj;
    }
    func_8008B878(&obj->h, 0, arg0, -1);
    obj->h.kind = 6;
    obj->unkC0 = arg1;
    obj->angle = angle;
    obj->unkC4 = 100;
    obj->col = *col;
    if (jitter != 0) {
        half = jitter >> 1;
        obj->h.pos.vx += (func_8002C0F4() & jitter) - half;
        obj->h.pos.vy += (func_8002C0F4() & jitter) - half;
        obj->h.pos.vz += (func_8002C0F4() & jitter) - half;
    }
    obj->dcol = *dcol;
    obj->vel.pad = rate;
    obj->h.life = life;
    obj->h.tick = func_8008DB04;
    return obj;
}

/* AC1 fdat202 func_80087BC8 (MOA: a soft hit also sets off its kind's blast, col.cd) */
void func_8008DC94(EObj8008DD50 *o) {
    PieceKind8008DFD4 *k = &D_80093C34[o->kind];
    SVECTOR old;
    s32 seg[6];
    Vec3s p;
    s32 hit;
    Target *t;

    hit = func_80072768(o->h.unk8, (s32)o, (s32)o->vel, (Sub8004DE88 *)&o->hit);
    if (hit == 0) {
        old = o->h.pos;
        o->vel[1] += 8;
        if (o->vel[1] > 500) {
            o->vel[1] = 500;
        }
        o->h.pos.vx += o->vel[0];
        o->h.pos.vy += o->vel[1];
        o->h.pos.vz += o->vel[2];
        o->h.area = func_80073A50(o->h.area, (Obj800895B0 *)o);
        seg[0] = old.vx;
        seg[1] = old.vy;
        seg[2] = old.vz;
        seg[3] = o->h.pos.vx;
        seg[4] = o->h.pos.vy;
        seg[5] = o->h.pos.vz;
        t = func_80075838(seg, (Sub8004DE88 *)&o->hit, 6);
        if (t == NULL) {
            return;
        }
        if (t->obj->flags & 1) {
            o->hit.pad = 2;
        } else {
            o->hit.pad = 1;
        }
        hit = (s32)t->unk4;
    }
    func_8008D4B0(hit, (Sub8004DE88 *)&o->hit, o->settle & 0x3FF, (o->settle >> 10) & 0xFF, (o->settle >> 18) & 0x1F, 1);
    func_80089554(o->h.unk8, hit, &o->pos.x, o->vel, (Sub8004DE88 *)&o->hit);
    if (o->hit.pad == 2) {
        func_8008CD8C(0, (Sub8004DE88 *)&o->hit, 0x28, 0xC0, 0x300, 0xC, 0x30, -1, -0x18, 0x30, 0x41, NULL);
    }
    if (o->hit.pad == 1) {
        if (k->col.cd != 0xFF) {
            p = o->pos;
            func_8008D858(o->h.unk8, &o->hit, &p.x, k->col.cd, 1);
        }
        func_8008C958(0, (Obj800895B0 *)&o->hit, &o->spark);
    }
    o->h.life = 0;
}

/* AC1 fdat202 func_80087DEC (MOA: kind byte 6, the kind and its colour kept in the piece) */
EObj8008DD50 *func_8008DF18(s32 arg0, Sub8004DE88 *at, s32 arg2, Vec3s *pos, s32 kind, s32 arg5, SVECTOR *rot) {
    BActor *a = (BActor *)arg0;
    SVECTOR v;
    SVECTOR d;
    SVECTOR u;
    SVECTOR r;
    PieceKind8008DFD4 *k;
    EObj8008DD50 *obj;
    s32 n;

    d = *(SVECTOR *)&a->unk10;
    d.vx = 0x100 - d.vx;
    k = &D_80093C34[kind];
    n = k->count;
    while (--n != -1) {
        obj = (EObj8008DD50 *)func_80090678(1);
        if (obj == (EObj8008DD50 *)&D_80092C68) {
            return obj;
        }
        func_8008B878(&obj->h, arg0, (s32)at, -1);
        r = *rot;
        r.vx = 0;
        obj->h.kind = 6;
        obj->unkC0 = 0x11A;
        obj->unkC2 = 0x38;
        obj->unkC4 = 100;
        obj->col = k->col;
        obj->kind = kind;
        obj->pos = *pos;
        obj->spark = k->spark;
        obj->settle = k->settle;
        obj->h.tick = func_8008DC94;
        r = d;
        r.vx += func_8002C0F4() & 0x1FF;
        r.vy = (r.vy + (k->turn + ((k->spread >> 1) - (func_8002C0F4() & k->spread)))) & 0xFFF;
        func_80014B30(&r, &u);
        func_80028FD4(&u, &v);
        obj->vel[0] = ((v.vx * k->speed) >> 12) + ((a->unk8.unk0 - a->prev.vx) >> 2);
        obj->vel[1] = ((v.vy * k->speed) >> 12) + ((a->unk8.unk2 - a->prev.vy) >> 2);
        obj->vel[2] = ((v.vz * k->speed) >> 12) + ((a->unk8.unk4 - a->prev.vz) >> 2);
        obj->hit.pad = 0;
        obj->h.life = k->life;
    }
    func_800530D4(k->snd, at, 0x5A, 0);
    return obj;
}

/* The last effect other than arg0 that boxes hit (unk11 bit 0) and the sweep arg1-arg3 (func_80012BAC,
   arg4 its mode) reaches, flagged (unk15); with arg4 == 0 the first one. 0 if none. */
s32 func_8008E200(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Elem801EAA64 *p = D_801D1D2C;
    Elem801EAA64 *last = NULL;
    s32 i = 0x100;

    do {
        if ((s32)p != arg0 && p->unk6 != -1 && (p->unk11 & 1)
            && func_80012BAC(arg1, arg2, arg3, arg4, (Sub8004DE88 *)p, p->unk13, p->unk14) != 0) {
            p->unk15 = 1;
            if (arg4 == 0) {
                return (s32)p;
            }
            last = p;
        }
        p++;
    } while (--i != 0);
    return (s32)last;
}

/* The first effect other than arg0 that boxes hit (unk11 bit 0) and the segment arg1-arg2 reaches
   (func_80013270 against its half sizes), flagged (unk15); 0 if none. */
s32 func_8008E304(s32 arg0, s32 arg1, s32 arg2, Sub8004DE88 *arg3) {
    Elem801EAA64 *p = D_801D1D2C;
    s32 i = 0x100;

    do {
        if ((s32)p != arg0 && p->unk6 != -1 && (p->unk11 & 1)
            && func_80013270(arg1, arg2, arg3, (Sub8004DE88 *)p, p->unk13, p->unk14) != 0) {
            p->unk15 = 1;
            return (s32)p;
        }
        p++;
    } while (--i != 0);
    return 0;
}

/* func_8008E6D8's effect tick: it moves along dir at speed (accel eases it to a stop), sways up and down by
   swayStep within +-swayMax, and blows up (sound 6, func_8008D858's blast) on unk15, at the end of its life,
   on a wall (func_80075838), on an object other than its owner (func_80072768) or within radius of an actor
   once unk3A has run out. */
void func_8008E3F0(EObj8008E794 *o) {
    SVECTOR v;
    SVECTOR unused; /* retail keeps these bytes and never touches them */
    Sub8004DE88 hit;
    s32 seg[6];
    BActor *a;
    s32 t;
    s32 i;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 rad;

    if (o->h.unk15 == 1) {
        goto blast;
    }
    if (o->speed > 0) {
        func_80014714(&o->dir, o->speed, &v);
        o->speed += o->accel;
        if (o->speed <= 0) {
            o->speed = 0;
            o->accel = 0;
        }
    } else {
        v.vx = v.vy = v.vz = 0;
    }
    if (o->swayMax != 0) {
        if (o->sway > o->swayMax || o->sway < -o->swayMax) {
            o->swayStep = -o->swayStep;
        }
        o->sway += o->swayStep;
        v.vy += o->sway;
    }
    if (o->unk3A != 0) {
        o->unk3A--;
        rad = 0;
    } else {
        rad = o->radius;
    }
    if (o->h.life == 0) {
        goto blast;
    }
    seg[0] = o->h.pos.vx;
    seg[1] = o->h.pos.vy;
    seg[2] = o->h.pos.vz;
    seg[3] = o->h.pos.vx + v.vx;
    seg[4] = o->h.pos.vy + v.vy;
    seg[5] = o->h.pos.vz + v.vz;
    if (func_80075838(seg, &hit, 6) != NULL) {
        goto blast;
    }
    t = func_80072768(o->h.unk8, (s32)o, (s32)&v, &hit);
    if (t != 0 && t != o->owner) {
        goto blast;
    }
    if (rad != 0) {
        a = D_801CF9A8;
        for (i = 2; i != 0; i--) {
            if (a->rec != NULL) {
                dx = (a->unk8.unk0 - o->h.pos.vx) >> 2;
                dy = (a->unk8.unk2 - o->h.pos.vy) >> 2;
                dz = (a->unk8.unk4 - o->h.pos.vz) >> 2;
                if (dx * dx + dy * dy + dz * dz < rad * rad) {
                    goto blast;
                }
            }
            a++;
        }
    }
    o->h.pos.vx += v.vx;
    o->h.pos.vy += v.vy;
    o->h.pos.vz += v.vz;
    o->h.area = func_80073A50(o->h.area, (Obj800895B0 *)o);
    return;
blast:
    func_80052EE4(6, NULL, (Sub8004DE88 *)o, 0x7F, 0x2EE0, 0x36B0, 0);
    func_8008D858(0, o, &o->unk34.x, o->unk33, 1);
    o->h.life = 0;
}

/* Spawns the kind-4 effect (ticked by func_8008E3F0) of row arg3 of D_80093C08 at arg2 for actor arg0,
   aimed along arg2's direction; arg4 is the blast's sizes. */
EObj8008E794 *func_8008E6D8(s32 arg0, s32 arg1, SVECTOR *arg2, s32 arg3, Vec3s *arg4) {
    SVECTOR ang;
    CVECTOR col;
    EObj8008E794 *o;
    Row8008E794 *r;

    o = (EObj8008E794 *)func_80090678(1);
    col = D_80051E80;
    r = &D_80093C08[arg3];
    if (o == (EObj8008E794 *)&D_80092C68) {
        return o;
    }
    {
        func_8008B878(&o->h, (s32)o, arg1, -1);
        func_80014E9C(arg2->vx, arg2->vy, arg2->vz, &ang);
        o->h.unk13 = 0x32;
        o->h.unk14 = 0x32;
        o->owner = arg0;
        o->dir = *arg2;
        o->speed = r->speed;
        o->accel = r->accel;
        o->radius = r->radius;
        o->sway = o->swayMax = r->swayMax;
        o->swayStep = -1;
        o->unk33 = r->unk8;
        o->unk34 = *arg4;
        o->unk3A = r->unkC;
        o->h.tick = func_8008E3F0;
        o->h.kind = 4;
        o->unkBC = 0x3F;
        o->unkBE = 0;
        o->unkC0 = ang;
        o->unkC8 = r->unkE;
        o->unkD0 = col;
        o->h.unk11 = 1;
        o->h.life = r->life;
    }
    return o;
}

void func_8008E8D0(EObj8008ECD4 *o) {
    SVECTOR d;
    ShotRec t;
    s32 g;
    s32 n;

    if (o->h.life == 0) {
        if (o->unk2A.pad == 0) {
            goto move;
        }
        d.vx = o->unk2A.vx - o->h.pos.vx;
        d.vy = o->unk2A.vy - o->h.pos.vy;
        d.vz = o->unk2A.vz - o->h.pos.vz;
        if (func_80072768(o->h.unk8, (s32)o, (s32)&d, (Sub8004DE88 *)&o->unk2A) == 0) {
        burst:
            if (o->unk2A.pad == 0) {
                goto move;
            }
            if (o->unk2A.pad == 2) {
                n = ((u32)o->unk34 >> 17) & 0x3FF;
                func_8008CD8C(0, (Sub8004DE88 *)&o->unk2A, 0x28, n, n << 2, n >> 4, n >> 2, -n >> 8, -n >> 3,
                              n >> 2, 0x41, NULL);
            }
            if (o->unk2A.pad == 1) {
                if (o->unkC8 == 0x22) {
                    t = *(ShotRec *)&o->pos;
                    t.unk2 >>= 3;
                    t.unk4 >>= 2;
                    func_8008D858(0, (void *)&o->unk2A, (s16 *)&t, 0xB, 1);
                } else {
                    func_8008C958(0, (void *)&o->unk2A, &o->unk34);
                }
            }
            o->h.pos = o->unk2A;
            o->h.area = func_80073A50(o->h.area, (Obj800895B0 *)o);
            func_8008D4B0(o->unk3C, (Sub8004DE88 *)&o->unk2A, o->unk38 & 0x3FF, ((u32)o->unk38 >> 10) & 0xFF,
                          ((u32)o->unk38 >> 18) & 0x1F, 1);
            func_80089554(o->h.unk8, o->unk3C, &o->pos.x, &o->vel.vx, (Sub8004DE88 *)&o->unk2A);
            goto move;
        }
    }
    g = func_80072768(o->h.unk8, (s32)o, (s32)&o->vel, (Sub8004DE88 *)&o->unk2A);
    if (g != 0) {
        func_8008D4B0(g, (Sub8004DE88 *)&o->unk2A, o->unk38 & 0x3FF, ((u32)o->unk38 >> 10) & 0xFF,
                      ((u32)o->unk38 >> 18) & 0x1F, 1);
        func_80089554(o->h.unk8, g, &o->pos.x, &o->vel.vx, (Sub8004DE88 *)&o->unk2A);
        goto burst;
    }
move:
    if (o->vel.pad-- < 0) {
        o->unkBC.vx += o->vel.vx;
        o->unkBC.vy += o->vel.vy;
        o->unkBC.vz += o->vel.vz;
    }
    o->h.pos.vx += o->vel.vx;
    o->h.pos.vy += o->vel.vy;
    o->h.pos.vz += o->vel.vz;
    o->h.area = func_80073A50(o->h.area, (Obj800895B0 *)o);
    if (o->unkC8 == 0x22) {
        func_8005C7E0(0, (void *)o, 0, 0x258, 0xFFFF, (u8 *)D_80093B38, 500);
    }
}

/* AC1 fdat202 func_8008840C: fires a projectile of kind `kind` (D_80093B48[], ticked by func_8008E8D0) from
   pos along dir (normalised, jittered by its kind's spread, times its speed >> 12) at the point at, with
   its kind's sound (func_800530D4). */
EObj8008ECD4 *func_8008EC18(s32 arg0, Sub8004DE88 *at, SVECTOR *dir, Vec3s *pos, s32 arg4, s32 kind) {
    EObj8008ECD4 *obj = (EObj8008ECD4 *)func_80090678(1);
    BoltKind *k;
    SVECTOR v;

    if (obj != (EObj8008ECD4 *)&D_80092C68) {
        func_8008B878(&obj->h, arg0, (s32)at, -1);
        obj->pos = *pos;
        k = &D_80093B48[kind];
        obj->unk34 = k->unk10;
        obj->unk38 = k->unk14;
        obj->h.tick = func_8008E8D0;
        obj->h.kind = 1;
        obj->unkBC = *(SVECTOR *)at;
        obj->col = k->col;
        obj->unkC8 = k->unk6;
        obj->unkCA = k->unk4;
        func_80028FD4(dir, &v);
        if (k->spread != 0) {
            v.vx += (func_8002C0F4() & k->spread) - (k->spread >> 1);
            v.vy += (func_8002C0F4() & k->spread) - (k->spread >> 1);
            v.vz += (func_8002C0F4() & k->spread) - (k->spread >> 1);
        }
        obj->vel.vx = (v.vx * k->speed) >> 12;
        obj->vel.vy = (v.vy * k->speed) >> 12;
        obj->vel.vz = (v.vz * k->speed) >> 12;
        obj->unk2A.pad = 0;
        obj->unk3C = func_8008BBE4(obj, &obj->vel, &v, k->unk8, arg4, &obj->unk2A);
        obj->vel.pad = 2;
        func_800530D4(k->snd, at, 0x7F, 0);
    }
    return obj;
}

/* AC1 fdat202 func_80088664 (MOA: a kind-10 shot that ends without a hit fires a kind-11 volley at three times
   its range) */
void func_8008EE64(EObj8008EF20 *o) {
    VolleyKind *k = &D_80093CA4[o->kind];
    SVECTOR d;
    s32 g;
    s32 n;

    if (o->h.life == 0) {
        if (o->unk34 == 0) {
            goto split;
        }
        d.vx = o->unk2E.x - o->h.pos.vx;
        d.vy = o->unk2E.y - o->h.pos.vy;
        d.vz = o->unk2E.z - o->h.pos.vz;
        if (func_80072768(o->h.unk8, (s32)o, (s32)&d, (Sub8004DE88 *)&o->unk2E) == 0) {
        burst:
            if (o->unk34 == 0) {
                goto split;
            }
            if (o->unk34 == 2) {
                n = ((u32)o->unk38 >> 17) & 0x3FF;
                func_8008CD8C(0, (Sub8004DE88 *)&o->unk2E, 0x28, n, n << 2, n >> 4, n >> 2, -n >> 8, -n >> 3,
                              n >> 2, 0x41, NULL);
            }
            if (o->unk34 == 1) {
                if (k->n == 1) {
                    func_8008C958(0, &o->unk2E, &o->unk38);
                } else {
                    func_8008CB04(0, (SVECTOR *)&o->unk2E, k->nspread, k->n, &o->unk38);
                }
            }
            o->h.pos = *(SVECTOR *)&o->unk2E;
            o->h.area = func_80073A50(o->h.area, (Obj800895B0 *)o);
            func_8008D4B0(o->unk40, (Sub8004DE88 *)&o->unk2E, o->unk3C & 0x3FF, ((u32)o->unk3C >> 10) & 0xFF,
                          ((u32)o->unk3C >> 18) & 0x1F, 1);
            func_80089554(o->h.unk8, o->unk40, &o->pos.x, &o->vel.vx, (Sub8004DE88 *)&o->unk2E);
            o->h.life = 0;
            goto move;
        split:
            if (o->kind == 10) {
                func_8008F20C(o->h.unk8, (Sub8004DE88 *)o, &o->vel, &o->pos, o->range * 3, 11);
            }
            goto move;
        }
    }
    g = func_80072768(o->h.unk8, (s32)o, (s32)&o->vel, (Sub8004DE88 *)&o->unk2E);
    if (g != 0) {
        func_8008D4B0(g, (Sub8004DE88 *)&o->unk2E, o->unk3C & 0x3FF, ((u32)o->unk3C >> 10) & 0xFF,
                      ((u32)o->unk3C >> 18) & 0x1F, 1);
        func_80089554(o->h.unk8, g, &o->pos.x, &o->vel.vx, (Sub8004DE88 *)&o->unk2E);
        goto burst;
    }
move:
    o->h.pos.vx += o->vel.vx;
    o->h.pos.vy += o->vel.vy;
    o->h.pos.vz += o->vel.vz;
    o->h.area = func_80073A50(o->h.area, (Obj800895B0 *)o);
    if (k->fx != 0) {
        ((EffHead8008B934 *)func_8008BA4C(0, (s32)o, D_80093F24[k->fxRow][0], D_80093F24[k->fxRow][1], 100,
                                          o->h.area, &k->col))->life = 0;
    }
    if (k->unk10 != 0) {
        if (o->unkBC == (s16)k->unk6 + k->unk10 - 1) {
            o->unkBC = k->unk6;
        } else {
            o->unkBC++;
        }
    }
    if (k->unk12 != 0) {
        o->unkBE += k->unk12;
    }
}

/* AC1 fdat202 func_800889B4 */
EObj8008EF20 *func_8008F20C(s32 arg0, Sub8004DE88 *arg1, SVECTOR *dir, Vec3s *pos, s32 range, s32 kind) {
    VolleyKind *k = &D_80093CA4[kind];
    EObj8008EF20 *obj;
    SVECTOR v;
    s32 i;

    for (i = 0; i < (s32)k->count; i++) {
        obj = (EObj8008EF20 *)func_80090678(1);
        if (obj == (EObj8008EF20 *)&D_80092C68) {
            return obj;
        }
        func_8008B878(&obj->h, arg0, (s32)arg1, -1);
        obj->kind = kind;
        obj->pos = *pos;
        obj->unk38 = k->unk20;
        obj->unk3C = k->unk24;
        obj->range = range;
        obj->vel.pad = range / k->speed;
        obj->h.tick = func_8008EE64;
        obj->h.kind = 2;
        obj->unkBC = k->unk6;
        obj->unkBE = k->unk4;
        obj->unkC0 = 100;
        func_80028FD4(dir, &v);
        if (k->spread > 0) {
            v.vx += (func_8002C0F4() & k->spread) - (k->spread >> 1);
            v.vy += (func_8002C0F4() & k->spread) - (k->spread >> 1);
            v.vz += (func_8002C0F4() & k->spread) - (k->spread >> 1);
        }
        obj->vel.vx = (v.vx * k->speed) >> 12;
        obj->vel.vy = (v.vy * k->speed) >> 12;
        obj->vel.vz = (v.vz * k->speed) >> 12;
        obj->unk34 = 0;
        obj->unk40 = func_8008BBE4(obj, &obj->vel, &v, k->unk8, range, (SVECTOR *)&obj->unk2E);
        if (k->fx != 0) {
            ((EffHead8008B934 *)func_8008BA4C(0, (s32)obj, D_80093F24[k->fxRow][0], D_80093F24[k->fxRow][1], 100,
                                              obj->h.area, &k->col))->life = 0;
        }
    }
    func_800530D4(k->snd, arg1, 100, 0);
}

void func_8008F4DC(u8 *arg0) {
    s32 v = *arg0 - 4;
    if (v < 0) {
        v = 0;
    }
    *arg0 = v;
}

/* AC1 fdat202 func_80088C80 (MOA: the coloured kinds 6, 7, 11 and 12 fade their colour by func_8008F4DC; a
   soft hit leaves the kind's blast unless it is 0xFF) */
void func_8008F4FC(EObj8008F5B8 *o) {
    s32 kind = o->kind;
    MissileKind *k = &D_80093F44[kind];
    SVECTOR d;
    CVECTOR c0;
    CVECTOR c1;
    ShotRec t;
    SVECTOR v;
    s32 g;
    s32 n;
    s32 i;
    s32 fx;

    if ((kind != 11 && kind != 12) && (kind != 6 && kind != 7)) {
        o->blink = o->blink == 0;
    }
    if ((kind == 6 || kind == 7) || kind == 11 || kind == 12) {
        func_8008F4DC(&o->col.r);
        func_8008F4DC(&o->col.g);
        func_8008F4DC(&o->col.b);
    }
    if (o->h.life == 0) {
        if (o->unk34 == 0) {
            goto move;
        }
        d.vx = o->unk2E.x - o->h.pos.vx;
        d.vy = o->unk2E.y - o->h.pos.vy;
        d.vz = o->unk2E.z - o->h.pos.vz;
        if (func_80072768(o->h.unk8, (s32)o, (s32)&d, (Sub8004DE88 *)&o->unk2E) == 0) {
        burst:
            if (o->unk34 == 0) {
                goto move;
            }
            if (o->unk34 == 2) {
                n = ((u32)o->unk38 >> 17) & 0x3FF;
                func_8008CD8C(0, (Sub8004DE88 *)&o->unk2E, 0x28, n, n << 2, n >> 4, n >> 2, -n >> 8, -n >> 3,
                              n >> 2, 0x41, NULL);
            }
            if (o->unk34 == 1) {
                if (k->blast != 0xFF) {
                    t = *(ShotRec *)&o->pos;
                    t.unk2 >>= 3;
                    t.unk4 >>= 2;
                    func_8008D858(0, &o->unk2E, (s16 *)&t, k->blast, 1);
                } else if (k->flash != 0) {
                    ((EffHead8008B934 *)func_8008B9AC(0, (s32)&o->unk2E, 0x23, k->flash << 6, 0, o->h.area))->life =
                        (((u32)o->unk38 >> 5) & 0x1F) - 2;
                }
                if (kind == 6) {
                    i = 15;
                    do {
                        v.vx = ((func_8002C0F4() << 6) >> 15) - 0x20;
                        v.vy = ((func_8002C0F4() * 40) >> 15) - 0x28;
                        v.vz = ((func_8002C0F4() << 6) >> 15) - 0x20;
                        func_8009059C((s32)&o->unk2E, &v);
                    } while (--i != -1);
                }
                func_8008CB04(0, (SVECTOR *)&o->unk2E, k->nspread, k->n, &o->unk38);
            }
            o->h.pos = *(SVECTOR *)&o->unk2E;
            o->h.area = func_80073A50(o->h.area, (Obj800895B0 *)o);
            func_8008D4B0(o->unk40, (Sub8004DE88 *)&o->unk2E, o->unk3C & 0x3FF, ((u32)o->unk3C >> 10) & 0xFF,
                          ((u32)o->unk3C >> 18) & 0x1F, 1);
            func_80089554(o->h.unk8, o->unk40, &o->pos.x, &o->vel.vx, (Sub8004DE88 *)&o->unk2E);
            o->h.life = 0;
            goto move;
        }
    }
    g = func_80072768(o->h.unk8, (s32)o, (s32)&o->vel, (Sub8004DE88 *)&o->unk2E);
    if (g != 0) {
        func_8008D4B0(g, (Sub8004DE88 *)&o->unk2E, o->unk3C & 0x3FF, ((u32)o->unk3C >> 10) & 0xFF,
                      ((u32)o->unk3C >> 18) & 0x1F, 1);
        func_80089554(o->h.unk8, g, &o->pos.x, &o->vel.vx, (Sub8004DE88 *)&o->unk2E);
        goto burst;
    }
move:
    o->h.pos.vx += o->vel.vx;
    o->h.pos.vy += o->vel.vy;
    o->h.pos.vz += o->vel.vz;
    o->h.area = func_80073A50(o->h.area, (Obj800895B0 *)o);
    if (k->light != 0) {
        func_8005C7E0(0, (Obj80085580 *)o, 0, o->h.area, 0xFFFF, k->lcol, k->light);
    }
    fx = kind == 6 ? 0x127 : 0x125;
    c0.r = c0.g = c0.b = 0x48;
    c1.r = c1.g = c1.b = 8;
    func_8008DB48((s32)o, fx, k->angle, k->rate, k->life, &c0, &c1, k->jitter);
}

INCLUDE_RODATA("asm/USA/fdat208/nonmatchings/fdat208", D_80051E80);

/* AC1 fdat202 func_8008915C (MOA: kinds 6, 7, 11 and 12 are the coloured ones, their colour picked by dir's
   pad; arg8 goes on to func_8008BBE4) */
EObj8008F5B8 *func_8008F9B0(s32 arg0, Sub8004DE88 *arg1, SVECTOR *dir, Vec3s *pos, s32 range, s32 kind,
                            s32 arg6, SVECTOR *arg7, s32 arg8) {
    MissileKind *k = &D_80093F44[kind];
    EObj8008F5B8 *obj = (EObj8008F5B8 *)func_80090678(1);
    SVECTOR v;
    SVECTOR size;

    if (obj == (EObj8008F5B8 *)&D_80092C68) {
        return obj;
    }
    func_8008B878(&obj->h, arg0, (s32)arg1, -1);
    if ((kind != 11 && kind != 12) && (kind != 6 && kind != 7)) {
        func_8008B8FC((EObj8008B9B8 *)obj, k->unk6, 0, arg7);
        obj->blink = func_8002C0F4() & 1;
    } else {
        CVECTOR col[6] = {
            {0x80, 0x40, 0x80, 0}, {0x40, 0x80, 0x40, 0}, {0x80, 0x80, 0x40, 0},
            {0x40, 0x40, 0x80, 0}, {0x80, 0x40, 0x40, 0}, {0x40, 0x40, 0x80, 0},
        };

        size.vx = size.vy = size.vz = k->size;
        func_8008B93C((EObj8008B9F8 *)obj, k->unk6, arg7, &size, &col[dir->pad]);
        obj->h.unk12 = 1;
    }
    obj->kind = kind;
    obj->pos = *pos;
    obj->vel.pad = range / k->speed;
    obj->h.tick = func_8008F4FC;
    obj->unk38 = k->unk1C;
    obj->unk3C = k->unk20;
    func_80028FD4(dir, &v);
    obj->vel.vx = (v.vx * k->speed) >> 12;
    obj->vel.vy = (v.vy * k->speed) >> 12;
    obj->vel.vz = (v.vz * k->speed) >> 12;
    obj->unk34 = 0;
    obj->unk40 = func_8008BBE4(obj, &obj->vel, &v, arg8, range, (SVECTOR *)&obj->unk2E);
    func_800530D4(k->snd, arg1, 100, 0);
}

/* The falling missile's tick (func_8008FFB4): it falls (vy gains 0x28), faces its way and steps
   (func_80089F44); a hit settles what it hit, sparks on a solid area polygon, then sounds and bursts and ends it;
   so does running out of life; otherwise it trails smoke. */
void func_8008FC48(EObj8008FD04 *o) {
    MissileKind *k = &D_80094184[o->kind];
    CVECTOR c0;
    CVECTOR c1;
    SVECTOR old;
    u8 unused[16]; /* retail keeps 16 bytes here it never touches */
    SVECTOR dir;
    Sub8004DE88 hit;
    s32 g;
    s32 n;

    o->vel.vy += 0x28;
    func_80014E9C(o->vel.vx, o->vel.vy, o->vel.vz, &o->rot);
    old = o->h.pos;
    g = func_80089F44(&o->h, 0, 0x7FFF, &o->vel, &dir, &hit);
    if (g != 0) {
        func_8008D4B0(g, &hit, k->unk20 & 0x3FF, ((u32)k->unk20 >> 10) & 0xFF, ((u32)k->unk20 >> 18) & 0x1F, 1);
        func_80089554(o->h.unk8, g, &o->pos.x, &o->vel.vx, &hit);
        if ((Target *)g >= D_801C8DC4 && (Target *)g <= &D_801C8DC4[0xFF] && (((Target *)g)->obj->flags & 1)) {
            n = ((u32)o->unk34 >> 17) & 0x3FF;
            func_8008CD8C(0, (Sub8004DE88 *)&o->unk2C, 0x28, n, n << 2, n >> 4, n >> 2, -n >> 8, -n >> 3, n >> 2,
                          0x41, NULL);
        }
        func_80052EE4(7, NULL, (Sub8004DE88 *)o, 0x7F, 0x2EE0, 0x36B0, 0);
        func_8008994C((EObj80089A08 *)o, &o->pos, 1, 1, 3, 0);
        o->h.life = 0;
        return;
    }
    if (o->h.life == 0) {
        func_80052EE4(7, NULL, (Sub8004DE88 *)o, 0x7F, 0x2EE0, 0x36B0, 0);
        func_8008994C((EObj80089A08 *)o, &o->pos, 1, 1, 3, 0);
        o->h.life = 0;
    }
    o->blink = 0;
    c0.r = c0.g = c0.b = 0x48;
    c1.r = c1.g = c1.b = 8;
    func_8008DB48((s32)o, 0x125, k->angle, k->rate, k->life, &c0, &c1, k->jitter);
}

/* The falling missile: func_8008FA6C's plain kinds (AC1 fdat202 func_8008915C) with a jittered direction and a
   fixed range of 0x7FFF, ticked by func_8008FC48. */
EObj8008FD04 *func_8008FEF8(s32 arg0, Sub8004DE88 *arg1, SVECTOR *dir, Vec3s *pos, s32 kind, s32 arg5,
                            SVECTOR *arg6) {
    MissileKind *k = &D_80094184[kind];
    EObj8008FD04 *obj = (EObj8008FD04 *)func_80090678(1);
    SVECTOR v;

    if (obj == (EObj8008FD04 *)&D_80092C68) {
        return obj;
    }
    func_8008B878(&obj->h, arg0, (s32)arg1, -1);
    func_8008B8FC((EObj8008B9B8 *)obj, k->unk6, 0, arg6);
    obj->blink = func_8002C0F4() & 1;
    obj->kind = kind;
    obj->pos = *pos;
    obj->vel.pad = 0x7FFF / k->speed;
    obj->h.tick = func_8008FC48;
    obj->unk34 = k->unk1C;
    obj->unk38 = k->unk20;
    func_80028FD4(dir, &v);
    v.vx += (func_8002C0F4() & 0x200) - 0x100;
    v.vy += (func_8002C0F4() & 0x80) - 0x40;
    v.vz += (func_8002C0F4() & 0x200) - 0x100;
    obj->vel.vx = (v.vx * k->speed) >> 12;
    obj->vel.vy = (v.vy * k->speed) >> 12;
    obj->vel.vz = (v.vz * k->speed) >> 12;
    obj->unk32 = 0;
    obj->unk3C = func_8008BBE4(obj, &((EObj8008F5B8 *)obj)->vel, &v, 0, 0x7FFF,
                               (SVECTOR *)&((EObj8008F5B8 *)obj)->unk2E);
    func_800530D4(k->snd, arg1, 100, 0);
}

/* func_80090294's effect tick: it ends when unk28.pad runs out, moves by unk28, grows by unk1E/unk20 and
   fades by unk22. */
void func_800900FC(EObj800901B8 *o) {
    if (--o->unk28.pad == 0) {
        o->h.life = 0;
    }
    o->h.pos.vx += o->unk28.vx;
    o->h.pos.vy += o->unk28.vy;
    o->h.pos.vz += o->unk28.vz;
    o->h.area = func_80073A50(o->h.area, (Obj800895B0 *)o);
    o->unkC0 += o->unk1E;
    o->unkC2 += o->unk20;
    if (o->unk22 != 0) {
        o->col.r -= o->unk22;
        o->col.g -= o->unk22;
        o->col.b -= o->unk22;
    }
}

/* Spawns func_800900FC's kind-6 effect at pos, moving by v for life ticks, grey (D_80051E80), sizes a5/a3
   growing by a2/a4 and fading by a6; D_80092C68 if the pool is full. */
EObj800901B8 *func_800901D8(s32 pos, SVECTOR *v, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 life) {
    CVECTOR col = D_80051E80;
    EObj800901B8 *obj = (EObj800901B8 *)func_80090678(0);

    if (obj == (EObj800901B8 *)&D_80092C68) {
        return obj;
    }
    func_8008B878(&obj->h, 0, pos, -1);
    obj->h.kind = 6;
    obj->unkC0 = a5;
    obj->unkC2 = a3;
    obj->unkC4 = 100;
    obj->col = col;
    obj->unk28 = *v;
    obj->unk28.pad = life;
    obj->unk1E = a2;
    obj->unk20 = a4;
    obj->unk22 = a6;
    obj->h.tick = func_800900FC;
    return obj;
}

/* An effect's tick: life ends when unk2E runs out; it follows its area and spawns (func_800901D8). */
void func_800902F8(EObj800903B4 *o) {
    if (--o->unk2E == 0) {
        o->h.life = 0;
    }
    o->h.area = func_80073A50(o->h.area, (Obj800895B0 *)o);
    func_800901D8(o, &o->unk28, o->unk1E, o->unk20 * 3, o->unk20, o->unk22, o->unk24, 0xC);
}

/* AC1 fdat202 func_80089628 (MOA adds kind 4, kind 1's sound and steps for 60 frames) */
EObj800903B4 *func_80090380(s32 pos, SVECTOR *v, s32 pad, s32 kind) {
    EObj800903B4 *obj = (EObj800903B4 *)func_80090678(0);

    if (obj != (EObj800903B4 *)&D_80092C68) {
        func_8008B878(&obj->h, 0, pos, -1);
        obj->h.pos.pad = 1;
        *(SVECTOR *)&obj->unk28 = *v;
        obj->h.tick = func_800902F8;
        obj->unk2E = pad;
        switch (kind) {
        case 1:
            obj->unk20 = 20;
            obj->unk1E = 1;
            obj->unk22 = 8;
            obj->unk24 = 0;
            func_800530D4(0x34, (void *)pos, 0x78, 0);
            break;
        case 3:
            obj->unk20 = 14;
            obj->unk22 = 0x126;
            obj->unk1E = 0;
            obj->unk24 = 10;
            func_800530D4(0x34, (void *)pos, 0x50, 0);
            break;
        case 4:
            obj->unk20 = 60;
            obj->unk1E = 1;
            obj->unk22 = 8;
            obj->unk24 = 0;
            func_800530D4(0x34, (void *)pos, 0x78, 0);
            break;
        }
    }
    return obj;
}

/* AC1 fdat202 func_80089D34 */
void func_800904F0(Obj800905AC *arg0) {
    arg0->unk0[0] += arg0->unk28[0];
    arg0->unk0[1] += arg0->unk28[1];
    arg0->unk0[2] += arg0->unk28[2];
    arg0->unkE = func_80073A50(arg0->unkE, (Obj800895B0 *)arg0);
    arg0->unkC2 += 2;
    arg0->unkBC[0] -= 2;
    arg0->unkBC[1] -= 4;
    arg0->unkBC[2] -= 4;
    if (--arg0->unk2E == 0) {
        arg0->unk16 = 0;
    }
}

/* AC1 fdat202 func_80089DE4: spawns func_800904F0's kind-6 effect at pos moving by v for 20 ticks;
   D_80092C68 if the pool is full. */
EObj800901B8 *func_8009059C(s32 pos, SVECTOR *v) {
    EObj800901B8 *obj = (EObj800901B8 *)func_80090678(0);

    if (obj == (EObj800901B8 *)&D_80092C68) {
        return obj;
    }
    func_8008B878(&obj->h, 0, pos, -1);
    obj->h.kind = 6;
    obj->unkC0 = 0x11A;
    obj->unkC2 = 0x50;
    obj->unkC4 = 100;
    obj->col.r = 0x30;
    obj->col.g = 0x80;
    obj->col.b = 0x80;
    obj->h.unk12 = 1;
    obj->h.tick = func_800904F0;
    obj->unk28 = *v;
    obj->unk28.pad = 20;
    return obj;
}

/* A free effect slot (pos.pad -1) of the 0x100; with arg0 == 1 and none free, one running a passing
   effect (func_8008B618, func_8008B55C, func_800900FC) is taken over. D_80092C68 (a dummy) when none. */
EObj8008BA68 *func_80090678(s32 arg0) {
    Elem801EAA64 *p;
    s32 i;

    p = D_801D1D2C;
    i = 0x100;
    do {
        if (p->unk6 == -1) {
            goto found;
        }
        i--;
        p++;
    } while (i != 0);
    if (arg0 == 1) {
        p = D_801D1D2C;
        i = 0x100;
        do {
            if (p->tick == func_8008B618 || p->tick == func_8008B55C || p->tick == func_800900FC) {
                goto found;
            }
            i--;
            p++;
        } while (i != 0);
    }
    return &D_80092C68;
found:
    p->unk11 = 0;
    p->unk15 = 0;
    return (EObj8008BA68 *)p;
}

/* AC1 fdat203 func_80088C28: an actor's unk5C handler (of this unit's two), given arg1 and the argument after it. */
void func_80090714(BActor *arg0, s32 arg1, ...) {
    if (arg0 >= D_801CF9A8 && arg0 <= &D_801CF9A8[1]) {
        if (arg0->unk5C != NULL) {
            arg0->unk5C(arg0, arg1, (&arg1)[1]);
        }
    }
}

/* AC1 fdat203 func_80088C28's second form (fdat209 func_8008F42C): the handler is given arg1 and the two
   words after it as one 8-byte value. */
void func_80090778(BActor *arg0, s32 arg1, ...) {
    if (arg0 >= D_801CF9A8 && arg0 <= &D_801CF9A8[1]) {
        if (arg0->unk5C != NULL) {
            ((void (*)(BActor *, s32, long long))arg0->unk5C)(arg0, arg1, *(long long *)(&arg1 + 1));
        }
    }
}

void func_800907E0(s32 arg0) {
}

/* AC1 fdat202 func_8008A080 */
void func_800907E8(s32 arg0) {
    if (arg0 != 0) {
        D_80036FEC[arg0]++;
    }
}

/* AC1 fdat202 func_8008A0B0 (cases 1, 7, 9 and 10 only): a mission event's command: hides or runs areas,
   the counters, the program's handler. Returns 1, or what the handler returns. */
s32 func_80090810(u8 cmd, u8 a, u16 b, u8 c, u8 d) {
    Elem800730DC *e;
    Sub80073104 *t;

    switch (cmd) {
    case 1:
        func_800907E0(c);
        while (a--) {
            ((u8 *)D_801B8DB8[b].unk38)[6] = 0;
            b++;
        }
        break;
    case 7:
        func_800907E0(a);
        func_800907E8(b);
        return 1;
    case 9:
        return ((s32 (**)())D_80098E24)[2](b);
    case 10:
        func_800907E0(c);
        while (a--) {
            e = &D_801B8DB8[b];
            t = e->unk2C;
            if (t != NULL && t->unk4 != NULL) {
                t->unk4(e, d + 0x8200, 0);
            }
            b++;
        }
        break;
    }
    return 1;
}

void func_800909AC(void) {
    s32 *p;

    D_801E0130.unk28 = 0;
    D_801E0130.unk24 = 0;
    p = D_801B8DB8_s.alloc;
    D_801E0130.unkC = 0xFF;
    D_801B8DB8_s.alloc = NULL;
    D_8003EC54 = 0;
    D_801E0130.unk14 = ((s32)p + 3) & ~3;
}

/* Sends a message to thing: an actor's unk5C handler, or an area's handler table entry 1. */
void func_800909F8(void *thing, s32 arg1) {
    if ((BActor *)thing >= D_801CF9A8 && (BActor *)thing <= &D_801CF9A8[1]) {
        BActor *a = thing;

        if (a->unk5C != NULL) {
            ((void (*)(BActor *, s32))a->unk5C)(a, arg1);
        }
    } else if ((Elem800730DC *)thing >= D_801B8DB8_s.area
               && (Elem800730DC *)thing <= &D_801B8DB8_s.area[D_801B8DB8_s.count - 1]) {
        Elem800730DC *e = thing;

        if (e->unk2C != NULL && e->unk2C->unk4 != NULL) {
            e->unk2C->unk4(thing, arg1, 0);
        }
    }
}

/* AC1 fdat202 func_8008A464 */
s32 func_80090AAC(s32 arg0, SVECTOR *dir) {
    s32 any = 0;
    Area *last = NULL;
    Target *t = D_801C8DC4;
    Area *a;
    TargetFace *o;
    SVECTOR v;
    s32 took;

    for (; t->obj != NULL; t++) {
        a = t->unk4;
        if (a != last) {
            took = 0;
        }
        if (took == 0) {
            o = (TargetFace *)t->obj;
            if ((o->kind & 7) == 2 || (o->kind & 7) == 3) {
                func_80013C18(dir, &v, -a->unk16 & 3);
                if (o->nx * v.vx + o->nz * v.vz <= 0xDDAFFF) {
                    continue;
                }
            }
            if (a->ops != NULL && ((AreaOps *)a->ops)->offer != NULL) {
                took = ((AreaOps *)a->ops)->offer(a, arg0, t);
            } else {
                took = 0;
            }
            any |= took;
            last = a;
        }
    }
    return any;
}

/* AC1 fdat203 func_8008920C: tests the way ahead of pos along rot's heading (a 0xC8 by 0x23F box query from
   125/2048 of the heading's vector on), then func_80090AAC with the heading. */
void func_80090C04(SVECTOR *pos, SVECTOR *rot) {
    SVECTOR p;
    SVECTOR v;
    SVECTOR hit;
    SVECTOR d;

    func_80014AE8(rot->vy, &v);
    p.vx = pos->vx + ((v.vx * 125) >> 11);
    p.vz = pos->vz + ((v.vz * 125) >> 11);
    p.vy = pos->vy;
    d = v;
    v.vx >>= 5;
    v.vz >>= 5;
    func_80076258(&p, 0xC8, 0x23F, &v, &hit, -1, 7);
    func_80090AAC(0x8100, &d);
}

void func_80090D04(s16 arg0, s16 arg1, u8 arg2) {
    D_80098E34 = arg0;
    D_801E0130.unk2 = arg1;
    D_801E0130.unk0 = arg2;
}

/* The fade-in colour (vtx[0x5E5].col) over the round's first 20 frames; at frame 20 it goes off. */
void func_80090D20(s32 t) {
    u8 c;

    if (t <= 0x14) {
        if (t == 0x14) {
            D_8019D4F0.vtx[0x5E5].col.cd = 0;
            return;
        }
        D_8019D4F0.vtx[0x5E5].col.cd = 2;
        c = (((0x14 - t) << 8) - 0xA) / 20;
        D_8019D4F0.vtx[0x5E5].col.b = c;
        D_8019D4F0.vtx[0x5E5].col.g = c;
        D_8019D4F0.vtx[0x5E5].col.r = c;
    }
}

/* The round's end at state 0x2C: clears bits 10 and 12 of the state flags and plays track D_8003EA29
   (0xFF: none); before it, keeps them set. */
void func_80090D88(void) {
    Sub800A0DB0 *s = &D_80098E20;

    if (s->unk12 == 0x2C) {
        s->unkC &= ~0x1400;
        if (D_8003EA29 != 0xFF) {
            func_80053E18(D_8003EA29);
        }
    } else {
        s->unkC |= 0x1400;
    }
}

/* The fade-out colour over the state countdown's last 22 frames (white for the last 3). */
void func_80090DFC(Sub800A0DB0 *s) {
    u8 c;

    if (D_80098E20.unk10 < 0x16) {
        D_8019D4F0.vtx[0x5E5].col.cd = 2;
        if (D_80098E20.unk10 < 3) {
            D_8019D4F0.vtx[0x5E5].col.b = 0xFF;
            D_8019D4F0.vtx[0x5E5].col.g = 0xFF;
            D_8019D4F0.vtx[0x5E5].col.r = 0xFF;
            return;
        }
        c = ((0x16 - D_80098E20.unk10) << 8) / 20;
        D_8019D4F0.vtx[0x5E5].col.b = c;
        D_8019D4F0.vtx[0x5E5].col.g = c;
        D_8019D4F0.vtx[0x5E5].col.r = c;
    }
}

/* fdat209's func_8008FB34 for player 1 (D_8003EAA4): clears the render global's unk6544, sets state flag
   bit 10, clears the player's flag bit 16 and turns unk218 an eighth of the way back to 0; then
   func_80090DFC (called with no argument). */
void func_80090E80(void) {
    s16 v;

    D_8019D4F0.unk6544 = 0;
    D_8003EAA4->unk250 &= ~0x10000;
    D_80098E20.unkC |= 0x400;
    v = func_800136E0(D_8003EAA4->unk218, 0, 8);
    D_8003EAA4->unk218 = v;
    if (v > 0x800) {
        D_8003EAA4->unk218 = v - 0x1000;
    }
    D_8003EAA4->unk21A = 0;
    ((void (*)(void))func_80090DFC)();
}

void func_80090F14(void) {
    if (D_80098E20.unk12 < 0x2D) {
        func_80090D88();
    }
    if (D_80098E20.unk10 != 0) {
        func_80090E80();
    }
}

void func_80090F6C(void) {
    s32 buf[8];

    func_80029554(buf);
}
