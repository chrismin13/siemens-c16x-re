// idle_tq_adapt @ 0bb220  (742 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* task 0x89 (100 ms): while FD4C.3 updates 6 learned idle torque cells 0xD384/D386/D388 (A/C off)
   and 0xD38C/D38E/D390 (A/C on, PT1 into 0xD38A via 70133) by -= idle I 0xD3B8 * gain 705b0..705ba;
   clamps 7099c..709b4 (+-640/+-800); resets to 709ac=-320 on first start after programming
   (0x3D00==0xFF) */

void idle_tq_adapt(void)

{
  short sVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  
  iVar6 = CONCAT22(DAT_00d39e,DAT_00d39c);
  iVar4 = CONCAT22(DAT_00d3a2,DAT_00d3a0);
  iVar3 = CONCAT22(DAT_00d3a6,DAT_00d3a4);
  if ((v_cyl_cut_flags & 8) == 0) goto LAB_0bb490;
  if ((v_tq_flags & 0x100) == 0) {
    if (((v_start_gear_flags & 0x40) == 0) || (v_trans_mode == '\x02')) {
      if (((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) && ((DAT_00fd30 & 8) != 0)) {
        uVar5 = lib_mul_s16_u16_s32(v_idle_tq_i,c_idle_adapt_k1);
        iVar4 = lib_sub_sat_s32(DAT_00d3a0,DAT_00d3a2,(short)uVar5,(short)((uint)uVar5 >> 0x10));
        iVar6 = CONCAT22(DAT_00d39e,DAT_00d39c);
        iVar3 = CONCAT22(DAT_00d3a6,DAT_00d3a4);
        sVar1 = (short)((uint)iVar4 >> 0x10);
        if ((short)c_idle_adapt1_max < sVar1) {
          DAT_00d3a2 = c_idle_adapt1_max;
LAB_0bb42c:
          iVar4 = (uint)DAT_00d3a2 << 0x10;
        }
        else if (sVar1 < (short)c_idle_adapt1_min) {
          DAT_00d3a2 = c_idle_adapt1_min;
          goto LAB_0bb42c;
        }
        DAT_00d3a2 = (ushort)((uint)iVar4 >> 0x10);
        v_idle_adapt_1 = DAT_00d3a2;
        goto LAB_0bb490;
      }
      uVar5 = lib_mul_s16_u16_s32(v_idle_tq_i,c_idle_adapt_k0);
      iVar6 = lib_sub_sat_s32(DAT_00d39c,DAT_00d39e,(short)uVar5,(short)((uint)uVar5 >> 0x10));
      iVar4 = CONCAT22(DAT_00d3a2,DAT_00d3a0);
      iVar3 = CONCAT22(DAT_00d3a6,DAT_00d3a4);
      sVar1 = (short)((uint)iVar6 >> 0x10);
      if ((short)c_idle_adapt0_max < sVar1) {
        DAT_00d39e = c_idle_adapt0_max;
LAB_0bb484:
        iVar6 = (uint)DAT_00d39e << 0x10;
      }
      else if (sVar1 < (short)c_idle_adapt0_min) {
        DAT_00d39e = c_idle_adapt0_min;
        goto LAB_0bb484;
      }
      DAT_00d39e = (ushort)((uint)iVar6 >> 0x10);
      _v_idle_adapt_0 = DAT_00d39e;
      goto LAB_0bb490;
    }
    uVar5 = lib_mul_s16_u16_s32(v_idle_tq_i,c_idle_adapt_k2);
    iVar3 = lib_sub_sat_s32(DAT_00d3a4,DAT_00d3a6,(short)uVar5,(short)((uint)uVar5 >> 0x10));
    iVar6 = CONCAT22(DAT_00d39e,DAT_00d39c);
    iVar4 = CONCAT22(DAT_00d3a2,DAT_00d3a0);
    sVar1 = (short)((uint)iVar3 >> 0x10);
    if ((short)c_idle_adapt2_max < sVar1) {
      DAT_00d3a6 = c_idle_adapt2_max;
LAB_0bb3c2:
      iVar3 = (uint)DAT_00d3a6 << 0x10;
    }
    else if (sVar1 < (short)c_idle_adapt2_min) {
      DAT_00d3a6 = c_idle_adapt2_min;
      goto LAB_0bb3c2;
    }
    DAT_00d3a6 = (ushort)((uint)iVar3 >> 0x10);
    _v_idle_adapt_2 = DAT_00d3a6;
    goto LAB_0bb490;
  }
  if (((v_start_gear_flags & 0x40) == 0) || (v_trans_mode == '\x02')) {
    if (((v_trans_mode == '\x01') || (v_trans_mode == '\x03')) && ((DAT_00fd30 & 8) != 0)) {
      uVar5 = lib_mul_s16_u16_s32(v_idle_tq_i,c_idle_adapt_k_ac1);
      iVar4 = lib_sub_sat_s32(DAT_00d3ac,DAT_00d3ae,(short)uVar5,(short)((uint)uVar5 >> 0x10));
      iVar6 = CONCAT22(DAT_00d3aa,DAT_00d3a8);
      iVar3 = CONCAT22(DAT_00d3b2,DAT_00d3b0);
      sVar1 = (short)((uint)iVar4 >> 0x10);
      if ((short)c_idle_adapt_ac1_max < sVar1) {
        DAT_00d3ae = c_idle_adapt_ac1_max;
LAB_0bb2f0:
        iVar4 = (uint)DAT_00d3ae << 0x10;
      }
      else if (sVar1 < (short)c_idle_adapt_ac1_min) {
        DAT_00d3ae = c_idle_adapt_ac1_min;
        goto LAB_0bb2f0;
      }
      DAT_00d3ae = (ushort)((uint)iVar4 >> 0x10);
      v_idle_adapt_ac1 = DAT_00d3ae;
      uVar2 = DAT_00d3ae;
    }
    else {
      uVar5 = lib_mul_s16_u16_s32(v_idle_tq_i,c_idle_adapt_k_ac0);
      iVar6 = lib_sub_sat_s32(DAT_00d3a8,DAT_00d3aa,(short)uVar5,(short)((uint)uVar5 >> 0x10));
      iVar4 = CONCAT22(DAT_00d3ae,DAT_00d3ac);
      iVar3 = CONCAT22(DAT_00d3b2,DAT_00d3b0);
      sVar1 = (short)((uint)iVar6 >> 0x10);
      if ((short)c_idle_adapt_ac0_max < sVar1) {
        DAT_00d3aa = c_idle_adapt_ac0_max;
LAB_0bb348:
        iVar6 = (uint)DAT_00d3aa << 0x10;
      }
      else if (sVar1 < (short)c_idle_adapt_ac0_min) {
        DAT_00d3aa = c_idle_adapt_ac0_min;
        goto LAB_0bb348;
      }
      DAT_00d3aa = (ushort)((uint)iVar6 >> 0x10);
      v_idle_adapt_ac0 = DAT_00d3aa;
      uVar2 = DAT_00d3aa;
    }
  }
  else {
    uVar5 = lib_mul_s16_u16_s32(v_idle_tq_i,c_idle_adapt_k_ac2);
    iVar3 = lib_sub_sat_s32(DAT_00d3b0,DAT_00d3b2,(short)uVar5,(short)((uint)uVar5 >> 0x10));
    iVar6 = CONCAT22(DAT_00d3aa,DAT_00d3a8);
    iVar4 = CONCAT22(DAT_00d3ae,DAT_00d3ac);
    sVar1 = (short)((uint)iVar3 >> 0x10);
    if ((short)c_idle_adapt_ac2_max < sVar1) {
      DAT_00d3b2 = c_idle_adapt_ac2_max;
LAB_0bb286:
      iVar3 = (uint)DAT_00d3b2 << 0x10;
    }
    else if (sVar1 < (short)c_idle_adapt_ac2_min) {
      DAT_00d3b2 = c_idle_adapt_ac2_min;
      goto LAB_0bb286;
    }
    DAT_00d3b2 = (ushort)((uint)iVar3 >> 0x10);
    v_idle_adapt_ac2 = DAT_00d3b2;
    uVar2 = DAT_00d3b2;
  }
  DAT_00d3aa = (ushort)((uint)iVar6 >> 0x10);
  DAT_00d3a8 = (undefined2)iVar6;
  DAT_00d3ae = (ushort)((uint)iVar4 >> 0x10);
  DAT_00d3ac = (undefined2)iVar4;
  DAT_00d3b2 = (ushort)((uint)iVar3 >> 0x10);
  DAT_00d3b0 = (undefined2)iVar3;
  _v_idle_adapt_ac_f = lib_lerp_s16(_v_idle_adapt_ac_f,uVar2,(ushort)c_idle_adapt_ac_k << 8);
  iVar6 = CONCAT22(DAT_00d39e,DAT_00d39c);
  iVar4 = CONCAT22(DAT_00d3a2,DAT_00d3a0);
  iVar3 = CONCAT22(DAT_00d3a6,DAT_00d3a4);
LAB_0bb490:
  if ((((v_eng_flags & 2) == 0) && (v_idle_adapt_start_prev == '\x01')) && (DAT_003d00 == -1)) {
    _v_idle_adapt_0 = c_idle_adapt_init;
    _v_idle_adapt_2 = c_idle_adapt_init;
    _v_idle_adapt_ac_f = c_idle_adapt_init;
    v_idle_adapt_ac0 = c_idle_adapt_init;
    v_idle_adapt_ac2 = c_idle_adapt_init;
    v_idle_adapt_1 = c_idle_adapt_init;
    v_idle_adapt_ac1 = c_idle_adapt_init;
    iVar6 = (uint)c_idle_adapt_init << 0x10;
    iVar3 = (uint)c_idle_adapt_init << 0x10;
    DAT_00d3a8 = 0;
    DAT_00d3aa = c_idle_adapt_init;
    DAT_00d3b0 = 0;
    DAT_00d3b2 = c_idle_adapt_init;
    iVar4 = (uint)c_idle_adapt_init << 0x10;
    DAT_00d3ac = 0;
    DAT_00d3ae = c_idle_adapt_init;
  }
  DAT_00d3a6 = (ushort)((uint)iVar3 >> 0x10);
  DAT_00d3a4 = (undefined2)iVar3;
  DAT_00d3a2 = (ushort)((uint)iVar4 >> 0x10);
  DAT_00d3a0 = (undefined2)iVar4;
  DAT_00d39e = (ushort)((uint)iVar6 >> 0x10);
  DAT_00d39c = (undefined2)iVar6;
  v_idle_adapt_start_prev = (char)((v_eng_flags & 2) >> 1);
  return;
}


/* ---- disassembly ----
0bb220  jb 0xfd4c.0x3,0x0bb228
0bb224  jmpa cc_UC,0x0bb490
0bb228  LAB_0bb228: jb 0xfd70.0x8,0x0bb230
0bb22c  jmpa cc_UC,0x0bb36c
0bb230  LAB_0bb230: jnb 0xfdc4.0x6,0x0bb296
0bb234  movb RL1,0xcbba
0bb238  cmpb RL1,#0x2
0bb23a  jmpr cc_EQ,0x0bb296
0bb23c  mov r12,0xd3b8
0bb240  mov r13,0x5b4
0bb244  calls 0x0a4a96
0bb248  mov r14,r4
0bb24a  mov r15,r5
0bb24c  mov r12,0xd3b0
0bb250  mov r13,0xd3b2
0bb254  calls 0x0a4ef6
0bb258  mov 0xd3b0,r4
0bb25c  mov 0xd3b2,r5
0bb260  mov r12,0xd3b2
0bb264  cmp r12,0x99c
0bb268  jmpr cc_SLE,0x0bb274
0bb26a  mov r13,0x99c
0bb26e  mov 0xd3b2,r13
0bb272  jmpr cc_UC,0x0bb286
0bb274  LAB_0bb274: mov r12,0xd3b2
0bb278  cmp r12,0x99e
0bb27c  jmpr cc_SGE,0x0bb28a
0bb27e  mov r13,0x99e
0bb282  mov 0xd3b2,r13
0bb286  LAB_0bb286: mov 0xd3b0,0xff1c
0bb28a  LAB_0bb28a: mov r12,0xd3b2
0bb28e  mov 0xd390,r12
0bb292  jmpa cc_UC,0x0bb354
0bb296  LAB_0bb296: movb RL1,0xcbba
0bb29a  cmpb RL1,#0x1
0bb29c  jmpr cc_EQ,0x0bb2a2
0bb29e  cmpb RL1,#0x3
0bb2a0  jmpr cc_NE,0x0bb2fe
0bb2a2  LAB_0bb2a2: jnb 0xfd30.0x3,0x0bb2fe
0bb2a6  mov r12,0xd3b8
0bb2aa  mov r13,0x5b6
0bb2ae  calls 0x0a4a96
0bb2b2  mov r14,r4
0bb2b4  mov r15,r5
0bb2b6  mov r12,0xd3ac
0bb2ba  mov r13,0xd3ae
0bb2be  calls 0x0a4ef6
0bb2c2  mov 0xd3ac,r4
0bb2c6  mov 0xd3ae,r5
0bb2ca  mov r12,0xd3ae
0bb2ce  cmp r12,0x9a4
0bb2d2  jmpr cc_SLE,0x0bb2de
0bb2d4  mov r13,0x9a4
0bb2d8  mov 0xd3ae,r13
0bb2dc  jmpr cc_UC,0x0bb2f0
0bb2de  LAB_0bb2de: mov r12,0xd3ae
0bb2e2  cmp r12,0x9a6
0bb2e6  jmpr cc_SGE,0x0bb2f4
0bb2e8  mov r13,0x9a6
0bb2ec  mov 0xd3ae,r13
0bb2f0  LAB_0bb2f0: mov 0xd3ac,0xff1c
0bb2f4  LAB_0bb2f4: mov r12,0xd3ae
0bb2f8  mov 0xd38e,r12
0bb2fc  jmpr cc_UC,0x0bb354
0bb2fe  LAB_0bb2fe: mov r12,0xd3b8
0bb302  mov r13,0x5b2
0bb306  calls 0x0a4a96
0bb30a  mov r14,r4
0bb30c  mov r15,r5
0bb30e  mov r12,0xd3a8
0bb312  mov r13,0xd3aa
0bb316  calls 0x0a4ef6
0bb31a  mov 0xd3a8,r4
0bb31e  mov 0xd3aa,r5
0bb322  mov r12,0xd3aa
0bb326  cmp r12,0x9a0
0bb32a  jmpr cc_SLE,0x0bb336
0bb32c  mov r13,0x9a0
0bb330  mov 0xd3aa,r13
0bb334  jmpr cc_UC,0x0bb348
0bb336  LAB_0bb336: mov r12,0xd3aa
0bb33a  cmp r12,0x9a2
0bb33e  jmpr cc_SGE,0x0bb34c
0bb340  mov r13,0x9a2
0bb344  mov 0xd3aa,r13
0bb348  LAB_0bb348: mov 0xd3a8,0xff1c
0bb34c  LAB_0bb34c: mov r12,0xd3aa
0bb350  mov 0xd38c,r12
0bb354  LAB_0bb354: mov r13,r12
0bb356  mov r12,0xd38a
0bb35a  movbz r14,0x133
0bb35e  shl r14,#0x8
0bb360  calls 0x0a4352
0bb364  mov 0xd38a,r4
0bb368  jmpa cc_UC,0x0bb490
0bb36c  LAB_0bb36c: jnb 0xfdc4.0x6,0x0bb3d2
0bb370  movb RL1,0xcbba
0bb374  cmpb RL1,#0x2
0bb376  jmpr cc_EQ,0x0bb3d2
0bb378  mov r12,0xd3b8
0bb37c  mov r13,0x5b8
0bb380  calls 0x0a4a96
0bb384  mov r14,r4
0bb386  mov r15,r5
0bb388  mov r12,0xd3a4
0bb38c  mov r13,0xd3a6
0bb390  calls 0x0a4ef6
0bb394  mov 0xd3a4,r4
0bb398  mov 0xd3a6,r5
0bb39c  mov r12,0xd3a6
0bb3a0  cmp r12,0x9a8
0bb3a4  jmpr cc_SLE,0x0bb3b0
0bb3a6  mov r13,0x9a8
0bb3aa  mov 0xd3a6,r13
0bb3ae  jmpr cc_UC,0x0bb3c2
0bb3b0  LAB_0bb3b0: mov r12,0xd3a6
0bb3b4  cmp r12,0x9aa
0bb3b8  jmpr cc_SGE,0x0bb3c6
0bb3ba  mov r13,0x9aa
0bb3be  mov 0xd3a6,r13
0bb3c2  LAB_0bb3c2: mov 0xd3a4,0xff1c
0bb3c6  LAB_0bb3c6: mov r12,0xd3a6
0bb3ca  mov 0xd388,r12
0bb3ce  jmpa cc_UC,0x0bb490
0bb3d2  LAB_0bb3d2: movb RL1,0xcbba
0bb3d6  cmpb RL1,#0x1
0bb3d8  jmpr cc_EQ,0x0bb3de
0bb3da  cmpb RL1,#0x3
0bb3dc  jmpr cc_NE,0x0bb43a
0bb3de  LAB_0bb3de: jnb 0xfd30.0x3,0x0bb43a
0bb3e2  mov r12,0xd3b8
0bb3e6  mov r13,0x5ba
0bb3ea  calls 0x0a4a96
0bb3ee  mov r14,r4
0bb3f0  mov r15,r5
0bb3f2  mov r12,0xd3a0
0bb3f6  mov r13,0xd3a2
0bb3fa  calls 0x0a4ef6
0bb3fe  mov 0xd3a0,r4
0bb402  mov 0xd3a2,r5
0bb406  mov r12,0xd3a2
0bb40a  cmp r12,0x9b2
0bb40e  jmpr cc_SLE,0x0bb41a
0bb410  mov r13,0x9b2
0bb414  mov 0xd3a2,r13
0bb418  jmpr cc_UC,0x0bb42c
0bb41a  LAB_0bb41a: mov r12,0xd3a2
0bb41e  cmp r12,0x9b4
0bb422  jmpr cc_SGE,0x0bb430
0bb424  mov r13,0x9b4
0bb428  mov 0xd3a2,r13
0bb42c  LAB_0bb42c: mov 0xd3a0,0xff1c
0bb430  LAB_0bb430: mov r12,0xd3a2
0bb434  mov 0xd386,r12
0bb438  jmpr cc_UC,0x0bb490
0bb43a  LAB_0bb43a: mov r12,0xd3b8
0bb43e  mov r13,0x5b0
0bb442  calls 0x0a4a96
0bb446  mov r14,r4
0bb448  mov r15,r5
0bb44a  mov r12,0xd39c
0bb44e  mov r13,0xd39e
0bb452  calls 0x0a4ef6
0bb456  mov 0xd39c,r4
0bb45a  mov 0xd39e,r5
0bb45e  mov r12,0xd39e
0bb462  cmp r12,0x9ae
0bb466  jmpr cc_SLE,0x0bb472
0bb468  mov r13,0x9ae
0bb46c  mov 0xd39e,r13
0bb470  jmpr cc_UC,0x0bb484
0bb472  LAB_0bb472: mov r12,0xd39e
0bb476  cmp r12,0x9b0
0bb47a  jmpr cc_SGE,0x0bb488
0bb47c  mov r13,0x9b0
0bb480  mov 0xd39e,r13
0bb484  LAB_0bb484: mov 0xd39c,0xff1c
0bb488  LAB_0bb488: mov r12,0xd39e
0bb48c  mov 0xd384,r12
0bb490  LAB_0bb490: jb 0xfdbe.0x1,0x0bb4fa
0bb494  movb RL1,0xc930
0bb498  cmpb RL1,#0x1
0bb49a  jmpr cc_NE,0x0bb4fa
0bb49c  extp 0x0, #0x1
0bb4a0  movb RL2,0x3d00
0bb4a4  cmpb RL2,#0xff
0bb4a8  jmpr cc_NE,0x0bb4fa
0bb4aa  mov r12,0x9ac
0bb4ae  mov 0xd384,r12
0bb4b2  mov 0xd388,r12
0bb4b6  mov 0xd38a,r12
0bb4ba  mov 0xd38c,r12
0bb4be  mov 0xd390,r12
0bb4c2  mov 0xd386,r12
0bb4c6  mov 0xd38e,r12
0bb4ca  mov 0xd39c,0xff1c
0bb4ce  mov 0xd39e,r12
0bb4d2  mov 0xd3a4,0xff1c
0bb4d6  mov 0xd3a6,r12
0bb4da  mov 0xd3a8,0xff1c
0bb4de  mov 0xd3aa,r12
0bb4e2  mov 0xd3b0,0xff1c
0bb4e6  mov 0xd3b2,r12
0bb4ea  mov 0xd3a0,0xff1c
0bb4ee  mov 0xd3a2,r12
0bb4f2  mov 0xd3ac,0xff1c
0bb4f6  mov 0xd3ae,r12
0bb4fa  LAB_0bb4fa: movb RL1,#0x0
0bb4fc  bmov r1.0x0,0xfdbe.0x1
0bb500  movb 0xc930,RL1
0bb504  rets
*/
