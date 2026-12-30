// sens_pedal_corr_stat_diag @ 0d0cda  (424 bytes)

/* Called by 0d04d4: checks static |APP1-APP2| (0xD216) vs dynamic slew-weighted tolerance (0x936EA
   * 5-pass slew / 100 + 0xF1D7A>>6) -> DTC 0x2F via 0ae28c */

void sens_pedal_corr_stat_diag(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  short sVar6;
  ushort uVar7;
  
  uVar1 = v_mon_ped_flags;
  if (((uVar1 & 0x80) == 0) || (uVar1 = v_pedal_flags_a, (uVar1 & 0x4000) != 0)) {
    uVar7 = 0;
    uVar1 = v_pedal_flags_b;
    v_pedal_flags_b = uVar1 & 0xbfff;
  }
  else {
    uVar1 = v_pedal_flags_b;
    v_pedal_flags_b = uVar1 | 0x4000;
    uVar7 = 0x10;
    uVar5 = v_app1_raw_10b;
    uVar2 = v_app2_raw_10b;
    uVar5 = lib_absdiff_u16(uVar5,uVar2);
    DAT_00d216 = uVar5;
    uVar1 = DAT_00d228;
    uVar3 = DAT_00d232;
    uVar4 = DAT_00d232;
    if (uVar1 == uVar4 || uVar1 < uVar3) {
      uVar5 = DAT_00d232;
    }
    else {
      uVar5 = DAT_00d228;
    }
    DAT_00d21e = uVar5;
    lib_map1d_u8_x16(0x76ea,uVar5);
    uVar1 = DAT_00d22a;
    uVar3 = DAT_00d234;
    uVar4 = DAT_00d234;
    if (uVar1 == uVar4 || uVar1 < uVar3) {
      uVar5 = DAT_00d234;
    }
    else {
      uVar5 = DAT_00d22a;
    }
    uVar5 = DAT_00d21e;
    uVar1 = DAT_00d22c;
    uVar3 = DAT_00d236;
    uVar4 = DAT_00d236;
    if (uVar1 == uVar4 || uVar1 < uVar3) {
      uVar5 = DAT_00d236;
    }
    else {
      uVar5 = DAT_00d22c;
    }
    uVar1 = DAT_00d22e;
    uVar3 = DAT_00d238;
    uVar4 = DAT_00d238;
    if (uVar1 == uVar4 || uVar1 < uVar3) {
      uVar5 = DAT_00d238;
    }
    else {
      uVar5 = DAT_00d22e;
    }
    uVar1 = DAT_00d230;
    uVar3 = DAT_00d23a;
    uVar4 = DAT_00d23a;
    if (uVar1 == uVar4 || uVar1 < uVar3) {
      uVar5 = DAT_00d23a;
    }
    else {
      uVar5 = DAT_00d230;
    }
    sVar6 = lib_rt_div_u32();
    uVar1 = sVar6 + (c_ped_corr_stat_tol >> 6);
    DAT_00d214 = uVar1;
    if (0x3ff < uVar1) {
      DAT_00d214 = 0x3ff;
    }
    uVar4 = DAT_00d216;
    uVar1 = DAT_00d214;
    uVar3 = DAT_00d214;
    if (uVar4 == uVar3 || uVar4 < uVar1) {
      uVar1 = v_pedal_flags_b;
      v_pedal_flags_b = uVar1 & 0xbfff;
    }
    else {
      uVar7 = 0x11;
    }
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_0924f2 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_0924f2 & 0x3fff) + 0xf0000) & 0xffef | (uVar7 >> 4) << 4;
  if ((uVar7 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_0924f2 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar7 & 0xf) != 0)))) {
    obd_fault_report_deb(0x2f,uVar7,DAT_0f173d,DAT_0f1793,1);
    uVar5 = PSW;
  }
  uVar5 = PSW;
  uVar1 = PSW;
  uVar7 = PSW;
  PSW = uVar7 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar5 = v_pedal_flags_a;
  uVar7 = PSW;
  uVar1 = v_pedal_flags_a;
  v_pedal_flags_a = uVar1 & 0xdfff | ((uVar7 & 0x40) >> 6) << 0xd;
  uVar5 = PSW;
  uVar1 = PSW;
  uVar7 = PSW;
  PSW = uVar7 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar5 = v_pedal_flags_b;
  uVar7 = PSW;
  uVar1 = v_pedal_flags_b;
  v_pedal_flags_b = uVar1 & 0xfff7 | ((uVar7 & 0x40) >> 6) << 3;
  DAT_00e2dc = (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_0924f2 & 0x3fff) + 0xf0000) & 0xf;
  uVar1 = v_pedal_flags_a;
  if ((uVar1 & 0x2000) != 0) {
    uVar1 = v_pedal_flags_b;
    v_pedal_flags_b = uVar1 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
0d0cda  mov [-r0],r9
0d0cdc  jb 0xfd64.0x7,0x0d0ce4
0d0ce0  jmpa cc_UC,0x0d0de2
0d0ce4  LAB_0d0ce4: jnb 0xfd60.0xe,0x0d0cec
0d0ce8  jmpa cc_UC,0x0d0de2
0d0cec  LAB_0d0cec: bset 0xfd62.0xe
0d0cee  mov r9,#0x10
0d0cf2  mov r12,0xd1fe
0d0cf6  mov r13,0xd200
0d0cfa  calls 0x099070
0d0cfe  mov 0xd216,r4
0d0d02  mov r5,0xd228
0d0d06  cmp r5,0xd232
0d0d0a  jmpr cc_ULE,0x0d0d14
0d0d0c  jmpr cc_UC,0x0d0d0e
0d0d0e  LAB_0d0d0e: mov r4,0xd228
0d0d12  jmpr cc_UC,0x0d0d18
0d0d14  LAB_0d0d14: mov r4,0xd232
0d0d18  LAB_0d0d18: mov 0xd21e,r4
0d0d1c  mov r12,#0x76ea
0d0d20  mov r13,r4
0d0d22  calls 0x098116
0d0d26  movbz r4,RL4
0d0d28  mov [-r0],r4
0d0d2a  mov [-r0],r5
0d0d2c  mov r4,0xd22a
0d0d30  cmp r4,0xd234
0d0d34  jmpr cc_ULE,0x0d0d3e
0d0d36  jmpr cc_UC,0x0d0d38
0d0d38  LAB_0d0d38: mov r4,0xd22a
0d0d3c  jmpr cc_UC,0x0d0d42
0d0d3e  LAB_0d0d3e: mov r4,0xd234
0d0d42  LAB_0d0d42: add r4,0xd21e
0d0d46  mov [-r0],r4
0d0d48  mov r4,0xd22c
0d0d4c  cmp r4,0xd236
0d0d50  jmpr cc_ULE,0x0d0d5a
0d0d52  jmpr cc_UC,0x0d0d54
0d0d54  LAB_0d0d54: mov r4,0xd22c
0d0d58  jmpr cc_UC,0x0d0d5e
0d0d5a  LAB_0d0d5a: mov r4,0xd236
0d0d5e  LAB_0d0d5e: mov r5,[r0+]
0d0d60  add r5,r4
0d0d62  mov [-r0],r5
0d0d64  mov r4,0xd22e
0d0d68  cmp r4,0xd238
0d0d6c  jmpr cc_ULE,0x0d0d76
0d0d6e  jmpr cc_UC,0x0d0d70
0d0d70  LAB_0d0d70: mov r4,0xd22e
0d0d74  jmpr cc_UC,0x0d0d7a
0d0d76  LAB_0d0d76: mov r4,0xd238
0d0d7a  LAB_0d0d7a: mov r5,[r0+]
0d0d7c  add r5,r4
0d0d7e  mov [-r0],r5
0d0d80  mov r4,0xd230
0d0d84  cmp r4,0xd23a
0d0d88  jmpr cc_ULE,0x0d0d92
0d0d8a  jmpr cc_UC,0x0d0d8c
0d0d8c  LAB_0d0d8c: mov r4,0xd230
0d0d90  jmpr cc_UC,0x0d0d96
0d0d92  LAB_0d0d92: mov r4,0xd23a
0d0d96  LAB_0d0d96: mov r5,[r0+]
0d0d98  add r5,r4
0d0d9a  mov r10,r5
0d0d9c  mov r5,[r0+]
0d0d9e  mov r4,[r0+]
0d0da0  mulu r4,r10
0d0da2  mov r5,0xfe0c
0d0da6  mov r4,0xfe0e
0d0daa  mov r10,#0x64
0d0dae  mov r11,#0x0
0d0db0  calls 0x0df670
0d0db4  mov r5,0x1d7a
0d0db8  shr r5,#0x6
0d0dba  add r4,r5
0d0dbc  mov 0xd214,r4
0d0dc0  cmp r4,#0x3ff
0d0dc4  jmpr cc_ULE,0x0d0dce
0d0dc6  mov r5,#0x3ff
0d0dca  mov 0xd214,r5
0d0dce  LAB_0d0dce: mov r4,0xd216
0d0dd2  cmp r4,0xd214
0d0dd6  jmpr cc_ULE,0x0d0dde
0d0dd8  mov r9,#0x11
0d0ddc  jmpr cc_UC,0x0d0de6
0d0dde  LAB_0d0dde: bclr 0xfd62.0xe
0d0de0  jmpr cc_UC,0x0d0de6
0d0de2  LAB_0d0de2: mov r9,#0x0
0d0de4  bclr 0xfd62.0xe
0d0de6  LAB_0d0de6: mov r4,#0x10
0d0dea  and r4,r9
0d0dec  shr r4,#0x4
0d0dee  mov r5,0x64f2
0d0df2  and r4,#0x1
0d0df4  shl r4,#0x4
0d0df6  mov r2,[r5]
0d0df8  and r2,#0xffef
0d0dfc  or r2,r4
0d0dfe  shr r4,#0x4
0d0e00  mov [r5],r2
0d0e02  cmp r4,#0x0
0d0e04  jmpr cc_EQ,0x0d0e44
0d0e06  jmpr cc_UC,0x0d0e08
0d0e08  LAB_0d0e08: mov r4,0x64f2
0d0e0c  mov r5,[r4]
0d0e0e  jnb r5.0x9,0x0d0e22
0d0e12  jmpr cc_UC,0x0d0e14
0d0e14  LAB_0d0e14: mov r4,#0xf
0d0e16  and r4,r9
0d0e18  cmp r4,#0x0
0d0e1a  jmpr cc_NE,0x0d0e22
0d0e1c  jmpr cc_UC,0x0d0e1e
0d0e1e  LAB_0d0e1e: movb RL4,#0x0
0d0e20  jmpr cc_UC,0x0d0e40
0d0e22  LAB_0d0e22: mov r4,#0x1
0d0e24  mov [-r0],r4
0d0e26  mov r12,#0x2f
0d0e2a  mov r13,r9
0d0e2c  movbz r14,0x173d
0d0e30  movbz r15,0x1793
0d0e34  calls 0x0ae28c
0d0e38  add r0,#0x2
0d0e3a  movb RL4,#0x0
0d0e3c  bmov r4.0x0,0xff10.0x6
0d0e40  LAB_0d0e40: movbs r4,RL4
0d0e42  jmpr cc_UC,0x0d0e50
0d0e44  LAB_0d0e44: mov r4,0x64f2
0d0e48  mov r5,[r4]
0d0e4a  shr r5,#0x8
0d0e4c  and r5,#0x1
0d0e4e  mov r4,r5
0d0e50  LAB_0d0e50: cmp r4,#0x0
0d0e52  bmovn 0xff10.0x6,0xff10.0x3
0d0e56  bmov 0xfd60.0xd,0xff10.0x6
0d0e5a  mov r4,0x64f2
0d0e5e  mov r5,[r4]
0d0e60  shr r5,#0x4
0d0e62  and r5,#0x1
0d0e64  cmp r5,#0x0
0d0e66  bmovn 0xff10.0x6,0xff10.0x3
0d0e6a  bmov 0xfd62.0x3,0xff10.0x6
0d0e6e  mov r5,[r4]
0d0e70  and r5,#0xf
0d0e74  movb 0xe2dc,RL5
0d0e78  jnb 0xfd60.0xd,0x0d0e7e
0d0e7c  bclr 0xfd62.0xe
0d0e7e  LAB_0d0e7e: mov r9,[r0+]
0d0e80  ret
*/
