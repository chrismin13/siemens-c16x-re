// FUN_0df4c2 @ 0df4c2  (20 bytes)

void FUN_0df4c2(void)

{
  ushort extraout_r3;
  undefined4 uVar1;
  
  uVar1 = FUN_0df5ea();
  *(short *)(uint3)(extraout_r3 + 2) = (short)((uint)uVar1 >> 0x10);
  *(short *)(uint3)extraout_r3 = (short)uVar1;
  return;
}


/* ---- disassembly ----
0df4c2  mov r3,r4
0df4c4  mov r5,[r4+#0x2]
0df4c8  mov r4,[r4]
0df4ca  calls 0x0df5ea
0df4ce  mov [r3+#0x2],r5
0df4d2  mov [r3],r4
0df4d4  rets
*/
