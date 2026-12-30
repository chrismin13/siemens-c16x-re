// cam_flush_enable_mgr @ 0bcd7e  (452 bytes)

/* 10ms Q2 (task 0x2F 0d2932): manages cold-oil flush enable (0xFD42.8), PWM HW cutoff
   (PW2/PW3/CC10/CC11) & calls cam_flush_hook 0bd1e4 */

void cam_flush_enable_mgr(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  ushort uVar4;
  undefined2 uVar5;
  
  if (DAT_00f3ee < 9) {
    DAT_00f3ee = DAT_00f3ee + 1;
  }
  else {
    DAT_00f3ee = '\0';
    bVar3 = DAT_00e2d4;
    if ((c_cam_flush_oil_min < bVar3) && (bVar3 = v_ubatt, DAT_0f214e < bVar3)) {
      uVar1 = v_cam_flags_c;
      v_cam_flags_c = uVar1 | 2;
    }
    else {
      uVar1 = v_cam_flags_c;
      v_cam_flags_c = uVar1 & 0xfffd;
      uVar1 = DAT_00fdaa;
      if ((uVar1 & 0x1000) == 0) {
        uVar1 = v_cam_flags_b;
        v_cam_flags_b = uVar1 & 0xfbff;
        uVar1 = v_cam_flags_b;
        v_cam_flags_b = uVar1 & 0xfeff;
      }
      uVar1 = DAT_00fdaa;
      if ((uVar1 & 0x1000) == 0) {
        uVar1 = CCM2;
        CCM2 = uVar1 & 0xf0ff;
        uVar1 = CC10IC;
        CC10IC = uVar1 | 0xff;
        DAT_00f5ab = 1;
        uVar1 = PWMCON0;
        PWMCON0 = uVar1 & 0xbbbb;
        uVar1 = PWMCON1;
        PWMCON1 = uVar1 & 0xffbb;
        uVar1 = P7;
        P7 = uVar1 | 4;
        uVar1 = CCM2;
        CCM2 = uVar1 & 0xfff;
        uVar1 = CC11IC;
        CC11IC = uVar1 | 0xff;
        DAT_00f5b0 = 1;
        uVar1 = PWMCON0;
        PWMCON0 = uVar1 & 0x7777;
        uVar1 = PWMCON1;
        PWMCON1 = uVar1 & 0xff77;
        uVar1 = P7;
        P7 = uVar1 | 8;
      }
    }
  }
  uVar1 = v_cam_flags_c;
  if ((uVar1 & 2) == 0) {
    uVar5 = v_cam_flags_c;
    uVar1 = v_cam_flags_b;
    uVar4 = v_cam_flags_c;
    v_cam_flags_c = uVar4 & 0xfff7 | ((uVar1 & 0x100) >> 8) << 3;
  }
  else {
    uVar1 = v_cam_flush_start_cnt;
    if (uVar1 < 0x3ff) {
      v_cam_flush_start_cnt = uVar1 + 1;
    }
    uVar1 = v_cam_flush_elap_cnt;
    if (uVar1 < 0x7ff) {
      v_cam_flush_elap_cnt = uVar1 + 1;
    }
    if ((((DAT_0f2252 != '\0') && (uVar1 = DAT_00fdaa, (uVar1 & 0x1000) != 0)) &&
        (uVar1 = v_cam_flags_c, (uVar1 & 8) != 0)) &&
       ((uVar1 = v_cam_flags_b, (uVar1 & 0x100) == 0 && (sVar2 = v_cam_flush_1s_cnt, sVar2 == 0))))
    {
      uVar1 = v_cam_flags_c;
      v_cam_flags_c = uVar1 | 4;
    }
    uVar1 = v_cam_flush_1s_cnt;
    if (uVar1 < DAT_0f1ee2) {
      uVar1 = v_cam_flags_b;
      v_cam_flags_b = uVar1 & 0xfdff;
    }
    else {
      uVar1 = v_cam_flags_b;
      v_cam_flags_b = uVar1 | 0x200;
      v_cam_flush_1s_cnt = 0;
      uVar1 = v_cam_flags_c;
      v_cam_flags_c = uVar1 & 0xfffb;
    }
    uVar1 = v_cam_flags_b;
    uVar4 = v_cam_flags_c;
    v_cam_flags_c = uVar4 & 0xfff7 | ((uVar1 & 0x100) >> 8) << 3;
    uVar1 = DAT_00fdaa;
    if ((((((uVar1 & 0x1000) == 0) || (uVar1 = v_eng_state_flags, (uVar1 & 0x100) == 0)) ||
         ((uVar1 = v_cam_flush_elap_cnt, uVar1 < DAT_0f1e2a ||
          ((uVar1 = v_cam_flush_start_cnt, uVar1 < DAT_0f1e30 ||
           (bVar3 = v_cam_flush_cycle_cnt, DAT_0f18fe <= bVar3)))))) &&
        (((uVar1 = v_eng_state_flags, (uVar1 & 0x200) == 0 ||
          ((uVar1 = v_cam_flush_start_cnt, uVar1 < DAT_0f1e30 ||
           (bVar3 = v_cam_flush_cycle_cnt, DAT_0f1901 <= bVar3)))) &&
         (((uVar1 = v_eng_state_flags, (uVar1 & 0x2000) == 0 ||
           ((((bVar3 = v_vss_kmh, bVar3 <= DAT_0f21f2 || (bVar3 = v_rpm_u8, bVar3 <= DAT_0f1d02)) ||
             (DAT_0f1cf3 <= bVar3)) ||
            ((bVar3 = DAT_00e2d4, DAT_0f2024 <= bVar3 || (bVar3 = v_gear_mt, bVar3 < DAT_0f1a7f)))))
           ) || (bVar3 = v_cam_flush_cycle_cnt, DAT_0f18ff <= bVar3)))))) &&
       (((uVar1 = v_eng_state_flags, (uVar1 & 0x100) == 0 ||
         (uVar1 = DAT_00fdaa, (uVar1 & 0x1000) != 0)) ||
        ((uVar1 = v_cam_flush_elap_cnt, uVar1 < DAT_0f1e2a ||
         (bVar3 = v_cam_flush_cycle_cnt, DAT_0f1900 <= bVar3)))))) {
      uVar1 = v_cam_flags_b;
      v_cam_flags_b = uVar1 & 0xfeff;
    }
    else {
      uVar1 = v_cam_flags_b;
      v_cam_flags_b = uVar1 | 0x100;
    }
    uVar1 = v_cam_flags_b;
    if (((uVar1 & 0x100) == 0) &&
       (((uVar1 = v_eng_state_flags, (uVar1 & 0x100) == 0 ||
         (uVar1 = DAT_00fdaa, (uVar1 & 0x1000) != 0)) ||
        (uVar1 = v_cam_flush_elap_cnt, DAT_0f1e2a < uVar1)))) {
      uVar1 = v_cam_flags_b;
      v_cam_flags_b = uVar1 & 0xfbff;
      uVar1 = v_eng_state_flags;
      if (((uVar1 & 0x100) != 0) && (uVar1 = DAT_00fdaa, (uVar1 & 0x1000) == 0)) {
        uVar1 = CCM2;
        CCM2 = uVar1 & 0xf0ff;
        uVar1 = CC10IC;
        CC10IC = uVar1 | 0xff;
        DAT_00f5ab = 1;
        uVar1 = PWMCON0;
        PWMCON0 = uVar1 & 0xbbbb;
        uVar1 = PWMCON1;
        PWMCON1 = uVar1 & 0xffbb;
        uVar1 = P7;
        P7 = uVar1 | 4;
        uVar1 = CCM2;
        CCM2 = uVar1 & 0xfff;
        uVar1 = CC11IC;
        CC11IC = uVar1 | 0xff;
        DAT_00f5b0 = 1;
        uVar1 = PWMCON0;
        PWMCON0 = uVar1 & 0x7777;
        uVar1 = PWMCON1;
        PWMCON1 = uVar1 & 0xff77;
        uVar1 = P7;
        P7 = uVar1 | 8;
      }
    }
    else {
      uVar1 = v_cam_flags_b;
      v_cam_flags_b = uVar1 | 0x400;
    }
  }
  cam_flush_hook();
  return;
}


/* ---- disassembly ----
0bcd7e  movb RL4,0xf3ee
0bcd82  cmpb RL4,#0x9
0bcd86  jmpr cc_NC,0x0bcd90
0bcd88  addb RL4,#0x1
0bcd8a  movb 0xf3ee,RL4
0bcd8e  jmpr cc_UC,0x0bcde8
0bcd90  LAB_0bcd90: movb 0xf3ee,0xff1c
0bcd94  movb RL4,0xe2d4
0bcd98  cmpb RL4,0x2026
0bcd9c  jmpr cc_ULE,0x0bcdac
0bcd9e  movb RL5,0xe382
0bcda2  cmpb RL5,0x214e
0bcda6  jmpr cc_ULE,0x0bcdac
0bcda8  bset 0xfd44.0x1
0bcdaa  jmpr cc_UC,0x0bcde8
0bcdac  LAB_0bcdac: bclr 0xfd44.0x1
0bcdae  jb 0xfdaa.0xc,0x0bcdb6
0bcdb2  bclr 0xfd42.0xa
0bcdb4  bclr 0xfd42.0x8
0bcdb6  LAB_0bcdb6: jb 0xfdaa.0xc,0x0bcde8
0bcdba  bfldh 0xff56,#0xf,#0x0
0bcdbe  bfldl 0xff8c,#0x0,#0xff
0bcdc2  movb RL4,#0x1
0bcdc4  movb 0xf5ab,RL4
0bcdc8  and 0xff30,#0xbbbb
0bcdcc  and 0xff32,#0xffbb
0bcdd0  bset 0xffd0.0x2
0bcdd2  bfldh 0xff56,#0xf0,#0x0
0bcdd6  bfldl 0xff8e,#0x0,#0xff
0bcdda  movb 0xf5b0,RL4
0bcdde  and 0xff30,#0x7777
0bcde2  and 0xff32,#0xff77
0bcde6  bset 0xffd0.0x3
0bcde8  LAB_0bcde8: jb 0xfd44.0x1,0x0bcdf0
0bcdec  jmpa cc_UC,0x0bcf38
0bcdf0  LAB_0bcdf0: mov r4,0xcb76
0bcdf4  cmp r4,#0x3ff
0bcdf8  jmpr cc_NC,0x0bce00
0bcdfa  add r4,#0x1
0bcdfc  mov 0xcb76,r4
0bce00  LAB_0bce00: mov r4,0xcb7a
0bce04  cmp r4,#0x7ff
0bce08  jmpr cc_NC,0x0bce10
0bce0a  add r4,#0x1
0bce0c  mov 0xcb7a,r4
0bce10  LAB_0bce10: movb RL4,0x2252
0bce14  cmpb RL4,#0x0
0bce16  jmpr cc_EQ,0x0bce2e
0bce18  jnb 0xfdaa.0xc,0x0bce2e
0bce1c  jnb 0xfd44.0x3,0x0bce2e
0bce20  jb 0xfd42.0x8,0x0bce2e
0bce24  mov r4,0xcb78
0bce28  cmp r4,#0x0
0bce2a  jmpr cc_NE,0x0bce2e
0bce2c  bset 0xfd44.0x2
0bce2e  LAB_0bce2e: mov r4,0xcb78
0bce32  cmp r4,0x1ee2
0bce36  jmpr cc_C,0x0bce42
0bce38  bset 0xfd42.0x9
0bce3a  mov 0xcb78,0xff1c
0bce3e  bclr 0xfd44.0x2
0bce40  jmpr cc_UC,0x0bce44
0bce42  LAB_0bce42: bclr 0xfd42.0x9
0bce44  LAB_0bce44: bmov 0xfd44.0x3,0xfd42.0x8
0bce48  jnb 0xfdaa.0xc,0x0bce6e
0bce4c  jnb 0xfd30.0x8,0x0bce6e
0bce50  mov r4,0xcb7a
0bce54  cmp r4,0x1e2a
0bce58  jmpr cc_C,0x0bce6e
0bce5a  mov r5,0xcb76
0bce5e  cmp r5,0x1e30
0bce62  jmpr cc_C,0x0bce6e
0bce64  movb RL4,0xe1a0
0bce68  cmpb RL4,0x18fe
0bce6c  jmpr cc_C,0x0bcede
0bce6e  LAB_0bce6e: jnb 0xfd30.0x9,0x0bce86
0bce72  mov r4,0xcb76
0bce76  cmp r4,0x1e30
0bce7a  jmpr cc_C,0x0bce86
0bce7c  movb RL4,0xe1a0
0bce80  cmpb RL4,0x1901
0bce84  jmpr cc_C,0x0bcede
0bce86  LAB_0bce86: jnb 0xfd30.0xd,0x0bcec2
0bce8a  movb RL4,0xe39e
0bce8e  cmpb RL4,0x21f2
0bce92  jmpr cc_ULE,0x0bcec2
0bce94  movb RL5,0xe2c0
0bce98  cmpb RL5,0x1d02
0bce9c  jmpr cc_ULE,0x0bcec2
0bce9e  cmpb RL5,0x1cf3
0bcea2  jmpr cc_NC,0x0bcec2
0bcea4  movb RL3,0xe2d4
0bcea8  cmpb RL3,0x2024
0bceac  jmpr cc_NC,0x0bcec2
0bceae  movb RL2,0xe062
0bceb2  cmpb RL2,0x1a7f
0bceb6  jmpr cc_C,0x0bcec2
0bceb8  movb RL1,0xe1a0
0bcebc  cmpb RL1,0x18ff
0bcec0  jmpr cc_C,0x0bcede
0bcec2  LAB_0bcec2: jnb 0xfd30.0x8,0x0bcee2
0bcec6  jb 0xfdaa.0xc,0x0bcee2
0bceca  mov r4,0xcb7a
0bcece  cmp r4,0x1e2a
0bced2  jmpr cc_C,0x0bcee2
0bced4  movb RL4,0xe1a0
0bced8  cmpb RL4,0x1900
0bcedc  jmpr cc_NC,0x0bcee2
0bcede  LAB_0bcede: bset 0xfd42.0x8
0bcee0  jmpr cc_UC,0x0bcee4
0bcee2  LAB_0bcee2: bclr 0xfd42.0x8
0bcee4  LAB_0bcee4: jb 0xfd42.0x8,0x0bcefa
0bcee8  jnb 0xfd30.0x8,0x0bcefe
0bceec  jb 0xfdaa.0xc,0x0bcefe
0bcef0  mov r4,0xcb7a
0bcef4  cmp r4,0x1e2a
0bcef8  jmpr cc_UGT,0x0bcefe
0bcefa  LAB_0bcefa: bset 0xfd42.0xa
0bcefc  jmpr cc_UC,0x0bcf3c
0bcefe  LAB_0bcefe: bclr 0xfd42.0xa
0bcf00  jnb 0xfd30.0x8,0x0bcf3c
0bcf04  jb 0xfdaa.0xc,0x0bcf3c
0bcf08  bfldh 0xff56,#0xf,#0x0
0bcf0c  bfldl 0xff8c,#0x0,#0xff
0bcf10  movb RL4,#0x1
0bcf12  movb 0xf5ab,RL4
0bcf16  and 0xff30,#0xbbbb
0bcf1a  and 0xff32,#0xffbb
0bcf1e  bset 0xffd0.0x2
0bcf20  bfldh 0xff56,#0xf0,#0x0
0bcf24  bfldl 0xff8e,#0x0,#0xff
0bcf28  movb 0xf5b0,RL4
0bcf2c  and 0xff30,#0x7777
0bcf30  and 0xff32,#0xff77
0bcf34  bset 0xffd0.0x3
0bcf36  jmpr cc_UC,0x0bcf3c
0bcf38  LAB_0bcf38: bmov 0xfd44.0x3,0xfd42.0x8
0bcf3c  LAB_0bcf3c: calls 0x0bd1e4
0bcf40  rets
*/
