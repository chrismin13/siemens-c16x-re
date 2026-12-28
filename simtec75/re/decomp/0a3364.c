// lib_split1d_step_u16 @ 0a3364  (14 bytes)

/* 1D word data[0xCC45], no interpolation */

undefined2 lib_split1d_step_u16(short param_1,ushort param_2)

{
  return *(undefined2 *)((uint3)(param_1 + (ushort)v_lib_axis_a_idx * 2) + (uint3)param_2 * 0x4000);
}


/* ---- disassembly ----
0a3364  movbz r2,0xcc45
0a3368  shl r2,#0x1
0a336a  add r12,r2
0a336c  extp r13, #0x1
0a336e  mov r4,[r12]
0a3370  rets
*/
