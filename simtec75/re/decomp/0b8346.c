// nvm_prog_counter_dec @ 0b8346  (12 bytes)

/* at every ignition-off: counts 0xC8A1 down by one. Only matters on an ECU not yet secured (see
   v_prog_counter); 0 otherwise */

void nvm_prog_counter_dec(void)

{
  if (v_prog_counter != '\0') {
    v_prog_counter = v_prog_counter + -1;
  }
  return;
}


/* ---- disassembly ----
0b8346  movb RL1,0xc8a1
0b834a  jmpr cc_EQ,0x0b8350
0b834c  addb 0xc8a1,0xff1e
0b8350  LAB_0b8350: rets
*/
