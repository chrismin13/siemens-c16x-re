// FUN_0a0fd0 @ 0a0fd0  (36 bytes)

undefined2 FUN_0a0fd0(ushort param_1)

{
  undefined2 uVar1;
  
  if (4 < (byte)(*(char *)(uint3)param_1 - 10U)) {
    return 0;
  }
                    /* WARNING: Could not emulate address calculation at 0x0a0fe8 */
                    /* WARNING: Treating indirect jump as call */
  uVar1 = (*(code *)((uint3)*(ushort *)
                             ((ushort)(byte)(*(char *)(uint3)param_1 - 10U) * 2 + 0x5308 & 0x3fff) |
                    0xa0000))();
  return uVar1;
}


/* ---- disassembly ----
0a0fd0  mov [-r0],r9
0a0fd2  mov [-r0],r6
0a0fd4  mov r9,r12
0a0fd6  movb RL4,[r9]
0a0fd8  subb RL4,#0xa
0a0fdc  cmpb RL4,#0x4
0a0fde  jmpr cc_UGT,0x0a107e
0a0fe0  movbz r4,RL4
0a0fe2  shl r4,#0x1
0a0fe4  add r4,#0x5308
0a0fe8  mov r4,[r4]
0a0fea  jmpi cc_UC,[r4]
0a107e  LAB_0a107e: movb RL4,#0x0
0a1080  mov r6,[r0+]
0a1082  mov r9,[r0+]
0a1084  rets
*/
