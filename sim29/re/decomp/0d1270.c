// sys_main_relay_boot_init @ 0d1270  (22 bytes)

/* Boot init (0dd90c): latches ECU main power hold P6.6 (0xFFCC.6, mirror 0xFD9C.1) and main relay
   driver v_odrvA_out.8 (0xFDC4.8, mirror 0xFD9C.3), sets 0xFD66.1/.2 */

void sys_main_relay_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd9c;
  DAT_00fd9c = uVar1 | 2;
  uVar1 = DAT_00fd9c;
  if ((uVar1 & 1) == 0) {
    uVar1 = P6;
    P6 = uVar1 | 0x40;
  }
  uVar1 = DAT_00fd9c;
  DAT_00fd9c = uVar1 | 8;
  uVar1 = DAT_00fd9c;
  if ((uVar1 & 4) == 0) {
    uVar1 = v_odrvA_out;
    v_odrvA_out = uVar1 | 0x100;
  }
  uVar1 = v_mon_ped_flags2;
  v_mon_ped_flags2 = uVar1 | 4;
  uVar1 = v_mon_ped_flags2;
  v_mon_ped_flags2 = uVar1 | 2;
  return;
}


/* ---- disassembly ----
0d1270  bset 0xfd9c.0x1
0d1272  jb 0xfd9c.0x0,0x0d1278
0d1276  bset 0xffcc.0x6
0d1278  LAB_0d1278: bset 0xfd9c.0x3
0d127a  jb 0xfd9c.0x2,0x0d1280
0d127e  bset 0xfdc4.0x8
0d1280  LAB_0d1280: bset 0xfd66.0x2
0d1282  bset 0xfd66.0x1
0d1284  rets
*/
