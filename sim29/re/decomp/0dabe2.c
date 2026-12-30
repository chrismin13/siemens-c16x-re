// sens_ubatt_calc @ 0dabe2  (266 bytes)

/* 10 ms (task 0x0E): scales v_adc_mrel_avg -> v_ubatt (0xE382) & v_adc_kl15_avg -> v_kl15_v
   (0xE383), PT1 -> 0xD46E/0xE384, updates voltage window flags 0xFD86.0..2 & KL15 flag
   0xFDAA.12/.14 */

void sens_ubatt_calc(void)

{
  byte bVar1;
  undefined2 uVar2;
  byte bVar3;
  ushort uVar4;
  undefined1 uVar5;
  byte bVar6;
  ushort uVar7;
  short sVar8;
  
  uVar2 = DAT_00fdaa;
  uVar7 = DAT_00fd9e;
  uVar4 = DAT_00fdaa;
  DAT_00fdaa = uVar4 & 0xefff | ((uVar7 & 4) >> 2 ^ 1) << 0xc;
  uVar2 = DAT_00fdaa;
  uVar7 = DAT_00fdaa;
  uVar4 = DAT_00fdaa;
  DAT_00fdaa = uVar4 & 0xbfff | ((uVar7 & 0x1000) >> 0xc) << 0xe;
  uVar2 = v_adc_mrel_avg;
  uVar7 = lib_mul_sat_u16(uVar2,0x23);
  if (uVar7 / 0x7e < 0xff) {
    uVar5 = (undefined1)(uVar7 / 0x7e);
  }
  else {
    uVar5 = 0xff;
  }
  v_ubatt = uVar5;
  uVar2 = v_adc_kl15_avg;
  uVar7 = lib_mul_sat_u16(uVar2,0x23);
  if (uVar7 / 0x7e < 0xff) {
    uVar5 = (undefined1)(uVar7 / 0x7e);
  }
  else {
    uVar5 = 0xff;
  }
  v_kl15_v = uVar5;
  bVar6 = lib_sub_sat_u8(uVar5,10);
  bVar3 = v_ubatt;
  bVar1 = bVar6;
  if (bVar6 < bVar3) {
    bVar1 = v_ubatt;
  }
  if (bVar1 < 0xb) {
    bVar6 = 10;
  }
  else {
    bVar1 = v_ubatt;
    if (bVar6 < bVar1) {
      bVar6 = v_ubatt;
    }
  }
  DAT_00e3bf = bVar6;
  uVar2 = v_ubatt_filt;
  bVar6 = v_ubatt;
  sVar8 = lib_lerp_u16(uVar2,(ushort)bVar6 << 8,(ushort)DAT_0f18f1 << 8);
  v_ubatt_filt = sVar8;
  v_ubatt_filt_u8 = (char)((ushort)(sVar8 + 0x80) >> 8);
  bVar6 = v_ubatt;
  if (DAT_0f2153 < bVar6) {
    uVar7 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar7 | 1;
  }
  else {
    uVar7 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar7 & 0xfffe;
  }
  bVar6 = v_ubatt;
  if ((DAT_0f2155 < bVar6) && (bVar6 < DAT_0f214a)) {
    uVar7 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar7 | 2;
  }
  else {
    uVar7 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar7 & 0xfffd;
  }
  bVar6 = v_ubatt;
  if ((DAT_0f2156 < bVar6) && (bVar6 < DAT_0f214b)) {
    uVar7 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar7 | 4;
  }
  else {
    uVar7 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar7 & 0xfffb;
  }
  return;
}


/* ---- disassembly ----
0dabe2  mov [-r0],r9
0dabe4  mov [-r0],r6
0dabe6  bmovn 0xfdaa.0xc,0xfd9e.0x2
0dabea  bmov 0xfdaa.0xe,0xfdaa.0xc
0dabee  mov r12,0xfb50
0dabf2  mov r13,#0x23
0dabf6  calls 0x098d34
0dabfa  mov r9,r4
0dabfc  mov r4,#0x7e
0dac00  mov 0xfe0e,r9
0dac04  divu r4
0dac06  mov r9,0xfe0e
0dac0a  cmp r9,#0xff
0dac0e  jmpr cc_NC,0x0dac16
0dac10  jmpr cc_UC,0x0dac12
0dac12  LAB_0dac12: mov r4,r9
0dac14  jmpr cc_UC,0x0dac1a
0dac16  LAB_0dac16: mov r4,#0xff
0dac1a  LAB_0dac1a: movb 0xe382,RL4
0dac1e  mov r12,0xfb4e
0dac22  mov r13,#0x23
0dac26  calls 0x098d34
0dac2a  mov r9,r4
0dac2c  mov r4,#0x7e
0dac30  mov 0xfe0e,r9
0dac34  divu r4
0dac36  mov r9,0xfe0e
0dac3a  cmp r9,#0xff
0dac3e  jmpr cc_NC,0x0dac46
0dac40  jmpr cc_UC,0x0dac42
0dac42  LAB_0dac42: mov r4,r9
0dac44  jmpr cc_UC,0x0dac4a
0dac46  LAB_0dac46: mov r4,#0xff
0dac4a  LAB_0dac4a: movb 0xe383,RL4
0dac4e  movbz r12,RL4
0dac50  mov r13,#0xa
0dac52  calls 0x099064
0dac56  movb RL6,RL4
0dac58  cmpb RL6,0xe382
0dac5c  jmpr cc_NC,0x0dac66
0dac5e  jmpr cc_UC,0x0dac60
0dac60  LAB_0dac60: movbz r4,0xe382
0dac64  jmpr cc_UC,0x0dac68
0dac66  LAB_0dac66: movbz r4,RL6
0dac68  LAB_0dac68: cmp r4,#0xa
0dac6c  jmpr cc_SLE,0x0dac82
0dac6e  jmpr cc_UC,0x0dac70
0dac70  LAB_0dac70: cmpb RL6,0xe382
0dac74  jmpr cc_NC,0x0dac7e
0dac76  jmpr cc_UC,0x0dac78
0dac78  LAB_0dac78: movb RL4,0xe382
0dac7c  jmpr cc_UC,0x0dac80
0dac7e  LAB_0dac7e: movb RL4,RL6
0dac80  LAB_0dac80: jmpr cc_UC,0x0dac84
0dac82  LAB_0dac82: movb RL4,#0xa
0dac84  LAB_0dac84: movb 0xe3bf,RL4
0dac88  mov r12,0xd46e
0dac8c  movbz r13,0xe382
0dac90  shl r13,#0x8
0dac92  movbz r14,0x18f1
0dac96  shl r14,#0x8
0dac98  calls 0x098580
0dac9c  mov 0xd46e,r4
0daca0  add r4,#0x80
0daca4  shr r4,#0x8
0daca6  movb 0xe384,RL4
0dacaa  movb RL5,0xe382
0dacae  cmpb RL5,0x2153
0dacb2  jmpr cc_ULE,0x0dacb8
0dacb4  bset 0xfd86.0x0
0dacb6  jmpr cc_UC,0x0dacba
0dacb8  LAB_0dacb8: bclr 0xfd86.0x0
0dacba  LAB_0dacba: movb RL4,0xe382
0dacbe  cmpb RL4,0x2155
0dacc2  jmpr cc_ULE,0x0dacce
0dacc4  cmpb RL4,0x214a
0dacc8  jmpr cc_NC,0x0dacce
0dacca  bset 0xfd86.0x1
0daccc  jmpr cc_UC,0x0dacd0
0dacce  LAB_0dacce: bclr 0xfd86.0x1
0dacd0  LAB_0dacd0: movb RL4,0xe382
0dacd4  cmpb RL4,0x2156
0dacd8  jmpr cc_ULE,0x0dace4
0dacda  cmpb RL4,0x214b
0dacde  jmpr cc_NC,0x0dace4
0dace0  bset 0xfd86.0x2
0dace2  jmpr cc_UC,0x0dace6
0dace4  LAB_0dace4: bclr 0xfd86.0x2
0dace6  LAB_0dace6: mov r6,[r0+]
0dace8  mov r9,[r0+]
0dacea  rets
*/
