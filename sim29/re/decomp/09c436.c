// drv_clutch_sw_drive_check @ 09c436  (58 bytes)

/* Called by 09c2ce: detects sustained driving without clutch toggle (v_rpm_u8>0xF1C83, load
   0xE254>0xF1B72, vss 0xE39E>0xF21EE) and starts fault countdown 0xE00F=0xF1E25 */

void drv_clutch_sw_drive_check(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = v_obd_byp_clutch_flags;
  if (((((uVar2 & 0x2000) == 0) && (bVar1 = v_rpm_u8, DAT_0f1c83 < bVar1)) &&
      (bVar1 = v_air_load_u8, DAT_0f1b72 < bVar1)) && (bVar1 = v_vss_kmh, DAT_0f21ee < bVar1)) {
    uVar2 = v_obd_byp_clutch_flags;
    if ((uVar2 & 0x8000) == 0) {
      uVar2 = v_obd_byp_clutch_flags;
      v_obd_byp_clutch_flags = uVar2 | 0x8000;
      uVar2 = v_tq_revlim_ac_flags;
      v_tq_revlim_ac_flags = uVar2 | 1;
      DAT_00e00f = DAT_0f1e25;
      uVar2 = v_tq_revlim_ac_flags;
      v_tq_revlim_ac_flags = uVar2 & 0xfffd;
      return;
    }
  }
  else {
    uVar2 = v_obd_byp_clutch_flags;
    v_obd_byp_clutch_flags = uVar2 & 0x7fff;
  }
  return;
}


/* ---- disassembly ----
09c436  jb 0xfd12.0xd,0x09c46c
09c43a  movb RL4,0xe2c0
09c43e  cmpb RL4,0x1c83
09c442  jmpr cc_ULE,0x09c46c
09c444  movb RL5,0xe254
09c448  cmpb RL5,0x1b72
09c44c  jmpr cc_ULE,0x09c46c
09c44e  movb RL3,0xe39e
09c452  cmpb RL3,0x21ee
09c456  jmpr cc_ULE,0x09c46c
09c458  jb 0xfd12.0xf,0x09c46e
09c45c  bset 0xfd12.0xf
09c45e  bset 0xfd14.0x0
09c460  movb RL2,0x1e25
09c464  movb 0xe00f,RL2
09c468  bclr 0xfd14.0x1
09c46a  rets
09c46c  LAB_09c46c: bclr 0xfd12.0xf
09c46e  LAB_09c46e: rets
*/
