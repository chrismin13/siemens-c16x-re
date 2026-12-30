// misf_subseg_prep_thresholds @ 0cbebc  (394 bytes)

/* WARNING: Removing unreachable block (ram,0x0cbf46) */
/* Called by misf_30deg_subseg_task (0c9d98): shifts spark history 0xE286..88, computes normalized
   misfire load 0xD17E, 3-term base threshold 0xD184, and min load enable 0xD180 (0x93588) */

void misf_subseg_prep_thresholds(void)

{
  char cVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  short sVar6;
  undefined2 uVar7;
  byte bVar8;
  undefined1 uVar9;
  ushort uVar10;
  
  bVar8 = 2;
  do {
    (&v_misf_ign_hist)[bVar8] = (&v_misf_blank_tmr)[bVar8];
    bVar8 = bVar8 - 1;
  } while (bVar8 != 0);
  uVar10 = v_eng_state_flags;
  if ((uVar10 & 0x200) == 0) {
    if (v_crk_misf_cyl == '\0') {
      uVar9 = v_ign_angle_cyl_int;
    }
    else if (v_crk_misf_cyl == '\x01') {
      uVar9 = DAT_00e14a;
    }
    else if (v_crk_misf_cyl == '\x02') {
      uVar9 = DAT_00e14b;
    }
    else if (v_crk_misf_cyl == '\x03') {
      uVar9 = DAT_00e14c;
    }
    else {
      uVar9 = 0;
    }
    v_misf_ign_hist = uVar9;
  }
  else {
    v_misf_ign_hist = 0x3f;
  }
  uVar10 = v_air_map_model;
  uVar10 = (ushort)(((uint)uVar10 * 0x7fff) / (uint)DAT_0f1bc8);
  if (0x7fff < uVar10) {
    uVar10 = 0x7fff;
  }
  v_misf_load_norm = uVar10;
  uVar7 = DAT_00d10a;
  lib_axis_set_a_u16(0x752,0x3d,uVar7);
  uVar3 = lib_split1d_u16(0x2ae6,0x3e);
  uVar9 = v_ect;
  lib_axis_set_a_u8(0xae7,0x3d,uVar9);
  uVar4 = lib_split1d_u16(0x1640,0x3f);
  uVar7 = v_air_p_ambient;
  lib_axis_set_a_u16(0x42,0x3d,uVar7);
  uVar5 = lib_split1d_u16(0x246c,0x3d);
  uVar10 = uVar3 + uVar4 + uVar5;
  cVar1 = CARRY2(uVar3,uVar4) + CARRY2(uVar3 + uVar4,uVar5);
  if (cVar1 == '\0') {
    uVar3 = (ushort)(uVar10 < 0x8000) << 1 | (ushort)(uVar10 == 0x8000) << 3;
  }
  else {
    uVar3 = 0;
  }
  if ((bool)((byte)(uVar3 >> 3) | (byte)(uVar3 >> 1) & 1)) {
    v_misf_base_thresh = 0;
  }
  else {
    uVar3 = uVar10 + 0x8000;
    if ((bool)cVar1 == uVar10 < 0x8000) {
      uVar10 = (ushort)(uVar3 < 0x7fff) << 1 | (ushort)(uVar3 == 0x7fff) << 3;
    }
    else {
      uVar10 = 0;
    }
    if (!(bool)((byte)(uVar10 >> 3) | (byte)(uVar10 >> 1) & 1)) {
      uVar3 = 0x7fff;
    }
    v_misf_base_thresh = uVar3;
  }
  uVar2 = v_rpm_u16;
  uVar7 = v_air_p_ambient;
  sVar6 = lib_map2d_u16_x16y16(0x7588,uVar2,uVar7);
  bVar8 = v_vss_kmh;
  if ((DAT_0f21f3 < bVar8) && (uVar10 = v_vss_tc_flags, (uVar10 & 0x10) == 0)) {
    v_misf_min_load_thr = sVar6 + -0x8000;
  }
  else {
    uVar7 = lib_sub_sat_s16(sVar6 + -0x8000,DAT_0f208a + -0x8000);
    v_misf_min_load_thr = uVar7;
  }
  return;
}


/* ---- disassembly ----
0cbebc  mov [-r0],r9
0cbebe  mov [-r0],r8
0cbec0  mov [-r0],r7
0cbec2  mov [-r0],r6
0cbec4  sub r0,#0x6
0cbec6  movb RL6,#0x2
0cbec8  LAB_0cbec8: movbz r4,RL6
0cbeca  movb RL5,[r4+#0xe285]
0cbece  movbz r4,RL6
0cbed0  movb [r4+#0xe286],RL5
0cbed4  subb RL6,#0x1
0cbed6  cmpb RL6,#0x0
0cbed8  jmpr cc_UGT,0x0cbec8
0cbeda  jnb 0xfd30.0x9,0x0cbee8
0cbede  movb RL4,#0x3f
0cbee2  movb 0xe286,RL4
0cbee6  jmpr cc_UC,0x0cbf18
0cbee8  LAB_0cbee8: movb RL4,0xf573
0cbeec  cmpb RL4,#0x0
0cbeee  jmpr cc_EQ,0x0cbefe
0cbef0  cmpb RL4,#0x1
0cbef2  jmpr cc_EQ,0x0cbf04
0cbef4  cmpb RL4,#0x2
0cbef6  jmpr cc_EQ,0x0cbf0a
0cbef8  cmpb RL4,#0x3
0cbefa  jmpr cc_EQ,0x0cbf10
0cbefc  jmpr cc_UC,0x0cbf14
0cbefe  LAB_0cbefe: movb RL6,0xe149
0cbf02  jmpr cc_UC,0x0cbf14
0cbf04  LAB_0cbf04: movb RL6,0xe14a
0cbf08  jmpr cc_UC,0x0cbf14
0cbf0a  LAB_0cbf0a: movb RL6,0xe14b
0cbf0e  jmpr cc_UC,0x0cbf14
0cbf10  LAB_0cbf10: movb RL6,0xe14c
0cbf14  LAB_0cbf14: movb 0xe286,RL6
0cbf18  LAB_0cbf18: mov r4,0xd05c
0cbf1c  mov r8,r4
0cbf1e  mov r5,#0x7fff
0cbf22  mulu r8,r5
0cbf24  mov r9,0xfe0c
0cbf28  mov r8,0xfe0e
0cbf2c  mov r2,0x1bc8
0cbf30  mov 0xfe0c,r9
0cbf34  mov 0xfe0e,r8
0cbf38  divlu r2
0cbf3a  mov r2,0xfe0e
0cbf3e  mov r3,#0x0
0cbf40  mov r8,r2
0cbf42  mov r9,r3
0cbf44  cmp r9,#0x0
0cbf46  jmpr cc_NE,0x0cbf4c
0cbf48  cmp r8,#0x7fff
0cbf4c  LAB_0cbf4c: jmpr cc_ULE,0x0cbf56
0cbf4e  jmpr cc_UC,0x0cbf50
0cbf50  LAB_0cbf50: mov r4,#0x7fff
0cbf54  jmpr cc_UC,0x0cbf58
0cbf56  LAB_0cbf56: mov r4,r8
0cbf58  LAB_0cbf58: mov 0xd17e,r4
0cbf5c  mov r12,#0x752
0cbf60  mov r13,#0x3d
0cbf64  mov r14,0xd10a
0cbf68  calls 0x09749e
0cbf6c  mov r12,#0x2ae6
0cbf70  mov r13,#0x3e
0cbf74  calls 0x0975b4
0cbf78  mov [r0],r4
0cbf7a  mov r12,#0xae7
0cbf7e  mov r13,#0x3d
0cbf82  movbz r14,0xe30e
0cbf86  calls 0x0973ea
0cbf8a  mov r12,#0x1640
0cbf8e  mov r13,#0x3f
0cbf92  calls 0x0975b4
0cbf96  mov [r0+#0x2],r4
0cbf9a  mov r12,#0x42
0cbf9e  mov r13,#0x3d
0cbfa2  mov r14,0xd0d8
0cbfa6  calls 0x09749e
0cbfaa  mov r12,#0x246c
0cbfae  mov r13,#0x3d
0cbfb2  calls 0x0975b4
0cbfb6  mov [r0+#0x4],r4
0cbfba  mov r8,[r0]
0cbfbc  mov r9,#0x0
0cbfbe  mov r4,[r0+#0x2]
0cbfc2  mov r5,#0x0
0cbfc4  add r8,r4
0cbfc6  addc r9,r5
0cbfc8  mov r4,[r0+#0x4]
0cbfcc  add r8,r4
0cbfce  addc r9,r5
0cbfd0  cmp r9,#0x0
0cbfd2  jmpr cc_NE,0x0cbfd8
0cbfd4  cmp r8,#0x8000
0cbfd8  LAB_0cbfd8: jmpr cc_ULE,0x0cbffa
0cbfda  sub r8,#0x8000
0cbfde  subc r9,#0x0
0cbfe0  cmp r9,#0x0
0cbfe2  jmpr cc_NE,0x0cbfe8
0cbfe4  cmp r8,#0x7fff
0cbfe8  LAB_0cbfe8: jmpr cc_ULE,0x0cbff2
0cbfea  jmpr cc_UC,0x0cbfec
0cbfec  LAB_0cbfec: mov r4,#0x7fff
0cbff0  jmpr cc_UC,0x0cbff4
0cbff2  LAB_0cbff2: mov r4,r8
0cbff4  LAB_0cbff4: mov 0xd184,r4
0cbff8  jmpr cc_UC,0x0cbffe
0cbffa  LAB_0cbffa: mov 0xd184,0xff1c
0cbffe  LAB_0cbffe: mov r12,#0x7588
0cc002  mov r13,0xd198
0cc006  mov r14,0xd0d8
0cc00a  calls 0x09778e
0cc00e  mov r7,r4
0cc010  sub r7,#0x8000
0cc014  movb RL4,0xe39e
0cc018  cmpb RL4,0x21f3
0cc01c  jmpr cc_ULE,0x0cc028
0cc01e  jb 0xfd8c.0x4,0x0cc028
0cc022  mov 0xd180,r7
0cc026  jmpr cc_UC,0x0cc03a
0cc028  LAB_0cc028: mov r12,r7
0cc02a  mov r13,0x208a
0cc02e  sub r13,#0x8000
0cc032  calls 0x09904a
0cc036  mov 0xd180,r4
0cc03a  LAB_0cc03a: add r0,#0x6
0cc03c  mov r6,[r0+]
0cc03e  mov r7,[r0+]
0cc040  mov r8,[r0+]
0cc042  mov r9,[r0+]
0cc044  rets
*/
