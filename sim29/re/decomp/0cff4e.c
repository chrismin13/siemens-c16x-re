// cool_oil_temp_copy_boot_init @ 0cff4e  (10 bytes)

/* Boot init (0dd90c): copies modelled oil temperature v_oil_temp_model (0xE328) -> 0xE2D4 */

void cool_oil_temp_copy_boot_init(void)

{
  undefined1 uVar1;
  
  uVar1 = v_oil_temp_model;
  DAT_00e2d4 = uVar1;
  return;
}


/* ---- disassembly ----
0cff4e  movb RL4,0xe328
0cff52  movb 0xe2d4,RL4
0cff56  rets
*/
