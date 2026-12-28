// FUN_0a2eda @ 0a2eda  (18 bytes)

byte FUN_0a2eda(void)

{
  byte bVar1;
  
  bVar1 = DAT_00e248;
  return bVar1 & 0x1f;
}


/* ---- disassembly ----
0a2eda  mov [-r0],r6
0a2edc  movb RL6,0xe248
0a2ee0  movbz r12,RL6
0a2ee2  and r12,#0x1f
0a2ee6  mov r4,r12
0a2ee8  mov r6,[r0+]
0a2eea  rets
*/
