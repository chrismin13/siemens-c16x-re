// misf_test_stall_init @ 0cb8f2  (26 bytes)

/* Stall init (0ddcb2): clears test misfire injector state (identical to 0cb8d8) */

void misf_test_stall_init(void)

{
  ushort uVar1;
  
  uVar1 = v_misf_flags_a;
  v_misf_flags_a = uVar1 & 0xefff;
  DAT_00f3f2 = 0;
  uVar1 = v_misf_flags_a;
  v_misf_flags_a = uVar1 & 0xf7ff;
  DAT_00f6cc = 0;
  DAT_00f6ce = 0;
  DAT_00f6ca = 0;
  DAT_00f6d0 = 0;
  return;
}


/* ---- disassembly ----
0cb8f2  bclr 0xfd54.0xc
0cb8f4  movb 0xf3f2,0xff1c
0cb8f8  bclr 0xfd54.0xb
0cb8fa  mov 0xf6cc,0xff1c
0cb8fe  mov 0xf6ce,0xff1c
0cb902  mov 0xf6ca,0xff1c
0cb906  mov 0xf6d0,0xff1c
0cb90a  rets
*/
