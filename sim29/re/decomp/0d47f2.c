// FUN_0d47f2 @ 0d47f2  (26 bytes)

void FUN_0d47f2(void)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    *(undefined2 *)(uint3)((short)&DAT_00f8e0 + (ushort)bVar1 * 2) = 0x1000;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 4);
  return;
}


/* ---- disassembly ----
0d47f2  mov [-r0],r6
0d47f4  movb RL6,#0x0
0d47f6  LAB_0d47f6: mov r4,#0x1000
0d47fa  movbz r5,RL6
0d47fc  shl r5,#0x1
0d47fe  mov [r5+#0xf8e0],r4
0d4802  addb RL6,#0x1
0d4804  cmpb RL6,#0x4
0d4806  jmpr cc_C,0x0d47f6
0d4808  mov r6,[r0+]
0d480a  rets
*/
