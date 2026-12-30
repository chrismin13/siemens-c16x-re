// cat_heat_sm_100ms @ 0a7750  (350 bytes)

/* 100 ms (task 0x26 0d2992): dual catalyst-heating SM (0xE0C2 warmup wait for 0xD2C8==0x4000;
   0xE0C3 cat-heat active 0xFD24.12 / phase1 0xFD24.11 using start-ECT timers 0xF5D9E/0xF5D7A & min
   RPM 0xFBCAA -> done 0xFD24.13) */

void cat_heat_sm_100ms(void)

{
  short sVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  ushort uVar5;
  byte bVar6;
  undefined2 uVar7;
  
  uVar5 = v_can_cat_flags_fd24;
  if ((uVar5 & 0x2000) == 0) {
    cVar2 = v_cat_heat_wu_st;
    if (cVar2 == '\0') {
      uVar5 = v_eng_state_flags;
      if (((uVar5 & 0x8000) != 0) && (uVar5 = v_eng_state_flags, (uVar5 & 0x100) == 0)) {
        cat_heat_factor_100ms();
        v_cat_heat_wu_st = 1;
      }
    }
    else if (cVar2 == '\x01') {
      sVar1 = v_fuel_warmup_fac;
      if ((sVar1 == 0x4000) && (uVar5 = v_fan_flags_fd26, (uVar5 & 1) == 0)) {
        v_cat_heat_wu_st = 2;
      }
    }
    else if (cVar2 != '\x02') {
      v_cat_heat_wu_st = 0;
      uVar5 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar5 & 0xdfff;
    }
    cVar2 = v_cat_heat_wu_st;
    if (((cVar2 != '\0') && (cVar2 != '\x01')) && (cVar2 != '\x02')) {
      v_cat_heat_wu_st = 0;
      uVar5 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar5 & 0xdfff;
    }
    cVar2 = v_cat_heat_sm_st;
    if (cVar2 == '\0') {
      uVar4 = v_ect_at_start;
      lib_axis_set_a_u8(0xb27,0x3d,uVar4);
      bVar6 = lib_split1d_u8(0x3caa,0x3e);
      uVar5 = v_eng_state_flags;
      if (((uVar5 & 0x8000) != 0) && (bVar3 = v_rpm_u8, bVar6 < bVar3)) {
        uVar4 = v_ect_at_start;
        lib_axis_idx_a_u8(0x15a2,0x3d,uVar4);
        uVar7 = lib_split1d_step_u16((short)&DAT_0f1d9e,0x3d);
        v_cat_heat_t_ph1 = uVar7;
        uVar7 = lib_split1d_step_u16((short)&c_ped_corr_stat_tol,0x3d);
        v_cat_heat_t_max = uVar7;
        sVar1 = v_cat_heat_t_ph1;
        if (sVar1 == 0) {
          uVar5 = v_can_cat_flags_fd24;
          v_can_cat_flags_fd24 = uVar5 | 0x4000;
        }
        else {
          uVar5 = v_can_cat_flags_fd24;
          v_can_cat_flags_fd24 = uVar5 & 0xbfff;
        }
        sVar1 = v_cat_heat_t_max;
        if (sVar1 == 0) {
          uVar5 = v_can_cat_flags_fd24;
          v_can_cat_flags_fd24 = uVar5 | 0x8000;
        }
        else {
          uVar5 = v_can_cat_flags_fd24;
          v_can_cat_flags_fd24 = uVar5 & 0x7fff;
        }
        uVar5 = v_can_cat_flags_fd24;
        if (((uVar5 & 0x8000) == 0) && (uVar5 = v_fan_flags_fd26, (uVar5 & 2) == 0)) {
          uVar5 = v_can_cat_flags_fd24;
          v_can_cat_flags_fd24 = uVar5 | 0x1000;
          v_cat_heat_sm_st = 1;
          uVar5 = v_can_cat_flags_fd24;
          if ((uVar5 & 0x4000) == 0) {
            uVar5 = v_can_cat_flags_fd24;
            v_can_cat_flags_fd24 = uVar5 | 0x800;
          }
          else {
            uVar5 = v_can_cat_flags_fd24;
            v_can_cat_flags_fd24 = uVar5 & 0xf7ff;
          }
        }
        else {
          v_cat_heat_sm_st = 2;
        }
      }
    }
    else if (cVar2 == '\x01') {
      uVar5 = v_can_cat_flags_fd24;
      if (((uVar5 & 0x8000) == 0) && (uVar5 = v_fan_flags_fd26, (uVar5 & 2) == 0)) {
        uVar5 = v_can_cat_flags_fd24;
        if ((uVar5 & 0x4000) != 0) {
          uVar5 = v_can_cat_flags_fd24;
          v_can_cat_flags_fd24 = uVar5 & 0xf7ff;
        }
      }
      else {
        uVar5 = v_can_cat_flags_fd24;
        v_can_cat_flags_fd24 = uVar5 & 0xefff;
        uVar5 = v_can_cat_flags_fd24;
        v_can_cat_flags_fd24 = uVar5 & 0xf7ff;
        v_cat_heat_sm_st = 2;
      }
    }
    else if (cVar2 != '\x02') {
      v_cat_heat_sm_st = 0;
      uVar5 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar5 & 0xdfff;
    }
    cVar2 = v_cat_heat_sm_st;
    if (((cVar2 != '\0') && (cVar2 != '\x01')) && (cVar2 != '\x02')) {
      v_cat_heat_sm_st = 0;
      uVar5 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar5 & 0xdfff;
    }
    cVar2 = v_cat_heat_wu_st;
    if ((cVar2 == '\x02') && (cVar2 = v_cat_heat_sm_st, cVar2 == '\x02')) {
      uVar5 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar5 | 0x2000;
    }
  }
  return;
}


/* ---- disassembly ----
0a7750  mov [-r0],r6
0a7752  jnb 0xfd24.0xd,0x0a775a
0a7756  jmpa cc_UC,0x0a78aa
0a775a  LAB_0a775a: movb RL4,0xe0c2
0a775e  cmpb RL4,#0x0
0a7760  jmpr cc_EQ,0x0a776c
0a7762  cmpb RL4,#0x1
0a7764  jmpr cc_EQ,0x0a7780
0a7766  cmpb RL4,#0x2
0a7768  jmpr cc_EQ,0x0a779c
0a776a  jmpr cc_UC,0x0a7796
0a776c  LAB_0a776c: jnb 0xfd30.0xf,0x0a779c
0a7770  jb 0xfd30.0x8,0x0a779c
0a7774  calls 0x0a78ae
0a7778  movb RL4,#0x1
0a777a  movb 0xe0c2,RL4
0a777e  jmpr cc_UC,0x0a779c
0a7780  LAB_0a7780: mov r4,0xd2c8
0a7784  cmp r4,#0x4000
0a7788  jmpr cc_NE,0x0a779c
0a778a  jb 0xfd26.0x0,0x0a779c
0a778e  movb RL4,#0x2
0a7790  movb 0xe0c2,RL4
0a7794  jmpr cc_UC,0x0a779c
0a7796  LAB_0a7796: movb 0xe0c2,0xff1c
0a779a  bclr 0xfd24.0xd
0a779c  LAB_0a779c: movb RL4,0xe0c2
0a77a0  cmpb RL4,#0x0
0a77a2  jmpr cc_EQ,0x0a77b4
0a77a4  cmpb RL4,#0x1
0a77a6  jmpr cc_EQ,0x0a77b4
0a77a8  cmpb RL4,#0x2
0a77aa  jmpr cc_EQ,0x0a77b4
0a77ac  jmpr cc_UC,0x0a77ae
0a77ae  LAB_0a77ae: movb 0xe0c2,0xff1c
0a77b2  bclr 0xfd24.0xd
0a77b4  LAB_0a77b4: movb RL4,0xe0c3
0a77b8  cmpb RL4,#0x0
0a77ba  jmpr cc_EQ,0x0a77c6
0a77bc  cmpb RL4,#0x1
0a77be  jmpr cc_EQ,0x0a785e
0a77c0  cmpb RL4,#0x2
0a77c2  jmpr cc_EQ,0x0a7880
0a77c4  jmpr cc_UC,0x0a787a
0a77c6  LAB_0a77c6: mov r12,#0xb27
0a77ca  mov r13,#0x3d
0a77ce  movbz r14,0xe310
0a77d2  calls 0x0973ea
0a77d6  mov r12,#0x3caa
0a77da  mov r13,#0x3e
0a77de  calls 0x0975ec
0a77e2  movb RL6,RL4
0a77e4  jnb 0xfd30.0xf,0x0a7880
0a77e8  cmpb RL6,0xe2c0
0a77ec  jmpr cc_NC,0x0a7880
0a77ee  mov r12,#0x15a2
0a77f2  mov r13,#0x3d
0a77f6  movbz r14,0xe310
0a77fa  calls 0x097756
0a77fe  mov r12,#0x1d9e
0a7802  mov r13,#0x3d
0a7806  calls 0x097748
0a780a  mov 0xc972,r4
0a780e  mov r12,#0x1d7a
0a7812  mov r13,#0x3d
0a7816  calls 0x097748
0a781a  mov 0xc974,r4
0a781e  mov r5,0xc972
0a7822  cmp r5,#0x0
0a7824  jmpr cc_EQ,0x0a782a
0a7826  bclr 0xfd24.0xe
0a7828  jmpr cc_UC,0x0a782c
0a782a  LAB_0a782a: bset 0xfd24.0xe
0a782c  LAB_0a782c: mov r4,0xc974
0a7830  cmp r4,#0x0
0a7832  jmpr cc_EQ,0x0a7838
0a7834  bclr 0xfd24.0xf
0a7836  jmpr cc_UC,0x0a783a
0a7838  LAB_0a7838: bset 0xfd24.0xf
0a783a  LAB_0a783a: jb 0xfd24.0xf,0x0a7842
0a783e  jnb 0xfd26.0x1,0x0a784a
0a7842  LAB_0a7842: movb RL4,#0x2
0a7844  movb 0xe0c3,RL4
0a7848  jmpr cc_UC,0x0a7880
0a784a  LAB_0a784a: bset 0xfd24.0xc
0a784c  movb RL4,#0x1
0a784e  movb 0xe0c3,RL4
0a7852  jnb 0xfd24.0xe,0x0a785a
0a7856  bclr 0xfd24.0xb
0a7858  jmpr cc_UC,0x0a7880
0a785a  LAB_0a785a: bset 0xfd24.0xb
0a785c  jmpr cc_UC,0x0a7880
0a785e  LAB_0a785e: jb 0xfd24.0xf,0x0a7866
0a7862  jnb 0xfd26.0x1,0x0a7872
0a7866  LAB_0a7866: bclr 0xfd24.0xc
0a7868  bclr 0xfd24.0xb
0a786a  movb RL4,#0x2
0a786c  movb 0xe0c3,RL4
0a7870  jmpr cc_UC,0x0a7880
0a7872  LAB_0a7872: jnb 0xfd24.0xe,0x0a7880
0a7876  bclr 0xfd24.0xb
0a7878  jmpr cc_UC,0x0a7880
0a787a  LAB_0a787a: movb 0xe0c3,0xff1c
0a787e  bclr 0xfd24.0xd
0a7880  LAB_0a7880: movb RL4,0xe0c3
0a7884  cmpb RL4,#0x0
0a7886  jmpr cc_EQ,0x0a7898
0a7888  cmpb RL4,#0x1
0a788a  jmpr cc_EQ,0x0a7898
0a788c  cmpb RL4,#0x2
0a788e  jmpr cc_EQ,0x0a7898
0a7890  jmpr cc_UC,0x0a7892
0a7892  LAB_0a7892: movb 0xe0c3,0xff1c
0a7896  bclr 0xfd24.0xd
0a7898  LAB_0a7898: movb RL4,0xe0c2
0a789c  cmpb RL4,#0x2
0a789e  jmpr cc_NE,0x0a78aa
0a78a0  movb RL5,0xe0c3
0a78a4  cmpb RL5,#0x2
0a78a6  jmpr cc_NE,0x0a78aa
0a78a8  bset 0xfd24.0xd
0a78aa  LAB_0a78aa: mov r6,[r0+]
0a78ac  rets
*/
