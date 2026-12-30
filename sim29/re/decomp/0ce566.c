// obd_fault_summary_1s @ 0ce566  (188 bytes)

/* Task 0x42 (1 s Q3) & SW event 0: updates master OBD fault/inhibit summaries 0xFD5C.12 (VSS),
   0xFD5C.13 (misfire/air/TPS/L2), and 0xFD5C.14 (cat/fuel-trim) */

void obd_fault_summary_1s(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd20;
  if ((((uVar1 & 1) == 0) && (uVar1 = DAT_00fd20, (uVar1 & 2) == 0)) &&
     (uVar1 = v_sens_pwr_flags, (uVar1 & 8) == 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar2 = v_mon_flags_fd5c;
  uVar3 = PSW;
  uVar1 = v_mon_flags_fd5c;
  v_mon_flags_fd5c = uVar1 & 0xefff | ((uVar3 & 0x40) >> 6) << 0xc;
  uVar1 = v_mon_flags_fd52;
  if ((((((uVar1 & 0x10) == 0) && (uVar1 = v_air_maf_fault_flags, (uVar1 & 0x100) == 0)) &&
       ((uVar1 = v_sys_cfg_flags, (uVar1 & 0x80) == 0 &&
        ((uVar1 = v_mon_flags_fd2c, (uVar1 & 0x40) == 0 &&
         (uVar1 = v_misf_flags_b, (uVar1 & 0x4000) == 0)))))) &&
      ((uVar1 = v_mon_flags_fd18, (uVar1 & 0x4000) == 0 &&
       ((((uVar1 = v_mon_flags_fd5c, (uVar1 & 0x10) == 0 &&
          (uVar1 = v_mon_flags_fd52, (uVar1 & 4) == 0)) &&
         (uVar1 = v_mon_flags_fd5c, (uVar1 & 8) == 0)) &&
        ((uVar1 = DAT_00fd7e, (uVar1 & 1) == 0 && (uVar1 = v_mon_flags_fd52, (uVar1 & 8) == 0)))))))
      ) && ((uVar1 = DAT_00fd7c, (uVar1 & 0x800) == 0 || (uVar1 = DAT_00fd7c, (uVar1 & 0x1000) == 0)
            ))) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar2 = v_mon_flags_fd5c;
  uVar3 = PSW;
  uVar1 = v_mon_flags_fd5c;
  v_mon_flags_fd5c = uVar1 & 0xdfff | ((uVar3 & 0x40) >> 6) << 0xd;
  uVar1 = v_mon_flags_fd52;
  if ((((uVar1 & 0x10) == 0) && (uVar1 = v_air_maf_fault_flags, (uVar1 & 0x100) == 0)) &&
     ((((uVar1 = v_mon_flags_fd2c, (uVar1 & 0x40) == 0 &&
        (((uVar1 = v_mon_flags_fd18, (uVar1 & 0x4000) == 0 &&
          (uVar1 = v_mon_flags_fd5c, (uVar1 & 0x10) == 0)) &&
         (uVar1 = v_mon_flags_fd52, (uVar1 & 4) == 0)))) &&
       (((uVar1 = v_mon_flags_fd5c, (uVar1 & 8) == 0 &&
         (uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x4000) == 0)) &&
        (uVar1 = v_cam_flags_a, (uVar1 & 0x4000) == 0)))) &&
      (uVar1 = v_sys_cfg_flags, (uVar1 & 0x80) == 0)))) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar2 = v_mon_flags_fd5c;
  uVar3 = PSW;
  uVar1 = v_mon_flags_fd5c;
  v_mon_flags_fd5c = uVar1 & 0xbfff | ((uVar3 & 0x40) >> 6) << 0xe;
  return;
}


/* ---- disassembly ----
0ce566  jb 0xfd20.0x0,0x0ce578
0ce56a  jmpr cc_UC,0x0ce56c
0ce56c  LAB_0ce56c: jb 0xfd20.0x1,0x0ce578
0ce570  jmpr cc_UC,0x0ce572
0ce572  LAB_0ce572: jb 0xfd86.0x3,0x0ce578
0ce576  jmpr cc_UC,0x0ce57c
0ce578  LAB_0ce578: bset 0xff10.0x6
0ce57a  jmpr cc_UC,0x0ce57e
0ce57c  LAB_0ce57c: bclr 0xff10.0x6
0ce57e  LAB_0ce57e: bmov 0xfd5c.0xc,0xff10.0x6
0ce582  jb 0xfd52.0x4,0x0ce5d0
0ce586  jmpr cc_UC,0x0ce588
0ce588  LAB_0ce588: jb 0xfd50.0x8,0x0ce5d0
0ce58c  jmpr cc_UC,0x0ce58e
0ce58e  LAB_0ce58e: jb 0xfdf4.0x7,0x0ce5d0
0ce592  jmpr cc_UC,0x0ce594
0ce594  LAB_0ce594: jb 0xfd2c.0x6,0x0ce5d0
0ce598  jmpr cc_UC,0x0ce59a
0ce59a  LAB_0ce59a: jb 0xfd56.0xe,0x0ce5d0
0ce59e  jmpr cc_UC,0x0ce5a0
0ce5a0  LAB_0ce5a0: jb 0xfd18.0xe,0x0ce5d0
0ce5a4  jmpr cc_UC,0x0ce5a6
0ce5a6  LAB_0ce5a6: jb 0xfd5c.0x4,0x0ce5d0
0ce5aa  jmpr cc_UC,0x0ce5ac
0ce5ac  LAB_0ce5ac: jb 0xfd52.0x2,0x0ce5d0
0ce5b0  jmpr cc_UC,0x0ce5b2
0ce5b2  LAB_0ce5b2: jb 0xfd5c.0x3,0x0ce5d0
0ce5b6  jmpr cc_UC,0x0ce5b8
0ce5b8  LAB_0ce5b8: jb 0xfd7e.0x0,0x0ce5d0
0ce5bc  jmpr cc_UC,0x0ce5be
0ce5be  LAB_0ce5be: jb 0xfd52.0x3,0x0ce5d0
0ce5c2  jmpr cc_UC,0x0ce5c4
0ce5c4  LAB_0ce5c4: jnb 0xfd7c.0xb,0x0ce5d4
0ce5c8  jmpr cc_UC,0x0ce5ca
0ce5ca  LAB_0ce5ca: jb 0xfd7c.0xc,0x0ce5d0
0ce5ce  jmpr cc_UC,0x0ce5d4
0ce5d0  LAB_0ce5d0: bset 0xff10.0x6
0ce5d2  jmpr cc_UC,0x0ce5d6
0ce5d4  LAB_0ce5d4: bclr 0xff10.0x6
0ce5d6  LAB_0ce5d6: bmov 0xfd5c.0xd,0xff10.0x6
0ce5da  jb 0xfd52.0x4,0x0ce616
0ce5de  jmpr cc_UC,0x0ce5e0
0ce5e0  LAB_0ce5e0: jb 0xfd50.0x8,0x0ce616
0ce5e4  jmpr cc_UC,0x0ce5e6
0ce5e6  LAB_0ce5e6: jb 0xfd2c.0x6,0x0ce616
0ce5ea  jmpr cc_UC,0x0ce5ec
0ce5ec  LAB_0ce5ec: jb 0xfd18.0xe,0x0ce616
0ce5f0  jmpr cc_UC,0x0ce5f2
0ce5f2  LAB_0ce5f2: jb 0xfd5c.0x4,0x0ce616
0ce5f6  jmpr cc_UC,0x0ce5f8
0ce5f8  LAB_0ce5f8: jb 0xfd52.0x2,0x0ce616
0ce5fc  jmpr cc_UC,0x0ce5fe
0ce5fe  LAB_0ce5fe: jb 0xfd5c.0x3,0x0ce616
0ce602  jmpr cc_UC,0x0ce604
0ce604  LAB_0ce604: jb 0xfdf6.0xe,0x0ce616
0ce608  jmpr cc_UC,0x0ce60a
0ce60a  LAB_0ce60a: jb 0xfd40.0xe,0x0ce616
0ce60e  jmpr cc_UC,0x0ce610
0ce610  LAB_0ce610: jb 0xfdf4.0x7,0x0ce616
0ce614  jmpr cc_UC,0x0ce61a
0ce616  LAB_0ce616: bset 0xff10.0x6
0ce618  jmpr cc_UC,0x0ce61c
0ce61a  LAB_0ce61a: bclr 0xff10.0x6
0ce61c  LAB_0ce61c: bmov 0xfd5c.0xe,0xff10.0x6
0ce620  rets
*/
