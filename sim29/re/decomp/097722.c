// lib_split1d_step_u8 @ 097722  (12 bytes)

/* 1D byte data[0xF411] at (R12 off, R13 page), no interpolation */

undefined1 lib_split1d_step_u8(short param_1,ushort param_2)

{
  return *(undefined1 *)((uint3)(param_1 + (ushort)v_lib_axis_a_idx) + (uint3)param_2 * 0x4000);
}


/* ---- disassembly ----
097722  movbz r2,0xf411
097726  add r12,r2
097728  extp r13, #0x1
09772a  movb RL4,[r12]
09772c  rets
*/
