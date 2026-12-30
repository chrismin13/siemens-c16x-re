// obd_simcond_misf_eval @ 0b140a  (270 bytes)

/* Called by misfire task 0cbca2: when 0xF225A!=0, updates similar-conditions envelopes & evaluates
   misfire DTCs 0x79/0x7A/0x7B via 0b18d4/0b1992/0b1c22 */

void obd_simcond_misf_eval(void)

{
  bool bVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  char cVar5;
  undefined2 uVar6;
  ushort uVar7;
  byte bVar8;
  ushort uVar9;
  
  if (c_obd_simcond_en != '\0') {
    uVar2 = v_obd_calc_load;
    v_obd_calc_load_prev = uVar2;
    bVar8 = DAT_00c7e7;
    bVar3 = DAT_00c7f1;
    bVar4 = DAT_00c7fb;
    bVar1 = ((bVar8 | bVar3 | bVar4) & 1) != 0;
    bVar8 = (*(ushort *)((uint3)((ushort)PTR_DAT_0927d6 & 0x3fff) + 0xf0000) & 0x10) != 0;
    uVar9 = v_misf_flags_b;
    if ((uVar9 & 4) != 0) {
      bVar8 = bVar8 | 2;
    }
    if (bVar1) {
      bVar8 = bVar8 | 4;
    }
    obd_simcond_env_update(2,bVar8);
    uVar9 = v_misf_ubatt_flags;
    if (((uVar9 & 0x10) != 0) ||
       (((uVar9 = v_misf_ubatt_flags, (uVar9 & 0x10) == 0 &&
         (uVar9 = v_misf_flags_b, (uVar9 & 0x10) != 0)) &&
        (uVar9 = v_ign_flags_a, (uVar9 & 0x20) == 0)))) {
      uVar9 = v_ign_flags_a;
      uVar7 = v_misf_flags_b;
      obd_simcond_eval(0x79,0xc7e0,2,(uVar7 & 0x10) >> 4,(uVar9 & 0x40) >> 6);
      obd_simcond_bucket_clr(2);
    }
    uVar6 = v_ign_flags_a;
    uVar7 = v_misf_flags_b;
    uVar9 = v_ign_flags_a;
    v_ign_flags_a = uVar9 & 0xffdf | ((uVar7 & 0x10) >> 4) << 5;
    uVar9 = 0;
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_0927e0 & 0x3fff) + 0xf0000) & 0x10) != 0) ||
       ((*(ushort *)((uint3)((ushort)PTR_DAT_0927ea & 0x3fff) + 0xf0000) & 0x10) != 0)) {
      uVar9 = 1;
    }
    uVar7 = v_misf_flags_b;
    if ((uVar7 & 4) != 0) {
      uVar9 = uVar9 | 2;
    }
    if (bVar1) {
      uVar9 = uVar9 | 4;
    }
    obd_simcond_env_update(3,uVar9);
    uVar9 = v_misf_ubatt_flags;
    if (((uVar9 & 0x40) != 0) || (uVar9 = v_misf_ubatt_flags, (uVar9 & 0x100) != 0)) {
      uVar9 = v_misf_flags_b;
      obd_simcond_eval(0x7a,0xc7ea,3,(uVar9 & 8) >> 3,0);
      uVar9 = v_misf_flags_b;
      obd_simcond_eval(0x7b,0xc7f4,3,(uVar9 & 0x20) >> 5,0);
      obd_simcond_bucket_clr(3);
    }
    cVar5 = v_misf_cut_cyl_mask;
    if (cVar5 == '\0') {
      uVar9 = v_ign_flags_a;
      v_ign_flags_a = uVar9 & 0xffbf;
    }
    else {
      uVar9 = v_ign_flags_a;
      v_ign_flags_a = uVar9 | 0x40;
    }
  }
  return;
}


/* ---- disassembly ----
0b140a  mov [-r0],r9
0b140c  mov [-r0],r8
0b140e  movb RL4,0x225a
0b1412  cmpb RL4,#0x0
0b1414  jmpa cc_EQ,0x0b1512
0b1418  movb RL5,0xc3d6
0b141c  movb 0xc3d7,RL5
0b1420  movbz r4,0xc7e7
0b1424  movbz r5,0xc7f1
0b1428  or r4,r5
0b142a  movbz r5,0xc7fb
0b142e  or r4,r5
0b1430  and r4,#0x1
0b1432  cmp r4,#0x0
0b1434  jmpr cc_EQ,0x0b143a
0b1436  bset r9.0x0
0b1438  jmpr cc_UC,0x0b143c
0b143a  LAB_0b143a: bclr r9.0x0
0b143c  LAB_0b143c: mov r8,#0x0
0b143e  mov r4,0x67d6
0b1442  mov r5,[r4]
0b1444  jnb r5.0x4,0x0b144a
0b1448  mov r8,#0x1
0b144a  LAB_0b144a: jnb 0xfd56.0x2,0x0b1450
0b144e  or r8,#0x2
0b1450  LAB_0b1450: jnb r9.0x0,0x0b1456
0b1454  or r8,#0x4
0b1456  LAB_0b1456: mov r12,#0x2
0b1458  mov r13,r8
0b145a  calls 0x0b18d4
0b145e  jb 0xfd10.0x4,0x0b146e
0b1462  jb 0xfd10.0x4,0x0b1492
0b1466  jnb 0xfd56.0x4,0x0b1492
0b146a  jb 0xfd38.0x5,0x0b1492
0b146e  LAB_0b146e: mov r4,#0x0
0b1470  bmov r4.0x0,0xfd38.0x6
0b1474  mov [-r0],r4
0b1476  mov r12,#0x79
0b147a  mov r13,#0xc7e0
0b147e  mov r14,#0x2
0b1480  mov r15,#0x0
0b1482  bmov r15.0x0,0xfd56.0x4
0b1486  calls 0x0b1992
0b148a  add r0,#0x2
0b148c  mov r12,#0x2
0b148e  calls 0x0b1c22
0b1492  LAB_0b1492: bmov 0xfd38.0x5,0xfd56.0x4
0b1496  mov r8,#0x0
0b1498  mov r4,0x67e0
0b149c  mov r5,[r4]
0b149e  jb r5.0x4,0x0b14ac
0b14a2  mov r5,0x67ea
0b14a6  mov r2,[r5]
0b14a8  jnb r2.0x4,0x0b14ae
0b14ac  LAB_0b14ac: mov r8,#0x1
0b14ae  LAB_0b14ae: jnb 0xfd56.0x2,0x0b14b4
0b14b2  or r8,#0x2
0b14b4  LAB_0b14b4: jnb r9.0x0,0x0b14ba
0b14b8  or r8,#0x4
0b14ba  LAB_0b14ba: mov r12,#0x3
0b14bc  mov r13,r8
0b14be  calls 0x0b18d4
0b14c2  jb 0xfd10.0x6,0x0b14ca
0b14c6  jnb 0xfd10.0x8,0x0b1504
0b14ca  LAB_0b14ca: mov r4,#0x0
0b14cc  mov [-r0],r4
0b14ce  mov r12,#0x7a
0b14d2  mov r13,#0xc7ea
0b14d6  mov r14,#0x3
0b14d8  mov r15,#0x0
0b14da  bmov r15.0x0,0xfd56.0x3
0b14de  calls 0x0b1992
0b14e2  add r0,#0x2
0b14e4  mov r4,#0x0
0b14e6  mov [-r0],r4
0b14e8  mov r12,#0x7b
0b14ec  mov r13,#0xc7f4
0b14f0  mov r14,#0x3
0b14f2  mov r15,#0x0
0b14f4  bmov r15.0x0,0xfd56.0x5
0b14f8  calls 0x0b1992
0b14fc  add r0,#0x2
0b14fe  mov r12,#0x3
0b1500  calls 0x0b1c22
0b1504  LAB_0b1504: movb RL4,0xe007
0b1508  cmpb RL4,#0x0
0b150a  jmpr cc_NE,0x0b1510
0b150c  bclr 0xfd38.0x6
0b150e  jmpr cc_UC,0x0b1512
0b1510  LAB_0b1510: bset 0xfd38.0x6
0b1512  LAB_0b1512: mov r8,[r0+]
0b1514  mov r9,[r0+]
0b1516  rets
*/
