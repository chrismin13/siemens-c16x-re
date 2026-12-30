// air_maf_seg_task @ 0c8fb6  (170 bytes)

/* 180 degCA segment group A (0d2714): applies 20x20 pulsation correction 0x934FE (0xFAF46, RPMxTPS)
   to MAF 0xF764 (or fallback 0xD0F2 on 0xFD50.9), PT1-filters via 8x5 map 0x9350A (0xFB136) ->
   0xD0E6, computes peak-to-peak pulsation 0xD0EE */

void air_maf_seg_task(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  short sVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  short sVar8;
  
  uVar7 = v_rpm_u16;
  uVar3 = DAT_00f6e2;
  uVar6 = lib_map2d_u8_x16y16(0x74fe,uVar7,uVar3);
  v_air_maf_puls_corr = uVar6;
  uVar1 = v_air_maf_fault_flags;
  if ((uVar1 & 0x200) == 0) {
    uVar7 = DAT_00f764;
    DAT_00d0e8 = uVar7;
  }
  else {
    uVar7 = v_air_maf_fallback;
    DAT_00d0e8 = uVar7;
  }
  uVar7 = DAT_00d0e8;
  uVar6 = v_air_maf_puls_corr;
  uVar7 = lib_mul_u16_u8_shr7_sat(uVar7,uVar6);
  DAT_00d0ea = uVar7;
  uVar1 = v_air_seg_cnt;
  uVar2 = v_air_seg_cnt;
  if (DAT_0f1d28 == uVar2 || DAT_0f1d28 < uVar1) {
    uVar6 = v_rpm_u8;
    sVar8 = v_air_thr_rate;
    sVar8 = lib_map2d_u8_x8y16(0x750a,uVar6,sVar8 + -0x8000);
    uVar7 = v_air_maf_filt;
    uVar3 = DAT_00d0ea;
    uVar7 = lib_lerp_u16(uVar7,uVar3,sVar8 << 8);
    v_air_maf_filt = uVar7;
  }
  else {
    uVar7 = DAT_00d0ea;
    v_air_maf_filt = uVar7;
    DAT_00d0ec = 0;
  }
  DAT_00c342 = 0;
  DAT_00d0f0 = 0;
  DAT_00e25d = 0;
  sVar4 = DAT_00f766;
  sVar5 = DAT_00f768;
  sVar8 = v_rpm_u16;
  uVar7 = lib_muldiv_u16_rnd_sat(sVar4 - sVar5,0xc000,sVar8 << 3);
  v_air_maf_puls_amp = uVar7;
  DAT_00f768 = 0xffff;
  DAT_00f766 = 0;
  return;
}


/* ---- disassembly ----
0c8fb6  mov r12,#0x74fe
0c8fba  mov r13,0xd198
0c8fbe  mov r14,0xf6e2
0c8fc2  calls 0x0981a0
0c8fc6  movb 0xe25c,RL4
0c8fca  jnb 0xfd50.0x9,0x0c8fd8
0c8fce  mov r4,0xd0f2
0c8fd2  mov 0xd0e8,r4
0c8fd6  jmpr cc_UC,0x0c8fe0
0c8fd8  LAB_0c8fd8: mov r4,0xf764
0c8fdc  mov 0xd0e8,r4
0c8fe0  LAB_0c8fe0: mov r12,0xd0e8
0c8fe4  movbz r13,0xe25c
0c8fe8  calls 0x098e08
0c8fec  mov 0xd0ea,r4
0c8ff0  movbz r5,0x1d28
0c8ff4  cmp r5,0xd064
0c8ff8  jmpr cc_UGT,0x0c9024
0c8ffa  mov r12,#0x750a
0c8ffe  movbz r13,0xe2c0
0c9002  mov r14,0xd0ca
0c9006  add r14,#0x8000
0c900a  calls 0x097a54
0c900e  movbz r14,RL4
0c9010  shl r14,#0x8
0c9012  mov r12,0xd0e6
0c9016  mov r13,0xd0ea
0c901a  calls 0x098580
0c901e  mov 0xd0e6,r4
0c9022  jmpr cc_UC,0x0c9030
0c9024  LAB_0c9024: mov r4,0xd0ea
0c9028  mov 0xd0e6,r4
0c902c  mov 0xd0ec,0xff1c
0c9030  LAB_0c9030: mov 0xc342,0xff1c
0c9034  mov 0xd0f0,0xff1c
0c9038  movb 0xe25d,0xff1c
0c903c  mov r12,0xf766
0c9040  sub r12,0xf768
0c9044  mov r13,#0xc000
0c9048  mov r14,0xd198
0c904c  shl r14,#0x3
0c904e  calls 0x098794
0c9052  mov 0xd0ee,r4
0c9056  mov 0xf768,0xff1e
0c905a  mov 0xf766,0xff1c
0c905e  rets
*/
