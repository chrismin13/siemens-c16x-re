// io_p8_2_rpm_switch @ 0d54ba  (26 bytes)

/* Pulls pin P8.2 low (FDE8.2 = 1) while the ignition is on (FD8A.11) and rpm/32 is at least cal
   0x7024E; that is 0 in stock, so simply while the ignition is on, engine running or not. Otherwise
   the pin is high. Called by task 0d5170 and nothing else drives the pin; unknown: what hangs on
   P8.2. The spare ECU board (trace from the pin to the connector) would settle it */

void io_p8_2_rpm_switch(void)

{
  if (((v_pwr_flags & 0x800) != 0) && (c_io_p8_2_rpm <= v_rpm32)) {
    v_out_cmd_flags = v_out_cmd_flags | 4;
    P8 = P8 & 0xfffb;
    return;
  }
  v_out_cmd_flags = v_out_cmd_flags & 0xfffb;
  P8 = P8 | 4;
  return;
}


/* ---- disassembly ----
0d54ba  jnb 0xfd8a.0xb,0x0d54ce
0d54be  movb RL1,0xcada
0d54c2  cmpb RL1,0x24e
0d54c6  jmpr cc_C,0x0d54ce
0d54c8  bset 0xfde8.0x2
0d54ca  bclr 0xffd4.0x2
0d54cc  rets
0d54ce  LAB_0d54ce: bclr 0xfde8.0x2
0d54d0  bset 0xffd4.0x2
0d54d2  rets
*/
