// lib_split2d_step_u8 @ 0a3372  (26 bytes)

/* 2D byte data[0xCC45*0xCC47+0xCC46], no interpolation */

undefined1 lib_split2d_step_u8(short param_1,ushort param_2)

{
  return *(undefined1 *)
          ((uint3)(param_1 + (ushort)v_lib_axis_a_idx * (ushort)v_lib_axis_b_cnt +
                  (ushort)v_lib_axis_b_idx) + (uint3)param_2 * 0x4000);
}


/* ---- disassembly ----
0a3372  movbz r3,0xcc45
0a3376  movbz r2,0xcc46
0a337a  movbz r5,0xcc47
0a337e  mulu r3,r5
0a3380  add r12,0xfe0e
0a3384  add r12,r2
0a3386  extp r13, #0x1
0a3388  movb RL4,[r12]
0a338a  rets
*/
