// knk_ctrl_event_task @ 0c12e2  (362 bytes)

/* Task 0x0C (knock event bit 11): RPM-gradient transient filter 0xCDFA, hold timer 0xE204, bank
   dispatch 0c1556/0c261c, 4-cyl avg retard 0xE1FE */

void knk_ctrl_event_task(void)

{
  ushort uVar1;
  short sVar2;
  char cVar3;
  undefined1 uVar4;
  short sVar5;
  ushort uVar6;
  
  sVar5 = 0;
  uVar6 = v_eng_state_flags;
  if ((uVar6 & 0x200) == 0) {
    sVar2 = v_air_charge_deriv;
    if (sVar2 < 0) {
      sVar2 = v_air_charge_deriv;
      uVar6 = -sVar2;
    }
    else {
      uVar6 = v_air_charge_deriv;
    }
    DAT_00cdfe = uVar6;
    if (uVar6 <= DAT_0f1ada) {
      DAT_00cdfe = 0;
    }
    uVar6 = v_knk_rpm_grad_filt;
    uVar1 = DAT_00cdfe;
    v_knk_rpm_grad_filt =
         (short)((uint)uVar6 * (uint)DAT_0f1adc >> 8) +
         ((ushort)((uint)uVar1 * (uint)DAT_0f1add) >> 7 |
         (short)((uint)uVar1 * (uint)DAT_0f1add >> 0x10) << 9);
    uVar6 = PSW;
    if ((uVar6 & 2) != 0) {
      v_knk_rpm_grad_filt = 0xffff;
    }
  }
  else {
    DAT_00cdfe = 0;
    v_knk_rpm_grad_filt = 0;
  }
  uVar6 = v_eng_state_flags;
  if ((uVar6 & 0x200) == 0) {
    uVar6 = v_knk_flags_a;
    if ((uVar6 & 0x100) != 0) {
      DAT_00e204 = DAT_0f1ad8;
    }
    cVar3 = DAT_00e204;
    if (cVar3 == '\0') {
      uVar6 = v_knk_flags_a;
      v_knk_flags_a = uVar6 & 0xff7f;
    }
    else {
      uVar6 = v_knk_flags_a;
      v_knk_flags_a = uVar6 | 0x80;
      cVar3 = DAT_00e204;
      DAT_00e204 = cVar3 + -1;
    }
  }
  else {
    uVar6 = v_knk_flags_a;
    v_knk_flags_a = uVar6 & 0xff7f;
    DAT_00e204 = 0;
  }
  uVar6 = v_knk_flags_a;
  v_knk_flags_a = uVar6 & 0xfeff;
  sVar2 = DAT_00ce0c;
  if (sVar2 != 0) {
    DAT_00ce0c = sVar2 + -1;
  }
  sVar2 = DAT_00ce0e;
  if (sVar2 != 0) {
    DAT_00ce0e = sVar2 + -1;
  }
  sVar2 = DAT_00ce24;
  if (sVar2 != 0) {
    DAT_00ce24 = sVar2 + -1;
  }
  sVar2 = DAT_00ce26;
  if (sVar2 != 0) {
    DAT_00ce26 = sVar2 + -1;
  }
  DAT_00e203 = v_knk_cyl_idx + 2U;
  if (3 < (byte)(v_knk_cyl_idx + 2U)) {
    DAT_00e203 = v_knk_cyl_idx + -2;
  }
  if (v_knk_cyl_idx == '\0') {
    uVar6 = v_knk_flags_a;
    if ((uVar6 & 8) == 0) {
      knk_ctrl_bank1();
    }
    else {
      knk_eval_ch2();
    }
  }
  else if (v_knk_cyl_idx == '\x01') {
    uVar6 = v_knk_flags_a;
    if ((uVar6 & 0x10) == 0) {
      knk_ctrl_bank1();
    }
    else {
      knk_eval_ch2();
    }
  }
  else if (v_knk_cyl_idx == '\x02') {
    uVar6 = v_knk_flags_a;
    if ((uVar6 & 0x20) == 0) {
      knk_ctrl_bank1();
    }
    else {
      knk_eval_ch2();
    }
  }
  else if (v_knk_cyl_idx == '\x03') {
    uVar6 = v_knk_flags_a;
    if ((uVar6 & 0x40) == 0) {
      knk_ctrl_bank1();
    }
    else {
      knk_eval_ch2();
    }
  }
  uVar6 = 0;
  do {
    sVar5 = sVar5 + (char)(&v_knk_final_ret)[uVar6];
    uVar6 = uVar6 + 1;
  } while (uVar6 < 4);
  uVar4 = lib_div_s16_u16_rnd(sVar5,4);
  v_knk_avg_ret = uVar4;
  return;
}


/* ---- disassembly ----
0c12e2  mov [-r0],r9
0c12e4  mov [-r0],r8
0c12e6  mov r8,#0x0
0c12e8  jnb 0xfd30.0x9,0x0c12f6
0c12ec  mov 0xcdfe,0xff1c
0c12f0  mov 0xcdfa,0xff1c
0c12f4  jmpr cc_UC,0x0c135e
0c12f6  LAB_0c12f6: mov r4,0xd0de
0c12fa  cmp r4,#0x0
0c12fc  jmpr cc_SGE,0x0c1308
0c12fe  jmpr cc_UC,0x0c1300
0c1300  LAB_0c1300: mov r4,0xd0de
0c1304  neg r4
0c1306  jmpr cc_UC,0x0c130c
0c1308  LAB_0c1308: mov r4,0xd0de
0c130c  LAB_0c130c: mov 0xcdfe,r4
0c1310  cmp r4,0x1ada
0c1314  jmpr cc_UGT,0x0c131a
0c1316  mov 0xcdfe,0xff1c
0c131a  LAB_0c131a: mov r4,0xcdfa
0c131e  movbz r2,0x1adc
0c1322  mulu r4,r2
0c1324  mov r5,0xfe0c
0c1328  mov r4,0xfe0e
0c132c  movb RL4,RH4
0c132e  movb RH4,RL5
0c1330  shr r5,#0x8
0c1332  mov r5,0xcdfe
0c1336  mov r10,r4
0c1338  movbz r2,0x1add
0c133c  mulu r5,r2
0c133e  mov r5,0xfe0c
0c1342  mov r4,0xfe0e
0c1346  mov r2,r5
0c1348  shr r4,#0x7
0c134a  shr r5,#0x7
0c134c  shl r2,#0x9
0c134e  or r4,r2
0c1350  add r10,r4
0c1352  mov 0xcdfa,r10
0c1356  jnb 0xff10.0x1,0x0c135e
0c135a  mov 0xcdfa,0xff1e
0c135e  LAB_0c135e: jnb 0xfd30.0x9,0x0c136a
0c1362  bclr 0xfd46.0x7
0c1364  movb 0xe204,0xff1c
0c1368  jmpr cc_UC,0x0c1388
0c136a  LAB_0c136a: jnb 0xfd46.0x8,0x0c1376
0c136e  movb RL4,0x1ad8
0c1372  movb 0xe204,RL4
0c1376  LAB_0c1376: movb RL4,0xe204
0c137a  cmpb RL4,#0x0
0c137c  jmpr cc_NE,0x0c1382
0c137e  bclr 0xfd46.0x7
0c1380  jmpr cc_UC,0x0c1388
0c1382  LAB_0c1382: bset 0xfd46.0x7
0c1384  addb 0xe204,0xff1e
0c1388  LAB_0c1388: bclr 0xfd46.0x8
0c138a  mov r4,0xce0c
0c138e  cmp r4,#0x0
0c1390  jmpr cc_EQ,0x0c1398
0c1392  sub r4,#0x1
0c1394  mov 0xce0c,r4
0c1398  LAB_0c1398: mov r4,0xce0e
0c139c  cmp r4,#0x0
0c139e  jmpr cc_EQ,0x0c13a6
0c13a0  sub r4,#0x1
0c13a2  mov 0xce0e,r4
0c13a6  LAB_0c13a6: mov r4,0xce24
0c13aa  cmp r4,#0x0
0c13ac  jmpr cc_EQ,0x0c13b4
0c13ae  sub r4,#0x1
0c13b0  mov 0xce24,r4
0c13b4  LAB_0c13b4: mov r4,0xce26
0c13b8  cmp r4,#0x0
0c13ba  jmpr cc_EQ,0x0c13c2
0c13bc  sub r4,#0x1
0c13be  mov 0xce26,r4
0c13c2  LAB_0c13c2: movb RL4,0xf429
0c13c6  addb RL4,#0x2
0c13c8  movb 0xe203,RL4
0c13cc  cmpb RL4,#0x4
0c13ce  jmpr cc_C,0x0c13d6
0c13d0  subb RL4,#0x4
0c13d2  movb 0xe203,RL4
0c13d6  LAB_0c13d6: movb RL4,0xf429
0c13da  cmpb RL4,#0x0
0c13dc  jmpr cc_EQ,0x0c13ec
0c13de  cmpb RL4,#0x1
0c13e0  jmpr cc_EQ,0x0c13fc
0c13e2  cmpb RL4,#0x2
0c13e4  jmpr cc_EQ,0x0c140c
0c13e6  cmpb RL4,#0x3
0c13e8  jmpr cc_EQ,0x0c141c
0c13ea  jmpr cc_UC,0x0c142a
0c13ec  LAB_0c13ec: jb 0xfd46.0x3,0x0c13f6
0c13f0  calla cc_UC,0x0c1556
0c13f4  jmpr cc_UC,0x0c142a
0c13f6  LAB_0c13f6: calla cc_UC,0x0c261c
0c13fa  jmpr cc_UC,0x0c142a
0c13fc  LAB_0c13fc: jb 0xfd46.0x4,0x0c1406
0c1400  calla cc_UC,0x0c1556
0c1404  jmpr cc_UC,0x0c142a
0c1406  LAB_0c1406: calla cc_UC,0x0c261c
0c140a  jmpr cc_UC,0x0c142a
0c140c  LAB_0c140c: jb 0xfd46.0x5,0x0c1416
0c1410  calla cc_UC,0x0c1556
0c1414  jmpr cc_UC,0x0c142a
0c1416  LAB_0c1416: calla cc_UC,0x0c261c
0c141a  jmpr cc_UC,0x0c142a
0c141c  LAB_0c141c: jb 0xfd46.0x6,0x0c1426
0c1420  calla cc_UC,0x0c1556
0c1424  jmpr cc_UC,0x0c142a
0c1426  LAB_0c1426: calla cc_UC,0x0c261c
0c142a  LAB_0c142a: mov r9,#0x0
0c142c  LAB_0c142c: movb RL4,[r9+#0xe1fa]
0c1430  movbs r4,RL4
0c1432  add r8,r4
0c1434  add r9,#0x1
0c1436  cmp r9,#0x4
0c1438  jmpr cc_C,0x0c142c
0c143a  mov r12,r8
0c143c  mov r13,#0x4
0c143e  calls 0x0987fa
0c1442  movb 0xe1fe,RL4
0c1446  mov r8,[r0+]
0c1448  mov r9,[r0+]
0c144a  rets
*/
