// cam_fault_flags_merge @ 0bb51c  (114 bytes)

/* 100ms merges solenoid, cam-sensor, crank & torque-monitor faults into 0xFD40.14/.15 and 0xFD42.0
   (S75 twin 0be89a) */

void cam_fault_flags_merge(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = v_mon_flags_fd5c;
  if ((uVar2 & 0x1000) == 0) {
    uVar2 = v_cam_flags_a;
    v_cam_flags_a = uVar2 & 0x7fff;
    uVar2 = v_cam_flags_b;
    v_cam_flags_b = uVar2 & 0xfffe;
  }
  else {
    uVar2 = v_cam_flags_a;
    v_cam_flags_a = uVar2 | 0x8000;
    uVar2 = v_cam_flags_b;
    v_cam_flags_b = uVar2 | 1;
  }
  uVar2 = v_mon_flags_fd2c;
  if ((((((((uVar2 & 0x40) == 0) && (uVar2 = v_sys_cfg_flags, (uVar2 & 0x80) == 0)) &&
         (cVar1 = DAT_00cc60, cVar1 == '\0')) &&
        ((cVar1 = DAT_00cd76, cVar1 == '\0' && (cVar1 = DAT_00cc61, cVar1 == '\0')))) &&
       ((cVar1 = DAT_00cd77, cVar1 == '\0' &&
        ((cVar1 = DAT_00cc67, cVar1 == '\0' && (cVar1 = DAT_00cd7d, cVar1 == '\0')))))) &&
      (uVar2 = v_cam_flags_a, (uVar2 & 0x1000) == 0)) &&
     ((((uVar2 = v_cam_flags_a, (uVar2 & 0x2000) == 0 && (uVar2 = DAT_00fd72, (uVar2 & 0x100) == 0))
       && (uVar2 = DAT_00fd72, (uVar2 & 0x200) == 0)) &&
      (((uVar2 = v_air_maf_fault_flags, (uVar2 & 0x100) == 0 &&
        (uVar2 = v_mon_flags_fd52, (uVar2 & 0x10) == 0)) &&
       ((uVar2 = v_mon_flags_fd52, (uVar2 & 4) == 0 &&
        ((uVar2 = v_mon_tq_flags, (uVar2 & 0x10) == 0 &&
         (uVar2 = v_vss_tc_flags, (uVar2 & 0x10) == 0)))))))))) {
    uVar2 = v_cam_flags_a;
    v_cam_flags_a = uVar2 & 0xbfff;
    return;
  }
  uVar2 = v_cam_flags_a;
  v_cam_flags_a = uVar2 | 0x4000;
  return;
}


/* ---- disassembly ----
0bb51c  jnb 0xfd5c.0xc,0x0bb526
0bb520  bset 0xfd40.0xf
0bb522  bset 0xfd42.0x0
0bb524  jmpr cc_UC,0x0bb52a
0bb526  LAB_0bb526: bclr 0xfd40.0xf
0bb528  bclr 0xfd42.0x0
0bb52a  LAB_0bb52a: jb 0xfd2c.0x6,0x0bb586
0bb52e  jb 0xfdf4.0x7,0x0bb586
0bb532  movb RL4,0xcc60
0bb536  cmpb RL4,#0x0
0bb538  jmpr cc_NE,0x0bb586
0bb53a  movb RL5,0xcd76
0bb53e  cmpb RL5,#0x0
0bb540  jmpr cc_NE,0x0bb586
0bb542  movb RL3,0xcc61
0bb546  cmpb RL3,#0x0
0bb548  jmpr cc_NE,0x0bb586
0bb54a  movb RL2,0xcd77
0bb54e  cmpb RL2,#0x0
0bb550  jmpr cc_NE,0x0bb586
0bb552  movb RL1,0xcc67
0bb556  cmpb RL1,#0x0
0bb558  jmpr cc_NE,0x0bb586
0bb55a  movb RL4,0xcd7d
0bb55e  cmpb RL4,#0x0
0bb560  jmpr cc_NE,0x0bb586
0bb562  jb 0xfd40.0xc,0x0bb586
0bb566  jb 0xfd40.0xd,0x0bb586
0bb56a  jb 0xfd72.0x8,0x0bb586
0bb56e  jb 0xfd72.0x9,0x0bb586
0bb572  jb 0xfd50.0x8,0x0bb586
0bb576  jb 0xfd52.0x4,0x0bb586
0bb57a  jb 0xfd52.0x2,0x0bb586
0bb57e  jb 0xfd84.0x4,0x0bb586
0bb582  jnb 0xfd8c.0x4,0x0bb58a
0bb586  LAB_0bb586: bset 0xfd40.0xe
0bb588  rets
0bb58a  LAB_0bb58a: bclr 0xfd40.0xe
0bb58c  rets
*/
