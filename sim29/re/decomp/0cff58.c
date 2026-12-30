// cool_oil_temp_copy_1s @ 0cff58  (10 bytes)

/* Task 0x43 (1 s Q3): copies v_oil_temp_model (0xE328) -> 0xE2D4 */

void cool_oil_temp_copy_1s(void)

{
  undefined1 uVar1;
  
  uVar1 = v_oil_temp_model;
  DAT_00e2d4 = uVar1;
  return;
}


/* ---- disassembly ----
0cff58  movb RL4,0xe328
0cff5c  movb 0xe2d4,RL4
0cff60  rets
*/
