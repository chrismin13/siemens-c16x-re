// sys_l2_romtest_task @ 09aada  (520 bytes)

/* One step of the running ROM test (task 0x57): adds the next piece of program and calibration to
   the sums. After about 45 steps they must equal 0x901E0 (program) and 0x73EDC (calibration,
   skipped if 0x704C4 = 0xA5). Wrong: FD92.14 and restart code 8. One step every 40 ms, so a round
   takes about 1.9 s; every 10 ms in the first round after a restart with code 8 or 10. Changed
   calibrations need the right sum in 0x73EDC */

void sys_l2_romtest_task(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  short sVar6;
  
  if ((DAT_00cf02 != '\0') &&
     (((v_rstcnt_a != '\b' && (v_rstcnt_a != '\n')) || ((DAT_00fd92 & 0x8000) == 0)))) {
    DAT_00cf02 = DAT_00cf02 + -1;
    return;
  }
  if (DAT_00cf01 < 2) {
    uVar2 = *(ushort *)((uint3)DAT_00cf01 * 8 + 0x901f4);
    uVar3 = uVar2 - DAT_00e7b0;
    uVar4 = *(short *)((uint3)DAT_00cf01 * 8 + 0x901f6) - DAT_00e7b2;
    uVar2 = (ushort)(uVar2 < DAT_00e7b0);
    if (uVar4 - uVar2 == (ushort)(uVar3 < DAT_00e7b4) && uVar3 == DAT_00e7b4 ||
        uVar4 == uVar2 && uVar3 < DAT_00e7b4) {
      sys_sum32_words(DAT_00e7b0,DAT_00e7b2,uVar3 >> 1,0xe7ac);
      DAT_00cf01 = DAT_00cf01 + 1;
      if (DAT_00cf01 < 2) {
        DAT_00e7b0 = *(ushort *)((uint3)DAT_00cf01 * 8 + 0x901f0);
        DAT_00e7b2 = *(short *)((uint3)DAT_00cf01 * 8 + 0x901f2);
      }
    }
    else {
      sys_sum32_words(DAT_00e7b0,DAT_00e7b2,DAT_00e7b4 >> 1,0xe7ac);
      uVar2 = DAT_00e7b4 >> 1;
      bVar1 = CARRY2(DAT_00e7b0,uVar2 * 2);
      DAT_00e7b0 = DAT_00e7b0 + uVar2 * 2;
      DAT_00e7b2 = DAT_00e7b2 + (ushort)CARRY2(uVar2,uVar2) + (ushort)bVar1;
    }
  }
  if (DAT_00cf03 < 2) {
    uVar2 = *(ushort *)((uint3)DAT_00cf03 * 8 + 0x90204);
    uVar3 = uVar2 - DAT_00e7be;
    uVar4 = *(short *)((uint3)DAT_00cf03 * 8 + 0x90206) - DAT_00e7c0;
    uVar2 = (ushort)(uVar2 < DAT_00e7be);
    if (uVar4 - uVar2 == (ushort)(uVar3 < DAT_00e7c2) && uVar3 == DAT_00e7c2 ||
        uVar4 == uVar2 && uVar3 < DAT_00e7c2) {
      sys_sum32_words(DAT_00e7be,DAT_00e7c0,uVar3 >> 1,0xe7ba);
      DAT_00cf03 = DAT_00cf03 + 1;
      if (DAT_00cf03 < 2) {
        DAT_00e7be = *(ushort *)((uint3)DAT_00cf03 * 8 + 0x90200);
        DAT_00e7c0 = *(short *)((uint3)DAT_00cf03 * 8 + 0x90202);
      }
    }
    else {
      sys_sum32_words(DAT_00e7be,DAT_00e7c0,DAT_00e7c2 >> 1,0xe7ba);
      uVar2 = DAT_00e7c2 >> 1;
      bVar1 = CARRY2(DAT_00e7be,uVar2 * 2);
      DAT_00e7be = DAT_00e7be + uVar2 * 2;
      DAT_00e7c0 = DAT_00e7c0 + (ushort)CARRY2(uVar2,uVar2) + (ushort)bVar1;
    }
  }
  if ((DAT_00cf01 == 2) && (DAT_00cf03 == 2)) {
    DAT_00e7b6 = DAT_00e7ba;
    DAT_00e7b8 = DAT_00e7bc;
    sVar5 = (DAT_00e7ae - DAT_0901e2) - (ushort)(v_l2_romtest_sum < prog_mon_rom_sum);
    sVar6 = DAT_00e7bc;
    if ((sVar5 != 0 || v_l2_romtest_sum - prog_mon_rom_sum != 0) ||
       ((sVar6 = (DAT_00e7bc - DAT_073ede) - (ushort)(DAT_00e7ba < c_mon_cal_sum),
        sVar6 != 0 || DAT_00e7ba != c_mon_cal_sum && (c_mon_rom_test_bypass != -0x5b)))) {
      DAT_00fd92 = DAT_00fd92 | 0x4000;
      sys_wdm_error_reset(8,sVar6,v_l2_romtest_sum - prog_mon_rom_sum,sVar5);
    }
    DAT_00fd92 = DAT_00fd92 & 0x7fff;
    DAT_00e7b0 = prog_mon_rom_regions;
    DAT_00e7b2 = DAT_0901f2;
    DAT_00e7be = uRam090200;
    DAT_00e7c0 = sRam090202;
    v_l2_romtest_sum = 0xa5a5;
    DAT_00e7ae = -0x5a5b;
    DAT_00e7ba = 0xa5a5;
    DAT_00e7bc = -0x5a5b;
    DAT_00cf01 = 0;
    DAT_00cf03 = 0;
  }
  if (DAT_00cf09 == '\x03') {
    DAT_00cf09 = '\x03';
    v_mon_alive_bits = v_mon_alive_bits & 0xffdf | ((v_mon_alive_bits & 0x2000) >> 0xd ^ 1) << 5;
  }
  DAT_00cf02 = 3;
  return;
}


/* ---- disassembly ----
09aada  movb RL1,0xcf02
09aade  jmpr cc_EQ,0x09aafa
09aae0  movb RL2,0xe7e1
09aae4  cmpb RL2,#0x8
09aae8  jmpr cc_EQ,0x09aaf2
09aaea  cmpb RL2,#0xa
09aaee  jmpa cc_NE,0x09acdc
09aaf2  LAB_09aaf2: jb 0xfd92.0xf,0x09aafa
09aaf6  jmpa cc_UC,0x09acdc
09aafa  LAB_09aafa: movb RL1,0xcf01
09aafe  cmpb RL1,#0x2
09ab00  jmpa cc_NC,0x09ab94
09ab04  movbz r14,RL1
09ab06  shl r14,#0x3
09ab08  mov r12,[r14+#0x81f4]
09ab0c  mov r13,[r14+#0x81f6]
09ab10  mov r14,0xe7b0
09ab14  mov r15,0xe7b2
09ab18  sub r12,r14
09ab1a  subc r13,r15
09ab1c  mov r2,r12
09ab1e  mov r3,r13
09ab20  mov r4,0xe7b4
09ab24  mov r5,#0x0
09ab26  sub r2,r4
09ab28  subc r3,r5
09ab2a  jmpr cc_ULE,0x09ab52
09ab2c  mov r12,r14
09ab2e  mov r13,r15
09ab30  mov r14,r4
09ab32  shr r14,#0x1
09ab34  mov r15,#0xe7ac
09ab38  calls 0x09ace2
09ab3c  mov r12,0xe7b4
09ab40  shr r12,#0x1
09ab42  mov r13,#0x0
09ab44  add r12,r12
09ab46  addc r13,r13
09ab48  add 0xe7b0,r12
09ab4c  addc 0xe7b2,r13
09ab50  jmpr cc_UC,0x09ab94
09ab52  LAB_09ab52: mov r14,r12
09ab54  mov r15,r13
09ab56  mov r12,0xe7b0
09ab5a  mov r13,0xe7b2
09ab5e  mov r1,r13
09ab60  mov r13,r15
09ab62  mov r2,r12
09ab64  mov r12,r14
09ab66  shr r14,#0x1
09ab68  mov r15,#0xe7ac
09ab6c  mov r12,r2
09ab6e  mov r13,r1
09ab70  calls 0x09ace2
09ab74  subb 0xcf01,0xff1e
09ab78  movb RL1,0xcf01
09ab7c  cmpb RL1,#0x2
09ab7e  jmpr cc_NC,0x09ab94
09ab80  movbz r12,RL1
09ab82  shl r12,#0x3
09ab84  mov r13,[r12+#0x81f0]
09ab88  mov r14,[r12+#0x81f2]
09ab8c  mov 0xe7b0,r13
09ab90  mov 0xe7b2,r14
09ab94  LAB_09ab94: movb RL1,0xcf03
09ab98  cmpb RL1,#0x2
09ab9a  jmpa cc_NC,0x09ac2e
09ab9e  movbz r14,RL1
09aba0  shl r14,#0x3
09aba2  mov r12,[r14+#0x8204]
09aba6  mov r13,[r14+#0x8206]
09abaa  mov r14,0xe7be
09abae  mov r15,0xe7c0
09abb2  sub r12,r14
09abb4  subc r13,r15
09abb6  mov r2,r12
09abb8  mov r3,r13
09abba  mov r4,0xe7c2
09abbe  mov r5,#0x0
09abc0  sub r2,r4
09abc2  subc r3,r5
09abc4  jmpr cc_ULE,0x09abec
09abc6  mov r12,r14
09abc8  mov r13,r15
09abca  mov r14,r4
09abcc  shr r14,#0x1
09abce  mov r15,#0xe7ba
09abd2  calls 0x09ace2
09abd6  mov r12,0xe7c2
09abda  shr r12,#0x1
09abdc  mov r13,#0x0
09abde  add r12,r12
09abe0  addc r13,r13
09abe2  add 0xe7be,r12
09abe6  addc 0xe7c0,r13
09abea  jmpr cc_UC,0x09ac2e
09abec  LAB_09abec: mov r14,r12
09abee  mov r15,r13
09abf0  mov r12,0xe7be
09abf4  mov r13,0xe7c0
09abf8  mov r1,r13
09abfa  mov r13,r15
09abfc  mov r2,r12
09abfe  mov r12,r14
09ac00  shr r14,#0x1
09ac02  mov r15,#0xe7ba
09ac06  mov r12,r2
09ac08  mov r13,r1
09ac0a  calls 0x09ace2
09ac0e  subb 0xcf03,0xff1e
09ac12  movb RL1,0xcf03
09ac16  cmpb RL1,#0x2
09ac18  jmpr cc_NC,0x09ac2e
09ac1a  movbz r12,RL1
09ac1c  shl r12,#0x3
09ac1e  mov r13,[r12+#0x8200]
09ac22  mov r14,[r12+#0x8202]
09ac26  mov 0xe7be,r13
09ac2a  mov 0xe7c0,r14
09ac2e  LAB_09ac2e: movb RL1,0xcf01
09ac32  cmpb RL1,#0x2
09ac34  jmpa cc_NE,0x09acc2
09ac38  movb RL2,0xcf03
09ac3c  cmpb RL2,#0x2
09ac3e  jmpa cc_NE,0x09acc2
09ac42  mov r12,0xe7ba
09ac46  mov r13,0xe7bc
09ac4a  mov 0xe7b6,r12
09ac4e  mov 0xe7b8,r13
09ac52  mov r14,0xe7ac
09ac56  mov r15,0xe7ae
09ac5a  sub r14,0x81e0
09ac5e  subc r15,0x81e2
09ac62  jmpr cc_NE,0x09ac78
09ac64  sub r12,0x3edc
09ac68  subc r13,0x3ede
09ac6c  jmpr cc_EQ,0x09ac80
09ac6e  movb RL3,0x4c4
09ac72  cmpb RL3,#0xa5
09ac76  jmpr cc_EQ,0x09ac80
09ac78  LAB_09ac78: bset 0xfd92.0xe
09ac7a  mov r12,#0x8
09ac7c  calls 0x09a2fa
09ac80  LAB_09ac80: bclr 0xfd92.0xf
09ac82  mov r12,0x81f0
09ac86  mov r13,0x81f2
09ac8a  mov 0xe7b0,r12
09ac8e  mov 0xe7b2,r13
09ac92  mov r14,0x8200
09ac96  mov r15,0x8202
09ac9a  mov 0xe7be,r14
09ac9e  mov 0xe7c0,r15
09aca2  mov r1,#0xa5a5
09aca6  mov r2,#0xa5a5
09acaa  mov 0xe7ac,r1
09acae  mov 0xe7ae,r2
09acb2  mov 0xe7ba,r1
09acb6  mov 0xe7bc,r2
09acba  movb 0xcf01,0xff1c
09acbe  movb 0xcf03,0xff1c
09acc2  LAB_09acc2: movb RL1,0xcf09
09acc6  cmpb RL1,#0x3
09acc8  jmpr cc_NE,0x09acd4
09acca  movb RL2,#0x3
09accc  movb 0xcf09,RL2
09acd0  bmovn 0xfdee.0x5,0xfdee.0xd
09acd4  LAB_09acd4: movb RL1,#0x3
09acd6  movb 0xcf02,RL1
09acda  rets
09acdc  LAB_09acdc: addb 0xcf02,0xff1e
09ace0  rets
*/
