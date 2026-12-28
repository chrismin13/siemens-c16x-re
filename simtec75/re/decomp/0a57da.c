// mon_coolant_init @ 0a57da  (48 bytes)

/* WARNING: Removing unreachable block (ram,0x0a57f0) */
/* WARNING: Removing unreachable block (ram,0x0a5804) */
/* init: 0xC1F1 = 0xCB55 (complement 0xC1F3), timer 0xC1F2/0xC1F4 = 0 */

void mon_coolant_init(void)

{
  v_mon_coolant = v_ect;
  DAT_00c1f3 = ~v_ect;
  v_mon_coolant_tmr = 0;
  DAT_00c1f4 = 0xff;
  return;
}


/* ---- disassembly ----
0a57da  movb RL1,0xcb55
0a57de  movb 0xc1f1,RL1
0a57e2  movb RL2,RL1
0a57e4  cplb RL2
0a57e6  movb 0xc1f3,RL2
0a57ea  cmpb RL1,0xc1f1
0a57ee  jmpr cc_EQ,0x0a57f4
0a57f0  bset 0xfd94.0x7
0a57f2  bclr 0xfdfe.0xb
0a57f4  LAB_0a57f4: movb 0xc1f2,0xff1c
0a57f8  movb 0xc1f4,0xff1e
0a57fc  movb RL1,0xc1f2
0a5800  cmpb RL1,#0x0
0a5802  jmpr cc_EQ,0x0a5808
0a5804  bset 0xfd94.0x7
0a5806  bclr 0xfdfe.0xb
0a5808  LAB_0a5808: rets
*/
