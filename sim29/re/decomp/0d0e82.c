// sens_pedal_corr_dyn_diag @ 0d0e82  (320 bytes)

/* Called by 0d04d4: checks dynamic 4-pass slew divergence PT1(0xD218) vs 0xF1D78>>6 when min slew <
   0xF1D76 -> DTC 0x2E via 0ae28c */

void sens_pedal_corr_dyn_diag(void)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  ushort uVar7;
  undefined2 uVar8;
  ushort uVar9;
  
  uVar7 = v_mon_ped_flags;
  if (((uVar7 & 0x80) == 0) || (uVar7 = v_pedal_flags_a, (uVar7 & 0x2000) != 0)) {
    uVar9 = 0;
    uVar7 = v_pedal_flags_b;
    v_pedal_flags_b = uVar7 & 0x7fff;
  }
  else {
    uVar7 = v_pedal_flags_b;
    v_pedal_flags_b = uVar7 | 0x8000;
    uVar9 = 0x10;
    sVar3 = DAT_00d228;
    sVar4 = DAT_00d22a;
    sVar5 = DAT_00d22c;
    sVar6 = DAT_00d22e;
    uVar7 = sVar3 + sVar4 + sVar5 + sVar6;
    DAT_00d21a = uVar7;
    sVar3 = DAT_00d232;
    sVar4 = DAT_00d234;
    sVar5 = DAT_00d236;
    sVar6 = DAT_00d238;
    DAT_00d21c = sVar3 + sVar4 + sVar5 + sVar6;
    uVar1 = DAT_00d21c;
    if (uVar7 < uVar1) {
      uVar7 = DAT_00d21a;
    }
    else {
      uVar7 = DAT_00d21c;
    }
    if (uVar7 < c_ped_corr_dyn_max) {
      uVar8 = DAT_00d21a;
      uVar2 = DAT_00d21c;
      uVar7 = lib_absdiff_u16(uVar8,uVar2);
      DAT_00d222 = uVar7;
      if (0x3ff < uVar7) {
        DAT_00d222 = 0x3ff;
      }
      uVar8 = DAT_00d218;
      uVar2 = DAT_00d222;
      uVar8 = lib_lerp_u16(uVar8,uVar2,(ushort)(byte)PTR_DAT_0f19d4 << 8);
      DAT_00d218 = uVar8;
    }
    else {
      DAT_00d218 = 0;
    }
    uVar7 = DAT_00d218;
    if (c_ped_corr_dyn_tol >> 6 < uVar7) {
      uVar9 = 0x11;
    }
    else {
      uVar7 = v_pedal_flags_b;
      v_pedal_flags_b = uVar7 & 0x7fff;
    }
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_0924e8 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_0924e8 & 0x3fff) + 0xf0000) & 0xffef | (uVar9 >> 4) << 4;
  if ((uVar9 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_0924e8 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar9 & 0xf) != 0)))) {
    obd_fault_report_deb(0x2e,uVar9,DAT_0f173c,DAT_0f1792,1);
    uVar8 = PSW;
  }
  uVar8 = PSW;
  uVar7 = PSW;
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
  uVar8 = v_pedal_flags_a;
  uVar1 = PSW;
  uVar7 = v_pedal_flags_a;
  v_pedal_flags_a = uVar7 & 0xbfff | ((uVar1 & 0x40) >> 6) << 0xe;
  uVar8 = PSW;
  uVar7 = PSW;
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
  uVar8 = v_pedal_flags_b;
  uVar1 = PSW;
  uVar7 = v_pedal_flags_b;
  v_pedal_flags_b = uVar7 & 0xffef | ((uVar1 & 0x40) >> 6) << 4;
  DAT_00e2dd = (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_0924e8 & 0x3fff) + 0xf0000) & 0xf;
  uVar7 = v_pedal_flags_a;
  if ((uVar7 & 0x4000) != 0) {
    uVar7 = v_pedal_flags_b;
    v_pedal_flags_b = uVar7 & 0x7fff;
  }
  return;
}


/* ---- disassembly ----
0d0e82  mov [-r0],r9
0d0e84  jnb 0xfd64.0x7,0x0d0f22
0d0e88  jb 0xfd60.0xd,0x0d0f22
0d0e8c  bset 0xfd62.0xf
0d0e8e  mov r9,#0x10
0d0e92  mov r4,0xd228
0d0e96  add r4,0xd22a
0d0e9a  add r4,0xd22c
0d0e9e  add r4,0xd22e
0d0ea2  mov 0xd21a,r4
0d0ea6  mov r5,0xd232
0d0eaa  add r5,0xd234
0d0eae  add r5,0xd236
0d0eb2  add r5,0xd238
0d0eb6  mov 0xd21c,r5
0d0eba  cmp r4,0xd21c
0d0ebe  jmpr cc_NC,0x0d0ec8
0d0ec0  jmpr cc_UC,0x0d0ec2
0d0ec2  LAB_0d0ec2: mov r4,0xd21a
0d0ec6  jmpr cc_UC,0x0d0ecc
0d0ec8  LAB_0d0ec8: mov r4,0xd21c
0d0ecc  LAB_0d0ecc: cmp r4,0x1d76
0d0ed0  jmpr cc_NC,0x0d0f08
0d0ed2  mov r12,0xd21a
0d0ed6  mov r13,0xd21c
0d0eda  calls 0x099070
0d0ede  mov 0xd222,r4
0d0ee2  cmp r4,#0x3ff
0d0ee6  jmpr cc_ULE,0x0d0ef0
0d0ee8  mov r5,#0x3ff
0d0eec  mov 0xd222,r5
0d0ef0  LAB_0d0ef0: mov r12,0xd218
0d0ef4  mov r13,0xd222
0d0ef8  movbz r14,0x19d4
0d0efc  shl r14,#0x8
0d0efe  calls 0x098580
0d0f02  mov 0xd218,r4
0d0f06  jmpr cc_UC,0x0d0f0c
0d0f08  LAB_0d0f08: mov 0xd218,0xff1c
0d0f0c  LAB_0d0f0c: mov r4,0x1d78
0d0f10  shr r4,#0x6
0d0f12  cmp r4,0xd218
0d0f16  jmpr cc_NC,0x0d0f1e
0d0f18  mov r9,#0x11
0d0f1c  jmpr cc_UC,0x0d0f26
0d0f1e  LAB_0d0f1e: bclr 0xfd62.0xf
0d0f20  jmpr cc_UC,0x0d0f26
0d0f22  LAB_0d0f22: mov r9,#0x0
0d0f24  bclr 0xfd62.0xf
0d0f26  LAB_0d0f26: mov r4,#0x10
0d0f2a  and r4,r9
0d0f2c  shr r4,#0x4
0d0f2e  mov r5,0x64e8
0d0f32  and r4,#0x1
0d0f34  shl r4,#0x4
0d0f36  mov r2,[r5]
0d0f38  and r2,#0xffef
0d0f3c  or r2,r4
0d0f3e  shr r4,#0x4
0d0f40  mov [r5],r2
0d0f42  cmp r4,#0x0
0d0f44  jmpr cc_EQ,0x0d0f84
0d0f46  jmpr cc_UC,0x0d0f48
0d0f48  LAB_0d0f48: mov r4,0x64e8
0d0f4c  mov r5,[r4]
0d0f4e  jnb r5.0x9,0x0d0f62
0d0f52  jmpr cc_UC,0x0d0f54
0d0f54  LAB_0d0f54: mov r4,#0xf
0d0f56  and r4,r9
0d0f58  cmp r4,#0x0
0d0f5a  jmpr cc_NE,0x0d0f62
0d0f5c  jmpr cc_UC,0x0d0f5e
0d0f5e  LAB_0d0f5e: movb RL4,#0x0
0d0f60  jmpr cc_UC,0x0d0f80
0d0f62  LAB_0d0f62: mov r4,#0x1
0d0f64  mov [-r0],r4
0d0f66  mov r12,#0x2e
0d0f6a  mov r13,r9
0d0f6c  movbz r14,0x173c
0d0f70  movbz r15,0x1792
0d0f74  calls 0x0ae28c
0d0f78  add r0,#0x2
0d0f7a  movb RL4,#0x0
0d0f7c  bmov r4.0x0,0xff10.0x6
0d0f80  LAB_0d0f80: movbs r4,RL4
0d0f82  jmpr cc_UC,0x0d0f90
0d0f84  LAB_0d0f84: mov r4,0x64e8
0d0f88  mov r5,[r4]
0d0f8a  shr r5,#0x8
0d0f8c  and r5,#0x1
0d0f8e  mov r4,r5
0d0f90  LAB_0d0f90: cmp r4,#0x0
0d0f92  bmovn 0xff10.0x6,0xff10.0x3
0d0f96  bmov 0xfd60.0xe,0xff10.0x6
0d0f9a  mov r4,0x64e8
0d0f9e  mov r5,[r4]
0d0fa0  shr r5,#0x4
0d0fa2  and r5,#0x1
0d0fa4  cmp r5,#0x0
0d0fa6  bmovn 0xff10.0x6,0xff10.0x3
0d0faa  bmov 0xfd62.0x4,0xff10.0x6
0d0fae  mov r5,[r4]
0d0fb0  and r5,#0xf
0d0fb4  movb 0xe2dd,RL5
0d0fb8  jnb 0xfd60.0xe,0x0d0fbe
0d0fbc  bclr 0xfd62.0xf
0d0fbe  LAB_0d0fbe: mov r9,[r0+]
0d0fc0  ret
*/
