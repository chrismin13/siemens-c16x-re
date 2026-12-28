// FUN_0b9358 @ 0b9358  (34 bytes)

void FUN_0b9358(void)

{
  short sVar1;
  
  sVar1 = DAT_00cdac;
  if (sVar1 == (short)&DAT_00cb7e) {
    Ram00cc3c = 0xc2de;
  }
  if (sVar1 == (short)&DAT_00cc94) {
    Ram00cd52 = 0xc2fe;
  }
  return;
}


/* ---- disassembly ----
0b9358  mov r12,0xcdac
0b935c  cmp r12,#0xcb7e
0b9360  jmpr cc_NE,0x0b936a
0b9362  mov r4,#0xc2de
0b9366  mov [r12+#0xbe],r4
0b936a  LAB_0b936a: cmp r12,#0xcc94
0b936e  jmpr cc_NE,0x0b9378
0b9370  mov r4,#0xc2fe
0b9374  mov [r12+#0xbe],r4
0b9378  LAB_0b9378: rets
*/
