// sens_oil_lvl_init @ 0c3f88  (44 bytes)

/* init dynamic oil-level post-start delay 0xCA7C (step map 0x91DC2, all 0) and 1 s timer 0xF67C;
   optional timer 0xF660 from 70315 (0) */

void sens_oil_lvl_init(void)

{
  v_air_flags = v_air_flags & 0xfffe;
  v_oil_lvl_delay = lib_step1d_u8_x8(0x9dc2,v_ect_start_copy);
  DAT_00f67c = 1;
  if (((DAT_00fd74 & 0x2000) != 0) && (c_oil_lvl_init_tmr != 0)) {
    v_lam_oil_flags = v_lam_oil_flags | 0x8000;
    DAT_00f660 = (ushort)c_oil_lvl_init_tmr;
  }
  return;
}


/* ---- disassembly ----
0c3f88  bclr 0xfd54.0x0
0c3f8a  mov r12,#0x9dc2
0c3f8e  movbz r13,0xcb32
0c3f92  calls 0x0a3fdc
0c3f96  movb 0xca7c,RL4
0c3f9a  mov r12,#0x1
0c3f9c  mov 0xf67c,r12
0c3fa0  jnb 0xfd74.0xd,0x0c3fb2
0c3fa4  movb RL1,0x315
0c3fa8  jmpr cc_EQ,0x0c3fb2
0c3faa  bset 0xfd52.0xf
0c3fac  movbz r13,RL1
0c3fae  mov 0xf660,r13
0c3fb2  LAB_0c3fb2: rets
*/
