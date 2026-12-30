// misf_test_boot_init @ 0cb8d8  (26 bytes)

/* Boot init (0dd90c): clears test misfire injector state 0xF3F2, 0xF6CA..0xF6D0, 0xFD54.11/.12 */

void misf_test_boot_init(void)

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
0cb8d8  bclr 0xfd54.0xc
0cb8da  movb 0xf3f2,0xff1c
0cb8de  bclr 0xfd54.0xb
0cb8e0  mov 0xf6cc,0xff1c
0cb8e4  mov 0xf6ce,0xff1c
0cb8e8  mov 0xf6ca,0xff1c
0cb8ec  mov 0xf6d0,0xff1c
0cb8f0  rets
*/
