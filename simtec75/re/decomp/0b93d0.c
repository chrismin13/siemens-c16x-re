// diag_ae_cam_test @ 0b93d0  (206 bytes)

/* Tester $AE cam adjuster tests. CPID 18 runs the active check of the two oil valves (FD4A.2,
   0bf610); CPID 28 sets the intake and exhaust cam targets by hand (C8FE, C8FF, FD4A.3, used in
   0c12be). They exclude each other and need cam state D3EA = 2, otherwise NRC 22. Both need factory
   test mode (FDBE.6), so refused on this car. Stores nothing */

void diag_ae_cam_test(void)

{
  if (v_cam_ctrl_state == 2) {
    if (DAT_00c737 == '\x18') {
      if ((v_diag_ign_flags & 8) == 0) {
        if (DAT_00c736 == '\a') {
          DAT_00d352 = DAT_00d352 & ~DAT_00d0f6;
          DAT_00d354 = DAT_00d354 & ~DAT_00d0f8;
          if (DAT_00c73a == -1) {
            DAT_00d34e = DAT_00d34e | DAT_00d0f6;
            DAT_00d350 = DAT_00d350 | DAT_00d0f8;
            v_diag_ign_flags = v_diag_ign_flags | 4;
            return;
          }
          if (DAT_00c73a == '\0') {
            DAT_00d34e = DAT_00d34e & ~DAT_00d0f6;
            DAT_00d350 = DAT_00d350 & ~DAT_00d0f8;
            goto LAB_0b9440;
          }
        }
        else if (DAT_00c736 == '\0') {
          DAT_00d34a = DAT_00d34a & ~DAT_00d0f6;
          DAT_00d34c = DAT_00d34c & ~DAT_00d0f8;
LAB_0b9440:
          v_diag_ign_flags = v_diag_ign_flags & 0xfffb;
          return;
        }
LAB_0b9486:
        v_diag_nrc = 0x31;
        diag_devctl_stop_all();
        return;
      }
    }
    else if ((v_diag_ign_flags & 4) == 0) {
      if (DAT_00c736 == '\a') {
        DAT_00d34a = DAT_00d34a & ~DAT_00d0f6;
        DAT_00d34c = DAT_00d34c & ~DAT_00d0f8;
        v_diag_ign_flags = v_diag_ign_flags | 8;
        DAT_00c8fe = DAT_00c73a;
        DAT_00c8ff = DAT_00c73b;
        return;
      }
      if (DAT_00c736 == '\0') {
        DAT_00d352 = DAT_00d352 & ~DAT_00d0f6;
        DAT_00d354 = DAT_00d354 & ~DAT_00d0f8;
        v_diag_ign_flags = v_diag_ign_flags & 0xfff7;
        return;
      }
      goto LAB_0b9486;
    }
  }
  v_diag_nrc = 0x22;
  return;
}


/* ---- disassembly ----
0b93d0  mov r12,0xd0f6
0b93d4  mov r13,0xd0f8
0b93d8  mov r14,0xd3ea
0b93dc  cmp r14,#0x2
0b93de  jmpa cc_NE,0x0b9494
0b93e2  movb RL1,0xc737
0b93e6  cmpb RL1,#0x18
0b93ea  jmpr cc_NE,0x0b9444
0b93ec  jb 0xfd4a.0x3,0x0b9494
0b93f0  movb RL2,0xc736
0b93f4  cmpb RL2,#0x7
0b93f6  jmpr cc_NE,0x0b942e
0b93f8  mov r14,r12
0b93fa  mov r15,r13
0b93fc  cpl r14
0b93fe  cpl r15
0b9400  and 0xd352,r14
0b9404  and 0xd354,r15
0b9408  movb RL3,0xc73a
0b940c  cmpb RL3,#0xff
0b9410  jmpr cc_NE,0x0b941e
0b9412  or 0xd34e,r12
0b9416  or 0xd350,r13
0b941a  bset 0xfd4a.0x2
0b941c  rets
0b941e  LAB_0b941e: movb RL1,0xc73a
0b9422  jmpr cc_NE,0x0b9486
0b9424  and 0xd34e,r14
0b9428  and 0xd350,r15
0b942c  jmpr cc_UC,0x0b9440
0b942e  LAB_0b942e: movb RL1,0xc736
0b9432  jmpr cc_NE,0x0b9486
0b9434  cpl r12
0b9436  cpl r13
0b9438  and 0xd34a,r12
0b943c  and 0xd34c,r13
0b9440  LAB_0b9440: bclr 0xfd4a.0x2
0b9442  rets
0b9444  LAB_0b9444: jb 0xfd4a.0x2,0x0b9494
0b9448  movb RL1,0xc736
0b944c  cmpb RL1,#0x7
0b944e  jmpr cc_NE,0x0b9470
0b9450  cpl r12
0b9452  cpl r13
0b9454  and 0xd34a,r12
0b9458  and 0xd34c,r13
0b945c  bset 0xfd4a.0x3
0b945e  movb RL2,0xc73a
0b9462  movb 0xc8fe,RL2
0b9466  movb RL3,0xc73b
0b946a  movb 0xc8ff,RL3
0b946e  rets
0b9470  LAB_0b9470: movb RL1,0xc736
0b9474  jmpr cc_NE,0x0b9486
0b9476  cpl r12
0b9478  cpl r13
0b947a  and 0xd352,r12
0b947e  and 0xd354,r13
0b9482  bclr 0xfd4a.0x3
0b9484  rets
0b9486  LAB_0b9486: movb RL1,#0x31
0b948a  movb 0xf435,RL1
0b948e  calls 0x0b908a
0b9492  rets
0b9494  LAB_0b9494: movb RL1,#0x22
0b9498  movb 0xf435,RL1
0b949c  rets
*/
