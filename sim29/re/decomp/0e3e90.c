// FUN_0e3e90 @ 0e3e90  (28 bytes)

void FUN_0e3e90(ushort param_1)

{
  if ((short)(ushort)*(byte *)(uint3)param_1 <= (short)((ushort)DAT_004362 - (ushort)DAT_004361)) {
    *(byte *)(uint3)param_1 = *(char *)(uint3)param_1 + DAT_004361;
  }
  return;
}


/* ---- disassembly ----
0e3e90  movbz r4,0x4362
0e3e94  movbz r5,0x4361
0e3e98  sub r4,r5
0e3e9a  movb RL5,[r12]
0e3e9c  movbz r5,RL5
0e3e9e  cmp r5,r4
0e3ea0  jmpr cc_SGT,0x0e3eaa
0e3ea2  movb RL4,[r12]
0e3ea4  addb RL4,0x4361
0e3ea8  movb [r12],RL4
0e3eaa  LAB_0e3eaa: rets
*/
