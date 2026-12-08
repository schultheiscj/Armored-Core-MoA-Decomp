/* main is compiled -G8 (build_ac's UNIT_CC1): cc1 then writes function text after file-scope asm, so each
 * INCLUDE_ASM sits in a function of its own whose code maspsx drops (include/include_asm.h). */
#define INCLUDE_ASM_IN_FUNC
#include "main.h"

/* gp-relative globals: tentative definitions, so cc1 emits .comm and maspsx (-G8, build_ac's UNIT_SDATA)
 * reaches them through $gp; the linker script places them at their retail addresses. */
Sub8003EAA0 *D_8003EAA0;
u8 D_8003EA2A;
u8 D_8003EA91;
u8 D_8003EA92;
u8 D_8003EA94;
u8 D_8003EA96;

void func_80011D7C(void) {
}

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80011D84);

/* main(): clears .bss up to the stack, sets the system up, runs the game */
void func_80011E40(void) {
    func_80011D7C();
    func_8001589C(D_8003EA90, 0, (s32 *)0x801FE000 - D_8003EA90);
    func_80017B04();
    func_80017784(0);
    func_800177F0();
    func_800176F4();
    func_800333B4();
    func_80017430();
    func_8002B544(0);
    func_8002B4C4();
    func_800124B0();
}

u8 *func_80011EC8(TimBlk *arg0) {
    s32 n = arg0->w * arg0->h;
    s32 size = n * 2;
    u8 *p = (u8 *)arg0 + 0xC;
    u8 *q;

    if (arg0->len != size + 0xC) {
        return NULL;
    }
    q = p;
    p += size;
    func_8002C75C((RECT *)&arg0->x, q, size, n);
    return p;
}

void func_80011F28(u32 *tim) {
    u32 *t;

    do {
        t = tim;
        if (*t != 0x10) {
            return;
        }
        tim += 2;
        if (t[1] & 8) {
            tim = (u32 *)func_80011EC8((TimBlk *)tim);
            if (tim == NULL) {
                return;
            }
        }
        tim = (u32 *)func_80011EC8((TimBlk *)tim);
    } while (tim != NULL);
}

void func_80011F94(DRAWENV *env, s32 x, s32 y, s32 w, s32 h) {
    env->clip.x = x;
    env->clip.y = y;
    env->clip.w = w;
    env->clip.h = h;
    env->ofs[0] = x;
    env->ofs[1] = y;
    env->tw.x = 0;
    env->tw.y = 0;
    env->tw.w = 0;
    env->tw.h = 0;
    env->tpage = 10;
    env->dtd = 1;
    env->dfe = y != 480;
    env->isbg = 0;
    env->r0 = 0;
    env->g0 = 0;
    env->b0 = 0;
}

void func_80011FF0(DISPENV *env, s16 x, s16 y, s16 w, s16 h) {
    env->disp.x = x;
    env->disp.y = y;
    env->disp.w = w;
    env->disp.h = h;
    env->screen.x = 0;
    env->screen.y = 0;
    env->screen.w = 256;
    env->screen.h = 240;
    env->isinter = 0;
    env->isrgb24 = 0;
    env->pad0 = 0;
    env->pad1 = 0;
}

void func_80012030(void) {
    POLY_FT4 *p;
    u8 c;

    if (!(D_80043C70.unk10 & 0xC0)) {
        func_8002C4B0(0);
        p = (POLY_FT4 *)&D_80043C70.unk14;
        c = func_80028B64(D_80043C70.unk10) / 96 + 100;
        p->tpage = 0;
        p->clut = 0xC00;
        p->x0 = 0x20;
        p->y0 = 0x60;
        p->x1 = 0x11F;
        p->y1 = 0x60;
        p->x2 = 0x20;
        p->y2 = 0x90;
        p->x3 = 0x11F;
        p->y3 = 0x90;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0xFF;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0x30;
        p->u3 = 0xFF;
        p->v3 = 0x30;
        ((u8 *)p)[3] = 9;
        p->code = 0x2C;
        p->r0 = c;
        p->g0 = c;
        p->b0 = c;
        func_8002CA48(p);
    }
    D_80043C70.unk10 += 0x40;
}

void func_80012134(void) {
    POLY_FT4 *p;
    s32 c;

    if (D_80043C70.unk10 <= 0xFFFF) {
        D_80043C70.unk10++;
    }
    p = (POLY_FT4 *)&D_80043C70.unk14;
    if (D_80043C70.unk10 < 0x20) {
        c = D_80043C70.unk10 * 8;
        if (c > 0xC0) {
            c = 0xC0;
        }
        p->clut = 0x3BC0;
        p->r0 = p->g0 = p->b0 = c;
        p->tpage = 0;
        p->x0 = 0x20;
        p->y0 = 0x46;
        p->x1 = 0x120;
        p->y1 = 0x46;
        p->x2 = 0x20;
        p->y2 = 0xAA;
        p->x3 = 0x120;
        p->y3 = 0xAA;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0xFF;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0x64;
        p->u3 = 0xFF;
        p->v3 = 0x64;
        ((u8 *)p)[3] = 9;
        p->code = 0x2C;
        func_8002CA48(p);
    } else if (D_80043C70.unk10 > 0x40) {
        c = abs(D_80043C70.unk10 % 128 - 0x40) * 4;
        if (c > 0xA0) {
            c = 0xA0;
        }
        if (c < 0x20) {
            c = 0x20;
        }
        p->clut = 0x3B80;
        p->r0 = p->g0 = p->b0 = c;
        p->tpage = 1;
        p->x0 = 0x28;
        p->y0 = 0x50;
        p->x1 = 0x118;
        p->y1 = 0x50;
        p->x2 = 0x28;
        p->y2 = 0x9E;
        p->x3 = 0x118;
        p->y3 = 0x9E;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0xF0;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = 0x4E;
        p->u3 = 0xF0;
        p->v3 = 0x4E;
        ((u8 *)p)[3] = 9;
        p->code = 0x2C;
        func_8002CA48(p);
    }
}

void func_800122F0(void) {
    if (D_80043C70.unk8 == func_80012134) {
        while (D_80043C70.unk10 < 0x140) {
        }
    }
    D_80043C70.unk8 = NULL;
}

void func_80012348(s32 arg0, s32 arg1) {
    DISPENV disp;
    DRAWENV draw;
    u32 *buf;
    u16 *t;
    s32 start;

    func_8002C418(0);
    func_8002C4B0(0);
    func_8002C634(D_8003EA2C, 0, 0, 0);
    if (arg1 != 0) {
        start = D_80044038[0][arg0];
        buf = func_800165F0((D_80044038[0][arg0 + 1] - start) << 11);
    } else {
        buf = D_800112F0;
    }
    func_80016A58(1, arg0, buf);
    func_8002C4B0(0);
    func_80011F28(buf);
    func_8002C4B0(0);
    if (arg1 != 0) {
        func_80016638((s32)buf);
    }
    func_80011FF0(&disp, 0, 0xF0, 0x140, 0xF0);
    func_80011F94(&draw, 0, 0xF0, 0x140, 0xF0);
    if (arg0 != 0x3E) {
        draw.isbg = 0;
    }
    func_8002CCE0(&disp);
    func_8002CB14(&draw);
    if (arg0 == 0x3E) {
        D_80043C70.unk8 = func_80012030;
    } else {
        D_80043C70.unk8 = func_80012134;
    }
    D_80043C70.unk10 = 0;
    func_8002C418(1);
}

/* The game loop: system start-up, the disc directories, then for ever: program 206 (the menus), the title
 * picture for the chosen stage, the battle program for the mode in D_8003EA2A, and its result. The record
 * pointer serves only the two stores before the loop: inside it loop.c hoists the address of D_80045198 itself,
 * which CSE then copies from `rec` (retail's `addu s0,v0,zero`). */
void func_800124B0(void) {
    u8 *rec;

    func_8002C134(0);
    func_8002C418(0);
    func_80028DEC();
    func_80016C10();
    func_80016DB8();
    func_8002C634(D_8003EA34, 0, 0, 0);
    func_80016AE8(1, "COM\\RTIM.T");
    func_80012348(0x3E, 0);
    func_80016AE8(2, "COM\\FDAT.T");
    func_80016AE8(4, "MS\\MENU_TIM.T");
    func_80016AE8(6, "MS\\MENU_VAB.T");
    func_80016AE8(5, "MS\\MENU_TMD.T");
    func_80016AE8(7, "MS\\CORE_T.T");
    func_80016AE8(8, "MS\\LEG_T.T");
    func_80016AE8(9, "MS\\ARMS_T.T");
    func_80016AE8(0xA, "MS\\HEAD_T.T");
    func_80016AE8(0xB, "MS\\BST_T.T");
    func_80016AE8(0xC, "MS\\BWL_T.T");
    func_80016AE8(0xD, "MS\\BWR_T.T");
    func_80016AE8(0xE, "MS\\WEL_T.T");
    func_80016AE8(0xF, "MS\\WER_T.T");
    func_80016AE8(0x10, "MS\\COMP_T.T");
    func_80016AE8(0x11, "MS\\SPEC_T.T");
    func_80016AE8(0x12, "MS\\GENE_T.T");
    func_80016AE8(0x13, "MS\\MIS.T");
    rec = D_80045198;
    *(u16 *)(rec + 0x5F0) = 0;
    *(u16 *)(rec + 0x250) = 0;
    for (;;) {
        func_8001589C((s32 *)D_800112F0, 0, (s32 *)D_800112F8 - (s32 *)D_800112F0);
        func_80016A58(2, 0xCE, D_800112F0);
        func_800A69C8();
        if (D_8003EA2A == 0 && D_80045198[0x255] != 0x28) {
            if (D_80045198[0x255] != 0x13) {
                func_80012348(D_80045198[0x255] + 0x29, 0);
            } else {
                func_80012348(0x3E, 0);
            }
        } else {
            func_80012348(0x3E, 0);
        }
        D_8003EA94 = 0;
        D_8003EA91 = 0;
        D_8003EA96 = 0;
        D_8003EA92 = 0;
        D_80045198[0x734] = 0;
        D_80045198[0x394] = 0;
    sw:
        switch (D_8003EA2A) {
        case 0:
            func_8001589C((s32 *)D_800112F0, 0, (s32 *)0x801FE000 - (s32 *)D_800112F0);
            func_80016A58(2, 0xCF, D_800112F0);
            break;
        case 1:
            if (D_8003EA92 == 0) {
                func_8001589C((s32 *)D_800112F0, 0, (s32 *)0x801FE000 - (s32 *)D_800112F0);
            } else {
                func_8001589C((s32 *)D_800112F0, 0, (s32 *)0x801F8000 - (s32 *)D_800112F0);
            }
            func_80016A58(2, 0xD0, D_800112F0);
            break;
        case 2:
            if (D_8003EA92 == 0) {
                func_8001589C((s32 *)D_800112F0, 0, (s32 *)0x801FE000 - (s32 *)D_800112F0);
                func_80016A58(2, 0xD1, D_800112F0);
            } else {
                func_8001589C((s32 *)D_800112F0, 0, (s32 *)0x801F8000 - (s32 *)D_800112F0);
                func_80016A58(2, 0xD3, D_800112F0);
            }
            break;
        case 3:
            func_8001589C((s32 *)D_800112F0, 0, (s32 *)D_800112F8 - (s32 *)D_800112F0);
            func_80016A58(2, 0xD2, D_800112F0);
            break;
        }
    run:
        switch (D_80050DDC()) {
        case 1:
            func_80012348(0x3E, 1);
            goto run;
        case 2:
            func_80012348(0x3E, 0);
            goto sw;
        }
        func_8002F7CC(2, 0, 0);
        if (D_800A0DB0[0] != 0x13 || D_8003EC50 != 0 || D_8003EAC9 != 0) {
            func_80012348(0x3E, 0);
        }
    }
}

/* Writes n in decimal (up to six digits, no leading zeros, a '-' first when negative) and a 0; returns the length */
s32 func_800128F4(char *buf, s32 n) {
    s32 div = 100000;
    s32 len = 0;
    s32 started = len;
    s32 i;
    s32 d;

    if (n < 0) {
        *buf++ = '-';
        len = 1;
        n = -n;
    }
    for (i = 0; i < 6; i++) {
        d = n / div;
        n = n % div;
        if (d != 0 || started || i == 5) {
            *buf++ = d + '0';
            len++;
            started = 1;
        }
        div /= 10;
    }
    *buf = 0;
    return len;
}

/* AC1 main func_80012670 */
void func_80012990(u8 *arg0, s32 arg1, s32 arg2) {
    arg0 += arg2;
    *arg0-- = 0;
    for (arg2--; arg2 != -1; arg2--) {
        *arg0-- = arg1 % 10 + '0';
        arg1 /= 10;
    }
}

/* AC1 main func_800126D8 */
s32 func_800129F8(SVECTOR *from, s32 range, s32 limit, SVECTOR *to) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 d;

    dx = to->vx - from->vx;
    if (dx >= -range && range >= dx) {
        dz = to->vz - from->vz;
        if (dz >= -range && range >= dz) {
            dy = to->vy - from->vy;
            if (dy >= -range && range >= dy) {
                dx >>= 1;
                dz >>= 1;
                dy >>= 1;
                d = dx * dx + dz * dz + dy * dy;
                if (limit >= d) {
                    return d;
                }
            }
        }
    }
    return -1;
}

/* The squared distance from p to the box (its nearest point), or -1 when it is more than maxsq */
s32 func_80012ABC(SVECTOR *p, s32 arg1, s32 maxsq, SVECTOR *box) {
    s32 x;
    s32 y;
    s32 z;
    s32 d;
    s32 ret;

    if (p->vx > box[1].vx) {
        x = box[1].vx;
    } else if (p->vx < box[0].vx) {
        x = box[0].vx;
    } else {
        x = p->vx;
    }
    if (p->vy > box[1].vy) {
        y = box[1].vy;
    } else if (p->vy < box[0].vy) {
        y = box[0].vy;
    } else {
        y = p->vy;
    }
    if (p->vz > box[1].vz) {
        z = box[1].vz;
    } else if (p->vz < box[0].vz) {
        z = box[0].vz;
    } else {
        z = p->vz;
    }
    d = (x - p->vx) * (x - p->vx) + (y - p->vy) * (y - p->vy) + (z - p->vz) * (z - p->vz);
    if (d > maxsq) {
        return -1;
    }
    return d;
}

/* Keeps the point p (moving by vel) out of the cylinder at c (radius r + pad, from c.y - below to c.y + above): when p
 * is inside, pushes it back out along its vertical motion if that clears it, else out sideways (a quarter beyond the
 * radius); returns 1 on contact. Retail's layout is the gotos': the downward case after the side push, one `return 1`
 * and one `return 0` at the end (the first test's branch keeps its own block), but a plain `return 0` for a zero
 * length (reorg inverts it around the jump). */
s32 func_80012BAC(SVECTOR *p, s32 r, s32 above, SVECTOR *vel, SVECTOR *c, s32 pad, s32 below) {
    s32 rr;
    s32 dx;
    s32 dz;
    s32 r2;
    s32 d2;
    s32 dy;
    s32 h;
    s32 vy;
    s32 ax;
    s32 az;
    s16 t;
    s32 len;

    rr = r + pad;
    dx = c->vx - p->vx;
    if (dx < -rr || rr < dx) {
        goto ret0;
    }
    dz = c->vz - p->vz;
    if (dz < -rr || rr < dz) {
        goto ret0;
    }
    if (c->vy > p->vy) {
        if (c->vy - below <= p->vy) {
            goto inside;
        }
        goto ret0;
    } else if (p->vy - above > c->vy) {
        goto ret0;
    }
inside:
    d2 = dx * dx + dz * dz;
    r2 = rr * rr;
    if (r2 < d2) {
        goto ret0;
    }
    if (vel == NULL) {
        goto ret1;
    }
    if (vel->vy <= 0) {
        goto down;
    }
    dy = p->vy - (c->vy - below) + 1;
check:
    h = abs(dy);
    vy = abs(vel->vy);
    ax = (abs(vel->vx) * h / vy + abs(dx)) >> 2;
    az = (abs(vel->vz) * h / vy + abs(dz)) >> 2;
    if (ax * ax + az * az <= r2 >> 4) {
        p->vy -= dy;
        vel->vy -= dy;
        goto ret1;
    }
side:
    len = func_80028E74(d2);
    if (len == 0) {
        return 0;
    }
    rr += rr >> 2;
    dx = dx * rr / len;
    dz = dz * rr / len;
    t = p->vx - vel->vx;
    p->vx = c->vx - dx;
    vel->vx = p->vx - t;
    t = p->vz - vel->vz;
    p->vz = c->vz - dz;
    vel->vz = p->vz - t;
    goto ret1;
down:
    if (vel->vy >= 0) {
        goto side;
    }
    dy = p->vy - above - c->vy - 1;
    goto check;
ret1:
    return 1;
ret0:
    return 0;
}

/* AC1 main func_80012A78 */
/* Where a segment from (x, z) along (dx, dz) meets the circle of squared radius r2 about the origin, solved along
 * the major axis. `sq` lives at function scope (two blocks, so global-alloc's), which keeps it out of the square
 * root's v0 as in retail; AC1's dead `oz` test is not needed with 2.8.1. */
s32 func_80012E90(s32 x, s32 z, s32 dx, s32 dz, s32 r2, s32 *ox, s32 *oz) {
    s32 m;
    s32 c;
    s32 flags;
    s32 b;
    s32 mb2;
    s32 a;
    s32 disc;
    s32 sq;

    if (abs(dx) > abs(dz)) {
        s32 ta;
        s32 tb;
        s32 ea;
        s32 eb;

    xmajor:
        m = (dz << 6) / dx;
        b = ((-m * x) >> 6) + z;
        a = m * m + 0x1000;
        mb2 = (m * b) << 1;
        c = b * b - r2;
        disc = (mb2 >> 6) * (mb2 >> 6) - (a >> 4) * (c >> 6);
        if (disc < 0) {
            return 0;
        }
        sq = func_80028E74(disc);
        sq <<= 6;
        ta = ((-mb2 + sq) << 5) / a;
        flags = 0;
        tb = ((-mb2 - sq) << 5) / a;
        ea = ta - x;
        if (dx >= 0) {
            if (ea < 0 || dx < ea) {
                flags = 1;
            }
        } else {
            if (ea > 0 || ea < dx) {
                flags = 1;
            } else {
                ea = -ea;
            }
        }
        eb = tb - x;
        if (dx > 0) {
            if (eb < 0 || dx < eb) {
                flags |= 2;
            }
        } else {
            if (eb > 0 || eb < dx) {
                flags |= 2;
            } else {
                eb = -eb;
            }
        }
        switch (flags) {
        case 0:
            if (eb >= ea) {
                break;
            }
        case 1:
            ta = tb;
            break;
        case 2:
            break;
        case 3:
            return 0;
        }
        *ox = ta;
        *oz = ((m * ta) >> 6) + b;
        return 1;
    }
    if (abs(dx) < abs(dz)) {
        s32 ta;
        s32 tb;
        s32 ea;
        s32 eb;

        m = (dx << 6) / dz;
        b = ((-m * z) >> 6) + x;
        a = m * m + 0x1000;
        mb2 = (m * b) << 1;
        c = b * b - r2;
        disc = (mb2 >> 6) * (mb2 >> 6) - (a >> 4) * (c >> 6);
        if (disc < 0) {
            return 0;
        }
        sq = func_80028E74(disc);
        sq <<= 6;
        ta = ((-mb2 + sq) << 5) / a;
        flags = 0;
        tb = ((-mb2 - sq) << 5) / a;
        ea = ta - z;
        if (dz >= 0) {
            if (ea < 0 || dz < ea) {
                flags = 1;
            }
        } else {
            if (ea > 0 || ea < dz) {
                flags = 1;
            } else {
                ea = -ea;
            }
        }
        eb = tb - z;
        if (dz > 0) {
            if (eb < 0 || dz < eb) {
                flags |= 2;
            }
        } else {
            if (eb > 0 || eb < dz) {
                flags |= 2;
            } else {
                eb = -eb;
            }
        }
        switch (flags) {
        case 0:
            if (eb >= ea) {
                break;
            }
        case 1:
            ta = tb;
            break;
        case 2:
            break;
        case 3:
            return 0;
        }
        *oz = ta;
        *ox = ((m * ta) >> 6) + b;
        return 2;
    }
    if (dx != 0) {
        goto xmajor;
    }
    return 0;
}

/* AC1 main func_80012E5C */
s32 func_80013270(SVECTOR *p, SVECTOR *d, SVECTOR *out, SVECTOR *c, s32 r, s32 h) {
    s32 lo;
    s32 hi;
    s32 cl;
    s32 ch;
    s32 r2;
    s32 dx;
    s32 dz;
    s32 dy;
    s32 ax;
    s32 az;
    s32 hx;
    s32 hz;

    if (d->vx >= 0) {
        lo = p->vx;
        hi = lo + d->vx;
    } else {
        hi = p->vx;
        lo = hi + d->vx;
    }
    cl = c->vx - r;
    ch = c->vx + r;
    if (lo < cl ? hi < cl : ch < lo) {
        return 0;
    }
    if (d->vz >= 0) {
        lo = p->vz;
        hi = lo + d->vz;
    } else {
        hi = p->vz;
        lo = hi + d->vz;
    }
    cl = c->vz - r;
    ch = c->vz + r;
    if (lo < cl ? hi < cl : ch < lo) {
        return 0;
    }
    if (d->vy >= 0) {
        lo = p->vy;
        hi = lo + d->vy;
    } else {
        hi = p->vy;
        lo = hi + d->vy;
    }
    cl = c->vy - h;
    ch = c->vy;
    if (lo < cl ? hi < cl : ch < lo) {
        return 0;
    }
    r2 = r * r;
    dx = c->vx - p->vx;
    dz = c->vz - p->vz;
    if (d->vy <= 0) {
        goto notup;
    }
    dy = c->vy - p->vy;
calc:
    ax = (d->vx * dy / d->vy + dx) >> 2;
    az = (d->vz * dy / d->vy + dz) >> 2;
    if (ax * ax + az * az <= r2 >> 4) {
        out->vx = p->vx + ax;
        out->vy = p->vy + dy;
        out->vz = p->vz + az;
        return 1;
    }
    if (func_80012E90(-dx, -dz, d->vx, d->vz, r2, &hx, &hz) == 0) {
        return 0;
    }
    out->vx = c->vx + hx;
    out->vz = c->vz + hz;
    dx = out->vx - p->vx;
    dz = out->vz - p->vz;
    if (abs(dx) >= abs(dz)) {
        out->vy = p->vy + d->vy * dx / d->vx;
    } else {
        out->vy = p->vy + d->vy * dz / d->vz;
    }
    return 1;
notup:
    if (d->vy < 0) {
        dy = c->vy - h - p->vy;
        goto calc;
    }
    if (func_80012E90(-dx, -dz, d->vx, d->vz, r2, &hx, &hz) != 0) {
        out->vy = p->vy;
        out->vx = c->vx + hx;
        out->vz = c->vz + hz;
        return 1;
    }
    return 0;
}

void func_800135DC(Sub800135DC *arg0, s32 arg1, s32 arg2) {
    s32 r = arg2 % arg1;

    arg0->unk4 = (arg1 + 1) >> 1;
    arg0->unk0 = arg2 / arg1;
    arg0->unk6 = abs(r);
    arg0->unk2 = arg0->unk0 + (arg2 >= 0 ? 1 : -1);
}

/* AC1 main func_8001321C */
void func_8001362C(s32 arg0, s32 *arg1, s32 *arg2) {
    if (arg0 < *arg1) {
        *arg1 = arg0;
    } else if (*arg2 < arg0) {
        *arg2 = arg0;
    }
}

/* AC1 main func_80013258 */
void func_80013668(s32 arg0, s32 *arg1, s32 arg2, s32 *arg3) {
    if (*arg1 < arg0) {
        *arg1 = arg0;
        *arg3 = arg2;
    }
}

/* AC1 main func_8001327C */
void func_8001368C(s32 arg0, s32 *arg1, s32 arg2, s32 *arg3) {
    if (arg0 < *arg1) {
        *arg1 = arg0;
        *arg3 = arg2;
    }
}

/* AC1 main func_800132A0 */
s32 func_800136B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0 < arg2) {
        return arg1 >= arg2;
    }
    if (arg2 < arg0) {
        return arg3 >= arg0;
    }
    return 1;
}

/* AC1 main func_800132CC */
s16 func_800136E0(s16 a, s16 b, s32 step) {
    a &= 0xFFF;
    b &= 0xFFF;
    if (b == a) {
        return b;
    }
    if (a < b) {
        if (b - a < 0x801) {
            a += step;
            if (b < a) {
                return b;
            }
        } else {
            a = (a - step) & 0xFFF;
            if (a >= 0x800 && b >= a) {
                return b;
            }
        }
    } else {
        if (a - b < 0x801) {
            a -= step;
            if (a < b) {
                return b;
            }
        } else {
            a = (a + step) & 0xFFF;
            if (a < 0x801 && a >= b) {
                return b;
            }
        }
    }
    return a;
}

/* AC1 main func_80013390 */
s32 func_800137A8(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 > 0) {
        if (arg0 < arg1) {
            arg0 += arg2;
            if (arg1 < arg0) {
                arg0 = arg1;
            }
        } else if (arg1 < arg0) {
            arg0 -= arg2;
            if (arg0 < arg1) {
                arg0 = arg1;
            }
        }
    } else {
        if (arg1 < arg0) {
            arg0 += arg2;
            if (arg0 < arg1) {
                arg0 = arg1;
            }
        } else if (arg0 < arg1) {
            arg0 -= arg2;
            if (arg1 < arg0) {
                arg0 = arg1;
            }
        }
    }
    return arg0;
}

/* AC1 main func_800133F8 */
s32 func_80013810(s32 arg0, s32 arg1) {
    if (arg0 > 0) {
        arg0 += arg1;
        if (arg0 < 0) {
            arg0 = 0;
        }
    } else {
        arg0 += arg1;
        if (arg0 > 0) {
            arg0 = 0;
        }
    }
    return arg0;
}

/* AC1 main func_80013430 */
s32 func_80013848(Obj80013430 *arg0, Obj80013430 *arg1, s32 arg2, Obj800138F0 *arg3) {
    s32 x;
    s32 y;
    s32 z;
    s32 len;

    x = arg1->unk0 - arg0->unk0;
    y = arg1->unk4 - arg0->unk4;
    z = arg1->unk8 - arg0->unk8;
    len = func_80014D40(x, y, z);
    arg3->unk0 = x * arg2 / len;
    arg3->unk2 = y * arg2 / len;
    arg3->unk4 = z * arg2 / len;
    return len;
}

/* AC1 main func_80013510 */
s32 func_80013924(s32 a, s32 b, s32 v, s32 acc, s32 dec) {
    if (func_80014C98((s16)a, (s16)b, (s16)(acc >> 1)) && v <= acc && v >= -acc) {
        return a - b;
    }
    if (b != a) {
        if (func_80014CD4((s16)b, (s16)a)) {
            v -= acc;
        } else {
            v += acc;
        }
    }
    if (v > 0) {
        v -= dec;
    } else if (v < 0) {
        v += dec;
    }
    return v;
}

/* AC1 main func_800135E8 */
void func_800139F8(MATRIX *src, MATRIX *dst, s32 rot) {
    switch (rot) {
    case 0:
        dst->m[0][0] = src->m[0][0];
        dst->m[0][1] = src->m[0][1];
        dst->m[0][2] = src->m[0][2];
        dst->m[1][0] = src->m[1][0];
        dst->m[1][1] = src->m[1][1];
        dst->m[1][2] = src->m[1][2];
        dst->m[2][0] = src->m[2][0];
        dst->m[2][1] = src->m[2][1];
        dst->m[2][2] = src->m[2][2];
        break;
    case 1:
        dst->m[0][0] = -src->m[0][2];
        dst->m[0][1] = src->m[0][1];
        dst->m[0][2] = src->m[0][0];
        dst->m[1][0] = -src->m[1][2];
        dst->m[1][1] = src->m[1][1];
        dst->m[1][2] = src->m[1][0];
        dst->m[2][0] = -src->m[2][2];
        dst->m[2][1] = src->m[2][1];
        dst->m[2][2] = src->m[2][0];
        break;
    case 2:
        dst->m[0][0] = -src->m[0][0];
        dst->m[0][1] = src->m[0][1];
        dst->m[0][2] = -src->m[0][2];
        dst->m[1][0] = -src->m[1][0];
        dst->m[1][1] = src->m[1][1];
        dst->m[1][2] = -src->m[1][2];
        dst->m[2][0] = -src->m[2][0];
        dst->m[2][1] = src->m[2][1];
        dst->m[2][2] = -src->m[2][2];
        break;
    case 3:
        dst->m[0][0] = src->m[0][2];
        dst->m[0][1] = src->m[0][1];
        dst->m[0][2] = -src->m[0][0];
        dst->m[1][0] = src->m[1][2];
        dst->m[1][1] = src->m[1][1];
        dst->m[1][2] = -src->m[1][0];
        dst->m[2][0] = src->m[2][2];
        dst->m[2][1] = src->m[2][1];
        dst->m[2][2] = -src->m[2][0];
        break;
    }
}

/* AC1 main func_8001380C */
void func_80013C18(SVECTOR *src, SVECTOR *dst, s32 rot, s32 arg3) {
    switch (rot) {
    case 0:
        dst->vx = src->vx;
        dst->vy = src->vy;
        dst->vz = src->vz;
        break;
    case 1:
        dst->vx = -src->vz;
        dst->vy = src->vy;
        dst->vz = src->vx;
        break;
    case 2:
        dst->vx = -src->vx;
        dst->vy = src->vy;
        dst->vz = -src->vz;
        break;
    case 3:
        dst->vx = src->vz;
        dst->vy = src->vy;
        dst->vz = -src->vx;
        break;
    }
}

/* AC1 main func_800138F0 */
void func_80013CF8(Obj800138F0 *arg0, Obj800138F0 *arg1, s32 arg2) {
    s32 s;
    s32 c;

    s = func_80028B64(arg2);
    c = func_80028C34(arg2);
    arg1->unk0 = (arg0->unk0 * c - arg0->unk4 * s) >> 12;
    arg1->unk4 = (arg0->unk0 * s + arg0->unk4 * c) >> 12;
    arg1->unk2 = arg0->unk2;
}

/* AC1 main func_800139A4 */
void func_80013DA8(VECTOR *src, VECTOR *dst, s32 rot, s32 arg3) {
    switch (rot) {
    case 0:
        dst->vx = src->vx;
        dst->vy = src->vy;
        dst->vz = src->vz;
        break;
    case 1:
        dst->vx = -src->vz;
        dst->vy = src->vy;
        dst->vz = src->vx;
        break;
    case 2:
        dst->vx = -src->vx;
        dst->vy = src->vy;
        dst->vz = -src->vz;
        break;
    case 3:
        dst->vx = src->vz;
        dst->vy = src->vy;
        dst->vz = -src->vx;
        break;
    }
}

/* AC1 main func_80013A88 */
void func_80013E88(s16 arg0, Obj80013A88 *arg1) {
    s16 s;
    s16 c;

    s = func_80028B64(arg0);
    c = func_80028C34(arg0);
    arg1->unk0 = 0x1000;
    arg1->unk2 = 0;
    arg1->unk4 = 0;
    arg1->unk6 = 0;
    arg1->unk8 = c;
    arg1->unkA = -s;
    arg1->unkC = 0;
    arg1->unkE = s;
    arg1->unk10 = c;
}

/* AC1 main func_80013AFC */
void func_80013EF8(s16 arg0, Obj80013A88 *arg1) {
    s16 s;
    s16 c;

    s = func_80028B64(arg0);
    c = func_80028C34(arg0);
    arg1->unk4 = s;
    arg1->unk0 = c;
    arg1->unk2 = 0;
    arg1->unk6 = 0;
    arg1->unk8 = 0x1000;
    arg1->unkA = 0;
    arg1->unkC = -s;
    arg1->unkE = 0;
    arg1->unk10 = c;
}

/* AC1 main func_80013B74 */
void func_80013F68(s16 arg0, Obj80013A88 *arg1) {
    s16 s;
    s16 c;

    s = func_80028B64(arg0);
    c = func_80028C34(arg0);
    arg1->unk0 = c;
    arg1->unk2 = -s;
    arg1->unk8 = c;
    arg1->unk4 = 0;
    arg1->unk6 = s;
    arg1->unkA = 0;
    arg1->unkC = 0;
    arg1->unkE = 0;
    arg1->unk10 = 0x1000;
}

void func_80013FD8(Obj800138F0 *arg0, Obj80013A88 *arg1) {
    Obj80013A88 m;

    func_80013EF8(arg0->unk2, &m);
    func_80013E88(arg0->unk0, arg1);
    func_80029444(arg1, &m, arg1);
    func_80013F68(arg0->unk4, &m);
    func_80029444(&m, arg1, arg1);
}

void func_80014048(Obj800138F0 *arg0, Obj80013A88 *arg1) {
    Obj80013A88 m;

    func_80013EF8(arg0->unk2, &m);
    func_80013F68(arg0->unk4, arg1);
    func_80029444(arg1, &m, arg1);
    func_80013E88(arg0->unk0, &m);
    func_80029444(&m, arg1, arg1);
}

/* The rotation for direction v: m = Rx (pitch) times Rz (heading), as AC1's func_80013CC0, through MulMatrix0 */
void func_800140B8(Obj800138F0 *v, Obj80013A88 *m) {
    s32 x;
    s32 y;
    s32 z;
    s32 xy;
    s32 h;
    s32 d;
    s32 s;
    s32 c;
    s32 sz;
    s32 cz;
    Obj80013A88 t;

    x = v->unk0;
    y = v->unk2;
    z = v->unk4;
    xy = x * x + y * y;
    h = func_80028E74(xy);
    if (h == 0) {
        return;
    }
    d = func_80028E74(xy + z * z);
    if (d == 0) {
        return;
    }
    s = (z << 12) / d;
    c = (h << 12) / d;
    cz = (y << 12) / h;
    sz = (x << 12) / h;
    m->unk0 = 0x1000;
    m->unk2 = 0;
    m->unk4 = 0;
    m->unk6 = 0;
    m->unkC = 0;
    m->unk8 = c;
    m->unkA = -s;
    m->unkE = s;
    m->unk10 = c;
    t.unk0 = cz;
    t.unk2 = sz;
    t.unk4 = 0;
    t.unk6 = -sz;
    t.unk8 = cz;
    t.unkA = 0;
    t.unkC = 0;
    t.unkE = 0;
    t.unk10 = 0x1000;
    func_80029444(m, &t, m);
}

/* The rotation that looks from a toward b: m = Rx (pitch) times Ry (heading), as AC1's func_80013E04 */
void func_800141F4(Obj800138F0 *a, Obj800138F0 *b, Obj80013A88 *m) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 xz;
    s32 h;
    s32 d;
    s32 s;
    s32 c;
    s32 sy;
    s32 cy;
    Obj80013A88 t;

    dx = b->unk0 - a->unk0;
    dz = b->unk4 - a->unk4;
    xz = dx * dx + dz * dz;
    dy = b->unk2 - a->unk2;
    h = func_80028E74(xz);
    if (h == 0) {
        return;
    }
    d = func_80028E74(xz + dy * dy);
    if (d == 0) {
        return;
    }
    s = (dy << 12) / d;
    c = (h << 12) / d;
    cy = (dz << 12) / h;
    sy = (dx << 12) / h;
    m->unk0 = 0x1000;
    m->unk2 = 0;
    m->unk4 = 0;
    m->unk6 = 0;
    m->unkC = 0;
    m->unkA = -s;
    m->unk8 = c;
    m->unkE = s;
    m->unk10 = c;
    t.unk0 = cy;
    t.unk2 = 0;
    t.unk4 = -sy;
    t.unk6 = 0;
    t.unk8 = 0x1000;
    t.unkA = 0;
    t.unkC = sy;
    t.unkE = 0;
    t.unk10 = cy;
    func_80029444(m, &t, m);
}

/* func_800141F4 into a caller's work matrix, the product to out (AC1's func_80013F5C) */
void func_80014344(Obj800138F0 *a, Obj800138F0 *b, Obj80013A88 *m, Obj80013A88 *work, Obj80013A88 *out) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 xz;
    s32 h;
    s32 d;
    s32 s;
    s32 c;
    s32 sy;
    s32 cy;

    dx = b->unk0 - a->unk0;
    dz = b->unk4 - a->unk4;
    xz = dx * dx + dz * dz;
    dy = b->unk2 - a->unk2;
    h = func_80028E74(xz);
    if (h == 0) {
        return;
    }
    d = func_80028E74(xz + dy * dy);
    if (d == 0) {
        return;
    }
    s = (dy << 12) / d;
    c = (h << 12) / d;
    cy = (dz << 12) / h;
    sy = (dx << 12) / h;
    m->unk0 = 0x1000;
    m->unk2 = 0;
    m->unk4 = 0;
    m->unk6 = 0;
    m->unkC = 0;
    m->unkA = -s;
    m->unk8 = c;
    m->unkE = s;
    m->unk10 = c;
    work->unk0 = cy;
    work->unk2 = 0;
    work->unk4 = -sy;
    work->unk6 = 0;
    work->unk8 = 0x1000;
    work->unkA = 0;
    work->unkC = sy;
    work->unkE = 0;
    work->unk10 = cy;
    func_80029444(m, work, out);
}

/* AC1 main func_800140C4 */
void func_800144A4(Obj80013A88 *arg0, Obj80013A88 *arg1) {
    arg1->unk0 = (arg0->unk8 * arg0->unk10 - arg0->unkA * arg0->unkE) >> 12;
    arg1->unk6 = (arg0->unkA * arg0->unkC - arg0->unk6 * arg0->unk10) >> 12;
    arg1->unkC = (arg0->unk6 * arg0->unkE - arg0->unk8 * arg0->unkC) >> 12;
    arg1->unk2 = (arg0->unk4 * arg0->unkE - arg0->unk2 * arg0->unk10) >> 12;
    arg1->unk8 = (arg0->unk0 * arg0->unk10 - arg0->unk4 * arg0->unkC) >> 12;
    arg1->unkE = (arg0->unk2 * arg0->unkC - arg0->unk0 * arg0->unkE) >> 12;
    arg1->unk4 = (arg0->unk2 * arg0->unkA - arg0->unk4 * arg0->unk8) >> 12;
    arg1->unkA = (arg0->unk4 * arg0->unk6 - arg0->unk0 * arg0->unkA) >> 12;
    arg1->unk10 = (arg0->unk0 * arg0->unk8 - arg0->unk2 * arg0->unk6) >> 12;
}

/* AC1 main func_8001429C */
void func_8001467C(Obj80013A88 *m) {
    Obj800138F0 v;

    v.unk0 = m->unk0;
    v.unk2 = m->unk2;
    v.unk4 = m->unk4;
    func_80028FD4((Obj80013430 *)&v, (Obj800138F0 *)&m->unk0);
    v.unk0 = m->unk6;
    v.unk2 = m->unk8;
    v.unk4 = m->unkA;
    func_80028FD4((Obj80013430 *)&v, (Obj800138F0 *)&m->unk6);
    v.unk0 = m->unkC;
    v.unk2 = m->unkE;
    v.unk4 = m->unk10;
    func_80028FD4((Obj80013430 *)&v, (Obj800138F0 *)&m->unkC);
}

/* AC1 main func_80014338 */
void func_80014714(Obj80013430 *arg0, s32 arg1, Obj800138F0 *arg2) {
    func_80028FD4(arg0, arg2);
    arg2->unk0 = arg2->unk0 * arg1 >> 12;
    arg2->unk2 = arg2->unk2 * arg1 >> 12;
    arg2->unk4 = arg2->unk4 * arg1 >> 12;
}

/* AC1 main func_800143B8 */
s32 func_80014790(Obj800138F0 *arg0, s32 arg1, s32 arg2, Obj800138F0 *arg3) {
    s32 len;
    s32 div;

    len = func_80028E74(arg0->unk0 * arg0->unk0 + arg0->unk4 * arg0->unk4);
    div = len;
    if (arg2 < len) {
        arg3->unk0 = arg0->unk0 * arg2 / len;
        arg3->unk4 = arg0->unk4 * arg2 / len;
        len = arg2;
        div = len;
    }
    len -= arg1;
    if (len <= 0) {
        len = 0;
        arg3->unk4 = 0;
        arg3->unk0 = 0;
    } else {
        arg3->unk0 = arg0->unk0 * len / div;
        arg3->unk4 = arg0->unk4 * len / div;
    }
    return len;
}

/* AC1 main func_800144FC */
void func_800148D0(MATRIX *m, SVECTOR *ang) {
    s16 s;
    s32 c;
    s32 x;
    s32 y;

    s = m->m[0][2];
    c = func_80028E74(0x1000000 - s * s);
    ang->vy = func_8002A4B4(s, c);
    if (c == 0) {
        c = 1;
    }
    y = (m->m[2][2] << 12) / c;
    x = (-m->m[1][2] << 12) / c;
    ang->vx = func_8002A4B4(x, y);
    y = (m->m[0][0] << 12) / c;
    x = (-m->m[0][1] << 12) / c;
    ang->vz = func_8002A4B4(x, y);
}

/* AC1 main func_800145E4 */
void func_800149B4(SVECTOR *v, s32 scale) {
    gte_lddp(scale);
    gte_ldsv(v);
    gte_gpf12();
    gte_stsv(v);
}

void func_800149FC(s32 arg0, SVECTOR *arg1) {
    VECTOR v;

    v.vx = arg1->vx;
    v.vy = arg1->vy;
    v.vz = arg1->vz;
    func_800299E4(arg0, &v);
}

/* AC1 main func_8001467C */
void func_80014A3C(Obj800138F0 *arg0, Obj800138F0 *arg1, Obj800138F0 *arg2, Obj800138F0 *arg3) {
    s32 ax;
    s32 ay;
    s32 az;
    s32 bx;
    s32 by;
    s32 bz;

    ay = arg1->unk2 - arg0->unk2;
    az = arg1->unk4 - arg0->unk4;
    by = arg2->unk2 - arg0->unk2;
    bx = arg2->unk0 - arg0->unk0;
    bz = arg2->unk4 - arg0->unk4;
    ax = arg1->unk0 - arg0->unk0;
    arg3->unk0 = (ay * bz - az * by) >> 6;
    arg3->unk2 = (az * bx - ax * bz) >> 6;
    arg3->unk4 = (ax * by - ay * bx) >> 6;
}

/* AC1 main func_80014728 */
void func_80014AE8(s32 arg0, Obj800138F0 *arg1) {
    arg1->unk0 = -func_80028B64(arg0);
    arg1->unk4 = func_80028C34(arg0);
    arg1->unk2 = 0;
}

/* AC1 main func_80014774 */
void func_80014B30(Obj800138F0 *arg0, Obj800138F0 *arg1) {
    s32 c;

    c = func_80028C34(arg0->unk0);
    arg1->unk2 = -func_80028B64(arg0->unk0);
    arg1->unk0 = (-func_80028B64(arg0->unk2) * c) >> 12;
    arg1->unk4 = (func_80028C34(arg0->unk2) * c) >> 12;
}

/* AC1 main func_80014804 */
void func_80014BBC(Obj800138F0 *arg0, Obj800138F0 *arg1, Obj800138F0 *arg2) {
    Obj80013A88 m;

    func_80013FD8(arg0, &m);
    func_80029954(&m, arg1, arg2);
}

/* AC1 main func_8001484C */
void func_80014C00(s32 arg0, Obj800138F0 *arg1) {
    arg1->unk0 = (arg1->unk0 * arg0) >> 12;
    arg1->unk2 = (arg1->unk2 * arg0) >> 12;
    arg1->unk4 = (arg1->unk4 * arg0) >> 12;
}

/* AC1 main func_8001484C */
void func_80014C4C(s32 arg0, Obj800138F0 *arg1) {
    arg1->unk0 = (arg1->unk0 * arg0) >> 12;
    arg1->unk2 = (arg1->unk2 * arg0) >> 12;
    arg1->unk4 = (arg1->unk4 * arg0) >> 12;
}

/* AC1 main func_800148E4 */
s32 func_80014C98(s32 arg0, s32 arg1, s16 arg2) {
    s32 diff;
    s32 ret;

    diff = (arg0 - arg1) & 0xFFF;
    ret = 0;
    if (arg2 >= diff || diff >= 0x1000 - arg2) {
        ret = 1;
    }
    return ret;
}

/* AC1 main func_80014920 */
s32 func_80014CD4(s32 arg0, s32 arg1) {
    return ((arg0 - arg1) & 0xFFF) < 0x801;
}

s32 func_80014CE4(s32 arg0, s32 arg1) {
    s32 d = (arg1 - arg0) & 0xFFF;

    if (d < 0x801) {
        return d;
    }
    return d - 0x1000;
}

/* AC1 main func_80014950 */
s32 func_80014D08(s32 arg0, s32 arg1) {
    return func_80028E74(arg0 * arg0 + arg1 * arg1);
}

/* AC1 main func_80014988 */
s32 func_80014D40(s32 arg0, s32 arg1, s32 arg2) {
    return func_80028E74(arg0 * arg0 + arg1 * arg1 + arg2 * arg2);
}

/* AC1 main func_800149D4 */
s32 func_80014D8C(SVECTOR *a, SVECTOR *b) {
    VECTOR d;

    d.vx = b->vx - a->vx;
    d.vy = b->vy - a->vy;
    d.vz = b->vz - a->vz;
    gte_ldlvl(&d);
    gte_sqr0();
    gte_stlvnl(&d);
    return func_80028E74(d.vx + d.vy + d.vz);
}

/* AC1 main func_80014A68 */
s32 func_80014E20(SVECTOR *v) {
    VECTOR d;

    d.vx = v->vx;
    d.vy = v->vy;
    d.vz = v->vz;
    gte_ldlvl(&d);
    gte_sqr0();
    gte_stlvnl(&d);
    return func_80028E74(d.vx + d.vy + d.vz);
}

/* AC1 main func_80014AE4 */
void func_80014E9C(s32 x, s32 y, s32 z, Obj800138F0 *rot) {
    rot->unk2 = -func_8002A4B4(x, z);
    rot->unk0 = func_8002A4B4(y, func_80028E74(x * x + z * z)) & 0xFFF;
    rot->unk4 = 0;
}

/* AC1 main func_80014B74 */
void func_80014F28(Obj800138F0 *arg0, Obj800138F0 *arg1, Obj800138F0 *arg2) {
    s32 dx;
    s32 dy;
    s32 dz;

    dx = arg1->unk0 - arg0->unk0;
    dz = arg1->unk4 - arg0->unk4;
    dy = arg1->unk2 - arg0->unk2;
    arg2->unk2 = -func_8002A4B4(dx, dz);
    arg2->unk0 = func_8002A4B4(dy, func_80014D08(dx, dz)) & 0xFFF;
    arg2->unk4 = 0;
}

/* AC1 main func_80014C10 */
s32 func_80014FC0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 < arg0) {
        if (arg2 < arg0 - arg1) {
            return 0;
        }
    } else if (arg0 < arg2 - arg3) {
        return 0;
    }
    return 1;
}

s32 func_80014FFC(VECTOR *v, s32 x, s32 y, s32 z, s32 r, s32 above, s32 below) {
    s32 dx;
    s32 dz;
    s32 d;

    dx = v->vx - x;
    if (dx < -r || r < dx) {
        return -1;
    }
    dz = v->vz - z;
    if (dz < -r || r < dz) {
        return -1;
    }
    if (y != 0xFFFF) {
        if (v->vy < y) {
            if (v->vy < y - below) {
                return -1;
            }
        } else if (y < v->vy - above) {
            return -1;
        }
    }
    dx >>= 3;
    dz >>= 3;
    d = func_80028E74(dx * dx + dz * dz) * 8;
    if (r >= d) {
        return d;
    }
    return -1;
}

/* AC1 main func_80014D30 */
s32 func_800150F4(s32 arg0) {
    s32 r;

    r = func_8002C0F4();
    return ((r + func_8002C0F4()) * arg0) >> 15;
}

/* AC1 main func_80014D78 */
s32 func_80015138(s32 arg0) {
    return (func_8002C0F4() * arg0) >> 15;
}

/* AC1 main func_80014DAC */
s32 func_80015168(s32 arg0) {
    s32 r;

    r = func_8002C0F4();
    return ((r + func_8002C0F4() - 0x8000) * arg0) >> 15;
}

/* AC1 main func_80014DFC */
s32 func_800151B4(s32 n, u8 *w, s32 stride) {
    s32 i;
    s32 sum;
    s32 acc;
    s32 r;
    u8 *p;

    p = w;
    sum = 0;
    for (i = n - 1; i != -1; i--) {
        sum += *p;
        p += stride;
    }
    r = func_8002C0F4() * sum >> 15;
    p = w;
    acc = 0;
    for (i = 0; i < n; i++) {
        acc += *p;
        p += stride;
        if (r < acc) {
            return i;
        }
    }
    return -1;
}

/* AC1 main func_80014EC0 */
s32 func_80015274(s32 arg0, s32 arg1, s32 arg2) {
    return (((arg1 - arg0) * arg2) >> 12) + arg0;
}

/* AC1 main func_80014ED8 */
u16 func_8001528C(s16 arg0, s16 arg1, s32 arg2) {
    s32 diff;

    diff = (arg1 - arg0) & 0xFFF;
    if (diff > 0x800) {
        diff -= 0x1000;
    }
    return (arg0 + ((diff * arg2) >> 12)) & 0xFFF;
}

static inline s16 lerp_800152CC(s16 b, s16 a, s16 t) {
    return a + ((b - a) * t >> 12);
}

/* Blends nine halfwords: out[i] = a[i] + (b[i] - a[i]) * t / 4096 (AC1 main func_80014F18) */
void func_800152CC(s16 *a, s16 *b, s16 *out, s16 t) {
    s32 i;
    s16 *p;

    p = a;
    for (i = 8; i != -1; i--) {
        *out++ = lerp_800152CC(*b++, *p++, t);
    }
}

/* AC1 main func_80014F78 */
s32 func_8001532C(s32 arg0, s32 dx, s32 dy, s32 g, s32 v, s32 *arg5, s32 *arg6) {
    s32 v2;
    s32 g2;
    s32 q;
    s32 d;
    s32 b;
    s32 t1;
    s32 t2;
    s32 t;
    s32 s;

    v2 = v * v;
    g2 = g * g;
    q = v2 >> 6;
    d = q * q - ((g2 * dx) >> 10) * (dx >> 2) - ((g * q) >> 3) * (dy >> 2);
    if (d < 0) {
        return -1;
    }
    d = func_80028E74(d << 4) << 2;
    b = (v2 >> 2) - ((dy * g) >> 2);
    t1 = ((b + d) << 1) / g2;
    t2 = ((b - d) << 1) / g2;
    if (t1 <= 0 && t2 <= 0) {
        return -1;
    }
    if (arg0 == 0) {
        t = t2;
        if (t1 > 0 && t2 >= t1) {
            t = t1;
        }
    } else {
        t = t2;
        if (t1 >= t2) {
            t = t1;
        }
    }
    s = func_80028E74(t << 14);
    *arg5 = s;
    {
        s32 x;

        x = ((dx << 14) / v) / s;
        *arg6 = -func_8002A4B4((((dy + g * t * 2) << 12) / (v >> 1)) / (s >> 1), x);
    }
    return 0;
}

/* AC1 main func_8001514C */
s32 func_800154EC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s16 *arg9, s16 *arg10, s16 *arg11) {
    s32 sp20;
    s32 sp24;
    s32 ret;

    ret = func_8001532C(arg0, func_80014D08(arg4 - arg1, arg6 - arg3), arg2 - arg5, arg7, arg8, &sp20, &sp24);
    if (ret == 0) {
        *arg10 = (arg8 * func_80028C34(sp24)) >> 12;
        *arg11 = (arg8 * -func_80028B64(sp24)) >> 12;
        *arg9 = sp20;
    }
    return ret;
}

/* AC1 main func_80015258 */
s32 func_800155DC(SVECTOR *arg0, SVECTOR *arg1, s32 arg2, SVECTOR *arg3, SVECTOR *arg4, SVECTOR *arg5, SVECTOR *arg6, s32 n) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 t;

    *arg5 = *arg3;
    for (;;) {
        dx = arg5->vx - arg0->vx;
        dy = arg5->vy - arg0->vy;
        dz = arg5->vz - arg0->vz;
        t = func_80028E74(dx * dx + dy * dy + dz * dz) / arg2;
        if (--n == -1) {
            break;
        }
        arg5->vx = arg3->vx + arg4->vx * t;
        arg5->vy = arg3->vy + arg4->vy * t;
        arg5->vz = arg3->vz + arg4->vz * t;
    }
    if (arg6 != NULL) {
        func_80014E9C(dx, dy, dz, arg6);
        if (arg6->vx >= 0x800) {
            arg6->vx -= 0x1000;
        }
        arg6->vy = (arg6->vy - arg1->vy) & 0xFFF;
        if (arg6->vy >= 0x800) {
            arg6->vy -= 0x1000;
        }
    }
    return t;
}

/* AC1 main func_80015440 */
void *func_800157AC(u8 *arg0, s32 n, s32 size, s32 (*cmp)(void *, void *, void *), void *arg4) {
    u8 *best;

    best = arg0;
    for (n--; n != 0; n--) {
        arg0 += size;
        if (cmp(best, arg0, arg4) > 0) {
            best = arg0;
        }
    }
    return best;
}

/* AC1 main func_800154D8 */
s32 *func_8001583C(s32 *arg0, s32 *arg1, s32 arg2) {
    while (arg2--) {
        *arg0++ = *arg1++;
    }
    return arg1;
}

/* AC1 main func_80015508 */
u16 *func_8001586C(u16 *arg0, u16 *arg1, s32 arg2) {
    while (arg2--) {
        *arg0++ = *arg1++;
    }
    return arg1;
}

s32 *func_8001589C(s32 *arg0, s32 arg1, s32 arg2) {
    while (arg2--) {
        *arg0++ = arg1;
    }
    return arg0;
}

/* AC1 main func_8001555C */
s16 *func_800158C0(s16 *p, s32 v, s32 n) {
    while (n--) {
        *p++ = v;
    }
    return p;
}

void func_800158E4(void) {
}

/* Frees request e and moves the read cursor on; starts the next request's seek, or stops the drive */
void func_800158EC(CdRq *e) {
    e->kind = 0;
    e->state = 0;
    e++;
    if (e == (CdRq *)D_80043FE8) {
        e -= 16;
    }
    D_80043FE8[0].r = e;
    if (e->kind != 0) {
        func_80017DEC(0);
        func_80017DD8(func_80015CB4);
        while (func_80017E00(0x15, e->loc.b, 0) == 0) {
        }
    } else {
        func_80017DEC(0);
        func_80017DD8(0);
        func_80017E00(9, 0, 0);
    }
}

void func_80015994(void) {
    CdRq save;
    CdRq *q;
    s32 i;

    func_8002B4B4();
    save = *D_80043FEC[0];
    q = D_80043CE8;
    for (i = 0; i < 16; i++, q++) {
        q->kind = 0;
        q->state = 0;
    }
    D_80043C70_s.w = D_80043C70_s.r = D_80043C70_s.queue;
    if (save.kind != 0) {
        save.kind = 0x60;
        *D_80043C70_s.w = save;
        D_80043C70_s.w++;
    }
    func_8002B4C4();
}

/* A read finished: a checked read with sectors left or a bad checksum seeks again, else its callback and the next */
void func_80015A90(void) {
    CdRq *e = D_80043FEC[0];

    if (e->kind == 0x10) {
        if (e->left != 0) {
            e->state = 0;
            func_80017DD8(func_80015CB4);
            while (func_80017E00(0x15, e->loc.b, 0) == 0) {
            }
        } else if (func_80016070((u32 *)e->dst, e->sectors) != 0) {
            e->state = 0;
            func_80017DD8(func_80015CB4);
            while (func_80017E00(0x15, e->loc.b, 0) == 0) {
            }
        } else {
            if (e->cb != NULL) {
                e->cb(e->dst);
            }
            func_800158EC(e);
        }
    } else if (e->cb != NULL) {
        e->cb(e);
    }
}

void func_80015B88(u8 intr) {
    u8 unused[0x120];
    CdRq *e = D_80043FEC[0];

    if (intr == 1) {
        switch (e->kind) {
        case 0:
            break;
        case 0x60:
            func_80017DEC(0);
            func_800158EC(e);
            break;
        case 0x10:
        case 0x30:
        case 0x40:
            while (func_800181DC(e->cur, 0x200) == 0) {
            }
            e->cur += 0x800;
            if (--e->left == 0) {
                func_80017DEC(0);
                func_80015A90();
            }
            break;
        }
    } else if (intr == 5) {
        switch (e->kind) {
        case 0:
            break;
        case 0x60:
            func_800158EC(e);
            break;
        case 0x10:
        case 0x30:
        case 0x40:
            e->left = -1;
            func_80015A90();
            break;
        }
    }
}

/* The CD sync callback: when the seek completes (CdlComplete, 2) a read request still seeking starts reading (CdlReadN,
 * the ready callback taking each sector); on a disc error (CdlDiskError, 5) it seeks again (CdlSeekL) until the
 * command is taken. Kind 0x60 is finished at once. Case 0x60 is written first in both switches (its code comes right after the dispatch), and the
 * error branch keeps retail's own `intr == 3` test only as a nested `if`: fold drops `intr != 3 && intr == 5`. */
void func_80015CB4(u8 intr) {
    CdRq *e = D_80043FEC[0];

    if (intr == 2) {
        switch (e->kind) {
        case 0x60:
            func_800158EC(e);
            break;
        case 0:
            break;
        case 0x10:
        case 0x30:
        case 0x40:
            if (e->state == 0) {
                e->pos = e->loc;
                e->state = 1;
                e->left = e->sectors;
                e->cur = e->dst;
                func_80017DEC(func_80015B88);
                func_80017F3C(6, 0);
            }
            break;
        }
    } else if (intr != 3) {
        if (intr == 5) {
            switch (e->kind) {
            case 0x60:
                func_800158EC(e);
                break;
            case 0:
                break;
            case 0x10:
            case 0x30:
            case 0x40:
                e->state = 0;
                func_80017DD8(func_80015CB4);
                while (func_80017E00(0x15, e->loc.b, 0) == 0) {
                }
                break;
            }
        }
    }
}

/* AC1 main func_8001586C */
s32 func_80015E00(u8 arg0) {
    return (arg0 >> 4) * 10 + (arg0 & 0xF);
}

/* AC1 main func_8001588C */
s32 func_80015E20(u8 arg0) {
    return ((u8)(arg0 / 10) << 4) | (u8)(arg0 % 10);
}

/* AC1 main func_800158C8 */
s32 func_80015E5C(Obj800158C8 *arg0) {
    s32 min;
    s32 sec;

    min = func_80015E00(arg0->unk0);
    sec = func_80015E00(arg0->unk1);
    return min * 4500 + sec * 75 + func_80015E00(arg0->unk2);
}

/* AC1 main func_8001594C */
void func_80015EDC(Obj800158C8 *arg0, u32 arg1) {
    u32 m;
    u32 s;

    m = arg1 / 4500;
    arg0->unk0 = func_80015E20(m);
    arg1 %= 4500;
    s = arg1 / 75;
    arg0->unk1 = func_80015E20(s);
    arg1 %= 75;
    arg0->unk2 = func_80015E20(arg1);
    ((u8 *)arg0)[3] = 0;
}

/* AC1 main func_80015A08 */
void func_80015F94(Obj800158C8 *arg0, s32 arg1, Obj800158C8 *arg2) {
    func_80015EDC(arg2, func_80015E5C(arg0) + arg1);
}

void func_80015FD0(void) {
    CdRq *p;

    while ((p = D_80043C70.r) != D_80043C70.w || p->kind != 0) {
        func_80016678();
    }
}

void func_80016028(u8 *arg0) {
    while (*arg0 != 0) {
        func_80016678();
    }
}

/* AC1 main func_80015B24 */
s32 func_80016070(u32 *arg0, s32 arg1) {
    u32 sum;
    u32 *p;
    s32 i;
    s32 last;

    sum = 0x12345678;
    p = arg0;
    arg1 <<= 9;
    last = arg1 - 1;
    for (i = arg1 - 2; i != -1; i--) {
        sum += *p++;
    }
    return sum != arg0[last];
}

CdRq *func_800160C4(s32 kind, CdLoc4 *loc, s32 size, u8 *dst, void (*cb)()) {
    CdRq *e;
    CdRq *n;

    e = D_80043C70_s.w;
    func_80016028((u8 *)e);
    e->kind = kind;
    e->state = 0;
    e->loc = *loc;
    e->dst = dst;
    e->sectors = (u32)(size + 0x7FF) >> 11;
    e->cb = cb;
    n = D_80043C70_s.w + 1;
    D_80043C70_s.w = n;
    if (n == (CdRq *)&D_80043C70_s.w) {
        D_80043C70_s.w = D_80043C70_s.queue;
    }
    if (D_80043C70_s.r == e) {
        func_80017F3C(0xE, 0x80);
        func_80017DEC(0);
        func_80017DD8(func_80015CB4);
        while (func_80017E00(0x15, loc->b, 0) == 0) {
        }
    }
    return e;
}

/* AC1 main func_80015C9C */
s32 func_800161D0(u16 arg0, u16 arg1, u8 *arg2) {
    Elem80015D80 *e;
    s32 start;

    e = &D_8004402C[arg0];
    start = e->unk0[arg1];
    if (arg2 != NULL) {
        func_80015F94(&e->unk4, start, (Obj800158C8 *)arg2);
    }
    return (e->unk0[arg1 + 1] - start) << 11;
}

/* AC1 main func_80015D28 */
void func_80016250(u16 arg0, u16 arg1, s32 arg2, s32 arg3) {
    u8 loc[4];

    func_800160C4(0x10, loc, func_800161D0(arg0, arg1, loc), arg2, arg3);
}

s32 func_800162A4(u16 arg0, u16 arg1) {
    Elem80015D80 *e = &D_8004402C[arg0];
    s32 start = e->unk0[arg1];

    return (e->unk0[arg1 + 1] - start) << 11;
}

void func_800162E8(s32 arg0) {
}

/* AC1 main func_80015DC8 */
void func_800162F0(Obj80015E48 *arg0) {
    Obj80015E48 *p;
    u8 state;

    p = arg0;
    state = p->unk0;
    while (state != 0xFF) {
        if (state == 0) {
            p = (Obj80015E48 *)((u8 *)p + (p->unk4 + sizeof(Obj80015E48)));
            if (p->unk0 != 0) {
                return;
            }
            arg0->unk4 += p->unk4 + sizeof(Obj80015E48);
        } else {
            p = (Obj80015E48 *)((u8 *)p + (p->unk4 + sizeof(Obj80015E48)));
        }
        state = p->unk0;
    }
}

/* AC1 main func_80015E48 */
void func_8001636C(Obj80015E48 *arg0) {
    s32 *ptr;

    ptr = arg0->unk8;
    arg0->unk0 = 0;
    if (ptr != NULL) {
        *ptr = 0;
        arg0->unk8 = NULL;
    }
}

/* AC1 main func_80015E68 */
Obj80015E48 *func_8001638C(Obj80015E48 *arg0, s32 arg1) {
    Obj80015E48 *p;
    Obj80015E48 *run;
    u8 state;
    s32 k;

    p = arg0;
    state = p->unk0;
    while (state != 0xFF) {
        if (state == 0 && (u32)p->unk4 >= (u32)arg1) {
            return p;
        }
        p = (Obj80015E48 *)((u8 *)p + (p->unk4 + sizeof(Obj80015E48)));
        state = p->unk0;
    }
    p = arg0;
    while (p->unk0 != 0xFF) {
        if (p->unk0 == 1) {
            run = p;
            k = 1;
            do {
                p = (Obj80015E48 *)((u8 *)p + (p->unk4 + sizeof(Obj80015E48)));
            } while (p->unk0 == k);
            if ((u32)((u8 *)p - (u8 *)run - sizeof(Obj80015E48)) >= (u32)arg1) {
                p = run;
                while (p->unk0 == 1) {
                    func_8001636C(p);
                    p = (Obj80015E48 *)((u8 *)p + (p->unk4 + sizeof(Obj80015E48)));
                }
                func_800162F0(run);
                return run;
            }
        } else {
            p = (Obj80015E48 *)((u8 *)p + (p->unk4 + sizeof(Obj80015E48)));
        }
    }
    return NULL;
}

void func_800164CC(u8 *arg0, s32 arg1) {
    arg0[0] = 0;
    *(s32 *)(arg0 + 4) = arg1 - 0x14;
    arg0 += arg1 - 4;
    *arg0 = 0xFF;
}

/* AC1 main func_8001606C */
Obj80015E48 *func_800164EC(Obj80015E48 *arg0, s32 arg1, s32 *arg2, s32 arg3) {
    Obj80015E48 *blk;
    Obj80015E48 *next;
    s32 size;
    s32 rest;
    s32 total;
    s32 avail;
    Obj80015E48 *data;

    size = (arg1 + 3) & ~3;
    blk = func_8001638C(arg0, size);
    if (blk == NULL) {
        return NULL;
    }
    total = blk->unk4;
    avail = total - sizeof(Obj80015E48);
    rest = avail - size;
    if (rest >= 0x810) {
        next = (Obj80015E48 *)((u8 *)blk + size) + 1;
        next->unk0 = 0;
        next->unk4 = rest;
        next->unk8 = NULL;
    } else {
        size = total;
    }
    blk->unk0 = 2;
    data = &blk[1];
    blk->unk4 = size;
    blk->unk8 = arg2;
    blk->unkC = arg3;
    if (arg2 != NULL) {
        *arg2 = (s32)data;
    }
    return data;
}

void func_80016594(void *arg0) {
    func_8001636C((Obj80015E48 *)((u8 *)arg0 - 0x10));
}

/* AC1 main func_80016134 */
void func_800165B4(Obj80015E48 *arg0, u8 arg1) {
    arg0[-1].unk0 = arg1;
}

/* AC1 main func_8001613C */
u8 func_800165BC(Obj80015E48 *arg0) {
    return arg0[-1].unk0;
}

/* AC1 main func_80016148 */
void func_800165C8(Obj80015E48 *arg0, u8 arg1) {
    arg0[-1].unk1 = arg1;
}

/* AC1 main func_80016150 */
u8 func_800165D0(Obj80015E48 *arg0) {
    return arg0[-1].unk1;
}

/* AC1 main func_8001615C */
void func_800165DC(Obj80015E48 *arg0, u16 arg1) {
    arg0[-1].unk2 = arg1;
}

/* AC1 main func_80016164 */
u16 func_800165E4(Obj80015E48 *arg0) {
    return arg0[-1].unk2;
}

/* AC1 main func_80016170 */
u32 *func_800165F0(s32 arg0) {
    return func_8002BE54(arg0);
}

/* AC1 main func_80016190 */
u32 *func_80016610(s32 arg0) {
    return func_8002BE54((arg0 + 3) & ~3);
}

/* AC1 main func_80016170 */
u32 *func_80016638(s32 arg0) {
    return func_8002BF04(arg0);
}

/* AC1 main func_80016170 */
u32 *func_80016658(s32 arg0) {
    return func_8002BF04(arg0);
}

/* AC1 main func_800161F8 */
void func_80016678(void) {
    func_8002C4B0(0);
    func_8002A714(0);
}

void func_800166A0(void) {
    D_80043C70.unk4++;
    func_80017340();
    if (D_80043C70.unk8 != NULL) {
        D_80043C70.unk8();
    }
}

s32 func_800166FC(s32 arg0) {
    return D_80043C70.unk4 - arg0;
}

s32 func_80016710(void) {
    return D_80043C70.unk4;
}

/* AC1 main func_800162A0 */
s32 func_80016724(s32 arg0) {
    s32 diff;

    diff = func_8002B600(0xF2000001) - arg0;
    if (diff < 0) {
        diff += 0x10000;
    }
    return diff;
}

/* AC1 main func_800162E8 */
void func_80016764(CdlLOCm *loc, char *name) {
    CdlFILEm file;

    func_80019B44(&file, name);
    *loc = file.pos;
}

/* Reads arg2 sectors from the disc position arg0 into arg1, three tries (AC1 main func_80016328) */
void func_800167A0(Obj8001654C *arg0, u32 *arg1, s32 arg2) {
    s32 retry;
    s32 failed;
    s32 ret;

    func_80015FD0();
    retry = 0;
    failed = 1;
    do {
        while (func_80017E00(2, (u8 *)arg0, 0) == 0) {
        }
        while (func_8001ABB4(arg2, arg1, 0x80) == 0) {
        }
        while ((ret = func_8001AD50(1, 0)) > 0) {
        }
        if (ret == 0) {
            failed = 0;
            break;
        }
        retry++;
    } while (retry < 3);
    if (failed == 1) {
        func_800162E8(1);
    }
}

/* Loads a file from the disc's GG directory into a new buffer (AC1 main func_800163F8) */
u32 *func_80016868(char *name) {
    char path[64];
    CdlFILEm file;
    u32 size;
    u32 *buf;
    char *p;
    CdlFILEm *f;

    memcpy(path, D_8003EA5C, 5);
    p = path;
    func_8002C094(p, name);
    func_8002C094(p, D_8003EA64);
    f = &file;
    if (func_80019B44(f, p) == 0) {
        func_800162E8(0);
    }
    size = (file.size + 0x7FF) & ~0x7FF;
    buf = func_80016610(size);
    func_800167A0((Obj8001654C *)f, buf, size >> 11);
    return buf;
}

/* Reads a file from the disc's GG directory into buf, size bytes or all of it (AC1 main func_800164A0) */
s32 func_80016914(u32 *buf, char *name, s32 size) {
    char path[64];
    CdlFILEm file;
    s32 pad[2];
    char *p;
    CdlFILEm *f;

    memcpy(path, D_8003EA5C, 5);
    p = path;
    func_8002C094(p, name);
    func_8002C094(p, D_8003EA64);
    f = &file;
    if (func_80019B44(f, p) == 0) {
        func_800162E8(0);
    }
    if (size == 0) {
        size = file.size;
    }
    func_800167A0((Obj8001654C *)f, buf, (u32)(size + 0x7FF) >> 11);
    return 0;
}

/* AC1 main func_8001654C */
u32 *func_800169C4(Obj8001654C *arg0) {
    s32 size;
    u32 *buf;

    size = (arg0->unk4 + 0x7FF) & ~0x7FF;
    buf = func_80016610(size);
    func_800167A0(arg0, buf, size >> 11);
    return buf;
}

/* AC1 main func_800165A8 */
void func_80016A1C(u32 *arg0, Obj8001654C *arg1, s32 arg2) {
    if (arg2 == 0) {
        arg2 = arg1->unk4;
    }
    func_800167A0(arg1, arg0, (u32)(arg2 + 0x7FF) >> 11);
}

/* AC1 main func_800165E4 */
void func_80016A58(u16 arg0, u16 arg1, u32 *arg2) {
    Obj8001654C loc;
    Elem80015D80 *e;
    u16 *tbl;
    s32 start;
    s32 n;

    e = &D_8004402C[arg0];
    tbl = e->unk0;
    start = tbl[arg1];
    n = tbl[arg1 + 1] - start;
    func_80015F94(&e->unk4, start, &loc.unk0);
    do {
        func_800167A0(&loc, arg2, n);
    } while (func_80016070(arg2, n) != 0);
}

/* Registers disc directory arg0: looks its file up, keeps its position and size, reads its first sector and copies
   the sector table it starts with (a count, then count + 1 entries) to the bump pointer */
void func_80016AE8(u16 arg0, char *name) {
    u16 buf[0x400];
    char unused[64];
    CdlFILEm file;
    char path[64];
    CdDir *e;
    s32 n;
    u16 *tbl;

    e = &D_80043C70_s.dirs[arg0];
    memcpy(path, D_8003EA5C, 5);
    func_8002C094(path, name);
    func_8002C094(path, D_8003EA64);
    if (func_80019B44(&file, path) == NULL) {
        func_8002C124("CdSearchFile error  FileName=%s\n", path);
    }
    e->pos = *(CdLoc4 *)&file.pos;
    e->size = file.size;
    func_80016A1C((u32 *)buf, (Obj8001654C *)&e->pos, 0x800);
    tbl = D_80043C70_s.alloc;
    n = buf[0];
    e->tbl = tbl;
    D_80043C70_s.alloc += n + 1;
    func_8001586C(e->tbl, &buf[1], n + 1);
}

/* AC1 main func_800167A8 */
void func_80016BE8(void) {
    func_8002F7CC(2, 3, 0);
}

/* System start-up: the VSync event, the root counter, the CD request queue and its events, the files, the sector
   table storage, CD mode 0x80 */
void func_80016C10(void) {
    u8 mode[16];
    CdRq *q;
    s32 i;
    s32 ev;

    func_8002B4B4();
    D_80043C70.unk8 = NULL;
    ev = func_8002B424(0xF2000003, 2, 0x1000, func_800166A0);
    D_80043C70.unk0 = ev;
    D_80043C70.unk4 = ev;
    func_8002B464(ev);
    func_8002B564(0xF2000001, 0xFFFF, 0x2000);
    func_8002B638(0xF2000001);
    q = (CdRq *)D_80043C70.queue;
    D_80043C70.unk64 = 0;
    for (i = 0; i < 16; i++, q++) {
        q->kind = 0;
        q->state = 0;
    }
    D_80043C70_s.w = D_80043C70_s.r = (CdRq *)D_80043C70_s.queue;
    D_80043C70_s.unk390 = func_8002B424(0xF000000B, 0x400, 0x2000, NULL);
    D_80043C70_s.unk394 = func_8002B424(0xF000000B, 0x8000, 0x1000, func_800158E4);
    func_8002B464(D_80043C70_s.unk390);
    func_8002B464(D_80043C70_s.unk394);
    func_8002F1D4();
    D_80043C70_s.unk3A0 = func_8002B4D4(D_8003EA68, 2);
    D_80043C70_s.unk39C = func_8002B4D4(D_8003EA68, 0x8001);
    func_8002F7CC(1, 3, 0x1FA400);
    func_8002F7CC(1, 4, 8);
    func_8002B4C4();
    D_80043C70_s.alloc = D_8003EC70;
    mode[0] = 0x80;
    while (func_80017E00(0xE, mode, 0) == 0) {
    }
    func_8002A714(0);
    func_8002A714(3);
    D_80044120[0] = 0;
}

/* The sound set-up (AC1 func_80016ACC): finds the 23 XA music, briefing and CPU voice files on the disc, starts the
 * sound library, frees the 66 VAB slots, the 23 voices and the 4 sound requests, and sets the volumes to 0x7F. */
void func_80016DB8(void) {
    Elem8004C840 *v;
    Elem80044428 *k;
    Elem80042A86 *r;
    s32 i;

    func_8001FDB4(0, 0);
    func_80016764(&D_80036C94[0].loc, "\\GG\\BGM\\BGM00.XA;1");
    func_80016764(&D_80036C94[1].loc, "\\GG\\BGM\\BGM01.XA;1");
    func_80016764(&D_80036C94[2].loc, "\\GG\\BGM\\BGM02.XA;1");
    func_80016764(&D_80036C94[3].loc, "\\GG\\BGM\\BGM03.XA;1");
    func_80016764(&D_80036C94[4].loc, "\\GG\\BGM\\TALK00.XA;1");
    func_80016764(&D_80036C94[5].loc, "\\GG\\BGM\\TALK01.XA;1");
    func_80016764(&D_80036C94[6].loc, "\\GG\\BGM\\TALK02.XA;1");
    func_80016764(&D_80036C94[7].loc, "\\GG\\BGM\\TALK03.XA;1");
    func_80016764(&D_80036C94[8].loc, "\\GG\\BGM\\TALK04.XA;1");
    func_80016764(&D_80036C94[9].loc, "\\GG\\BGM\\TALK05.XA;1");
    func_80016764(&D_80036C94[10].loc, "\\GG\\BGM\\TALK06.XA;1");
    func_80016764(&D_80036C94[11].loc, "\\GG\\BGM\\CPU00.XA;1");
    func_80016764(&D_80036C94[12].loc, "\\GG\\BGM\\CPU01.XA;1");
    func_80016764(&D_80036C94[13].loc, "\\GG\\BGM\\CPU02.XA;1");
    func_80016764(&D_80036C94[14].loc, "\\GG\\BGM\\CPU03.XA;1");
    func_80016764(&D_80036C94[15].loc, "\\GG\\BGM\\CPU10.XA;1");
    func_80016764(&D_80036C94[16].loc, "\\GG\\BGM\\CPU11.XA;1");
    func_80016764(&D_80036C94[17].loc, "\\GG\\BGM\\CPU12.XA;1");
    func_80016764(&D_80036C94[18].loc, "\\GG\\BGM\\CPU13.XA;1");
    func_80016764(&D_80036C94[19].loc, "\\GG\\BGM\\CPU20.XA;1");
    func_80016764(&D_80036C94[20].loc, "\\GG\\BGM\\CPU21.XA;1");
    func_80016764(&D_80036C94[21].loc, "\\GG\\BGM\\CPU22.XA;1");
    func_80016764(&D_80036C94[22].loc, "\\GG\\BGM\\CPU23.XA;1");
    func_8001D054();
    func_800212B4(D_80044128, 1, 1);
    func_800214D4(1);
    func_80020164();
    func_80023AB4(0);
    func_80023C94();
    func_80023A24(0, 0);
    func_8001F974(0, 0, 1);
    func_800211A4(0, 0x7F, 0x7F);
    func_80021A04(0);
    v = D_80044218;
    for (i = 65; i != -1; i--) {
        v->unk0 = -1;
        v->unk4 = NULL;
        v++;
    }
    k = D_80044428;
    for (i = 22; i != -1; i--) {
        k->unk2 = -1;
        k++;
    }
    r = D_80045158;
    for (i = 3; i != -1; i--) {
        r->id = -1;
        r++;
    }
    D_800441D8_s.unk2D = 0x7F;
    D_800441D8_s.unk2C = 0x7F;
    D_800441D8_s.unk2B = 0x7F;
    D_800441D8_s.unk2A = 0x7F;
    D_800441D8_s.unk29 = 0x7F;
    D_800441D8_s.unk28 = 0x7F;
    D_800441D8_s.unk2E = 0xFFFF;
    D_800441D8_s.unk30 = 0;
}

void func_80017068(void) {
    Elem80044428 *p;
    s32 i;

    func_80021A04(0);
    p = D_80044428;
    for (i = 22; i != -1; i--) {
        p->unk2 = -1;
        p->unk0 = 0;
        p++;
    }
}

/* AC1 main func_80016DA8 */
void func_800170B0(void) {
    Elem8004C840 *p;
    s32 i;

    func_80021A04(0);
    p = D_80044218;
    for (i = 65; i != -1; i--) {
        if (p->unk0 != -1) {
            func_80027AF4(p->unk0);
        }
        p++;
    }
}

void func_80017118(void) {
    func_800158C0((s16 *)D_8003EAA0, 0, 0x128);
    D_8003EAA0->unk250_16 = 0;
    D_8003EAA0->unk250_17 = 0;
    D_8003EAA0->unk250_18 = 1;
    D_8003EAA0->unk250_20 = 0;
}

void func_80017178(void) {
    D_8003EAA0 = (Sub8003EAA0 *)D_80045198;
    func_80017118();
    D_8003EAA0 = (Sub8003EAA0 *)(D_80045198 + 0x3A0);
    func_80017118();
}

/* Waits up to 60 frames for the port's pad to report 6 or 2 */
void func_800171B4(s32 arg0) {
    s32 port = arg0;
    s32 start = func_8002A714(-1);
    volatile u8 *p = &D_80045928[port];

loop:
    *p = func_800303D0(port << 4);
    if (*p != 6 && *p != 2) {
        if (func_8002A714(-1) - start < 60) {
            goto loop;
        }
    }
}

void func_80017240(s32 arg0) {
    u8 *p;
    u8 r;

    r = func_80030594(arg0 << 4, -1, 0);
    p = &D_80045928[arg0];
    p[6] = r;
    func_800171B4(arg0);
    if (p[6] != 0) {
        D_80045928[0xC] = 0;
        D_80045928[0xD] = 0;
        if (p[6] == 2) {
            D_80045928[0xF] = D_80045928[0xE] = 1;
        } else {
            D_80045928[0xF] = D_80045928[0xE] = 0xFF;
        }
        D_80045928_b[0x10] = D_80045928_b[0x11] = 0xFF;
        while (func_80030710(arg0 << 4, D_80045934) == 0) {
        }
    }
}

void func_800172F8(s32 arg0) {
    u8 *p = D_80045928 + arg0;

    if (p[0] == 6) {
        func_80017240(arg0);
    } else {
        p[6] = 0;
    }
}

/* The pad poller: keeps each port's state (func_800303D0) with two flags at +2 and +4; in state 6 a pad flagged at +4
 * but not +2 gets its actuators set up (func_80017240). `p[i]` indexing, not a moving pointer: loop.c's reduced giv is set after its hoisted
 * jump table base and constant, as in retail's prologue. */
void func_80017340(void) {
    s32 i;
    volatile u8 *p;

    p = D_80045928;
    for (i = 0; i < 2; i++) {
        p[i] = func_800303D0(i << 4);
        switch (p[i]) {
        case 0:
            p[i + 2] = 1;
            break;
        case 1:
            p[i + 4] = 1;
            break;
        case 6:
            if (p[i + 4] != 0 && p[i + 2] == 0) {
                p[i + 4] = 0;
                func_80017240(i);
            }
        case 2:
            if (p[i + 2] != 0) {
                p[i + 2] = 0;
            }
        case 3:
        case 4:
        case 5:
            break;
        }
    }
}

/* Pad start-up: actuator buffers, libpad, both ports */
void func_80017430(void) {
    D_800458D8.act[0][0] = 0x40;
    D_800458D8.act[1][0] = 0x40;
    D_800458D8.act[0][1] = 0;
    D_800458D8.act[1][1] = 0;
    D_800458D8.act[0][2] = 0x40;
    D_800458D8.act[1][2] = 0x40;
    D_800458D8.act[0][3] = 0;
    D_800458D8.act[1][3] = 0;
    func_800327C4(&D_800458D8.port[0], &D_800458D8.port[1]);
    func_80030790(0, D_800458D8.act[0], 4);
    func_80030790(0x10, D_800458D8.act[1], 4);
    func_80030344();
    func_800171B4(0);
    func_800171B4(1);
    func_800172F8(0);
    func_8002A714(3);
    func_800172F8(1);
    D_80045928[7] = 0;
    D_80045928[6] = 0;
}

/* Sets port arg0's vibration: arg2 into its byte at D_80045928[8 + port], the strength (at most 0xFF, 0 when arg1 <= 0)
 * into byte 3 of its actuator buffer, and byte 1 (1, or 0 when stopping) only while its byte at [6 + port] is 1. Only for a record flagged at
 * 0x250 bit 21. The [6 + port] pointer is set last in each arm: CSE makes it the pointer above minus 2, jump2 merges the
 * two arms' identical `addiu`, and the later reads keep their own register (one `p - 2` after the join folds into
 * each load's offset). */
void func_800174E4(s32 arg0, s32 arg1, u8 arg2) {
    u8 *p;
    u8 *s;
    volatile u8 *q;

    if (arg0 == 0) {
        if (!((Sub8003EAA0 *)D_80045198)->unk250_21) {
            return;
        }
        p = &D_80045928[8];
        q = D_800458D8.act[0];
        s = &D_80045928[6];
    } else {
        if (!((Sub8003EAA0 *)(D_80045198 + 0x3A0))->unk250_21) {
            return;
        }
        p = &D_80045928[9];
        q = D_800458D8.act[1];
        s = &D_80045928[7];
    }
    if (arg1 > 0) {
        *p = arg2;
        if (arg1 >= 0x100) {
            arg1 = 0xFF;
        }
        if (*s == 1) {
            q[1] = *s;
        }
        q[3] = arg1;
    } else {
        if (*s == 1) {
            q[1] = 0;
        }
        q[3] = 0;
    }
}

void func_80017594(void) {
    if (D_80045928[8] != 0 && D_80045928[0xA] == 0) {
        D_80045928[8]--;
    } else {
        D_800458D8.act[0][1] = 0;
        D_800458D8.act[0][3] = 0;
    }
    if (D_80045928[9] != 0 && D_80045928[0xA] == 0) {
        D_80045928[9]--;
    } else {
        D_800458D8.act[1][1] = 0;
        D_800458D8.act[1][3] = 0;
    }
}

s32 func_8001761C(s32 arg0) {
    if (arg0 == 0) {
        if (D_800458D8.port[0].status == 0) {
            return ~D_800458D8.port[0].buttons & 0xFFFF;
        }
    } else if (arg0 == 1) {
        if (D_800458D8.port[1].status == 0) {
            return ~D_800458D8.port[1].buttons & 0xFFFF;
        }
    }
    return 0;
}

s32 func_8001767C(void) {
    s32 lo = func_8001761C(0);

    return (lo & 0xFFFF) | (func_8001761C(1) << 16);
}

s32 func_800176B8(void) {
    s32 lo = func_8001761C(0);

    return (lo & 0xFFFF) | (func_8001761C(1) << 16);
}

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800176F4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017764);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017774);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017784);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800177F0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017828);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017854);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017864);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017874);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800178B0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800178F4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001791C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800179B0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017A20);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017A54);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017AD4);

INCLUDE_RODATA("asm/USA/main/nonmatchings/main", D_800112F0);

INCLUDE_RODATA("asm/USA/main/nonmatchings/main", D_800112F8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017B04);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017B94);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017BD0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017BF8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017C20);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017C54);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017C64);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017C74);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017C84);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017C90);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017CFC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017D1C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017D30);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017D64);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017D98);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017DB8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017DD8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017DEC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017E00);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80017F3C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80018070);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800181BC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800181DC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800181FC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001821C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80018240);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80018260);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80018364);

INCLUDE_RODATA("asm/USA/main/nonmatchings/main", D_8001131C);

INCLUDE_RODATA("asm/USA/main/nonmatchings/main", D_80011468);

INCLUDE_RODATA("asm/USA/main/nonmatchings/main", D_80011478);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800183E4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80018940);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80018BC0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80018E88);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80019294);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001931C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800193F0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800194E0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001952C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001970C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80019874);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80019974);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80019A60);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80019A6C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80019B44);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80019E1C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80019E3C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001A100);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001A1A4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001A440);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001A4B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001A4E8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001A75C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001A82C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001AA14);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001ABB4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001AD50);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001AE54);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001AE68);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001AE84);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001AF08);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001AF34);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001AF94);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001B014);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001B0A0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001B104);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001B194);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001B244);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001B284);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001B344);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001B364);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001BC80);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001BCAC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001BE54);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001BE68);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001BE7C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001BE90);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001BEB4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001BF88);

INCLUDE_RODATA("asm/USA/main/nonmatchings/main", D_800117EC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001C014);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001C294);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001C454);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001C510);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001C5B8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001C838);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001C8BC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001C920);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001C964);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001CA08);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001CA44);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001CA9C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001CAC4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001CAEC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001CB54);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001CC3C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001CCB4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001CCE4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001CE60);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001CE84);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001CEB4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001CF64);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001D054);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001D094);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001D0B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001D254);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001D2D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001D364);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001D604);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001D684);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001DA04);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001DAD4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001DBA4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001DC94);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001DD44);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001DDD4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001DED4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E014);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E084);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E0F4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E1B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E244);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E304);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E394);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E424);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E4D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E530);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E5D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E694);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E744);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E7F4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E8A4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001E964);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001EA14);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001EAC4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001EBA4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001EC44);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001ECE4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001ED14);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001ED44);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001ED74);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001EDA4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001EDD4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001EE84);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001F0B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001F284);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001F364);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001F3D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001F484);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001F7D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001F80C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001F854);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001F974);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001FA34);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001FDB4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001FE04);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001FE94);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8001FF14);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80020144);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80020164);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80020184);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800201D0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80020224);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80020494);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800206A4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80020744);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80020774);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80020870);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80020AB4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80020E64);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80020F64);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80020FC4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80021144);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002116C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800211A4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800212B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800214D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80021624);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800216B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002171C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800217AC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800217E4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80021A04);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80021B44);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80022144);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80022214);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80022344);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80022484);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80022594);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800227D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80022B1C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80022C74);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80022FBC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023034);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023074);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023554);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023A24);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023AB4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023B50);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023B64);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023C34);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023C74);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023C94);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023CB4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023E84);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023EC0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023F24);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80023FD0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80024054);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800240B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80024344);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80024514);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80024524);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80024534);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800249C4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800249F4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80024CB4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80024CE4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80024EA4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80024EC4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80025214);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80025274);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002529C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800252B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80025810);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80025978);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80025A64);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80025A98);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80025AA4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80025AD8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80025B40);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80025C64);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800261E4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80026234);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80026274);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80026344);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80026814);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80026A10);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80026AF4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80026B64);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80026BB4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80026C24);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80026C74);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800271F8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002725C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800272A4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800272EC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800273A4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80027474);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80027A34);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80027AF4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80027B74);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80027BF4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80027EF4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80027F28);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80027F94);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028264);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028298);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800282CC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800282D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800286B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028774);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800287D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028834);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028864);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800289F4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028A84);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028AB4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028B64);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028BA0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028C34);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028CD4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028DE4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028DEC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028E74);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028F04);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028F90);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80028FD4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029004);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800290C4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800291B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029204);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029254);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800292DC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029364);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800293C4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029444);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029554);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029644);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800297A4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029904);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029954);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800299B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800299E4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029B24);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029B54);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029B84);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029BB4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029BD4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029BE4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029BF4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029C04);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029C24);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029C38);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029C4C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029C58);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029C6C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029C84);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029C98);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029CAC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029CC0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029CCC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029CD8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029CE4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029D04);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029D24);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029D44);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029D54);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029D7C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029DA4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029DE0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029E04);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029E2C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029E54);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029E74);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029E98);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029EF0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029F48);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029F64);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80029F94);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002A224);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002A4B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002A634);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002A6E0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002A714);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002A88C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002A924);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002A954);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002A984);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002A9B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002A9E8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002AA18);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002AA48);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002AA78);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002AA88);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002AAA0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002AAB8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002AB90);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002AD60);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002AEA8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002AF48);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002AFC0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002AFE4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B03C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B0A8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B0D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B104);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B150);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B2D0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B37C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B3A4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B3B8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B3D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B3E4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B3FC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B414);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B424);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B444);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B454);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B464);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B484);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B494);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B4A4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B4B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B4C4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B4D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B544);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B554);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B564);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B600);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B638);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B668);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B69C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B6D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B870);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B974);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B990);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002B9A0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BA30);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BAC0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BAF0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BB28);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BBA0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BBD8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BC40);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BC84);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BC94);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BCA4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BCB4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BCC4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BCD4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BCE4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BCF8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BD0C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BD84);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BDF4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BE54);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002BF04);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C054);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C06C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C084);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C094);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C0A4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C0B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C0D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C0F4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C124);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C134);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C2A8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C304);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C3A8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C3B8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C418);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C4B0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C518);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C634);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C6C4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C75C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C7BC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C81C);

INCLUDE_RODATA("asm/USA/main/nonmatchings/main", D_80011B34);

INCLUDE_RODATA("asm/USA/main/nonmatchings/main", D_80011B40);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C8D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002C99C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002CA48);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002CAA4);

INCLUDE_RODATA("asm/USA/main/nonmatchings/main", D_80011B7C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002CB14);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002CBD4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002CCAC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002CCE0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D1D8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D20C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D23C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D274);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D2F4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D334);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D35C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D384);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D3D8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D5D0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D840);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D860);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D8F8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D990);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002D9AC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002DA2C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002DA44);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002DB24);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002DD54);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002DF90);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002E210);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002E234);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002E248);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002E288);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002E2D0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002E300);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002E324);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002E5D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002E834);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002E984);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002EAC0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002EAF4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002EC38);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002ECD8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002EDC4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002EEB0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002EFF4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002F0F0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002F118);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002F144);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002F194);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002F1D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002F218);

void func_8002F264(void) {
}

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002F26C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002F2C4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002F518);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002F570);

INCLUDE_RODATA("asm/USA/main/nonmatchings/main", D_80011C28);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002F7CC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002FCA0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8002FD1C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030078);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8003016C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030174);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8003017C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8003020C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800302F4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030304);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030314);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030344);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030364);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030384);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800303D0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8003049C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030594);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030668);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030710);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030748);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030790);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800307E4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800308FC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030928);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030990);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030B20);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030B34);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030C00);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030C44);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80030F78);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80031068);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80031278);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800314F0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80031580);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800315B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800315C0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800315D0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80031654);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800318C4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800318FC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800319D0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80031A78);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80031E70);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80031ED8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80031EF4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80031FBC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80032054);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800320A8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80032108);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80032128);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8003213C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8003215C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8003217C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8003219C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800321B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800321FC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800322D4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80032380);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8003240C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800327C4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80032924);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8003298C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80032A80);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80032A90);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80032B4C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80032DC8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80032E00);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80032E24);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80032E34);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80032E68);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80032F78);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800331DC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800332BC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800332F4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80033314);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800333B4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80033424);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80033464);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800334B8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800334F8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80033538);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800336E0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80033824);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800338F8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80033918);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800339B8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80033B50);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80033CA4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80033CF4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80033F10);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80033FBC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80034000);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80034094);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80034168);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8003421C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80034244);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800342E4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80034304);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80034398);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800344AC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_8003454C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80034630);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80034744);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80034808);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800348D0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80034990);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80034A68);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80034C78);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80034D38);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80034E3C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035028);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035148);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035208);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800352DC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035448);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800356F8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800357A8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035828);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800358CC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035988);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035A08);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035AAC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035AE8);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035BA4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035C78);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035CA4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035D4C);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035D70);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035DF0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035E90);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035EB4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80035FF4);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800360BC);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80036264);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80036598);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80036640);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80036664);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80036724);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80036784);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80036878);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_800368F0);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80036904);

INCLUDE_ASM("asm/USA/main/nonmatchings/main", func_80036944);
