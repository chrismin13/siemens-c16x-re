// cam_park_fault_rep @ 0bf340  (88 bytes)

/* report intake 0x61 (P0011) or exhaust 0x60 (P0014) sym 5 -> FDAA.1/.0 */

void cam_park_fault_rep(byte param_1)

{
  undefined1 uVar1;
  
  if (param_1 == 0) {
    if (v_cam_struct_ptr == -0x2bf4) {
LAB_0bf38c:
      PSW = PSW & 0xffbf | ((DAT_00fdaa & 2) >> 1) << 6;
      return;
    }
  }
  else {
    if ((param_1 & 0x10) == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 5;
    }
    if (v_cam_struct_ptr == -0x2bf4) {
      obd_fault_report_deb(0x61,uVar1);
      DAT_00fdaa = DAT_00fdaa & 0xfffd | v_flt_status_tmp & 2;
      goto LAB_0bf38c;
    }
    obd_fault_report_deb(0x60,uVar1);
    DAT_00fdaa = DAT_00fdaa & 0xfffe | (v_flt_status_tmp & 2) >> 1;
  }
  PSW = PSW & 0xffbf | (DAT_00fdaa & 1) << 6;
  return;
}


/* ---- disassembly ----
0bf340  mov r1,r12
0bf342  cmpb RL1,#0x0
0bf344  jmpr cc_EQ,0x0bf382
0bf346  jnb r1.0x4,0x0bf34e
0bf34a  movb RL1,#0x5
0bf34c  jmpr cc_UC,0x0bf350
0bf34e  LAB_0bf34e: movb RL1,#0x0
0bf350  LAB_0bf350: mov r12,0xd676
0bf354  cmp r12,#0xd40c
0bf358  jmpr cc_NE,0x0bf36e
0bf35a  mov [-r0],r1
0bf35c  mov r12,#0x61
0bf360  mov r1,[r0+]
0bf362  movbz r13,RL1
0bf364  calls 0x0b6b68
0bf368  bmov 0xfdaa.0x1,0xfd9c.0x1
0bf36c  jmpr cc_UC,0x0bf38c
0bf36e  LAB_0bf36e: mov [-r0],r1
0bf370  mov r12,#0x60
0bf374  mov r1,[r0+]
0bf376  movbz r13,RL1
0bf378  calls 0x0b6b68
0bf37c  bmov 0xfdaa.0x0,0xfd9c.0x1
0bf380  jmpr cc_UC,0x0bf392
0bf382  LAB_0bf382: mov r12,0xd676
0bf386  cmp r12,#0xd40c
0bf38a  jmpr cc_NE,0x0bf392
0bf38c  LAB_0bf38c: bmov 0xff10.0x6,0xfdaa.0x1
0bf390  rets
0bf392  LAB_0bf392: bmov 0xff10.0x6,0xfdaa.0x0
0bf396  rets
*/
