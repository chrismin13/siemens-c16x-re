// fuel_crank_eoi_calc @ 0d457a  (280 bytes)

/* Event-3 crank hook (0d3cd2): computes cranking EOI target 0xD2B5 (map 0xFC8AA vs crank ti & RPM)
   -> crank tooth 0xF555 and offset 0xF556 */

undefined2 fuel_crank_eoi_calc(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined2 uVar5;
  short sVar6;
  
  if (DAT_0f22f3 == '\0') {
    uVar2 = DAT_00fd76;
    DAT_00fd76 = uVar2 & 0xefff;
  }
  else {
    uVar2 = DAT_00fd76;
    DAT_00fd76 = uVar2 | 0x1000;
  }
  uVar5 = DAT_00fd76;
  DAT_00f54c = ((byte)((ushort)uVar5 >> 8) & 0x10) >> 4;
  bVar4 = v_ect;
  if (DAT_0f1f4b < bVar4) {
    uVar2 = DAT_00fd76;
    DAT_00fd76 = uVar2 & 0xf7ff;
  }
  else {
    uVar2 = DAT_00fd76;
    DAT_00fd76 = uVar2 | 0x800;
  }
  uVar5 = DAT_00fd76;
  DAT_00f54b = ((byte)((ushort)uVar5 >> 8) & 8) >> 3;
  uVar2 = v_fuel_crank_ti;
  uVar5 = lib_u32_to_u16_sat(uVar2 * 4,CARRY2(uVar2,uVar2) * '\x02' + CARRY2(uVar2 * 2,uVar2 * 2));
  lib_axis_set_a_u16(0xbfc,0x3d,uVar5);
  uVar3 = v_rpm_u8;
  lib_axis_set_b_u8(0x642,0x3d,uVar3);
  uVar3 = lib_split2d_u8(0x8aa,0x3f);
  sVar6 = lib_add_sat_s16(uVar3,(short)DAT_0f1dd3);
  if (sVar6 < 0) {
    DAT_00d2b5 = 0;
  }
  else if (sVar6 < 0x65) {
    DAT_00d2b5 = (char)sVar6;
  }
  else {
    DAT_00d2b5 = 100;
  }
  cVar1 = DAT_00d2b5;
  if (cVar1 == '\0') {
    DAT_00f555 = '\x01';
  }
  else {
    bVar4 = DAT_00d2b5;
    DAT_00f555 = (char)((uint)bVar4 * 0x999a >> 0x10) + (0x7fff < (ushort)((uint)bVar4 * 0x999a));
  }
  uVar2 = v_sys_cfg_flags;
  uVar3 = DAT_0f19b9;
  if ((uVar2 & 0x80) != 0) {
    uVar3 = 0;
  }
  bVar4 = lib_clamp_u8(uVar3,0,0x28);
  DAT_00d2b4 = bVar4;
  DAT_00f556 = (char)((uint)bVar4 * 0x999a >> 0x10) + (0x7fff < (ushort)((uint)bVar4 * 0x999a));
  return 0;
}


/* ---- disassembly ----
0d457a  mov [-r0],r9
0d457c  mov [-r0],r8
0d457e  mov [-r0],r6
0d4580  movb RL4,0x22f3
0d4584  cmpb RL4,#0x0
0d4586  jmpr cc_EQ,0x0d458c
0d4588  bset 0xfd76.0xc
0d458a  jmpr cc_UC,0x0d458e
0d458c  LAB_0d458c: bclr 0xfd76.0xc
0d458e  LAB_0d458e: movb RL4,#0x0
0d4590  bmov r4.0x0,0xfd76.0xc
0d4594  movb 0xf54c,RL4
0d4598  movb RL4,0x1f4b
0d459c  cmpb RL4,0xe30e
0d45a0  jmpr cc_NC,0x0d45a6
0d45a2  bclr 0xfd76.0xb
0d45a4  jmpr cc_UC,0x0d45a8
0d45a6  LAB_0d45a6: bset 0xfd76.0xb
0d45a8  LAB_0d45a8: movb RL4,#0x0
0d45aa  bmov r4.0x0,0xfd76.0xb
0d45ae  movb 0xf54b,RL4
0d45b2  mov r12,0xd2b8
0d45b6  mov r13,#0x0
0d45b8  add r12,r12
0d45ba  addc r13,r13
0d45bc  add r12,r12
0d45be  addc r13,r13
0d45c0  calls 0x098f4e
0d45c4  mov r14,r4
0d45c6  mov r12,#0xbfc
0d45ca  mov r13,#0x3d
0d45ce  calls 0x09749e
0d45d2  mov r12,#0x642
0d45d6  mov r13,#0x3d
0d45da  movbz r14,0xe2c0
0d45de  calls 0x09738c
0d45e2  mov r12,#0x8aa
0d45e6  mov r13,#0x3f
0d45ea  calls 0x097624
0d45ee  movbz r8,RL4
0d45f0  mov r12,r8
0d45f2  movbs r13,0x1dd3
0d45f6  calls 0x0984b2
0d45fa  mov r9,r4
0d45fc  cmp r9,#0x0
0d45fe  jmpr cc_SGE,0x0d4606
0d4600  movb 0xd2b5,0xff1c
0d4604  jmpr cc_UC,0x0d461c
0d4606  LAB_0d4606: cmp r9,#0x64
0d460a  jmpr cc_SLE,0x0d4616
0d460c  movb RL4,#0x64
0d4610  movb 0xd2b5,RL4
0d4614  jmpr cc_UC,0x0d461c
0d4616  LAB_0d4616: mov r4,r9
0d4618  movb 0xd2b5,RL4
0d461c  LAB_0d461c: movbz r4,0xd2b5
0d4620  cmp r4,#0x0
0d4622  jmpr cc_EQ,0x0d4648
0d4624  movbz r4,0xd2b5
0d4628  mov r2,#0x999a
0d462c  mulu r4,r2
0d462e  mov r5,0xfe0c
0d4632  mov r4,0xfe0e
0d4636  add r4,#0x8000
0d463a  addc r5,#0x0
0d463c  mov r4,r5
0d463e  mov r5,0xff1c
0d4642  movb 0xf555,RL4
0d4646  jmpr cc_UC,0x0d464e
0d4648  LAB_0d4648: movb RL4,#0x1
0d464a  movb 0xf555,RL4
0d464e  LAB_0d464e: jnb 0xfdf4.0x7,0x0d4656
0d4652  movb RL6,#0x0
0d4654  jmpr cc_UC,0x0d465a
0d4656  LAB_0d4656: movb RL6,0x19b9
0d465a  LAB_0d465a: movbz r12,RL6
0d465c  mov r13,#0x0
0d465e  mov r14,#0x28
0d4662  calls 0x098a74
0d4666  movb 0xd2b4,RL4
0d466a  movbz r4,RL4
0d466c  mov r2,#0x999a
0d4670  mulu r4,r2
0d4672  mov r5,0xfe0c
0d4676  mov r4,0xfe0e
0d467a  add r4,#0x8000
0d467e  addc r5,#0x0
0d4680  mov r4,r5
0d4682  mov r5,0xff1c
0d4686  movb 0xf556,RL4
0d468a  mov r6,[r0+]
0d468c  mov r8,[r0+]
0d468e  mov r9,[r0+]
0d4690  rets
*/
