// fuel_tc_params_lookup @ 0dcf12  (822 bytes)

/* called by 0dc790: looks up fast & slow wall-film decay (0xD488/0xD48A) and gain (0xD48C/0xD48E)
   vs ECT, rpm, load (0xD046), direction (0xFD8C.11), and mode param_1 */

void fuel_tc_params_lookup(short param_1)

{
  short sVar1;
  uint uVar2;
  undefined1 uVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  undefined2 uVar7;
  ushort uVar8;
  
  sVar1 = v_fuel_tc_delta;
  if (sVar1 < 1) {
    sVar1 = v_fuel_tc_delta;
    if (sVar1 < 0) {
      uVar6 = v_vss_tc_flags;
      v_vss_tc_flags = uVar6 & 0xf7ff;
    }
  }
  else {
    uVar6 = v_vss_tc_flags;
    v_vss_tc_flags = uVar6 | 0x800;
  }
  uVar3 = v_ect;
  lib_axis_set_a_u8(0x1607,0x3d,uVar3);
  if (param_1 == 0) {
    uVar6 = v_vss_tc_flags;
    if ((uVar6 & 0x800) == 0) {
      uVar3 = lib_split1d_u8(0x3a62,0x3e);
      DAT_00e3a5 = uVar3;
      uVar7 = lib_split1d_u16(0x3832,0x3e);
      DAT_00d484 = uVar7;
    }
    else {
      uVar3 = lib_split1d_u8(0x3a6a,0x3e);
      DAT_00e3a5 = uVar3;
      uVar7 = lib_split1d_u16(0x3842,0x3e);
      DAT_00d484 = uVar7;
    }
    DAT_00e3a6 = 0xff;
    DAT_00d486 = 0;
  }
  else {
    if (param_1 == 1) {
      uVar6 = v_vss_tc_flags;
      if ((uVar6 & 0x800) == 0) {
        bVar4 = lib_split1d_u8(0x2d7e,0x3f);
        bVar5 = lib_split1d_u8(0x32aa,0x3d);
      }
      else {
        bVar4 = lib_split1d_u8(0x2d96,0x3f);
        bVar5 = lib_split1d_u8(0x32c2,0x3d);
      }
    }
    else {
      uVar6 = v_vss_tc_flags;
      if ((uVar6 & 0x800) == 0) {
        bVar4 = lib_split1d_u8(0x2d86,0x3f);
        bVar5 = lib_split1d_u8(0x32b2,0x3d);
      }
      else {
        bVar4 = lib_split1d_u8(0x2d9e,0x3f);
        bVar5 = lib_split1d_u8(0x32ca,0x3d);
      }
    }
    uVar3 = v_rpm_u8;
    lib_axis_set_a_u8(0x13b8,0x3d,uVar3);
    uVar7 = v_air_charge;
    lib_axis_set_b_u16(0x116e,0x3d,uVar7);
    uVar6 = v_vss_tc_flags;
    if ((uVar6 & 0x800) == 0) {
      uVar6 = lib_split2d_u8(0x3a72,0x3e);
      DAT_00e3a5 = (char)((uVar6 & 0xff) * (ushort)bVar4 >> 8);
      uVar6 = lib_split2d_u16(0x3852,0x3e);
      DAT_00d484 = (ushort)((uint)uVar6 * (uint)bVar5) >> 5 |
                   (short)((uint)uVar6 * (uint)bVar5 >> 0x10) << 0xb;
      uVar6 = lib_split2d_u8(0x3ab2,0x3e);
      bVar4 = DAT_00e3ac;
      DAT_00e3a6 = (char)((uVar6 & 0xff) * (ushort)bVar4 >> 8);
      uVar6 = lib_split2d_u16(0x38d2,0x3e);
      bVar4 = DAT_00e3ae;
      DAT_00d486 = (ushort)((uint)uVar6 * (uint)bVar4) >> 5 |
                   (short)((uint)uVar6 * (uint)bVar4 >> 0x10) << 0xb;
    }
    else {
      uVar6 = lib_split2d_u8(0x3af2,0x3e);
      DAT_00e3a5 = (char)((uVar6 & 0xff) * (ushort)bVar4 >> 8);
      uVar6 = lib_split2d_u16(0x3952,0x3e);
      DAT_00d484 = (ushort)((uint)uVar6 * (uint)bVar5) >> 5 |
                   (short)((uint)uVar6 * (uint)bVar5 >> 0x10) << 0xb;
      uVar6 = lib_split2d_u8(0x3b32,0x3e);
      bVar4 = DAT_00e3ab;
      DAT_00e3a6 = (char)((uVar6 & 0xff) * (ushort)bVar4 >> 8);
      uVar6 = lib_split2d_u16(0x39d2,0x3e);
      bVar4 = DAT_00e3ad;
      DAT_00d486 = (ushort)((uint)uVar6 * (uint)bVar4) >> 5 |
                   (short)((uint)uVar6 * (uint)bVar4 >> 0x10) << 0xb;
    }
  }
  uVar3 = DAT_00e3a5;
  uVar7 = DAT_00d484;
  uVar7 = lib_mul_sat_u16(uVar3,uVar7);
  uVar7 = lib_add_sat_u16(0xff,uVar7);
  uVar6 = lib_div_u32_u16_rnd_sat(0xff01,0xfe,uVar7);
  DAT_00d488 = uVar6;
  sVar1 = DAT_00d484;
  uVar2 = (uint)(sVar1 + 1) * (uint)uVar6 >> 3;
  sVar1 = (short)(uVar2 >> 0x10);
  uVar6 = (ushort)uVar2;
  uVar8 = (ushort)(sVar1 == 0) << 1 | (ushort)(sVar1 == 1) << 3;
  if (sVar1 == 1) {
    uVar8 = (ushort)(uVar6 < 0x1fff) << 1 | (ushort)(uVar6 == 0x1fff) << 3;
  }
  if ((bool)((byte)(uVar8 >> 3) | (byte)(uVar8 >> 1) & 1)) {
    if (sVar1 == 0 && uVar6 < 0x2000) {
      DAT_00d48c = 0;
    }
    else {
      DAT_00d48c = uVar6 + 0xe000;
    }
  }
  else {
    DAT_00d48c = 0xffff;
  }
  uVar3 = DAT_00e3a6;
  uVar7 = DAT_00d486;
  uVar7 = lib_mul_sat_u16(uVar3,uVar7);
  uVar7 = lib_add_sat_u16(0xff,uVar7);
  uVar6 = lib_div_u32_u16_rnd_sat(0xff01,0xfe,uVar7);
  DAT_00d48a = uVar6;
  sVar1 = DAT_00d486;
  uVar2 = (uint)(sVar1 + 1) * (uint)uVar6 >> 3;
  sVar1 = (short)(uVar2 >> 0x10);
  uVar6 = (ushort)uVar2;
  uVar8 = (ushort)(sVar1 == 0) << 1 | (ushort)(sVar1 == 1) << 3;
  if (sVar1 == 1) {
    uVar8 = (ushort)(uVar6 < 0x1fff) << 1 | (ushort)(uVar6 == 0x1fff) << 3;
  }
  if ((bool)((byte)(uVar8 >> 3) | (byte)(uVar8 >> 1) & 1)) {
    if (sVar1 == 0 && uVar6 < 0x2000) {
      DAT_00d48e = 0;
    }
    else {
      DAT_00d48e = uVar6 + 0xe000;
    }
  }
  else {
    DAT_00d48e = 0xffff;
  }
  return;
}


/* ---- disassembly ----
0dcf12  mov [-r0],r12
0dcf14  mov [-r0],r9
0dcf16  mov [-r0],r8
0dcf18  mov [-r0],r7
0dcf1a  mov [-r0],r6
0dcf1c  mov r4,0xd492
0dcf20  cmp r4,#0x0
0dcf22  jmpr cc_SLE,0x0dcf28
0dcf24  bset 0xfd8c.0xb
0dcf26  jmpr cc_UC,0x0dcf32
0dcf28  LAB_0dcf28: mov r4,0xd492
0dcf2c  cmp r4,#0x0
0dcf2e  jmpr cc_SGE,0x0dcf32
0dcf30  bclr 0xfd8c.0xb
0dcf32  LAB_0dcf32: mov r12,#0x1607
0dcf36  mov r13,#0x3d
0dcf3a  movbz r14,0xe30e
0dcf3e  calls 0x0973ea
0dcf42  mov r4,[r0+#0x8]
0dcf46  cmp r4,#0x0
0dcf48  jmpr cc_NE,0x0dcf9c
0dcf4a  jnb 0xfd8c.0xb,0x0dcf70
0dcf4e  mov r12,#0x3a6a
0dcf52  mov r13,#0x3e
0dcf56  calls 0x0975ec
0dcf5a  movb 0xe3a5,RL4
0dcf5e  mov r12,#0x3842
0dcf62  mov r13,#0x3e
0dcf66  calls 0x0975b4
0dcf6a  mov 0xd484,r4
0dcf6e  jmpr cc_UC,0x0dcf90
0dcf70  LAB_0dcf70: mov r12,#0x3a62
0dcf74  mov r13,#0x3e
0dcf78  calls 0x0975ec
0dcf7c  movb 0xe3a5,RL4
0dcf80  mov r12,#0x3832
0dcf84  mov r13,#0x3e
0dcf88  calls 0x0975b4
0dcf8c  mov 0xd484,r4
0dcf90  LAB_0dcf90: movb 0xe3a6,0xff1e
0dcf94  mov 0xd486,0xff1c
0dcf98  jmpa cc_UC,0x0dd158
0dcf9c  LAB_0dcf9c: mov r4,[r0+#0x8]
0dcfa0  cmp r4,#0x1
0dcfa2  jmpr cc_NE,0x0dcfe4
0dcfa4  jnb 0xfd8c.0xb,0x0dcfc6
0dcfa8  mov r12,#0x2d96
0dcfac  mov r13,#0x3f
0dcfb0  calls 0x0975ec
0dcfb4  movb RL6,RL4
0dcfb6  mov r12,#0x32c2
0dcfba  mov r13,#0x3d
0dcfbe  calls 0x0975ec
0dcfc2  movb RL7,RL4
0dcfc4  jmpr cc_UC,0x0dd022
0dcfc6  LAB_0dcfc6: mov r12,#0x2d7e
0dcfca  mov r13,#0x3f
0dcfce  calls 0x0975ec
0dcfd2  movb RL6,RL4
0dcfd4  mov r12,#0x32aa
0dcfd8  mov r13,#0x3d
0dcfdc  calls 0x0975ec
0dcfe0  movb RL7,RL4
0dcfe2  jmpr cc_UC,0x0dd022
0dcfe4  LAB_0dcfe4: jnb 0xfd8c.0xb,0x0dd006
0dcfe8  mov r12,#0x2d9e
0dcfec  mov r13,#0x3f
0dcff0  calls 0x0975ec
0dcff4  movb RL6,RL4
0dcff6  mov r12,#0x32ca
0dcffa  mov r13,#0x3d
0dcffe  calls 0x0975ec
0dd002  movb RL7,RL4
0dd004  jmpr cc_UC,0x0dd022
0dd006  LAB_0dd006: mov r12,#0x2d86
0dd00a  mov r13,#0x3f
0dd00e  calls 0x0975ec
0dd012  movb RL6,RL4
0dd014  mov r12,#0x32b2
0dd018  mov r13,#0x3d
0dd01c  calls 0x0975ec
0dd020  movb RL7,RL4
0dd022  LAB_0dd022: mov r12,#0x13b8
0dd026  mov r13,#0x3d
0dd02a  movbz r14,0xe2c0
0dd02e  calls 0x0973ea
0dd032  mov r12,#0x116e
0dd036  mov r13,#0x3d
0dd03a  mov r14,0xd046
0dd03e  calls 0x097440
0dd042  jnb 0xfd8c.0xb,0x0dd0d0
0dd046  mov r12,#0x3af2
0dd04a  mov r13,#0x3e
0dd04e  calls 0x097624
0dd052  movbz r4,RL4
0dd054  movbz r5,RL6
0dd056  mulu r4,r5
0dd058  mov r4,0xfe0e
0dd05c  shr r4,#0x8
0dd05e  movb 0xe3a5,RL4
0dd062  mov r12,#0x3952
0dd066  mov r13,#0x3e
0dd06a  calls 0x0974f2
0dd06e  movbz r2,RL7
0dd070  mulu r4,r2
0dd072  mov r5,0xfe0c
0dd076  mov r4,0xfe0e
0dd07a  mov r2,r5
0dd07c  shr r4,#0x5
0dd07e  shr r5,#0x5
0dd080  shl r2,#0xb
0dd082  or r4,r2
0dd084  mov 0xd484,r4
0dd088  mov r12,#0x3b32
0dd08c  mov r13,#0x3e
0dd090  calls 0x097624
0dd094  movbz r4,RL4
0dd096  movbz r5,0xe3ab
0dd09a  mulu r4,r5
0dd09c  mov r4,0xfe0e
0dd0a0  shr r4,#0x8
0dd0a2  movb 0xe3a6,RL4
0dd0a6  mov r12,#0x39d2
0dd0aa  mov r13,#0x3e
0dd0ae  calls 0x0974f2
0dd0b2  movbz r2,0xe3ad
0dd0b6  mulu r4,r2
0dd0b8  mov r5,0xfe0c
0dd0bc  mov r4,0xfe0e
0dd0c0  mov r2,r5
0dd0c2  shr r4,#0x5
0dd0c4  shr r5,#0x5
0dd0c6  shl r2,#0xb
0dd0c8  or r4,r2
0dd0ca  mov 0xd486,r4
0dd0ce  jmpr cc_UC,0x0dd158
0dd0d0  LAB_0dd0d0: mov r12,#0x3a72
0dd0d4  mov r13,#0x3e
0dd0d8  calls 0x097624
0dd0dc  movbz r4,RL4
0dd0de  movbz r5,RL6
0dd0e0  mulu r4,r5
0dd0e2  mov r4,0xfe0e
0dd0e6  shr r4,#0x8
0dd0e8  movb 0xe3a5,RL4
0dd0ec  mov r12,#0x3852
0dd0f0  mov r13,#0x3e
0dd0f4  calls 0x0974f2
0dd0f8  movbz r2,RL7
0dd0fa  mulu r4,r2
0dd0fc  mov r5,0xfe0c
0dd100  mov r4,0xfe0e
0dd104  mov r2,r5
0dd106  shr r4,#0x5
0dd108  shr r5,#0x5
0dd10a  shl r2,#0xb
0dd10c  or r4,r2
0dd10e  mov 0xd484,r4
0dd112  mov r12,#0x3ab2
0dd116  mov r13,#0x3e
0dd11a  calls 0x097624
0dd11e  movbz r4,RL4
0dd120  movbz r5,0xe3ac
0dd124  mulu r4,r5
0dd126  mov r4,0xfe0e
0dd12a  shr r4,#0x8
0dd12c  movb 0xe3a6,RL4
0dd130  mov r12,#0x38d2
0dd134  mov r13,#0x3e
0dd138  calls 0x0974f2
0dd13c  movbz r2,0xe3ae
0dd140  mulu r4,r2
0dd142  mov r5,0xfe0c
0dd146  mov r4,0xfe0e
0dd14a  mov r2,r5
0dd14c  shr r4,#0x5
0dd14e  shr r5,#0x5
0dd150  shl r2,#0xb
0dd152  or r4,r2
0dd154  mov 0xd486,r4
0dd158  LAB_0dd158: movbz r12,0xe3a5
0dd15c  mov r13,0xd484
0dd160  calls 0x098d34
0dd164  mov r13,r4
0dd166  mov r12,#0xff
0dd16a  calls 0x09854e
0dd16e  mov r5,#0x0
0dd170  mov r8,r4
0dd172  mov r9,r5
0dd174  mov r12,#0xff01
0dd178  mov r13,#0xfe
0dd17c  mov r14,r8
0dd17e  calls 0x09888e
0dd182  mov 0xd488,r4
0dd186  mov r8,0xd484
0dd18a  add r8,#0x1
0dd18c  mulu r8,r4
0dd18e  mov r9,0xfe0c
0dd192  mov r8,0xfe0e
0dd196  mov r5,r9
0dd198  shr r8,#0x3
0dd19a  shr r9,#0x3
0dd19c  shl r5,#0xd
0dd19e  or r8,r5
0dd1a0  cmp r9,#0x1
0dd1a2  jmpr cc_NE,0x0dd1a8
0dd1a4  cmp r8,#0x1fff
0dd1a8  LAB_0dd1a8: jmpr cc_ULE,0x0dd1b0
0dd1aa  mov 0xd48c,0xff1e
0dd1ae  jmpr cc_UC,0x0dd1ca
0dd1b0  LAB_0dd1b0: cmp r9,#0x0
0dd1b2  jmpr cc_NE,0x0dd1b8
0dd1b4  cmp r8,#0x2000
0dd1b8  LAB_0dd1b8: jmpr cc_NC,0x0dd1c0
0dd1ba  mov 0xd48c,0xff1c
0dd1be  jmpr cc_UC,0x0dd1ca
0dd1c0  LAB_0dd1c0: mov r4,r8
0dd1c2  sub r4,#0x2000
0dd1c6  mov 0xd48c,r4
0dd1ca  LAB_0dd1ca: movbz r12,0xe3a6
0dd1ce  mov r13,0xd486
0dd1d2  calls 0x098d34
0dd1d6  mov r13,r4
0dd1d8  mov r12,#0xff
0dd1dc  calls 0x09854e
0dd1e0  mov r5,#0x0
0dd1e2  mov r8,r4
0dd1e4  mov r9,r5
0dd1e6  mov r12,#0xff01
0dd1ea  mov r13,#0xfe
0dd1ee  mov r14,r8
0dd1f0  calls 0x09888e
0dd1f4  mov 0xd48a,r4
0dd1f8  mov r8,0xd486
0dd1fc  add r8,#0x1
0dd1fe  mulu r8,r4
0dd200  mov r9,0xfe0c
0dd204  mov r8,0xfe0e
0dd208  mov r5,r9
0dd20a  shr r8,#0x3
0dd20c  shr r9,#0x3
0dd20e  shl r5,#0xd
0dd210  or r8,r5
0dd212  cmp r9,#0x1
0dd214  jmpr cc_NE,0x0dd21a
0dd216  cmp r8,#0x1fff
0dd21a  LAB_0dd21a: jmpr cc_ULE,0x0dd222
0dd21c  mov 0xd48e,0xff1e
0dd220  jmpr cc_UC,0x0dd23c
0dd222  LAB_0dd222: cmp r9,#0x0
0dd224  jmpr cc_NE,0x0dd22a
0dd226  cmp r8,#0x2000
0dd22a  LAB_0dd22a: jmpr cc_NC,0x0dd232
0dd22c  mov 0xd48e,0xff1c
0dd230  jmpr cc_UC,0x0dd23c
0dd232  LAB_0dd232: mov r4,r8
0dd234  sub r4,#0x2000
0dd238  mov 0xd48e,r4
0dd23c  LAB_0dd23c: mov r6,[r0+]
0dd23e  mov r7,[r0+]
0dd240  mov r8,[r0+]
0dd242  mov r9,[r0+]
0dd244  add r0,#0x2
0dd246  ret
*/
