// air_maf_seg_task @ 0c46f6  (260 bytes)

/* task 0x5C (segment Q1): averages MAF ADC accumulators 0xF69E..F6A8 -> 0xD6D0, MAF charge 0xD6D6,
   load select 0xD6D2 (0x704A5 MAF / 0x704A7 MAP), pulsation amplitude 0xD6D4 */

void air_maf_seg_task(void)

{
  uint uVar1;
  short sVar2;
  ushort uVar3;
  undefined4 uVar4;
  
  if ((DAT_00fd18 & 2) == 0) {
    v_air_maf_flow = (undefined2)(CONCAT22(DAT_00f6a4,DAT_00f6a2) / (uint)(ushort)(DAT_00f6a8 << 1))
    ;
    DAT_00f6a2 = 0;
    DAT_00f6a4 = 0;
    DAT_00f6a8 = 0;
  }
  else {
    v_air_maf_flow = (undefined2)(CONCAT22(DAT_00f6a0,DAT_00f69e) / (uint)(ushort)(DAT_00f6a6 << 1))
    ;
    DAT_00f69e = 0;
    DAT_00f6a0 = 0;
    DAT_00f6a6 = 0;
  }
  v_air_charge_maf = lib_muldiv_u16_rnd_sat(v_air_maf_flow,0xc000,v_rpm << 2);
  sVar2 = v_air_charge_maf;
  if (c_air_maf_en == '\0') {
    if (c_air_map_en == '\0') {
      v_air_charge_sens = v_air_charge_pred;
      sVar2 = v_air_charge_sens;
    }
    else {
      uVar1 = (uint)v_map_pres * (uint)v_air_ve_slope >> 0xb;
      uVar4 = lib_sub_sat_u32((short)uVar1,(short)(uVar1 >> 0x10),v_air_ve_offset,0);
      uVar4 = lib_mul_u32_u16_sat((short)uVar4,(short)((uint)uVar4 >> 0x10),0xc000);
      uVar4 = lib_div_u32_u16_rnd_u32((short)uVar4,(short)((uint)uVar4 >> 0x10),v_rpm << 2);
      uVar3 = (ushort)((uint)uVar4 >> 0x10);
      sVar2 = (short)uVar4;
      if ((uVar3 != (sVar2 != -1) || sVar2 != -1) && (uVar3 != 0 || sVar2 == -1)) {
        v_air_charge_sens = -1;
        sVar2 = v_air_charge_sens;
      }
    }
  }
  v_air_charge_sens = sVar2;
  v_air_maf_puls = lib_muldiv_u16_rnd_sat(v_maf_seg_max - v_maf_seg_min,0xc000,v_rpm << 3);
  v_maf_seg_min = 0xffff;
  v_maf_seg_max = 0;
  return;
}


/* ---- disassembly ----
0c46f6  mov [-r0],r9
0c46f8  mov [-r0],r8
0c46fa  jnb 0xfd18.0x1,0x0c4720
0c46fe  mov r12,0xf6a6
0c4702  shl r12,#0x1
0c4704  mov 0xfe0c,0xf6a0
0c4708  mov 0xfe0e,0xf69e
0c470c  divlu r12
0c470e  mov r8,0xfe0e
0c4712  mov 0xf69e,0xff1c
0c4716  mov 0xf6a0,0xff1c
0c471a  mov 0xf6a6,0xff1c
0c471e  jmpr cc_UC,0x0c4740
0c4720  LAB_0c4720: mov r9,0xf6a8
0c4724  shl r9,#0x1
0c4726  mov 0xfe0c,0xf6a4
0c472a  mov 0xfe0e,0xf6a2
0c472e  divlu r9
0c4730  mov r8,0xfe0e
0c4734  mov 0xf6a2,0xff1c
0c4738  mov 0xf6a4,0xff1c
0c473c  mov 0xf6a8,0xff1c
0c4740  LAB_0c4740: mov 0xd6d0,r8
0c4744  mov r12,r8
0c4746  mov r13,#0xc000
0c474a  mov r14,0xe15a
0c474e  shl r14,#0x2
0c4750  calls 0x0a461a
0c4754  mov 0xd6d6,r4
0c4758  movb RL1,0x4a5
0c475c  jmpr cc_EQ,0x0c4764
0c475e  mov 0xd6d2,r4
0c4762  jmpr cc_UC,0x0c47d2
0c4764  LAB_0c4764: movb RL1,0x4a7
0c4768  jmpr cc_EQ,0x0c47ca
0c476a  mov r12,0xe0da
0c476e  mov r14,0xe096
0c4772  mulu r12,r14
0c4774  mov r13,0xfe0c
0c4778  mov r12,0xfe0e
0c477c  mov r15,r13
0c477e  shr r12,#0xb
0c4780  shr r13,#0xb
0c4782  shl r15,#0x5
0c4784  or r12,r15
0c4786  mov r14,0xe094
0c478a  mov r15,#0x0
0c478c  calls 0x0a4ec8
0c4790  mov r8,r4
0c4792  mov r9,r5
0c4794  mov r12,r8
0c4796  mov r13,r9
0c4798  mov r14,#0xc000
0c479c  calls 0x0a4b96
0c47a0  mov r12,r4
0c47a2  mov r13,r5
0c47a4  mov r14,0xe15a
0c47a8  shl r14,#0x2
0c47aa  calls 0x0a46ce
0c47ae  mov r8,r4
0c47b0  mov r9,r5
0c47b2  mov r12,r8
0c47b4  mov r13,r9
0c47b6  sub r12,#0xffff
0c47ba  subc r13,#0x0
0c47bc  jmpr cc_ULE,0x0c47c4
0c47be  mov 0xd6d2,0xff1e
0c47c2  jmpr cc_UC,0x0c47d2
0c47c4  LAB_0c47c4: mov 0xd6d2,r8
0c47c8  jmpr cc_UC,0x0c47d2
0c47ca  LAB_0c47ca: mov r8,0xd6de
0c47ce  mov 0xd6d2,r8
0c47d2  LAB_0c47d2: mov r12,0xf6aa
0c47d6  sub r12,0xf6ac
0c47da  mov r13,#0xc000
0c47de  mov r14,0xe15a
0c47e2  shl r14,#0x3
0c47e4  calls 0x0a461a
0c47e8  mov 0xd6d4,r4
0c47ec  mov 0xf6ac,0xff1e
0c47f0  mov 0xf6aa,0xff1c
0c47f4  mov r8,[r0+]
0c47f6  mov r9,[r0+]
0c47f8  rets
*/
