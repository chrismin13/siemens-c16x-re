// imm_diag_enable_learn @ 0b1e7c  (40 bytes)

/* immobiliser: $AE CPID 0x6F target. Only if boot word 0x3D22 == 0xA8A8 (extp #0, 0x0b1e7c): set
   0xCC9F = 0x32, 0xCC80 = 0xFF and immobiliser-active 0xFD34.10 (0x0b1e96). Else NRC 0x31.
   Production ECUs have 0x3D22 = 0 so this is refused (see 16_immobiliser.md §4) */

void imm_diag_enable_learn(void)

{
  if (DAT_003d22 != -0x5758) {
    v_diag_nrc = 0x31;
    return;
  }
  v_imm_state = 0x32;
  DAT_00cc80 = 0xff;
  DAT_00fd34 = DAT_00fd34 | 0x400;
  return;
}


/* ---- disassembly ----
0b1e7c  extp 0x0, #0x1
0b1e80  mov r12,0x3d22
0b1e84  cmp r12,#0xa8a8
0b1e88  jmpr cc_NE,0x0b1e9a
0b1e8a  movb RL1,#0x32
0b1e8e  movb 0xcc9f,RL1
0b1e92  movb 0xcc80,0xff1e
0b1e96  bset 0xfd34.0xa
0b1e98  rets
0b1e9a  LAB_0b1e9a: movb RL1,#0x31
0b1e9e  movb 0xf435,RL1
0b1ea2  rets
*/
