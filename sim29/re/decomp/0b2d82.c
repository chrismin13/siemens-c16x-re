// ign_cyl_angle_final_lo @ 0b2d82  (858 bytes)

/* Normal-running per-cylinder final spark angle (0d275c & 0b30dc <3040 rpm): base 0xE171 + knock
   0xE1FA..FD + trims, clamp [0xE15E, max(0xE164,0xE15E)] (homolog S75 0dc0f0) */

void ign_cyl_angle_final_lo(void)

{
  byte bVar1;
  ushort uVar2;
  char cVar3;
  char cVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  undefined1 uVar10;
  undefined2 uVar11;
  ushort local_a;
  
  uVar2 = v_ign_flags_a;
  if ((uVar2 & 0x1000) == 0) {
    bVar5 = v_ign_tq_angle_cap;
    bVar8 = v_ign_min_angle;
    bVar9 = v_ign_min_angle;
    if (bVar5 == bVar9 || bVar5 < bVar8) {
      uVar10 = v_ign_min_angle;
    }
    else {
      uVar10 = v_ign_tq_angle_cap;
    }
    DAT_00e14d = uVar10;
    if (c_ign_fixed_angle_en == '\0') {
      cVar3 = lib_add_sat_s8((short)c_ign_ofs_cyl1,(short)c_ign_ofs_all);
      cVar4 = v_knk_final_ret;
      cVar4 = lib_add_sat_s8((short)cVar4,(short)cVar3);
      uVar10 = v_ign_base_sum;
      uVar10 = lib_add_u8_s8_sat_u8(uVar10,(short)cVar4);
      DAT_00e155 = uVar10;
      bVar5 = v_ign_min_angle;
      bVar8 = DAT_00e155;
      bVar9 = DAT_00e155;
      if (bVar5 == bVar9 || bVar5 < bVar8) {
        bVar8 = DAT_00e155;
      }
      else {
        bVar8 = v_ign_min_angle;
      }
      if (cVar3 == '\0') {
        bVar9 = DAT_00e14d;
        if (bVar9 <= bVar8) {
          bVar8 = DAT_00e14d;
        }
        v_ign_angle_cyl_int = bVar8;
      }
      else {
        uVar10 = DAT_00e155;
        v_ign_angle_cyl_int = uVar10;
      }
      bVar8 = v_ign_angle_cyl_int;
      bVar9 = v_ign_angle_cyl_int;
      v_ign_angle_comp = ~bVar9;
      uVar10 = v_ign_angle_cyl_int;
      bVar9 = lib_add_u8_s8_sat_u8(uVar10,(short)DAT_00f533);
      uVar10 = lib_sub_sat_u8(~bVar9,5);
      uVar11 = lib_mul_u16_shr16(uVar10,0x9999);
      v_ign_angle_cyl = lib_min_u16(uVar11,0x90);
      cVar3 = lib_add_sat_s8((short)DAT_0f1a83,(short)c_ign_ofs_all);
      cVar4 = DAT_00e1fb;
      cVar4 = lib_add_sat_s8((short)cVar4,(short)cVar3);
      uVar10 = v_ign_base_sum;
      uVar10 = lib_add_u8_s8_sat_u8(uVar10,(short)cVar4);
      DAT_00e156 = uVar10;
      bVar6 = v_ign_min_angle;
      bVar9 = DAT_00e156;
      bVar5 = DAT_00e156;
      if (bVar6 == bVar5 || bVar6 < bVar9) {
        bVar9 = DAT_00e156;
      }
      else {
        bVar9 = v_ign_min_angle;
      }
      if (cVar3 == '\0') {
        bVar5 = DAT_00e14d;
        if (bVar5 <= bVar9) {
          bVar9 = DAT_00e14d;
        }
        DAT_00e14a = bVar9;
      }
      else {
        uVar10 = DAT_00e156;
        DAT_00e14a = uVar10;
      }
      bVar9 = DAT_00e14a;
      bVar5 = DAT_00e14a;
      DAT_00f530 = ~bVar5;
      uVar10 = DAT_00e14a;
      bVar5 = lib_add_u8_s8_sat_u8(uVar10,(short)DAT_00f533);
      uVar10 = lib_sub_sat_u8(~bVar5,5);
      uVar11 = lib_mul_u16_shr16(uVar10,0x9999);
      DAT_00f535 = lib_min_u16(uVar11,0x90);
      cVar3 = lib_add_sat_s8((short)DAT_0f1a84,(short)c_ign_ofs_all);
      cVar4 = DAT_00e1fc;
      cVar4 = lib_add_sat_s8((short)cVar4,(short)cVar3);
      uVar10 = v_ign_base_sum;
      uVar10 = lib_add_u8_s8_sat_u8(uVar10,(short)cVar4);
      DAT_00e157 = uVar10;
      bVar7 = v_ign_min_angle;
      bVar5 = DAT_00e157;
      bVar6 = DAT_00e157;
      if (bVar7 == bVar6 || bVar7 < bVar5) {
        bVar5 = DAT_00e157;
      }
      else {
        bVar5 = v_ign_min_angle;
      }
      if (cVar3 == '\0') {
        bVar6 = DAT_00e14d;
        if (bVar6 <= bVar5) {
          bVar5 = DAT_00e14d;
        }
        DAT_00e14b = bVar5;
      }
      else {
        uVar10 = DAT_00e157;
        DAT_00e14b = uVar10;
      }
      bVar5 = DAT_00e14b;
      bVar6 = DAT_00e14b;
      DAT_00f531 = ~bVar6;
      uVar10 = DAT_00e14b;
      bVar6 = lib_add_u8_s8_sat_u8(uVar10,(short)DAT_00f533);
      uVar10 = lib_sub_sat_u8(~bVar6,5);
      uVar11 = lib_mul_u16_shr16(uVar10,0x9999);
      DAT_00f536 = lib_min_u16(uVar11,0x90);
      cVar3 = lib_add_sat_s8((short)DAT_0f1a85,(short)c_ign_ofs_all);
      cVar4 = DAT_00e1fd;
      cVar4 = lib_add_sat_s8((short)cVar4,(short)cVar3);
      uVar10 = v_ign_base_sum;
      uVar10 = lib_add_u8_s8_sat_u8(uVar10,(short)cVar4);
      DAT_00e158 = uVar10;
      bVar1 = v_ign_min_angle;
      bVar6 = DAT_00e158;
      bVar7 = DAT_00e158;
      if (bVar1 == bVar7 || bVar1 < bVar6) {
        bVar6 = DAT_00e158;
      }
      else {
        bVar6 = v_ign_min_angle;
      }
      if (cVar3 == '\0') {
        bVar7 = DAT_00e14d;
        if (bVar7 <= bVar6) {
          bVar6 = DAT_00e14d;
        }
        DAT_00e14c = bVar6;
      }
      else {
        uVar10 = DAT_00e158;
        DAT_00e14c = uVar10;
      }
      bVar6 = DAT_00e14c;
      bVar7 = DAT_00e14c;
      DAT_00f532 = ~bVar7;
      uVar10 = DAT_00e14c;
      bVar7 = lib_add_u8_s8_sat_u8(uVar10,(short)DAT_00f533);
      uVar10 = lib_sub_sat_u8(~bVar7,5);
      uVar11 = lib_mul_u16_shr16(uVar10,0x9999);
      DAT_00f537 = lib_min_u16(uVar11,0x90);
      v_ign_angle_mean = (char)((ushort)bVar8 + (ushort)bVar9 + (ushort)bVar5 + (ushort)bVar6 >> 2);
    }
    else {
      uVar11 = lib_add_u16_s16_sat_u16(c_ign_fixed_angle,0);
      bVar8 = lib_u16_to_u8_sat(uVar11);
      DAT_00e14b = bVar8;
      DAT_00e14a = bVar8;
      v_ign_angle_cyl_int = bVar8;
      DAT_00e14c = bVar8;
      v_ign_angle_mean = bVar8;
      local_a = 0;
      do {
        (&v_ign_angle_comp)[local_a] = ~bVar8;
        bVar9 = lib_add_u8_s8_sat_u8(bVar8,(short)DAT_00f533);
        uVar10 = lib_sub_sat_u8(~bVar9,5);
        uVar11 = lib_mul_u16_shr16(uVar10,0x9999);
        uVar10 = lib_min_u16(uVar11,0x90);
        (&v_ign_angle_cyl)[local_a] = uVar10;
        local_a = local_a + 1;
      } while ((short)local_a < 4);
    }
  }
  return;
}


/* ---- disassembly ----
0b2d82  mov [-r0],r9
0b2d84  mov [-r0],r8
0b2d86  mov [-r0],r7
0b2d88  mov [-r0],r6
0b2d8a  sub r0,#0x2
0b2d8c  jnb 0xfd38.0xc,0x0b2d94
0b2d90  jmpa cc_UC,0x0b30d0
0b2d94  LAB_0b2d94: movb RL4,0xe164
0b2d98  cmpb RL4,0xe15e
0b2d9c  jmpr cc_ULE,0x0b2da6
0b2d9e  jmpr cc_UC,0x0b2da0
0b2da0  LAB_0b2da0: movb RL4,0xe164
0b2da4  jmpr cc_UC,0x0b2daa
0b2da6  LAB_0b2da6: movb RL4,0xe15e
0b2daa  LAB_0b2daa: movb 0xe14d,RL4
0b2dae  mov r9,#0x0
0b2db0  movb RL5,0x226a
0b2db4  cmpb RL5,#0x0
0b2db6  jmpa cc_NE,0x0b305c
0b2dba  movbs r12,0x1a82
0b2dbe  movbs r13,0x1a81
0b2dc2  calls 0x0984c2
0b2dc6  movb RL6,RL4
0b2dc8  movbs r12,0xe1fa
0b2dcc  movbs r13,RL6
0b2dce  calls 0x0984c2
0b2dd2  movbs r13,RL4
0b2dd4  movbz r12,0xe171
0b2dd8  calls 0x098516
0b2ddc  movb 0xe155,RL4
0b2de0  movb RL5,0xe15e
0b2de4  cmpb RL5,0xe155
0b2de8  jmpr cc_ULE,0x0b2df2
0b2dea  jmpr cc_UC,0x0b2dec
0b2dec  LAB_0b2dec: movb RL4,0xe15e
0b2df0  jmpr cc_UC,0x0b2df6
0b2df2  LAB_0b2df2: movb RL4,0xe155
0b2df6  LAB_0b2df6: mov r8,r4
0b2df8  cmpb RL6,#0x0
0b2dfa  jmpr cc_EQ,0x0b2e06
0b2dfc  movb RL4,0xe155
0b2e00  movb 0xe149,RL4
0b2e04  jmpr cc_UC,0x0b2e1c
0b2e06  LAB_0b2e06: mov r4,r8
0b2e08  cmpb RL4,0xe14d
0b2e0c  jmpr cc_NC,0x0b2e14
0b2e0e  jmpr cc_UC,0x0b2e10
0b2e10  LAB_0b2e10: mov r4,r8
0b2e12  jmpr cc_UC,0x0b2e18
0b2e14  LAB_0b2e14: movb RL4,0xe14d
0b2e18  LAB_0b2e18: movb 0xe149,RL4
0b2e1c  LAB_0b2e1c: movbz r4,0xe149
0b2e20  add r9,r4
0b2e22  movb RL4,0xe149
0b2e26  cplb RL4
0b2e28  movb 0xf52f,RL4
0b2e2c  movb RL4,0xe149
0b2e30  cplb RL4
0b2e32  cplb RL4
0b2e34  movbz r12,RL4
0b2e36  movbs r13,0xf533
0b2e3a  calls 0x098516
0b2e3e  cplb RL4
0b2e40  movbz r12,RL4
0b2e42  mov r13,#0x5
0b2e44  calls 0x099064
0b2e48  movbz r12,RL4
0b2e4a  mov r13,#0x9999
0b2e4e  calls 0x098c20
0b2e52  mov r12,r4
0b2e54  mov r13,#0x90
0b2e58  calls 0x0989c6
0b2e5c  movb 0xf534,RL4
0b2e60  movbs r12,0x1a83
0b2e64  movbs r13,0x1a81
0b2e68  calls 0x0984c2
0b2e6c  movb RL6,RL4
0b2e6e  movbs r12,0xe1fb
0b2e72  movbs r13,RL6
0b2e74  calls 0x0984c2
0b2e78  movbs r13,RL4
0b2e7a  movbz r12,0xe171
0b2e7e  calls 0x098516
0b2e82  movb 0xe156,RL4
0b2e86  movb RL5,0xe15e
0b2e8a  cmpb RL5,0xe156
0b2e8e  jmpr cc_ULE,0x0b2e98
0b2e90  jmpr cc_UC,0x0b2e92
0b2e92  LAB_0b2e92: movb RL4,0xe15e
0b2e96  jmpr cc_UC,0x0b2e9c
0b2e98  LAB_0b2e98: movb RL4,0xe156
0b2e9c  LAB_0b2e9c: mov r8,r4
0b2e9e  cmpb RL6,#0x0
0b2ea0  jmpr cc_EQ,0x0b2eac
0b2ea2  movb RL4,0xe156
0b2ea6  movb 0xe14a,RL4
0b2eaa  jmpr cc_UC,0x0b2ec2
0b2eac  LAB_0b2eac: mov r4,r8
0b2eae  cmpb RL4,0xe14d
0b2eb2  jmpr cc_NC,0x0b2eba
0b2eb4  jmpr cc_UC,0x0b2eb6
0b2eb6  LAB_0b2eb6: mov r4,r8
0b2eb8  jmpr cc_UC,0x0b2ebe
0b2eba  LAB_0b2eba: movb RL4,0xe14d
0b2ebe  LAB_0b2ebe: movb 0xe14a,RL4
0b2ec2  LAB_0b2ec2: movbz r4,0xe14a
0b2ec6  add r9,r4
0b2ec8  movb RL4,0xe14a
0b2ecc  cplb RL4
0b2ece  movb 0xf530,RL4
0b2ed2  movb RL4,0xe14a
0b2ed6  cplb RL4
0b2ed8  cplb RL4
0b2eda  movbz r12,RL4
0b2edc  movbs r13,0xf533
0b2ee0  calls 0x098516
0b2ee4  cplb RL4
0b2ee6  movbz r12,RL4
0b2ee8  mov r13,#0x5
0b2eea  calls 0x099064
0b2eee  movbz r12,RL4
0b2ef0  mov r13,#0x9999
0b2ef4  calls 0x098c20
0b2ef8  mov r12,r4
0b2efa  mov r13,#0x90
0b2efe  calls 0x0989c6
0b2f02  movb 0xf535,RL4
0b2f06  movbs r12,0x1a84
0b2f0a  movbs r13,0x1a81
0b2f0e  calls 0x0984c2
0b2f12  movb RL6,RL4
0b2f14  movbs r12,0xe1fc
0b2f18  movbs r13,RL6
0b2f1a  calls 0x0984c2
0b2f1e  movbs r13,RL4
0b2f20  movbz r12,0xe171
0b2f24  calls 0x098516
0b2f28  movb 0xe157,RL4
0b2f2c  movb RL5,0xe15e
0b2f30  cmpb RL5,0xe157
0b2f34  jmpr cc_ULE,0x0b2f3e
0b2f36  jmpr cc_UC,0x0b2f38
0b2f38  LAB_0b2f38: movb RL4,0xe15e
0b2f3c  jmpr cc_UC,0x0b2f42
0b2f3e  LAB_0b2f3e: movb RL4,0xe157
0b2f42  LAB_0b2f42: mov r8,r4
0b2f44  cmpb RL6,#0x0
0b2f46  jmpr cc_EQ,0x0b2f52
0b2f48  movb RL4,0xe157
0b2f4c  movb 0xe14b,RL4
0b2f50  jmpr cc_UC,0x0b2f68
0b2f52  LAB_0b2f52: mov r4,r8
0b2f54  cmpb RL4,0xe14d
0b2f58  jmpr cc_NC,0x0b2f60
0b2f5a  jmpr cc_UC,0x0b2f5c
0b2f5c  LAB_0b2f5c: mov r4,r8
0b2f5e  jmpr cc_UC,0x0b2f64
0b2f60  LAB_0b2f60: movb RL4,0xe14d
0b2f64  LAB_0b2f64: movb 0xe14b,RL4
0b2f68  LAB_0b2f68: movbz r4,0xe14b
0b2f6c  add r9,r4
0b2f6e  movb RL4,0xe14b
0b2f72  cplb RL4
0b2f74  movb 0xf531,RL4
0b2f78  movb RL4,0xe14b
0b2f7c  cplb RL4
0b2f7e  cplb RL4
0b2f80  movbz r12,RL4
0b2f82  movbs r13,0xf533
0b2f86  calls 0x098516
0b2f8a  cplb RL4
0b2f8c  movbz r12,RL4
0b2f8e  mov r13,#0x5
0b2f90  calls 0x099064
0b2f94  movbz r12,RL4
0b2f96  mov r13,#0x9999
0b2f9a  calls 0x098c20
0b2f9e  mov r12,r4
0b2fa0  mov r13,#0x90
0b2fa4  calls 0x0989c6
0b2fa8  movb 0xf536,RL4
0b2fac  movbs r12,0x1a85
0b2fb0  movbs r13,0x1a81
0b2fb4  calls 0x0984c2
0b2fb8  movb RL6,RL4
0b2fba  movbs r12,0xe1fd
0b2fbe  movbs r13,RL6
0b2fc0  calls 0x0984c2
0b2fc4  movbs r13,RL4
0b2fc6  movbz r12,0xe171
0b2fca  calls 0x098516
0b2fce  movb 0xe158,RL4
0b2fd2  movb RL5,0xe15e
0b2fd6  cmpb RL5,0xe158
0b2fda  jmpr cc_ULE,0x0b2fe4
0b2fdc  jmpr cc_UC,0x0b2fde
0b2fde  LAB_0b2fde: movb RL4,0xe15e
0b2fe2  jmpr cc_UC,0x0b2fe8
0b2fe4  LAB_0b2fe4: movb RL4,0xe158
0b2fe8  LAB_0b2fe8: mov r8,r4
0b2fea  cmpb RL6,#0x0
0b2fec  jmpr cc_EQ,0x0b2ff8
0b2fee  movb RL4,0xe158
0b2ff2  movb 0xe14c,RL4
0b2ff6  jmpr cc_UC,0x0b300e
0b2ff8  LAB_0b2ff8: mov r4,r8
0b2ffa  cmpb RL4,0xe14d
0b2ffe  jmpr cc_NC,0x0b3006
0b3000  jmpr cc_UC,0x0b3002
0b3002  LAB_0b3002: mov r4,r8
0b3004  jmpr cc_UC,0x0b300a
0b3006  LAB_0b3006: movb RL4,0xe14d
0b300a  LAB_0b300a: movb 0xe14c,RL4
0b300e  LAB_0b300e: movbz r4,0xe14c
0b3012  add r9,r4
0b3014  movb RL4,0xe14c
0b3018  cplb RL4
0b301a  movb 0xf532,RL4
0b301e  movb RL4,0xe14c
0b3022  cplb RL4
0b3024  cplb RL4
0b3026  movbz r12,RL4
0b3028  movbs r13,0xf533
0b302c  calls 0x098516
0b3030  cplb RL4
0b3032  movbz r12,RL4
0b3034  mov r13,#0x5
0b3036  calls 0x099064
0b303a  movbz r12,RL4
0b303c  mov r13,#0x9999
0b3040  calls 0x098c20
0b3044  mov r12,r4
0b3046  mov r13,#0x90
0b304a  calls 0x0989c6
0b304e  movb 0xf537,RL4
0b3052  mov r4,r9
0b3054  shr r4,#0x2
0b3056  movb 0xe147,RL4
0b305a  jmpr cc_UC,0x0b30d0
0b305c  LAB_0b305c: movbz r12,0x1a8e
0b3060  mov r13,#0x0
0b3062  calls 0x0984de
0b3066  mov r12,r4
0b3068  calls 0x098fac
0b306c  movb RL7,RL4
0b306e  movb 0xe14b,RL7
0b3072  movb RL4,RL7
0b3074  movb 0xe14a,RL4
0b3078  movb 0xe149,RL4
0b307c  movb 0xe14c,RL7
0b3080  movb 0xe147,RL7
0b3084  mov r4,#0x0
0b3086  mov [r0],r4
0b3088  LAB_0b3088: movb RL4,RL7
0b308a  cplb RL4
0b308c  mov r5,[r0]
0b308e  movb [r5+#0xf52f],RL4
0b3092  movb RL4,RL7
0b3094  cplb RL4
0b3096  cplb RL4
0b3098  movbz r12,RL4
0b309a  movbs r13,0xf533
0b309e  calls 0x098516
0b30a2  cplb RL4
0b30a4  movbz r12,RL4
0b30a6  mov r13,#0x5
0b30a8  calls 0x099064
0b30ac  movbz r12,RL4
0b30ae  mov r13,#0x9999
0b30b2  calls 0x098c20
0b30b6  mov r12,r4
0b30b8  mov r13,#0x90
0b30bc  calls 0x0989c6
0b30c0  mov r5,[r0]
0b30c2  movb [r5+#0xf534],RL4
0b30c6  mov r4,[r0]
0b30c8  add r4,#0x1
0b30ca  mov [r0],r4
0b30cc  cmp r4,#0x4
0b30ce  jmpr cc_SLT,0x0b3088
0b30d0  LAB_0b30d0: add r0,#0x2
0b30d2  mov r6,[r0+]
0b30d4  mov r7,[r0+]
0b30d6  mov r8,[r0+]
0b30d8  mov r9,[r0+]
0b30da  rets
*/
