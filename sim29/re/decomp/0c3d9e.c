// lam_adapt_crank_init @ 0c3d9e  (40 bytes)

/* Crank init (0ddd88): reset LTFT active flags 0xFDB6.0/.1, 0xFD48.10 and accumulators
   0xCE40..0xCE52, 0xD00A */

void lam_adapt_crank_init(void)

{
  ushort uVar1;
  
  uVar1 = v_lam_adapt_flags;
  v_lam_adapt_flags = uVar1 & 0xfffd;
  uVar1 = v_lam_adapt_flags;
  v_lam_adapt_flags = uVar1 & 0xfffe;
  uVar1 = v_knk_flags_b;
  v_knk_flags_b = uVar1 & 0xfbff;
  DAT_00ce50 = 0;
  DAT_00ce4e = 0x7fff;
  DAT_00ce4c = 0x7fff;
  DAT_00ce40 = 0x7fff;
  DAT_00d00a = 0xffff;
  DAT_00ce52 = 0xffff;
  DAT_00ce42 = 0;
  return;
}


/* ---- disassembly ----
0c3d9e  bclr 0xfdb6.0x1
0c3da0  bclr 0xfdb6.0x0
0c3da2  bclr 0xfd48.0xa
0c3da4  mov 0xce50,0xff1c
0c3da8  mov r4,#0x7fff
0c3dac  mov 0xce4e,r4
0c3db0  mov 0xce4c,r4
0c3db4  mov 0xce40,r4
0c3db8  mov 0xd00a,0xff1e
0c3dbc  mov 0xce52,0xff1e
0c3dc0  mov 0xce42,0xff1c
0c3dc4  rets
*/
