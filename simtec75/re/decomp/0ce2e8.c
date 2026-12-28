// sys_egas_reset_latch_task @ 0ce2e8  (58 bytes)

/* task 0x5A (100 ms): while KL15 on, writes 0xAF50 into complement pair 0xE7EC/0xE7EE if
   dual-pedal/dual-TPS/L2-monitor fault active */

void sys_egas_reset_latch_task(void)

{
  if ((v_pwr_flags & 0x800) != 0) {
    if (((((v_ped_start_cat_flags & 2) != 0) || ((v_tps_start_flags & 0x100) != 0)) ||
        ((v_mon_faults_a & 0x1000) != 0)) ||
       (((v_mon_faults_b & 0x40) != 0 || ((v_ped_start_cat_flags & 0x10) != 0)))) {
      sys_pair16_write(0xe7ec,0xe7ee,0xaf50);
      return;
    }
    sys_pair16_write(0xe7ec,0xe7ee,0);
  }
  return;
}


/* ---- disassembly ----
0ce2e8  jnb 0xfd8a.0xb,0x0ce320
0ce2ec  jb 0xfd66.0x1,0x0ce300
0ce2f0  jb 0xfd6a.0x8,0x0ce300
0ce2f4  jb 0xfd20.0xc,0x0ce300
0ce2f8  jb 0xfd22.0x6,0x0ce300
0ce2fc  jnb 0xfd66.0x4,0x0ce312
0ce300  LAB_0ce300: mov r12,#0xe7ec
0ce304  mov r13,#0xe7ee
0ce308  mov r14,#0xaf50
0ce30c  calls 0x099a4c
0ce310  rets
0ce312  LAB_0ce312: mov r12,#0xe7ec
0ce316  mov r13,#0xe7ee
0ce31a  mov r14,#0x0
0ce31c  calls 0x099a4c
0ce320  LAB_0ce320: rets
*/
