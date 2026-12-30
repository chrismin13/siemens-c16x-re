// fuel_vid_trim_1s @ 09ae2c  (98 bytes)

/* 1 s (task 0x42 0d2aac): reloads VID start count, expires trim if 0xE000==0 or runtime/odo
   0xCA3C:CA3E > cal 0xF1814:F1816 (0 in Focus) or 0xFD8C.4 or 0xE111.5, validates complement
   0xE000+0xE001==0xFF -> 0xFD0E.0 */

ushort fuel_vid_trim_1s(void)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  byte bVar5;
  undefined1 extraout_RH4;
  ushort uVar6;
  
  fuel_vid_trim_cnt_reload();
  cVar3 = v_fuel_vid_cnt;
  if (cVar3 == '\0') {
    uVar6 = v_thr_misf_flags;
    v_thr_misf_flags = uVar6 & 0xfffe;
    return CONCAT11(extraout_RH4,cVar3);
  }
  uVar1 = v_odo_trip_lo;
  uVar2 = v_odo_trip_hi;
  uVar6 = uVar1 - c_fuel_vid_odo_max;
  if ((uVar2 - DAT_0f1816 == (ushort)(uVar1 < c_fuel_vid_odo_max) && uVar6 == 0 ||
       (uVar2 < DAT_0f1816 || uVar2 == DAT_0f1816 && uVar1 < c_fuel_vid_odo_max)) &&
     (uVar1 = v_vss_tc_flags, (uVar1 & 0x10) == 0)) {
    bVar4 = v_sys_selftest_boot;
    uVar6 = bVar4 & 0x20;
    if (uVar6 != 0x20) {
      bVar4 = v_fuel_vid_cnt;
      bVar5 = DAT_00e001;
      uVar6 = (ushort)bVar5;
      if (uVar6 == 0xff - bVar4) {
        uVar1 = v_thr_misf_flags;
        v_thr_misf_flags = uVar1 | 1;
        return uVar6;
      }
      uVar1 = v_thr_misf_flags;
      v_thr_misf_flags = uVar1 & 0xfffe;
      return uVar6;
    }
  }
  v_fuel_vid_cnt = 0;
  DAT_00e001 = 0;
  DAT_00c880 = 0;
  v_fuel_vid_cnt_kam = 0;
  uVar1 = v_thr_misf_flags;
  v_thr_misf_flags = uVar1 & 0xfffe;
  return uVar6;
}


/* ---- disassembly ----
09ae2c  calls 0x09af66
09ae30  movb RL4,0xe000
09ae34  cmpb RL4,#0x0
09ae36  jmpr cc_NE,0x09ae3c
09ae38  bclr 0xfd0e.0x0
09ae3a  rets
09ae3c  LAB_09ae3c: mov r4,0xca3c
09ae40  mov r5,0xca3e
09ae44  sub r4,0x1814
09ae48  subc r5,0x1816
09ae4c  jmpr cc_UGT,0x09ae60
09ae4e  jb 0xfd8c.0x4,0x09ae60
09ae52  movbz r4,0xe111
09ae56  and r4,#0x20
09ae5a  cmp r4,#0x20
09ae5e  jmpr cc_NE,0x09ae74
09ae60  LAB_09ae60: movb 0xe000,0xff1c
09ae64  movb 0xe001,0xff1c
09ae68  mov 0xc880,0xff1c
09ae6c  mov 0xc292,0xff1c
09ae70  bclr 0xfd0e.0x0
09ae72  rets
09ae74  LAB_09ae74: movbz r4,0xe000
09ae78  mov r5,#0xff
09ae7c  sub r5,r4
09ae7e  movbz r4,0xe001
09ae82  cmp r4,r5
09ae84  jmpr cc_NE,0x09ae8a
09ae86  bset 0xfd0e.0x0
09ae88  rets
09ae8a  LAB_09ae8a: bclr 0xfd0e.0x0
09ae8c  rets
*/
