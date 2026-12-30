// lam_kl15_on_flag_clr @ 0c547e  (32 bytes)

/* KL15-on (0ddb62): clears CL & O2-ready flags 0xFDAE.0, 0xFDB0.4/.5, 0xCE28.0, 0xCF0A.4/.5 */

void lam_kl15_on_flag_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_lam_cl_flags;
  v_lam_cl_flags = uVar1 & 0xfffe;
  uVar1 = v_lam_o2_flags;
  v_lam_o2_flags = uVar1 & 0xffef;
  uVar1 = v_lam_o2_flags;
  v_lam_o2_flags = uVar1 & 0xffdf;
  uVar1 = v_lam_bank1_struct;
  v_lam_bank1_struct = uVar1 & 0xfffe;
  uVar1 = DAT_00cf0a;
  DAT_00cf0a = uVar1 & 0xffcf;
  return;
}


/* ---- disassembly ----
0c547e  bclr 0xfdae.0x0
0c5480  bclr 0xfdb0.0x4
0c5482  bclr 0xfdb0.0x5
0c5484  mov r4,0xce28
0c5488  and r4,#0xfffe
0c548c  mov 0xce28,r4
0c5490  mov r5,0xcf0a
0c5494  and r5,#0xffcf
0c5498  mov 0xcf0a,r5
0c549c  rets
*/
