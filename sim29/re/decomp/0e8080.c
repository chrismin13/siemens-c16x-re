// sys_l2_romtest_step @ 0e8080  (510 bytes)

/* Incremental Level-2 ROM test (called from task 0x2E 0d2928 every 4 passes = 40 ms): sums prog
   regions vs 0x90280 and cal regions vs 0xF3FFC (bypassed if cal 0xF22A0==0xA5); mismatch calls
   sys_wdm_fault_reset(8); toggles flow bit 0xFDBE.5 */

void sys_l2_romtest_step(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  byte bVar8;
  char cVar9;
  
  cVar9 = DAT_00e3c1;
  if ((cVar9 != '\0') &&
     (((cVar9 = v_wdm_last_fault, cVar9 != '\b' && (cVar9 != '\n')) ||
      (uVar1 = DAT_00fd98, (uVar1 & 0x8000) == 0)))) {
    cVar9 = DAT_00e3c1;
    DAT_00e3c1 = cVar9 + -1;
    return;
  }
  bVar8 = DAT_00e3c0;
  if (bVar8 < 3) {
    uVar1 = *(ushort *)((uint3)bVar8 * 8 + 0x90294);
    uVar5 = DAT_00d4c2;
    sVar4 = DAT_00d4c4;
    uVar2 = uVar1 - uVar5;
    uVar3 = *(short *)((uint3)bVar8 * 8 + 0x90296) - sVar4;
    uVar1 = (ushort)(uVar1 < uVar5);
    uVar5 = DAT_00d4c6;
    if (uVar3 == uVar1 && (uVar3 != uVar1 || uVar2 <= uVar5)) {
      uVar6 = DAT_00d4c2;
      uVar7 = DAT_00d4c4;
      sys_word_sum32(uVar6,uVar7,uVar2 >> 1,0xd4be);
      cVar9 = DAT_00e3c0;
      DAT_00e3c0 = cVar9 + '\x01';
      bVar8 = DAT_00e3c0;
      if (bVar8 < 3) {
        DAT_00d4c2 = *(undefined2 *)((uint3)bVar8 * 8 + 0x90290);
        DAT_00d4c4 = *(undefined2 *)((uint3)bVar8 * 8 + 0x90292);
      }
    }
    else {
      uVar6 = DAT_00d4c2;
      uVar7 = DAT_00d4c4;
      uVar1 = DAT_00d4c6;
      sys_word_sum32(uVar6,uVar7,uVar1 >> 1,0xd4be);
      uVar2 = DAT_00d4c6;
      uVar1 = DAT_00d4c2;
      DAT_00d4c2 = uVar1 + (uVar2 & 0xfffe);
      sVar4 = DAT_00d4c4;
      DAT_00d4c4 = sVar4 + (ushort)CARRY2(uVar1,uVar2 & 0xfffe);
    }
  }
  bVar8 = DAT_00e3c2;
  if (bVar8 < 2) {
    uVar1 = *(ushort *)((uint3)bVar8 * 8 + 0x902ac);
    uVar5 = DAT_00d4d0;
    sVar4 = DAT_00d4d2;
    uVar2 = uVar1 - uVar5;
    uVar3 = *(short *)((uint3)bVar8 * 8 + 0x902ae) - sVar4;
    uVar1 = (ushort)(uVar1 < uVar5);
    uVar5 = DAT_00d4d4;
    if (uVar3 == uVar1 && (uVar3 != uVar1 || uVar2 <= uVar5)) {
      uVar6 = DAT_00d4d0;
      uVar7 = DAT_00d4d2;
      sys_word_sum32(uVar6,uVar7,uVar2 >> 1,0xd4cc);
      cVar9 = DAT_00e3c2;
      DAT_00e3c2 = cVar9 + '\x01';
      bVar8 = DAT_00e3c2;
      if (bVar8 < 2) {
        DAT_00d4d0 = *(undefined2 *)((uint3)bVar8 * 8 + 0x902a8);
        DAT_00d4d2 = *(undefined2 *)((uint3)bVar8 * 8 + 0x902aa);
      }
    }
    else {
      uVar6 = DAT_00d4d0;
      uVar7 = DAT_00d4d2;
      uVar1 = DAT_00d4d4;
      sys_word_sum32(uVar6,uVar7,uVar1 >> 1,0xd4cc);
      uVar2 = DAT_00d4d4;
      uVar1 = DAT_00d4d0;
      DAT_00d4d0 = uVar1 + (uVar2 & 0xfffe);
      sVar4 = DAT_00d4d2;
      DAT_00d4d2 = sVar4 + (ushort)CARRY2(uVar1,uVar2 & 0xfffe);
    }
  }
  cVar9 = DAT_00e3c0;
  if ((cVar9 != '\x03') || (cVar9 = DAT_00e3c2, cVar9 != '\x02')) goto LAB_0e825a;
  uVar6 = v_l2_cal_sum;
  uVar7 = DAT_00d4ce;
  DAT_00d4c8 = uVar6;
  DAT_00d4ca = uVar7;
  uVar1 = v_l2_prog_sum;
  sVar4 = DAT_00d4c0;
  if (sVar4 - DAT_090282 == (ushort)(uVar1 < prog_l2_checksum_hdr) && uVar1 == prog_l2_checksum_hdr)
  {
    uVar1 = DAT_00d4c8;
    sVar4 = DAT_00d4ca;
    if ((sVar4 - DAT_0f3ffe != (ushort)(uVar1 < c_l2_cal_checksum) || uVar1 != c_l2_cal_checksum) &&
       (c_l2_cal_cks_bypass != -0x5b)) goto LAB_0e8208;
  }
  else {
LAB_0e8208:
    uVar1 = DAT_00fd98;
    DAT_00fd98 = uVar1 | 0x4000;
    sys_wdm_fault_reset(8);
  }
  uVar1 = DAT_00fd98;
  DAT_00fd98 = uVar1 & 0x7fff;
  DAT_00d4c2 = prog_l2_romtest_regions;
  DAT_00d4c4 = DAT_090292;
  DAT_00d4d0 = prog_mon_cal_regions;
  DAT_00d4d2 = DAT_0902aa;
  v_l2_prog_sum = prog_mon_rom_seed;
  DAT_00d4c0 = PTR_DAT_090286._0_2_;
  v_l2_cal_sum = prog_mon_cal_seed;
  DAT_00d4ce = PTR_DAT_09028c._0_2_;
  DAT_00e3c0 = 0;
  DAT_00e3c2 = 0;
LAB_0e825a:
  cVar9 = DAT_00e3c8;
  if (cVar9 == '\x03') {
    DAT_00e3c8 = 3;
    uVar6 = v_mon_alive_bits;
    uVar1 = v_mon_alive_bits;
    uVar2 = v_mon_alive_bits;
    v_mon_alive_bits = uVar2 & 0xffdf | ((uVar1 & 0x2000) >> 0xd ^ 1) << 5;
  }
  DAT_00e3c1 = 3;
  return;
}


/* ---- disassembly ----
0e8080  mov [-r0],r9
0e8082  mov [-r0],r8
0e8084  movb RL4,0xe3c1
0e8088  cmpb RL4,#0x0
0e808a  jmpr cc_EQ,0x0e80a6
0e808c  movb RL5,0xe7d6
0e8090  cmpb RL5,#0x8
0e8094  jmpr cc_EQ,0x0e809e
0e8096  cmpb RL5,#0xa
0e809a  jmpa cc_NE,0x0e8274
0e809e  LAB_0e809e: jb 0xfd98.0xf,0x0e80a6
0e80a2  jmpa cc_UC,0x0e8274
0e80a6  LAB_0e80a6: movb RL4,0xe3c0
0e80aa  cmpb RL4,#0x3
0e80ac  jmpr cc_NC,0x0e8130
0e80ae  movbz r4,RL4
0e80b0  shl r4,#0x3
0e80b2  mov r8,[r4+#0x4294]
0e80b6  mov r9,[r4+#0x4296]
0e80ba  mov r4,0xd4c2
0e80be  mov r5,0xd4c4
0e80c2  sub r8,r4
0e80c4  subc r9,r5
0e80c6  mov r4,0xd4c6
0e80ca  mov r5,#0x0
0e80cc  sub r4,r8
0e80ce  subc r5,r9
0e80d0  jmpr cc_NC,0x0e80fc
0e80d2  mov r12,0xd4c2
0e80d6  mov r13,0xd4c4
0e80da  mov r14,0xd4c6
0e80de  shr r14,#0x1
0e80e0  mov r15,#0xd4be
0e80e4  calls 0x0e827e
0e80e8  mov r4,0xd4c6
0e80ec  shr r4,#0x1
0e80ee  shl r4,#0x1
0e80f0  mov r5,#0x0
0e80f2  add 0xd4c2,r4
0e80f6  addc 0xd4c4,r5
0e80fa  jmpr cc_UC,0x0e8130
0e80fc  LAB_0e80fc: mov r12,0xd4c2
0e8100  mov r13,0xd4c4
0e8104  mov r14,r8
0e8106  shr r14,#0x1
0e8108  mov r15,#0xd4be
0e810c  calls 0x0e827e
0e8110  subb 0xe3c0,0xff1e
0e8114  movb RL4,0xe3c0
0e8118  cmpb RL4,#0x3
0e811a  jmpr cc_NC,0x0e8130
0e811c  movbz r4,RL4
0e811e  shl r4,#0x3
0e8120  mov r10,[r4+#0x4290]
0e8124  mov r11,[r4+#0x4292]
0e8128  mov 0xd4c2,r10
0e812c  mov 0xd4c4,r11
0e8130  LAB_0e8130: movb RL4,0xe3c2
0e8134  cmpb RL4,#0x2
0e8136  jmpr cc_NC,0x0e81ba
0e8138  movbz r4,RL4
0e813a  shl r4,#0x3
0e813c  mov r8,[r4+#0x42ac]
0e8140  mov r9,[r4+#0x42ae]
0e8144  mov r4,0xd4d0
0e8148  mov r5,0xd4d2
0e814c  sub r8,r4
0e814e  subc r9,r5
0e8150  mov r4,0xd4d4
0e8154  mov r5,#0x0
0e8156  sub r4,r8
0e8158  subc r5,r9
0e815a  jmpr cc_NC,0x0e8186
0e815c  mov r12,0xd4d0
0e8160  mov r13,0xd4d2
0e8164  mov r14,0xd4d4
0e8168  shr r14,#0x1
0e816a  mov r15,#0xd4cc
0e816e  calls 0x0e827e
0e8172  mov r4,0xd4d4
0e8176  shr r4,#0x1
0e8178  shl r4,#0x1
0e817a  mov r5,#0x0
0e817c  add 0xd4d0,r4
0e8180  addc 0xd4d2,r5
0e8184  jmpr cc_UC,0x0e81ba
0e8186  LAB_0e8186: mov r12,0xd4d0
0e818a  mov r13,0xd4d2
0e818e  mov r14,r8
0e8190  shr r14,#0x1
0e8192  mov r15,#0xd4cc
0e8196  calls 0x0e827e
0e819a  subb 0xe3c2,0xff1e
0e819e  movb RL4,0xe3c2
0e81a2  cmpb RL4,#0x2
0e81a4  jmpr cc_NC,0x0e81ba
0e81a6  movbz r4,RL4
0e81a8  shl r4,#0x3
0e81aa  mov r10,[r4+#0x42a8]
0e81ae  mov r11,[r4+#0x42aa]
0e81b2  mov 0xd4d0,r10
0e81b6  mov 0xd4d2,r11
0e81ba  LAB_0e81ba: movb RL4,0xe3c0
0e81be  cmpb RL4,#0x3
0e81c0  jmpr cc_NE,0x0e825a
0e81c2  movb RL5,0xe3c2
0e81c6  cmpb RL5,#0x2
0e81c8  jmpr cc_NE,0x0e825a
0e81ca  mov r4,0xd4cc
0e81ce  mov r5,0xd4ce
0e81d2  mov 0xd4c8,r4
0e81d6  mov 0xd4ca,r5
0e81da  mov r4,0xd4be
0e81de  mov r5,0xd4c0
0e81e2  sub r4,0x4280
0e81e6  subc r5,0x4282
0e81ea  jmpr cc_NE,0x0e8208
0e81ec  mov r4,0xd4c8
0e81f0  mov r5,0xd4ca
0e81f4  sub r4,0x3ffc
0e81f8  subc r5,0x3ffe
0e81fc  jmpr cc_EQ,0x0e8210
0e81fe  movb RL4,0x22a0
0e8202  cmpb RL4,#0xa5
0e8206  jmpr cc_EQ,0x0e8210
0e8208  LAB_0e8208: bset 0xfd98.0xe
0e820a  mov r12,#0x8
0e820c  calls 0x0e7796
0e8210  LAB_0e8210: bclr 0xfd98.0xf
0e8212  mov r4,0x4290
0e8216  mov r5,0x4292
0e821a  mov 0xd4c2,r4
0e821e  mov 0xd4c4,r5
0e8222  mov r4,0x42a8
0e8226  mov r5,0x42aa
0e822a  mov 0xd4d0,r4
0e822e  mov 0xd4d2,r5
0e8232  mov r4,0x4284
0e8236  mov r5,0x4286
0e823a  mov 0xd4be,r4
0e823e  mov 0xd4c0,r5
0e8242  mov r4,0x428a
0e8246  mov r5,0x428c
0e824a  mov 0xd4cc,r4
0e824e  mov 0xd4ce,r5
0e8252  movb 0xe3c0,0xff1c
0e8256  movb 0xe3c2,0xff1c
0e825a  LAB_0e825a: movb RL4,0xe3c8
0e825e  cmpb RL4,#0x3
0e8260  jmpr cc_NE,0x0e826c
0e8262  movb RL5,#0x3
0e8264  movb 0xe3c8,RL5
0e8268  bmovn 0xfdbe.0x5,0xfdbe.0xd
0e826c  LAB_0e826c: movb RL4,#0x3
0e826e  movb 0xe3c1,RL4
0e8272  jmpr cc_UC,0x0e8278
0e8274  LAB_0e8274: addb 0xe3c1,0xff1e
0e8278  LAB_0e8278: mov r8,[r0+]
0e827a  mov r9,[r0+]
0e827c  rets
*/
