// lam_o2_up_inact_rep @ 0c391c  (34 bytes)

/* report front O2 inactivity fault id 0x6C (P0134 sym 3/0) from 0xFD62.6 -> 0xFDAA.12 */

void lam_o2_up_inact_rep(void)

{
  undefined1 uVar1;
  
  if ((v_mon_flags_1 & 0x40) == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 3;
  }
  if ((v_eng_flags3 & 0x20) == 0) {
    obd_fault_report(0x6c,uVar1);
    DAT_00fdaa = DAT_00fdaa & 0xefff | ((v_flt_status_tmp & 2) >> 1) << 0xc;
  }
  return;
}


/* ---- disassembly ----
0c391c  jnb 0xfd62.0x6,0x0c3924
0c3920  movb RL1,#0x3
0c3922  jmpr cc_UC,0x0c3926
0c3924  LAB_0c3924: movb RL1,#0x0
0c3926  LAB_0c3926: jb 0xfd7e.0x5,0x0c393c
0c392a  mov [-r0],r1
0c392c  mov r12,#0x6c
0c3930  mov r1,[r0+]
0c3932  movbz r13,RL1
0c3934  calls 0x0b6f98
0c3938  bmov 0xfdaa.0xc,0xfd9c.0x1
0c393c  LAB_0c393c: rets
*/
