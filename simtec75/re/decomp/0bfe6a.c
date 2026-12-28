// knk_max_retard_diag @ 0bfe6a  (138 bytes)

/* report per-cylinder max knock retard DTCs P1326..P1329 (ids 0x22..0x25, firing order 1-3-4-2) */

void knk_max_retard_diag(void)

{
  bool bVar1;
  
  if (v_knk_diag_hold < 0xa0) {
    bVar1 = (byte)(&v_knk_retard_cyl)[v_knk_cyl_slot] <= (byte)(v_knk_max_retard + 0x80U);
    if (v_knk_cyl_slot == 0) {
      obd_fault_report_deb(0x22,bVar1);
      DAT_00fda2 = DAT_00fda2 & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
      return;
    }
    if (v_knk_cyl_slot == 1) {
      obd_fault_report_deb(0x24,bVar1);
      DAT_00fda2 = DAT_00fda2 & 0xffef | ((v_flt_status_tmp & 2) >> 1) << 4;
      return;
    }
    if (v_knk_cyl_slot == 2) {
      obd_fault_report_deb(0x25,bVar1);
      DAT_00fda2 = DAT_00fda2 & 0xffdf | ((v_flt_status_tmp & 2) >> 1) << 5;
      return;
    }
    if (v_knk_cyl_slot == 3) {
      obd_fault_report_deb(0x23,bVar1);
      DAT_00fda2 = DAT_00fda2 & 0xfff7 | ((v_flt_status_tmp & 2) >> 1) << 3;
    }
  }
  return;
}


/* ---- disassembly ----
0bfe6a  movbz r12,0xca71
0bfe6e  cmp r12,#0xa0
0bfe72  jmpa cc_SGE,0x0bfef2
0bfe76  movbz r12,0xca5e
0bfe7a  movb RL1,[r12+#0xca5a]
0bfe7e  movb RL2,0xca72
0bfe82  subb RL2,#0x80
0bfe86  cmpb RL1,RL2
0bfe88  jmpr cc_UGT,0x0bfe8e
0bfe8a  movb RL1,#0x1
0bfe8c  jmpr cc_UC,0x0bfe90
0bfe8e  LAB_0bfe8e: movb RL1,#0x0
0bfe90  LAB_0bfe90: movb RL2,0xca5e
0bfe94  jmpr cc_EQ,0x0bfea4
0bfe96  cmpb RL2,#0x1
0bfe98  jmpr cc_EQ,0x0bfeb8
0bfe9a  cmpb RL2,#0x2
0bfe9c  jmpr cc_EQ,0x0bfecc
0bfe9e  cmpb RL2,#0x3
0bfea0  jmpr cc_EQ,0x0bfee0
0bfea2  jmpr cc_UC,0x0bfef2
0bfea4  LAB_0bfea4: mov [-r0],r1
0bfea6  mov r12,#0x22
0bfeaa  mov r1,[r0+]
0bfeac  movbz r13,RL1
0bfeae  calls 0x0b6b68
0bfeb2  bmov 0xfda2.0x2,0xfd9c.0x1
0bfeb6  rets
0bfeb8  LAB_0bfeb8: mov [-r0],r1
0bfeba  mov r12,#0x24
0bfebe  mov r1,[r0+]
0bfec0  movbz r13,RL1
0bfec2  calls 0x0b6b68
0bfec6  bmov 0xfda2.0x4,0xfd9c.0x1
0bfeca  rets
0bfecc  LAB_0bfecc: mov [-r0],r1
0bfece  mov r12,#0x25
0bfed2  mov r1,[r0+]
0bfed4  movbz r13,RL1
0bfed6  calls 0x0b6b68
0bfeda  bmov 0xfda2.0x5,0xfd9c.0x1
0bfede  rets
0bfee0  LAB_0bfee0: mov [-r0],r1
0bfee2  mov r12,#0x23
0bfee6  mov r1,[r0+]
0bfee8  movbz r13,RL1
0bfeea  calls 0x0b6b68
0bfeee  bmov 0xfda2.0x3,0xfd9c.0x1
0bfef2  LAB_0bfef2: rets
*/
