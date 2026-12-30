// obd_first_fail_clr_1s @ 0b1354  (64 bytes)

/* 1 s Q3 task (0x43): edge-triggered on cal 0xF2238!=0 to clear first-fail log arrays 0xC7B8[10],
   0xC3D8[10] & count 0xC3E2 */

void obd_first_fail_clr_1s(void)

{
  ushort uVar1;
  byte bVar2;
  
  if ((DAT_0f2238 == '\0') || (uVar1 = v_ign_flags_a, (uVar1 & 0x10) != 0)) {
    if (DAT_0f2238 == '\0') {
      uVar1 = v_ign_flags_a;
      v_ign_flags_a = uVar1 & 0xffef;
    }
  }
  else {
    DAT_00c3e2 = 0;
    bVar2 = 0;
    do {
      (&v_obd_first_fail_ids)[bVar2] = 0;
      (&DAT_00c3d8)[bVar2] = 0;
      bVar2 = bVar2 + 1;
    } while (bVar2 < 10);
    uVar1 = v_ign_flags_a;
    v_ign_flags_a = uVar1 | 0x10;
  }
  return;
}


/* ---- disassembly ----
0b1354  mov [-r0],r6
0b1356  movb RL4,0x2238
0b135a  cmpb RL4,#0x0
0b135c  jmpr cc_EQ,0x0b1386
0b135e  jb 0xfd38.0x4,0x0b1386
0b1362  movb 0xc3e2,0xff1c
0b1366  movb RL6,#0x0
0b1368  LAB_0b1368: mov r4,#0x0
0b136a  movbz r5,RL6
0b136c  shl r5,#0x1
0b136e  mov [r5+#0xc7b8],r4
0b1372  movb RL4,#0x0
0b1374  movbz r5,RL6
0b1376  movb [r5+#0xc3d8],RL4
0b137a  addb RL6,#0x1
0b137c  cmpb RL6,#0xa
0b1380  jmpr cc_C,0x0b1368
0b1382  bset 0xfd38.0x4
0b1384  jmpr cc_UC,0x0b1390
0b1386  LAB_0b1386: movb RL4,0x2238
0b138a  cmpb RL4,#0x0
0b138c  jmpr cc_NE,0x0b1390
0b138e  bclr 0xfd38.0x4
0b1390  LAB_0b1390: mov r6,[r0+]
0b1392  rets
*/
