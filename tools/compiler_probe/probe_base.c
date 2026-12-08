/* Which C gives `lui; addiu base; lw 4(base)` for one member read of a global (exe func_800166FC)? */
typedef int s32;
typedef struct { s32 a; s32 b; } S;

extern S Ds;
s32 v_struct(s32 x) { return Ds.b - x; }

extern s32 Da[];
s32 v_array(s32 x) { return Da[1] - x; }

extern volatile S Dv;
s32 v_volatile(s32 x) { return Dv.b - x; }

extern S Dp;
s32 v_ptr(s32 x) { S *p = &Dp; return p->b - x; }

extern S Dq[];
s32 v_arr_struct(s32 x) { return Dq[0].b - x; }

extern S Dr;
s32 v_cast(s32 x) { return ((volatile s32 *)&Dr)[1] - x; }

extern s32 De[2];
s32 v_sized(s32 x) { return De[1] - x; }
