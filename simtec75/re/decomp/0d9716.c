// diag_a9_push_end @ 0d9716  (120 bytes)

/* Puts a frame 8F followed by 7 zeros into the send ring at D0D3 (4 places of 8 bytes, write place
   D0D1), which ends the "report changes" mode of $A9 8F, and clears FD7E.8 and FD46.13 */

void diag_a9_push_end(void)

{
  if (DAT_00d0d1 == 4) {
    DAT_00d0d1 = 0;
  }
  v_eng_flags3 = v_eng_flags3 & 0xfeff;
  DAT_00fd46 = DAT_00fd46 & 0xdfff;
  (&v_dpid_ring)[(uint3)DAT_00d0d1 * 8] = 0x8f;
  (&DAT_00d0d4)[(uint3)DAT_00d0d1 * 8] = 0;
  (&DAT_00d0d5)[(uint3)DAT_00d0d1 * 8] = 0;
  (&DAT_00d0d6)[(uint3)DAT_00d0d1 * 8] = 0;
  *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d7) = 0;
  *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d8) = 0;
  *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d9) = 0;
  *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0da) = 0;
  DAT_00d0d1 = DAT_00d0d1 + 1;
  if (DAT_00d0d1 == '\x04') {
    DAT_00d0d1 = '\0';
  }
  return;
}


/* ---- disassembly ----
0d9716  movb RL1,0xd0d1
0d971a  cmpb RL1,#0x4
0d971c  jmpr cc_NE,0x0d9722
0d971e  movb 0xd0d1,0xff1c
0d9722  LAB_0d9722: bclr 0xfd7e.0x8
0d9724  bclr 0xfd46.0xd
0d9726  movb RL1,#0x8f
0d972a  movbz r12,0xd0d1
0d972e  shl r12,#0x3
0d9730  movb [r12+#0xd0d3],RL1
0d9734  movb RL2,#0x0
0d9736  movbz r12,0xd0d1
0d973a  shl r12,#0x3
0d973c  movb [r12+#0xd0d4],RL2
0d9740  movbz r12,0xd0d1
0d9744  shl r12,#0x3
0d9746  movb [r12+#0xd0d5],RL2
0d974a  movbz r12,0xd0d1
0d974e  shl r12,#0x3
0d9750  movb [r12+#0xd0d6],RL2
0d9754  movbz r12,0xd0d1
0d9758  shl r12,#0x3
0d975a  movb [r12+#0xd0d7],RL2
0d975e  movbz r12,0xd0d1
0d9762  shl r12,#0x3
0d9764  movb [r12+#0xd0d8],RL2
0d9768  movbz r12,0xd0d1
0d976c  shl r12,#0x3
0d976e  movb [r12+#0xd0d9],RL2
0d9772  movbz r12,0xd0d1
0d9776  shl r12,#0x3
0d9778  movb [r12+#0xd0da],RL2
0d977c  subb 0xd0d1,0xff1e
0d9780  movb RL3,0xd0d1
0d9784  cmpb RL3,#0x4
0d9786  jmpr cc_NE,0x0d978c
0d9788  movb 0xd0d1,0xff1c
0d978c  LAB_0d978c: rets
*/
