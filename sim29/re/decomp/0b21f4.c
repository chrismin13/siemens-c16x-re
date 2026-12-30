// obd_warmup_cnt_inc @ 0b21f4  (22 bytes)

/* Increment saturating u8 OBD warmup-cycle counter 0xC3E8 (max 255) and call 0x0B15A0 */

void obd_warmup_cnt_inc(void)

{
  char cVar1;
  
  cVar1 = v_obd_warmup_cycles;
  if (cVar1 != -1) {
    v_obd_warmup_cycles = cVar1 + '\x01';
  }
  obd_hook_stub_0b15a0();
  return;
}


/* ---- disassembly ----
0b21f4  movb RL4,0xc3e8
0b21f8  cmpb RL4,#0xff
0b21fc  jmpr cc_NC,0x0b2204
0b21fe  addb RL4,#0x1
0b2200  movb 0xc3e8,RL4
0b2204  LAB_0b2204: calls 0x0b15a0
0b2208  rets
*/
