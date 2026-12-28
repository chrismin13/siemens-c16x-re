// tq_lam_opt_coolant_corr @ 0aac38  (38 bytes)

/* CORRECTS tq_ign_opt_coolant_corr in 11_tq.tsv: coolant correction of the optimum LAMBDA 0xCFE2;
   curve 0x7CA7C is all zero */

void tq_lam_opt_coolant_corr(void)

{
  short sVar1;
  
  lib_axis_set_a_u8(0x534,0x1d,v_ect);
  sVar1 = lib_split1d_u16(0xa7c,0x1f);
  DAT_00cfe2 = sVar1 + -0x8000;
  return;
}


/* ---- disassembly ----
0aac38  mov r12,#0x534
0aac3c  mov r13,#0x1d
0aac40  movbz r14,0xcb55
0aac44  calls 0x0a3002
0aac48  mov r12,#0xa7c
0aac4c  mov r13,#0x1f
0aac50  calls 0x0a31a0
0aac54  add r4,#0x8000
0aac58  mov 0xcfe2,r4
0aac5c  rets
*/
