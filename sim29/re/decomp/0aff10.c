// obd_hist_clr_cal_chk @ 0aff10  (32 bytes)

/* 1 s OBD task (0b039e): edge-triggered on cal flag 0xF223A!=0 to clear deleted-DTC history via
   0aff30 */

void obd_hist_clr_cal_chk(void)

{
  ushort uVar1;
  
  if ((DAT_0f223a != '\0') && (uVar1 = v_obd_dc_mil_flags, (uVar1 & 8) == 0)) {
    obd_hist_clr_all();
    uVar1 = v_obd_dc_mil_flags;
    v_obd_dc_mil_flags = uVar1 | 8;
    return;
  }
  if (DAT_0f223a == '\0') {
    uVar1 = v_obd_dc_mil_flags;
    v_obd_dc_mil_flags = uVar1 & 0xfff7;
  }
  return;
}


/* ---- disassembly ----
0aff10  movb RL4,0x223a
0aff14  cmpb RL4,#0x0
0aff16  jmpr cc_EQ,0x0aff24
0aff18  jb 0xfd36.0x3,0x0aff24
0aff1c  calls 0x0aff30
0aff20  bset 0xfd36.0x3
0aff22  rets
0aff24  LAB_0aff24: movb RL4,0x223a
0aff28  cmpb RL4,#0x0
0aff2a  jmpr cc_NE,0x0aff2e
0aff2c  bclr 0xfd36.0x3
0aff2e  LAB_0aff2e: rets
*/
