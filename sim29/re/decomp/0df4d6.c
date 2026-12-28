// FUN_0df4d6 @ 0df4d6  (20 bytes)

void FUN_0df4d6(void)

{
  ushort extraout_r3;
  undefined4 uVar1;
  
  uVar1 = FUN_0df60a();
  *(short *)(uint3)(extraout_r3 + 2) = (short)((uint)uVar1 >> 0x10);
  *(short *)(uint3)extraout_r3 = (short)uVar1;
  return;
}


/* ---- disassembly ----
0df4d6  mov r3,r4
0df4d8  mov r5,[r4+#0x2]
0df4dc  mov r4,[r4]
0df4de  calls 0x0df60a
0df4e2  mov [r3+#0x2],r5
0df4e6  mov [r3],r4
0df4e8  rets
*/
