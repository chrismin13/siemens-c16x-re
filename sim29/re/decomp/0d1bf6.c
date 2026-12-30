// cru_state_machine @ 0d1bf6  (648 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* 40 ms (1/4 phase of 0d22ca) cruise state machine (0xE2F3: 0=OFF, 1=STANDBY, 2=ACTIVE,
   3=OVERRIDE): filters speed 0xD474 -> 0xE4A2, checks pedal 0xF3CC (0xF17B3/4), speed ratio 0xE49E,
   speed windows 38..201.6 km/h (0xF21EC..0xF21E4) */

void cru_state_machine(void)

{
  char cVar1;
  byte bVar2;
  short sVar3;
  undefined2 uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  
  cVar1 = v_cru_state;
  if (cVar1 == '\0') {
    uVar8 = v_mon_ped_flags2;
    if ((uVar8 & 0x800) != 0) {
      v_cru_state = 1;
      uVar8 = DAT_00fd6e;
      DAT_00fd6e = uVar8 & 0xfffd;
      uVar8 = DAT_00fd6e;
      DAT_00fd6e = uVar8 | 4;
    }
  }
  else if (cVar1 == '\x01') {
    uVar8 = v_mon_ped_flags2;
    if ((uVar8 & 0x800) == 0) {
      v_cru_state = 0;
      uVar8 = DAT_00fd6e;
      DAT_00fd6e = uVar8 & 0xfffb;
      uVar8 = DAT_00fd6e;
      DAT_00fd6e = uVar8 | 2;
    }
    else {
      uVar8 = DAT_00fd68;
      if ((uVar8 & 1) != 0) {
        v_cru_state = 2;
        uVar8 = DAT_00fd6e;
        DAT_00fd6e = uVar8 & 0xfffb;
        uVar8 = DAT_00fd6e;
        DAT_00fd6e = uVar8 | 8;
      }
    }
  }
  else if (cVar1 == '\x02') {
    uVar8 = v_mon_ped_flags2;
    if ((uVar8 & 0x800) == 0) {
      v_cru_state = 0;
      uVar8 = DAT_00fd6e;
      DAT_00fd6e = uVar8 & 0xfff7;
      uVar8 = DAT_00fd6e;
      DAT_00fd6e = uVar8 | 2;
    }
    else {
      uVar8 = DAT_00fd68;
      if ((uVar8 & 4) == 0) {
        uVar8 = DAT_00fd68;
        if ((uVar8 & 2) != 0) {
          v_cru_state = 3;
          uVar8 = DAT_00fd6e;
          DAT_00fd6e = uVar8 & 0xfff7;
          uVar8 = DAT_00fd6e;
          DAT_00fd6e = uVar8 | 0x10;
        }
      }
      else {
        v_cru_state = 1;
        uVar8 = DAT_00fd6e;
        DAT_00fd6e = uVar8 & 0xfff7;
        uVar8 = DAT_00fd6e;
        DAT_00fd6e = uVar8 | 4;
      }
    }
  }
  else if (cVar1 == '\x03') {
    uVar8 = v_mon_ped_flags2;
    if ((uVar8 & 0x800) == 0) {
      v_cru_state = 0;
      uVar8 = DAT_00fd6e;
      DAT_00fd6e = uVar8 & 0xffef;
      uVar8 = DAT_00fd6e;
      DAT_00fd6e = uVar8 | 2;
    }
    else {
      uVar8 = DAT_00fd68;
      if ((uVar8 & 4) == 0) {
        uVar8 = DAT_00fd68;
        if ((uVar8 & 2) == 0) {
          v_cru_state = 2;
          uVar8 = DAT_00fd6e;
          DAT_00fd6e = uVar8 & 0xffef;
          uVar8 = DAT_00fd6e;
          DAT_00fd6e = uVar8 | 8;
        }
      }
      else {
        v_cru_state = 1;
        uVar8 = DAT_00fd6e;
        DAT_00fd6e = uVar8 & 0xffef;
        uVar8 = DAT_00fd6e;
        DAT_00fd6e = uVar8 | 4;
      }
    }
  }
  else {
    v_cru_state = 0;
  }
  uVar8 = DAT_00fd6e;
  if (((uVar8 & 8) == 0) && (uVar8 = DAT_00fd6e, (uVar8 & 0x10) == 0)) {
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf;
  }
  else {
    uVar8 = PSW;
    PSW = uVar8 | 0x40;
  }
  uVar6 = DAT_00fd6e;
  uVar7 = PSW;
  uVar8 = DAT_00fd6e;
  DAT_00fd6e = uVar8 & 0xffdf | ((uVar7 & 0x40) >> 6) << 5;
  uVar4 = v_cru_vss_filt;
  uVar6 = DAT_00d474;
  uVar6 = lib_lerp_u16(uVar4,uVar6,DAT_0f1a12);
  v_cru_vss_filt = uVar6;
  if (DAT_0f17b3 < v_brk_diag_decel) {
    bVar2 = DAT_00e2f5;
    if (DAT_0f1dea < bVar2) {
      uVar8 = DAT_00fd6c;
      DAT_00fd6c = uVar8 | 0x8000;
      DAT_00e2f5 = 0;
    }
    else {
      uVar5 = DAT_00e2f5;
      uVar5 = lib_add_sat_u8(uVar5,1);
      DAT_00e2f5 = uVar5;
    }
  }
  else {
    uVar8 = DAT_00fd6c;
    DAT_00fd6c = uVar8 & 0x7fff;
    DAT_00e2f5 = 0;
  }
  if (v_brk_diag_decel < DAT_0f17b4) {
    bVar2 = DAT_00e2f4;
    if (DAT_0f1deb < bVar2) {
      uVar8 = DAT_00fd6e;
      DAT_00fd6e = uVar8 | 1;
      DAT_00e2f4 = 0;
    }
    else {
      uVar5 = DAT_00e2f4;
      uVar5 = lib_add_sat_u8(uVar5,1);
      DAT_00e2f4 = uVar5;
    }
  }
  else {
    uVar8 = DAT_00fd6e;
    DAT_00fd6e = uVar8 & 0xfffe;
    DAT_00e2f4 = 0;
  }
  sVar3 = v_cru_vss_target;
  if (sVar3 == 0) {
    DAT_00e49e = 0;
  }
  else {
    uVar8 = v_cru_vss_filt;
    uVar6 = lib_div_u32_u16_rnd_sat(uVar8 << 0xd,uVar8 >> 3,sVar3);
    DAT_00e49e = uVar6;
  }
  uVar8 = DAT_00fd6e;
  if (((uVar8 & 0x20) == 0) ||
     (((uVar8 = DAT_00e49e, uVar8 <= DAT_0f21f6 && (DAT_0f21f8 <= uVar8)) || (DAT_0f22d5 == '\0'))))
  {
    uVar8 = DAT_00fd6c;
    DAT_00fd6c = uVar8 & 0xfbff;
    DAT_00e4a4 = 0;
  }
  else {
    uVar8 = DAT_00e4a4;
    if (DAT_0f1f18 < uVar8) {
      uVar8 = DAT_00fd6c;
      DAT_00fd6c = uVar8 | 0x400;
      DAT_00e4a4 = 0;
    }
    else {
      uVar6 = DAT_00e4a4;
      uVar8 = lib_add_sat_u8(uVar6,1);
      DAT_00e4a4 = uVar8 & 0xff;
    }
  }
  uVar8 = DAT_00fd6e;
  if ((uVar8 & 0x20) == 0) {
LAB_0d1dd8:
    uVar8 = DAT_00fd6c;
    DAT_00fd6c = uVar8 & 0xfdff;
    DAT_00e4a6 = 0;
  }
  else {
    uVar6 = v_cru_vss_target;
    uVar7 = lib_add_u16_s16_sat_u16(uVar6,DAT_0f21d2);
    uVar8 = v_cru_vss_filt;
    if ((uVar8 <= uVar7) || (c_cru_ovr_err_en == '\0')) goto LAB_0d1dd8;
    uVar8 = DAT_00e4a6;
    if (DAT_0f1f14 < uVar8) {
      uVar8 = DAT_00fd6c;
      DAT_00fd6c = uVar8 | 0x200;
      DAT_00e4a6 = 0;
    }
    else {
      uVar6 = DAT_00e4a6;
      uVar8 = lib_add_sat_u8(uVar6,1);
      DAT_00e4a6 = uVar8 & 0xff;
    }
  }
  uVar8 = v_cru_vss_filt;
  if ((c_cru_vss_min < uVar8) && (uVar8 = v_cru_vss_filt, uVar8 < c_cru_vss_max)) {
    uVar8 = PSW;
    PSW = uVar8 | 0x40;
  }
  else {
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf;
  }
  uVar7 = PSW;
  uVar8 = DAT_00fd6c;
  DAT_00fd6c = uVar8 & 0xf7ff | ((uVar7 & 0x40) >> 6) << 0xb;
  uVar8 = v_cru_vss_filt;
  if ((c_cru_set_vss_min < uVar8) && (uVar8 = v_cru_vss_filt, uVar8 < c_cru_set_vss_max)) {
    uVar8 = PSW;
    PSW = uVar8 | 0x40;
  }
  else {
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf;
  }
  uVar7 = PSW;
  uVar8 = DAT_00fd6c;
  DAT_00fd6c = uVar8 & 0xefff | ((uVar7 & 0x40) >> 6) << 0xc;
  uVar8 = v_cru_vss_filt;
  if ((DAT_0f21fc < uVar8) && (uVar8 = v_cru_vss_filt, uVar8 < _DAT_0f21fa)) {
    uVar8 = PSW;
    PSW = uVar8 | 0x40;
  }
  else {
    uVar8 = PSW;
    PSW = uVar8 & 0xffbf;
  }
  uVar6 = DAT_00fd6c;
  uVar7 = PSW;
  uVar8 = DAT_00fd6c;
  DAT_00fd6c = uVar8 & 0xdfff | ((uVar7 & 0x40) >> 6) << 0xd;
  uVar8 = DAT_00fd6e;
  if (((uVar8 & 0x20) != 0) && (uVar8 = DAT_00fd6e, (uVar8 & 0x40) == 0)) {
    uVar6 = DAT_00d250;
    DAT_00e4a0 = uVar6;
  }
  uVar8 = DAT_00fd6e;
  if ((uVar8 & 0x20) != 0) {
    uVar6 = DAT_00e4a0;
    uVar9 = lib_mul_u16_u8_shr8(uVar6,DAT_0f1a14);
    uVar8 = DAT_00d250;
    uVar7 = DAT_00d250;
    if ((uVar9 != uVar7 && uVar8 <= uVar9) && (c_cru_und_err_en != '\0')) {
      uVar8 = DAT_00fd6c;
      DAT_00fd6c = uVar8 | 0x4000;
      goto LAB_0d1e78;
    }
  }
  uVar8 = DAT_00fd6c;
  DAT_00fd6c = uVar8 & 0xbfff;
LAB_0d1e78:
  uVar6 = DAT_00fd6e;
  uVar8 = DAT_00fd6e;
  uVar7 = DAT_00fd6e;
  DAT_00fd6e = uVar7 & 0xffbf | ((uVar8 & 0x20) >> 5) << 6;
  return;
}


/* ---- disassembly ----
0d1bf6  movb RL4,0xe2f3
0d1bfa  cmpb RL4,#0x0
0d1bfc  jmpr cc_EQ,0x0d1c0c
0d1bfe  cmpb RL4,#0x1
0d1c00  jmpr cc_EQ,0x0d1c1c
0d1c02  cmpb RL4,#0x2
0d1c04  jmpr cc_EQ,0x0d1c3a
0d1c06  cmpb RL4,#0x3
0d1c08  jmpr cc_EQ,0x0d1c68
0d1c0a  jmpr cc_UC,0x0d1c96
0d1c0c  LAB_0d1c0c: jnb 0xfd66.0xb,0x0d1c9a
0d1c10  movb RL4,#0x1
0d1c12  movb 0xe2f3,RL4
0d1c16  bclr 0xfd6e.0x1
0d1c18  bset 0xfd6e.0x2
0d1c1a  jmpr cc_UC,0x0d1c9a
0d1c1c  LAB_0d1c1c: jnb 0xfd66.0xb,0x0d1c30
0d1c20  jnb 0xfd68.0x0,0x0d1c9a
0d1c24  movb RL4,#0x2
0d1c26  movb 0xe2f3,RL4
0d1c2a  bclr 0xfd6e.0x2
0d1c2c  bset 0xfd6e.0x3
0d1c2e  jmpr cc_UC,0x0d1c9a
0d1c30  LAB_0d1c30: movb 0xe2f3,0xff1c
0d1c34  bclr 0xfd6e.0x2
0d1c36  bset 0xfd6e.0x1
0d1c38  jmpr cc_UC,0x0d1c9a
0d1c3a  LAB_0d1c3a: jnb 0xfd66.0xb,0x0d1c5e
0d1c3e  jnb 0xfd68.0x2,0x0d1c4e
0d1c42  movb RL4,#0x1
0d1c44  movb 0xe2f3,RL4
0d1c48  bclr 0xfd6e.0x3
0d1c4a  bset 0xfd6e.0x2
0d1c4c  jmpr cc_UC,0x0d1c9a
0d1c4e  LAB_0d1c4e: jnb 0xfd68.0x1,0x0d1c9a
0d1c52  movb RL4,#0x3
0d1c54  movb 0xe2f3,RL4
0d1c58  bclr 0xfd6e.0x3
0d1c5a  bset 0xfd6e.0x4
0d1c5c  jmpr cc_UC,0x0d1c9a
0d1c5e  LAB_0d1c5e: movb 0xe2f3,0xff1c
0d1c62  bclr 0xfd6e.0x3
0d1c64  bset 0xfd6e.0x1
0d1c66  jmpr cc_UC,0x0d1c9a
0d1c68  LAB_0d1c68: jnb 0xfd66.0xb,0x0d1c8c
0d1c6c  jnb 0xfd68.0x2,0x0d1c7c
0d1c70  movb RL4,#0x1
0d1c72  movb 0xe2f3,RL4
0d1c76  bclr 0xfd6e.0x4
0d1c78  bset 0xfd6e.0x2
0d1c7a  jmpr cc_UC,0x0d1c9a
0d1c7c  LAB_0d1c7c: jb 0xfd68.0x1,0x0d1c9a
0d1c80  movb RL4,#0x2
0d1c82  movb 0xe2f3,RL4
0d1c86  bclr 0xfd6e.0x4
0d1c88  bset 0xfd6e.0x3
0d1c8a  jmpr cc_UC,0x0d1c9a
0d1c8c  LAB_0d1c8c: movb 0xe2f3,0xff1c
0d1c90  bclr 0xfd6e.0x4
0d1c92  bset 0xfd6e.0x1
0d1c94  jmpr cc_UC,0x0d1c9a
0d1c96  LAB_0d1c96: movb 0xe2f3,0xff1c
0d1c9a  LAB_0d1c9a: jb 0xfd6e.0x3,0x0d1ca6
0d1c9e  jmpr cc_UC,0x0d1ca0
0d1ca0  LAB_0d1ca0: jb 0xfd6e.0x4,0x0d1ca6
0d1ca4  jmpr cc_UC,0x0d1caa
0d1ca6  LAB_0d1ca6: bset 0xff10.0x6
0d1ca8  jmpr cc_UC,0x0d1cac
0d1caa  LAB_0d1caa: bclr 0xff10.0x6
0d1cac  LAB_0d1cac: bmov 0xfd6e.0x5,0xff10.0x6
0d1cb0  mov r12,0xe4a2
0d1cb4  mov r13,0xd474
0d1cb8  mov r14,0x1a12
0d1cbc  calls 0x098580
0d1cc0  mov 0xe4a2,r4
0d1cc4  movb RL4,0xf3cc
0d1cc8  cmpb RL4,0x17b3
0d1ccc  jmpr cc_ULE,0x0d1cf0
0d1cce  movb RL5,0xe2f5
0d1cd2  cmpb RL5,0x1dea
0d1cd6  jmpr cc_ULE,0x0d1ce0
0d1cd8  bset 0xfd6c.0xf
0d1cda  movb 0xe2f5,0xff1c
0d1cde  jmpr cc_UC,0x0d1cf6
0d1ce0  LAB_0d1ce0: movbz r12,0xe2f5
0d1ce4  mov r13,#0x1
0d1ce6  calls 0x09853e
0d1cea  movb 0xe2f5,RL4
0d1cee  jmpr cc_UC,0x0d1cf6
0d1cf0  LAB_0d1cf0: bclr 0xfd6c.0xf
0d1cf2  movb 0xe2f5,0xff1c
0d1cf6  LAB_0d1cf6: movb RL4,0xf3cc
0d1cfa  cmpb RL4,0x17b4
0d1cfe  jmpr cc_NC,0x0d1d22
0d1d00  movb RL5,0xe2f4
0d1d04  cmpb RL5,0x1deb
0d1d08  jmpr cc_ULE,0x0d1d12
0d1d0a  bset 0xfd6e.0x0
0d1d0c  movb 0xe2f4,0xff1c
0d1d10  jmpr cc_UC,0x0d1d28
0d1d12  LAB_0d1d12: movbz r12,0xe2f4
0d1d16  mov r13,#0x1
0d1d18  calls 0x09853e
0d1d1c  movb 0xe2f4,RL4
0d1d20  jmpr cc_UC,0x0d1d28
0d1d22  LAB_0d1d22: bclr 0xfd6e.0x0
0d1d24  movb 0xe2f4,0xff1c
0d1d28  LAB_0d1d28: mov r4,0xe492
0d1d2c  cmp r4,#0x0
0d1d2e  jmpr cc_EQ,0x0d1d4c
0d1d30  mov r12,0xe4a2
0d1d34  mov r13,#0x0
0d1d36  mov r5,r12
0d1d38  shl r12,#0xd
0d1d3a  shl r13,#0xd
0d1d3c  shr r5,#0x3
0d1d3e  or r13,r5
0d1d40  mov r14,r4
0d1d42  calls 0x09888e
0d1d46  mov 0xe49e,r4
0d1d4a  jmpr cc_UC,0x0d1d50
0d1d4c  LAB_0d1d4c: mov 0xe49e,0xff1c
0d1d50  LAB_0d1d50: jnb 0xfd6e.0x5,0x0d1d90
0d1d54  mov r4,0xe49e
0d1d58  cmp r4,0x21f6
0d1d5c  jmpr cc_UGT,0x0d1d64
0d1d5e  cmp r4,0x21f8
0d1d62  jmpr cc_NC,0x0d1d90
0d1d64  LAB_0d1d64: movb RL4,0x22d5
0d1d68  cmpb RL4,#0x0
0d1d6a  jmpr cc_EQ,0x0d1d90
0d1d6c  mov r4,0xe4a4
0d1d70  cmp r4,0x1f18
0d1d74  jmpr cc_ULE,0x0d1d7e
0d1d76  bset 0xfd6c.0xa
0d1d78  mov 0xe4a4,0xff1c
0d1d7c  jmpr cc_UC,0x0d1d96
0d1d7e  LAB_0d1d7e: mov r12,0xe4a4
0d1d82  mov r13,#0x1
0d1d84  calls 0x09853e
0d1d88  movbz r4,RL4
0d1d8a  mov 0xe4a4,r4
0d1d8e  jmpr cc_UC,0x0d1d96
0d1d90  LAB_0d1d90: bclr 0xfd6c.0xa
0d1d92  mov 0xe4a4,0xff1c
0d1d96  LAB_0d1d96: jnb 0xfd6e.0x5,0x0d1dd8
0d1d9a  mov r12,0xe492
0d1d9e  mov r13,0x21d2
0d1da2  calls 0x0984de
0d1da6  cmp r4,0xe4a2
0d1daa  jmpr cc_NC,0x0d1dd8
0d1dac  movb RL4,0x22d3
0d1db0  cmpb RL4,#0x0
0d1db2  jmpr cc_EQ,0x0d1dd8
0d1db4  mov r4,0xe4a6
0d1db8  cmp r4,0x1f14
0d1dbc  jmpr cc_ULE,0x0d1dc6
0d1dbe  bset 0xfd6c.0x9
0d1dc0  mov 0xe4a6,0xff1c
0d1dc4  jmpr cc_UC,0x0d1dde
0d1dc6  LAB_0d1dc6: mov r12,0xe4a6
0d1dca  mov r13,#0x1
0d1dcc  calls 0x09853e
0d1dd0  movbz r4,RL4
0d1dd2  mov 0xe4a6,r4
0d1dd6  jmpr cc_UC,0x0d1dde
0d1dd8  LAB_0d1dd8: bclr 0xfd6c.0x9
0d1dda  mov 0xe4a6,0xff1c
0d1dde  LAB_0d1dde: mov r4,0xe4a2
0d1de2  cmp r4,0x21ec
0d1de6  jmpr cc_ULE,0x0d1dfa
0d1de8  jmpr cc_UC,0x0d1dea
0d1dea  LAB_0d1dea: mov r4,0xe4a2
0d1dee  cmp r4,0x21e4
0d1df2  jmpr cc_NC,0x0d1dfa
0d1df4  jmpr cc_UC,0x0d1df6
0d1df6  LAB_0d1df6: bset 0xff10.0x6
0d1df8  jmpr cc_UC,0x0d1dfc
0d1dfa  LAB_0d1dfa: bclr 0xff10.0x6
0d1dfc  LAB_0d1dfc: bmov 0xfd6c.0xb,0xff10.0x6
0d1e00  mov r4,0xe4a2
0d1e04  cmp r4,0x2204
0d1e08  jmpr cc_ULE,0x0d1e1c
0d1e0a  jmpr cc_UC,0x0d1e0c
0d1e0c  LAB_0d1e0c: mov r4,0xe4a2
0d1e10  cmp r4,0x2202
0d1e14  jmpr cc_NC,0x0d1e1c
0d1e16  jmpr cc_UC,0x0d1e18
0d1e18  LAB_0d1e18: bset 0xff10.0x6
0d1e1a  jmpr cc_UC,0x0d1e1e
0d1e1c  LAB_0d1e1c: bclr 0xff10.0x6
0d1e1e  LAB_0d1e1e: bmov 0xfd6c.0xc,0xff10.0x6
0d1e22  mov r4,0xe4a2
0d1e26  cmp r4,0x21fc
0d1e2a  jmpr cc_ULE,0x0d1e3e
0d1e2c  jmpr cc_UC,0x0d1e2e
0d1e2e  LAB_0d1e2e: mov r4,0xe4a2
0d1e32  cmp r4,0x21fa
0d1e36  jmpr cc_NC,0x0d1e3e
0d1e38  jmpr cc_UC,0x0d1e3a
0d1e3a  LAB_0d1e3a: bset 0xff10.0x6
0d1e3c  jmpr cc_UC,0x0d1e40
0d1e3e  LAB_0d1e3e: bclr 0xff10.0x6
0d1e40  LAB_0d1e40: bmov 0xfd6c.0xd,0xff10.0x6
0d1e44  jnb 0xfd6e.0x5,0x0d1e54
0d1e48  jb 0xfd6e.0x6,0x0d1e54
0d1e4c  mov r4,0xd250
0d1e50  mov 0xe4a0,r4
0d1e54  LAB_0d1e54: jnb 0xfd6e.0x5,0x0d1e76
0d1e58  mov r12,0xe4a0
0d1e5c  movbz r13,0x1a14
0d1e60  calls 0x098bee
0d1e64  cmp r4,0xd250
0d1e68  jmpr cc_ULE,0x0d1e76
0d1e6a  movb RL4,0x22d4
0d1e6e  cmpb RL4,#0x0
0d1e70  jmpr cc_EQ,0x0d1e76
0d1e72  bset 0xfd6c.0xe
0d1e74  jmpr cc_UC,0x0d1e78
0d1e76  LAB_0d1e76: bclr 0xfd6c.0xe
0d1e78  LAB_0d1e78: bmov 0xfd6e.0x6,0xfd6e.0x5
0d1e7c  rets
*/
