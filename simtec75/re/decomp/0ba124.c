// ign_opt_sum @ 0ba124  (56 bytes)

/* 0xC919 = CC33 + C1B5 + CC3F(0) + C91A, clamp 0..255 */

void ign_opt_sum(void)

{
  short sVar1;
  
  if ((v_tq_ctrl_flags & 2) != 0) {
    sVar1 = (ushort)v_ign_map_blend + (short)v_ign_corr_cool + (short)DAT_00cc3f +
            (short)v_ign_flap_corr_opt;
    if (sVar1 < 0x100) {
      if (sVar1 < 0) {
        sVar1 = 0;
      }
    }
    else {
      sVar1 = 0xff;
    }
    v_ign_opt = (undefined1)sVar1;
  }
  return;
}


/* ---- disassembly ----
0ba124  jnb 0xfd6c.0x1,0x0ba15a
0ba128  movbz r12,0xcc33
0ba12c  movbs r13,0xc1b5
0ba130  add r12,r13
0ba132  movbs r13,0xcc3f
0ba136  add r12,r13
0ba138  movbs r13,0xc91a
0ba13c  add r12,r13
0ba13e  cmp r12,#0xff
0ba142  jmpr cc_SLE,0x0ba14a
0ba144  mov r13,#0xff
0ba148  jmpr cc_UC,0x0ba154
0ba14a  LAB_0ba14a: cmp r12,#0x0
0ba14c  jmpr cc_SGE,0x0ba152
0ba14e  mov r13,#0x0
0ba150  jmpr cc_UC,0x0ba154
0ba152  LAB_0ba152: mov r13,r12
0ba154  LAB_0ba154: mov r1,r13
0ba156  movb 0xc919,RL1
0ba15a  LAB_0ba15a: rets
*/
