// fuel_cons_seg_integ @ 0adb8a  (154 bytes)

/* Segment task 0x0B (sys_task_0b_seg_d): integrates fuel pulse/mass (0xD0FA + optional 0xC98C) *
   0xD386 / 0xF1BE6 into 32-bit accumulators 0xCAEA:EC & 0xCAF2:F4 */

void fuel_cons_seg_integ(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  bool bVar5;
  undefined4 uVar6;
  
  uVar4 = v_fuel_mass_final;
  if (c_fuel_cons_add_en == '\0') {
    bVar5 = false;
    uVar3 = uVar4;
  }
  else {
    uVar3 = DAT_00c98c;
    bVar5 = CARRY2(uVar4,uVar3);
    uVar3 = uVar4 + uVar3;
  }
  uVar2 = v_tq_cyl_cut_act_eff;
  uVar6 = lib_mul_u32_u16_sat(uVar3,bVar5,uVar2);
  uVar6 = lib_div_u32_u16_rnd_u32((short)uVar6,(short)((uint)uVar6 >> 0x10),c_fuel_cons_seg_div);
  uVar3 = v_fuel_cons_acc_a;
  v_fuel_cons_acc_a = uVar3 + (ushort)uVar6;
  sVar1 = DAT_00caec;
  DAT_00caec = sVar1 + (short)((uint)uVar6 >> 0x10) + (ushort)CARRY2(uVar3,(ushort)uVar6);
  if (c_fuel_cons_add_en == '\0') {
    bVar5 = false;
  }
  else {
    uVar3 = DAT_00c98c;
    bVar5 = CARRY2(uVar4,uVar3);
    uVar4 = uVar4 + uVar3;
  }
  uVar2 = v_tq_cyl_cut_act_eff;
  uVar6 = lib_mul_u32_u16_sat(uVar4,bVar5,uVar2);
  uVar6 = lib_div_u32_u16_rnd_u32((short)uVar6,(short)((uint)uVar6 >> 0x10),c_fuel_cons_seg_div);
  uVar4 = v_fuel_cons_acc_b;
  v_fuel_cons_acc_b = uVar4 + (ushort)uVar6;
  sVar1 = DAT_00caf4;
  DAT_00caf4 = sVar1 + (short)((uint)uVar6 >> 0x10) + (ushort)CARRY2(uVar4,(ushort)uVar6);
  return;
}


/* ---- disassembly ----
0adb8a  mov [-r0],r9
0adb8c  mov [-r0],r8
0adb8e  mov [-r0],r7
0adb90  mov r7,0xd0fa
0adb94  movb RL4,0x2272
0adb98  cmpb RL4,#0x0
0adb9a  jmpr cc_NE,0x0adba2
0adb9c  mov r8,r7
0adb9e  mov r9,#0x0
0adba0  jmpr cc_UC,0x0adbb0
0adba2  LAB_0adba2: mov r4,0xc98c
0adba6  mov r5,#0x0
0adba8  mov r8,r7
0adbaa  mov r9,#0x0
0adbac  add r8,r4
0adbae  addc r9,r5
0adbb0  LAB_0adbb0: mov r12,r8
0adbb2  mov r13,r9
0adbb4  mov r14,0xd386
0adbb8  calls 0x098e44
0adbbc  mov r8,r4
0adbbe  mov r9,r5
0adbc0  mov r12,r8
0adbc2  mov r13,r9
0adbc4  movbz r14,0x1be6
0adbc8  calls 0x098980
0adbcc  mov r8,r4
0adbce  mov r9,r5
0adbd0  add 0xcaea,r8
0adbd4  addc 0xcaec,r9
0adbd8  movb RL4,0x2272
0adbdc  cmpb RL4,#0x0
0adbde  jmpr cc_NE,0x0adbe6
0adbe0  mov r8,r7
0adbe2  mov r9,#0x0
0adbe4  jmpr cc_UC,0x0adbf4
0adbe6  LAB_0adbe6: mov r4,0xc98c
0adbea  mov r5,#0x0
0adbec  mov r8,r7
0adbee  mov r9,#0x0
0adbf0  add r8,r4
0adbf2  addc r9,r5
0adbf4  LAB_0adbf4: mov r12,r8
0adbf6  mov r13,r9
0adbf8  mov r14,0xd386
0adbfc  calls 0x098e44
0adc00  mov r8,r4
0adc02  mov r9,r5
0adc04  mov r12,r8
0adc06  mov r13,r9
0adc08  movbz r14,0x1be6
0adc0c  calls 0x098980
0adc10  mov r8,r4
0adc12  mov r9,r5
0adc14  add 0xcaf2,r8
0adc18  addc 0xcaf4,r9
0adc1c  mov r7,[r0+]
0adc1e  mov r8,[r0+]
0adc20  mov r9,[r0+]
0adc22  rets
*/
