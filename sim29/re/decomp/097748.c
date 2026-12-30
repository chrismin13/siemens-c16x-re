// lib_split1d_step_u16 @ 097748  (14 bytes)

/* 1D word data[0xF411] at (R12 off, R13 page), no interpolation */

undefined2 lib_split1d_step_u16(short param_1,ushort param_2)

{
  return *(undefined2 *)((uint3)(param_1 + (ushort)v_lib_axis_a_idx * 2) + (uint3)param_2 * 0x4000);
}


/* ---- disassembly ----
097748  movbz r2,0xf411
09774c  shl r2,#0x1
09774e  add r12,r2
097750  extp r13, #0x1
097752  mov r4,[r12]
097754  rets
*/
