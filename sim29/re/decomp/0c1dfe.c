// FUN_0c1dfe @ 0c1dfe  (16 bytes)

void FUN_0c1dfe(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00f908;
  *(char *)(uint3)(DAT_00f429 + 0xe1ff) = (char)(uVar1 >> 2);
  return;
}


/* ---- disassembly ----
0c1dfe  mov r4,0xf908
0c1e02  shr r4,#0x2
0c1e04  movbz r5,0xf429
0c1e08  movb [r5+#0xe1ff],RL4
0c1e0c  ret
*/
