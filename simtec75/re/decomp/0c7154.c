// misf_crk_adapt_diag @ 0c7154  (48 bytes)

/* called from 0cab9e (slot 0): reports P0315 (id 0x17) when 0xFD62.14 active (sym 4 if 0xFD58.12,
   sym 2 if 0xFD62.13) */

void misf_crk_adapt_diag(void)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if ((v_mon_flags_1 & 0x4000) != 0) {
    if ((v_misf_map_flags & 0x1000) == 0) {
      if ((v_mon_flags_1 & 0x2000) != 0) {
        uVar1 = 2;
      }
    }
    else {
      uVar1 = 4;
    }
    v_misf_map_flags = v_misf_map_flags & 0xfeff | ((PSW & 4) >> 2) << 8;
    obd_fault_report_deb(0x17,uVar1);
    DAT_00fda0 = DAT_00fda0 & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
  }
  return;
}


/* ---- disassembly ----
0c7154  movb RL1,#0x0
0c7156  jnb 0xfd62.0xe,0x0c7182
0c715a  bcmp 0xfd58.0xc,0xfd62.0xd
0c715e  bmov 0xfd58.0x8,0xff10.0x2
0c7162  jnb 0xfd58.0xc,0x0c716a
0c7166  movb RL1,#0x4
0c7168  jmpr cc_UC,0x0c7170
0c716a  LAB_0c716a: jnb 0xfd62.0xd,0x0c7170
0c716e  movb RL1,#0x2
0c7170  LAB_0c7170: mov [-r0],r1
0c7172  mov r12,#0x17
0c7176  mov r1,[r0+]
0c7178  movbz r13,RL1
0c717a  calls 0x0b6b68
0c717e  bmov 0xfda0.0x7,0xfd9c.0x1
0c7182  LAB_0c7182: rets
*/
