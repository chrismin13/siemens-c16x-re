// obd_battery_diag @ 0db6f0  (66 bytes)

/* task 0x3A: P0560 (0x15) ubatt < cal 0x70414 (91) sym 2, > cal 0x7040C (157) sym 1 */

void obd_battery_diag(void)

{
  undefined2 uVar1;
  
  if ((v_pwr_flags & 0x8000) == 0) {
    if (v_ubatt < c_batt_diag_lo_thr) {
      if ((v_eng_flags & 1) != 0) {
        return;
      }
      if ((v_eng_flags & 2) != 0) {
        return;
      }
      if ((v_eng_flags2 & 0x100) != 0) {
        return;
      }
      uVar1 = 2;
    }
    else if (c_batt_diag_hi_thr < v_ubatt) {
      uVar1 = 1;
    }
    else {
      uVar1 = 0;
    }
    obd_fault_report_deb(0x15,uVar1);
    DAT_00fda0 = DAT_00fda0 & 0xffdf | ((v_flt_status_tmp & 2) >> 1) << 5;
  }
  return;
}


/* ---- disassembly ----
0db6f0  jb 0xfd8a.0xf,0x0db730
0db6f4  movb RL1,0x414
0db6f8  cmpb RL1,0xcd3a
0db6fc  jmpr cc_UGT,0x0db710
0db6fe  movb RL2,0x40c
0db702  cmpb RL2,0xcd3a
0db706  jmpr cc_C,0x0db70c
0db708  movb RL1,#0x0
0db70a  jmpr cc_UC,0x0db71e
0db70c  LAB_0db70c: movb RL1,#0x1
0db70e  jmpr cc_UC,0x0db71e
0db710  LAB_0db710: jb 0xfdbe.0x0,0x0db730
0db714  jb 0xfdbe.0x1,0x0db730
0db718  jb 0xfdc2.0x8,0x0db730
0db71c  movb RL1,#0x2
0db71e  LAB_0db71e: mov [-r0],r1
0db720  mov r12,#0x15
0db724  mov r1,[r0+]
0db726  movbz r13,RL1
0db728  calls 0x0b6b68
0db72c  bmov 0xfda0.0x5,0xfd9c.0x1
0db730  LAB_0db730: rets
*/
