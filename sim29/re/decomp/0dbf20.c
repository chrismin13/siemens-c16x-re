// drv_vss_init @ 0dbf20  (166 bytes)

/* boot init (0dd90c): computes VSS pulse scale 0xE4FA from tyre rev/VSS factor 0xE4F2; selects VSS
   source 0xE3A0 (2=CC17 pulse 0xFD8A.14 [Morgan/Caterham], 5=CAN ABS 0xFD8A.15 [Focus], 7=0xFD8C.0)
    */

void drv_vss_init(void)

{
  char cVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined4 uVar4;
  
  uVar3 = v_vid_vss_rev_fac;
  uVar3 = lib_mul_u16_shr16(0x851e,uVar3);
  DAT_00d478 = uVar3;
  cVar1 = v_vid_vss_src;
  if (cVar1 == '\x01') {
    v_vss_mode = 5;
  }
  else {
    cVar1 = v_vid_vss_src;
    if (cVar1 == '\x04') {
      v_vss_mode = 7;
    }
    else {
      v_vss_mode = 2;
    }
  }
  cVar1 = v_vss_mode;
  if (cVar1 == '\x02') {
    uVar2 = v_o2_vss_flags;
    v_o2_vss_flags = uVar2 | 0x4000;
  }
  else if (cVar1 == '\x05') {
    uVar2 = v_o2_vss_flags;
    v_o2_vss_flags = uVar2 | 0x8000;
  }
  else if (cVar1 == '\a') {
    uVar2 = v_vss_tc_flags;
    v_vss_tc_flags = uVar2 | 1;
  }
  uVar4 = lib_mul_u32_u16_sat(0xc531,0x861,4);
  uVar3 = DAT_00d478;
  uVar3 = lib_div_u32_u16_rnd_sat((short)uVar4,(short)((uint)uVar4 >> 0x10),uVar3);
  v_vss_pulse_scale = uVar3;
  DAT_00f427 = DAT_0f1d3f;
  DAT_00f73c = 0xffff;
  DAT_00f73e = 0xffff;
  DAT_00d47a = DAT_0f1f16;
  uVar2 = v_o2_vss_flags;
  if ((uVar2 & 0x4000) != 0) {
    DAT_00e4fc = DAT_0f21fe;
  }
  uVar2 = v_o2_vss_flags;
  if (((uVar2 & 0x8000) != 0) || (uVar2 = v_vss_tc_flags, (uVar2 & 1) != 0)) {
    DAT_00e4fe = DAT_0f21fe;
  }
  return;
}


/* ---- disassembly ----
0dbf20  mov r12,#0x851e
0dbf24  mov r13,0xe4f2
0dbf28  calls 0x098c20
0dbf2c  mov 0xd478,r4
0dbf30  movb RL4,0xe38e
0dbf34  cmpb RL4,#0x1
0dbf36  jmpr cc_NE,0x0dbf40
0dbf38  movb RL5,#0x5
0dbf3a  movb 0xe3a0,RL5
0dbf3e  jmpr cc_UC,0x0dbf56
0dbf40  LAB_0dbf40: movb RL4,0xe38e
0dbf44  cmpb RL4,#0x4
0dbf46  jmpr cc_NE,0x0dbf50
0dbf48  movb RL5,#0x7
0dbf4a  movb 0xe3a0,RL5
0dbf4e  jmpr cc_UC,0x0dbf56
0dbf50  LAB_0dbf50: movb RL4,#0x2
0dbf52  movb 0xe3a0,RL4
0dbf56  LAB_0dbf56: movb RL4,0xe3a0
0dbf5a  cmpb RL4,#0x2
0dbf5c  jmpr cc_EQ,0x0dbf70
0dbf5e  cmpb RL4,#0x5
0dbf60  jmpr cc_EQ,0x0dbf68
0dbf62  cmpb RL4,#0x7
0dbf64  jmpr cc_EQ,0x0dbf6c
0dbf66  jmpr cc_UC,0x0dbf72
0dbf68  LAB_0dbf68: bset 0xfd8a.0xf
0dbf6a  jmpr cc_UC,0x0dbf72
0dbf6c  LAB_0dbf6c: bset 0xfd8c.0x0
0dbf6e  jmpr cc_UC,0x0dbf72
0dbf70  LAB_0dbf70: bset 0xfd8a.0xe
0dbf72  LAB_0dbf72: mov r12,#0xc531
0dbf76  mov r13,#0x861
0dbf7a  mov r14,#0x4
0dbf7c  calls 0x098e44
0dbf80  mov r12,r4
0dbf82  mov r13,r5
0dbf84  mov r14,0xd478
0dbf88  calls 0x09888e
0dbf8c  mov 0xe4fa,r4
0dbf90  movb RL4,0x1d3f
0dbf94  movb 0xf427,RL4
0dbf98  mov 0xf73c,0xff1e
0dbf9c  mov 0xf73e,0xff1e
0dbfa0  mov r4,0x1f16
0dbfa4  mov 0xd47a,r4
0dbfa8  jnb 0xfd8a.0xe,0x0dbfb4
0dbfac  mov r5,0x21fe
0dbfb0  mov 0xe4fc,r5
0dbfb4  LAB_0dbfb4: jb 0xfd8a.0xf,0x0dbfbc
0dbfb8  jnb 0xfd8c.0x0,0x0dbfc4
0dbfbc  LAB_0dbfbc: mov r4,0x21fe
0dbfc0  mov 0xe4fe,r4
0dbfc4  LAB_0dbfc4: rets
*/
