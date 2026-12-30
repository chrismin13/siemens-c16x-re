// kwp_lid_hist_read @ 0a2426  (58 bytes)

/* KWP $21 LID 0x90..0x99 & 0x9D handler (table 0x913B8): delegates to diag_hist_lid_read_wrap
   (09f31c) and sets response length 0xC10E */

void kwp_lid_hist_read(void)

{
  short sVar1;
  char cVar2;
  byte local_4 [2];
  
  sVar1 = v_kwp_buf_ptr;
  cVar2 = diag_hist_lid_read_wrap
                    (*(undefined1 *)((uint3)(sVar1 + 1U & 0x3fff) + 0xf0000),0x86,local_4,0xc172);
  v_kwp_tx_len = local_4[0] + 2;
  if (cVar2 == '\x02') {
    v_kwp_nrc = 0x22;
  }
  return;
}


/* ---- disassembly ----
0a2426  mov [-r0],r6
0a2428  sub r0,#0x2
0a242a  mov r4,0xc0f6
0a242e  movb RL5,[r4+#0x1]
0a2432  movbz r12,RL5
0a2434  mov r13,#0x86
0a2438  mov r14,r0
0a243a  mov r15,#0xc172
0a243e  calls 0x09f31c
0a2442  movb RL6,RL4
0a2444  movb RL4,[r0]
0a2446  movbz r4,RL4
0a2448  add r4,#0x2
0a244a  mov 0xc10e,r4
0a244e  cmpb RL6,#0x2
0a2450  jmpr cc_NE,0x0a245a
0a2452  movb RL4,#0x22
0a2456  movb 0xc061,RL4
0a245a  LAB_0a245a: add r0,#0x2
0a245c  mov r6,[r0+]
0a245e  rets
*/
