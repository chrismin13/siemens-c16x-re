// lam_o2_up_slow_rep @ 0c393e  (34 bytes)

/* report front O2 slow-response fault id 0x6B (P0134 sym 4/0) from 0xFD62.8 -> 0xFDAA.11 */

void lam_o2_up_slow_rep(void)

{
  undefined1 uVar1;
  
  if ((v_mon_flags_1 & 0x100) == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 4;
  }
  if ((v_eng_flags3 & 0x20) == 0) {
    obd_fault_report(0x6b,uVar1);
    DAT_00fdaa = DAT_00fdaa & 0xf7ff | ((v_flt_status_tmp & 2) >> 1) << 0xb;
  }
  return;
}


/* ---- disassembly ----
0c393e  jnb 0xfd62.0x8,0x0c3946
0c3942  movb RL1,#0x4
0c3944  jmpr cc_UC,0x0c3948
0c3946  LAB_0c3946: movb RL1,#0x0
0c3948  LAB_0c3948: jb 0xfd7e.0x5,0x0c395e
0c394c  mov [-r0],r1
0c394e  mov r12,#0x6b
0c3952  mov r1,[r0+]
0c3954  movbz r13,RL1
0c3956  calls 0x0b6f98
0c395a  bmov 0xfdaa.0xb,0xfd9c.0x1
0c395e  LAB_0c395e: rets
*/
