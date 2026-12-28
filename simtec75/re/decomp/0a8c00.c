// ccp_init @ 0a8c00  (168 bytes)

/* Boot of the calibration tool interface CCP, from sys_app_init 0dcf4a. Services offered 0xC1A7 = 3
   (calibration and measuring) or 2 (measuring only, when the calibration has no RAM copy: 0xFD84.0
   or 0xF3A0.12). If measuring was to carry on after a restart (0xC1A4): lists marked 3 run again
   (0xC706 = 1), session status 0xC1AA = 4 and event message FE 20 goes out (0a8c00). Dormant here:
   only with a calibration tool on CAN2 */

void ccp_init(void)

{
  ushort uVar1;
  ushort uVar2;
  
  if (((v_nvm_flags & 1) == 0) && ((DAT_00f3a0 & 0x1000) == 0)) {
    v_ccp_res_avail = 3;
  }
  else {
    v_ccp_res_avail = 2;
  }
  if (v_ccp_daq_resume != '\0') {
    v_ccp_session_status = 4;
    uVar2 = 0;
    do {
      uVar1 = uVar2 * 8 + 0xc706;
      if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\x03') {
        *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 1;
      }
      uVar2 = uVar2 + 1;
    } while (uVar2 < 6);
    DAT_00f9e2 = 3;
    v_ccp_crm = 0xfe;
    DAT_00f9db = 0x20;
    DAT_00f9dc = 0;
    DAT_00f9e1 = 0x55;
    DAT_00f9e0 = 0x55;
    DAT_00f9df = 0x55;
    DAT_00f9de = 0x55;
    DAT_00f9dd = 0x55;
    (&v_sched_q1)[v_sched_q1_wr] = 0x66;
    v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
    if (v_sched_q1_wr == v_sched_q1_rd) {
      v_sys_flags = v_sys_flags | 0x400;
      v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
    }
  }
  return;
}


/* ---- disassembly ----
0a8c00  jb 0xfd84.0x0,0x0a8c14
0a8c04  mov r12,0xf3a0
0a8c08  jb r12.0xc,0x0a8c14
0a8c0c  movb RL1,#0x3
0a8c0e  movb 0xc1a7,RL1
0a8c12  jmpr cc_UC,0x0a8c1a
0a8c14  LAB_0a8c14: movb RL1,#0x2
0a8c16  movb 0xc1a7,RL1
0a8c1a  LAB_0a8c1a: movb RL1,0xc1a4
0a8c1e  jmpa cc_EQ,0x0a8ca6
0a8c22  movb RL2,#0x4
0a8c24  movb 0xc1aa,RL2
0a8c28  mov r12,#0x0
0a8c2a  LAB_0a8c2a: mov r13,#0xc706
0a8c2e  mov r14,r12
0a8c30  shl r14,#0x3
0a8c32  add r13,r14
0a8c34  movb RL1,[r13]
0a8c36  cmpb RL1,#0x3
0a8c38  jmpr cc_NE,0x0a8c3e
0a8c3a  movb RL1,#0x1
0a8c3c  movb [r13],RL1
0a8c3e  LAB_0a8c3e: add r12,#0x1
0a8c40  cmp r12,#0x6
0a8c42  jmpr cc_C,0x0a8c2a
0a8c44  movb RL1,#0x3
0a8c46  movb 0xf9e2,RL1
0a8c4a  movb RL2,#0xfe
0a8c4e  movb 0xf9da,RL2
0a8c52  movb RL3,#0x20
0a8c56  movb 0xf9db,RL3
0a8c5a  movb 0xf9dc,0xff1c
0a8c5e  movb RL4,#0x55
0a8c62  movb 0xf9e1,RL4
0a8c66  movb 0xf9e0,RL4
0a8c6a  movb 0xf9df,RL4
0a8c6e  movb 0xf9de,RL4
0a8c72  movb 0xf9dd,RL4
0a8c76  movb RL5,#0x66
0a8c7a  movbz r12,0xce0e
0a8c7e  movb [r12+#0xce13],RL5
0a8c82  movb RL1,0xce0e
0a8c86  addb RL1,#0x1
0a8c88  andb RL1,#0x3f
0a8c8c  movb 0xce0e,RL1
0a8c90  cmpb RL1,0xce0d
0a8c94  jmpr cc_NE,0x0a8ca6
0a8c96  bset 0xfd96.0xa
0a8c98  movb RL2,0xce0d
0a8c9c  addb RL2,#0x1
0a8c9e  andb RL2,#0x3f
0a8ca2  movb 0xce0d,RL2
0a8ca6  LAB_0a8ca6: rets
*/
