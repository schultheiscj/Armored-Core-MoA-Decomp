/* Probes for the MOA compiler pin: hand-written C for small fdat207 functions. */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

extern s32 D_800952C4;
extern u8 D_800952C8;
s32 func_800166FC(s32);

s32 func_80052350(void) {
    if (func_800166FC(D_800952C4) >= 300) {
        D_800952C8 = 1;
        return 0;
    }
    return 1;
}

void func_80053320(s32, s32, s32, s32, s32);

void func_800531CC(s32 a0, s32 a1, s32 a2) {
    func_80053320(a0, a1, a2, a2, 0);
}

void func_80053174(s32 a0, s32 a1) {
    func_80053320(a0, 0, a1, a1, 0);
}

typedef struct {
    u8 pad[0x20];
    u16 a;
    u8 pad2[6];
    u16 b;
    u8 pad3[6];
    u16 c;
} S53FEC;

void func_80053FEC(S53FEC *p, u16 *out) {
    out[0] = p->a;
    out[1] = p->b;
    out[2] = p->c;
}

void func_8002F7CC(s32, s32, s32);

void func_800523C8(void) {
    func_8002F7CC(4, 0, 0);
}

typedef struct {
    u8 pad[0xC];
    s32 x;
    u16 t;
} S800A0DB0;
extern S800A0DB0 D_800A0DB0;

void func_80052490(s32 a0) {
    D_800A0DB0.x = a0;
    if (D_800A0DB0.t == 0) {
        D_800A0DB0.t = 100;
    }
}

void func_800211A4(s32, s32, s32);

void func_80053AFC(s16 a0) {
    func_800211A4(0, a0, a0);
}

u8 *func_800647B4(u8 *src, u8 *dst) {
    dst[0] = *src++;
    dst[1] = *src++;
    dst[2] = *src++;
    return src;
}
