// imm_diag_clear_immo_dtcs @ 0b1e20  (92 bytes)

/* immobiliser: $AE CPID 0x7F target. Only if a code is stored (0xCCF2.0, 0x0b1e24) and boot word
   0x3D22 == 0xA8A8 (physical page 0, extp #0, 0x0b1e28): set 0xCC9F = 0xCC and 0xCC80 = 0xFF, clear
   immobiliser-active 0xFD34.10, clear 0xCCF2, and clear DTC ids 0x4A/0x4C/0x4D/0x4E/0x4F
   (P1611/P1613-P1616) via obd_dtc_clear (0b75cc). Else NRC 0x31 (0xF435). Also called from
   nvm_load_imm on a vote failure (0dcfb4) */

void imm_diag_clear_immo_dtcs(void)

{
  if (((DAT_00ccf2 & 1) != 0) && (DAT_003d22 == -0x5758)) {
    v_imm_state = 0xcc;
    DAT_00cc80 = 0xff;
    DAT_00fd34 = DAT_00fd34 & 0xfbff;
    DAT_00ccf2 = 0;
    obd_dtc_clear(0x4a);
    obd_dtc_clear(0x4c);
    obd_dtc_clear(0x4d);
    obd_dtc_clear(0x4e);
    obd_dtc_clear(0x4f);
    return;
  }
  v_diag_nrc = 0x31;
  return;
}


/* ---- disassembly ----
0b1e20  mov r12,0xccf2
0b1e24  jnb r12.0x0,0x0b1e72
0b1e28  extp 0x0, #0x1
0b1e2c  mov r13,0x3d22
0b1e30  cmp r13,#0xa8a8
0b1e34  jmpr cc_NE,0x0b1e72
0b1e36  movb RL1,#0xcc
0b1e3a  movb 0xcc9f,RL1
0b1e3e  movb 0xcc80,0xff1e
0b1e42  bclr 0xfd34.0xa
0b1e44  mov 0xccf2,0xff1c
0b1e48  mov r12,#0x4a
0b1e4c  calls 0x0b75cc
0b1e50  mov r12,#0x4c
0b1e54  calls 0x0b75cc
0b1e58  mov r12,#0x4d
0b1e5c  calls 0x0b75cc
0b1e60  mov r12,#0x4e
0b1e64  calls 0x0b75cc
0b1e68  mov r12,#0x4f
0b1e6c  calls 0x0b75cc
0b1e70  rets
0b1e72  LAB_0b1e72: movb RL1,#0x31
0b1e76  movb 0xf435,RL1
0b1e7a  rets
*/
