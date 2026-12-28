// cat_eff_fault_rep @ 0c38fa  (34 bytes)

/* report catalyst efficiency fault id 0x76 (P0420 sym 1/0) from 0xFD62.0 -> 0xFDAC.6 */

void cat_eff_fault_rep(void)

{
  if ((v_eng_flags3 & 0x20) == 0) {
    obd_fault_report(0x76,(v_mon_flags_1 & 1) != 0);
    DAT_00fdac = DAT_00fdac & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
  }
  return;
}


/* ---- disassembly ----
0c38fa  jnb 0xfd62.0x0,0x0c3902
0c38fe  movb RL1,#0x1
0c3900  jmpr cc_UC,0x0c3904
0c3902  LAB_0c3902: movb RL1,#0x0
0c3904  LAB_0c3904: jb 0xfd7e.0x5,0x0c391a
0c3908  mov [-r0],r1
0c390a  mov r12,#0x76
0c390e  mov r1,[r0+]
0c3910  movbz r13,RL1
0c3912  calls 0x0b6f98
0c3916  bmov 0xfdac.0x6,0xfd9c.0x1
0c391a  LAB_0c391a: rets
*/
