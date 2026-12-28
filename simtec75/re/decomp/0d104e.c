// obd_tq_prelimit_fault @ 0d104e  (60 bytes)

/* Every 40 ms (0ce75e, every second pass of an alternating 20 ms branch): reports fault 0x44, P2639
   symptom 4, when the torque pre-limiter flag FD6E.2 has stayed on for 7073e passes (15000 = 10
   min, counter 0xE530); flag off clears both. Never happens here: 704d5 to 704d7 = 1 keep the
   pre-limiter 0d0ef2 off, and the fault record has all symptoms disabled */

void obd_tq_prelimit_fault(void)

{
  if ((c_tq_prelimit_fault_passes <= DAT_00e530) && ((v_tq_flags2 & 4) != 0)) {
    obd_fault_report(0x44,4);
    DAT_00fda6 = DAT_00fda6 & 0xffef | ((v_flt_status_tmp & 2) >> 1) << 4;
    return;
  }
  if ((v_tq_flags2 & 4) != 0) {
    DAT_00e530 = DAT_00e530 + 1;
    return;
  }
  obd_fault_report(0x44,0);
  DAT_00fda6 = DAT_00fda6 & 0xffef | ((v_flt_status_tmp & 2) >> 1) << 4;
  DAT_00e530 = 0;
  return;
}


/* ---- disassembly ----
0d104e  mov r12,0xe530
0d1052  cmp r12,0x73e
0d1056  jmpr cc_C,0x0d106c
0d1058  jnb 0xfd6e.0x2,0x0d106c
0d105c  mov r12,#0x44
0d1060  mov r13,#0x4
0d1062  calls 0x0b6f98
0d1066  bmov 0xfda6.0x4,0xfd9c.0x1
0d106a  rets
0d106c  LAB_0d106c: jnb 0xfd6e.0x2,0x0d1076
0d1070  sub 0xe530,0xff1e
0d1074  rets
0d1076  LAB_0d1076: mov r12,#0x44
0d107a  mov r13,#0x0
0d107c  calls 0x0b6f98
0d1080  bmov 0xfda6.0x4,0xfd9c.0x1
0d1084  mov 0xe530,0xff1c
0d1088  rets
*/
