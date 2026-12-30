// cam_hold_adapt_zero_all @ 0b9498  (30 bytes)

/* Zeroes both 16-word cam hold-duty adaptation tables 0xC2DE and 0xC2FE */

void cam_hold_adapt_zero_all(void)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    (&v_cam_in_hold_adapt)[bVar1] = 0;
    (&v_cam_ex_hold_adapt)[bVar1] = 0;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 0x10);
  return;
}


/* ---- disassembly ----
0b9498  mov [-r0],r6
0b949a  movb RL6,#0x0
0b949c  LAB_0b949c: mov r4,#0x0
0b949e  movbz r12,RL6
0b94a0  shl r12,#0x1
0b94a2  mov [r12+#0xc2de],r4
0b94a6  mov [r12+#0xc2fe],r4
0b94aa  addb RL6,#0x1
0b94ac  cmpb RL6,#0x10
0b94b0  jmpr cc_C,0x0b949c
0b94b2  mov r6,[r0+]
0b94b4  rets
*/
