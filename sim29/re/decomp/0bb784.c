// FUN_0bb784 @ 0bb784  (38 bytes)

void FUN_0bb784(void)

{
  short sVar1;
  
  sVar1 = DAT_00cdac;
  if (sVar1 == (short)&DAT_00cb7e) {
    Ram00cc5c = 0xc326;
  }
  sVar1 = DAT_00cdac;
  if (sVar1 == (short)&DAT_00cc94) {
    Ram00cd72 = 0xc328;
  }
  return;
}


/* ---- disassembly ----
0bb784  mov r4,0xcdac
0bb788  cmp r4,#0xcb7e
0bb78c  jmpr cc_NE,0x0bb796
0bb78e  mov r5,#0xc326
0bb792  mov [r4+#0xde],r5
0bb796  LAB_0bb796: mov r4,0xcdac
0bb79a  cmp r4,#0xcc94
0bb79e  jmpr cc_NE,0x0bb7a8
0bb7a0  mov r5,#0xc328
0bb7a4  mov [r4+#0xde],r5
0bb7a8  LAB_0bb7a8: rets
*/
