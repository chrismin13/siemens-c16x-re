// diag_hist_on_new_dtc @ 09f286  (110 bytes)

/* Called by DTC storage (0b11b0): when DTC count 0xC3D0>0xC204, captures 29-byte fault snapshot via
   09fac2, checks initial distance 0xC2B8:A>=400 (0xFDF2.2), increments 0xC202 & updates flags
   09f9f6 */

undefined2 diag_hist_on_new_dtc(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  byte bVar6;
  undefined1 uVar7;
  undefined2 in_r4;
  undefined1 uVar8;
  undefined1 extraout_RH4;
  undefined1 extraout_RH4_00;
  undefined1 uVar9;
  
  uVar9 = 2;
  bVar6 = v_obd_dtc_slot_cnt;
  uVar8 = (undefined1)((ushort)in_r4 >> 8);
  bVar2 = v_nvm_hist_dtc_last;
  bVar3 = v_nvm_hist_dtc_last;
  if (bVar6 == bVar3 || bVar6 < bVar2) {
    uVar7 = v_obd_dtc_slot_cnt;
    v_nvm_hist_dtc_last = uVar7;
  }
  else {
    v_nvm_hist_dtc_last = bVar6;
    uVar4 = v_diag_hist_flags;
    if ((uVar4 & 4) == 0) {
      uVar4 = v_odo_total_lo;
      uVar5 = v_odo_total_hi;
      if ((uVar5 != uVar4 < 400 || uVar4 != 400) && (uVar5 != 0 || uVar4 >= 400)) {
        uVar4 = v_diag_hist_flags;
        v_diag_hist_flags = uVar4 | 4;
        uVar4 = v_baro_hist_flags;
        v_baro_hist_flags = uVar4 | 0x10;
        diag_hist_slots_reset_idx();
        diag_hist_slot_sm();
        cVar1 = v_nvm_hist_dtc_cnt;
        v_nvm_hist_dtc_cnt = cVar1 + '\x01';
        diag_hist_flags_update();
        uVar4 = v_baro_hist_flags;
        uVar8 = extraout_RH4;
        if ((uVar4 & 0x10) == 0) {
          uVar9 = 1;
        }
        else {
          uVar4 = v_baro_hist_flags;
          v_baro_hist_flags = uVar4 & 0xffef;
        }
        goto LAB_09f2ee;
      }
    }
    uVar4 = v_baro_hist_flags;
    v_baro_hist_flags = uVar4 | 0x10;
    diag_hist_slot_sm();
    cVar1 = v_nvm_hist_dtc_cnt;
    v_nvm_hist_dtc_cnt = cVar1 + '\x01';
    diag_hist_flags_update();
    uVar4 = v_baro_hist_flags;
    uVar8 = extraout_RH4_00;
    if ((uVar4 & 0x10) == 0) {
      uVar9 = 1;
    }
    else {
      uVar4 = v_baro_hist_flags;
      v_baro_hist_flags = uVar4 & 0xffef;
    }
  }
LAB_09f2ee:
  return CONCAT11(uVar8,uVar9);
}


/* ---- disassembly ----
09f286  mov [-r0],r6
09f288  movb RL6,#0x2
09f28a  movb RL4,0xc3d0
09f28e  cmpb RL4,0xc204
09f292  jmpr cc_ULE,0x09f2e6
09f294  movb 0xc204,RL4
09f298  jb 0xfdf2.0x2,0x09f2cc
09f29c  mov r4,0xc2b8
09f2a0  mov r5,0xc2ba
09f2a4  sub r4,#0x190
09f2a8  subc r5,#0x0
09f2aa  jmpr cc_ULE,0x09f2cc
09f2ac  bset 0xfdf2.0x2
09f2ae  bset 0xfd1c.0x4
09f2b0  calls 0x09fc26
09f2b4  calls 0x09fac2
09f2b8  subb 0xc202,0xff1e
09f2bc  calls 0x09f9f6
09f2c0  jb 0xfd1c.0x4,0x09f2c8
09f2c4  movb RL6,#0x1
09f2c6  jmpr cc_UC,0x09f2ee
09f2c8  LAB_09f2c8: bclr 0xfd1c.0x4
09f2ca  jmpr cc_UC,0x09f2ee
09f2cc  LAB_09f2cc: bset 0xfd1c.0x4
09f2ce  calls 0x09fac2
09f2d2  subb 0xc202,0xff1e
09f2d6  calls 0x09f9f6
09f2da  jb 0xfd1c.0x4,0x09f2e2
09f2de  movb RL6,#0x1
09f2e0  jmpr cc_UC,0x09f2ee
09f2e2  LAB_09f2e2: bclr 0xfd1c.0x4
09f2e4  jmpr cc_UC,0x09f2ee
09f2e6  LAB_09f2e6: movb RL4,0xc3d0
09f2ea  movb 0xc204,RL4
09f2ee  LAB_09f2ee: movb RL4,RL6
09f2f0  mov r6,[r0+]
09f2f2  rets
*/
