// sens_map_engoff_100ms @ 0c680a  (32 bytes)

/* 100 ms (task 0x89 0ce80c): counts engine-stopped ticks 0xCA8F (v_crk_flags.5==0) up to 0x70322 to
   enable key-on MAP plausibility check 0xFD58.0 */

void sens_map_engoff_100ms(void)

{
  if ((v_crk_flags & 0x20) == 0) {
    if (c_map_engoff_delay <= v_map_engoff_cnt) {
      v_misf_map_flags = v_misf_map_flags | 1;
      return;
    }
    v_map_engoff_cnt = v_map_engoff_cnt + 1;
  }
  else {
    v_map_engoff_cnt = '\0';
  }
  v_misf_map_flags = v_misf_map_flags & 0xfffe;
  return;
}


/* ---- disassembly ----
0c680a  jnb 0xfd8c.0x5,0x0c6814
0c680e  movb 0xca8f,0xff1c
0c6812  jmpr cc_UC,0x0c6822
0c6814  LAB_0c6814: movb RL1,0xca8f
0c6818  cmpb RL1,0x322
0c681c  jmpr cc_NC,0x0c6826
0c681e  subb 0xca8f,0xff1e
0c6822  LAB_0c6822: bclr 0xfd58.0x0
0c6824  rets
0c6826  LAB_0c6826: bset 0xfd58.0x0
0c6828  rets
*/
