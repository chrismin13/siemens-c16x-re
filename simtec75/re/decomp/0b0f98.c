// can_rx_init_b @ 0b0f98  (86 bytes)

/* Values the engine ECU assumes without body messages (0x380, 0x381), 0b0f98: 0xFD32.8 on = outside
   temperature not valid (0x380 byte 1 bit 0, 0b0d6e), so the ECU uses its own model 0xCB45 (0ce644,
   0ce6f6); 0xFD32.9 on = A/C compressor load not valid (0x380 byte 1 bit 1, 0b0d80), so the A/C
   load torque is 0 (0d228a), 0xC740 = 1 goes out as A/C state (0aec5c) and fault 0x5B may follow
   (0b23dc); 0xFD34.4 on = fuel level not valid (0x381 byte 4 bit 0, 0b0f42), so the old level is
   kept (0b7b0e). 0xC786 = 0x61 (outside temperature, raw), 0xC78C = 2, fuel level 0xC78D = 0,
   0xC78B/0xC78E/0xC78F/0xC787/0xD14C = 0, other body flags in 0xFD30, 0xFD32 and 0xFD34 off. Runs
   at boot (0aff1c) and while 0x380 counts as lost (0b23b8) */

void can_rx_init_b(void)

{
  DAT_00c78c = 2;
  DAT_00fd30 = DAT_00fd30 & 0x3fff;
  DAT_00c78b = 0;
  DAT_00c78e = 0;
  v_can_fuel_level = 0;
  DAT_00c786 = 0x61;
  DAT_00c78f = 0;
  DAT_00d14c = 0;
  DAT_00fd34 = DAT_00fd34 & 0xfe1b | 0x10;
  DAT_00c787 = 0;
  DAT_00fd32 = DAT_00fd32 & 0x310 | 0x300;
  return;
}


/* ---- disassembly ----
0b0f98  bclr 0xfd32.0x0
0b0f9a  movb RL1,#0x2
0b0f9c  movb 0xc78c,RL1
0b0fa0  bclr 0xfd30.0xe
0b0fa2  bclr 0xfd30.0xf
0b0fa4  bclr 0xfd32.0x1
0b0fa6  bclr 0xfd32.0x2
0b0fa8  bclr 0xfd32.0x3
0b0faa  bclr 0xfd32.0x6
0b0fac  caseD_1e: bclr 0xfd34.0x2
0b0fae  bclr 0xfd32.0x5
0b0fb0  bset 0xfd32.0x8
0b0fb2  bclr 0xfd32.0x7
0b0fb4  bset 0xfd32.0x9
0b0fb6  bclr 0xfd32.0xa
0b0fb8  caseD_12: bset 0xfd34.0x4
0b0fba  bclr 0xfd32.0xb
0b0fbc  bclr 0xfd32.0xc
0b0fbe  movb 0xc78b,0xff1c
0b0fc2  movb 0xc78e,0xff1c
0b0fc6  bclr 0xfd34.0x5
0b0fc8  movb 0xc78d,0xff1c
0b0fcc  movb RL2,#0x61
0b0fd0  movb 0xc786,RL2
0b0fd4  movb 0xc78f,0xff1c
0b0fd8  mov 0xd14c,0xff1c
0b0fdc  bclr 0xfd34.0x6
0b0fde  bclr 0xfd34.0x7
0b0fe0  bclr 0xfd34.0x8
0b0fe2  bclr 0xfd32.0xf
0b0fe4  bclr 0xfd32.0xd
0b0fe6  movb 0xc787,0xff1c
0b0fea  bclr 0xfd32.0xe
0b0fec  rets
*/
