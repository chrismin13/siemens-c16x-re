// mon_tq_actual_init @ 09619a  (22 bytes)

/* clears actual torque 0xE350 (~0xE351) (S75 0a7534) */

void mon_tq_actual_init(void)

{
  char cVar1;
  ushort uVar2;
  
  v_mon_tq_actual = 0;
  v_mon_tq_actual_cpl = 0xff;
  cVar1 = v_mon_tq_actual;
  if (cVar1 != '\0') {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
09619a  movb 0xe350,0xff1c
09619e  movb 0xe351,0xff1e
0961a2  movb RL4,0xe350
0961a6  cmpb RL4,#0x0
0961a8  jmpr cc_EQ,0x0961ae
0961aa  bset 0xfd9a.0x7
0961ac  bclr 0xfdf0.0xe
0961ae  LAB_0961ae: rets
*/
