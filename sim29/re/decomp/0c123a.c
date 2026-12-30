// obd_m09_calid_init @ 0c123a  (110 bytes)

/* Copies 11-byte calibration ID string from cal header 0xF0008..0xF000E + 0xF0004..0xF0007 into
   0xCDDC..0xCDEB (zero-padded to 16B) */

void obd_m09_calid_init(void)

{
  v_obd_calid_str = DAT_0f0008;
  DAT_00cddd = DAT_0f0009;
  DAT_00cdde = DAT_0f000a;
  DAT_00cddf = DAT_0f000b;
  DAT_00cde0 = DAT_0f000c;
  DAT_00cde1 = DAT_0f000d;
  DAT_00cde2 = DAT_0f000e;
  DAT_00cde3 = (undefined1)DAT_0f0004;
  DAT_00cde4 = DAT_0f0004._1_1_;
  DAT_00cde5 = DAT_0f0006;
  DAT_00cde6 = DAT_0f0007;
  DAT_00cde7 = 0;
  DAT_00cde8 = 0;
  DAT_00cde9 = 0;
  DAT_00cdea = 0;
  DAT_00cdeb = 0;
  return;
}


/* ---- disassembly ----
0c123a  movb RL4,0x8
0c123e  movb 0xcddc,RL4
0c1242  movb RL5,0x9
0c1246  movb 0xcddd,RL5
0c124a  movb RL3,0xa
0c124e  movb 0xcdde,RL3
0c1252  movb RL2,0xb
0c1256  movb 0xcddf,RL2
0c125a  movb RL1,0xc
0c125e  movb 0xcde0,RL1
0c1262  movb RL4,0xd
0c1266  movb 0xcde1,RL4
0c126a  movb RL4,0xe
0c126e  movb 0xcde2,RL4
0c1272  movb RL4,0x4
0c1276  movb 0xcde3,RL4
0c127a  movb RL4,0x5
0c127e  movb 0xcde4,RL4
0c1282  movb RL4,0x6
0c1286  movb 0xcde5,RL4
0c128a  movb RL4,0x7
0c128e  movb 0xcde6,RL4
0c1292  movb 0xcde7,0xff1c
0c1296  movb 0xcde8,0xff1c
0c129a  movb 0xcde9,0xff1c
0c129e  movb 0xcdea,0xff1c
0c12a2  movb 0xcdeb,0xff1c
0c12a6  rets
*/
