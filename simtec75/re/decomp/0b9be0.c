// ign_adv_sum @ 0b9be0  (66 bytes)

/* 0xC906 = C91D + C1B4 + CC3E(0) + high byte of D36E - 0x80 + C91B */

void ign_adv_sum(void)

{
  short sVar1;
  
  if ((v_tq_ctrl_flags & 2) != 0) {
    sVar1 = (ushort)v_ign_base + (short)v_ign_corr_iat + (short)DAT_00cc3e +
            (ushort)v_ign_trans_factor._1_1_ + -0x80 + (short)v_ign_flap_corr;
    if (sVar1 < 0x100) {
      if (sVar1 < 0) {
        sVar1 = 0;
      }
    }
    else {
      sVar1 = 0xff;
    }
    v_ign_adv = (undefined1)sVar1;
  }
  return;
}


/* ---- disassembly ----
0b9be0  jnb 0xfd6c.0x1,0x0b9c20
0b9be4  movbz r12,0xc91d
0b9be8  movbs r13,0xc1b4
0b9bec  add r12,r13
0b9bee  movbs r13,0xcc3e
0b9bf2  add r12,r13
0b9bf4  movbz r13,0xd36f
0b9bf8  add r12,r13
0b9bfa  sub r12,#0x80
0b9bfe  movbs r13,0xc91b
0b9c02  add r12,r13
0b9c04  cmp r12,#0xff
0b9c08  jmpr cc_SLE,0x0b9c10
0b9c0a  mov r13,#0xff
0b9c0e  jmpr cc_UC,0x0b9c1a
0b9c10  LAB_0b9c10: cmp r12,#0x0
0b9c12  jmpr cc_SGE,0x0b9c18
0b9c14  mov r13,#0x0
0b9c16  jmpr cc_UC,0x0b9c1a
0b9c18  LAB_0b9c18: mov r13,r12
0b9c1a  LAB_0b9c1a: mov r1,r13
0b9c1c  movb 0xc906,RL1
0b9c20  LAB_0b9c20: rets
*/
