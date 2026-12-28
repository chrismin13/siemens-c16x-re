// obd_mil_diag @ 0db28c  (70 bytes)

/* Task 0x3C, every 200 ms (pointer 92fe8): engine warning lamp check, P0650 (0x35). The lamp sits
   in the instrument cluster, so this checks that the cluster is there: with CAN monitoring on
   (FD36.13) symptom 4 when bit 5 of byte 5 (counted from 0) of CAN 0x380 (FD32.11) has been off for
   15 passes = 3 s (0xCC15) or that message is missing (fault 0x55 active); then the normal
   debounce. Without CAN monitoring it counts as passed. The steering column module (CIM) sends
   0x380 and sets the bit when the cluster's messages arrive on the body bus and clears it when they
   stop, together with its own fault U2116 Instruments (CIM program M:10.62, 0E6293 and 0E62AC,
   buffer 2F1E, fault 0E62C2). The bit was on in all 449 recorded frames of this car. The speed
   limiter (0c88ba) and P0610 (0d51f2) use it as well */

void obd_mil_diag(void)

{
  if ((v_can_flags & 0x2000) == 0) {
    obd_fault_report(0x35,0);
  }
  else {
    if ((DAT_00fd32 & 0x800) == 0) {
      if (DAT_00cc15 < 0xf) {
        DAT_00cc15 = DAT_00cc15 + 1;
      }
    }
    else {
      DAT_00cc15 = 0;
    }
    if (((v_flt_active_50 & 0x20) == 0) && (DAT_00cc15 != 0xf)) {
      return;
    }
    obd_fault_report_deb(0x35,4);
  }
  DAT_00fda4 = DAT_00fda4 & 0xffdf | ((v_flt_status_tmp & 2) >> 1) << 5;
  return;
}


/* ---- disassembly ----
0db28c  jnb 0xfd36.0xd,0x0db2c2
0db290  jb 0xfd32.0xb,0x0db2a4
0db294  movb RL1,0xcc15
0db298  cmpb RL1,#0xf
0db29c  jmpr cc_NC,0x0db2a8
0db29e  subb 0xcc15,0xff1e
0db2a2  jmpr cc_UC,0x0db2a8
0db2a4  LAB_0db2a4: movb 0xcc15,0xff1c
0db2a8  LAB_0db2a8: jb 0xfda8.0x5,0x0db2b6
0db2ac  movb RL1,0xcc15
0db2b0  cmpb RL1,#0xf
0db2b4  jmpr cc_NE,0x0db2d0
0db2b6  LAB_0db2b6: mov r12,#0x35
0db2ba  mov r13,#0x4
0db2bc  calls 0x0b6b68
0db2c0  jmpr cc_UC,0x0db2cc
0db2c2  LAB_0db2c2: mov r12,#0x35
0db2c6  mov r13,#0x0
0db2c8  calls 0x0b6f98
0db2cc  LAB_0db2cc: bmov 0xfda4.0x5,0xfd9c.0x1
0db2d0  LAB_0db2d0: rets
*/
