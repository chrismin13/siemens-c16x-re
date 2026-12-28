// sens_fuel_level @ 0b7a94  (352 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Petrol level every 100 ms (task 0x2D). On this car (cal 0x7048B = 1) the level comes over CAN
   (0xC78D) and goes through the curve at 0x71AA0 (calibration, not 0x91AA0) to 0xD33E, then a slow
   filter (cal 0x705CE = 256/65536) to 0xD340. With no valid CAN level or with fault 0x12 (0xFDA0.2)
   it uses cal 0x705D4 (0b7afe). Sloshing 0xFD46.15 when the two differ by more than curve 0x912C8
   (0b7bb0). Low fuel 0xFD5E.15 below cal 0x705D0 when the level fault's symptom flag allows it
   (0b7bca). 0xD33A and 0xD33C hold a level voltage 0xCEDA; its curve 0x912D0 is used only with cal
   0x7048B = 0. On LPG this stays the petrol tank */

void sens_fuel_level(void)

{
  ushort uVar1;
  ushort uVar2;
  
  v_fuel_level_raw2 = (ushort)DAT_00ceda << 1;
  v_fuel_lvl_adc_q7 = (ushort)DAT_00ceda << 7;
  if ((DAT_00ceda >> 1 < c_fuel_lvl_min) || (c_fuel_lvl_max < DAT_00ceda >> 1)) {
    DAT_00fd48 = DAT_00fd48 & 0xfffe;
  }
  else {
    DAT_00fd48 = DAT_00fd48 | 1;
  }
  if ((v_pwr_flags & 0x800) == 0) {
    if (c_fuel_lvl_can_en == '\0') {
      DAT_00fd48 = DAT_00fd48 & 0xfffd;
    }
    else if ((DAT_00fd48 & 2) == 0) {
      v_fuel_level_settle = 10;
    }
    DAT_00fd48 = DAT_00fd48 & 0xfffb;
    goto LAB_0b7bee;
  }
  if (c_fuel_lvl_can_en == '\0') {
    v_fuel_level_inst = lib_map1d_u16_x16(0x92d0,v_fuel_lvl_adc_q7);
  }
  else {
    if ((DAT_00fd34 & 0x10) == 0) {
      v_fuel_level_settle = 0;
    }
    else if (v_fuel_level_settle < 10) {
      v_fuel_level_settle = v_fuel_level_settle + 1;
    }
    if ((((DAT_00fda0 & 4) == 0) && ((DAT_00fd48 & 2) != 0)) && (v_fuel_level_settle != 10)) {
      if ((DAT_00fd34 & 0x10) == 0) {
        lib_axis_set_a_u8(0xa43,0x1c,v_can_fuel_level);
        v_fuel_level_inst = lib_split1d_u16(0x1aa0,0x1c);
        if ((((v_can_flags & 0x2000) != 0) && ((DAT_00fd48 & 0x10) == 0)) || ((DAT_00fd48 & 8) != 0)
           ) {
          DAT_00fd48 = DAT_00fd48 & 0xfff7;
          _v_fuel_level_f = v_fuel_level_inst;
        }
      }
    }
    else {
      _v_fuel_level_f = c_pump_prime_fuel_min;
      v_fuel_level_inst = c_pump_prime_fuel_min;
      DAT_00fd48 = DAT_00fd48 | 8;
    }
  }
  if ((DAT_00fd48 & 2) == 0) {
    if (c_fuel_lvl_can_en == '\0') {
      if ((DAT_00fd48 & 4) == 0) {
        _v_fuel_level_f = 0xffff;
        DAT_00fd48 = DAT_00fd48 | 4;
        goto LAB_0b7b90;
      }
      _v_fuel_level_f = v_fuel_level_inst;
    }
    DAT_00fd48 = DAT_00fd48 | 2;
  }
  else {
    _v_fuel_level_f = lib_lerp_u16(_v_fuel_level_f,v_fuel_level_inst,c_fuel_lvl_filt);
  }
LAB_0b7b90:
  uVar1 = lib_absdiff_u16(v_fuel_level_inst,_v_fuel_level_f);
  uVar2 = lib_map1d_u16_x16(0x92c8,v_fuel_level_inst);
  if (uVar2 < uVar1) {
    DAT_00fd46 = DAT_00fd46 | 0x8000;
  }
  else {
    DAT_00fd46 = DAT_00fd46 & 0x7fff;
  }
  if ((((DAT_00fda0 & 4) == 0) && (uVar1 = obd_fault_symptom_flags(0x12), (uVar1 & 1) != 0)) &&
     (_v_fuel_level_f < c_fuel_lvl_low_flag)) {
    v_idle_revlim_flags = v_idle_revlim_flags | 0x8000;
  }
  else {
    v_idle_revlim_flags = v_idle_revlim_flags & 0x7fff;
  }
LAB_0b7bee:
  DAT_00fd48 = DAT_00fd48 & 0xffef | ((v_can_flags & 0x2000) >> 0xd) << 4;
  return;
}


/* ---- disassembly ----
0b7a94  movbz r12,0xceda
0b7a98  shl r12,#0x2
0b7a9a  shr r12,#0x1
0b7a9c  mov 0xd33a,r12
0b7aa0  movbz r13,0xceda
0b7aa4  shl r13,#0x2
0b7aa6  shl r13,#0x5
0b7aa8  mov 0xd33c,r13
0b7aac  shr r12,#0x2
0b7aae  movbz r14,0x3ef
0b7ab2  cmp r12,r14
0b7ab4  jmpr cc_C,0x0b7abe
0b7ab6  movbz r14,0x3ee
0b7aba  cmp r12,r14
0b7abc  jmpr cc_ULE,0x0b7ac2
0b7abe  LAB_0b7abe: bclr 0xfd48.0x0
0b7ac0  jmpr cc_UC,0x0b7ac4
0b7ac2  LAB_0b7ac2: bset 0xfd48.0x0
0b7ac4  LAB_0b7ac4: jb 0xfd8a.0xb,0x0b7acc
0b7ac8  jmpa cc_UC,0x0b7bd8
0b7acc  LAB_0b7acc: movb RL1,0x48b
0b7ad0  jmpa cc_EQ,0x0b7b4a
0b7ad4  jnb 0xfd34.0x4,0x0b7ae8
0b7ad8  movb RL2,0xc897
0b7adc  cmpb RL2,#0xa
0b7ae0  jmpr cc_NC,0x0b7aec
0b7ae2  subb 0xc897,0xff1e
0b7ae6  jmpr cc_UC,0x0b7aec
0b7ae8  LAB_0b7ae8: movb 0xc897,0xff1c
0b7aec  LAB_0b7aec: jb 0xfda0.0x2,0x0b7afe
0b7af0  jnb 0xfd48.0x1,0x0b7afe
0b7af4  movb RL1,0xc897
0b7af8  cmpb RL1,#0xa
0b7afc  jmpr cc_NE,0x0b7b0e
0b7afe  LAB_0b7afe: mov r12,0x5d4
0b7b02  mov 0xd340,r12
0b7b06  mov 0xd33e,r12
0b7b0a  bset 0xfd48.0x3
0b7b0c  jmpr cc_UC,0x0b7b5a
0b7b0e  LAB_0b7b0e: jb 0xfd34.0x4,0x0b7b5a
0b7b12  mov r12,#0xa43
0b7b16  mov r13,#0x1c
0b7b1a  movbz r14,0xc78d
0b7b1e  calls 0x0a3002
0b7b22  mov r12,#0x1aa0
0b7b26  mov r13,#0x1c
0b7b2a  calls 0x0a31a0
0b7b2e  mov 0xd33e,r4
0b7b32  jnb 0xfd36.0xd,0x0b7b3a
0b7b36  jnb 0xfd48.0x4,0x0b7b3e
0b7b3a  LAB_0b7b3a: jnb 0xfd48.0x3,0x0b7b5a
0b7b3e  LAB_0b7b3e: mov r12,0xd33e
0b7b42  mov 0xd340,r12
0b7b46  bclr 0xfd48.0x3
0b7b48  jmpr cc_UC,0x0b7b5a
0b7b4a  LAB_0b7b4a: mov r12,#0x92d0
0b7b4e  mov r13,0xd33c
0b7b52  calls 0x0a363a
0b7b56  mov 0xd33e,r4
0b7b5a  LAB_0b7b5a: jnb 0xfd48.0x1,0x0b7b74
0b7b5e  mov r12,0xd340
0b7b62  mov r13,0xd33e
0b7b66  mov r14,0x5ce
0b7b6a  calls 0x0a438a
0b7b6e  mov 0xd340,r4
0b7b72  jmpr cc_UC,0x0b7b90
0b7b74  LAB_0b7b74: movb RL1,0x48b
0b7b78  jmpr cc_NE,0x0b7b86
0b7b7a  jnb 0xfd48.0x2,0x0b7b8a
0b7b7e  mov r12,0xd33e
0b7b82  mov 0xd340,r12
0b7b86  LAB_0b7b86: bset 0xfd48.0x1
0b7b88  jmpr cc_UC,0x0b7b90
0b7b8a  LAB_0b7b8a: mov 0xd340,0xff1e
0b7b8e  bset 0xfd48.0x2
0b7b90  LAB_0b7b90: mov r12,0xd33e
0b7b94  mov r13,0xd340
0b7b98  calls 0x0a4ea8
0b7b9c  mov [-r0],r4
0b7b9e  mov r12,#0x92c8
0b7ba2  mov r13,0xd33e
0b7ba6  calls 0x0a363a
0b7baa  mov r12,[r0+]
0b7bac  cmp r12,r4
0b7bae  jmpr cc_ULE,0x0b7bb4
0b7bb0  bset 0xfd46.0xf
0b7bb2  jmpr cc_UC,0x0b7bb6
0b7bb4  LAB_0b7bb4: bclr 0xfd46.0xf
0b7bb6  LAB_0b7bb6: jb 0xfda0.0x2,0x0b7bd4
0b7bba  mov r12,#0x12
0b7bbe  calls 0x0b74aa
0b7bc2  jnb r4.0x0,0x0b7bd4
0b7bc6  mov r12,0xd340
0b7bca  cmp r12,0x5d0
0b7bce  jmpr cc_NC,0x0b7bd4
0b7bd0  bset 0xfd5e.0xf
0b7bd2  jmpr cc_UC,0x0b7bee
0b7bd4  LAB_0b7bd4: bclr 0xfd5e.0xf
0b7bd6  jmpr cc_UC,0x0b7bee
0b7bd8  LAB_0b7bd8: movb RL1,0x48b
0b7bdc  jmpr cc_EQ,0x0b7bea
0b7bde  jb 0xfd48.0x1,0x0b7bec
0b7be2  movb RL2,#0xa
0b7be4  movb 0xc897,RL2
0b7be8  jmpr cc_UC,0x0b7bec
0b7bea  LAB_0b7bea: bclr 0xfd48.0x1
0b7bec  LAB_0b7bec: bclr 0xfd48.0x2
0b7bee  LAB_0b7bee: bmov 0xfd48.0x4,0xfd36.0xd
0b7bf2  rets
*/
