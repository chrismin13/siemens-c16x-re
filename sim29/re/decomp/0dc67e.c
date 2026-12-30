// fuel_tc_init_boot @ 0dc67e  (28 bytes)

/* boot init (0dd90c): resets transient fuel state 0xE3A4=0, enables cam-phase TC 0xFD8E.5 if
   c_fuel_tc_cam_en (0xF22D9)!=0, calls 0dccaa & 0dccf2 */

void fuel_tc_init_boot(void)

{
  ushort uVar1;
  
  v_fuel_tc_state = 0;
  if (c_fuel_tc_cam_en != '\0') {
    uVar1 = v_fuel_tc_flags;
    v_fuel_tc_flags = uVar1 | 0x20;
  }
  fuel_tc_state_zero();
  fuel_tc_timers_reset();
  return;
}


/* ---- disassembly ----
0dc67e  movb 0xe3a4,0xff1c
0dc682  extp 0x3c, #0x1
0dc686  movb RL4,0x22d9
0dc68a  cmpb RL4,#0x0
0dc68c  jmpr cc_EQ,0x0dc690
0dc68e  bset 0xfd8e.0x5
0dc690  LAB_0dc690: calla cc_UC,0x0dccaa
0dc694  calla cc_UC,0x0dccf2
0dc698  rets
*/
