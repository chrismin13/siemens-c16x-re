// alt_field_load_10ms @ 09ddba  (1068 bytes)

/* WARNING: Removing unreachable block (ram,0x09e1a8) */
/* WARNING: Removing unreachable block (ram,0x09e04e) */
/* WARNING: Removing unreachable block (ram,0x09e088) */
/* WARNING: Removing unreachable block (ram,0x09e09a) */
/* WARNING: Removing unreachable block (ram,0x09e062) */
/* WARNING: Removing unreachable block (ram,0x09e1be) */
/* 10 ms Q2 (task 0x30 0d2940) Smart Charge ALT_MON duty & torque-offset estimator: computes raw
   duty 0xE026=0xE424/0xE426, filtered 0xE027 (by alt type 0xE38C), lead/lag filter 0xE41A/C/E,
   post-start ramp (0xF22C0) -> load offset 0xE414 for tq_alt_load_calc_10ms 0d7878 */

void alt_field_load_10ms(void)

{
  bool bVar1;
  bool bVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  byte bVar6;
  undefined1 uVar7;
  char cVar8;
  undefined2 uVar9;
  undefined1 uVar10;
  undefined1 extraout_RH4;
  undefined2 uVar11;
  undefined4 uVar12;
  int iVar13;
  short local_c;
  short local_a;
  
  if (v_alt_mon_cap_st == '\0') {
    uVar11 = v_alt_mon_high_4us;
    uVar9 = v_alt_mon_per_4us;
    lib_div_shl16_rnd_sat(uVar11,uVar9);
    v_alt_mon_duty_raw = extraout_RH4;
  }
  else if ((v_alt_mon_cap_st == '\x02') || (v_alt_mon_cap_st == '\x04')) {
    v_alt_mon_duty_raw = 0;
  }
  else if (v_alt_mon_cap_st == '\x01') {
    v_alt_mon_duty_raw = 0xff;
  }
  uVar3 = v_tq_flags_a;
  if ((uVar3 & 4) != 0) {
    cVar8 = DAT_00e38c;
    uVar11 = DAT_0f17d2;
    if ((cVar8 != '\x02') && (cVar8 = DAT_00e38c, uVar11 = DAT_0f17d0, cVar8 != '\x01')) {
      uVar11 = DAT_0f17ce;
    }
    uVar7 = v_alt_mon_duty_filt;
    uVar10 = v_alt_mon_duty_raw;
    uVar10 = lib_lerp_u16(uVar7,uVar10,uVar11);
    v_alt_mon_duty_filt = uVar10;
  }
  uVar3 = v_eng_state_flags;
  if ((uVar3 & 0x100) != 0) {
    return;
  }
  if (DAT_0f222f == '\0') {
    sVar5 = v_idle_rpm_target;
    uVar3 = v_rpm_u16;
    if (uVar3 <= (ushort)(sVar5 + DAT_0f17e4)) {
      sVar5 = v_idle_rpm_target;
      uVar3 = v_rpm_u16;
      uVar4 = v_rpm_u16;
      if (sVar5 + DAT_0f17e6 != uVar4 && uVar3 <= (ushort)(sVar5 + DAT_0f17e6)) {
        uVar3 = v_alt_ctrl_flags;
        v_alt_ctrl_flags = uVar3 & 0xffdf;
        uVar3 = v_idle_rpm_target;
        v_alt_ref_rpm_u8 = (char)(uVar3 >> 5);
      }
      goto LAB_09de76;
    }
  }
  uVar3 = v_alt_ctrl_flags;
  v_alt_ctrl_flags = uVar3 | 0x20;
  uVar10 = v_rpm_u8;
  v_alt_ref_rpm_u8 = uVar10;
LAB_09de76:
  bVar6 = v_alt_mon_duty_raw;
  uVar3 = DAT_00e41a;
  local_c = (ushort)bVar6 * 0x100 - uVar3;
  local_a = -(ushort)((ushort)bVar6 * 0x100 < uVar3);
  bVar1 = local_a < 0;
  if (bVar1) {
    bVar2 = local_c != 0;
    local_c = -local_c;
    local_a = -(local_a + (ushort)bVar2);
  }
  lib_rt_mul_i32_mem();
  if (local_c == 0 && local_a == 0) {
    if (bVar1) {
      sVar5 = DAT_00e41a;
      DAT_00e41a = sVar5 + -1;
    }
    else {
      sVar5 = DAT_00e41a;
      DAT_00e41a = sVar5 + 1;
    }
  }
  else if (bVar1) {
    sVar5 = DAT_00e41a;
    DAT_00e41a = sVar5 - local_a;
  }
  else {
    sVar5 = DAT_00e41a;
    DAT_00e41a = sVar5 + local_a;
  }
  uVar3 = DAT_00e41a;
  uVar4 = DAT_00e41c;
  local_c = uVar3 - uVar4;
  local_a = -(ushort)(uVar3 < uVar4);
  bVar1 = local_a < 0;
  if (bVar1) {
    bVar2 = local_c != 0;
    local_c = -local_c;
    local_a = -(local_a + (ushort)bVar2);
  }
  lib_rt_mul_i32_mem();
  if (local_c == 0 && local_a == 0) {
    if (bVar1) {
      sVar5 = DAT_00e41c;
      DAT_00e41c = sVar5 + -1;
    }
    else {
      sVar5 = DAT_00e41c;
      DAT_00e41c = sVar5 + 1;
    }
  }
  else if (bVar1) {
    sVar5 = DAT_00e41c;
    DAT_00e41c = sVar5 - local_a;
  }
  else {
    sVar5 = DAT_00e41c;
    DAT_00e41c = sVar5 + local_a;
  }
  uVar3 = DAT_00e41a;
  uVar4 = DAT_00e41c;
  DAT_00e41e = (uVar3 - uVar4 >> 1 | (ushort)(uVar3 < uVar4) * -0x8000) + 0x7fff;
  uVar3 = v_eng_state_flags;
  if ((((uVar3 & 0x1000) == 0) && (uVar3 = v_eng_state_flags, (uVar3 & 0x2000) == 0)) &&
     (uVar3 = v_eng_state_flags, (uVar3 & 0x200) == 0)) {
    uVar3 = v_eng_state_flags;
    if ((uVar3 & 0x800) == 0) {
      DAT_00e422 = DAT_0f17d4;
    }
    else {
      DAT_00e422 = DAT_0f17d6;
    }
  }
  else {
    DAT_00e422 = DAT_0f17d8;
  }
  if (c_alt_ramp_mod_en != '\0') {
    uVar11 = v_eng_run_time_100ms;
    uVar12 = lib_rt_div_s32();
    uVar3 = (ushort)uVar12 - DAT_0f17ec;
    sVar5 = (short)((uint)uVar12 >> 0x10) - (ushort)((ushort)uVar12 < DAT_0f17ec);
    uVar4 = (ushort)(DAT_0f17ee < uVar3);
    if ((-sVar5 != uVar4 || DAT_0f17ee != uVar3) &&
        (short)(-sVar5 - uVar4) < 0 ==
        (SBORROW2(0,sVar5) != SBORROW2(-sVar5,(ushort)(DAT_0f17ee < uVar3)))) {
      uVar11 = DAT_00e422;
      uVar11 = lib_absdiff_u16(uVar11,16000);
      lib_mul_s32_u16_sat(uVar3,sVar5,uVar11);
      iVar13 = lib_rt_div_s32();
      uVar3 = DAT_00e422;
      if (uVar3 < 16000) {
        if (iVar13 < 16000) {
          if (iVar13 < -31999) {
            DAT_00e422 = 48000;
          }
          else {
            DAT_00e422 = 16000 - (short)iVar13;
          }
        }
        else {
          DAT_00e422 = 0;
        }
      }
      else if (iVar13 < -16000) {
        DAT_00e422 = 0;
      }
      else if (iVar13 < 32000) {
        DAT_00e422 = (short)iVar13 + 16000;
      }
      else {
        DAT_00e422 = 48000;
      }
    }
  }
  uVar3 = DAT_00e41e;
  uVar4 = DAT_00e420;
  local_c = uVar3 - uVar4;
  local_a = -(ushort)(uVar3 < uVar4);
  bVar1 = local_a < 0;
  if (bVar1) {
    bVar2 = local_c != 0;
    local_c = -local_c;
    local_a = -(local_a + (ushort)bVar2);
  }
  lib_rt_mul_i32_mem();
  if (local_c == 0 && local_a == 0) {
    if (bVar1) {
      sVar5 = DAT_00e420;
      DAT_00e420 = sVar5 + -1;
    }
    else {
      sVar5 = DAT_00e420;
      DAT_00e420 = sVar5 + 1;
    }
  }
  else if (bVar1) {
    sVar5 = DAT_00e420;
    DAT_00e420 = sVar5 - local_a;
  }
  else {
    sVar5 = DAT_00e420;
    DAT_00e420 = sVar5 + local_a;
  }
  uVar3 = v_alt_ctrl_flags;
  if ((uVar3 & 0x20) == 0) {
    uVar11 = DAT_00e420;
    lib_rt_mul_32x32();
    uVar11 = DAT_00e41e;
    uVar11 = DAT_00e422;
    iVar13 = lib_rt_mul_32x32();
    iVar13 = iVar13 >> 0xe;
    if (iVar13 < -0x8000) {
      v_alt_tq_duty_ofs = 0x8000;
    }
    else if (iVar13 < 0x8000) {
      v_alt_tq_duty_ofs = (short)iVar13;
    }
    else {
      v_alt_tq_duty_ofs = 0x7fff;
    }
  }
  else {
    v_alt_tq_duty_ofs = 0;
  }
  return;
}


/* ---- disassembly ----
09ddba  mov [-r0],r9
09ddbc  mov [-r0],r8
09ddbe  mov [-r0],r7
09ddc0  mov [-r0],r6
09ddc2  sub r0,#0x4
09ddc4  movb RL4,0xf563
09ddc8  cmpb RL4,#0x0
09ddca  jmpr cc_EQ,0x09dde6
09ddcc  cmpb RL4,#0x2
09ddce  jmpr cc_EQ,0x09ddda
09ddd0  cmpb RL4,#0x4
09ddd2  jmpr cc_EQ,0x09ddda
09ddd4  cmpb RL4,#0x1
09ddd6  jmpr cc_EQ,0x09dde0
09ddd8  jmpr cc_UC,0x09ddfc
09ddda  LAB_09ddda: movb 0xe026,0xff1c
09ddde  jmpr cc_UC,0x09ddfc
09dde0  LAB_09dde0: movb 0xe026,0xff1e
09dde4  jmpr cc_UC,0x09ddfc
09dde6  LAB_09dde6: mov r12,0xe424
09ddea  mov r13,0xe426
09ddee  calls 0x098770
09ddf2  mov r8,r4
09ddf4  mov r4,r8
09ddf6  shr r4,#0x8
09ddf8  movb 0xe026,RL4
09ddfc  LAB_09ddfc: jnb 0xfd80.0x2,0x09de32
09de00  movb RL4,0xe38c
09de04  cmpb RL4,#0x2
09de06  jmpr cc_NE,0x09de0e
09de08  mov r8,0x17d2
09de0c  jmpr cc_UC,0x09de20
09de0e  LAB_09de0e: movb RL4,0xe38c
09de12  cmpb RL4,#0x1
09de14  jmpr cc_NE,0x09de1c
09de16  mov r8,0x17d0
09de1a  jmpr cc_UC,0x09de20
09de1c  LAB_09de1c: mov r8,0x17ce
09de20  LAB_09de20: movbz r12,0xe027
09de24  movbz r13,0xe026
09de28  mov r14,r8
09de2a  calls 0x098580
09de2e  movb 0xe027,RL4
09de32  LAB_09de32: jnb 0xfd30.0x8,0x09de3a
09de36  jmpa cc_UC,0x09e1da
09de3a  LAB_09de3a: movb RL4,0x222f
09de3e  cmpb RL4,#0x0
09de40  jmpr cc_NE,0x09de50
09de42  mov r4,0xd1ac
09de46  add r4,0x17e4
09de4a  cmp r4,0xd198
09de4e  jmpr cc_NC,0x09de5c
09de50  LAB_09de50: bset 0xfd1a.0x5
09de52  movb RL4,0xe2c0
09de56  movb 0xe028,RL4
09de5a  jmpr cc_UC,0x09de76
09de5c  LAB_09de5c: mov r4,0xd1ac
09de60  add r4,0x17e6
09de64  cmp r4,0xd198
09de68  jmpr cc_ULE,0x09de76
09de6a  bclr 0xfd1a.0x5
09de6c  mov r4,0xd1ac
09de70  shr r4,#0x5
09de72  movb 0xe028,RL4
09de76  LAB_09de76: movbz r4,0xe026
09de7a  mov r5,#0x0
09de7c  movb RH5,RL5
09de7e  movb RL5,RH4
09de80  shl r4,#0x8
09de82  mov r10,0xe41a
09de86  mov r11,#0x0
09de88  sub r4,r10
09de8a  subc r5,r11
09de8c  mov r6,r4
09de8e  mov r7,r5
09de90  sub r4,#0x0
09de92  subc r5,#0x0
09de94  jmpr cc_SGE,0x09deaa
09de96  bset r9.0x0
09de98  mov r4,r6
09de9a  mov r5,r7
09de9c  neg r4
09de9e  addc r5,#0x0
09dea0  neg r5
09dea2  mov [r0],r4
09dea4  mov [r0+#0x2],r5
09dea8  jmpr cc_UC,0x09deb6
09deaa  LAB_09deaa: bclr r9.0x0
09deac  mov r4,r6
09deae  mov r5,r7
09deb0  mov [r0],r4
09deb2  mov [r0+#0x2],r5
09deb6  LAB_09deb6: mov r10,0x17dc
09deba  mov r11,#0x0
09debc  mov r4,r0
09debe  calls 0x0df4c2
09dec2  mov r4,[r0]
09dec4  mov r5,[r0+#0x2]
09dec8  mov r2,r4
09deca  or r2,r5
09decc  jmpr cc_NE,0x09dede
09dece  jnb r9.0x0,0x09ded8
09ded2  add 0xe41a,0xff1e
09ded6  jmpr cc_UC,0x09df04
09ded8  LAB_09ded8: sub 0xe41a,0xff1e
09dedc  jmpr cc_UC,0x09df04
09dede  LAB_09dede: jnb r9.0x0,0x09def4
09dee2  mov r4,[r0]
09dee4  mov r5,[r0+#0x2]
09dee8  mov r4,r5
09deea  mov r5,0xff1c
09deee  sub 0xe41a,r4
09def2  jmpr cc_UC,0x09df04
09def4  LAB_09def4: mov r4,[r0]
09def6  mov r5,[r0+#0x2]
09defa  mov r4,r5
09defc  mov r5,0xff1c
09df00  add 0xe41a,r4
09df04  LAB_09df04: mov r4,0xe41a
09df08  mov r5,#0x0
09df0a  mov r10,0xe41c
09df0e  mov r11,#0x0
09df10  sub r4,r10
09df12  subc r5,r11
09df14  mov r6,r4
09df16  mov r7,r5
09df18  sub r4,#0x0
09df1a  subc r5,#0x0
09df1c  jmpr cc_SGE,0x09df32
09df1e  bset r9.0x0
09df20  mov r4,r6
09df22  mov r5,r7
09df24  neg r4
09df26  addc r5,#0x0
09df28  neg r5
09df2a  mov [r0],r4
09df2c  mov [r0+#0x2],r5
09df30  jmpr cc_UC,0x09df3e
09df32  LAB_09df32: bclr r9.0x0
09df34  mov r4,r6
09df36  mov r5,r7
09df38  mov [r0],r4
09df3a  mov [r0+#0x2],r5
09df3e  LAB_09df3e: mov r10,0x17de
09df42  mov r11,#0x0
09df44  mov r4,r0
09df46  calls 0x0df4c2
09df4a  mov r4,[r0]
09df4c  mov r5,[r0+#0x2]
09df50  mov r2,r4
09df52  or r2,r5
09df54  jmpr cc_NE,0x09df66
09df56  jnb r9.0x0,0x09df60
09df5a  add 0xe41c,0xff1e
09df5e  jmpr cc_UC,0x09df8c
09df60  LAB_09df60: sub 0xe41c,0xff1e
09df64  jmpr cc_UC,0x09df8c
09df66  LAB_09df66: jnb r9.0x0,0x09df7c
09df6a  mov r4,[r0]
09df6c  mov r5,[r0+#0x2]
09df70  mov r4,r5
09df72  mov r5,0xff1c
09df76  sub 0xe41c,r4
09df7a  jmpr cc_UC,0x09df8c
09df7c  LAB_09df7c: mov r4,[r0]
09df7e  mov r5,[r0+#0x2]
09df82  mov r4,r5
09df84  mov r5,0xff1c
09df88  add 0xe41c,r4
09df8c  LAB_09df8c: mov r4,0xe41a
09df90  mov r5,#0x0
09df92  mov r10,0xe41c
09df96  mov r11,#0x0
09df98  sub r4,r10
09df9a  subc r5,r11
09df9c  shr r4,#0x1
09df9e  bmov r4.0xf,r5.0x0
09dfa2  ashr r5,#0x1
09dfa4  add r4,#0x7fff
09dfa8  mov 0xe41e,r4
09dfac  jb 0xfd30.0xc,0x09dfb8
09dfb0  jb 0xfd30.0xd,0x09dfb8
09dfb4  jnb 0xfd30.0x9,0x09dfc2
09dfb8  LAB_09dfb8: mov r4,0x17d8
09dfbc  mov 0xe422,r4
09dfc0  jmpr cc_UC,0x09dfd8
09dfc2  LAB_09dfc2: jnb 0xfd30.0xb,0x09dfd0
09dfc6  mov r4,0x17d6
09dfca  mov 0xe422,r4
09dfce  jmpr cc_UC,0x09dfd8
09dfd0  LAB_09dfd0: mov r4,0x17d4
09dfd4  mov 0xe422,r4
09dfd8  LAB_09dfd8: movb RL4,0x22c0
09dfdc  cmpb RL4,#0x0
09dfde  jmpr cc_EQ,0x09e0b4
09dfe0  mov r4,0xc92a
09dfe4  mov r2,#0xa
09dfe6  mulu r4,r2
09dfe8  mov r5,0xfe0c
09dfec  mov r4,0xfe0e
09dff0  mov r10,#0x3
09dff2  mov r11,#0x0
09dff4  calls 0x0df60a
09dff8  mov r6,r4
09dffa  mov r7,r5
09dffc  mov r4,0x17ec
09e000  mov r5,#0x0
09e002  sub r6,r4
09e004  subc r7,r5
09e006  mov r4,0x17ee
09e00a  sub r4,r6
09e00c  subc r5,r7
09e00e  jmpr cc_SLE,0x09e0b4
09e010  mov r12,0xe422
09e014  mov r13,#0x3e80
09e018  calls 0x099070
09e01c  mov r8,r4
09e01e  mov r12,r6
09e020  mov r13,r7
09e022  mov r14,r8
09e024  calls 0x098d44
09e028  mov r6,r4
09e02a  mov r7,r5
09e02c  mov r10,0x17ee
09e030  mov r11,#0x0
09e032  mov r4,r6
09e034  mov r5,r7
09e036  calls 0x0df60a
09e03a  mov r6,r4
09e03c  mov r7,r5
09e03e  mov r4,0xe422
09e042  cmp r4,#0x3e80
09e046  jmpr cc_NC,0x09e080
09e048  cmp r7,#0x0
09e04a  jmpr cc_SLT,0x09e05a
09e04c  jmpr cc_SGT,0x09e054
09e04e  cmp r6,#0x3e80
09e052  jmpr cc_C,0x09e05a
09e054  LAB_09e054: mov 0xe422,0xff1c
09e058  jmpr cc_UC,0x09e0b4
09e05a  LAB_09e05a: cmp r7,#0xffff
09e05e  jmpr cc_SGT,0x09e072
09e060  jmpr cc_SLT,0x09e068
09e062  cmp r6,#0x8300
09e066  jmpr cc_UGT,0x09e072
09e068  LAB_09e068: mov r4,#0xbb80
09e06c  mov 0xe422,r4
09e070  jmpr cc_UC,0x09e0b4
09e072  LAB_09e072: mov r4,r6
09e074  neg r4
09e076  add r4,#0x3e80
09e07a  mov 0xe422,r4
09e07e  jmpr cc_UC,0x09e0b4
09e080  LAB_09e080: cmp r7,#0xffff
09e084  jmpr cc_SGT,0x09e094
09e086  jmpr cc_SLT,0x09e08e
09e088  cmp r6,#0xc180
09e08c  jmpr cc_NC,0x09e094
09e08e  LAB_09e08e: mov 0xe422,0xff1c
09e092  jmpr cc_UC,0x09e0b4
09e094  LAB_09e094: cmp r7,#0x0
09e096  jmpr cc_SLT,0x09e0aa
09e098  jmpr cc_SGT,0x09e0a0
09e09a  cmp r6,#0x7d00
09e09e  jmpr cc_C,0x09e0aa
09e0a0  LAB_09e0a0: mov r4,#0xbb80
09e0a4  mov 0xe422,r4
09e0a8  jmpr cc_UC,0x09e0b4
09e0aa  LAB_09e0aa: mov r4,r6
09e0ac  add r4,#0x3e80
09e0b0  mov 0xe422,r4
09e0b4  LAB_09e0b4: mov r4,0xe41e
09e0b8  mov r5,#0x0
09e0ba  mov r10,0xe420
09e0be  mov r11,#0x0
09e0c0  sub r4,r10
09e0c2  subc r5,r11
09e0c4  mov r6,r4
09e0c6  mov r7,r5
09e0c8  sub r4,#0x0
09e0ca  subc r5,#0x0
09e0cc  jmpr cc_SGE,0x09e0e2
09e0ce  bset r9.0x0
09e0d0  mov r4,r6
09e0d2  mov r5,r7
09e0d4  neg r4
09e0d6  addc r5,#0x0
09e0d8  neg r5
09e0da  mov [r0],r4
09e0dc  mov [r0+#0x2],r5
09e0e0  jmpr cc_UC,0x09e0ee
09e0e2  LAB_09e0e2: bclr r9.0x0
09e0e4  mov r4,r6
09e0e6  mov r5,r7
09e0e8  mov [r0],r4
09e0ea  mov [r0+#0x2],r5
09e0ee  LAB_09e0ee: mov r10,0x17e0
09e0f2  mov r11,#0x0
09e0f4  mov r4,r0
09e0f6  calls 0x0df4c2
09e0fa  mov r4,[r0]
09e0fc  mov r5,[r0+#0x2]
09e100  mov r2,r4
09e102  or r2,r5
09e104  jmpr cc_NE,0x09e116
09e106  jnb r9.0x0,0x09e110
09e10a  add 0xe420,0xff1e
09e10e  jmpr cc_UC,0x09e13c
09e110  LAB_09e110: sub 0xe420,0xff1e
09e114  jmpr cc_UC,0x09e13c
09e116  LAB_09e116: jnb r9.0x0,0x09e12c
09e11a  mov r4,[r0]
09e11c  mov r5,[r0+#0x2]
09e120  mov r4,r5
09e122  mov r5,0xff1c
09e126  sub 0xe420,r4
09e12a  jmpr cc_UC,0x09e13c
09e12c  LAB_09e12c: mov r4,[r0]
09e12e  mov r5,[r0+#0x2]
09e132  mov r4,r5
09e134  mov r5,0xff1c
09e138  add 0xe420,r4
09e13c  LAB_09e13c: jb 0xfd1a.0x5,0x09e1d6
09e140  mov r6,0xe420
09e144  mov r7,#0x0
09e146  sub r6,#0x7fff
09e14a  subc r7,#0x0
09e14c  mov r10,0x17da
09e150  mov r11,#0x0
09e152  sub r10,#0x7fff
09e156  subc r11,#0x0
09e158  mov r4,r6
09e15a  mov r5,r7
09e15c  calls 0x0df5ea
09e160  mov r6,r4
09e162  mov r7,r5
09e164  mov r4,r7
09e166  shr r6,#0xf
09e168  ashr r7,#0xf
09e16a  shl r4,#0x1
09e16c  or r6,r4
09e16e  mov r4,0xe41e
09e172  mov r5,#0x0
09e174  sub r4,#0x7fff
09e178  subc r5,#0x0
09e17a  add r6,r4
09e17c  addc r7,r5
09e17e  mov r4,0xe422
09e182  mov r5,#0x0
09e184  sub r4,#0x3e80
09e188  subc r5,#0x0
09e18a  mov r10,r6
09e18c  mov r11,r7
09e18e  calls 0x0df5ea
09e192  mov r2,r5
09e194  shr r4,#0xe
09e196  ashr r5,#0xe
09e198  shl r2,#0x2
09e19a  or r4,r2
09e19c  mov r6,r4
09e19e  mov r7,r5
09e1a0  cmp r7,#0xffff
09e1a4  jmpr cc_SGT,0x09e1b8
09e1a6  jmpr cc_SLT,0x09e1ae
09e1a8  cmp r6,#0x8000
09e1ac  jmpr cc_NC,0x09e1b8
09e1ae  LAB_09e1ae: mov r4,#0x8000
09e1b2  mov 0xe414,r4
09e1b6  jmpr cc_UC,0x09e1da
09e1b8  LAB_09e1b8: cmp r7,#0x0
09e1ba  jmpr cc_SLT,0x09e1ce
09e1bc  jmpr cc_SGT,0x09e1c4
09e1be  cmp r6,#0x7fff
09e1c2  jmpr cc_ULE,0x09e1ce
09e1c4  LAB_09e1c4: mov r4,#0x7fff
09e1c8  mov 0xe414,r4
09e1cc  jmpr cc_UC,0x09e1da
09e1ce  LAB_09e1ce: mov r4,r6
09e1d0  mov 0xe414,r4
09e1d4  jmpr cc_UC,0x09e1da
09e1d6  LAB_09e1d6: mov 0xe414,0xff1c
09e1da  LAB_09e1da: add r0,#0x4
09e1dc  mov r6,[r0+]
09e1de  mov r7,[r0+]
09e1e0  mov r8,[r0+]
09e1e2  mov r9,[r0+]
09e1e4  rets
*/
