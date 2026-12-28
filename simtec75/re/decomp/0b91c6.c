// diag_ae_cpid15_08 @ 0b91c6  (190 bytes)

/* Tester $AE 15/08: cranks the engine with the starter. Needs engine stopped, brake pressed (both
   switches FD40.8/.9), car standing, no other start or throttle test (CE0C.1); an automatic must
   also be in P or N. A manual car like this one gets NO gear or clutch check: in gear it would
   jump. Checked again every 10 ms in 0ce35c, which stops the starter. 'Off' waits cal 702e5 (100 x
   10 ms) before the normal start control is free again. Stores nothing */

void diag_ae_cpid15_08(short param_1)

{
  if (DAT_00c736 == '\a') {
    if ((((((v_sys_mode & 2) != 0) || ((v_drv_flags & 0x200) == 0)) || ((v_drv_flags & 0x100) == 0))
        || (param_1 = DAT_00e696, DAT_00e696 != 0)) ||
       (((v_trans_mode != '\0' &&
         (((v_trans_mode != '\x01' && (v_trans_mode != '\x02')) ||
          ((v_can_tcu_gear != '\n' && (v_can_tcu_gear != '\t')))))) &&
        ((v_trans_mode != '\x03' || ((DAT_00c780 != '\n' && (DAT_00c780 != '\t')))))))) {
      diag_devctl_abort_e3(param_1);
      return;
    }
    DAT_00d34a = DAT_00d34a | DAT_00d0f6;
    DAT_00d34c = DAT_00d34c | DAT_00d0f8;
    if (DAT_00c73a == -1) {
      DAT_00d34e = DAT_00d34e | DAT_00d0f6;
      DAT_00d350 = DAT_00d350 | DAT_00d0f8;
      return;
    }
    if (DAT_00c73a == '\0') {
      DAT_00d34e = DAT_00d34e & ~DAT_00d0f6;
      DAT_00d350 = DAT_00d350 & ~DAT_00d0f8;
      return;
    }
  }
  else if (DAT_00c736 == '\0') {
    DAT_00d34a = DAT_00d34a & ~DAT_00d0f6;
    DAT_00d34c = DAT_00d34c & ~DAT_00d0f8;
    v_starter_aux_cnt = c_devctl_starter_clr_cnt;
    return;
  }
  v_diag_nrc = 0x31;
  diag_devctl_stop_all();
  return;
}


/* ---- disassembly ----
0b91c6  mov r12,0xd0f6
0b91ca  mov r13,0xd0f8
0b91ce  movb RL1,0xc736
0b91d2  cmpb RL1,#0x7
0b91d4  jmpa cc_NE,0x0b925a
0b91d8  movb RL2,0xce0c
0b91dc  jb r2.0x1,0x0b9254
0b91e0  jnb 0xfd40.0x9,0x0b9254
0b91e4  jnb 0xfd40.0x8,0x0b9254
0b91e8  mov r14,0xe696
0b91ec  jmpr cc_NE,0x0b9254
0b91ee  movb RL3,0xcbba
0b91f2  jmpr cc_EQ,0x0b9224
0b91f4  cmpb RL3,#0x1
0b91f6  jmpr cc_EQ,0x0b91fc
0b91f8  cmpb RL3,#0x2
0b91fa  jmpr cc_NE,0x0b920c
0b91fc  LAB_0b91fc: movb RL1,0xc77f
0b9200  cmpb RL1,#0xa
0b9204  jmpr cc_EQ,0x0b9224
0b9206  cmpb RL1,#0x9
0b920a  jmpr cc_EQ,0x0b9224
0b920c  LAB_0b920c: movb RL1,0xcbba
0b9210  cmpb RL1,#0x3
0b9212  jmpr cc_NE,0x0b9254
0b9214  movb RL2,0xc780
0b9218  cmpb RL2,#0xa
0b921c  jmpr cc_EQ,0x0b9224
0b921e  cmpb RL2,#0x9
0b9222  jmpr cc_NE,0x0b9254
0b9224  LAB_0b9224: or 0xd34a,r12
0b9228  or 0xd34c,r13
0b922c  movb RL1,0xc73a
0b9230  cmpb RL1,#0xff
0b9234  jmpr cc_NE,0x0b9240
0b9236  or 0xd34e,r12
0b923a  or 0xd350,r13
0b923e  rets
0b9240  LAB_0b9240: movb RL1,0xc73a
0b9244  jmpr cc_NE,0x0b9276
0b9246  cpl r12
0b9248  cpl r13
0b924a  and 0xd34e,r12
0b924e  and 0xd350,r13
0b9252  rets
0b9254  LAB_0b9254: calls 0x0ae094
0b9258  rets
0b925a  LAB_0b925a: movb RL1,0xc736
0b925e  jmpr cc_NE,0x0b9276
0b9260  cpl r12
0b9262  cpl r13
0b9264  and 0xd34a,r12
0b9268  and 0xd34c,r13
0b926c  movb RL2,0x2e5
0b9270  movb 0xcb3e,RL2
0b9274  rets
0b9276  LAB_0b9276: movb RL1,#0x31
0b927a  movb 0xf435,RL1
0b927e  calls 0x0b908a
0b9282  rets
*/
