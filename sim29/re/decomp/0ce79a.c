// lam_postcat_inhibit_1s @ 0ce79a  (222 bytes)

/* Task 0x33 (1 s): evaluates master inhibit bit 0xFD5E.0 for post-cat trim diag (0ce662) from
   engine/O2/misfire/cat/MAF fault flags */

void lam_postcat_inhibit_1s(void)

{
  ushort uVar1;
  char cVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar1 = v_eng_state_flags;
  if (((((((uVar1 & 0x8000) == 0) || (uVar1 = DAT_00fdaa, (uVar1 & 0x1000) == 0)) ||
        (uVar1 = DAT_00fd78, (uVar1 & 0x800) != 0)) ||
       (((uVar1 = v_sys_cfg_flags, (uVar1 & 0x2000) != 0 ||
         (uVar1 = DAT_00fd72, (uVar1 & 0x100) != 0)) ||
        ((uVar1 = v_air_maf_fault_flags, (uVar1 & 0x100) != 0 ||
         ((uVar1 = v_mon_flags_fd52, (uVar1 & 0x10) != 0 ||
          (uVar1 = v_mon_flags_fd2c, (uVar1 & 0x40) != 0)))))))) ||
      ((uVar1 = v_sys_cfg_flags, (uVar1 & 0x80) != 0 ||
       (((uVar1 = v_thr_misf_flags, (uVar1 & 0x8000) != 0 ||
         (uVar1 = v_misf_flags_b, (uVar1 & 8) != 0)) ||
        (uVar1 = v_misf_flags_b, (uVar1 & 0x20) != 0)))))) ||
     (((cVar2 = v_rpm_u8, cVar2 == '\0' || (uVar1 = v_can_rx_flags_a, (uVar1 & 0x10) != 0)) ||
      (uVar1 = v_cam_flags_a, (uVar1 & 0x4000) != 0)))) {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  uVar1 = PSW;
  if ((((((uVar1 & 0x40) == 0) && (uVar1 = DAT_00cf76, (uVar1 & 0x10) == 0)) &&
       ((uVar1 = v_mon_flags_fd5c, (uVar1 & 0x200) == 0 &&
        ((((uVar1 = v_vid_o2_flags, (uVar1 & 0x100) == 0 &&
           (uVar1 = DAT_00fdf8, (uVar1 & 0x40) == 0)) && (uVar1 = DAT_00fdf8, (uVar1 & 0x80) == 0))
         && ((uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x800) == 0 &&
             (uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x1000) == 0)))))))) &&
      (uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x400) == 0)) &&
     (((uVar1 = DAT_00fdf8, (uVar1 & 8) == 0 && (uVar1 = v_vid_o2_flags, (uVar1 & 0x4000) == 0)) &&
      ((uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x200) == 0 &&
       (((uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x40) == 0 &&
         (uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x80) == 0)) &&
        (uVar1 = DAT_00fdf8, (uVar1 & 4) == 0)))))))) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar3 = v_obd_lam_psp_flags;
  uVar4 = PSW;
  uVar1 = v_obd_lam_psp_flags;
  v_obd_lam_psp_flags = uVar1 & 0xfffe | (uVar4 & 0x40) >> 6;
  return;
}


/* ---- disassembly ----
0ce79a  mov [-r0],r9
0ce79c  jb 0xfd30.0xf,0x0ce7a2
0ce7a0  jmpr cc_UC,0x0ce7fe
0ce7a2  LAB_0ce7a2: jb 0xfdaa.0xc,0x0ce7a8
0ce7a6  jmpr cc_UC,0x0ce7fe
0ce7a8  LAB_0ce7a8: jb 0xfd78.0xb,0x0ce7fe
0ce7ac  jmpr cc_UC,0x0ce7ae
0ce7ae  LAB_0ce7ae: jb 0xfdf4.0xd,0x0ce7fe
0ce7b2  jmpr cc_UC,0x0ce7b4
0ce7b4  LAB_0ce7b4: jb 0xfd72.0x8,0x0ce7fe
0ce7b8  jmpr cc_UC,0x0ce7ba
0ce7ba  LAB_0ce7ba: jb 0xfd50.0x8,0x0ce7fe
0ce7be  jmpr cc_UC,0x0ce7c0
0ce7c0  LAB_0ce7c0: jb 0xfd52.0x4,0x0ce7fe
0ce7c4  jmpr cc_UC,0x0ce7c6
0ce7c6  LAB_0ce7c6: jb 0xfd2c.0x6,0x0ce7fe
0ce7ca  jmpr cc_UC,0x0ce7cc
0ce7cc  LAB_0ce7cc: jb 0xfdf4.0x7,0x0ce7fe
0ce7d0  jmpr cc_UC,0x0ce7d2
0ce7d2  LAB_0ce7d2: jb 0xfd0e.0xf,0x0ce7fe
0ce7d6  jmpr cc_UC,0x0ce7d8
0ce7d8  LAB_0ce7d8: jb 0xfd56.0x3,0x0ce7fe
0ce7dc  jmpr cc_UC,0x0ce7de
0ce7de  LAB_0ce7de: jb 0xfd56.0x5,0x0ce7fe
0ce7e2  jmpr cc_UC,0x0ce7e4
0ce7e4  LAB_0ce7e4: movb RL4,0xe2c0
0ce7e8  cmpb RL4,#0x0
0ce7ea  jmpr cc_NE,0x0ce7ee
0ce7ec  jmpr cc_UC,0x0ce7fe
0ce7ee  LAB_0ce7ee: mov r4,0xc946
0ce7f2  jb r4.0x4,0x0ce7fe
0ce7f6  jmpr cc_UC,0x0ce7f8
0ce7f8  LAB_0ce7f8: jb 0xfd40.0xe,0x0ce7fe
0ce7fc  jmpr cc_UC,0x0ce802
0ce7fe  LAB_0ce7fe: bset 0xff10.0x6
0ce800  jmpr cc_UC,0x0ce804
0ce802  LAB_0ce802: bclr 0xff10.0x6
0ce804  LAB_0ce804: bmov r9.0x0,0xff10.0x6
0ce808  jb r9.0x0,0x0ce86a
0ce80c  jmpr cc_UC,0x0ce80e
0ce80e  LAB_0ce80e: mov r4,0xcf76
0ce812  and r4,#0x10
0ce816  cmp r4,#0x0
0ce818  jmpr cc_NE,0x0ce86a
0ce81a  jmpr cc_UC,0x0ce81c
0ce81c  LAB_0ce81c: jb 0xfd5c.0x9,0x0ce86a
0ce820  jmpr cc_UC,0x0ce822
0ce822  LAB_0ce822: jb 0xfd88.0x8,0x0ce86a
0ce826  jmpr cc_UC,0x0ce828
0ce828  LAB_0ce828: jb 0xfdf8.0x6,0x0ce86a
0ce82c  jmpr cc_UC,0x0ce82e
0ce82e  LAB_0ce82e: jb 0xfdf8.0x7,0x0ce86a
0ce832  jmpr cc_UC,0x0ce834
0ce834  LAB_0ce834: jb 0xfd5e.0xb,0x0ce86a
0ce838  jmpr cc_UC,0x0ce83a
0ce83a  LAB_0ce83a: jb 0xfd5e.0xc,0x0ce86a
0ce83e  jmpr cc_UC,0x0ce840
0ce840  LAB_0ce840: jb 0xfdf6.0xa,0x0ce86a
0ce844  jmpr cc_UC,0x0ce846
0ce846  LAB_0ce846: jb 0xfdf8.0x3,0x0ce86a
0ce84a  jmpr cc_UC,0x0ce84c
0ce84c  LAB_0ce84c: jb 0xfd88.0xe,0x0ce86a
0ce850  jmpr cc_UC,0x0ce852
0ce852  LAB_0ce852: jb 0xfdf6.0x9,0x0ce86a
0ce856  jmpr cc_UC,0x0ce858
0ce858  LAB_0ce858: jb 0xfd5e.0x6,0x0ce86a
0ce85c  jmpr cc_UC,0x0ce85e
0ce85e  LAB_0ce85e: jb 0xfd5e.0x7,0x0ce86a
0ce862  jmpr cc_UC,0x0ce864
0ce864  LAB_0ce864: jb 0xfdf8.0x2,0x0ce86a
0ce868  jmpr cc_UC,0x0ce86e
0ce86a  LAB_0ce86a: bset 0xff10.0x6
0ce86c  jmpr cc_UC,0x0ce870
0ce86e  LAB_0ce86e: bclr 0xff10.0x6
0ce870  LAB_0ce870: bmov 0xfd5e.0x0,0xff10.0x6
0ce874  mov r9,[r0+]
0ce876  rets
*/
