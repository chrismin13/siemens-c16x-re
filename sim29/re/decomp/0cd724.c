// drv_vss_fault_flag_upd @ 0cd724  (28 bytes)

/* Called by drv_vss_gear_calc (0dbfc6): updates VSS fault summary 0xFD5A.13 = 0xFD20.0 | 0xFD20.1
   when 0xFDAA.12 set */

void drv_vss_fault_flag_upd(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x1000) != 0) {
    uVar1 = DAT_00fd20;
    if (((uVar1 & 1) == 0) && (uVar1 = DAT_00fd20, (uVar1 & 2) == 0)) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    uVar2 = v_mon_state_flags;
    uVar3 = PSW;
    uVar1 = v_mon_state_flags;
    v_mon_state_flags = uVar1 & 0xdfff | ((uVar3 & 0x40) >> 6) << 0xd;
  }
  return;
}


/* ---- disassembly ----
0cd724  jnb 0xfdaa.0xc,0x0cd73e
0cd728  jb 0xfd20.0x0,0x0cd734
0cd72c  jmpr cc_UC,0x0cd72e
0cd72e  LAB_0cd72e: jb 0xfd20.0x1,0x0cd734
0cd732  jmpr cc_UC,0x0cd738
0cd734  LAB_0cd734: bset 0xff10.0x6
0cd736  jmpr cc_UC,0x0cd73a
0cd738  LAB_0cd738: bclr 0xff10.0x6
0cd73a  LAB_0cd73a: bmov 0xfd5a.0xd,0xff10.0x6
0cd73e  LAB_0cd73e: rets
*/
