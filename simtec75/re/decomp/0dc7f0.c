// ign_spark_map_blend @ 0dc7f0  (1084 bytes)

/* optimum-angle 0xCC33: same structure as ign_base_angle; 0xCC35 weighted correction, 0xCC3C at the
   reference cam position */

void ign_spark_map_blend(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  char cVar5;
  short sVar6;
  byte bVar7;
  byte bVar8;
  
  if ((v_tq_ctrl_flags & 2) != 0) {
    lib_axis_set_a_u16(0x8d8,0x1d,v_lam_w);
    DAT_00cc36 = lib_split1d_u8(0x2bd4,0x1d);
    lib_axis_set_a_u8(0x3f7,0x1d,v_rpm32);
    lib_axis_set_b_u8(0x408,0x1d,v_air_charge_pred._1_1_);
    DAT_00cc37 = lib_split2d_u8(0x2814,0x1d);
    DAT_00cc38 = lib_split2d_u8(0x2994,0x1d);
    DAT_00cc39 = lib_split2d_u8(0x28d4,0x1d);
    DAT_00cc3a = lib_split2d_u8(0x2a54,0x1d);
    DAT_00cc3b = lib_split2d_u8(0x2b14,0x1d);
    bVar1 = v_cam_in_pos_filt;
    bVar8 = DAT_00cc38;
    bVar7 = DAT_00cc3a;
    if ((v_cam_in_pos_filt < c_cam_in_mon_win_lo._1_1_) &&
       (bVar8 = DAT_00cc37, bVar7 = DAT_00cc39, c_ign_blend_in_lo < v_cam_in_pos_filt)) {
      if (DAT_00cc37 < DAT_00cc38) {
        cVar5 = DAT_00cc38 - DAT_00cc37;
      }
      else if (DAT_00cc38 < DAT_00cc37) {
        cVar5 = DAT_00cc37 - DAT_00cc38;
      }
      else {
        cVar5 = '\0';
      }
      uVar3 = lib_sub_sat_u8(c_cam_in_mon_win_lo._1_1_,c_ign_blend_in_lo);
      uVar4 = lib_sub_sat_u8(bVar1,c_ign_blend_in_lo);
      cVar5 = lib_muldiv_u16_rnd_sat(uVar4,cVar5,uVar3);
      bVar1 = v_cam_in_pos_filt;
      if (DAT_00cc38 < DAT_00cc37) {
        cVar5 = -cVar5;
      }
      bVar8 = cVar5 + DAT_00cc37;
      if (DAT_00cc39 < DAT_00cc3a) {
        cVar5 = DAT_00cc3a - DAT_00cc39;
      }
      else if (DAT_00cc3a < DAT_00cc39) {
        cVar5 = DAT_00cc39 - DAT_00cc3a;
      }
      else {
        cVar5 = '\0';
      }
      uVar3 = lib_sub_sat_u8(c_cam_in_mon_win_lo._1_1_,c_ign_blend_in_lo);
      uVar4 = lib_sub_sat_u8(bVar1,c_ign_blend_in_lo);
      cVar5 = lib_muldiv_u16_rnd_sat(uVar4,cVar5,uVar3);
      if (DAT_00cc3a < DAT_00cc39) {
        bVar7 = DAT_00cc39 - cVar5;
      }
      else {
        bVar7 = cVar5 + DAT_00cc39;
      }
    }
    bVar1 = v_cam_ex_pos_filt;
    bVar2 = bVar7;
    if ((c_cam_ex_mon_win_lo._1_1_ < v_cam_ex_pos_filt) &&
       (bVar2 = bVar8, v_cam_ex_pos_filt < c_ign_blend_ex_hi)) {
      if (bVar8 < bVar7) {
        cVar5 = bVar7 - bVar8;
      }
      else if (bVar7 < bVar8) {
        cVar5 = bVar8 - bVar7;
      }
      else {
        cVar5 = '\0';
      }
      uVar3 = lib_sub_sat_u8(c_ign_blend_ex_hi,c_cam_ex_mon_win_lo._1_1_);
      uVar4 = lib_sub_sat_u8(c_ign_blend_ex_hi,bVar1);
      cVar5 = lib_muldiv_u16_rnd_sat(uVar4,cVar5,uVar3);
      if (bVar7 < bVar8) {
        bVar2 = bVar8 - cVar5;
      }
      else {
        bVar2 = bVar8 + cVar5;
      }
    }
    DAT_00cc34 = bVar2;
    bVar1 = c_cam_in_mon_win_hi._1_1_;
    bVar8 = DAT_00cc38;
    bVar7 = DAT_00cc3a;
    if ((c_cam_in_mon_win_hi._1_1_ < c_cam_in_mon_win_lo._1_1_) &&
       (bVar8 = DAT_00cc37, bVar7 = DAT_00cc39, c_ign_blend_in_lo < c_cam_in_mon_win_hi._1_1_)) {
      if (DAT_00cc37 < DAT_00cc38) {
        cVar5 = DAT_00cc38 - DAT_00cc37;
      }
      else if (DAT_00cc38 < DAT_00cc37) {
        cVar5 = DAT_00cc37 - DAT_00cc38;
      }
      else {
        cVar5 = '\0';
      }
      uVar3 = lib_sub_sat_u8(c_cam_in_mon_win_lo._1_1_,c_ign_blend_in_lo);
      uVar4 = lib_sub_sat_u8(bVar1,c_ign_blend_in_lo);
      cVar5 = lib_muldiv_u16_rnd_sat(uVar4,cVar5,uVar3);
      bVar1 = c_cam_in_mon_win_hi._1_1_;
      if (DAT_00cc38 < DAT_00cc37) {
        cVar5 = -cVar5;
      }
      bVar8 = cVar5 + DAT_00cc37;
      if (DAT_00cc39 < DAT_00cc3a) {
        cVar5 = DAT_00cc3a - DAT_00cc39;
      }
      else if (DAT_00cc3a < DAT_00cc39) {
        cVar5 = DAT_00cc39 - DAT_00cc3a;
      }
      else {
        cVar5 = '\0';
      }
      uVar3 = lib_sub_sat_u8(c_cam_in_mon_win_lo._1_1_,c_ign_blend_in_lo);
      uVar4 = lib_sub_sat_u8(bVar1,c_ign_blend_in_lo);
      cVar5 = lib_muldiv_u16_rnd_sat(uVar4,cVar5,uVar3);
      if (DAT_00cc3a < DAT_00cc39) {
        bVar7 = DAT_00cc39 - cVar5;
      }
      else {
        bVar7 = cVar5 + DAT_00cc39;
      }
    }
    bVar1 = c_cam_ex_mon_win_hi._1_1_;
    bVar2 = bVar7;
    if ((c_cam_ex_mon_win_lo._1_1_ < c_cam_ex_mon_win_hi._1_1_) &&
       (bVar2 = bVar8, c_cam_ex_mon_win_hi._1_1_ < c_ign_blend_ex_hi)) {
      if (bVar8 < bVar7) {
        cVar5 = bVar7 - bVar8;
      }
      else if (bVar7 < bVar8) {
        cVar5 = bVar8 - bVar7;
      }
      else {
        cVar5 = '\0';
      }
      uVar3 = lib_sub_sat_u8(c_ign_blend_ex_hi,c_cam_ex_mon_win_lo._1_1_);
      uVar4 = lib_sub_sat_u8(c_ign_blend_ex_hi,bVar1);
      cVar5 = lib_muldiv_u16_rnd_sat(uVar4,cVar5,uVar3);
      if (bVar7 < bVar8) {
        bVar2 = bVar8 - cVar5;
      }
      else {
        bVar2 = bVar8 + cVar5;
      }
    }
    DAT_00cc3c = bVar2;
    lib_axis_set_a_u8(0xcb7,0x1c,v_cam_in_pos_filt);
    lib_axis_set_b_u8(0xcbf,0x1c,v_cam_ex_pos_filt);
    DAT_00cc3d = lib_split2d_u8((short)&m_ign_cam_corr_w,0x1c);
    sVar6 = lib_mul_q14_sat((ushort)DAT_00cc3b - (ushort)DAT_00cc3c,
                            (ushort)DAT_00cc3d * 0x100 + -0x8000);
    if (sVar6 + 0x3f < 0x100) {
      if (sVar6 + 0x3f < 0) {
        v_ign_map_corr = '\0';
      }
      else {
        v_ign_map_corr = (char)sVar6 + '?';
      }
    }
    else {
      v_ign_map_corr = -1;
    }
    sVar6 = sVar6 + (ushort)DAT_00cc34 + (ushort)DAT_00cc36 + -0x3f;
    if (sVar6 < 0x100) {
      if (sVar6 < 0) {
        v_ign_map_blend = 0;
      }
      else {
        v_ign_map_blend = (undefined1)sVar6;
      }
    }
    else {
      v_ign_map_blend = 0xff;
    }
  }
  return;
}


/* ---- disassembly ----
0dc7f0  mov [-r0],r8
0dc7f2  mov [-r0],r7
0dc7f4  mov [-r0],r6
0dc7f6  jb 0xfd6c.0x1,0x0dc7fe
0dc7fa  jmpa cc_UC,0x0dcc24
0dc7fe  LAB_0dc7fe: mov r12,#0x8d8
0dc802  mov r13,#0x1d
0dc806  mov r14,0xe74e
0dc80a  calls 0x0a30b6
0dc80e  mov r12,#0x2bd4
0dc812  mov r13,#0x1d
0dc816  calls 0x0a3168
0dc81a  movb 0xcc36,RL4
0dc81e  mov r12,#0x3f7
0dc822  mov r13,#0x1d
0dc826  movbz r14,0xcada
0dc82a  calls 0x0a3002
0dc82e  mov r12,#0x408
0dc832  mov r13,#0x1d
0dc836  movbz r14,0xd6df
0dc83a  calls 0x0a3058
0dc83e  mov r12,#0x2814
0dc842  mov r13,#0x1d
0dc846  calls 0x0a31d8
0dc84a  movb 0xcc37,RL4
0dc84e  mov r12,#0x2994
0dc852  mov r13,#0x1d
0dc856  calls 0x0a31d8
0dc85a  movb 0xcc38,RL4
0dc85e  mov r12,#0x28d4
0dc862  mov r13,#0x1d
0dc866  calls 0x0a31d8
0dc86a  movb 0xcc39,RL4
0dc86e  mov r12,#0x2a54
0dc872  mov r13,#0x1d
0dc876  calls 0x0a31d8
0dc87a  movb 0xcc3a,RL4
0dc87e  mov r12,#0x2b14
0dc882  mov r13,#0x1d
0dc886  calls 0x0a31d8
0dc88a  movb 0xcc3b,RL4
0dc88e  movb RL2,0xd41e
0dc892  cmpb RL2,0xfe
0dc896  jmpr cc_C,0x0dc8a4
0dc898  movb RL7,0xcc38
0dc89c  movb RL6,0xcc3a
0dc8a0  jmpa cc_UC,0x0dc994
0dc8a4  LAB_0dc8a4: cmpb RL2,0xff
0dc8a8  jmpr cc_UGT,0x0dc8b6
0dc8aa  movb RL7,0xcc37
0dc8ae  movb RL6,0xcc39
0dc8b2  jmpa cc_UC,0x0dc994
0dc8b6  LAB_0dc8b6: movb RL6,0xcc38
0dc8ba  cmpb RL6,0xcc37
0dc8be  jmpr cc_ULE,0x0dc8c8
0dc8c0  movb RL1,RL6
0dc8c2  subb RL1,0xcc37
0dc8c6  jmpr cc_UC,0x0dc8de
0dc8c8  LAB_0dc8c8: movb RL6,0xcc38
0dc8cc  cmpb RL6,0xcc37
0dc8d0  jmpr cc_NC,0x0dc8dc
0dc8d2  movb RL1,0xcc37
0dc8d6  subb RL1,0xcc38
0dc8da  jmpr cc_UC,0x0dc8de
0dc8dc  LAB_0dc8dc: movb RL1,#0x0
0dc8de  LAB_0dc8de: mov r8,r2
0dc8e0  mov r6,r1
0dc8e2  movbz r12,0xfe
0dc8e6  movbz r13,0xff
0dc8ea  calls 0x0a4e94
0dc8ee  movbz r7,RL4
0dc8f0  mov r2,r8
0dc8f2  movbz r12,RL2
0dc8f4  movbz r13,0xff
0dc8f8  calls 0x0a4e94
0dc8fc  movbz r12,RL4
0dc8fe  mov r1,r6
0dc900  movbz r13,RL1
0dc902  mov r14,r7
0dc904  calls 0x0a461a
0dc908  movb RL2,RL4
0dc90a  movb RL6,0xcc38
0dc90e  cmpb RL6,0xcc37
0dc912  jmpr cc_NC,0x0dc91c
0dc914  movb RL7,0xcc37
0dc918  subb RL7,RL2
0dc91a  jmpr cc_UC,0x0dc922
0dc91c  LAB_0dc91c: movb RL7,RL2
0dc91e  addb RL7,0xcc37
0dc922  LAB_0dc922: movb RL2,0xd41e
0dc926  movb RL6,0xcc3a
0dc92a  cmpb RL6,0xcc39
0dc92e  jmpr cc_ULE,0x0dc938
0dc930  movb RL1,RL6
0dc932  subb RL1,0xcc39
0dc936  jmpr cc_UC,0x0dc94e
0dc938  LAB_0dc938: movb RL6,0xcc3a
0dc93c  cmpb RL6,0xcc39
0dc940  jmpr cc_NC,0x0dc94c
0dc942  movb RL1,0xcc39
0dc946  subb RL1,0xcc3a
0dc94a  jmpr cc_UC,0x0dc94e
0dc94c  LAB_0dc94c: movb RL1,#0x0
0dc94e  LAB_0dc94e: mov r8,r1
0dc950  mov r6,r2
0dc952  movbz r12,0xfe
0dc956  movbz r13,0xff
0dc95a  calls 0x0a4e94
0dc95e  movbz r12,RL4
0dc960  mov [-r0],r12
0dc962  mov r2,r6
0dc964  movbz r12,RL2
0dc966  movbz r13,0xff
0dc96a  calls 0x0a4e94
0dc96e  movbz r12,RL4
0dc970  mov r1,r8
0dc972  movbz r13,RL1
0dc974  mov r14,[r0+]
0dc976  calls 0x0a461a
0dc97a  movb RL2,RL4
0dc97c  movb RL6,0xcc3a
0dc980  cmpb RL6,0xcc39
0dc984  jmpr cc_NC,0x0dc98e
0dc986  movb RL6,0xcc39
0dc98a  subb RL6,RL2
0dc98c  jmpr cc_UC,0x0dc994
0dc98e  LAB_0dc98e: movb RL6,RL2
0dc990  addb RL6,0xcc39
0dc994  LAB_0dc994: movb RL2,0xd552
0dc998  cmpb RL2,0xee
0dc99c  jmpr cc_UGT,0x0dc9a4
0dc99e  movb 0xcc34,RL6
0dc9a2  jmpr cc_UC,0x0dca0a
0dc9a4  LAB_0dc9a4: cmpb RL2,0xef
0dc9a8  jmpr cc_C,0x0dc9b0
0dc9aa  movb 0xcc34,RL7
0dc9ae  jmpr cc_UC,0x0dca0a
0dc9b0  LAB_0dc9b0: cmpb RL6,RL7
0dc9b2  jmpr cc_ULE,0x0dc9ba
0dc9b4  movb RL1,RL6
0dc9b6  subb RL1,RL7
0dc9b8  jmpr cc_UC,0x0dc9c6
0dc9ba  LAB_0dc9ba: cmpb RL6,RL7
0dc9bc  jmpr cc_NC,0x0dc9c4
0dc9be  movb RL1,RL7
0dc9c0  subb RL1,RL6
0dc9c2  jmpr cc_UC,0x0dc9c6
0dc9c4  LAB_0dc9c4: movb RL1,#0x0
0dc9c6  LAB_0dc9c6: mov r8,r1
0dc9c8  mov [-r0],r2
0dc9ca  movbz r12,0xef
0dc9ce  movbz r13,0xee
0dc9d2  calls 0x0a4e94
0dc9d6  movbz r12,RL4
0dc9d8  mov [-r0],r12
0dc9da  movbz r12,0xef
0dc9de  mov r2,[r0+#0x2]
0dc9e2  movbz r13,RL2
0dc9e4  calls 0x0a4e94
0dc9e8  movbz r12,RL4
0dc9ea  mov r1,r8
0dc9ec  movbz r13,RL1
0dc9ee  mov r14,[r0+]
0dc9f0  add r0,#0x2
0dc9f2  calls 0x0a461a
0dc9f6  movb RL2,RL4
0dc9f8  cmpb RL6,RL7
0dc9fa  jmpr cc_NC,0x0dca04
0dc9fc  subb RL7,RL2
0dc9fe  movb 0xcc34,RL7
0dca02  jmpr cc_UC,0x0dca0a
0dca04  LAB_0dca04: addb RL7,RL2
0dca06  movb 0xcc34,RL7
0dca0a  LAB_0dca0a: movb RL2,0xfc
0dca0e  cmpb RL2,0xfe
0dca12  jmpr cc_C,0x0dca20
0dca14  movb RL7,0xcc38
0dca18  movb RL6,0xcc3a
0dca1c  jmpa cc_UC,0x0dcb10
0dca20  LAB_0dca20: cmpb RL2,0xff
0dca24  jmpr cc_UGT,0x0dca32
0dca26  movb RL7,0xcc37
0dca2a  movb RL6,0xcc39
0dca2e  jmpa cc_UC,0x0dcb10
0dca32  LAB_0dca32: movb RL6,0xcc38
0dca36  cmpb RL6,0xcc37
0dca3a  jmpr cc_ULE,0x0dca44
0dca3c  movb RL1,RL6
0dca3e  subb RL1,0xcc37
0dca42  jmpr cc_UC,0x0dca5a
0dca44  LAB_0dca44: movb RL6,0xcc38
0dca48  cmpb RL6,0xcc37
0dca4c  jmpr cc_NC,0x0dca58
0dca4e  movb RL1,0xcc37
0dca52  subb RL1,0xcc38
0dca56  jmpr cc_UC,0x0dca5a
0dca58  LAB_0dca58: movb RL1,#0x0
0dca5a  LAB_0dca5a: mov r8,r1
0dca5c  mov r6,r2
0dca5e  movbz r12,0xfe
0dca62  movbz r13,0xff
0dca66  calls 0x0a4e94
0dca6a  movbz r7,RL4
0dca6c  mov r2,r6
0dca6e  movbz r12,RL2
0dca70  movbz r13,0xff
0dca74  calls 0x0a4e94
0dca78  movbz r12,RL4
0dca7a  mov r1,r8
0dca7c  movbz r13,RL1
0dca7e  mov r14,r7
0dca80  calls 0x0a461a
0dca84  movb RL2,RL4
0dca86  movb RL6,0xcc38
0dca8a  cmpb RL6,0xcc37
0dca8e  jmpr cc_NC,0x0dca98
0dca90  movb RL7,0xcc37
0dca94  subb RL7,RL2
0dca96  jmpr cc_UC,0x0dca9e
0dca98  LAB_0dca98: movb RL7,RL2
0dca9a  addb RL7,0xcc37
0dca9e  LAB_0dca9e: movb RL2,0xfc
0dcaa2  movb RL6,0xcc3a
0dcaa6  cmpb RL6,0xcc39
0dcaaa  jmpr cc_ULE,0x0dcab4
0dcaac  movb RL1,RL6
0dcaae  subb RL1,0xcc39
0dcab2  jmpr cc_UC,0x0dcaca
0dcab4  LAB_0dcab4: movb RL6,0xcc3a
0dcab8  cmpb RL6,0xcc39
0dcabc  jmpr cc_NC,0x0dcac8
0dcabe  movb RL1,0xcc39
0dcac2  subb RL1,0xcc3a
0dcac6  jmpr cc_UC,0x0dcaca
0dcac8  LAB_0dcac8: movb RL1,#0x0
0dcaca  LAB_0dcaca: mov r8,r1
0dcacc  mov r6,r2
0dcace  movbz r12,0xfe
0dcad2  movbz r13,0xff
0dcad6  calls 0x0a4e94
0dcada  movbz r12,RL4
0dcadc  mov [-r0],r12
0dcade  mov r2,r6
0dcae0  movbz r12,RL2
0dcae2  movbz r13,0xff
0dcae6  calls 0x0a4e94
0dcaea  movbz r12,RL4
0dcaec  mov r1,r8
0dcaee  movbz r13,RL1
0dcaf0  mov r14,[r0+]
0dcaf2  calls 0x0a461a
0dcaf6  movb RL2,RL4
0dcaf8  movb RL6,0xcc3a
0dcafc  cmpb RL6,0xcc39
0dcb00  jmpr cc_NC,0x0dcb0a
0dcb02  movb RL6,0xcc39
0dcb06  subb RL6,RL2
0dcb08  jmpr cc_UC,0x0dcb10
0dcb0a  LAB_0dcb0a: movb RL6,RL2
0dcb0c  addb RL6,0xcc39
0dcb10  LAB_0dcb10: movb RL2,0xec
0dcb14  cmpb RL2,0xee
0dcb18  jmpr cc_UGT,0x0dcb20
0dcb1a  movb 0xcc3c,RL6
0dcb1e  jmpr cc_UC,0x0dcb86
0dcb20  LAB_0dcb20: cmpb RL2,0xef
0dcb24  jmpr cc_C,0x0dcb2c
0dcb26  movb 0xcc3c,RL7
0dcb2a  jmpr cc_UC,0x0dcb86
0dcb2c  LAB_0dcb2c: cmpb RL6,RL7
0dcb2e  jmpr cc_ULE,0x0dcb36
0dcb30  movb RL1,RL6
0dcb32  subb RL1,RL7
0dcb34  jmpr cc_UC,0x0dcb42
0dcb36  LAB_0dcb36: cmpb RL6,RL7
0dcb38  jmpr cc_NC,0x0dcb40
0dcb3a  movb RL1,RL7
0dcb3c  subb RL1,RL6
0dcb3e  jmpr cc_UC,0x0dcb42
0dcb40  LAB_0dcb40: movb RL1,#0x0
0dcb42  LAB_0dcb42: mov r8,r1
0dcb44  mov [-r0],r2
0dcb46  movbz r12,0xef
0dcb4a  movbz r13,0xee
0dcb4e  calls 0x0a4e94
0dcb52  movbz r12,RL4
0dcb54  mov [-r0],r12
0dcb56  movbz r12,0xef
0dcb5a  mov r2,[r0+#0x2]
0dcb5e  movbz r13,RL2
0dcb60  calls 0x0a4e94
0dcb64  movbz r12,RL4
0dcb66  mov r1,r8
0dcb68  movbz r13,RL1
0dcb6a  mov r14,[r0+]
0dcb6c  add r0,#0x2
0dcb6e  calls 0x0a461a
0dcb72  movb RL2,RL4
0dcb74  cmpb RL6,RL7
0dcb76  jmpr cc_NC,0x0dcb80
0dcb78  subb RL7,RL2
0dcb7a  movb 0xcc3c,RL7
0dcb7e  jmpr cc_UC,0x0dcb86
0dcb80  LAB_0dcb80: addb RL7,RL2
0dcb82  movb 0xcc3c,RL7
0dcb86  LAB_0dcb86: mov r12,#0xcb7
0dcb8a  mov r13,#0x1c
0dcb8e  movbz r14,0xd41e
0dcb92  calls 0x0a3002
0dcb96  mov r12,#0xcbf
0dcb9a  mov r13,#0x1c
0dcb9e  movbz r14,0xd552
0dcba2  calls 0x0a3058
0dcba6  mov r12,#0x31b4
0dcbaa  mov r13,#0x1c
0dcbae  calls 0x0a31d8
0dcbb2  movb 0xcc3d,RL4
0dcbb6  movbz r8,0xcc3b
0dcbba  movbz r6,0xcc3c
0dcbbe  sub r8,r6
0dcbc0  mov r12,r8
0dcbc2  movbz r13,RL4
0dcbc4  shl r13,#0x8
0dcbc6  sub r13,#0x8000
0dcbca  calls 0x0a492e
0dcbce  mov r8,r4
0dcbd0  mov r6,r8
0dcbd2  add r6,#0x3f
0dcbd6  cmp r6,#0xff
0dcbda  jmpr cc_SLE,0x0dcbe2
0dcbdc  mov r6,#0xff
0dcbe0  jmpr cc_UC,0x0dcbf6
0dcbe2  LAB_0dcbe2: mov r6,r8
0dcbe4  add r6,#0x3f
0dcbe8  cmp r6,#0x0
0dcbea  jmpr cc_SGE,0x0dcbf0
0dcbec  mov r6,#0x0
0dcbee  jmpr cc_UC,0x0dcbf6
0dcbf0  LAB_0dcbf0: mov r6,r8
0dcbf2  add r6,#0x3f
0dcbf6  LAB_0dcbf6: movb 0xcc35,RL6
0dcbfa  movbz r7,0xcc34
0dcbfe  add r8,r7
0dcc00  movbz r7,0xcc36
0dcc04  add r8,r7
0dcc06  sub r8,#0x3f
0dcc0a  cmp r8,#0xff
0dcc0e  jmpr cc_SLE,0x0dcc16
0dcc10  mov r6,#0xff
0dcc14  jmpr cc_UC,0x0dcc20
0dcc16  LAB_0dcc16: cmp r8,#0x0
0dcc18  jmpr cc_SGE,0x0dcc1e
0dcc1a  mov r6,#0x0
0dcc1c  jmpr cc_UC,0x0dcc20
0dcc1e  LAB_0dcc1e: mov r6,r8
0dcc20  LAB_0dcc20: movb 0xcc33,RL6
0dcc24  LAB_0dcc24: mov r6,[r0+]
0dcc26  mov r7,[r0+]
0dcc28  mov r8,[r0+]
0dcc2a  rets
*/
