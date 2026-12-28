// FUN_097722 @ 097722  (12 bytes)

undefined1 FUN_097722(short param_1,ushort param_2)

{
  return *(undefined1 *)((uint3)(param_1 + (ushort)DAT_00f411) + (uint3)param_2 * 0x4000);
}


/* ---- disassembly ----
097722  movbz r2,0xf411
097726  add r12,r2
097728  extp r13, #0x1
09772a  movb RL4,[r12]
09772c  rets
*/
