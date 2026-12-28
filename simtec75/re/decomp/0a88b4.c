// data_0a88b4 @ 0a88b4  (36 bytes)

/* 00 00 + FF padding; 0x0A88B4 is exclusive end of L2 ROM-test region 2 (0xA3000-0xA88B4) in table
   0x901F0 */

void data_0a88b4(void)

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
0a88b4  add r0,r0
0a88b6  bset r15.0xf
0a88b8  bset r15.0xf
0a88ba  bset r15.0xf
0a88bc  bset r15.0xf
0a88be  bset r15.0xf
0a88c0  bset r15.0xf
0a88c2  bset r15.0xf
0a88c4  bset r15.0xf
0a88c6  bset r15.0xf
0a88c8  bset r15.0xf
0a88ca  bset r15.0xf
0a88cc  bset r15.0xf
0a88ce  bset r15.0xf
0a88d0  bset r15.0xf
0a88d2  bset r15.0xf
0a88d4  bset r15.0xf
0a88d6  bset r15.0xf
*/
