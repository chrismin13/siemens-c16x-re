// ac_relay_set @ 0aefc6  (48 bytes)

/* A/C relay output 0xFD9A.0 / smart-driver 0xFDD0/FDD2.13; auto-trans delay 0xC745 = 0x7030E (255)
    */

void ac_relay_set(ushort param_1)

{
  if ((v_trans_mode == '\x02') && (param_1 != (v_ac_flags & 1))) {
    DAT_00c745 = c_ac_report_delay_ezt;
  }
  if (param_1 != 0) {
    DAT_00fdd2 = DAT_00fdd2 | 0x2000;
    v_odrvB_out = v_odrvB_out | 0x2000;
    v_ac_flags = v_ac_flags | 1;
    return;
  }
  DAT_00fdd2 = DAT_00fdd2 & 0xdfff;
  v_odrvB_out = v_odrvB_out & 0xdfff;
  v_ac_flags = v_ac_flags & 0xfffe;
  DAT_00fd2a = DAT_00fd2a & 0xffdf;
  return;
}


/* ---- disassembly ----
0aefc6  movb RL1,0xcbba
0aefca  cmpb RL1,#0x2
0aefcc  jmpr cc_NE,0x0aefe0
0aefce  mov r13,#0x0
0aefd0  bmov r13.0x0,0xfd9a.0x0
0aefd4  cmp r12,r13
0aefd6  jmpr cc_EQ,0x0aefe0
0aefd8  movb RL2,0x30e
0aefdc  movb 0xc745,RL2
0aefe0  LAB_0aefe0: cmp r12,#0x0
0aefe2  jmpr cc_EQ,0x0aefec
0aefe4  bset 0xfdd2.0xd
0aefe6  bset 0xfdd0.0xd
0aefe8  bset 0xfd9a.0x0
0aefea  rets
0aefec  LAB_0aefec: bclr 0xfdd2.0xd
0aefee  bclr 0xfdd0.0xd
0aeff0  bclr 0xfd9a.0x0
0aeff2  bclr 0xfd2a.0x5
0aeff4  rets
*/
