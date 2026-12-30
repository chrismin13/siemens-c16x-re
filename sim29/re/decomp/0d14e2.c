// fuel_soak_fac_10ms @ 0d14e2  (234 bytes)

/* 10 ms engine-soak / restart fuel enrichment (called by 0d3c3a): computes 0xE2EF from soak time
   0xD24C/0xC2B0, ECT 0xE30E vs stored ECT 0xC284 (maps 936fe/93706/9370e/9371a); sets 0xFD66.8 when
   != 0x80 */

void fuel_soak_fac_10ms(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  byte bVar4;
  byte bVar5;
  char cVar6;
  undefined1 uVar7;
  short sVar8;
  
  uVar2 = v_mon_ped_flags2;
  if ((uVar2 & 0x200) == 0) {
    uVar2 = v_nvm_prev_run_time;
    if (uVar2 < DAT_0f1e06) {
      uVar7 = v_ect_at_stop;
      uVar3 = v_ect;
      sVar8 = lib_sub_u16_sat_s16(uVar7,uVar3);
      if (sVar8 + 0x40 <= (short)(ushort)DAT_0f1f3d) {
        uVar7 = v_ect;
        cVar6 = lib_map1d_u8_x8(0x76fe,uVar7);
        uVar2 = v_sys_cfg_flags;
        if ((uVar2 & 0x10) == 0) {
          v_fuel_soak_fac = cVar6;
        }
        else {
          uVar7 = v_ect;
          uVar7 = lib_map1d_u8_x8(0x771a,uVar7);
          cVar6 = lib_mul_s8_u8_shr7_sat((short)(char)(cVar6 + -0x80),uVar7);
          v_fuel_soak_fac = cVar6 + -0x80;
        }
        goto LAB_0d15b4;
      }
    }
    v_fuel_soak_fac = 0x80;
  }
  else {
    uVar1 = v_eng_soak_time;
    bVar4 = lib_map1d_u8_x16(0x7706,uVar1);
    uVar1 = v_nvm_prev_run_time;
    uVar7 = v_ect_at_stop;
    cVar6 = lib_map2d_u8_x16y8((short)&m_air_ve_ofs_overlap,uVar1,uVar7);
    uVar2 = v_sys_cfg_flags;
    if ((uVar2 & 0x10) == 0) {
      bVar5 = 0x80;
    }
    else {
      uVar7 = v_ect;
      bVar5 = lib_map1d_u8_x8(0x771a,uVar7);
    }
    sVar8 = lib_mul_s16_shr8_sat((short)(char)(cVar6 + -0x80) * (ushort)bVar4,(ushort)bVar5 << 2);
    v_fuel_soak_fac = (char)((ushort)(sVar8 + -0x8000) >> 8);
  }
LAB_0d15b4:
  cVar6 = v_fuel_soak_fac;
  if (cVar6 == -0x80) {
    uVar2 = v_mon_ped_flags2;
    v_mon_ped_flags2 = uVar2 & 0xfeff;
  }
  else {
    uVar2 = v_mon_ped_flags2;
    v_mon_ped_flags2 = uVar2 | 0x100;
  }
  return;
}


/* ---- disassembly ----
0d14e2  mov [-r0],r9
0d14e4  mov [-r0],r7
0d14e6  mov [-r0],r6
0d14e8  jnb 0xfd66.0x9,0x0d154a
0d14ec  mov r12,#0x7706
0d14f0  mov r13,0xd24c
0d14f4  calls 0x098116
0d14f8  movb RL7,RL4
0d14fa  mov r12,#0x770e
0d14fe  mov r13,0xc2b0
0d1502  movbz r14,0xc284
0d1506  calls 0x097f66
0d150a  addb RL4,#0x80
0d150e  movbs r9,RL4
0d1510  movbz r4,RL7
0d1512  mul r9,r4
0d1514  mov r9,0xfe0e
0d1518  jb 0xfdf4.0x4,0x0d1522
0d151c  movb RL7,#0x80
0d1520  jmpr cc_UC,0x0d1530
0d1522  LAB_0d1522: mov r12,#0x771a
0d1526  movbz r13,0xe30e
0d152a  calls 0x0979ca
0d152e  movb RL7,RL4
0d1530  LAB_0d1530: mov r12,r9
0d1532  movbz r13,RL7
0d1534  shl r13,#0x2
0d1536  calls 0x098d14
0d153a  mov r9,r4
0d153c  mov r4,#0x8000
0d1540  add r4,r9
0d1542  shr r4,#0x8
0d1544  movb 0xe2ef,RL4
0d1548  jmpr cc_UC,0x0d15b4
0d154a  LAB_0d154a: mov r4,0xc2b0
0d154e  cmp r4,0x1e06
0d1552  jmpr cc_NC,0x0d15ac
0d1554  movbz r12,0xc284
0d1558  movbz r13,0xe30e
0d155c  calls 0x098ffa
0d1560  add r4,#0x40
0d1564  movbz r5,0x1f3d
0d1568  cmp r4,r5
0d156a  jmpr cc_SGT,0x0d15ac
0d156c  mov r12,#0x76fe
0d1570  movbz r13,0xe30e
0d1574  calls 0x0979ca
0d1578  movb RL7,RL4
0d157a  jb 0xfdf4.0x4,0x0d1584
0d157e  movb 0xe2ef,RL7
0d1582  jmpr cc_UC,0x0d15b4
0d1584  LAB_0d1584: mov r12,#0x771a
0d1588  movbz r13,0xe30e
0d158c  calls 0x0979ca
0d1590  movbz r13,RL4
0d1592  movb RL4,#0x80
0d1596  addb RL4,RL7
0d1598  movbs r12,RL4
0d159a  calls 0x098d9a
0d159e  movb RL6,RL4
0d15a0  movb RL4,#0x80
0d15a4  addb RL4,RL6
0d15a6  movb 0xe2ef,RL4
0d15aa  jmpr cc_UC,0x0d15b4
0d15ac  LAB_0d15ac: movb RL4,#0x80
0d15b0  movb 0xe2ef,RL4
0d15b4  LAB_0d15b4: movb RL4,0xe2ef
0d15b8  cmpb RL4,#0x80
0d15bc  jmpr cc_NE,0x0d15c2
0d15be  bclr 0xfd66.0x8
0d15c0  jmpr cc_UC,0x0d15c4
0d15c2  LAB_0d15c2: bset 0xfd66.0x8
0d15c4  LAB_0d15c4: mov r6,[r0+]
0d15c6  mov r7,[r0+]
0d15c8  mov r9,[r0+]
0d15ca  rets
*/
