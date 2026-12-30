// lam_htr2_task_10ms @ 0c6fe4  (148 bytes)

/* 10 ms (0d2940): runs 1 s divider (0xE251) for 0c7078 + 0c7110 (heater 2 state machine) and calls
   0c745a (heater 2 PWM duty) */

void lam_htr2_task_10ms(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  ushort uVar4;
  short sVar5;
  
  uVar4 = v_obd_dc_mil_flags;
  if (((uVar4 & 1) != 0) && (uVar4 = v_lam_flags_b, (uVar4 & 0x40) == 0)) {
    uVar4 = v_lam_flags_b;
    v_lam_flags_b = uVar4 | 0x40;
    uVar4 = v_lam_flags_b;
    v_lam_flags_b = uVar4 & 0xffdf;
    DAT_00cf5c = 0;
    uVar2 = v_ect_at_start;
    uVar3 = v_iat_at_start;
    sVar5 = lib_map2d_u16_x8y8(0x73de,uVar2,uVar3);
    DAT_00cf5a = sVar5 + -0x8000;
  }
  cVar1 = DAT_00e252;
  if (cVar1 != '\0') {
    cVar1 = DAT_00e252;
    DAT_00e252 = cVar1 + -1;
    cVar1 = DAT_00e251;
    if (cVar1 == '\0') {
      lam_htr2_enable_check();
      uVar4 = DAT_00fdaa;
      if (((uVar4 & 0x1000) != 0) || (uVar4 = v_eng_state_flags, (uVar4 & 0x8000) != 0)) {
        lam_htr2_ctrl_1s();
      }
      DAT_00e251 = 100;
    }
    else {
      cVar1 = DAT_00e251;
      DAT_00e251 = cVar1 + -1;
    }
    uVar4 = DAT_00fdaa;
    if (((uVar4 & 0x1000) != 0) || (uVar4 = v_eng_state_flags, (uVar4 & 0x8000) != 0)) {
      lam_htr2_duty_calc();
    }
    return;
  }
  cVar1 = DAT_00e251;
  if (cVar1 == '\0') {
    lam_htr2_enable_check();
    uVar4 = DAT_00fdaa;
    if (((uVar4 & 0x1000) != 0) || (uVar4 = v_eng_state_flags, (uVar4 & 0x8000) != 0)) {
      lam_htr2_ctrl_1s();
      lam_htr2_duty_calc();
    }
    DAT_00e251 = 100;
    return;
  }
  cVar1 = DAT_00e251;
  DAT_00e251 = cVar1 + -1;
  return;
}


/* ---- disassembly ----
0c6fe4  jnb 0xfd36.0x0,0x0c700c
0c6fe8  jb 0xfd4c.0x6,0x0c700c
0c6fec  bset 0xfd4c.0x6
0c6fee  bclr 0xfd4c.0x5
0c6ff0  movb 0xcf5c,0xff1c
0c6ff4  mov r12,#0x73de
0c6ff8  movbz r13,0xe310
0c6ffc  movbz r14,0xe313
0c7000  calls 0x097e3e
0c7004  add r4,#0x8000
0c7008  mov 0xcf5a,r4
0c700c  LAB_0c700c: movb RL4,0xe252
0c7010  cmpb RL4,#0x0
0c7012  jmpr cc_NE,0x0c7040
0c7014  movb RL5,0xe251
0c7018  cmpb RL5,#0x0
0c701a  jmpr cc_NE,0x0c703a
0c701c  calls 0x0c7078
0c7020  jb 0xfdaa.0xc,0x0c7028
0c7024  jnb 0xfd30.0xf,0x0c7030
0c7028  LAB_0c7028: calls 0x0c7110
0c702c  calls 0x0c745a
0c7030  LAB_0c7030: movb RL4,#0x64
0c7034  movb 0xe251,RL4
0c7038  rets
0c703a  LAB_0c703a: addb 0xe251,0xff1e
0c703e  rets
0c7040  LAB_0c7040: addb 0xe252,0xff1e
0c7044  movb RL4,0xe251
0c7048  cmpb RL4,#0x0
0c704a  jmpr cc_NE,0x0c7066
0c704c  calls 0x0c7078
0c7050  jb 0xfdaa.0xc,0x0c7058
0c7054  jnb 0xfd30.0xf,0x0c705c
0c7058  LAB_0c7058: calls 0x0c7110
0c705c  LAB_0c705c: movb RL4,#0x64
0c7060  movb 0xe251,RL4
0c7064  jmpr cc_UC,0x0c706a
0c7066  LAB_0c7066: addb 0xe251,0xff1e
0c706a  LAB_0c706a: jb 0xfdaa.0xc,0x0c7072
0c706e  jnb 0xfd30.0xf,0x0c7076
0c7072  LAB_0c7072: calls 0x0c745a
0c7076  LAB_0c7076: rets
*/
