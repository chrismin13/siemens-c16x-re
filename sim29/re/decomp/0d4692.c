// fuel_ti_subseg_latch @ 0d4692  (10 bytes)

/* 30 degCA sub-segment (task 0x19 0d278c): latches main injection pulsewidth 0xD2A6 -> 0xD2B6 */

void fuel_ti_subseg_latch(void)

{
  undefined2 uVar1;
  
  uVar1 = v_fuel_ti_final;
  DAT_00d2b6 = uVar1;
  return;
}


/* ---- disassembly ----
0d4692  mov r4,0xd2a6
0d4696  mov 0xd2b6,r4
0d469a  rets
*/
