// diag_ae_cpid14 @ 0b9160  (102 bytes)

/* Tester $AE 14: lambda sensor heaters fully on or off, bit 01 front, 02 rear, done by 0b9aba. Only
   with the engine stopped, otherwise NRC E3 and all tests end. Taking one also switches the other
   off. Giving it back (0b91a4) or the end of all tests (0b908a) does not return the heaters to the
   normal control: FD48.14 stays set and the normal control tasks may not write the outputs (0c42d0,
   0c468a). They keep the test value; the next engine stop or start sets them to 0 (0c43c4, 0c4022,
   0c43fa, 0c404c) and they then stay OFF until the ECU has switched off. After this test let the
   ECU power down. Stores nothing */

void diag_ae_cpid14(void)

{
  if (DAT_00c736 == '\a') {
    DAT_00d34a = DAT_00d34a | DAT_00d0f6;
    DAT_00d34c = DAT_00d34c | DAT_00d0f8;
    if (DAT_00c73a == -1) {
      DAT_00d34e = DAT_00d34e | DAT_00d0f6;
      DAT_00d350 = DAT_00d350 | DAT_00d0f8;
    }
    else {
      if (DAT_00c73a != '\0') goto LAB_0b91b8;
      DAT_00d34e = DAT_00d34e & ~DAT_00d0f6;
      DAT_00d350 = DAT_00d350 & ~DAT_00d0f8;
    }
    diag_ae_o2_heater_apply();
    return;
  }
  if (DAT_00c736 == '\0') {
    DAT_00d34a = DAT_00d34a & ~DAT_00d0f6;
    DAT_00d34c = DAT_00d34c & ~DAT_00d0f8;
    return;
  }
LAB_0b91b8:
  v_diag_nrc = 0x31;
  diag_devctl_stop_all();
  return;
}


/* ---- disassembly ----
0b9160  mov r12,0xd0f6
0b9164  mov r13,0xd0f8
0b9168  movb RL1,0xc736
0b916c  cmpb RL1,#0x7
0b916e  jmpr cc_NE,0x0b91a4
0b9170  or 0xd34a,r12
0b9174  or 0xd34c,r13
0b9178  movb RL2,0xc73a
0b917c  cmpb RL2,#0xff
0b9180  jmpr cc_NE,0x0b918c
0b9182  or 0xd34e,r12
0b9186  or 0xd350,r13
0b918a  jmpr cc_UC,0x0b919e
0b918c  LAB_0b918c: movb RL1,0xc73a
0b9190  jmpr cc_NE,0x0b91b8
0b9192  cpl r12
0b9194  cpl r13
0b9196  and 0xd34e,r12
0b919a  and 0xd350,r13
0b919e  LAB_0b919e: calls 0x0b9aba
0b91a2  rets
0b91a4  LAB_0b91a4: movb RL1,0xc736
0b91a8  jmpr cc_NE,0x0b91b8
0b91aa  cpl r12
0b91ac  cpl r13
0b91ae  and 0xd34a,r12
0b91b2  and 0xd34c,r13
0b91b6  rets
0b91b8  LAB_0b91b8: movb RL1,#0x31
0b91bc  movb 0xf435,RL1
0b91c0  calls 0x0b908a
0b91c4  rets
*/
