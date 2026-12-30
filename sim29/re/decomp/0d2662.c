// io_starter_relay_diag @ 0d2662  (170 bytes)

/* Starter relay feedback ADC monitor (0xD4E2 -> 0xD25A vs 0xF1DD6=246 when 0xFDAA.14 active):
   reports OBD fault 0x31 via 0ae28c, latches 0xFD72.5/.6 */

ushort io_starter_relay_diag(void)

{
  undefined2 uVar1;
  ushort uVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  
  io_starter_diag_inhibit_clr();
  uVar4 = DAT_00fdaa;
  if (((uVar4 & 0x4000) == 0) || (uVar4 = DAT_00fd72, (uVar4 & 0x80) != 0)) {
    uVar5 = 0;
  }
  else {
    uVar4 = DAT_00d4e2;
    DAT_00d25a = uVar4 & 0x3ff;
    uVar5 = 0x10;
    if (c_starter_fb_adc_max < (uVar4 & 0x3ff)) {
      uVar5 = 0x11;
    }
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_092506 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092506 & 0x3fff) + 0xf0000) & 0xffef | (uVar5 >> 4) << 4;
  if (uVar5 >> 4 == 0) {
    uVar4 = *(ushort *)((uint3)((ushort)PTR_DAT_092506 & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_092506 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       ((uVar5 & 0xf) != 0)) {
      obd_fault_report_deb(0x31,uVar5,DAT_0f1742,DAT_0f1798,1);
      uVar4 = PSW;
      cVar3 = (char)((uVar4 & 0x40) >> 6);
    }
    else {
      cVar3 = '\0';
    }
    uVar4 = (ushort)cVar3;
  }
  uVar1 = PSW;
  uVar5 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
  uVar1 = DAT_00fd72;
  uVar2 = PSW;
  uVar5 = DAT_00fd72;
  DAT_00fd72 = uVar5 & 0xffdf | ((uVar2 & 0x40) >> 6) << 5;
  uVar5 = DAT_00fd72;
  if ((uVar5 & 0x20) != 0) {
    uVar5 = DAT_00fd72;
    DAT_00fd72 = uVar5 | 0x40;
  }
  return uVar4;
}


/* ---- disassembly ----
0d2662  mov [-r0],r9
0d2664  calls 0x0d2710
0d2668  jnb 0xfdaa.0xe,0x0d268c
0d266c  jb 0xfd72.0x7,0x0d268c
0d2670  mov r4,0xd4e2
0d2674  and r4,#0x3ff
0d2678  mov 0xd25a,r4
0d267c  mov r9,#0x10
0d2680  cmp r4,0x1dd6
0d2684  jmpr cc_ULE,0x0d268e
0d2686  mov r9,#0x11
0d268a  jmpr cc_UC,0x0d268e
0d268c  LAB_0d268c: mov r9,#0x0
0d268e  LAB_0d268e: mov r4,#0x10
0d2692  and r4,r9
0d2694  shr r4,#0x4
0d2696  mov r5,0x6506
0d269a  and r4,#0x1
0d269c  shl r4,#0x4
0d269e  mov r2,[r5]
0d26a0  and r2,#0xffef
0d26a4  or r2,r4
0d26a6  shr r4,#0x4
0d26a8  mov [r5],r2
0d26aa  cmp r4,#0x0
0d26ac  jmpr cc_EQ,0x0d26ec
0d26ae  jmpr cc_UC,0x0d26b0
0d26b0  LAB_0d26b0: mov r4,0x6506
0d26b4  mov r5,[r4]
0d26b6  jnb r5.0x9,0x0d26ca
0d26ba  jmpr cc_UC,0x0d26bc
0d26bc  LAB_0d26bc: mov r4,#0xf
0d26be  and r4,r9
0d26c0  cmp r4,#0x0
0d26c2  jmpr cc_NE,0x0d26ca
0d26c4  jmpr cc_UC,0x0d26c6
0d26c6  LAB_0d26c6: movb RL4,#0x0
0d26c8  jmpr cc_UC,0x0d26e8
0d26ca  LAB_0d26ca: mov r4,#0x1
0d26cc  mov [-r0],r4
0d26ce  mov r12,#0x31
0d26d2  mov r13,r9
0d26d4  movbz r14,0x1742
0d26d8  movbz r15,0x1798
0d26dc  calls 0x0ae28c
0d26e0  add r0,#0x2
0d26e2  movb RL4,#0x0
0d26e4  bmov r4.0x0,0xff10.0x6
0d26e8  LAB_0d26e8: movbs r4,RL4
0d26ea  jmpr cc_UC,0x0d26f8
0d26ec  LAB_0d26ec: mov r4,0x6506
0d26f0  mov r5,[r4]
0d26f2  shr r5,#0x8
0d26f4  and r5,#0x1
0d26f6  mov r4,r5
0d26f8  LAB_0d26f8: cmp r4,#0x0
0d26fa  bmovn 0xff10.0x6,0xff10.0x3
0d26fe  bmov 0xfd72.0x5,0xff10.0x6
0d2702  jnb 0xfd72.0x5,0x0d2708
0d2706  bset 0xfd72.0x6
0d2708  LAB_0d2708: mov r9,[r0+]
0d270a  rets
*/
