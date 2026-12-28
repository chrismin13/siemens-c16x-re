// ign_base_angle @ 0ba6f6  (1092 bytes)

/* base angle 0xC91D: 4 cam-corner maps + lambda corr + 5th map weighted by cam position */

void ign_base_angle(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  char cVar5;
  ushort uVar6;
  undefined2 uVar7;
  short sVar8;
  byte bVar9;
  byte bVar10;
  
  if ((v_tq_ctrl_flags & 2) != 0) {
    lib_axis_set_a_u16(0x8d8,0x1d,v_lam_w);
    DAT_00c91e = lib_split1d_u8(0x2524,0x1d);
    lib_axis_set_a_u8(0x3f7,0x1d,v_rpm32);
    lib_axis_set_b_u8(0x408,0x1d,v_air_charge_pred._1_1_);
    DAT_00c91f = lib_split2d_u8(0x2164,0x1d);
    DAT_00c920 = lib_split2d_u8(0x22e4,0x1d);
    DAT_00c921 = lib_split2d_u8(0x2224,0x1d);
    DAT_00c922 = lib_split2d_u8(0x23a4,0x1d);
    DAT_00c923 = lib_split2d_u8(0x2464,0x1d);
    bVar1 = v_cam_in_pos_filt;
    bVar10 = DAT_00c920;
    bVar9 = DAT_00c922;
    if ((v_cam_in_pos_filt < c_cam_in_mon_win_lo._1_1_) &&
       (bVar10 = DAT_00c91f, bVar9 = DAT_00c921, c_ign_blend_in_lo < v_cam_in_pos_filt)) {
      if (DAT_00c91f < DAT_00c920) {
        cVar5 = DAT_00c920 - DAT_00c91f;
      }
      else if (DAT_00c920 < DAT_00c91f) {
        cVar5 = DAT_00c91f - DAT_00c920;
      }
      else {
        cVar5 = '\0';
      }
      uVar3 = lib_sub_sat_u8(c_cam_in_mon_win_lo._1_1_,c_ign_blend_in_lo);
      uVar4 = lib_sub_sat_u8(bVar1,c_ign_blend_in_lo);
      cVar5 = lib_muldiv_u16_rnd_sat(uVar4,cVar5,uVar3);
      bVar1 = v_cam_in_pos_filt;
      if (DAT_00c920 < DAT_00c91f) {
        cVar5 = -cVar5;
      }
      bVar10 = cVar5 + DAT_00c91f;
      if (DAT_00c921 < DAT_00c922) {
        cVar5 = DAT_00c922 - DAT_00c921;
      }
      else if (DAT_00c922 < DAT_00c921) {
        cVar5 = DAT_00c921 - DAT_00c922;
      }
      else {
        cVar5 = '\0';
      }
      uVar3 = lib_sub_sat_u8(c_cam_in_mon_win_lo._1_1_,c_ign_blend_in_lo);
      uVar4 = lib_sub_sat_u8(bVar1,c_ign_blend_in_lo);
      cVar5 = lib_muldiv_u16_rnd_sat(uVar4,cVar5,uVar3);
      if (DAT_00c922 < DAT_00c921) {
        bVar9 = DAT_00c921 - cVar5;
      }
      else {
        bVar9 = cVar5 + DAT_00c921;
      }
    }
    bVar1 = v_cam_ex_pos_filt;
    bVar2 = bVar9;
    if ((c_cam_ex_mon_win_lo._1_1_ < v_cam_ex_pos_filt) &&
       (bVar2 = bVar10, v_cam_ex_pos_filt < c_ign_blend_ex_hi)) {
      if (bVar10 < bVar9) {
        cVar5 = bVar9 - bVar10;
      }
      else if (bVar9 < bVar10) {
        cVar5 = bVar10 - bVar9;
      }
      else {
        cVar5 = '\0';
      }
      uVar3 = lib_sub_sat_u8(c_ign_blend_ex_hi,c_cam_ex_mon_win_lo._1_1_);
      uVar4 = lib_sub_sat_u8(c_ign_blend_ex_hi,bVar1);
      cVar5 = lib_muldiv_u16_rnd_sat(uVar4,cVar5,uVar3);
      if (bVar9 < bVar10) {
        bVar2 = bVar10 - cVar5;
      }
      else {
        bVar2 = bVar10 + cVar5;
      }
    }
    DAT_00c924 = bVar2;
    bVar1 = c_cam_in_mon_win_hi._1_1_;
    bVar10 = DAT_00c920;
    bVar9 = DAT_00c922;
    if ((c_cam_in_mon_win_hi._1_1_ < c_cam_in_mon_win_lo._1_1_) &&
       (bVar10 = DAT_00c91f, bVar9 = DAT_00c921, c_ign_blend_in_lo < c_cam_in_mon_win_hi._1_1_)) {
      if (DAT_00c91f < DAT_00c920) {
        cVar5 = DAT_00c920 - DAT_00c91f;
      }
      else if (DAT_00c920 < DAT_00c91f) {
        cVar5 = DAT_00c91f - DAT_00c920;
      }
      else {
        cVar5 = '\0';
      }
      uVar3 = lib_sub_sat_u8(c_cam_in_mon_win_lo._1_1_,c_ign_blend_in_lo);
      uVar4 = lib_sub_sat_u8(bVar1,c_ign_blend_in_lo);
      cVar5 = lib_muldiv_u16_rnd_sat(uVar4,cVar5,uVar3);
      bVar1 = c_cam_in_mon_win_hi._1_1_;
      if (DAT_00c920 < DAT_00c91f) {
        cVar5 = -cVar5;
      }
      bVar10 = cVar5 + DAT_00c91f;
      if (DAT_00c921 < DAT_00c922) {
        cVar5 = DAT_00c922 - DAT_00c921;
      }
      else if (DAT_00c922 < DAT_00c921) {
        cVar5 = DAT_00c921 - DAT_00c922;
      }
      else {
        cVar5 = '\0';
      }
      uVar3 = lib_sub_sat_u8(c_cam_in_mon_win_lo._1_1_,c_ign_blend_in_lo);
      uVar4 = lib_sub_sat_u8(bVar1,c_ign_blend_in_lo);
      cVar5 = lib_muldiv_u16_rnd_sat(uVar4,cVar5,uVar3);
      if (DAT_00c922 < DAT_00c921) {
        bVar9 = DAT_00c921 - cVar5;
      }
      else {
        bVar9 = cVar5 + DAT_00c921;
      }
    }
    bVar1 = c_cam_ex_mon_win_hi._1_1_;
    bVar2 = bVar9;
    if ((c_cam_ex_mon_win_lo._1_1_ < c_cam_ex_mon_win_hi._1_1_) &&
       (bVar2 = bVar10, c_cam_ex_mon_win_hi._1_1_ < c_ign_blend_ex_hi)) {
      if (bVar10 < bVar9) {
        cVar5 = bVar9 - bVar10;
      }
      else if (bVar9 < bVar10) {
        cVar5 = bVar10 - bVar9;
      }
      else {
        cVar5 = '\0';
      }
      uVar3 = lib_sub_sat_u8(c_ign_blend_ex_hi,c_cam_ex_mon_win_lo._1_1_);
      uVar4 = lib_sub_sat_u8(c_ign_blend_ex_hi,bVar1);
      cVar5 = lib_muldiv_u16_rnd_sat(uVar4,cVar5,uVar3);
      if (bVar9 < bVar10) {
        bVar2 = bVar10 - cVar5;
      }
      else {
        bVar2 = bVar10 + cVar5;
      }
    }
    DAT_00c925 = bVar2;
    lib_axis_set_a_u8(0xcb7,0x1c,v_cam_in_pos_filt);
    lib_axis_set_b_u8(0xcbf,0x1c,v_cam_ex_pos_filt);
    DAT_00c926 = lib_split2d_u8((short)&m_ign_base_cam_w,0x1c);
    uVar3 = lib_add_sat_u8(DAT_00c923 >> 1,0x7f);
    uVar6 = lib_sub_sat_u8(uVar3,DAT_00c925 >> 1);
    uVar7 = lib_sub_s16_u16_sat_s16((uVar6 & 0xff) << 1,0xfe);
    uVar7 = lib_mul_q14_sat(uVar7,(ushort)DAT_00c926 * 0x100 + -0x8000);
    sVar8 = lib_add_u16_s16_sat_s16(0x3f,uVar7);
    sVar8 = (ushort)DAT_00c924 + sVar8 + (ushort)DAT_00c91e + -0x7e;
    if (sVar8 < 0x100) {
      if (sVar8 < 0) {
        v_ign_base = 0;
      }
      else {
        v_ign_base = (undefined1)sVar8;
      }
    }
    else {
      v_ign_base = 0xff;
    }
  }
  return;
}


/* ---- disassembly ----
0ba6f6  mov [-r0],r8
0ba6f8  mov [-r0],r7
0ba6fa  mov [-r0],r6
0ba6fc  jb 0xfd6c.0x1,0x0ba704
0ba700  jmpa cc_UC,0x0bab32
0ba704  LAB_0ba704: mov r12,#0x8d8
0ba708  mov r13,#0x1d
0ba70c  mov r14,0xe74e
0ba710  calls 0x0a30b6
0ba714  mov r12,#0x2524
0ba718  mov r13,#0x1d
0ba71c  calls 0x0a3168
0ba720  movb 0xc91e,RL4
0ba724  mov r12,#0x3f7
0ba728  mov r13,#0x1d
0ba72c  movbz r14,0xcada
0ba730  calls 0x0a3002
0ba734  mov r12,#0x408
0ba738  mov r13,#0x1d
0ba73c  movbz r14,0xd6df
0ba740  calls 0x0a3058
0ba744  mov r12,#0x2164
0ba748  mov r13,#0x1d
0ba74c  calls 0x0a31d8
0ba750  movb 0xc91f,RL4
0ba754  mov r12,#0x22e4
0ba758  mov r13,#0x1d
0ba75c  calls 0x0a31d8
0ba760  movb 0xc920,RL4
0ba764  mov r12,#0x2224
0ba768  mov r13,#0x1d
0ba76c  calls 0x0a31d8
0ba770  movb 0xc921,RL4
0ba774  mov r12,#0x23a4
0ba778  mov r13,#0x1d
0ba77c  calls 0x0a31d8
0ba780  movb 0xc922,RL4
0ba784  mov r12,#0x2464
0ba788  mov r13,#0x1d
0ba78c  calls 0x0a31d8
0ba790  movb 0xc923,RL4
0ba794  movb RL2,0xd41e
0ba798  cmpb RL2,0xfe
0ba79c  jmpr cc_C,0x0ba7aa
0ba79e  movb RL7,0xc920
0ba7a2  movb RL6,0xc922
0ba7a6  jmpa cc_UC,0x0ba89a
0ba7aa  LAB_0ba7aa: cmpb RL2,0xff
0ba7ae  jmpr cc_UGT,0x0ba7bc
0ba7b0  movb RL7,0xc91f
0ba7b4  movb RL6,0xc921
0ba7b8  jmpa cc_UC,0x0ba89a
0ba7bc  LAB_0ba7bc: movb RL6,0xc920
0ba7c0  cmpb RL6,0xc91f
0ba7c4  jmpr cc_ULE,0x0ba7ce
0ba7c6  movb RL1,RL6
0ba7c8  subb RL1,0xc91f
0ba7cc  jmpr cc_UC,0x0ba7e4
0ba7ce  LAB_0ba7ce: movb RL6,0xc920
0ba7d2  cmpb RL6,0xc91f
0ba7d6  jmpr cc_NC,0x0ba7e2
0ba7d8  movb RL1,0xc91f
0ba7dc  subb RL1,0xc920
0ba7e0  jmpr cc_UC,0x0ba7e4
0ba7e2  LAB_0ba7e2: movb RL1,#0x0
0ba7e4  LAB_0ba7e4: mov r8,r2
0ba7e6  mov r6,r1
0ba7e8  movbz r12,0xfe
0ba7ec  movbz r13,0xff
0ba7f0  calls 0x0a4e94
0ba7f4  movbz r7,RL4
0ba7f6  mov r2,r8
0ba7f8  movbz r12,RL2
0ba7fa  movbz r13,0xff
0ba7fe  calls 0x0a4e94
0ba802  movbz r12,RL4
0ba804  mov r1,r6
0ba806  movbz r13,RL1
0ba808  mov r14,r7
0ba80a  calls 0x0a461a
0ba80e  movb RL2,RL4
0ba810  movb RL6,0xc920
0ba814  cmpb RL6,0xc91f
0ba818  jmpr cc_NC,0x0ba822
0ba81a  movb RL7,0xc91f
0ba81e  subb RL7,RL2
0ba820  jmpr cc_UC,0x0ba828
0ba822  LAB_0ba822: movb RL7,RL2
0ba824  addb RL7,0xc91f
0ba828  LAB_0ba828: movb RL2,0xd41e
0ba82c  movb RL6,0xc922
0ba830  cmpb RL6,0xc921
0ba834  jmpr cc_ULE,0x0ba83e
0ba836  movb RL1,RL6
0ba838  subb RL1,0xc921
0ba83c  jmpr cc_UC,0x0ba854
0ba83e  LAB_0ba83e: movb RL6,0xc922
0ba842  cmpb RL6,0xc921
0ba846  jmpr cc_NC,0x0ba852
0ba848  movb RL1,0xc921
0ba84c  subb RL1,0xc922
0ba850  jmpr cc_UC,0x0ba854
0ba852  LAB_0ba852: movb RL1,#0x0
0ba854  LAB_0ba854: mov r8,r1
0ba856  mov r6,r2
0ba858  movbz r12,0xfe
0ba85c  movbz r13,0xff
0ba860  calls 0x0a4e94
0ba864  movbz r12,RL4
0ba866  mov [-r0],r12
0ba868  mov r2,r6
0ba86a  movbz r12,RL2
0ba86c  movbz r13,0xff
0ba870  calls 0x0a4e94
0ba874  movbz r12,RL4
0ba876  mov r1,r8
0ba878  movbz r13,RL1
0ba87a  mov r14,[r0+]
0ba87c  calls 0x0a461a
0ba880  movb RL2,RL4
0ba882  movb RL6,0xc922
0ba886  cmpb RL6,0xc921
0ba88a  jmpr cc_NC,0x0ba894
0ba88c  movb RL6,0xc921
0ba890  subb RL6,RL2
0ba892  jmpr cc_UC,0x0ba89a
0ba894  LAB_0ba894: movb RL6,RL2
0ba896  addb RL6,0xc921
0ba89a  LAB_0ba89a: movb RL2,0xd552
0ba89e  cmpb RL2,0xee
0ba8a2  jmpr cc_UGT,0x0ba8aa
0ba8a4  movb 0xc924,RL6
0ba8a8  jmpr cc_UC,0x0ba910
0ba8aa  LAB_0ba8aa: cmpb RL2,0xef
0ba8ae  jmpr cc_C,0x0ba8b6
0ba8b0  movb 0xc924,RL7
0ba8b4  jmpr cc_UC,0x0ba910
0ba8b6  LAB_0ba8b6: cmpb RL6,RL7
0ba8b8  jmpr cc_ULE,0x0ba8c0
0ba8ba  movb RL1,RL6
0ba8bc  subb RL1,RL7
0ba8be  jmpr cc_UC,0x0ba8cc
0ba8c0  LAB_0ba8c0: cmpb RL6,RL7
0ba8c2  jmpr cc_NC,0x0ba8ca
0ba8c4  movb RL1,RL7
0ba8c6  subb RL1,RL6
0ba8c8  jmpr cc_UC,0x0ba8cc
0ba8ca  LAB_0ba8ca: movb RL1,#0x0
0ba8cc  LAB_0ba8cc: mov r8,r1
0ba8ce  mov [-r0],r2
0ba8d0  movbz r12,0xef
0ba8d4  movbz r13,0xee
0ba8d8  calls 0x0a4e94
0ba8dc  movbz r12,RL4
0ba8de  mov [-r0],r12
0ba8e0  movbz r12,0xef
0ba8e4  mov r2,[r0+#0x2]
0ba8e8  movbz r13,RL2
0ba8ea  calls 0x0a4e94
0ba8ee  movbz r12,RL4
0ba8f0  mov r1,r8
0ba8f2  movbz r13,RL1
0ba8f4  mov r14,[r0+]
0ba8f6  add r0,#0x2
0ba8f8  calls 0x0a461a
0ba8fc  movb RL2,RL4
0ba8fe  cmpb RL6,RL7
0ba900  jmpr cc_NC,0x0ba90a
0ba902  subb RL7,RL2
0ba904  movb 0xc924,RL7
0ba908  jmpr cc_UC,0x0ba910
0ba90a  LAB_0ba90a: addb RL7,RL2
0ba90c  movb 0xc924,RL7
0ba910  LAB_0ba910: movb RL2,0xfc
0ba914  cmpb RL2,0xfe
0ba918  jmpr cc_C,0x0ba926
0ba91a  movb RL7,0xc920
0ba91e  movb RL6,0xc922
0ba922  jmpa cc_UC,0x0baa16
0ba926  LAB_0ba926: cmpb RL2,0xff
0ba92a  jmpr cc_UGT,0x0ba938
0ba92c  movb RL7,0xc91f
0ba930  movb RL6,0xc921
0ba934  jmpa cc_UC,0x0baa16
0ba938  LAB_0ba938: movb RL6,0xc920
0ba93c  cmpb RL6,0xc91f
0ba940  jmpr cc_ULE,0x0ba94a
0ba942  movb RL1,RL6
0ba944  subb RL1,0xc91f
0ba948  jmpr cc_UC,0x0ba960
0ba94a  LAB_0ba94a: movb RL6,0xc920
0ba94e  cmpb RL6,0xc91f
0ba952  jmpr cc_NC,0x0ba95e
0ba954  movb RL1,0xc91f
0ba958  subb RL1,0xc920
0ba95c  jmpr cc_UC,0x0ba960
0ba95e  LAB_0ba95e: movb RL1,#0x0
0ba960  LAB_0ba960: mov r8,r1
0ba962  mov r6,r2
0ba964  movbz r12,0xfe
0ba968  movbz r13,0xff
0ba96c  calls 0x0a4e94
0ba970  movbz r7,RL4
0ba972  mov r2,r6
0ba974  movbz r12,RL2
0ba976  movbz r13,0xff
0ba97a  calls 0x0a4e94
0ba97e  movbz r12,RL4
0ba980  mov r1,r8
0ba982  movbz r13,RL1
0ba984  mov r14,r7
0ba986  calls 0x0a461a
0ba98a  movb RL2,RL4
0ba98c  movb RL6,0xc920
0ba990  cmpb RL6,0xc91f
0ba994  jmpr cc_NC,0x0ba99e
0ba996  movb RL7,0xc91f
0ba99a  subb RL7,RL2
0ba99c  jmpr cc_UC,0x0ba9a4
0ba99e  LAB_0ba99e: movb RL7,RL2
0ba9a0  addb RL7,0xc91f
0ba9a4  LAB_0ba9a4: movb RL2,0xfc
0ba9a8  movb RL6,0xc922
0ba9ac  cmpb RL6,0xc921
0ba9b0  jmpr cc_ULE,0x0ba9ba
0ba9b2  movb RL1,RL6
0ba9b4  subb RL1,0xc921
0ba9b8  jmpr cc_UC,0x0ba9d0
0ba9ba  LAB_0ba9ba: movb RL6,0xc922
0ba9be  cmpb RL6,0xc921
0ba9c2  jmpr cc_NC,0x0ba9ce
0ba9c4  movb RL1,0xc921
0ba9c8  subb RL1,0xc922
0ba9cc  jmpr cc_UC,0x0ba9d0
0ba9ce  LAB_0ba9ce: movb RL1,#0x0
0ba9d0  LAB_0ba9d0: mov r8,r1
0ba9d2  mov r6,r2
0ba9d4  movbz r12,0xfe
0ba9d8  movbz r13,0xff
0ba9dc  calls 0x0a4e94
0ba9e0  movbz r12,RL4
0ba9e2  mov [-r0],r12
0ba9e4  mov r2,r6
0ba9e6  movbz r12,RL2
0ba9e8  movbz r13,0xff
0ba9ec  calls 0x0a4e94
0ba9f0  movbz r12,RL4
0ba9f2  mov r1,r8
0ba9f4  movbz r13,RL1
0ba9f6  mov r14,[r0+]
0ba9f8  calls 0x0a461a
0ba9fc  movb RL2,RL4
0ba9fe  movb RL6,0xc922
0baa02  cmpb RL6,0xc921
0baa06  jmpr cc_NC,0x0baa10
0baa08  movb RL6,0xc921
0baa0c  subb RL6,RL2
0baa0e  jmpr cc_UC,0x0baa16
0baa10  LAB_0baa10: movb RL6,RL2
0baa12  addb RL6,0xc921
0baa16  LAB_0baa16: movb RL2,0xec
0baa1a  cmpb RL2,0xee
0baa1e  jmpr cc_UGT,0x0baa26
0baa20  movb 0xc925,RL6
0baa24  jmpr cc_UC,0x0baa8c
0baa26  LAB_0baa26: cmpb RL2,0xef
0baa2a  jmpr cc_C,0x0baa32
0baa2c  movb 0xc925,RL7
0baa30  jmpr cc_UC,0x0baa8c
0baa32  LAB_0baa32: cmpb RL6,RL7
0baa34  jmpr cc_ULE,0x0baa3c
0baa36  movb RL1,RL6
0baa38  subb RL1,RL7
0baa3a  jmpr cc_UC,0x0baa48
0baa3c  LAB_0baa3c: cmpb RL6,RL7
0baa3e  jmpr cc_NC,0x0baa46
0baa40  movb RL1,RL7
0baa42  subb RL1,RL6
0baa44  jmpr cc_UC,0x0baa48
0baa46  LAB_0baa46: movb RL1,#0x0
0baa48  LAB_0baa48: mov r8,r1
0baa4a  mov [-r0],r2
0baa4c  movbz r12,0xef
0baa50  movbz r13,0xee
0baa54  calls 0x0a4e94
0baa58  movbz r12,RL4
0baa5a  mov [-r0],r12
0baa5c  movbz r12,0xef
0baa60  mov r2,[r0+#0x2]
0baa64  movbz r13,RL2
0baa66  calls 0x0a4e94
0baa6a  movbz r12,RL4
0baa6c  mov r1,r8
0baa6e  movbz r13,RL1
0baa70  mov r14,[r0+]
0baa72  add r0,#0x2
0baa74  calls 0x0a461a
0baa78  movb RL2,RL4
0baa7a  cmpb RL6,RL7
0baa7c  jmpr cc_NC,0x0baa86
0baa7e  subb RL7,RL2
0baa80  movb 0xc925,RL7
0baa84  jmpr cc_UC,0x0baa8c
0baa86  LAB_0baa86: addb RL7,RL2
0baa88  movb 0xc925,RL7
0baa8c  LAB_0baa8c: mov r12,#0xcb7
0baa90  mov r13,#0x1c
0baa94  movbz r14,0xd41e
0baa98  calls 0x0a3002
0baa9c  mov r12,#0xcbf
0baaa0  mov r13,#0x1c
0baaa4  movbz r14,0xd552
0baaa8  calls 0x0a3058
0baaac  mov r12,#0x3183
0baab0  mov r13,#0x1c
0baab4  calls 0x0a31d8
0baab8  movb 0xc926,RL4
0baabc  movbz r6,0xc923
0baac0  shr r6,#0x1
0baac2  mov r12,r6
0baac4  mov r13,#0x7f
0baac8  calls 0x0a42ce
0baacc  movbz r12,RL4
0baace  movbz r6,0xc925
0baad2  shr r6,#0x1
0baad4  mov r13,r6
0baad6  calls 0x0a4e94
0baada  movbz r8,RL4
0baadc  shl r8,#0x1
0baade  mov r12,r8
0baae0  mov r13,#0xfe
0baae4  calls 0x0a4e3a
0baae8  mov r8,r4
0baaea  mov r12,r8
0baaec  movbz r13,0xc926
0baaf0  shl r13,#0x8
0baaf2  sub r13,#0x8000
0baaf6  calls 0x0a492e
0baafa  mov r8,r4
0baafc  mov r12,#0x3f
0bab00  mov r13,r8
0bab02  calls 0x0a4280
0bab06  mov r6,r4
0bab08  movbz r8,0xc924
0bab0c  add r8,r6
0bab0e  movbz r6,0xc91e
0bab12  add r8,r6
0bab14  sub r8,#0x7e
0bab18  cmp r8,#0xff
0bab1c  jmpr cc_SLE,0x0bab24
0bab1e  mov r6,#0xff
0bab22  jmpr cc_UC,0x0bab2e
0bab24  LAB_0bab24: cmp r8,#0x0
0bab26  jmpr cc_SGE,0x0bab2c
0bab28  mov r6,#0x0
0bab2a  jmpr cc_UC,0x0bab2e
0bab2c  LAB_0bab2c: mov r6,r8
0bab2e  LAB_0bab2e: movb 0xc91d,RL6
0bab32  LAB_0bab32: mov r6,[r0+]
0bab34  mov r7,[r0+]
0bab36  mov r8,[r0+]
0bab38  rets
*/
