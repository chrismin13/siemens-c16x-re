// drv_speed_filter @ 0d44ee  (46 bytes)

/* Once a second (task 0x09): a slow copy 0xCBC7 of the road speed in whole km/h moves 20 % (cal
   0x70430 = 51/256) towards 0xCBC6; 0xFD76.11 is set when they differ by more than cal 0x70432 = 5
   km/h, meaning the car is speeding up or slowing down. The only reader is the fuel-level check
   (0dba0e, 0dba1c); driving is not affected */

void drv_speed_filter(void)

{
  byte bVar1;
  
  DAT_00cbc7 = lib_lerp_u16(DAT_00cbc7,v_vehicle_speed,(ushort)c_speed_pt1_k << 8);
  bVar1 = lib_absdiff_u8(v_vehicle_speed,DAT_00cbc7);
  if (bVar1 <= c_speed_jump_max) {
    DAT_00fd76 = DAT_00fd76 & 0xf7ff;
    return;
  }
  DAT_00fd76 = DAT_00fd76 | 0x800;
  return;
}


/* ---- disassembly ----
0d44ee  movbz r12,0xcbc7
0d44f2  movbz r13,0xcbc6
0d44f6  movbz r14,0x430
0d44fa  shl r14,#0x8
0d44fc  calls 0x0a438a
0d4500  movb 0xcbc7,RL4
0d4504  movbz r12,0xcbc6
0d4508  movbz r13,RL4
0d450a  calls 0x0a4e82
0d450e  cmpb RL4,0x432
0d4512  jmpr cc_ULE,0x0d4518
0d4514  bset 0xfd76.0xb
0d4516  rets
0d4518  LAB_0d4518: bclr 0xfd76.0xb
0d451a  rets
*/
