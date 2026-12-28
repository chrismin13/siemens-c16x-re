// FUN_0d4d00 @ 0d4d00  (46 bytes)

void FUN_0d4d00(void)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    *(undefined2 *)(uint3)((short)&DAT_00d2ca + (ushort)bVar1 * 2) = 0;
    *(undefined2 *)(uint3)((short)&DAT_00d2d2 + (ushort)bVar1 * 2) = 0;
    FUN_0d4ad6(bVar1);
    bVar1 = bVar1 + 1;
  } while (bVar1 < 4);
  DAT_00e322 = DAT_00f54a;
  DAT_00e324 = 0;
  return;
}


/* ---- disassembly ----
0d4d00  mov [-r0],r6
0d4d02  movb RL6,#0x0
0d4d04  LAB_0d4d04: mov r4,#0x0
0d4d06  movbz r1,RL6
0d4d08  shl r1,#0x1
0d4d0a  mov [r1+#0xd2ca],r4
0d4d0e  mov [r1+#0xd2d2],r4
0d4d12  movbz r12,RL6
0d4d14  calls 0x0d4ad6
0d4d18  addb RL6,#0x1
0d4d1a  cmpb RL6,#0x4
0d4d1c  jmpr cc_C,0x0d4d04
0d4d1e  movb RL4,0xf54a
0d4d22  movb 0xe322,RL4
0d4d26  movb 0xe324,0xff1c
0d4d2a  mov r6,[r0+]
0d4d2c  ret
*/
