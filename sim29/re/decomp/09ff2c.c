// obd_inh_main_rly_mon @ 09ff2c  (6 bytes)

/* Inhibit helper (0a0af2): copies 0xFD18.14 into main-relay monitor inhibit 0xFD20.6 */

void obd_inh_main_rly_mon(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = DAT_00fd20;
  uVar1 = v_mon_flags_fd18;
  uVar3 = DAT_00fd20;
  DAT_00fd20 = uVar3 & 0xffbf | ((uVar1 & 0x4000) >> 0xe) << 6;
  return;
}


/* ---- disassembly ----
09ff2c  bmov 0xfd20.0x6,0xfd18.0xe
09ff30  rets
*/
