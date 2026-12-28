// can_rx_init_a @ 0b0c06  (122 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Values the engine ECU assumes without gearbox messages (0x150, 0x382, 0x518): torque limits
   0xD136/0xD138/0xD13E = 0x7FFF (none), torque increases 0xD13A/0xD13C = 0, input shaft speed
   0xD134 = 0, gear 0xC77F and 0xC780/0xC781 = 0, gearbox temperature 0xC77D = 20 (-20 °C), all
   request flags in 0xFD2E/0xFD30 off; 0xC1FF = 0xFF if the gearbox was lost, else 0 (0b0c06). Runs
   at boot (0aff14) and while the gearbox message counts as lost (0b2322). On this manual car these
   values always apply */

void can_rx_init_a(void)

{
  DAT_00d146 = 0x3ff;
  DAT_00d136 = 0x7fff;
  DAT_00d138 = 0x7fff;
  DAT_00d13e = 0x7fff;
  DAT_00d13a = 0;
  DAT_00d13c = 0;
  DAT_00d134 = 0;
  DAT_00c782 = 0;
  DAT_00d144 = 0;
  DAT_00d142 = 0;
  if ((v_flt_active_50 & 0x10) == 0) {
    DAT_00c1ff = 0;
  }
  else {
    DAT_00c1ff = 0xff;
  }
  v_can_tcu_temp = 0x14;
  v_can_tcu_gear = 0;
  DAT_00c780 = 0;
  DAT_00fd2e = DAT_00fd2e & 0xc07f;
  DAT_00fd30 = DAT_00fd30 & 0xf003;
  v_tcu_382_b3 = 0;
  _DAT_00d140 = 0;
  return;
}


/* ---- disassembly ----
0b0c06  bclr 0xfd30.0xa
0b0c08  bclr 0xfd30.0x9
0b0c0a  mov r12,#0x3ff
0b0c0e  mov 0xd146,r12
0b0c12  bclr 0xfd2e.0x9
0b0c14  bclr 0xfd2e.0xa
0b0c16  bclr 0xfd2e.0xb
0b0c18  bclr 0xfd2e.0xc
0b0c1a  bclr 0xfd2e.0x7
0b0c1c  mov r13,#0x7fff
0b0c20  mov 0xd136,r13
0b0c24  mov 0xd138,r13
0b0c28  caseD_22: mov 0xd13e,r13
0b0c2c  mov 0xd13a,0xff1c
0b0c30  mov 0xd13c,0xff1c
0b0c34  mov 0xd134,0xff1c
0b0c38  movb 0xc782,0xff1c
0b0c3c  mov 0xd144,0xff1c
0b0c40  mov 0xd142,0xff1c
0b0c44  jnb 0xfda8.0x4,0x0b0c4e
0b0c48  movb 0xc1ff,0xff1e
0b0c4c  jmpr cc_UC,0x0b0c52
0b0c4e  LAB_0b0c4e: movb 0xc1ff,0xff1c
0b0c52  LAB_0b0c52: bclr 0xfd2e.0x8
0b0c54  movb RL1,#0x14
0b0c58  movb 0xc77d,RL1
0b0c5c  bclr 0xfd30.0x5
0b0c5e  movb 0xc77f,0xff1c
0b0c62  bclr 0xfd30.0x4
0b0c64  movb 0xc780,0xff1c
0b0c68  bclr 0xfd30.0x2
0b0c6a  bclr 0xfd30.0x3
0b0c6c  bclr 0xfd2e.0xd
0b0c6e  bclr 0xfd30.0x6
0b0c70  bclr 0xfd30.0x7
0b0c72  bclr 0xfd30.0x8
0b0c74  bclr 0xfd30.0xb
0b0c76  movb 0xc781,0xff1c
0b0c7a  mov 0xd140,0xff1c
0b0c7e  rets
*/
