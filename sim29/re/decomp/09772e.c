// lib_split2d_step_u8 @ 09772e  (26 bytes)

/* 2D byte data[0xF411*0xF413+0xF412] at (R12 off, R13 page), no interpolation */

undefined1 lib_split2d_step_u8(short param_1,ushort param_2)

{
  return *(undefined1 *)
          ((uint3)(param_1 + (ushort)v_lib_axis_a_idx * (ushort)v_lib_axis_b_cnt +
                  (ushort)v_lib_axis_b_idx) + (uint3)param_2 * 0x4000);
}


/* ---- disassembly ----
09772e  movbz r3,0xf411
097732  movbz r2,0xf412
097736  movbz r5,0xf413
09773a  mulu r3,r5
09773c  add r12,0xfe0e
097740  add r12,r2
097742  extp r13, #0x1
097744  movb RL4,[r12]
097746  rets
*/
