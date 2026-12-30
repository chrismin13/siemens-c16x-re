// sens_ect_model_100ms @ 0d37de  (332 bytes)

/* 100 ms (0d2992) substitute ECT thermal model state machine (0xE314: 2=run warmup, 3/4/5=idle
   dwell, 6/7=overrun cooldown, 8=warmed): calls 0d33e6(1/0) with timers 0xF1EF6/8/A */

void sens_ect_model_100ms(void)

{
  short sVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  uVar3 = v_obd_lam_psp_flags;
  if (((((uVar3 & 0x4000) == 0) && (uVar3 = v_eng_state_flags, (uVar3 & 0x2000) == 0)) &&
      (uVar3 = v_eng_state_flags, (uVar3 & 0x200) == 0)) &&
     (uVar3 = v_eng_state_flags, (uVar3 & 0x100) == 0)) {
    uVar4 = DAT_00d290;
    uVar4 = lib_add_sat_u16(uVar4,1);
    DAT_00d290 = uVar4;
  }
  uVar2 = v_ect_model_state;
  switch(uVar2) {
  case 2:
    sens_ect_model_step(1);
    uVar3 = DAT_00fd74;
    if ((uVar3 & 0x10) == 0) {
      uVar3 = v_eng_state_flags;
      if ((uVar3 & 0x2000) != 0) {
        v_ect_model_state = 6;
        DAT_00d292 = DAT_0f1efa;
        uVar3 = DAT_00fd74;
        DAT_00fd74 = uVar3 & 0xfff7;
      }
      uVar3 = v_eng_state_flags;
      if ((uVar3 & 0x400) != 0) {
        v_ect_model_state = 3;
        DAT_00d292 = DAT_0f1ef6;
        uVar3 = DAT_00fd74;
        DAT_00fd74 = uVar3 & 0xfff7;
        return;
      }
    }
    else {
      v_ect_model_state = 8;
    }
    break;
  case 3:
    sens_ect_model_step(1);
    sVar1 = DAT_00d292;
    if (sVar1 == 0) {
      uVar3 = DAT_00fd74;
      DAT_00fd74 = uVar3 | 8;
    }
    else {
      DAT_00d292 = sVar1 + -1;
    }
    uVar3 = DAT_00fd74;
    if ((uVar3 & 8) != 0) {
      v_ect_model_state = 4;
      DAT_00d292 = DAT_0f1ef8;
      uVar3 = DAT_00fd74;
      DAT_00fd74 = uVar3 & 0xfff7;
    }
    uVar3 = DAT_00fd74;
    if ((uVar3 & 0x10) != 0) {
      v_ect_model_state = 8;
      return;
    }
    uVar3 = v_eng_state_flags;
    if ((uVar3 & 0x400) == 0) {
      v_ect_model_state = 2;
      uVar3 = DAT_00fd74;
      DAT_00fd74 = uVar3 & 0xfff7;
      return;
    }
    break;
  case 4:
    sVar1 = DAT_00d292;
    if (sVar1 == 0) {
      uVar3 = DAT_00fd74;
      DAT_00fd74 = uVar3 | 8;
    }
    else {
      DAT_00d292 = sVar1 + -1;
    }
    uVar3 = v_eng_state_flags;
    if ((uVar3 & 0x400) == 0) {
      v_ect_model_state = 2;
      return;
    }
    uVar3 = DAT_00fd74;
    if ((uVar3 & 8) != 0) {
      v_ect_model_state = 5;
      uVar3 = DAT_00fd74;
      DAT_00fd74 = uVar3 & 0xfff7;
      return;
    }
    break;
  case 5:
    sens_ect_model_step(1);
    uVar3 = v_eng_state_flags;
    if ((uVar3 & 0x400) == 0) {
      v_ect_model_state = 2;
      uVar3 = DAT_00fd74;
      DAT_00fd74 = uVar3 & 0xfff7;
      return;
    }
    break;
  case 6:
    sVar1 = DAT_00d292;
    if (sVar1 == 0) {
      uVar3 = DAT_00fd74;
      DAT_00fd74 = uVar3 | 8;
    }
    else {
      DAT_00d292 = sVar1 + -1;
    }
    uVar3 = v_eng_state_flags;
    if ((uVar3 & 0x2000) == 0) {
      v_ect_model_state = 2;
      uVar3 = DAT_00fd74;
      DAT_00fd74 = uVar3 & 0xfff7;
    }
    uVar3 = DAT_00fd74;
    if ((uVar3 & 8) != 0) {
      v_ect_model_state = 7;
      uVar3 = DAT_00fd74;
      DAT_00fd74 = uVar3 & 0xfff7;
      return;
    }
    break;
  case 7:
    sens_ect_model_step(0);
    uVar3 = v_eng_state_flags;
    if ((uVar3 & 0x2000) == 0) {
      v_ect_model_state = 2;
      uVar3 = DAT_00fd74;
      DAT_00fd74 = uVar3 & 0xfff7;
    }
    uVar3 = DAT_00fd74;
    if ((uVar3 & 8) != 0) {
      v_ect_model_state = 7;
      uVar3 = DAT_00fd74;
      DAT_00fd74 = uVar3 & 0xfff7;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0d37de  jb 0xfd5e.0xe,0x0d37fc
0d37e2  jb 0xfd30.0xd,0x0d37fc
0d37e6  jb 0xfd30.0x9,0x0d37fc
0d37ea  jb 0xfd30.0x8,0x0d37fc
0d37ee  mov r12,0xd290
0d37f2  mov r13,#0x1
0d37f4  calls 0x09854e
0d37f8  mov 0xd290,r4
0d37fc  LAB_0d37fc: movb RL4,0xe314
0d3800  subb RL4,#0x2
0d3802  cmpb RL4,#0x5
0d3804  jmpa cc_UGT,0x0d3928
0d3808  movbz r4,RL4
0d380a  shl r4,#0x1
0d380c  add r4,#0x78c6
0d3810  mov r4,[r4]
0d3812  switchD: jmpi cc_UC,[r4]
0d3814  caseD_2: mov r12,#0x1
0d3816  calla cc_UC,0x0d33e6
0d381a  jnb 0xfd74.0x4,0x0d3822
0d381e  jmpa cc_UC,0x0d3922
0d3822  LAB_0d3822: jnb 0xfd30.0xd,0x0d3836
0d3826  movb RL4,#0x6
0d3828  movb 0xe314,RL4
0d382c  mov r4,0x1efa
0d3830  mov 0xd292,r4
0d3834  bclr 0xfd74.0x3
0d3836  LAB_0d3836: jb 0xfd30.0xa,0x0d383e
0d383a  jmpa cc_UC,0x0d3928
0d383e  LAB_0d383e: movb RL4,#0x3
0d3840  movb 0xe314,RL4
0d3844  mov r4,0x1ef6
0d3848  mov 0xd292,r4
0d384c  bclr 0xfd74.0x3
0d384e  rets
0d3850  caseD_3: mov r12,#0x1
0d3852  calla cc_UC,0x0d33e6
0d3856  mov r4,0xd292
0d385a  cmp r4,#0x0
0d385c  jmpr cc_EQ,0x0d3866
0d385e  sub r4,#0x1
0d3860  mov 0xd292,r4
0d3864  jmpr cc_UC,0x0d3868
0d3866  LAB_0d3866: bset 0xfd74.0x3
0d3868  LAB_0d3868: jnb 0xfd74.0x3,0x0d387c
0d386c  movb RL4,#0x4
0d386e  movb 0xe314,RL4
0d3872  mov r4,0x1ef8
0d3876  mov 0xd292,r4
0d387a  bclr 0xfd74.0x3
0d387c  LAB_0d387c: jnb 0xfd74.0x4,0x0d3888
0d3880  movb RL4,#0x8
0d3882  movb 0xe314,RL4
0d3886  rets
0d3888  LAB_0d3888: jb 0xfd30.0xa,0x0d3928
0d388c  movb RL4,#0x2
0d388e  movb 0xe314,RL4
0d3892  bclr 0xfd74.0x3
0d3894  rets
0d3896  caseD_4: mov r4,0xd292
0d389a  cmp r4,#0x0
0d389c  jmpr cc_EQ,0x0d38a6
0d389e  sub r4,#0x1
0d38a0  mov 0xd292,r4
0d38a4  jmpr cc_UC,0x0d38a8
0d38a6  LAB_0d38a6: bset 0xfd74.0x3
0d38a8  LAB_0d38a8: jb 0xfd30.0xa,0x0d38b4
0d38ac  movb RL4,#0x2
0d38ae  movb 0xe314,RL4
0d38b2  rets
0d38b4  LAB_0d38b4: jnb 0xfd74.0x3,0x0d3928
0d38b8  movb RL4,#0x5
0d38ba  movb 0xe314,RL4
0d38be  bclr 0xfd74.0x3
0d38c0  rets
0d38c2  caseD_5: mov r12,#0x1
0d38c4  calla cc_UC,0x0d33e6
0d38c8  jb 0xfd30.0xa,0x0d3928
0d38cc  movb RL4,#0x2
0d38ce  movb 0xe314,RL4
0d38d2  bclr 0xfd74.0x3
0d38d4  rets
0d38d6  caseD_6: mov r4,0xd292
0d38da  cmp r4,#0x0
0d38dc  jmpr cc_EQ,0x0d38e6
0d38de  sub r4,#0x1
0d38e0  mov 0xd292,r4
0d38e4  jmpr cc_UC,0x0d38e8
0d38e6  LAB_0d38e6: bset 0xfd74.0x3
0d38e8  LAB_0d38e8: jb 0xfd30.0xd,0x0d38f4
0d38ec  movb RL4,#0x2
0d38ee  movb 0xe314,RL4
0d38f2  bclr 0xfd74.0x3
0d38f4  LAB_0d38f4: jnb 0xfd74.0x3,0x0d3928
0d38f8  movb RL4,#0x7
0d38fa  movb 0xe314,RL4
0d38fe  bclr 0xfd74.0x3
0d3900  rets
0d3902  caseD_7: mov r12,#0x0
0d3904  calla cc_UC,0x0d33e6
0d3908  jb 0xfd30.0xd,0x0d3914
0d390c  movb RL4,#0x2
0d390e  movb 0xe314,RL4
0d3912  bclr 0xfd74.0x3
0d3914  LAB_0d3914: jnb 0xfd74.0x3,0x0d3928
0d3918  movb RL4,#0x7
0d391a  movb 0xe314,RL4
0d391e  bclr 0xfd74.0x3
0d3920  rets
0d3922  LAB_0d3922: movb RL4,#0x8
0d3924  movb 0xe314,RL4
0d3928  default: rets
*/
