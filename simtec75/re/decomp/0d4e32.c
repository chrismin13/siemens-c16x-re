// fuel_pump_on @ 0d4e32  (42 bytes)

/* FUEL PUMP ON: clears the off-request bit 0 of 0xCBD2; with none left 0xFDE8.14 = 1 and P7.6 high
   (pump relay, the pin and bit P0230 0da6cc tests) */

void fuel_pump_on(void)

{
  v_pump_off_req = v_pump_off_req & 0xfe;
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
0d4e32  movb RL1,#0xfe
0d4e36  andb 0xcbd2,RL1
0d4e3a  movbz r12,0xcbd2
0d4e3e  calls 0x0d5380
0d4e42  movb RL1,0xcbd2
0d4e46  jmpr cc_NE,0x0d4e52
0d4e48  bset 0xfde8.0xe
0d4e4a  jb 0xfde0.0x0,0x0d4e5a
0d4e4e  bset 0xffd0.0x6
0d4e50  rets
0d4e52  LAB_0d4e52: bclr 0xfde8.0xe
0d4e54  jb 0xfde0.0x0,0x0d4e5a
0d4e58  bclr 0xffd0.0x6
0d4e5a  LAB_0d4e5a: rets
*/
