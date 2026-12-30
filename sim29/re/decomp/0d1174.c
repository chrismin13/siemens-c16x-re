// sens_pedal_brk_kl15_init @ 0d1174  (10 bytes)

/* KL15 init (0ddb62): clears brake/CAN-fault pedal inhibit flags 0xFD64.9..12 */

void sens_pedal_brk_kl15_init(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_ped_flags;
  v_mon_ped_flags = uVar1 & 0xfbff;
  uVar1 = v_mon_ped_flags;
  v_mon_ped_flags = uVar1 & 0xf7ff;
  uVar1 = v_mon_ped_flags;
  v_mon_ped_flags = uVar1 & 0xfdff;
  uVar1 = v_mon_ped_flags;
  v_mon_ped_flags = uVar1 & 0xefff;
  return;
}


/* ---- disassembly ----
0d1174  bclr 0xfd64.0xa
0d1176  bclr 0xfd64.0xb
0d1178  bclr 0xfd64.0x9
0d117a  bclr 0xfd64.0xc
0d117c  rets
*/
