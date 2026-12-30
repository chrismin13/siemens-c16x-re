// crk_diag_kl15_init @ 0ab098  (148 bytes)

/* KL15-on init (0ddb62): refreshes CKP DTC status flags 0xFD2C.2/.3/.4, 0xFDF4.14, combined
   0xFD2C.6, and limp flag v_cam_crk_flags.10 */

void crk_diag_kl15_init(void)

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
  return;
}


/* ---- disassembly ----
0ab098  mov r4,0x63e4
0ab09c  mov r5,[r4]
0ab09e  shr r5,#0x8
0ab0a0  and r5,#0x1
0ab0a2  cmp r5,#0x0
0ab0a4  bmovn 0xff10.0x6,0xff10.0x3
0ab0a8  bmov 0xfd2c.0x2,0xff10.0x6
0ab0ac  mov r5,0x63f8
0ab0b0  mov r2,[r5]
0ab0b2  shr r2,#0x8
0ab0b4  and r2,#0x1
0ab0b6  cmp r2,#0x0
0ab0b8  bmovn 0xff10.0x6,0xff10.0x3
0ab0bc  bmov 0xfd2c.0x3,0xff10.0x6
0ab0c0  mov r2,0x63ee
0ab0c4  mov r3,[r2]
0ab0c6  shr r3,#0x8
0ab0c8  and r3,#0x1
0ab0ca  cmp r3,#0x0
0ab0cc  bmovn 0xff10.0x6,0xff10.0x3
0ab0d0  bmov 0xfd2c.0x4,0xff10.0x6
0ab0d4  mov r3,0x63da
0ab0d8  mov r1,[r3]
0ab0da  shr r1,#0x8
0ab0dc  and r1,#0x1
0ab0de  cmp r1,#0x0
0ab0e0  bmovn 0xff10.0x6,0xff10.0x3
0ab0e4  bmov 0xfdf4.0xe,0xff10.0x6
0ab0e8  jb 0xfd2c.0x4,0x0ab100
0ab0ec  jmpr cc_UC,0x0ab0ee
0ab0ee  LAB_0ab0ee: jb 0xfd2c.0x3,0x0ab100
0ab0f2  jmpr cc_UC,0x0ab0f4
0ab0f4  LAB_0ab0f4: jb 0xfd2c.0x2,0x0ab100
0ab0f8  jmpr cc_UC,0x0ab0fa
0ab0fa  LAB_0ab0fa: jb 0xfdf4.0xe,0x0ab100
0ab0fe  jmpr cc_UC,0x0ab104
0ab100  LAB_0ab100: bset 0xff10.0x6
0ab102  jmpr cc_UC,0x0ab106
0ab104  LAB_0ab104: bclr 0xff10.0x6
0ab106  LAB_0ab106: bmov 0xfd2c.0x6,0xff10.0x6
0ab10a  jb 0xfd2c.0x4,0x0ab116
0ab10e  jmpr cc_UC,0x0ab110
0ab110  LAB_0ab110: jb 0xfd2c.0x2,0x0ab116
0ab114  jmpr cc_UC,0x0ab124
0ab116  LAB_0ab116: movb RL4,0x225e
0ab11a  cmpb RL4,#0x0
0ab11c  jmpr cc_EQ,0x0ab120
0ab11e  jmpr cc_UC,0x0ab124
0ab120  LAB_0ab120: bset 0xff10.0x6
0ab122  jmpr cc_UC,0x0ab126
0ab124  LAB_0ab124: bclr 0xff10.0x6
0ab126  LAB_0ab126: bmov 0xfda6.0xa,0xff10.0x6
0ab12a  rets
*/
