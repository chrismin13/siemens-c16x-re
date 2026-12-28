// FUN_0b94b6 @ 0b94b6  (14 bytes)

void FUN_0b94b6(ushort param_1)

{
  short sVar1;
  
  sVar1 = DAT_00cdac;
  *(undefined1 *)(uint3)(sVar1 + 0xce) = *(undefined1 *)(uint3)*(ushort *)(uint3)param_1;
  return;
}


/* ---- disassembly ----
0b94b6  mov r13,0xcdac
0b94ba  mov r4,[r12]
0b94bc  movb RL5,[r4]
0b94be  movb [r13+#0xce],RL5
0b94c2  rets
*/
