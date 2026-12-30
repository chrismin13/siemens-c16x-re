// knk_timers_10ms @ 0c144c  (254 bytes)

/* 10ms Q2 (task 0x2E 0d2928): decrements 8 knock recovery timers 0xCE10..0xCE1E (10ms) and 8 diag
   timers 0xE208..0xE20B/0xE221..0xE224 (500ms via 0xFD48.6) */

void knk_timers_10ms(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = v_knk_flags_b;
  if ((uVar3 & 0x20) != 0) {
    uVar3 = v_knk_flags_b;
    v_knk_flags_b = uVar3 & 0xffdf;
    sVar1 = v_knk_recov_tmrs;
    if (sVar1 != 0) {
      v_knk_recov_tmrs = sVar1 + -1;
      uVar3 = v_knk_flags_b;
      v_knk_flags_b = uVar3 | 0x20;
    }
    sVar1 = DAT_00ce12;
    if (sVar1 != 0) {
      DAT_00ce12 = sVar1 + -1;
      uVar3 = v_knk_flags_b;
      v_knk_flags_b = uVar3 | 0x20;
    }
    sVar1 = DAT_00ce14;
    if (sVar1 != 0) {
      DAT_00ce14 = sVar1 + -1;
      uVar3 = v_knk_flags_b;
      v_knk_flags_b = uVar3 | 0x20;
    }
    sVar1 = DAT_00ce16;
    if (sVar1 != 0) {
      DAT_00ce16 = sVar1 + -1;
      uVar3 = v_knk_flags_b;
      v_knk_flags_b = uVar3 | 0x20;
    }
    sVar1 = DAT_00ce18;
    if (sVar1 != 0) {
      DAT_00ce18 = sVar1 + -1;
      uVar3 = v_knk_flags_b;
      v_knk_flags_b = uVar3 | 0x20;
    }
    sVar1 = DAT_00ce1a;
    if (sVar1 != 0) {
      DAT_00ce1a = sVar1 + -1;
      uVar3 = v_knk_flags_b;
      v_knk_flags_b = uVar3 | 0x20;
    }
    sVar1 = DAT_00ce1c;
    if (sVar1 != 0) {
      DAT_00ce1c = sVar1 + -1;
      uVar3 = v_knk_flags_b;
      v_knk_flags_b = uVar3 | 0x20;
    }
    sVar1 = DAT_00ce1e;
    if (sVar1 != 0) {
      DAT_00ce1e = sVar1 + -1;
      uVar3 = v_knk_flags_b;
      v_knk_flags_b = uVar3 | 0x20;
    }
  }
  uVar3 = v_knk_flags_b;
  if ((uVar3 & 0x40) != 0) {
    uVar3 = v_knk_flags_b;
    v_knk_flags_b = uVar3 & 0xffbf;
    cVar2 = DAT_00e208;
    if (cVar2 != '\0') {
      DAT_00e208 = cVar2 + -1;
    }
    cVar2 = DAT_00e209;
    if (cVar2 != '\0') {
      DAT_00e209 = cVar2 + -1;
    }
    cVar2 = DAT_00e20a;
    if (cVar2 != '\0') {
      DAT_00e20a = cVar2 + -1;
    }
    cVar2 = DAT_00e20b;
    if (cVar2 != '\0') {
      DAT_00e20b = cVar2 + -1;
    }
    cVar2 = DAT_00e221;
    if (cVar2 != '\0') {
      DAT_00e221 = cVar2 + -1;
    }
    cVar2 = DAT_00e222;
    if (cVar2 != '\0') {
      DAT_00e222 = cVar2 + -1;
    }
    cVar2 = DAT_00e223;
    if (cVar2 != '\0') {
      DAT_00e223 = cVar2 + -1;
    }
    cVar2 = DAT_00e224;
    if (cVar2 != '\0') {
      DAT_00e224 = cVar2 + -1;
    }
  }
  return;
}


/* ---- disassembly ----
0c144c  jnb 0xfd48.0x5,0x0c14d2
0c1450  bclr 0xfd48.0x5
0c1452  mov r4,0xce10
0c1456  cmp r4,#0x0
0c1458  jmpr cc_EQ,0x0c1462
0c145a  sub r4,#0x1
0c145c  mov 0xce10,r4
0c1460  bset 0xfd48.0x5
0c1462  LAB_0c1462: mov r4,0xce12
0c1466  cmp r4,#0x0
0c1468  jmpr cc_EQ,0x0c1472
0c146a  sub r4,#0x1
0c146c  mov 0xce12,r4
0c1470  bset 0xfd48.0x5
0c1472  LAB_0c1472: mov r4,0xce14
0c1476  cmp r4,#0x0
0c1478  jmpr cc_EQ,0x0c1482
0c147a  sub r4,#0x1
0c147c  mov 0xce14,r4
0c1480  bset 0xfd48.0x5
0c1482  LAB_0c1482: mov r4,0xce16
0c1486  cmp r4,#0x0
0c1488  jmpr cc_EQ,0x0c1492
0c148a  sub r4,#0x1
0c148c  mov 0xce16,r4
0c1490  bset 0xfd48.0x5
0c1492  LAB_0c1492: mov r4,0xce18
0c1496  cmp r4,#0x0
0c1498  jmpr cc_EQ,0x0c14a2
0c149a  sub r4,#0x1
0c149c  mov 0xce18,r4
0c14a0  bset 0xfd48.0x5
0c14a2  LAB_0c14a2: mov r4,0xce1a
0c14a6  cmp r4,#0x0
0c14a8  jmpr cc_EQ,0x0c14b2
0c14aa  sub r4,#0x1
0c14ac  mov 0xce1a,r4
0c14b0  bset 0xfd48.0x5
0c14b2  LAB_0c14b2: mov r4,0xce1c
0c14b6  cmp r4,#0x0
0c14b8  jmpr cc_EQ,0x0c14c2
0c14ba  sub r4,#0x1
0c14bc  mov 0xce1c,r4
0c14c0  bset 0xfd48.0x5
0c14c2  LAB_0c14c2: mov r4,0xce1e
0c14c6  cmp r4,#0x0
0c14c8  jmpr cc_EQ,0x0c14d2
0c14ca  sub r4,#0x1
0c14cc  mov 0xce1e,r4
0c14d0  bset 0xfd48.0x5
0c14d2  LAB_0c14d2: jnb 0xfd48.0x6,0x0c1548
0c14d6  bclr 0xfd48.0x6
0c14d8  movb RL4,0xe208
0c14dc  cmpb RL4,#0x0
0c14de  jmpr cc_EQ,0x0c14e6
0c14e0  subb RL4,#0x1
0c14e2  movb 0xe208,RL4
0c14e6  LAB_0c14e6: movb RL4,0xe209
0c14ea  cmpb RL4,#0x0
0c14ec  jmpr cc_EQ,0x0c14f4
0c14ee  subb RL4,#0x1
0c14f0  movb 0xe209,RL4
0c14f4  LAB_0c14f4: movb RL4,0xe20a
0c14f8  cmpb RL4,#0x0
0c14fa  jmpr cc_EQ,0x0c1502
0c14fc  subb RL4,#0x1
0c14fe  movb 0xe20a,RL4
0c1502  LAB_0c1502: movb RL4,0xe20b
0c1506  cmpb RL4,#0x0
0c1508  jmpr cc_EQ,0x0c1510
0c150a  subb RL4,#0x1
0c150c  movb 0xe20b,RL4
0c1510  LAB_0c1510: movb RL4,0xe221
0c1514  cmpb RL4,#0x0
0c1516  jmpr cc_EQ,0x0c151e
0c1518  subb RL4,#0x1
0c151a  movb 0xe221,RL4
0c151e  LAB_0c151e: movb RL4,0xe222
0c1522  cmpb RL4,#0x0
0c1524  jmpr cc_EQ,0x0c152c
0c1526  subb RL4,#0x1
0c1528  movb 0xe222,RL4
0c152c  LAB_0c152c: movb RL4,0xe223
0c1530  cmpb RL4,#0x0
0c1532  jmpr cc_EQ,0x0c153a
0c1534  subb RL4,#0x1
0c1536  movb 0xe223,RL4
0c153a  LAB_0c153a: movb RL4,0xe224
0c153e  cmpb RL4,#0x0
0c1540  jmpr cc_EQ,0x0c1548
0c1542  subb RL4,#0x1
0c1544  movb 0xe224,RL4
0c1548  LAB_0c1548: rets
*/
