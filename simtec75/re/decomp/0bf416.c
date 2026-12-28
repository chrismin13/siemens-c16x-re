// cam_active_fault_rep @ 0bf416  (92 bytes)

/* report active-test stuck fault id 0x66 (P0011 sym 8) or 0x65 (P0014 sym 8) -> FDAA.6/.5 */

void cam_active_fault_rep(byte param_1)

{
  if (v_cam_struct_ptr == -0x2bf4) {
    if (param_1 != 0) {
      if ((param_1 & 0x40) == 0) {
        obd_fault_report(0x66,0);
      }
      else {
        obd_fault_report(0x66,8);
      }
      DAT_00fdaa = DAT_00fdaa & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
    }
    PSW = PSW & 0xffbf | DAT_00fdaa & 0x40;
    return;
  }
  if (param_1 != 0) {
    if ((param_1 & 0x40) == 0) {
      obd_fault_report(0x65,0);
    }
    else {
      obd_fault_report(0x65,8);
    }
    DAT_00fdaa = DAT_00fdaa & 0xffdf | ((v_flt_status_tmp & 2) >> 1) << 5;
  }
  PSW = PSW & 0xffbf | ((DAT_00fdaa & 0x20) >> 5) << 6;
  return;
}


/* ---- disassembly ----
0bf416  mov r1,r12
0bf418  mov r12,0xd676
0bf41c  cmp r12,#0xd40c
0bf420  jmpr cc_NE,0x0bf44a
0bf422  cmpb RL1,#0x0
0bf424  jmpr cc_EQ,0x0bf444
0bf426  jb r1.0x6,0x0bf436
0bf42a  mov r12,#0x66
0bf42e  mov r13,#0x0
0bf430  calls 0x0b6f98
0bf434  jmpr cc_UC,0x0bf440
0bf436  LAB_0bf436: mov r12,#0x66
0bf43a  mov r13,#0x8
0bf43c  calls 0x0b6f98
0bf440  LAB_0bf440: bmov 0xfdaa.0x6,0xfd9c.0x1
0bf444  LAB_0bf444: bmov 0xff10.0x6,0xfdaa.0x6
0bf448  rets
0bf44a  LAB_0bf44a: cmpb RL1,#0x0
0bf44c  jmpr cc_EQ,0x0bf46c
0bf44e  jb r1.0x6,0x0bf45e
0bf452  mov r12,#0x65
0bf456  mov r13,#0x0
0bf458  calls 0x0b6f98
0bf45c  jmpr cc_UC,0x0bf468
0bf45e  LAB_0bf45e: mov r12,#0x65
0bf462  mov r13,#0x8
0bf464  calls 0x0b6f98
0bf468  LAB_0bf468: bmov 0xfdaa.0x5,0xfd9c.0x1
0bf46c  LAB_0bf46c: bmov 0xff10.0x6,0xfdaa.0x5
0bf470  rets
*/
