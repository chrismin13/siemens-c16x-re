// diag_ae_idle_rpm @ 0b963c  (48 bytes)

/* $AE CPID 0x30: idle speed device control, 0xD35A = 0xC73A (< 0x5E, rpm/16) and FD4A.0;
   idle_target_rpm then uses 0xD35A*16 as target; control 0 ends it */

void diag_ae_idle_rpm(void)

{
  if (DAT_00c736 == '\a') {
    if (DAT_00c73a < 0x5e) {
      v_idle_rpm_devctl = (ushort)DAT_00c73a;
      v_diag_ign_flags = v_diag_ign_flags | 1;
      return;
    }
  }
  else if (DAT_00c736 == '\0') {
    v_diag_ign_flags = v_diag_ign_flags & 0xfffe;
    return;
  }
  v_diag_nrc = 0x31;
  return;
}


/* ---- disassembly ----
0b963c  movb RL1,0xc736
0b9640  cmpb RL1,#0x7
0b9642  jmpr cc_NE,0x0b9658
0b9644  movb RL2,0xc73a
0b9648  cmpb RL2,#0x5d
0b964c  jmpr cc_UGT,0x0b9662
0b964e  movbz r12,RL2
0b9650  mov 0xd35a,r12
0b9654  bset 0xfd4a.0x0
0b9656  rets
0b9658  LAB_0b9658: movb RL1,0xc736
0b965c  jmpr cc_NE,0x0b9662
0b965e  bclr 0xfd4a.0x0
0b9660  rets
0b9662  LAB_0b9662: movb RL1,#0x31
0b9666  movb 0xf435,RL1
0b966a  rets
*/
