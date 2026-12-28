// lib_split1d_step_u8 @ 0a3358  (12 bytes)

/* 1D byte data[0xCC45], no interpolation */

undefined1 lib_split1d_step_u8(short param_1,ushort param_2)

{
  return *(undefined1 *)((uint3)(param_1 + (ushort)v_lib_axis_a_idx) + (uint3)param_2 * 0x4000);
}


/* ---- disassembly ----
0a3358  movbz r2,0xcc45
0a335c  add r12,r2
0a335e  extp r13, #0x1
0a3360  movb RL4,[r12]
0a3362  rets
*/
