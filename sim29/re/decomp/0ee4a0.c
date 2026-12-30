// ign_trap6d_coil_adapt @ 0ee4a0  (398 bytes)

/* vec 0x6D TRAP 0x6D (bank 0xFBFA): 1 ms coil A/B primary current 32-sample dwell-window
   accumulator (ADC 0xD4E0 -> 0xC384..0xC38A) */

void ign_trap6d_coil_adapt(void)

{
  uint uVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  short sVar7;
  byte bVar8;
  ushort uVar9;
  
  uVar5 = PSW;
  PSW = 0x9800;
  uVar9 = DAT_00fda2;
  if ((uVar9 & 0x10) == 0) {
    uVar9 = v_adc_buf;
    bVar8 = (byte)uVar9;
    uVar6 = DAT_00fda2;
    if ((uVar6 & 0x40) != 0) {
      sVar3 = v_adc_scan_t1;
      sVar7 = DAT_00f8ce;
      uVar6 = (sVar3 + 3) - sVar7;
      uVar2 = DAT_00f8bc;
      if ((uVar2 <= uVar6) && (sVar7 = DAT_00f8be, uVar6 <= uVar2 + sVar7)) {
        sVar3 = DAT_00f8d6;
        sVar7 = DAT_00f8ce;
        if ((uVar6 <= (ushort)(sVar3 - sVar7)) && ((DAT_00f547 <= bVar8 && (bVar8 <= DAT_00f546))))
        {
          DAT_00f548 = DAT_00f548 + 1;
          sVar7 = DAT_00f8cc;
          DAT_00f8cc = sVar7 + (uVar9 & 0xff);
          uVar9 = (ushort)DAT_00f548;
          if (0x1f < DAT_00f548) {
            uVar6 = DAT_00f8cc;
            uVar9 = DAT_00f8c0;
            uVar1 = (uint)(uVar6 >> 4) * (uint)uVar9;
            uVar9 = (ushort)uVar1;
            if (0xffff < uVar1) {
              uVar9 = 0xffff;
            }
            uVar2 = DAT_00f8c4;
            sVar7 = (uVar9 >> 5) - uVar2;
            if (uVar9 >> 5 < uVar2) {
              sVar7 = 0;
            }
            DAT_00c384 = sVar7;
            uVar9 = DAT_00f8c2;
            uVar1 = (uint)(uVar6 >> 4) * (uint)uVar9;
            uVar9 = (ushort)uVar1;
            if (0xffff < uVar1) {
              uVar9 = 0xffff;
            }
            uVar2 = DAT_00f8c6;
            uVar6 = uVar2 - uVar9;
            if (uVar2 < uVar9) {
              uVar6 = 0;
            }
            sVar7 = uVar6 << 3;
            if ((BADTYPE)(uVar6 >> 0xd & 1)) {
              sVar7 = -1;
            }
            DAT_00c386 = sVar7;
            DAT_00f548 = 0;
            DAT_00f8cc = 0;
          }
          bVar8 = (byte)uVar9;
        }
      }
    }
    uVar9 = DAT_00fda2;
    if ((uVar9 & 0x80) != 0) {
      sVar3 = v_adc_scan_t1;
      sVar7 = DAT_00f8d6;
      uVar9 = (sVar3 + 3) - sVar7;
      uVar6 = DAT_00f8bc;
      if ((uVar6 <= uVar9) && (sVar7 = DAT_00f8be, uVar9 <= uVar6 + sVar7)) {
        sVar7 = DAT_00f8ce;
        sVar3 = DAT_00f8d6;
        if ((uVar9 <= (ushort)(sVar7 - sVar3)) && ((DAT_00f547 <= bVar8 && (bVar8 <= DAT_00f546))))
        {
          DAT_00f549 = DAT_00f549 + 1;
          sVar7 = DAT_00f8d4;
          DAT_00f8d4 = sVar7 + (ushort)bVar8;
          if (0x1f < DAT_00f549) {
            uVar6 = DAT_00f8d4;
            uVar9 = DAT_00f8c0;
            uVar1 = (uint)(uVar6 >> 4) * (uint)uVar9;
            uVar9 = (ushort)uVar1;
            if (0xffff < uVar1) {
              uVar9 = 0xffff;
            }
            uVar2 = DAT_00f8c4;
            sVar7 = (uVar9 >> 5) - uVar2;
            if (uVar9 >> 5 < uVar2) {
              sVar7 = 0;
            }
            DAT_00c388 = sVar7;
            uVar9 = DAT_00f8c2;
            uVar1 = (uint)(uVar6 >> 4) * (uint)uVar9;
            uVar9 = (ushort)uVar1;
            if (0xffff < uVar1) {
              uVar9 = 0xffff;
            }
            uVar2 = DAT_00f8c6;
            uVar6 = uVar2 - uVar9;
            if (uVar2 < uVar9) {
              uVar6 = 0;
            }
            sVar7 = uVar6 << 3;
            if ((BADTYPE)(uVar6 >> 0xd & 1)) {
              sVar7 = -1;
            }
            DAT_00c38a = sVar7;
            DAT_00f549 = 0;
            DAT_00f8d4 = 0;
          }
        }
      }
    }
  }
  uVar4 = DAT_00fda2;
  uVar9 = DAT_00fda0;
  uVar6 = DAT_00fda2;
  DAT_00fda2 = uVar6 & 0xffbf | ((uVar9 & 4) >> 2) << 6;
  uVar4 = DAT_00fda2;
  uVar9 = DAT_00fda0;
  uVar6 = DAT_00fda2;
  DAT_00fda2 = uVar6 & 0xff7f | ((uVar9 & 0x20) >> 5) << 7;
  PSW = uVar5;
  uVar5 = PSW;
  uVar5 = PSW;
  uVar5 = PSW;
  return;
}


/* ---- disassembly ----
0ee4a0  scxt 0xff10,#0x9800
0ee4a4  scxt 0xfe10,#0xfbfa
0ee4a8  nop
0ee4aa  jnb 0xfda2.0x4,0x0ee4b2
0ee4ae  jmpa cc_UC,0x0ee620
0ee4b2  LAB_0ee4b2: mov r3,0xd4e0
0ee4b6  and r3,#0x3ff
0ee4ba  jnb 0xfda2.0x6,0x0ee56c
0ee4be  mov r1,0xf926
0ee4c2  add r1,#0x3
0ee4c4  sub r1,0xf8ce
0ee4c8  mov r2,0xf8bc
0ee4cc  cmp r1,r2
0ee4ce  jmpr cc_C,0x0ee56c
0ee4d0  add r2,0xf8be
0ee4d4  cmp r1,r2
0ee4d6  jmpr cc_UGT,0x0ee56c
0ee4d8  mov r2,0xf8d6
0ee4dc  sub r2,0xf8ce
0ee4e0  cmp r2,r1
0ee4e2  jmpr cc_C,0x0ee56c
0ee4e4  movb RL2,RL3
0ee4e6  cmpb RL2,0xf547
0ee4ea  jmpr cc_C,0x0ee56c
0ee4ec  cmpb RL2,0xf546
0ee4f0  jmpr cc_UGT,0x0ee56c
0ee4f2  subb 0xf548,0xff1e
0ee4f6  movb RH2,#0x0
0ee4f8  add 0xf8cc,r2
0ee4fc  movb RL3,0xf548
0ee500  cmpb RL3,#0x20
0ee504  jmpr cc_C,0x0ee56a
0ee506  scxt 0xff0e,#0x0
0ee50a  push 0xfe0c
0ee50c  push 0xfe0e
0ee50e  mov r2,0xf8cc
0ee512  shr r2,#0x4
0ee514  mov r3,0xf8c0
0ee518  mulu r2,r3
0ee51a  jmpr cc_NV,0x0ee522
0ee51c  mov r3,#0xffff
0ee520  jmpr cc_UC,0x0ee526
0ee522  LAB_0ee522: mov r3,0xfe0e
0ee526  LAB_0ee526: shr r3,#0x5
0ee528  sub r3,0xf8c4
0ee52c  jmpr cc_NC,0x0ee530
0ee52e  mov r3,#0x0
0ee530  LAB_0ee530: mov 0xc384,r3
0ee534  mov r3,0xf8c2
0ee538  mulu r2,r3
0ee53a  jmpr cc_NV,0x0ee542
0ee53c  mov r3,#0xffff
0ee540  jmpr cc_UC,0x0ee546
0ee542  LAB_0ee542: mov r3,0xfe0e
0ee546  LAB_0ee546: mov r1,0xf8c6
0ee54a  sub r1,r3
0ee54c  jmpr cc_NC,0x0ee550
0ee54e  mov r1,#0x0
0ee550  LAB_0ee550: shl r1,#0x3
0ee552  jmpr cc_NC,0x0ee558
0ee554  mov r1,#0xffff
0ee558  LAB_0ee558: mov 0xc386,r1
0ee55c  movb 0xf548,0xff1c
0ee560  mov 0xf8cc,0xff1c
0ee564  pop 0xfe0e
0ee566  pop 0xfe0c
0ee568  pop 0xff0e
0ee56a  LAB_0ee56a: jmpr cc_UC,0x0ee56c
0ee56c  LAB_0ee56c: jnb 0xfda2.0x7,0x0ee61e
0ee570  mov r1,0xf926
0ee574  add r1,#0x3
0ee576  sub r1,0xf8d6
0ee57a  mov r2,0xf8bc
0ee57e  cmp r1,r2
0ee580  jmpr cc_C,0x0ee61e
0ee582  add r2,0xf8be
0ee586  cmp r1,r2
0ee588  jmpr cc_UGT,0x0ee61e
0ee58a  mov r2,0xf8ce
0ee58e  sub r2,0xf8d6
0ee592  cmp r2,r1
0ee594  jmpr cc_C,0x0ee61e
0ee596  movb RL2,RL3
0ee598  cmpb RL2,0xf547
0ee59c  jmpr cc_C,0x0ee61e
0ee59e  cmpb RL2,0xf546
0ee5a2  jmpr cc_UGT,0x0ee61e
0ee5a4  subb 0xf549,0xff1e
0ee5a8  movb RH2,#0x0
0ee5aa  add 0xf8d4,r2
0ee5ae  movb RL3,0xf549
0ee5b2  cmpb RL3,#0x20
0ee5b6  jmpr cc_C,0x0ee61c
0ee5b8  scxt 0xff0e,#0x0
0ee5bc  push 0xfe0c
0ee5be  push 0xfe0e
0ee5c0  mov r2,0xf8d4
0ee5c4  shr r2,#0x4
0ee5c6  mov r3,0xf8c0
0ee5ca  mulu r2,r3
0ee5cc  jmpr cc_NV,0x0ee5d4
0ee5ce  mov r3,#0xffff
0ee5d2  jmpr cc_UC,0x0ee5d8
0ee5d4  LAB_0ee5d4: mov r3,0xfe0e
0ee5d8  LAB_0ee5d8: shr r3,#0x5
0ee5da  sub r3,0xf8c4
0ee5de  jmpr cc_NC,0x0ee5e2
0ee5e0  mov r3,#0x0
0ee5e2  LAB_0ee5e2: mov 0xc388,r3
0ee5e6  mov r3,0xf8c2
0ee5ea  mulu r2,r3
0ee5ec  jmpr cc_NV,0x0ee5f4
0ee5ee  mov r3,#0xffff
0ee5f2  jmpr cc_UC,0x0ee5f8
0ee5f4  LAB_0ee5f4: mov r3,0xfe0e
0ee5f8  LAB_0ee5f8: mov r1,0xf8c6
0ee5fc  sub r1,r3
0ee5fe  jmpr cc_NC,0x0ee602
0ee600  mov r1,#0x0
0ee602  LAB_0ee602: shl r1,#0x3
0ee604  jmpr cc_NC,0x0ee60a
0ee606  mov r1,#0xffff
0ee60a  LAB_0ee60a: mov 0xc38a,r1
0ee60e  movb 0xf549,0xff1c
0ee612  mov 0xf8d4,0xff1c
0ee616  pop 0xfe0e
0ee618  pop 0xfe0c
0ee61a  pop 0xff0e
0ee61c  LAB_0ee61c: jmpr cc_UC,0x0ee61e
0ee61e  LAB_0ee61e: jmpr cc_UC,0x0ee620
0ee620  LAB_0ee620: bmov 0xfda2.0x6,0xfda0.0x2
0ee624  bmov 0xfda2.0x7,0xfda0.0x5
0ee628  pop 0xfe10
0ee62a  pop 0xff10
0ee62c  reti
*/
