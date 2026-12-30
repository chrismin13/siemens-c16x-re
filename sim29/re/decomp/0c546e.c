// lam_steady_flags_ol_clr @ 0c546e  (10 bytes)

/* 10 ms (0c4a30): clears 0xFD4A.7 & 0xFDAE.5 when open-loop (0xFDAE.0=0) */

void lam_steady_flags_ol_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_lam_cl_flags;
  if ((uVar1 & 1) == 0) {
    uVar1 = v_lam_flags_a;
    v_lam_flags_a = uVar1 & 0xff7f;
    uVar1 = v_lam_cl_flags;
    v_lam_cl_flags = uVar1 & 0xffdf;
  }
  return;
}


/* ---- disassembly ----
0c546e  jb 0xfdae.0x0,0x0c5476
0c5472  bclr 0xfd4a.0x7
0c5474  bclr 0xfdae.0x5
0c5476  LAB_0c5476: rets
*/
