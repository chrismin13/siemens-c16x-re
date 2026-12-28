// lib_split2d_step_u16 @ 0a338c  (28 bytes)

/* 2D word data[0xCC45*0xCC47+0xCC46], no interpolation */

undefined2 lib_split2d_step_u16(short param_1,ushort param_2)

{
  return *(undefined2 *)
          ((uint3)(param_1 +
                  ((ushort)v_lib_axis_b_idx + (ushort)v_lib_axis_a_idx * (ushort)v_lib_axis_b_cnt) *
                  2) + (uint3)param_2 * 0x4000);
}


/* ---- disassembly ----
0a338c  movbz r3,0xcc45
0a3390  movbz r2,0xcc46
0a3394  movbz r5,0xcc47
0a3398  mulu r3,r5
0a339a  add r2,0xfe0e
0a339e  shl r2,#0x1
0a33a0  add r12,r2
0a33a2  extp r13, #0x1
0a33a4  mov r4,[r12]
0a33a6  rets
*/
