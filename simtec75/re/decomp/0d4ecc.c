// fuel_pump_off @ 0d4ecc  (40 bytes)

/* FUEL PUMP OFF: sets the off-request bit 0 of 0xCBD2, 0xFDE8.14 = 0, P7.6 low. Also 100 ms soft
   timer 11 (0xF63A) callback: 0.2 s after the last crank pulse with no sync */

void fuel_pump_off(void)

{
  v_pump_off_req = v_pump_off_req | 1;
  fuel_pump_changed(v_pump_off_req);
  if (v_pump_off_req == 0) {
    v_out_cmd_flags = v_out_cmd_flags | 0x4000;
    if ((DAT_00fde0 & 1) == 0) {
      P7 = P7 | 0x40;
      return;
    }
  }
  else {
    v_out_cmd_flags = v_out_cmd_flags & 0xbfff;
    if ((DAT_00fde0 & 1) == 0) {
      P7 = P7 & 0xffbf;
    }
  }
  return;
}


/* ---- disassembly ----
0d4ecc  movb RL1,#0x1
0d4ece  orb 0xcbd2,RL1
0d4ed2  movbz r12,0xcbd2
0d4ed6  calls 0x0d5380
0d4eda  movb RL1,0xcbd2
0d4ede  jmpr cc_NE,0x0d4eea
0d4ee0  bset 0xfde8.0xe
0d4ee2  jb 0xfde0.0x0,0x0d4ef2
0d4ee6  bset 0xffd0.0x6
0d4ee8  rets
0d4eea  LAB_0d4eea: bclr 0xfde8.0xe
0d4eec  jb 0xfde0.0x0,0x0d4ef2
0d4ef0  bclr 0xffd0.0x6
0d4ef2  LAB_0d4ef2: rets
*/
