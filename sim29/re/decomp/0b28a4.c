// FUN_0b28a4 @ 0b28a4  (1124 bytes)

void FUN_0b28a4(void)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 uVar4;
  char cVar5;
  char cVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  undefined2 uVar12;
  short sVar13;
  
  uVar3 = DAT_00fd38;
  if ((uVar3 & 0x2000) != 0) {
    uVar3 = DAT_00fd30;
    if ((uVar3 & 0x200) == 0) {
      uVar3 = DAT_00fd38;
      if ((uVar3 & 0x1000) != 0) {
        bVar8 = DAT_00e164;
        bVar11 = DAT_00e15e;
        bVar7 = DAT_00e15e;
        if (bVar8 == bVar7 || bVar8 < bVar11) {
          uVar4 = DAT_00e15e;
        }
        else {
          uVar4 = DAT_00e164;
        }
        DAT_00e14d = uVar4;
        uVar1 = DAT_00e154;
        uVar4 = DAT_00e153;
        uVar4 = FUN_099064(uVar1,uVar4);
        DAT_00e154 = uVar4;
        if (DAT_00226a == '\0') {
          cVar5 = FUN_0984c2((short)DAT_001a82,(short)DAT_001a81);
          cVar6 = DAT_00e1fa;
          cVar6 = FUN_0984c2((short)cVar6,(short)cVar5);
          uVar4 = DAT_00e171;
          uVar4 = FUN_098516(uVar4,(short)cVar6);
          DAT_00e155 = uVar4;
          bVar8 = DAT_00e15e;
          bVar11 = DAT_00e155;
          bVar7 = DAT_00e155;
          if (bVar8 == bVar7 || bVar8 < bVar11) {
            bVar11 = DAT_00e155;
          }
          else {
            bVar11 = DAT_00e15e;
          }
          if (cVar5 == '\0') {
            bVar7 = DAT_00e14d;
            if (bVar7 <= bVar11) {
              bVar11 = DAT_00e14d;
            }
          }
          else {
            bVar11 = DAT_00e155;
          }
          bVar7 = DAT_00e154;
          bVar8 = DAT_00e154;
          if (bVar11 == bVar8 || bVar11 < bVar7) {
            uVar4 = DAT_00e154;
            DAT_00e149 = uVar4;
          }
          else {
            uVar3 = DAT_00fd38;
            DAT_00fd38 = uVar3 & 0xefff;
            DAT_00e149 = bVar11;
          }
          bVar11 = DAT_00e149;
          bVar7 = DAT_00e149;
          DAT_00f52f = ~bVar7;
          uVar4 = DAT_00e149;
          bVar7 = FUN_098516(uVar4,(short)DAT_00f533);
          uVar4 = FUN_099064(~bVar7,5);
          uVar12 = FUN_098c20(uVar4,0x9999);
          DAT_00f534 = FUN_0989c6(uVar12,0x90);
          cVar5 = FUN_0984c2((short)DAT_001a83,(short)DAT_001a81);
          cVar6 = DAT_00e1fb;
          cVar6 = FUN_0984c2((short)cVar6,(short)cVar5);
          uVar4 = DAT_00e171;
          uVar4 = FUN_098516(uVar4,(short)cVar6);
          DAT_00e156 = uVar4;
          bVar9 = DAT_00e15e;
          bVar7 = DAT_00e156;
          bVar8 = DAT_00e156;
          if (bVar9 == bVar8 || bVar9 < bVar7) {
            bVar7 = DAT_00e156;
          }
          else {
            bVar7 = DAT_00e15e;
          }
          if (cVar5 == '\0') {
            bVar8 = DAT_00e14d;
            if (bVar8 <= bVar7) {
              bVar7 = DAT_00e14d;
            }
          }
          else {
            bVar7 = DAT_00e156;
          }
          bVar8 = DAT_00e154;
          bVar9 = DAT_00e154;
          if (bVar7 == bVar9 || bVar7 < bVar8) {
            uVar4 = DAT_00e154;
            DAT_00e14a = uVar4;
          }
          else {
            uVar3 = DAT_00fd38;
            DAT_00fd38 = uVar3 & 0xefff;
            DAT_00e14a = bVar7;
          }
          bVar7 = DAT_00e14a;
          bVar8 = DAT_00e14a;
          DAT_00f530 = ~bVar8;
          uVar4 = DAT_00e14a;
          bVar8 = FUN_098516(uVar4,(short)DAT_00f533);
          uVar4 = FUN_099064(~bVar8,5);
          uVar12 = FUN_098c20(uVar4,0x9999);
          DAT_00f535 = FUN_0989c6(uVar12,0x90);
          cVar5 = FUN_0984c2((short)DAT_001a84,(short)DAT_001a81);
          cVar6 = DAT_00e1fc;
          cVar6 = FUN_0984c2((short)cVar6,(short)cVar5);
          uVar4 = DAT_00e171;
          uVar4 = FUN_098516(uVar4,(short)cVar6);
          DAT_00e157 = uVar4;
          bVar10 = DAT_00e15e;
          bVar8 = DAT_00e157;
          bVar9 = DAT_00e157;
          if (bVar10 == bVar9 || bVar10 < bVar8) {
            bVar8 = DAT_00e157;
          }
          else {
            bVar8 = DAT_00e15e;
          }
          if (cVar5 == '\0') {
            bVar9 = DAT_00e14d;
            if (bVar9 <= bVar8) {
              bVar8 = DAT_00e14d;
            }
          }
          else {
            bVar8 = DAT_00e157;
          }
          bVar9 = DAT_00e154;
          bVar10 = DAT_00e154;
          if (bVar8 == bVar10 || bVar8 < bVar9) {
            uVar4 = DAT_00e154;
            DAT_00e14b = uVar4;
          }
          else {
            uVar3 = DAT_00fd38;
            DAT_00fd38 = uVar3 & 0xefff;
            DAT_00e14b = bVar8;
          }
          bVar8 = DAT_00e14b;
          bVar9 = DAT_00e14b;
          DAT_00f531 = ~bVar9;
          uVar4 = DAT_00e14b;
          bVar9 = FUN_098516(uVar4,(short)DAT_00f533);
          uVar4 = FUN_099064(~bVar9,5);
          uVar12 = FUN_098c20(uVar4,0x9999);
          DAT_00f536 = FUN_0989c6(uVar12,0x90);
          cVar5 = FUN_0984c2((short)DAT_001a85,(short)DAT_001a81);
          cVar6 = DAT_00e1fd;
          cVar6 = FUN_0984c2((short)cVar6,(short)cVar5);
          uVar4 = DAT_00e171;
          uVar4 = FUN_098516(uVar4,(short)cVar6);
          DAT_00e158 = uVar4;
          bVar2 = DAT_00e15e;
          bVar9 = DAT_00e158;
          bVar10 = DAT_00e158;
          if (bVar2 == bVar10 || bVar2 < bVar9) {
            bVar9 = DAT_00e158;
          }
          else {
            bVar9 = DAT_00e15e;
          }
          if (cVar5 == '\0') {
            bVar10 = DAT_00e14d;
            if (bVar10 <= bVar9) {
              bVar9 = DAT_00e14d;
            }
          }
          else {
            bVar9 = DAT_00e158;
          }
          bVar10 = DAT_00e154;
          bVar2 = DAT_00e154;
          if (bVar9 == bVar2 || bVar9 < bVar10) {
            uVar4 = DAT_00e154;
            DAT_00e14c = uVar4;
          }
          else {
            uVar3 = DAT_00fd38;
            DAT_00fd38 = uVar3 & 0xefff;
            DAT_00e14c = bVar9;
          }
          bVar9 = DAT_00e14c;
          bVar10 = DAT_00e14c;
          DAT_00f532 = ~bVar10;
          uVar4 = DAT_00e14c;
          bVar10 = FUN_098516(uVar4,(short)DAT_00f533);
          uVar4 = FUN_099064(~bVar10,5);
          uVar12 = FUN_098c20(uVar4,0x9999);
          DAT_00f537 = FUN_0989c6(uVar12,0x90);
          DAT_00e147 = (char)((ushort)bVar11 + (ushort)bVar7 + (ushort)bVar8 + (ushort)bVar9 >> 2);
        }
        else {
          bVar11 = DAT_00e154;
          bVar7 = DAT_00e154;
          if (DAT_001a8e == bVar7 || DAT_001a8e < bVar11) {
            uVar4 = DAT_00e154;
            DAT_00e14b = uVar4;
            DAT_00e14a = uVar4;
            DAT_00e149 = uVar4;
            uVar4 = DAT_00e154;
            DAT_00e14c = uVar4;
            uVar4 = DAT_00e154;
            DAT_00e147 = uVar4;
            sVar13 = 0;
            do {
              bVar11 = DAT_00e154;
              *(byte *)(uint3)(ushort)((short)&DAT_00f52f + sVar13) = ~bVar11;
              uVar4 = DAT_00e154;
              bVar11 = FUN_098516(uVar4,(short)DAT_00f533);
              uVar4 = FUN_099064(~bVar11,5);
              uVar12 = FUN_098c20(uVar4,0x9999);
              uVar4 = FUN_0989c6(uVar12,0x90);
              *(undefined1 *)(uint3)(ushort)((short)&DAT_00f534 + sVar13) = uVar4;
              sVar13 = sVar13 + 1;
            } while (sVar13 < 4);
          }
          else {
            DAT_00e14b = DAT_001a8e;
            DAT_00e14a = DAT_001a8e;
            DAT_00e149 = DAT_001a8e;
            DAT_00e14c = DAT_001a8e;
            uVar3 = DAT_00fd38;
            DAT_00fd38 = uVar3 & 0xefff;
            DAT_00e147 = DAT_001a8e;
            sVar13 = 0;
            do {
              *(byte *)(uint3)(ushort)((short)&DAT_00f52f + sVar13) = ~DAT_001a8e;
              bVar11 = FUN_098516(DAT_001a8e,(short)DAT_00f533);
              uVar4 = FUN_099064(~bVar11,5);
              uVar12 = FUN_098c20(uVar4,0x9999);
              uVar4 = FUN_0989c6(uVar12,0x90);
              *(undefined1 *)(uint3)(ushort)((short)&DAT_00f534 + sVar13) = uVar4;
              sVar13 = sVar13 + 1;
            } while (sVar13 < 4);
          }
        }
      }
    }
    else {
      uVar4 = DAT_00e166;
      DAT_00e14b = uVar4;
      DAT_00e14a = uVar4;
      DAT_00e149 = uVar4;
      uVar4 = DAT_00e166;
      DAT_00e14c = uVar4;
      uVar3 = DAT_00fd38;
      DAT_00fd38 = uVar3 | 0x1000;
      uVar4 = DAT_00e166;
      DAT_00e147 = uVar4;
      sVar13 = 0;
      do {
        bVar11 = DAT_00e166;
        *(byte *)(uint3)(ushort)((short)&DAT_00f52f + sVar13) = ~bVar11;
        uVar4 = DAT_00e166;
        bVar11 = FUN_098516(uVar4,(short)DAT_00f533);
        uVar4 = FUN_099064(~bVar11,5);
        uVar12 = FUN_098c20(uVar4,0x9999);
        uVar4 = FUN_0989c6(uVar12,0x90);
        *(undefined1 *)(uint3)(ushort)((short)&DAT_00f534 + sVar13) = uVar4;
        sVar13 = sVar13 + 1;
      } while (sVar13 < 4);
    }
  }
  return;
}


/* ---- disassembly ----
0b28a4  mov [-r0],r9
0b28a6  mov [-r0],r8
0b28a8  mov [-r0],r7
0b28aa  mov [-r0],r6
0b28ac  jb 0xfd38.0xd,0x0b28b4
0b28b0  jmpa cc_UC,0x0b2cfe
0b28b4  LAB_0b28b4: jnb 0xfd30.0x9,0x0b28bc
0b28b8  jmpa cc_UC,0x0b2c96
0b28bc  LAB_0b28bc: jb 0xfd38.0xc,0x0b28c4
0b28c0  jmpa cc_UC,0x0b2cfe
0b28c4  LAB_0b28c4: movb RL4,0xe164
0b28c8  cmpb RL4,0xe15e
0b28cc  jmpr cc_ULE,0x0b28d6
0b28ce  jmpr cc_UC,0x0b28d0
0b28d0  LAB_0b28d0: movb RL4,0xe164
0b28d4  jmpr cc_UC,0x0b28da
0b28d6  LAB_0b28d6: movb RL4,0xe15e
0b28da  LAB_0b28da: movb 0xe14d,RL4
0b28de  movbz r12,0xe154
0b28e2  movbz r13,0xe153
0b28e6  calls 0x099064
0b28ea  movb 0xe154,RL4
0b28ee  mov r9,#0x0
0b28f0  movb RL5,0x226a
0b28f4  cmpb RL5,#0x0
0b28f6  jmpa cc_NE,0x0b2bbe
0b28fa  movbs r12,0x1a82
0b28fe  movbs r13,0x1a81
0b2902  calls 0x0984c2
0b2906  movb RL6,RL4
0b2908  movbs r12,0xe1fa
0b290c  movbs r13,RL6
0b290e  calls 0x0984c2
0b2912  movbs r13,RL4
0b2914  movbz r12,0xe171
0b2918  calls 0x098516
0b291c  movb 0xe155,RL4
0b2920  movb RL5,0xe15e
0b2924  cmpb RL5,0xe155
0b2928  jmpr cc_ULE,0x0b2932
0b292a  jmpr cc_UC,0x0b292c
0b292c  LAB_0b292c: movb RL7,0xe15e
0b2930  jmpr cc_UC,0x0b2936
0b2932  LAB_0b2932: movb RL7,0xe155
0b2936  LAB_0b2936: cmpb RL6,#0x0
0b2938  jmpr cc_EQ,0x0b2940
0b293a  movb RL7,0xe155
0b293e  jmpr cc_UC,0x0b294e
0b2940  LAB_0b2940: cmpb RL7,0xe14d
0b2944  jmpr cc_NC,0x0b294a
0b2946  jmpr cc_UC,0x0b2948
0b2948  LAB_0b2948: jmpr cc_UC,0x0b294e
0b294a  LAB_0b294a: movb RL7,0xe14d
0b294e  LAB_0b294e: cmpb RL7,0xe154
0b2952  jmpr cc_ULE,0x0b295c
0b2954  bclr 0xfd38.0xc
0b2956  movb 0xe149,RL7
0b295a  jmpr cc_UC,0x0b2964
0b295c  LAB_0b295c: movb RL4,0xe154
0b2960  movb 0xe149,RL4
0b2964  LAB_0b2964: movbz r4,0xe149
0b2968  add r9,r4
0b296a  movb RL4,0xe149
0b296e  cplb RL4
0b2970  movb 0xf52f,RL4
0b2974  movb RL4,0xe149
0b2978  cplb RL4
0b297a  cplb RL4
0b297c  movbz r12,RL4
0b297e  movbs r13,0xf533
0b2982  calls 0x098516
0b2986  cplb RL4
0b2988  movbz r12,RL4
0b298a  mov r13,#0x5
0b298c  calls 0x099064
0b2990  movbz r12,RL4
0b2992  mov r13,#0x9999
0b2996  calls 0x098c20
0b299a  mov r12,r4
0b299c  mov r13,#0x90
0b29a0  calls 0x0989c6
0b29a4  movb 0xf534,RL4
0b29a8  movbs r12,0x1a83
0b29ac  movbs r13,0x1a81
0b29b0  calls 0x0984c2
0b29b4  movb RL6,RL4
0b29b6  movbs r12,0xe1fb
0b29ba  movbs r13,RL6
0b29bc  calls 0x0984c2
0b29c0  movbs r13,RL4
0b29c2  movbz r12,0xe171
0b29c6  calls 0x098516
0b29ca  movb 0xe156,RL4
0b29ce  movb RL5,0xe15e
0b29d2  cmpb RL5,0xe156
0b29d6  jmpr cc_ULE,0x0b29e0
0b29d8  jmpr cc_UC,0x0b29da
0b29da  LAB_0b29da: movb RL7,0xe15e
0b29de  jmpr cc_UC,0x0b29e4
0b29e0  LAB_0b29e0: movb RL7,0xe156
0b29e4  LAB_0b29e4: cmpb RL6,#0x0
0b29e6  jmpr cc_EQ,0x0b29ee
0b29e8  movb RL7,0xe156
0b29ec  jmpr cc_UC,0x0b29fc
0b29ee  LAB_0b29ee: cmpb RL7,0xe14d
0b29f2  jmpr cc_NC,0x0b29f8
0b29f4  jmpr cc_UC,0x0b29f6
0b29f6  LAB_0b29f6: jmpr cc_UC,0x0b29fc
0b29f8  LAB_0b29f8: movb RL7,0xe14d
0b29fc  LAB_0b29fc: cmpb RL7,0xe154
0b2a00  jmpr cc_ULE,0x0b2a0a
0b2a02  bclr 0xfd38.0xc
0b2a04  movb 0xe14a,RL7
0b2a08  jmpr cc_UC,0x0b2a12
0b2a0a  LAB_0b2a0a: movb RL4,0xe154
0b2a0e  movb 0xe14a,RL4
0b2a12  LAB_0b2a12: movbz r4,0xe14a
0b2a16  add r9,r4
0b2a18  movb RL4,0xe14a
0b2a1c  cplb RL4
0b2a1e  movb 0xf530,RL4
0b2a22  movb RL4,0xe14a
0b2a26  cplb RL4
0b2a28  cplb RL4
0b2a2a  movbz r12,RL4
0b2a2c  movbs r13,0xf533
0b2a30  calls 0x098516
0b2a34  cplb RL4
0b2a36  movbz r12,RL4
0b2a38  mov r13,#0x5
0b2a3a  calls 0x099064
0b2a3e  movbz r12,RL4
0b2a40  mov r13,#0x9999
0b2a44  calls 0x098c20
0b2a48  mov r12,r4
0b2a4a  mov r13,#0x90
0b2a4e  calls 0x0989c6
0b2a52  movb 0xf535,RL4
0b2a56  movbs r12,0x1a84
0b2a5a  movbs r13,0x1a81
0b2a5e  calls 0x0984c2
0b2a62  movb RL6,RL4
0b2a64  movbs r12,0xe1fc
0b2a68  movbs r13,RL6
0b2a6a  calls 0x0984c2
0b2a6e  movbs r13,RL4
0b2a70  movbz r12,0xe171
0b2a74  calls 0x098516
0b2a78  movb 0xe157,RL4
0b2a7c  movb RL5,0xe15e
0b2a80  cmpb RL5,0xe157
0b2a84  jmpr cc_ULE,0x0b2a8e
0b2a86  jmpr cc_UC,0x0b2a88
0b2a88  LAB_0b2a88: movb RL7,0xe15e
0b2a8c  jmpr cc_UC,0x0b2a92
0b2a8e  LAB_0b2a8e: movb RL7,0xe157
0b2a92  LAB_0b2a92: cmpb RL6,#0x0
0b2a94  jmpr cc_EQ,0x0b2a9c
0b2a96  movb RL7,0xe157
0b2a9a  jmpr cc_UC,0x0b2aaa
0b2a9c  LAB_0b2a9c: cmpb RL7,0xe14d
0b2aa0  jmpr cc_NC,0x0b2aa6
0b2aa2  jmpr cc_UC,0x0b2aa4
0b2aa4  LAB_0b2aa4: jmpr cc_UC,0x0b2aaa
0b2aa6  LAB_0b2aa6: movb RL7,0xe14d
0b2aaa  LAB_0b2aaa: cmpb RL7,0xe154
0b2aae  jmpr cc_ULE,0x0b2ab8
0b2ab0  bclr 0xfd38.0xc
0b2ab2  movb 0xe14b,RL7
0b2ab6  jmpr cc_UC,0x0b2ac0
0b2ab8  LAB_0b2ab8: movb RL4,0xe154
0b2abc  movb 0xe14b,RL4
0b2ac0  LAB_0b2ac0: movbz r4,0xe14b
0b2ac4  add r9,r4
0b2ac6  movb RL4,0xe14b
0b2aca  cplb RL4
0b2acc  movb 0xf531,RL4
0b2ad0  movb RL4,0xe14b
0b2ad4  cplb RL4
0b2ad6  cplb RL4
0b2ad8  movbz r12,RL4
0b2ada  movbs r13,0xf533
0b2ade  calls 0x098516
0b2ae2  cplb RL4
0b2ae4  movbz r12,RL4
0b2ae6  mov r13,#0x5
0b2ae8  calls 0x099064
0b2aec  movbz r12,RL4
0b2aee  mov r13,#0x9999
0b2af2  calls 0x098c20
0b2af6  mov r12,r4
0b2af8  mov r13,#0x90
0b2afc  calls 0x0989c6
0b2b00  movb 0xf536,RL4
0b2b04  movbs r12,0x1a85
0b2b08  movbs r13,0x1a81
0b2b0c  calls 0x0984c2
0b2b10  movb RL6,RL4
0b2b12  movbs r12,0xe1fd
0b2b16  movbs r13,RL6
0b2b18  calls 0x0984c2
0b2b1c  movbs r13,RL4
0b2b1e  movbz r12,0xe171
0b2b22  calls 0x098516
0b2b26  movb 0xe158,RL4
0b2b2a  movb RL5,0xe15e
0b2b2e  cmpb RL5,0xe158
0b2b32  jmpr cc_ULE,0x0b2b3c
0b2b34  jmpr cc_UC,0x0b2b36
0b2b36  LAB_0b2b36: movb RL7,0xe15e
0b2b3a  jmpr cc_UC,0x0b2b40
0b2b3c  LAB_0b2b3c: movb RL7,0xe158
0b2b40  LAB_0b2b40: cmpb RL6,#0x0
0b2b42  jmpr cc_EQ,0x0b2b4a
0b2b44  movb RL7,0xe158
0b2b48  jmpr cc_UC,0x0b2b58
0b2b4a  LAB_0b2b4a: cmpb RL7,0xe14d
0b2b4e  jmpr cc_NC,0x0b2b54
0b2b50  jmpr cc_UC,0x0b2b52
0b2b52  LAB_0b2b52: jmpr cc_UC,0x0b2b58
0b2b54  LAB_0b2b54: movb RL7,0xe14d
0b2b58  LAB_0b2b58: cmpb RL7,0xe154
0b2b5c  jmpr cc_ULE,0x0b2b66
0b2b5e  bclr 0xfd38.0xc
0b2b60  movb 0xe14c,RL7
0b2b64  jmpr cc_UC,0x0b2b6e
0b2b66  LAB_0b2b66: movb RL4,0xe154
0b2b6a  movb 0xe14c,RL4
0b2b6e  LAB_0b2b6e: movbz r4,0xe14c
0b2b72  add r9,r4
0b2b74  movb RL4,0xe14c
0b2b78  cplb RL4
0b2b7a  movb 0xf532,RL4
0b2b7e  movb RL4,0xe14c
0b2b82  cplb RL4
0b2b84  cplb RL4
0b2b86  movbz r12,RL4
0b2b88  movbs r13,0xf533
0b2b8c  calls 0x098516
0b2b90  cplb RL4
0b2b92  movbz r12,RL4
0b2b94  mov r13,#0x5
0b2b96  calls 0x099064
0b2b9a  movbz r12,RL4
0b2b9c  mov r13,#0x9999
0b2ba0  calls 0x098c20
0b2ba4  mov r12,r4
0b2ba6  mov r13,#0x90
0b2baa  calls 0x0989c6
0b2bae  movb 0xf537,RL4
0b2bb2  mov r4,r9
0b2bb4  shr r4,#0x2
0b2bb6  movb 0xe147,RL4
0b2bba  jmpa cc_UC,0x0b2cfe
0b2bbe  LAB_0b2bbe: movb RL4,0x1a8e
0b2bc2  cmpb RL4,0xe154
0b2bc6  jmpr cc_ULE,0x0b2c2e
0b2bc8  movb 0xe14b,RL4
0b2bcc  movb 0xe14a,RL4
0b2bd0  movb 0xe149,RL4
0b2bd4  movb RL5,0x1a8e
0b2bd8  movb 0xe14c,RL5
0b2bdc  bclr 0xfd38.0xc
0b2bde  movb RL3,0x1a8e
0b2be2  movb 0xe147,RL3
0b2be6  mov r8,#0x0
0b2be8  LAB_0b2be8: movb RL4,0x1a8e
0b2bec  cplb RL4
0b2bee  movb [r8+#0xf52f],RL4
0b2bf2  movb RL4,0x1a8e
0b2bf6  cplb RL4
0b2bf8  cplb RL4
0b2bfa  movbz r12,RL4
0b2bfc  movbs r13,0xf533
0b2c00  calls 0x098516
0b2c04  cplb RL4
0b2c06  movbz r12,RL4
0b2c08  mov r13,#0x5
0b2c0a  calls 0x099064
0b2c0e  movbz r12,RL4
0b2c10  mov r13,#0x9999
0b2c14  calls 0x098c20
0b2c18  mov r12,r4
0b2c1a  mov r13,#0x90
0b2c1e  calls 0x0989c6
0b2c22  movb [r8+#0xf534],RL4
0b2c26  add r8,#0x1
0b2c28  cmp r8,#0x4
0b2c2a  jmpr cc_SLT,0x0b2be8
0b2c2c  jmpr cc_UC,0x0b2cfe
0b2c2e  LAB_0b2c2e: movb RL4,0xe154
0b2c32  movb 0xe14b,RL4
0b2c36  movb 0xe14a,RL4
0b2c3a  movb 0xe149,RL4
0b2c3e  movb RL5,0xe154
0b2c42  movb 0xe14c,RL5
0b2c46  movb RL3,0xe154
0b2c4a  movb 0xe147,RL3
0b2c4e  mov r8,#0x0
0b2c50  LAB_0b2c50: movb RL4,0xe154
0b2c54  cplb RL4
0b2c56  movb [r8+#0xf52f],RL4
0b2c5a  movb RL4,0xe154
0b2c5e  cplb RL4
0b2c60  cplb RL4
0b2c62  movbz r12,RL4
0b2c64  movbs r13,0xf533
0b2c68  calls 0x098516
0b2c6c  cplb RL4
0b2c6e  movbz r12,RL4
0b2c70  mov r13,#0x5
0b2c72  calls 0x099064
0b2c76  movbz r12,RL4
0b2c78  mov r13,#0x9999
0b2c7c  calls 0x098c20
0b2c80  mov r12,r4
0b2c82  mov r13,#0x90
0b2c86  calls 0x0989c6
0b2c8a  movb [r8+#0xf534],RL4
0b2c8e  add r8,#0x1
0b2c90  cmp r8,#0x4
0b2c92  jmpr cc_SLT,0x0b2c50
0b2c94  jmpr cc_UC,0x0b2cfe
0b2c96  LAB_0b2c96: movb RL4,0xe166
0b2c9a  movb 0xe14b,RL4
0b2c9e  movb 0xe14a,RL4
0b2ca2  movb 0xe149,RL4
0b2ca6  movb RL5,0xe166
0b2caa  movb 0xe14c,RL5
0b2cae  bset 0xfd38.0xc
0b2cb0  movb RL3,0xe166
0b2cb4  movb 0xe147,RL3
0b2cb8  mov r8,#0x0
0b2cba  LAB_0b2cba: movb RL4,0xe166
0b2cbe  cplb RL4
0b2cc0  movb [r8+#0xf52f],RL4
0b2cc4  movb RL4,0xe166
0b2cc8  cplb RL4
0b2cca  cplb RL4
0b2ccc  movbz r12,RL4
0b2cce  movbs r13,0xf533
0b2cd2  calls 0x098516
0b2cd6  cplb RL4
0b2cd8  movbz r12,RL4
0b2cda  mov r13,#0x5
0b2cdc  calls 0x099064
0b2ce0  movbz r12,RL4
0b2ce2  mov r13,#0x9999
0b2ce6  calls 0x098c20
0b2cea  mov r12,r4
0b2cec  mov r13,#0x90
0b2cf0  calls 0x0989c6
0b2cf4  movb [r8+#0xf534],RL4
0b2cf8  add r8,#0x1
0b2cfa  cmp r8,#0x4
0b2cfc  jmpr cc_SLT,0x0b2cba
0b2cfe  LAB_0b2cfe: mov r6,[r0+]
0b2d00  mov r7,[r0+]
0b2d02  mov r8,[r0+]
0b2d04  mov r9,[r0+]
0b2d06  rets
*/
