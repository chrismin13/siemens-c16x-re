// FUN_09772e @ 09772e  (26 bytes)

undefined1 FUN_09772e(short param_1,ushort param_2)

{
  return *(undefined1 *)
          ((uint3)(param_1 + (ushort)DAT_00f411 * (ushort)DAT_00f413 + (ushort)DAT_00f412) +
          (uint3)param_2 * 0x4000);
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
