// misf_report_cyl_flt @ 0c7292  (178 bytes)

/* wrapper for obd_fault_report(0x26..0x29, 0xCA9D): arbitrates cat-damage (sym 1) vs emission (sym
   2/3) vs pass (0) and updates 0xFDA2.6..9 */

void misf_report_cyl_flt(char param_1)

{
  bool bVar1;
  char cVar2;
  
  cVar2 = obd_fault_get_symptom(param_1);
  if (v_misf_rpt_sym == '\0') {
    if ((cVar2 != '\0') &&
       (((cVar2 != '\x01' && ((v_misf_map_flags & 0x20) == 0)) ||
        ((cVar2 != '\x02' && ((cVar2 != '\x03' && ((v_misf_map_flags & 0x40) == 0)))))))) {
LAB_0c72cc:
      bVar1 = true;
      goto LAB_0c72d6;
    }
  }
  else {
    if (((v_misf_rpt_sym == '\x01') || (cVar2 != '\x01')) || ((v_misf_map_flags & 0x20) == 0))
    goto LAB_0c72cc;
    v_misf_rpt_sym = '\0';
  }
  bVar1 = false;
LAB_0c72d6:
  if (bVar1) {
    if (param_1 == '&') {
      obd_fault_report(0x26,v_misf_rpt_sym);
      DAT_00fda2 = DAT_00fda2 & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
    }
    else if (param_1 == '\'') {
      obd_fault_report(0x27,v_misf_rpt_sym);
      DAT_00fda2 = DAT_00fda2 & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
    }
    else if (param_1 == '(') {
      obd_fault_report(0x28,v_misf_rpt_sym);
      DAT_00fda2 = DAT_00fda2 & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
    }
    else if (param_1 == ')') {
      obd_fault_report(0x29,v_misf_rpt_sym);
      DAT_00fda2 = DAT_00fda2 & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
    }
  }
  v_misf_rpt_sym = 0;
  return;
}


/* ---- disassembly ----
0c7292  mov [-r0],r7
0c7294  mov [-r0],r6
0c7296  mov r7,r12
0c7298  movbz r12,RL7
0c729a  calls 0x0b7460
0c729e  movb RL6,RL4
0c72a0  movb RL1,0xca9d
0c72a4  jmpr cc_EQ,0x0c72b4
0c72a6  cmpb RL1,#0x1
0c72a8  jmpr cc_EQ,0x0c72cc
0c72aa  cmpb RL6,#0x1
0c72ac  jmpr cc_NE,0x0c72cc
0c72ae  jnb 0xfd58.0x5,0x0c72cc
0c72b2  jmpr cc_UC,0x0c72d0
0c72b4  LAB_0c72b4: cmpb RL6,#0x0
0c72b6  jmpr cc_EQ,0x0c72d4
0c72b8  cmpb RL6,#0x1
0c72ba  jmpr cc_EQ,0x0c72c0
0c72bc  jnb 0xfd58.0x5,0x0c72cc
0c72c0  LAB_0c72c0: cmpb RL6,#0x2
0c72c2  jmpr cc_EQ,0x0c72d4
0c72c4  cmpb RL6,#0x3
0c72c6  jmpr cc_EQ,0x0c72d4
0c72c8  jb 0xfd58.0x6,0x0c72d4
0c72cc  LAB_0c72cc: movb RL6,#0x1
0c72ce  jmpr cc_UC,0x0c72d6
0c72d0  LAB_0c72d0: movb 0xca9d,0xff1c
0c72d4  LAB_0c72d4: movb RL6,#0x0
0c72d6  LAB_0c72d6: cmpb RL6,#0x0
0c72d8  jmpr cc_EQ,0x0c733a
0c72da  cmpb RL7,#0x26
0c72de  jmpr cc_EQ,0x0c72f4
0c72e0  cmpb RL7,#0x27
0c72e4  jmpr cc_EQ,0x0c7306
0c72e6  cmpb RL7,#0x28
0c72ea  jmpr cc_EQ,0x0c7318
0c72ec  cmpb RL7,#0x29
0c72f0  jmpr cc_EQ,0x0c732a
0c72f2  jmpr cc_UC,0x0c733a
0c72f4  LAB_0c72f4: mov r12,#0x26
0c72f8  movbz r13,0xca9d
0c72fc  calls 0x0b6f98
0c7300  bmov 0xfda2.0x6,0xfd9c.0x1
0c7304  jmpr cc_UC,0x0c733a
0c7306  LAB_0c7306: mov r12,#0x27
0c730a  movbz r13,0xca9d
0c730e  calls 0x0b6f98
0c7312  bmov 0xfda2.0x7,0xfd9c.0x1
0c7316  jmpr cc_UC,0x0c733a
0c7318  LAB_0c7318: mov r12,#0x28
0c731c  movbz r13,0xca9d
0c7320  calls 0x0b6f98
0c7324  bmov 0xfda2.0x8,0xfd9c.0x1
0c7328  jmpr cc_UC,0x0c733a
0c732a  LAB_0c732a: mov r12,#0x29
0c732e  movbz r13,0xca9d
0c7332  calls 0x0b6f98
0c7336  bmov 0xfda2.0x9,0xfd9c.0x1
0c733a  LAB_0c733a: movb 0xca9d,0xff1c
0c733e  mov r6,[r0+]
0c7340  mov r7,[r0+]
0c7342  ret
*/
