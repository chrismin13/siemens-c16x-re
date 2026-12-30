// odo_dist_10ms @ 0ab5ce  (256 bytes)

/* 10 ms (task 0x2F 0d2932): integrates v_vss_kmh 0xE39E into 0xC2BC (every 36000 -> increments
   32-bit NVM odometer 0xC2B8:BA) and integrates 0xD474 into 0..254 rolling distance 0xCA42 ->
   triplicated 0xE7A6..A8 (broadcast in CAN 0x420 B1) */

void odo_dist_10ms(void)

{
  short sVar1;
  ushort uVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  short sVar7;
  
  uVar2 = v_vss_tc_flags;
  if (((uVar2 & 0x10) == 0) &&
     ((uVar2 = v_can_rx_flags_c, (uVar2 & 8) == 0 || (uVar2 = v_o2_vss_flags, (uVar2 & 0x8000) == 0)
      ))) {
    bVar4 = v_vss_kmh;
    sVar1 = v_odo_sub_acc;
    v_odo_sub_acc = sVar1 + (ushort)bVar4;
    uVar6 = DAT_00d474;
    uVar5 = lib_rt_div_u32();
    DAT_00ca46 = uVar5;
    uVar6 = DAT_00ca44;
    uVar6 = lib_add_sat_u16(uVar6,uVar5);
    DAT_00ca40 = uVar6;
    sVar7 = lib_rt_div_u32();
    DAT_00ca48 = sVar7;
    DAT_00ca4a = 0;
    sVar1 = Ram00ca42;
    Ram00ca42 = sVar1 + sVar7;
    lib_rt_mul_32x32();
    sVar7 = lib_rt_div_u32();
    sVar1 = DAT_00ca40;
    DAT_00ca44 = sVar1 - sVar7;
    uVar2 = Ram00ca42;
    if (0xfe < uVar2) {
      Ram00ca42 = uVar2 - 0xff;
    }
    uVar3 = v_odo_roll_cnt;
    sys_triple8_write(0xe7a6,0xe7a7,0xe7a8,uVar3);
  }
  else {
    uVar2 = v_eng_state_flags;
    if ((((uVar2 & 0x100) == 0) && (uVar2 = v_eng_state_flags, (uVar2 & 0x200) == 0)) &&
       (uVar2 = v_eng_state_flags, (uVar2 & 0x400) == 0)) {
      sVar1 = v_odo_sub_acc;
      v_odo_sub_acc = sVar1 + (ushort)c_odo_vss_fault_inc;
    }
    sys_triple8_write(0xe7a6,0xe7a7,0xe7a8,0xff);
  }
  uVar2 = v_odo_sub_acc;
  if (36000 < uVar2) {
    sVar1 = v_odo_total_lo;
    v_odo_total_lo = sVar1 + 1;
    sVar7 = v_odo_total_hi;
    v_odo_total_hi = (sVar7 + 1) - (ushort)(sVar1 != -1);
    v_odo_sub_acc = uVar2 + 0x7360;
  }
  return;
}


/* ---- disassembly ----
0ab5ce  jb 0xfd8c.0x4,0x0ab5de
0ab5d2  mov r4,0xc94a
0ab5d6  jnb r4.0x3,0x0ab608
0ab5da  jnb 0xfd8a.0xf,0x0ab608
0ab5de  LAB_0ab5de: jb 0xfd30.0x8,0x0ab5f2
0ab5e2  jb 0xfd30.0x9,0x0ab5f2
0ab5e6  jb 0xfd30.0xa,0x0ab5f2
0ab5ea  movbz r4,0x21d1
0ab5ee  add 0xc2bc,r4
0ab5f2  LAB_0ab5f2: mov r12,#0xe7a6
0ab5f6  mov r13,#0xe7a7
0ab5fa  mov r14,#0xe7a8
0ab5fe  mov r15,#0xff
0ab602  calls 0x09aab2
0ab606  jmpr cc_UC,0x0ab6b2
0ab608  LAB_0ab608: movbz r4,0xe39e
0ab60c  add 0xc2bc,r4
0ab610  mov r4,0xd474
0ab614  mov r5,#0x0
0ab616  mov r2,r4
0ab618  shl r4,#0xd
0ab61a  shl r5,#0xd
0ab61c  shr r2,#0x3
0ab61e  or r5,r2
0ab620  mov r10,#0xe97
0ab624  mov r11,#0x0
0ab626  calls 0x0df670
0ab62a  mov 0xca46,r4
0ab62e  mov r12,0xca44
0ab632  mov r13,r4
0ab634  calls 0x09854e
0ab638  mov 0xca40,r4
0ab63c  mov r2,#0x53
0ab640  mulu r4,r2
0ab642  mov r5,0xfe0c
0ab646  mov r4,0xfe0e
0ab64a  mov r10,#0x14
0ab64e  mov r11,#0x0
0ab650  calls 0x0df670
0ab654  mov r4,r5
0ab656  mov r5,0xff1c
0ab65a  mov 0xca48,r4
0ab65e  mov 0xca4a,r5
0ab662  add 0xca42,r4
0ab666  mov r5,r4
0ab668  shl r5,#0x1
0ab66a  mov r4,0xff1c
0ab66e  mov r10,#0xa
0ab670  mov r11,#0x0
0ab672  calls 0x0df5ea
0ab676  mov r10,#0x53
0ab67a  mov r11,#0x0
0ab67c  calls 0x0df670
0ab680  mov r5,0xca40
0ab684  sub r5,r4
0ab686  mov 0xca44,r5
0ab68a  mov r4,0xca42
0ab68e  cmp r4,#0xff
0ab692  jmpr cc_C,0x0ab69c
0ab694  sub r4,#0xff
0ab698  mov 0xca42,r4
0ab69c  LAB_0ab69c: mov r12,#0xe7a6
0ab6a0  mov r13,#0xe7a7
0ab6a4  mov r14,#0xe7a8
0ab6a8  movb RL4,0xca42
0ab6ac  movbz r15,RL4
0ab6ae  calls 0x09aab2
0ab6b2  LAB_0ab6b2: mov r4,0xc2bc
0ab6b6  cmp r4,#0x8ca0
0ab6ba  jmpr cc_ULE,0x0ab6cc
0ab6bc  sub 0xc2b8,0xff1e
0ab6c0  subc 0xc2ba,0xff1e
0ab6c4  sub r4,#0x8ca0
0ab6c8  mov 0xc2bc,r4
0ab6cc  LAB_0ab6cc: rets
*/
