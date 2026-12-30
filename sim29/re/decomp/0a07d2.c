// cool_thst_diag_100ms @ 0a07d2  (356 bytes)

/* 100 ms Q2 (task 0x26 0d2992) mapped-thermostat heater electrical diagnostic: monitors ADC mux
   0xF918 when heater OFF (DTC 0x05 P2681/2, 0xFD1E.13) and ON (DTC 0x06 P2681/3, 0xFD1E.14) */

ushort cool_thst_diag_100ms(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  char cVar5;
  ushort uVar6;
  byte bVar7;
  
  obd_inh_thst_diag();
  uVar6 = DAT_00f918;
  uVar6 = uVar6 & 0x3ff;
  uVar2 = DAT_00fdaa;
  if ((((uVar2 & 0x1000) == 0) || (uVar2 = v_eng_thst_flags, (uVar2 & 0x200) != 0)) ||
     (uVar2 = v_eng_thst_flags, (uVar2 & 0x8000) != 0)) {
    bVar7 = 0;
  }
  else {
    bVar7 = 0x10;
    if ((uVar6 < DAT_0f182a) && (DAT_0f1830 < uVar6)) {
      bVar7 = 0x12;
    }
    else if ((uVar6 < DAT_0f182e) && (DAT_0f1834 < uVar6)) {
      bVar7 = 0x11;
    }
  }
  sVar1 = (short)(bVar7 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_09234e & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_09234e & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if ((sVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_09234e & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((bVar7 & 0xf) != 0)))) {
    obd_fault_report_deb(5,bVar7,DAT_0f170b,DAT_0f1761,1);
  }
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar4 = PSW;
  uVar2 = v_eng_thst_flags;
  v_eng_thst_flags = uVar2 & 0xdfff | ((uVar4 & 0x40) >> 6) << 0xd;
  uVar2 = DAT_00fdaa;
  if ((((uVar2 & 0x1000) == 0) || (uVar2 = v_eng_thst_flags, (uVar2 & 0x200) == 0)) ||
     (uVar2 = v_eng_thst_flags, (uVar2 & 0x8000) != 0)) {
    bVar7 = 0;
  }
  else {
    bVar7 = 0x10;
    uVar2 = DAT_00fd94;
    if ((uVar2 & 0x800) == 0) {
      if ((uVar6 < DAT_0f182c) && (DAT_0f1832 < uVar6)) {
        bVar7 = 0x12;
      }
    }
    else {
      bVar7 = 0x11;
      uVar6 = DAT_00fd94;
      DAT_00fd94 = uVar6 & 0xf7ff;
    }
  }
  sVar1 = (short)(bVar7 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092358 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092358 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if (sVar1 == 0) {
    uVar6 = *(ushort *)((uint3)((ushort)PTR_DAT_092358 & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_092358 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       ((bVar7 & 0xf) != 0)) {
      obd_fault_report_deb(6,bVar7,DAT_0f170c,DAT_0f1762,1);
      uVar6 = PSW;
      cVar5 = (char)((uVar6 & 0x40) >> 6);
    }
    else {
      cVar5 = '\0';
    }
    uVar6 = (ushort)cVar5;
  }
  uVar3 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar3 = v_eng_thst_flags;
  uVar4 = PSW;
  uVar2 = v_eng_thst_flags;
  v_eng_thst_flags = uVar2 & 0xbfff | ((uVar4 & 0x40) >> 6) << 0xe;
  return uVar6;
}


/* ---- disassembly ----
0a07d2  mov [-r0],r9
0a07d4  mov [-r0],r6
0a07d6  calls 0x09ff18
0a07da  mov r9,0xf918
0a07de  and r9,#0x3ff
0a07e2  jnb 0xfdaa.0xc,0x0a0816
0a07e6  jb 0xfd1e.0x9,0x0a0816
0a07ea  jb 0xfd1e.0xf,0x0a0816
0a07ee  movb RL6,#0x10
0a07f2  cmp r9,0x182a
0a07f6  jmpr cc_NC,0x0a0804
0a07f8  cmp r9,0x1830
0a07fc  jmpr cc_ULE,0x0a0804
0a07fe  movb RL6,#0x12
0a0802  jmpr cc_UC,0x0a0818
0a0804  LAB_0a0804: cmp r9,0x182e
0a0808  jmpr cc_NC,0x0a0818
0a080a  cmp r9,0x1834
0a080e  jmpr cc_ULE,0x0a0818
0a0810  movb RL6,#0x11
0a0814  jmpr cc_UC,0x0a0818
0a0816  LAB_0a0816: movb RL6,#0x0
0a0818  LAB_0a0818: movbz r4,RL6
0a081a  and r4,#0x10
0a081e  ashr r4,#0x4
0a0820  mov r5,0x634e
0a0824  and r4,#0x1
0a0826  shl r4,#0x4
0a0828  mov r2,[r5]
0a082a  and r2,#0xffef
0a082e  or r2,r4
0a0830  shr r4,#0x4
0a0832  mov [r5],r2
0a0834  cmp r4,#0x0
0a0836  jmpr cc_EQ,0x0a0876
0a0838  jmpr cc_UC,0x0a083a
0a083a  LAB_0a083a: mov r4,0x634e
0a083e  mov r5,[r4]
0a0840  jnb r5.0x9,0x0a0856
0a0844  jmpr cc_UC,0x0a0846
0a0846  LAB_0a0846: movbz r4,RL6
0a0848  and r4,#0xf
0a084c  cmp r4,#0x0
0a084e  jmpr cc_NE,0x0a0856
0a0850  jmpr cc_UC,0x0a0852
0a0852  LAB_0a0852: movb RL4,#0x0
0a0854  jmpr cc_UC,0x0a0872
0a0856  LAB_0a0856: mov r4,#0x1
0a0858  mov [-r0],r4
0a085a  mov r12,#0x5
0a085c  movbz r13,RL6
0a085e  movbz r14,0x170b
0a0862  movbz r15,0x1761
0a0866  calls 0x0ae28c
0a086a  add r0,#0x2
0a086c  movb RL4,#0x0
0a086e  bmov r4.0x0,0xff10.0x6
0a0872  LAB_0a0872: movbs r4,RL4
0a0874  jmpr cc_UC,0x0a0882
0a0876  LAB_0a0876: mov r4,0x634e
0a087a  mov r5,[r4]
0a087c  shr r5,#0x8
0a087e  and r5,#0x1
0a0880  mov r4,r5
0a0882  LAB_0a0882: cmp r4,#0x0
0a0884  bmovn 0xff10.0x6,0xff10.0x3
0a0888  bmov 0xfd1e.0xd,0xff10.0x6
0a088c  jnb 0xfdaa.0xc,0x0a08ba
0a0890  jnb 0xfd1e.0x9,0x0a08ba
0a0894  jb 0xfd1e.0xf,0x0a08ba
0a0898  movb RL6,#0x10
0a089c  jnb 0xfd94.0xb,0x0a08a8
0a08a0  movb RL6,#0x11
0a08a4  bclr 0xfd94.0xb
0a08a6  jmpr cc_UC,0x0a08bc
0a08a8  LAB_0a08a8: cmp r9,0x182c
0a08ac  jmpr cc_NC,0x0a08bc
0a08ae  cmp r9,0x1832
0a08b2  jmpr cc_ULE,0x0a08bc
0a08b4  movb RL6,#0x12
0a08b8  jmpr cc_UC,0x0a08bc
0a08ba  LAB_0a08ba: movb RL6,#0x0
0a08bc  LAB_0a08bc: movbz r4,RL6
0a08be  and r4,#0x10
0a08c2  ashr r4,#0x4
0a08c4  mov r5,0x6358
0a08c8  and r4,#0x1
0a08ca  shl r4,#0x4
0a08cc  mov r2,[r5]
0a08ce  and r2,#0xffef
0a08d2  or r2,r4
0a08d4  shr r4,#0x4
0a08d6  mov [r5],r2
0a08d8  cmp r4,#0x0
0a08da  jmpr cc_EQ,0x0a091a
0a08dc  jmpr cc_UC,0x0a08de
0a08de  LAB_0a08de: mov r4,0x6358
0a08e2  mov r5,[r4]
0a08e4  jnb r5.0x9,0x0a08fa
0a08e8  jmpr cc_UC,0x0a08ea
0a08ea  LAB_0a08ea: movbz r4,RL6
0a08ec  and r4,#0xf
0a08f0  cmp r4,#0x0
0a08f2  jmpr cc_NE,0x0a08fa
0a08f4  jmpr cc_UC,0x0a08f6
0a08f6  LAB_0a08f6: movb RL4,#0x0
0a08f8  jmpr cc_UC,0x0a0916
0a08fa  LAB_0a08fa: mov r4,#0x1
0a08fc  mov [-r0],r4
0a08fe  mov r12,#0x6
0a0900  movbz r13,RL6
0a0902  movbz r14,0x170c
0a0906  movbz r15,0x1762
0a090a  calls 0x0ae28c
0a090e  add r0,#0x2
0a0910  movb RL4,#0x0
0a0912  bmov r4.0x0,0xff10.0x6
0a0916  LAB_0a0916: movbs r4,RL4
0a0918  jmpr cc_UC,0x0a0926
0a091a  LAB_0a091a: mov r4,0x6358
0a091e  mov r5,[r4]
0a0920  shr r5,#0x8
0a0922  and r5,#0x1
0a0924  mov r4,r5
0a0926  LAB_0a0926: cmp r4,#0x0
0a0928  bmovn 0xff10.0x6,0xff10.0x3
0a092c  bmov 0xfd1e.0xe,0xff10.0x6
0a0930  mov r6,[r0+]
0a0932  mov r9,[r0+]
0a0934  rets
*/
