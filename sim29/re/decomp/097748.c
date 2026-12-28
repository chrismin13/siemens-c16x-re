// FUN_097748 @ 097748  (14 bytes)

undefined2 FUN_097748(short param_1,ushort param_2)

{
  return *(undefined2 *)((uint3)(param_1 + (ushort)DAT_00f411 * 2) + (uint3)param_2 * 0x4000);
}


/* ---- disassembly ----
097748  movbz r2,0xf411
09774c  shl r2,#0x1
09774e  add r12,r2
097750  extp r13, #0x1
097752  mov r4,[r12]
097754  rets
*/
