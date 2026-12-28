// lam_trim_plaus_rep @ 0c3960  (42 bytes)

/* report fuel trim plausibility fault id 0x75 (P0169 sym 1/2/0, disabled in SA58300A) from
   0xFD62.3/.4 -> 0xFDAC.5 */

void lam_trim_plaus_rep(void)

{
  undefined2 uVar1;
  
  if ((v_mon_flags_1 & 0x10) == 0) {
    if ((v_mon_flags_1 & 8) == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 2;
    }
  }
  else {
    uVar1 = 1;
  }
  if ((v_eng_flags3 & 0x20) == 0) {
    obd_fault_report(0x75,uVar1);
    DAT_00fdac = DAT_00fdac & 0xffdf | ((v_flt_status_tmp & 2) >> 1) << 5;
  }
  return;
}


/* ---- disassembly ----
0c3960  jnb 0xfd62.0x4,0x0c3968
0c3964  movb RL1,#0x1
0c3966  jmpr cc_UC,0x0c3972
0c3968  LAB_0c3968: jnb 0xfd62.0x3,0x0c3970
0c396c  movb RL1,#0x2
0c396e  jmpr cc_UC,0x0c3972
0c3970  LAB_0c3970: movb RL1,#0x0
0c3972  LAB_0c3972: jb 0xfd7e.0x5,0x0c3988
0c3976  mov [-r0],r1
0c3978  mov r12,#0x75
0c397c  mov r1,[r0+]
0c397e  movbz r13,RL1
0c3980  calls 0x0b6f98
0c3984  bmov 0xfdac.0x5,0xfd9c.0x1
0c3988  LAB_0c3988: rets
*/
