typedef int s32;
typedef struct { s32 a; s32 b; } S8;
typedef struct { s32 a; s32 b; s32 c; } S12;

extern s32 *ext_ptr;
s32 *comm_ptr;
extern S8 ext8;
extern S12 ext12;
extern s32 extarr[];

s32 f1(void) { return *ext_ptr; }
s32 f2(void) { return *comm_ptr; }
s32 f3(void) { return ext8.b; }
s32 f4(void) { return ext12.b; }
s32 f5(void) { return extarr[1]; }
