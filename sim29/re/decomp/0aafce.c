// crk_diag_boot_init @ 0aafce  (176 bytes)

/* Boot init (0dd90c): loads 4 CKP DTC states into 0xFD2C.2/.3/.4 & 0xFDF4.14, updates combined
   fault 0xFD2C.6 & limp flag v_cam_crk_flags.10 (0xF225E), requests first ADC ch13 inject (0x4000),
   clears 0xCA36..3A */

void crk_diag_boot_init(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar3 = PSW;
  uVar1 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar1 & 0xfffb | ((uVar3 & 0x40) >> 6) << 2;
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar3 = PSW;
  uVar1 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar1 & 0xfff7 | ((uVar3 & 0x40) >> 6) << 3;
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar3 = PSW;
  uVar1 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar1 & 0xffef | ((uVar3 & 0x40) >> 6) << 4;
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar3 = PSW;
  uVar1 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar1 & 0xbfff | ((uVar3 & 0x40) >> 6) << 0xe;
  uVar1 = v_mon_flags_fd2c;
  if (((((uVar1 & 0x10) == 0) && (uVar1 = v_mon_flags_fd2c, (uVar1 & 8) == 0)) &&
      (uVar1 = v_mon_flags_fd2c, (uVar1 & 4) == 0)) &&
     (uVar1 = v_sys_cfg_flags, (uVar1 & 0x4000) == 0)) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar3 = PSW;
  uVar1 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar1 & 0xffbf | uVar3 & 0x40;
  uVar1 = v_mon_flags_fd2c;
  if ((((uVar1 & 0x10) == 0) && (uVar1 = v_mon_flags_fd2c, (uVar1 & 4) == 0)) ||
     (c_ckp_limp_bypass != '\0')) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar2 = v_cam_crk_flags;
  uVar3 = PSW;
  uVar1 = v_cam_crk_flags;
  v_cam_crk_flags = uVar1 & 0xfbff | ((uVar3 & 0x40) >> 6) << 10;
  io_adc_inject_req(0x4000);
  v_ckp_adc_cnt = 0;
  v_ckp_adc_max = 0;
  v_ckp_adc_pp = 0;
  v_ckp_adc_min = 0x3ff;
  return;
}


/* ---- disassembly ----
0aafce  mov r4,0x63e4
0aafd2  mov r5,[r4]
0aafd4  shr r5,#0x8
0aafd6  and r5,#0x1
0aafd8  cmp r5,#0x0
0aafda  bmovn 0xff10.0x6,0xff10.0x3
0aafde  bmov 0xfd2c.0x2,0xff10.0x6
0aafe2  mov r5,0x63f8
0aafe6  mov r2,[r5]
0aafe8  shr r2,#0x8
0aafea  and r2,#0x1
0aafec  cmp r2,#0x0
0aafee  bmovn 0xff10.0x6,0xff10.0x3
0aaff2  bmov 0xfd2c.0x3,0xff10.0x6
0aaff6  mov r2,0x63ee
0aaffa  mov r3,[r2]
0aaffc  shr r3,#0x8
0aaffe  and r3,#0x1
0ab000  cmp r3,#0x0
0ab002  bmovn 0xff10.0x6,0xff10.0x3
0ab006  bmov 0xfd2c.0x4,0xff10.0x6
0ab00a  mov r3,0x63da
0ab00e  mov r1,[r3]
0ab010  shr r1,#0x8
0ab012  and r1,#0x1
0ab014  cmp r1,#0x0
0ab016  bmovn 0xff10.0x6,0xff10.0x3
0ab01a  bmov 0xfdf4.0xe,0xff10.0x6
0ab01e  jb 0xfd2c.0x4,0x0ab036
0ab022  jmpr cc_UC,0x0ab024
0ab024  LAB_0ab024: jb 0xfd2c.0x3,0x0ab036
0ab028  jmpr cc_UC,0x0ab02a
0ab02a  LAB_0ab02a: jb 0xfd2c.0x2,0x0ab036
0ab02e  jmpr cc_UC,0x0ab030
0ab030  LAB_0ab030: jb 0xfdf4.0xe,0x0ab036
0ab034  jmpr cc_UC,0x0ab03a
0ab036  LAB_0ab036: bset 0xff10.0x6
0ab038  jmpr cc_UC,0x0ab03c
0ab03a  LAB_0ab03a: bclr 0xff10.0x6
0ab03c  LAB_0ab03c: bmov 0xfd2c.0x6,0xff10.0x6
0ab040  jb 0xfd2c.0x4,0x0ab04c
0ab044  jmpr cc_UC,0x0ab046
0ab046  LAB_0ab046: jb 0xfd2c.0x2,0x0ab04c
0ab04a  jmpr cc_UC,0x0ab05a
0ab04c  LAB_0ab04c: movb RL4,0x225e
0ab050  cmpb RL4,#0x0
0ab052  jmpr cc_EQ,0x0ab056
0ab054  jmpr cc_UC,0x0ab05a
0ab056  LAB_0ab056: bset 0xff10.0x6
0ab058  jmpr cc_UC,0x0ab05c
0ab05a  LAB_0ab05a: bclr 0xff10.0x6
0ab05c  LAB_0ab05c: bmov 0xfda6.0xa,0xff10.0x6
0ab060  mov r12,#0x4000
0ab064  calls 0x0e318c
0ab068  movb 0xe0f1,0xff1c
0ab06c  mov 0xca36,0xff1c
0ab070  mov 0xca3a,0xff1c
0ab074  mov r4,#0x3ff
0ab078  mov 0xca38,r4
0ab07c  rets
*/
