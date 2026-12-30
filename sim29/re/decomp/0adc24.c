// fuel_cons_100ms_out @ 0adc24  (392 bytes)

/* 100 ms Q3 task (0x51): divides 32-bit fuel accumulators by 0xF1A2E:30 to update rolling fuel-used
   counters 0xE120..E123 (trip computer / CAN) */

void fuel_cons_100ms_out(void)

{
  bool bVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined1 uVar4;
  char cVar5;
  char cVar6;
  ushort uVar7;
  ushort uVar8;
  undefined4 uVar9;
  
  uVar2 = v_fuel_cons_acc_a;
  uVar2 = DAT_00caec;
  uVar9 = lib_rt_div_u32();
  if ((short)((uint)uVar9 >> 0x10) == 0) {
    uVar8 = (ushort)((ushort)uVar9 < 0xff) << 1 | (ushort)((ushort)uVar9 == 0xff) << 3;
  }
  else {
    uVar8 = 0;
  }
  if ((bool)((byte)(uVar8 >> 3) | (byte)(uVar8 >> 1) & 1)) {
    v_fuel_cons_step_a = (char)uVar9;
  }
  else {
    v_fuel_cons_step_a = 0xff;
  }
  uVar4 = v_fuel_cons_step_a;
  uVar9 = lib_mul_u32_u16_sat(c_fuel_cons_unit_div,DAT_0f1a30,uVar4);
  uVar7 = (ushort)((uint)uVar9 >> 0x10);
  uVar8 = DAT_00caec;
  bVar1 = uVar7 < uVar8;
  uVar8 = DAT_00caec;
  if (uVar7 == uVar8) {
    uVar8 = v_fuel_cons_acc_a;
    bVar1 = (ushort)uVar9 < uVar8;
  }
  if (bVar1) {
    uVar2 = v_fuel_cons_acc_a;
    uVar3 = DAT_00caec;
    uVar9 = lib_sub_sat_u32(uVar2,uVar3,(ushort)uVar9,uVar7);
    DAT_00caee = (short)uVar9;
    DAT_00caf0 = (short)((uint)uVar9 >> 0x10);
  }
  else {
    DAT_00caee = 0;
    DAT_00caf0 = 0;
  }
  cVar5 = lib_rt_div_u32();
  cVar6 = v_fuel_cons_roll_a;
  v_fuel_cons_roll_a = cVar6 + cVar5;
  uVar4 = v_fuel_cons_roll_a;
  uVar8 = PSW;
  cVar6 = lib_add_sat_u8(uVar4,(uVar8 & 4) != 0);
  v_fuel_cons_roll_a = cVar6;
  if (cVar6 == -1) {
    v_fuel_cons_roll_a = 0;
  }
  uVar2 = DAT_00caee;
  uVar3 = DAT_00caf0;
  v_fuel_cons_acc_a = uVar2;
  DAT_00caec = uVar3;
  uVar2 = v_fuel_cons_acc_b;
  uVar2 = DAT_00caf4;
  uVar9 = lib_rt_div_u32();
  if ((short)((uint)uVar9 >> 0x10) == 0) {
    uVar8 = (ushort)((ushort)uVar9 < 0xff) << 1 | (ushort)((ushort)uVar9 == 0xff) << 3;
  }
  else {
    uVar8 = 0;
  }
  if ((bool)((byte)(uVar8 >> 3) | (byte)(uVar8 >> 1) & 1)) {
    DAT_00e123 = (char)uVar9;
  }
  else {
    DAT_00e123 = 0xff;
  }
  uVar4 = DAT_00e123;
  uVar9 = lib_mul_u32_u16_sat(DAT_0f1a32,DAT_0f1a34,uVar4);
  uVar7 = (ushort)((uint)uVar9 >> 0x10);
  uVar8 = DAT_00caf4;
  bVar1 = uVar7 < uVar8;
  uVar8 = DAT_00caf4;
  if (uVar7 == uVar8) {
    uVar8 = v_fuel_cons_acc_b;
    bVar1 = (ushort)uVar9 < uVar8;
  }
  if (bVar1) {
    uVar2 = v_fuel_cons_acc_b;
    uVar3 = DAT_00caf4;
    uVar9 = lib_sub_sat_u32(uVar2,uVar3,(ushort)uVar9,uVar7);
    DAT_00caf6 = (short)uVar9;
    DAT_00caf8 = (short)((uint)uVar9 >> 0x10);
  }
  else {
    DAT_00caf6 = 0;
    DAT_00caf8 = 0;
  }
  cVar5 = lib_rt_div_u32();
  cVar6 = DAT_00e121;
  DAT_00e121 = cVar6 + cVar5;
  uVar4 = DAT_00e121;
  uVar8 = PSW;
  cVar6 = lib_add_sat_u8(uVar4,(uVar8 & 4) != 0);
  DAT_00e121 = cVar6;
  if (cVar6 == -1) {
    DAT_00e121 = 0;
  }
  uVar2 = DAT_00caf6;
  uVar3 = DAT_00caf8;
  v_fuel_cons_acc_b = uVar2;
  DAT_00caf4 = uVar3;
  return;
}


/* ---- disassembly ----
0adc24  mov [-r0],r9
0adc26  mov [-r0],r8
0adc28  mov [-r0],r7
0adc2a  mov [-r0],r6
0adc2c  mov r4,0xcaea
0adc30  mov r5,0xcaec
0adc34  mov r10,0x1a2e
0adc38  mov r11,0x1a30
0adc3c  calls 0x0df670
0adc40  mov r6,r4
0adc42  mov r7,r5
0adc44  cmp r7,#0x0
0adc46  jmpr cc_NE,0x0adc4c
0adc48  cmp r6,#0xff
0adc4c  LAB_0adc4c: jmpr cc_ULE,0x0adc54
0adc4e  movb 0xe122,0xff1e
0adc52  jmpr cc_UC,0x0adc5a
0adc54  LAB_0adc54: mov r4,r6
0adc56  movb 0xe122,RL4
0adc5a  LAB_0adc5a: mov r12,0x1a2e
0adc5e  mov r13,0x1a30
0adc62  movbz r14,0xe122
0adc66  calls 0x098e44
0adc6a  mov r8,r4
0adc6c  mov r9,r5
0adc6e  cmp r9,0xcaec
0adc72  jmpr cc_NE,0x0adc78
0adc74  cmp r8,0xcaea
0adc78  LAB_0adc78: jmpr cc_NC,0x0adc94
0adc7a  mov r12,0xcaea
0adc7e  mov r13,0xcaec
0adc82  mov r14,r8
0adc84  mov r15,r9
0adc86  calls 0x09907a
0adc8a  mov 0xcaee,r4
0adc8e  mov 0xcaf0,r5
0adc92  jmpr cc_UC,0x0adc9c
0adc94  LAB_0adc94: mov 0xcaee,0xff1c
0adc98  mov 0xcaf0,0xff1c
0adc9c  LAB_0adc9c: mov r4,r8
0adc9e  mov r5,r9
0adca0  mov r10,#0xbe40
0adca4  mov r11,#0x1b
0adca8  calls 0x0df670
0adcac  addb 0xe120,RL4
0adcb0  movbz r12,0xe120
0adcb4  jnb 0xff10.0x2,0x0adcbe
0adcb8  jmpr cc_UC,0x0adcba
0adcba  LAB_0adcba: movb RL4,#0x1
0adcbc  jmpr cc_UC,0x0adcc0
0adcbe  LAB_0adcbe: movb RL4,#0x0
0adcc0  LAB_0adcc0: movbs r13,RL4
0adcc2  calls 0x09853e
0adcc6  movb 0xe120,RL4
0adcca  cmpb RL4,#0xfe
0adcce  jmpr cc_ULE,0x0adcd8
0adcd0  jmpr cc_UC,0x0adcd2
0adcd2  LAB_0adcd2: movb 0xe120,0xff1c
0adcd6  jmpr cc_UC,0x0adcd8
0adcd8  LAB_0adcd8: mov r4,0xcaee
0adcdc  mov r5,0xcaf0
0adce0  mov 0xcaea,r4
0adce4  mov 0xcaec,r5
0adce8  mov r4,0xcaf2
0adcec  mov r5,0xcaf4
0adcf0  mov r10,0x1a32
0adcf4  mov r11,0x1a34
0adcf8  calls 0x0df670
0adcfc  mov r6,r4
0adcfe  mov r7,r5
0add00  cmp r7,#0x0
0add02  jmpr cc_NE,0x0add08
0add04  cmp r6,#0xff
0add08  LAB_0add08: jmpr cc_ULE,0x0add10
0add0a  movb 0xe123,0xff1e
0add0e  jmpr cc_UC,0x0add16
0add10  LAB_0add10: mov r4,r6
0add12  movb 0xe123,RL4
0add16  LAB_0add16: mov r12,0x1a32
0add1a  mov r13,0x1a34
0add1e  movbz r14,0xe123
0add22  calls 0x098e44
0add26  mov r8,r4
0add28  mov r9,r5
0add2a  cmp r9,0xcaf4
0add2e  jmpr cc_NE,0x0add34
0add30  cmp r8,0xcaf2
0add34  LAB_0add34: jmpr cc_NC,0x0add50
0add36  mov r12,0xcaf2
0add3a  mov r13,0xcaf4
0add3e  mov r14,r8
0add40  mov r15,r9
0add42  calls 0x09907a
0add46  mov 0xcaf6,r4
0add4a  mov 0xcaf8,r5
0add4e  jmpr cc_UC,0x0add58
0add50  LAB_0add50: mov 0xcaf6,0xff1c
0add54  mov 0xcaf8,0xff1c
0add58  LAB_0add58: mov r4,r8
0add5a  mov r5,r9
0add5c  mov r10,#0x77c8
0add60  mov r11,#0x3
0add62  calls 0x0df670
0add66  addb 0xe121,RL4
0add6a  movbz r12,0xe121
0add6e  jnb 0xff10.0x2,0x0add78
0add72  jmpr cc_UC,0x0add74
0add74  LAB_0add74: movb RL4,#0x1
0add76  jmpr cc_UC,0x0add7a
0add78  LAB_0add78: movb RL4,#0x0
0add7a  LAB_0add7a: movbs r13,RL4
0add7c  calls 0x09853e
0add80  movb 0xe121,RL4
0add84  cmpb RL4,#0xfe
0add88  jmpr cc_ULE,0x0add92
0add8a  jmpr cc_UC,0x0add8c
0add8c  LAB_0add8c: movb 0xe121,0xff1c
0add90  jmpr cc_UC,0x0add92
0add92  LAB_0add92: mov r4,0xcaf6
0add96  mov r5,0xcaf8
0add9a  mov 0xcaf2,r4
0add9e  mov 0xcaf4,r5
0adda2  mov r6,[r0+]
0adda4  mov r7,[r0+]
0adda6  mov r8,[r0+]
0adda8  mov r9,[r0+]
0addaa  rets
*/
