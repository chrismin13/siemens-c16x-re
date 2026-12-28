// ign_intake_flap_corr @ 0ba200  (1270 bytes)

/* Works out the spark corrections for the intake flaps by revs and air charge: 0xC91B for the main
   angle (maps 0x7662C flap A, 0x7652C flap B, 0x7655C both) and 0xC91A for the optimum angle (maps
   0x76D1C, 0x76C1C, 0x76C4C). After a switch they move smoothly (states 0xD36A and 0xD36C, each 10
   ms pass 11 % of the way in with 0x705A0, 15 % out with 0x7059E); once the target is reached they
   follow the maps directly. Called by 0ba17e */

void ign_intake_flap_corr(void)

{
  ushort uVar1;
  char cVar2;
  
  cVar2 = '\0';
  if ((v_diag_ign_flags & 0x80) == 0) {
    if ((v_diag_ign_flags & 0x100) == 0) {
      if (v_ign_flap_state == '\x02') {
        lib_axis_set_a_u8(0xf79,0x1c,v_rpm32);
        lib_axis_set_b_u8(0xf72,0x1c,v_air_charge_pred._1_1_);
        cVar2 = lib_split2d_u8(0x262c,0x1d);
        v_ign_flap_corr = cVar2 + -0x80;
LAB_0ba600:
        DAT_00d36a = (short)v_ign_flap_corr << 8;
      }
      else {
        if (v_ign_flap_state == '\x03') {
          lib_axis_set_a_u8(0xf69,0x1c,v_rpm32);
          lib_axis_set_b_u8(0xf89,0x1c,v_air_charge_pred._1_1_);
          cVar2 = lib_split2d_u8(0x252c,0x1d);
          v_ign_flap_corr = cVar2 + -0x80;
          goto LAB_0ba600;
        }
        if (v_ign_flap_state == '\x01') {
          lib_axis_set_a_u8(0xf90,0x1c,v_rpm32);
          lib_axis_set_b_u8(0xf82,0x1c,v_air_charge_pred._1_1_);
          cVar2 = lib_split2d_u8(0x255c,0x1d);
          v_ign_flap_corr = cVar2 + -0x80;
          goto LAB_0ba600;
        }
      }
      if (v_ign_flap_state == '\x02') {
        lib_axis_set_a_u8(0xf79,0x1c,v_rpm32);
        lib_axis_set_b_u8(0xf72,0x1c,v_air_charge_pred._1_1_);
        cVar2 = lib_split2d_u8(0x2d1c,0x1d);
        v_ign_flap_corr_opt = cVar2 + -0x80;
      }
      else if (v_ign_flap_state == '\x03') {
        lib_axis_set_a_u8(0xf69,0x1c,v_rpm32);
        lib_axis_set_b_u8(0xf89,0x1c,v_air_charge_pred._1_1_);
        cVar2 = lib_split2d_u8(0x2c1c,0x1d);
        v_ign_flap_corr_opt = cVar2 + -0x80;
      }
      else {
        if (v_ign_flap_state != '\x01') goto LAB_0ba6ca;
        lib_axis_set_a_u8(0xf90,0x1c,v_rpm32);
        lib_axis_set_b_u8(0xf82,0x1c,v_air_charge_pred._1_1_);
        cVar2 = lib_split2d_u8(0x2c4c,0x1d);
        v_ign_flap_corr_opt = cVar2 + -0x80;
      }
      DAT_00d36c = (short)v_ign_flap_corr_opt << 8;
      goto LAB_0ba6ca;
    }
    if (v_ign_flap_state == '\x02') {
      lib_axis_set_a_u8(0xf79,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xf72,0x1c,v_air_charge_pred._1_1_);
      cVar2 = lib_split2d_u8(0x262c,0x1d);
      cVar2 = cVar2 + -0x80;
    }
    else if (v_ign_flap_state == '\x03') {
      lib_axis_set_a_u8(0xf69,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xf89,0x1c,v_air_charge_pred._1_1_);
      cVar2 = lib_split2d_u8(0x252c,0x1d);
      cVar2 = cVar2 + -0x80;
    }
    else if (v_ign_flap_state == '\0') {
      cVar2 = '\0';
    }
    if ((v_diag_ign_flags & 0x800) == 0) {
      if (v_ign_flap_state != '\0') {
        DAT_00d36a = (short)cVar2 << 8;
        v_ign_flap_corr = cVar2;
      }
    }
    else {
      DAT_00d36a = lib_lerp_s16(DAT_00d36a,(short)cVar2 << 8,c_ign_flap_corr_k_off);
      v_ign_flap_corr = (char)((ushort)DAT_00d36a >> 8);
      if (cVar2 == v_ign_flap_corr) {
        v_diag_ign_flags = v_diag_ign_flags & 0xf7ff;
      }
    }
    if (v_ign_flap_state == '\x02') {
      lib_axis_set_a_u8(0xf79,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xf72,0x1c,v_air_charge_pred._1_1_);
      cVar2 = lib_split2d_u8(0x2d1c,0x1d);
      cVar2 = cVar2 + -0x80;
    }
    else if (v_ign_flap_state == '\x03') {
      lib_axis_set_a_u8(0xf69,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xf89,0x1c,v_air_charge_pred._1_1_);
      cVar2 = lib_split2d_u8(0x2c1c,0x1d);
      cVar2 = cVar2 + -0x80;
    }
    else if (v_ign_flap_state == '\0') {
      cVar2 = '\0';
    }
    if ((v_diag_ign_flags & 0x1000) != 0) {
      DAT_00d36c = lib_lerp_s16(DAT_00d36c,(short)cVar2 << 8,c_ign_flap_corr_k_off);
      v_ign_flap_corr_opt = (char)((ushort)DAT_00d36c >> 8);
      if (cVar2 == v_ign_flap_corr_opt) {
        v_diag_ign_flags = v_diag_ign_flags & 0xefff;
      }
      goto LAB_0ba6ca;
    }
    if (v_ign_flap_state == '\0') goto LAB_0ba6ca;
  }
  else {
    if (v_ign_flap_state == '\x02') {
      lib_axis_set_a_u8(0xf79,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xf72,0x1c,v_air_charge_pred._1_1_);
      cVar2 = lib_split2d_u8(0x262c,0x1d);
      cVar2 = cVar2 + -0x80;
    }
    else if (v_ign_flap_state == '\x03') {
      lib_axis_set_a_u8(0xf69,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xf89,0x1c,v_air_charge_pred._1_1_);
      cVar2 = lib_split2d_u8(0x252c,0x1d);
      cVar2 = cVar2 + -0x80;
    }
    else if (v_ign_flap_state == '\x01') {
      lib_axis_set_a_u8(0xf90,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xf82,0x1c,v_air_charge_pred._1_1_);
      cVar2 = lib_split2d_u8(0x255c,0x1d);
      cVar2 = cVar2 + -0x80;
    }
    if ((v_diag_ign_flags & 0x200) == 0) {
      DAT_00d36a = (short)cVar2 << 8;
      v_ign_flap_corr = cVar2;
    }
    else {
      DAT_00d36a = lib_lerp_s16(DAT_00d36a,(short)cVar2 << 8,c_ign_flap_corr_k_on);
      v_ign_flap_corr = (char)((ushort)DAT_00d36a >> 8);
      if (cVar2 == v_ign_flap_corr) {
        v_diag_ign_flags = v_diag_ign_flags & 0xfdff;
      }
    }
    if (v_ign_flap_state == '\x02') {
      lib_axis_set_a_u8(0xf79,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xf72,0x1c,v_air_charge_pred._1_1_);
      cVar2 = lib_split2d_u8(0x2d1c,0x1d);
      cVar2 = cVar2 + -0x80;
    }
    else if (v_ign_flap_state == '\x03') {
      lib_axis_set_a_u8(0xf69,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xf89,0x1c,v_air_charge_pred._1_1_);
      cVar2 = lib_split2d_u8(0x2c1c,0x1d);
      cVar2 = cVar2 + -0x80;
    }
    else if (v_ign_flap_state == '\x01') {
      lib_axis_set_a_u8(0xf90,0x1c,v_rpm32);
      lib_axis_set_b_u8(0xf82,0x1c,v_air_charge_pred._1_1_);
      cVar2 = lib_split2d_u8(0x2c4c,0x1d);
      cVar2 = cVar2 + -0x80;
    }
    if ((v_diag_ign_flags & 0x400) != 0) {
      DAT_00d36c = lib_lerp_s16(DAT_00d36c,(short)cVar2 << 8,c_ign_flap_corr_k_on);
      v_ign_flap_corr_opt = (char)((ushort)DAT_00d36c >> 8);
      if (cVar2 == v_ign_flap_corr_opt) {
        v_diag_ign_flags = v_diag_ign_flags & 0xfbff;
      }
      goto LAB_0ba6ca;
    }
  }
  DAT_00d36c = (short)cVar2 << 8;
  v_ign_flap_corr_opt = cVar2;
LAB_0ba6ca:
  if (((v_diag_ign_flags & 0x200) == 0) && ((v_diag_ign_flags & 0x400) == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar1 = PSW & 0x40;
  if (((v_diag_ign_flags & 0x800) == 0) && ((v_diag_ign_flags & 0x1000) == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  v_diag_ign_flags = v_diag_ign_flags & 0xfe7f | (uVar1 >> 6) << 7 | ((PSW & 0x40) >> 6) << 8;
  return;
}


/* ---- disassembly ----
0ba200  mov [-r0],r6
0ba202  movb RL6,#0x0
0ba204  jb 0xfd4a.0x7,0x0ba20c
0ba208  jmpa cc_UC,0x0ba3cc
0ba20c  LAB_0ba20c: movb RL1,0xc91c
0ba210  cmpb RL1,#0x2
0ba212  jmpr cc_EQ,0x0ba288
0ba214  cmpb RL1,#0x3
0ba216  jmpr cc_EQ,0x0ba220
0ba218  cmpb RL1,#0x1
0ba21a  jmpr cc_EQ,0x0ba254
0ba21c  jmpa cc_UC,0x0ba2ba
0ba220  LAB_0ba220: mov r12,#0xf69
0ba224  mov r13,#0x1c
0ba228  movbz r14,0xcada
0ba22c  calls 0x0a3002
0ba230  mov r12,#0xf89
0ba234  mov r13,#0x1c
0ba238  movbz r14,0xd6df
0ba23c  calls 0x0a3058
0ba240  mov r12,#0x252c
0ba244  mov r13,#0x1d
0ba248  calls 0x0a31d8
0ba24c  movb RL6,RL4
0ba24e  subb RL6,#0x80
0ba252  jmpr cc_UC,0x0ba2ba
0ba254  LAB_0ba254: mov r12,#0xf90
0ba258  mov r13,#0x1c
0ba25c  movbz r14,0xcada
0ba260  calls 0x0a3002
0ba264  mov r12,#0xf82
0ba268  mov r13,#0x1c
0ba26c  movbz r14,0xd6df
0ba270  calls 0x0a3058
0ba274  mov r12,#0x255c
0ba278  mov r13,#0x1d
0ba27c  calls 0x0a31d8
0ba280  movb RL6,RL4
0ba282  subb RL6,#0x80
0ba286  jmpr cc_UC,0x0ba2ba
0ba288  LAB_0ba288: mov r12,#0xf79
0ba28c  mov r13,#0x1c
0ba290  movbz r14,0xcada
0ba294  calls 0x0a3002
0ba298  mov r12,#0xf72
0ba29c  mov r13,#0x1c
0ba2a0  movbz r14,0xd6df
0ba2a4  calls 0x0a3058
0ba2a8  mov r12,#0x262c
0ba2ac  mov r13,#0x1d
0ba2b0  calls 0x0a31d8
0ba2b4  movb RL6,RL4
0ba2b6  subb RL6,#0x80
0ba2ba  LAB_0ba2ba: jnb 0xfd4a.0x9,0x0ba2e2
0ba2be  mov r12,0xd36a
0ba2c2  movbs r13,RL6
0ba2c4  shl r13,#0x8
0ba2c6  mov r14,0x5a0
0ba2ca  calls 0x0a4352
0ba2ce  mov 0xd36a,r4
0ba2d2  ashr r4,#0x8
0ba2d4  movb 0xc91b,RL4
0ba2d8  cmpb RL6,0xc91b
0ba2dc  jmpr cc_NE,0x0ba2ee
0ba2de  bclr 0xfd4a.0x9
0ba2e0  jmpr cc_UC,0x0ba2ee
0ba2e2  LAB_0ba2e2: movb 0xc91b,RL6
0ba2e6  movbs r12,RL6
0ba2e8  shl r12,#0x8
0ba2ea  mov 0xd36a,r12
0ba2ee  LAB_0ba2ee: movb RL1,0xc91c
0ba2f2  cmpb RL1,#0x2
0ba2f4  jmpr cc_EQ,0x0ba36a
0ba2f6  cmpb RL1,#0x3
0ba2f8  jmpr cc_EQ,0x0ba302
0ba2fa  cmpb RL1,#0x1
0ba2fc  jmpr cc_EQ,0x0ba336
0ba2fe  jmpa cc_UC,0x0ba39c
0ba302  LAB_0ba302: mov r12,#0xf69
0ba306  mov r13,#0x1c
0ba30a  movbz r14,0xcada
0ba30e  calls 0x0a3002
0ba312  mov r12,#0xf89
0ba316  mov r13,#0x1c
0ba31a  movbz r14,0xd6df
0ba31e  calls 0x0a3058
0ba322  mov r12,#0x2c1c
0ba326  mov r13,#0x1d
0ba32a  calls 0x0a31d8
0ba32e  movb RL6,RL4
0ba330  subb RL6,#0x80
0ba334  jmpr cc_UC,0x0ba39c
0ba336  LAB_0ba336: mov r12,#0xf90
0ba33a  mov r13,#0x1c
0ba33e  movbz r14,0xcada
0ba342  calls 0x0a3002
0ba346  mov r12,#0xf82
0ba34a  mov r13,#0x1c
0ba34e  movbz r14,0xd6df
0ba352  calls 0x0a3058
0ba356  mov r12,#0x2c4c
0ba35a  mov r13,#0x1d
0ba35e  calls 0x0a31d8
0ba362  movb RL6,RL4
0ba364  subb RL6,#0x80
0ba368  jmpr cc_UC,0x0ba39c
0ba36a  LAB_0ba36a: mov r12,#0xf79
0ba36e  mov r13,#0x1c
0ba372  movbz r14,0xcada
0ba376  calls 0x0a3002
0ba37a  mov r12,#0xf72
0ba37e  mov r13,#0x1c
0ba382  movbz r14,0xd6df
0ba386  calls 0x0a3058
0ba38a  mov r12,#0x2d1c
0ba38e  mov r13,#0x1d
0ba392  calls 0x0a31d8
0ba396  movb RL6,RL4
0ba398  subb RL6,#0x80
0ba39c  LAB_0ba39c: jb 0xfd4a.0xa,0x0ba3a4
0ba3a0  jmpa cc_UC,0x0ba53a
0ba3a4  LAB_0ba3a4: mov r12,0xd36c
0ba3a8  movbs r13,RL6
0ba3aa  shl r13,#0x8
0ba3ac  mov r14,0x5a0
0ba3b0  calls 0x0a4352
0ba3b4  mov 0xd36c,r4
0ba3b8  ashr r4,#0x8
0ba3ba  movb 0xc91a,RL4
0ba3be  cmpb RL6,0xc91a
0ba3c2  jmpa cc_NE,0x0ba6ca
0ba3c6  bclr 0xfd4a.0xa
0ba3c8  jmpa cc_UC,0x0ba6ca
0ba3cc  LAB_0ba3cc: jb 0xfd4a.0x8,0x0ba3d4
0ba3d0  jmpa cc_UC,0x0ba54a
0ba3d4  LAB_0ba3d4: movb RL1,0xc91c
0ba3d8  cmpb RL1,#0x2
0ba3da  jmpr cc_EQ,0x0ba41e
0ba3dc  cmpb RL1,#0x3
0ba3de  jmpr cc_EQ,0x0ba3e6
0ba3e0  cmpb RL1,#0x0
0ba3e2  jmpr cc_EQ,0x0ba41a
0ba3e4  jmpr cc_UC,0x0ba450
0ba3e6  LAB_0ba3e6: mov r12,#0xf69
0ba3ea  mov r13,#0x1c
0ba3ee  movbz r14,0xcada
0ba3f2  calls 0x0a3002
0ba3f6  mov r12,#0xf89
0ba3fa  mov r13,#0x1c
0ba3fe  movbz r14,0xd6df
0ba402  calls 0x0a3058
0ba406  mov r12,#0x252c
0ba40a  mov r13,#0x1d
0ba40e  calls 0x0a31d8
0ba412  movb RL6,RL4
0ba414  subb RL6,#0x80
0ba418  jmpr cc_UC,0x0ba450
0ba41a  LAB_0ba41a: movb RL6,#0x0
0ba41c  jmpr cc_UC,0x0ba450
0ba41e  LAB_0ba41e: mov r12,#0xf79
0ba422  mov r13,#0x1c
0ba426  movbz r14,0xcada
0ba42a  calls 0x0a3002
0ba42e  mov r12,#0xf72
0ba432  mov r13,#0x1c
0ba436  movbz r14,0xd6df
0ba43a  calls 0x0a3058
0ba43e  mov r12,#0x262c
0ba442  mov r13,#0x1d
0ba446  calls 0x0a31d8
0ba44a  movb RL6,RL4
0ba44c  subb RL6,#0x80
0ba450  LAB_0ba450: jnb 0xfd4a.0xb,0x0ba478
0ba454  mov r12,0xd36a
0ba458  movbs r13,RL6
0ba45a  shl r13,#0x8
0ba45c  mov r14,0x59e
0ba460  calls 0x0a4352
0ba464  mov 0xd36a,r4
0ba468  ashr r4,#0x8
0ba46a  movb 0xc91b,RL4
0ba46e  cmpb RL6,0xc91b
0ba472  jmpr cc_NE,0x0ba48a
0ba474  bclr 0xfd4a.0xb
0ba476  jmpr cc_UC,0x0ba48a
0ba478  LAB_0ba478: movb RL1,0xc91c
0ba47c  jmpr cc_EQ,0x0ba48a
0ba47e  movb 0xc91b,RL6
0ba482  movbs r12,RL6
0ba484  shl r12,#0x8
0ba486  mov 0xd36a,r12
0ba48a  LAB_0ba48a: movb RL1,0xc91c
0ba48e  cmpb RL1,#0x2
0ba490  jmpr cc_EQ,0x0ba4d4
0ba492  cmpb RL1,#0x3
0ba494  jmpr cc_EQ,0x0ba49c
0ba496  cmpb RL1,#0x0
0ba498  jmpr cc_EQ,0x0ba4d0
0ba49a  jmpr cc_UC,0x0ba506
0ba49c  LAB_0ba49c: mov r12,#0xf69
0ba4a0  mov r13,#0x1c
0ba4a4  movbz r14,0xcada
0ba4a8  calls 0x0a3002
0ba4ac  mov r12,#0xf89
0ba4b0  mov r13,#0x1c
0ba4b4  movbz r14,0xd6df
0ba4b8  calls 0x0a3058
0ba4bc  mov r12,#0x2c1c
0ba4c0  mov r13,#0x1d
0ba4c4  calls 0x0a31d8
0ba4c8  movb RL6,RL4
0ba4ca  subb RL6,#0x80
0ba4ce  jmpr cc_UC,0x0ba506
0ba4d0  LAB_0ba4d0: movb RL6,#0x0
0ba4d2  jmpr cc_UC,0x0ba506
0ba4d4  LAB_0ba4d4: mov r12,#0xf79
0ba4d8  mov r13,#0x1c
0ba4dc  movbz r14,0xcada
0ba4e0  calls 0x0a3002
0ba4e4  mov r12,#0xf72
0ba4e8  mov r13,#0x1c
0ba4ec  movbz r14,0xd6df
0ba4f0  calls 0x0a3058
0ba4f4  mov r12,#0x2d1c
0ba4f8  mov r13,#0x1d
0ba4fc  calls 0x0a31d8
0ba500  movb RL6,RL4
0ba502  subb RL6,#0x80
0ba506  LAB_0ba506: jnb 0xfd4a.0xc,0x0ba532
0ba50a  mov r12,0xd36c
0ba50e  movbs r13,RL6
0ba510  shl r13,#0x8
0ba512  mov r14,0x59e
0ba516  calls 0x0a4352
0ba51a  mov 0xd36c,r4
0ba51e  ashr r4,#0x8
0ba520  movb 0xc91a,RL4
0ba524  cmpb RL6,0xc91a
0ba528  jmpa cc_NE,0x0ba6ca
0ba52c  bclr 0xfd4a.0xc
0ba52e  jmpa cc_UC,0x0ba6ca
0ba532  LAB_0ba532: movb RL1,0xc91c
0ba536  jmpa cc_EQ,0x0ba6ca
0ba53a  LAB_0ba53a: movb 0xc91a,RL6
0ba53e  movbs r12,RL6
0ba540  shl r12,#0x8
0ba542  mov 0xd36c,r12
0ba546  jmpa cc_UC,0x0ba6ca
0ba54a  LAB_0ba54a: movb RL6,0xc91c
0ba54e  cmpb RL6,#0x2
0ba550  jmpa cc_EQ,0x0ba5cc
0ba554  cmpb RL6,#0x3
0ba556  jmpr cc_EQ,0x0ba560
0ba558  cmpb RL6,#0x1
0ba55a  jmpr cc_EQ,0x0ba596
0ba55c  jmpa cc_UC,0x0ba60a
0ba560  LAB_0ba560: mov r12,#0xf69
0ba564  mov r13,#0x1c
0ba568  movbz r14,0xcada
0ba56c  calls 0x0a3002
0ba570  mov r12,#0xf89
0ba574  mov r13,#0x1c
0ba578  movbz r14,0xd6df
0ba57c  calls 0x0a3058
0ba580  mov r12,#0x252c
0ba584  mov r13,#0x1d
0ba588  calls 0x0a31d8
0ba58c  subb RL4,#0x80
0ba590  movb 0xc91b,RL4
0ba594  jmpr cc_UC,0x0ba600
0ba596  LAB_0ba596: mov r12,#0xf90
0ba59a  mov r13,#0x1c
0ba59e  movbz r14,0xcada
0ba5a2  calls 0x0a3002
0ba5a6  mov r12,#0xf82
0ba5aa  mov r13,#0x1c
0ba5ae  movbz r14,0xd6df
0ba5b2  calls 0x0a3058
0ba5b6  mov r12,#0x255c
0ba5ba  mov r13,#0x1d
0ba5be  calls 0x0a31d8
0ba5c2  subb RL4,#0x80
0ba5c6  movb 0xc91b,RL4
0ba5ca  jmpr cc_UC,0x0ba600
0ba5cc  LAB_0ba5cc: mov r12,#0xf79
0ba5d0  mov r13,#0x1c
0ba5d4  movbz r14,0xcada
0ba5d8  calls 0x0a3002
0ba5dc  mov r12,#0xf72
0ba5e0  mov r13,#0x1c
0ba5e4  movbz r14,0xd6df
0ba5e8  calls 0x0a3058
0ba5ec  mov r12,#0x262c
0ba5f0  mov r13,#0x1d
0ba5f4  calls 0x0a31d8
0ba5f8  subb RL4,#0x80
0ba5fc  movb 0xc91b,RL4
0ba600  LAB_0ba600: movbs r6,0xc91b
0ba604  shl r6,#0x8
0ba606  mov 0xd36a,r6
0ba60a  LAB_0ba60a: movb RL6,0xc91c
0ba60e  cmpb RL6,#0x2
0ba610  jmpa cc_EQ,0x0ba68c
0ba614  cmpb RL6,#0x3
0ba616  jmpr cc_EQ,0x0ba620
0ba618  cmpb RL6,#0x1
0ba61a  jmpr cc_EQ,0x0ba656
0ba61c  jmpa cc_UC,0x0ba6ca
0ba620  LAB_0ba620: mov r12,#0xf69
0ba624  mov r13,#0x1c
0ba628  movbz r14,0xcada
0ba62c  calls 0x0a3002
0ba630  mov r12,#0xf89
0ba634  mov r13,#0x1c
0ba638  movbz r14,0xd6df
0ba63c  calls 0x0a3058
0ba640  mov r12,#0x2c1c
0ba644  mov r13,#0x1d
0ba648  calls 0x0a31d8
0ba64c  subb RL4,#0x80
0ba650  movb 0xc91a,RL4
0ba654  jmpr cc_UC,0x0ba6c0
0ba656  LAB_0ba656: mov r12,#0xf90
0ba65a  mov r13,#0x1c
0ba65e  movbz r14,0xcada
0ba662  calls 0x0a3002
0ba666  mov r12,#0xf82
0ba66a  mov r13,#0x1c
0ba66e  movbz r14,0xd6df
0ba672  calls 0x0a3058
0ba676  mov r12,#0x2c4c
0ba67a  mov r13,#0x1d
0ba67e  calls 0x0a31d8
0ba682  subb RL4,#0x80
0ba686  movb 0xc91a,RL4
0ba68a  jmpr cc_UC,0x0ba6c0
0ba68c  LAB_0ba68c: mov r12,#0xf79
0ba690  mov r13,#0x1c
0ba694  movbz r14,0xcada
0ba698  calls 0x0a3002
0ba69c  mov r12,#0xf72
0ba6a0  mov r13,#0x1c
0ba6a4  movbz r14,0xd6df
0ba6a8  calls 0x0a3058
0ba6ac  mov r12,#0x2d1c
0ba6b0  mov r13,#0x1d
0ba6b4  calls 0x0a31d8
0ba6b8  subb RL4,#0x80
0ba6bc  movb 0xc91a,RL4
0ba6c0  LAB_0ba6c0: movbs r6,0xc91a
0ba6c4  shl r6,#0x8
0ba6c6  mov 0xd36c,r6
0ba6ca  LAB_0ba6ca: jb 0xfd4a.0x9,0x0ba6d4
0ba6ce  jb 0xfd4a.0xa,0x0ba6d4
0ba6d2  jmpr cc_UC,0x0ba6d8
0ba6d4  LAB_0ba6d4: bset 0xff10.0x6
0ba6d6  jmpr cc_UC,0x0ba6da
0ba6d8  LAB_0ba6d8: bclr 0xff10.0x6
0ba6da  LAB_0ba6da: bmov 0xfd4a.0x7,0xff10.0x6
0ba6de  jb 0xfd4a.0xb,0x0ba6e8
0ba6e2  jb 0xfd4a.0xc,0x0ba6e8
0ba6e6  jmpr cc_UC,0x0ba6ec
0ba6e8  LAB_0ba6e8: bset 0xff10.0x6
0ba6ea  jmpr cc_UC,0x0ba6ee
0ba6ec  LAB_0ba6ec: bclr 0xff10.0x6
0ba6ee  LAB_0ba6ee: bmov 0xfd4a.0x8,0xff10.0x6
0ba6f2  mov r6,[r0+]
0ba6f4  rets
*/
