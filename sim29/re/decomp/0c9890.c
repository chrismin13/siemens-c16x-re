// air_port_temp_model @ 0c9890  (496 bytes)

/* 200 ms (0c7d44, 496B): models throttle-body (0xE26B) and cylinder-port (0xE26A) air temperatures
   from IAT (0xE311), ECT (0xE30E), and VVT/exhaust heat (0xFDA42) via 4x 8x8 weight maps
   (0xF85C8..0xF8688) and PT1 filters (0xF0F2C/0xF0F34) */

void air_port_temp_model(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  char cVar5;
  undefined1 uVar6;
  ushort uVar7;
  ushort uVar8;
  short sVar9;
  
  uVar6 = v_ect;
  uVar2 = v_iat;
  bVar3 = lib_sub_sat_u8(uVar6,uVar2);
  if (0x7f < bVar3) {
    bVar3 = 0x7f;
  }
  uVar6 = v_iat;
  bVar4 = lib_sub_sat_u8(uVar6,0x40);
  if (0x7f < bVar4) {
    bVar4 = 0x7f;
  }
  if ((char)PTR_DAT_0f22a5 == '\0') {
    DAT_00e26e = bVar4;
  }
  else {
    DAT_00e26e = bVar3;
  }
  if (DAT_0f22a4 == '\0') {
    DAT_00e26f = bVar4;
  }
  else {
    DAT_00e26f = bVar3;
  }
  uVar6 = DAT_00cc90;
  lib_axis_set_a_u8(0xf32,0x3d,uVar6);
  sVar9 = DAT_00cb74;
  lib_axis_set_b_u16(0xe84,0x3d,sVar9 + 0x136);
  cVar5 = lib_split2d_u8((short)&DAT_0f1a42,0x3f);
  DAT_00e270 = cVar5 + -0x80;
  uVar1 = v_air_pratio;
  lib_axis_set_a_u16(0xac0,0x3c,uVar1);
  uVar6 = v_rpm_u8;
  lib_axis_set_b_u8(0x129f,0x3d,uVar6);
  uVar7 = lib_split2d_u8(0x648,0x3e);
  bVar3 = DAT_00e26e;
  bVar4 = v_iat;
  uVar8 = lib_split2d_u8(0x688,0x3e);
  cVar5 = DAT_00e270;
  sVar9 = ((short)(((uVar7 & 0xff) - 0x80) * (ushort)bVar3) >> 6) + (ushort)bVar4 +
          ((short)(((uVar8 & 0xff) - 0x80) * (short)cVar5) >> 6);
  if (sVar9 < 0xff) {
    if (sVar9 < 0) {
      DAT_00e26d = 0;
    }
    else {
      DAT_00e26d = (char)sVar9;
    }
  }
  else {
    DAT_00e26d = 0xfe;
  }
  uVar7 = lib_split2d_u8(0x5c8,0x3e);
  bVar3 = DAT_00e26f;
  bVar4 = v_iat;
  uVar8 = lib_split2d_u8(0x608,0x3e);
  cVar5 = DAT_00e270;
  sVar9 = ((short)(((uVar7 & 0xff) - 0x80) * (ushort)bVar3) >> 6) + (ushort)bVar4 +
          ((short)(((uVar8 & 0xff) - 0x80) * (short)cVar5) >> 6);
  if (sVar9 < 0xff) {
    if (sVar9 < 0) {
      DAT_00e26c = 0;
    }
    else {
      DAT_00e26c = (char)sVar9;
    }
  }
  else {
    DAT_00e26c = 0xfe;
  }
  cVar5 = DAT_00e271;
  if (cVar5 == '\0') {
    DAT_00e271 = DAT_0f1e49;
  }
  else {
    cVar5 = DAT_00e271;
    DAT_00e271 = cVar5 + -1;
  }
  cVar5 = DAT_00e271;
  if (cVar5 == '\0') {
    uVar6 = v_rpm_u8;
    lib_axis_set_a_u8(0x129f,0x3d,uVar6);
    sVar9 = lib_split1d_u8(0xf34,0x3c);
    uVar6 = v_air_port_temp_thr;
    uVar2 = DAT_00e26d;
    uVar6 = lib_lerp_u16(uVar6,uVar2,sVar9 << 8);
    v_air_port_temp_thr = uVar6;
    sVar9 = lib_split1d_u8(0xf2c,0x3c);
    uVar6 = v_air_port_temp_cyl;
    uVar2 = DAT_00e26c;
    uVar6 = lib_lerp_u16(uVar6,uVar2,sVar9 << 8);
    v_air_port_temp_cyl = uVar6;
  }
  return;
}


/* ---- disassembly ----
0c9890  mov [-r0],r9
0c9892  mov [-r0],r7
0c9894  mov [-r0],r6
0c9896  movbz r12,0xe30e
0c989a  movbz r13,0xe311
0c989e  calls 0x099064
0c98a2  movb RL6,RL4
0c98a4  cmpb RL6,#0x7f
0c98a8  jmpr cc_ULE,0x0c98ae
0c98aa  movb RL6,#0x7f
0c98ae  LAB_0c98ae: movbz r12,0xe311
0c98b2  mov r13,#0x40
0c98b6  calls 0x099064
0c98ba  movb RL7,RL4
0c98bc  cmpb RL7,#0x7f
0c98c0  jmpr cc_ULE,0x0c98c6
0c98c2  movb RL7,#0x7f
0c98c6  LAB_0c98c6: movb RL4,0x22a5
0c98ca  cmpb RL4,#0x0
0c98cc  jmpr cc_EQ,0x0c98d4
0c98ce  movb 0xe26e,RL6
0c98d2  jmpr cc_UC,0x0c98d8
0c98d4  LAB_0c98d4: movb 0xe26e,RL7
0c98d8  LAB_0c98d8: movb RL4,0x22a4
0c98dc  cmpb RL4,#0x0
0c98de  jmpr cc_EQ,0x0c98e6
0c98e0  movb 0xe26f,RL6
0c98e4  jmpr cc_UC,0x0c98ea
0c98e6  LAB_0c98e6: movb 0xe26f,RL7
0c98ea  LAB_0c98ea: mov r12,#0xf32
0c98ee  mov r13,#0x3d
0c98f2  movbz r14,0xcc90
0c98f6  calls 0x0973ea
0c98fa  mov r12,#0xe84
0c98fe  mov r13,#0x3d
0c9902  mov r14,0xcb74
0c9906  add r14,#0x136
0c990a  calls 0x097440
0c990e  mov r12,#0x1a42
0c9912  mov r13,#0x3f
0c9916  calls 0x097624
0c991a  subb RL4,#0x80
0c991e  movb 0xe270,RL4
0c9922  mov r12,#0xac0
0c9926  mov r13,#0x3c
0c992a  mov r14,0xd058
0c992e  calls 0x09749e
0c9932  mov r12,#0x129f
0c9936  mov r13,#0x3d
0c993a  movbz r14,0xe2c0
0c993e  calls 0x09738c
0c9942  mov r12,#0x648
0c9946  mov r13,#0x3e
0c994a  calls 0x097624
0c994e  movbz r9,RL4
0c9950  sub r9,#0x80
0c9954  movbz r4,0xe26e
0c9958  mul r9,r4
0c995a  mov r9,0xfe0e
0c995e  ashr r9,#0x6
0c9960  movbz r4,0xe311
0c9964  add r9,r4
0c9966  mov r12,#0x688
0c996a  mov r13,#0x3e
0c996e  calls 0x097624
0c9972  movbz r4,RL4
0c9974  sub r4,#0x80
0c9978  movbs r5,0xe270
0c997c  mul r4,r5
0c997e  mov r4,0xfe0e
0c9982  ashr r4,#0x6
0c9984  add r9,r4
0c9986  cmp r9,#0xfe
0c998a  jmpr cc_SLE,0x0c9996
0c998c  movb RL4,#0xfe
0c9990  movb 0xe26d,RL4
0c9994  jmpr cc_UC,0x0c99a6
0c9996  LAB_0c9996: cmp r9,#0x0
0c9998  jmpr cc_SGE,0x0c99a0
0c999a  movb 0xe26d,0xff1c
0c999e  jmpr cc_UC,0x0c99a6
0c99a0  LAB_0c99a0: mov r4,r9
0c99a2  movb 0xe26d,RL4
0c99a6  LAB_0c99a6: mov r12,#0x5c8
0c99aa  mov r13,#0x3e
0c99ae  calls 0x097624
0c99b2  movbz r9,RL4
0c99b4  sub r9,#0x80
0c99b8  movbz r4,0xe26f
0c99bc  mul r9,r4
0c99be  mov r9,0xfe0e
0c99c2  ashr r9,#0x6
0c99c4  movbz r4,0xe311
0c99c8  add r9,r4
0c99ca  mov r12,#0x608
0c99ce  mov r13,#0x3e
0c99d2  calls 0x097624
0c99d6  movbz r4,RL4
0c99d8  sub r4,#0x80
0c99dc  movbs r5,0xe270
0c99e0  mul r4,r5
0c99e2  mov r4,0xfe0e
0c99e6  ashr r4,#0x6
0c99e8  add r9,r4
0c99ea  cmp r9,#0xfe
0c99ee  jmpr cc_SLE,0x0c99fa
0c99f0  movb RL4,#0xfe
0c99f4  movb 0xe26c,RL4
0c99f8  jmpr cc_UC,0x0c9a0a
0c99fa  LAB_0c99fa: cmp r9,#0x0
0c99fc  jmpr cc_SGE,0x0c9a04
0c99fe  movb 0xe26c,0xff1c
0c9a02  jmpr cc_UC,0x0c9a0a
0c9a04  LAB_0c9a04: mov r4,r9
0c9a06  movb 0xe26c,RL4
0c9a0a  LAB_0c9a0a: movb RL4,0xe271
0c9a0e  cmpb RL4,#0x0
0c9a10  jmpr cc_NE,0x0c9a1c
0c9a12  movb RL5,0x1e49
0c9a16  movb 0xe271,RL5
0c9a1a  jmpr cc_UC,0x0c9a20
0c9a1c  LAB_0c9a1c: addb 0xe271,0xff1e
0c9a20  LAB_0c9a20: movb RL4,0xe271
0c9a24  cmpb RL4,#0x0
0c9a26  jmpr cc_NE,0x0c9a78
0c9a28  mov r12,#0x129f
0c9a2c  mov r13,#0x3d
0c9a30  movbz r14,0xe2c0
0c9a34  calls 0x0973ea
0c9a38  mov r12,#0xf34
0c9a3c  mov r13,#0x3c
0c9a40  calls 0x0975ec
0c9a44  movbz r14,RL4
0c9a46  shl r14,#0x8
0c9a48  movbz r12,0xe26b
0c9a4c  movbz r13,0xe26d
0c9a50  calls 0x098580
0c9a54  movb 0xe26b,RL4
0c9a58  mov r12,#0xf2c
0c9a5c  mov r13,#0x3c
0c9a60  calls 0x0975ec
0c9a64  movbz r14,RL4
0c9a66  shl r14,#0x8
0c9a68  movbz r12,0xe26a
0c9a6c  movbz r13,0xe26c
0c9a70  calls 0x098580
0c9a74  movb 0xe26a,RL4
0c9a78  LAB_0c9a78: mov r6,[r0+]
0c9a7a  mov r7,[r0+]
0c9a7c  mov r9,[r0+]
0c9a7e  rets
*/
