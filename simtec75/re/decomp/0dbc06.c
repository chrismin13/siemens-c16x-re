// ign_cyl_angle_init @ 0dbc06  (66 bytes)

/* per-cylinder angles = cal 0x701CC, efficiencies 0x8000, FD82.13 = (cal 0x70492 != 0) */

void ign_cyl_angle_init(void)

{
  bool bVar1;
  ushort uVar2;
  
  v_ign_cyl4_idx2 = c_ign_angle_init;
  v_ign_cyl3_idx1 = c_ign_angle_init;
  v_ign_cyl1 = c_ign_angle_init;
  v_ign_cyl2_idx3 = c_ign_angle_init;
  uVar2 = 0;
  do {
    (&DAT_00cd2e)[uVar2] = ~c_ign_angle_init;
    bVar1 = (short)uVar2 < 3;
    uVar2 = uVar2 + 1;
  } while (bVar1);
  v_ign_eff_air = 0x8000;
  v_ign_eff_retlim = 0x8000;
  v_ign_eff_base = 0x8000;
  v_ign_eff_final = 0x8000;
  DAT_00fd82 = DAT_00fd82 & 0xdfff | ((PSW & 8) >> 3 ^ 1) << 0xd;
  return;
}


/* ---- disassembly ----
0dbc06  movb RL1,0x1cc
0dbc0a  movb 0xcc26,RL1
0dbc0e  movb 0xcc25,RL1
0dbc12  movb 0xcc24,RL1
0dbc16  movb 0xcc2d,RL1
0dbc1a  mov r12,#0x0
0dbc1c  LAB_0dbc1c: movb RL1,0x1cc
0dbc20  cplb RL1
0dbc22  movb [r12+#0xcd2e],RL1
0dbc26  cmpi1 r12,#0x3
0dbc28  jmpr cc_SLT,0x0dbc1c
0dbc2a  mov r12,#0x8000
0dbc2e  mov 0xe76a,r12
0dbc32  mov 0xe768,r12
0dbc36  mov 0xe766,r12
0dbc3a  mov 0xe764,r12
0dbc3e  movb RL1,0x492
0dbc42  bmovn 0xfd82.0xd,0xff10.0x3
0dbc46  rets
*/
