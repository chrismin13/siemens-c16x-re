// air_runner_switch @ 0d6a18  (306 bytes)

/* 100 ms intake manifold runner control (flap A, solenoid Y21, Opel EPC 55561101/93185739, TIS2000
   P11774 A84 XC101 pin 3): step map 751C7 (rpm x demand) is 1 at demand >= 90 % below 4576 rpm;
   output FDD2.4/odrvB.4 (P0075 fid 0x33 in 0dace2), state FD7C.3 */

ushort air_runner_switch(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  undefined4 uVar4;
  
  if (((((v_eng_flags & 1) == 0) && (c_air_flap_a_ect_min < v_ect)) && ((v_air_flags & 0x10) == 0))
     && (v_rpm32 < c_air_flap_a_max_rpm32)) {
    bVar1 = lib_absdiff_u8(v_rpm32,DAT_00cbec);
    if (((c_air_flap_a_rpm_hyst < bVar1) ||
        (uVar2 = lib_absdiff_u16(v_demand_maxsel,DAT_00e71a), uVar3 = DAT_00fd7c,
        c_air_flap_a_dem_hyst < uVar2)) && (uVar3 = DAT_00fd7c, (DAT_00fd7a & 8) == 0)) {
      lib_step2d_u8_x8y16(0xa646,v_rpm32,v_demand_maxsel);
      uVar2 = (PSW & 8) >> 3 ^ 1;
      PSW = PSW & 0xffbf | uVar2 << 6;
      uVar3 = DAT_00fd7c & 0xfff7 | uVar2 << 3;
      if ((bool)((byte)uVar2 ^ (byte)((DAT_00fd7c & 0x10) >> 4))) {
        DAT_00fd7a = DAT_00fd7a | 0x10;
        DAT_00cbeb = 2;
        if (uVar2 == 0) {
          if (c_air_flap_a_out_inv != '\0') goto LAB_0d6ab8;
LAB_0d6abe:
          DAT_00fdd2 = DAT_00fdd2 & 0xffef;
          v_odrvB_out = v_odrvB_out & 0xffef;
        }
        else {
          if (c_air_flap_a_out_inv != '\0') goto LAB_0d6abe;
LAB_0d6ab8:
          DAT_00fdd2 = DAT_00fdd2 | 0x10;
          v_odrvB_out = v_odrvB_out | 0x10;
        }
        DAT_00cbec = v_rpm32;
        DAT_00e71a = v_demand_maxsel;
        uVar3 = DAT_00fd7c & 0xffe7 | uVar2 << 3 | uVar2 << 4;
      }
    }
  }
  else {
    DAT_00cbec = 0;
    DAT_00e71a = 0;
    uVar3 = DAT_00fd7c & 0xffe7;
    if (c_air_flap_a_out_inv == '\0') {
      DAT_00fdd2 = DAT_00fdd2 & 0xffef;
      v_odrvB_out = v_odrvB_out & 0xffef;
    }
    else {
      DAT_00fdd2 = DAT_00fdd2 | 0x10;
      v_odrvB_out = v_odrvB_out | 0x10;
    }
  }
  DAT_00fd7c = uVar3;
  uVar4 = lib_bitset_u32(0,0,0xd);
  DAT_00d0f8 = (ushort)((uint)uVar4 >> 0x10);
  DAT_00d0f6 = (ushort)uVar4;
  if ((DAT_00d0f6 & DAT_00d34a) == 0 && (DAT_00d0f8 & DAT_00d34c) == 0) {
    uVar3 = 0;
  }
  else {
    if ((bRam091827 & v_eng_flags) != 0) {
      uVar4 = lib_bitset_u32(0,0,0xd);
      DAT_00d0f8 = (ushort)((uint)uVar4 >> 0x10);
      DAT_00d0f6 = (ushort)uVar4;
      uVar3 = (ushort)uVar4 & DAT_00d34e | DAT_00d0f8 & DAT_00d350;
      if (uVar3 == 0) {
        DAT_00fd7c = DAT_00fd7c & 0xfff7;
        if (c_air_flap_a_out_inv != '\0') {
LAB_0d6b2e:
          DAT_00fdd2 = DAT_00fdd2 | 0x10;
          v_odrvB_out = v_odrvB_out | 0x10;
          return uVar3;
        }
      }
      else {
        DAT_00fd7c = DAT_00fd7c | 8;
        if (c_air_flap_a_out_inv == '\0') goto LAB_0d6b2e;
      }
      DAT_00fdd2 = DAT_00fdd2 & 0xffef;
      v_odrvB_out = v_odrvB_out & 0xffef;
      return uVar3;
    }
    DAT_00d0cd = 0;
    DAT_00d0ce = 3;
    uVar3 = diag_devctl_abort_e3(0);
    uVar4 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
  }
  DAT_00d0f8 = (ushort)((uint)uVar4 >> 0x10);
  DAT_00d0f6 = (ushort)uVar4;
  return uVar3;
}


/* ---- disassembly ----
0d6a18  jb 0xfdbe.0x0,0x0d6a34
0d6a1c  movb RL1,0xcb55
0d6a20  cmpb RL1,0x387
0d6a24  jmpr cc_ULE,0x0d6a34
0d6a26  jb 0xfd54.0x4,0x0d6a34
0d6a2a  movb RL2,0xcada
0d6a2e  cmpb RL2,0x284
0d6a32  jmpr cc_C,0x0d6a56
0d6a34  LAB_0d6a34: bclr 0xfd7c.0x4
0d6a36  bclr 0xfd7c.0x3
0d6a38  movb 0xcbec,0xff1c
0d6a3c  mov 0xe71a,0xff1c
0d6a40  movb RL1,0x4e5
0d6a44  jmpr cc_EQ,0x0d6a4e
0d6a46  bset 0xfdd2.0x4
0d6a48  bset 0xfdd0.0x4
0d6a4a  jmpa cc_UC,0x0d6ad6
0d6a4e  LAB_0d6a4e: bclr 0xfdd2.0x4
0d6a50  bclr 0xfdd0.0x4
0d6a52  jmpa cc_UC,0x0d6ad6
0d6a56  LAB_0d6a56: movbz r12,0xcada
0d6a5a  movbz r13,0xcbec
0d6a5e  calls 0x0a4e82
0d6a62  cmpb RL4,0x266
0d6a66  jmpr cc_UGT,0x0d6a7a
0d6a68  mov r12,0xe5ec
0d6a6c  mov r13,0xe71a
0d6a70  calls 0x0a4ea8
0d6a74  cmp r4,0x5c4
0d6a78  jmpr cc_ULE,0x0d6ad6
0d6a7a  LAB_0d6a7a: jb 0xfd7a.0x3,0x0d6ad6
0d6a7e  mov r12,#0xa646
0d6a82  movbz r13,0xcada
0d6a86  mov r14,0xe5ec
0d6a8a  calls 0x0a40f0
0d6a8e  cmpb RL4,#0x0
0d6a90  bmovn 0xff10.0x6,0xff10.0x3
0d6a94  bmov 0xfd7c.0x3,0xff10.0x6
0d6a98  bcmp 0xfd7c.0x3,0xfd7c.0x4
0d6a9c  jmpr cc_NN,0x0d6ad6
0d6a9e  bset 0xfd7a.0x4
0d6aa0  movb RL1,#0x2
0d6aa2  movb 0xcbeb,RL1
0d6aa6  jnb 0xfd7c.0x3,0x0d6ab2
0d6aaa  movb RL2,0x4e5
0d6aae  jmpr cc_EQ,0x0d6ab8
0d6ab0  jmpr cc_UC,0x0d6abe
0d6ab2  LAB_0d6ab2: movb RL1,0x4e5
0d6ab6  jmpr cc_EQ,0x0d6abe
0d6ab8  LAB_0d6ab8: bset 0xfdd2.0x4
0d6aba  bset 0xfdd0.0x4
0d6abc  jmpr cc_UC,0x0d6ac2
0d6abe  LAB_0d6abe: bclr 0xfdd2.0x4
0d6ac0  bclr 0xfdd0.0x4
0d6ac2  LAB_0d6ac2: movb RL1,0xcada
0d6ac6  movb 0xcbec,RL1
0d6aca  mov r12,0xe5ec
0d6ace  mov 0xe71a,r12
0d6ad2  bmov 0xfd7c.0x4,0xfd7c.0x3
0d6ad6  LAB_0d6ad6: mov r12,#0x0
0d6ad8  mov r13,#0x0
0d6ada  mov r14,#0xd
0d6adc  calls 0x0ae07a
0d6ae0  mov 0xd0f6,r4
0d6ae4  mov 0xd0f8,r5
0d6ae8  and r4,0xd34a
0d6aec  and r5,0xd34c
0d6af0  or r4,r5
0d6af2  jmpr cc_EQ,0x0d6b48
0d6af4  movbz r12,0x9827
0d6af8  and r12,0xfdbe
0d6afc  jmpr cc_EQ,0x0d6b3a
0d6afe  mov r12,#0x0
0d6b00  mov r13,#0x0
0d6b02  mov r14,#0xd
0d6b04  calls 0x0ae07a
0d6b08  mov 0xd0f6,r4
0d6b0c  mov 0xd0f8,r5
0d6b10  and r4,0xd34e
0d6b14  and r5,0xd350
0d6b18  or r4,r5
0d6b1a  jmpr cc_EQ,0x0d6b26
0d6b1c  bset 0xfd7c.0x3
0d6b1e  movb RL1,0x4e5
0d6b22  jmpr cc_EQ,0x0d6b2e
0d6b24  jmpr cc_UC,0x0d6b34
0d6b26  LAB_0d6b26: bclr 0xfd7c.0x3
0d6b28  movb RL1,0x4e5
0d6b2c  jmpr cc_EQ,0x0d6b34
0d6b2e  LAB_0d6b2e: bset 0xfdd2.0x4
0d6b30  bset 0xfdd0.0x4
0d6b32  rets
0d6b34  LAB_0d6b34: bclr 0xfdd2.0x4
0d6b36  bclr 0xfdd0.0x4
0d6b38  rets
0d6b3a  LAB_0d6b3a: movb 0xd0cd,0xff1c
0d6b3e  movb RL1,#0x3
0d6b40  movb 0xd0ce,RL1
0d6b44  calls 0x0ae094
0d6b48  LAB_0d6b48: rets
*/
