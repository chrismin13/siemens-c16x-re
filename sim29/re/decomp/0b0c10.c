// FUN_0b0c10 @ 0b0c10  (890 bytes)

void FUN_0b0c10(void)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  char cVar4;
  char cVar5;
  char cVar6;
  char cVar7;
  ushort uVar8;
  undefined2 uVar9;
  byte bVar10;
  
  cVar4 = DAT_00c3d3;
  if (cVar4 != '\0') {
    DAT_00c3d3 = 0;
    uVar3 = DAT_00fd36;
    DAT_00fd36 = uVar3 | 0x80;
  }
  cVar6 = DAT_00c3d4;
  if (cVar6 != '\0') {
    DAT_00c3d4 = 0;
    uVar3 = DAT_00fd36;
    DAT_00fd36 = uVar3 | 0x100;
  }
  cVar7 = DAT_00c3d5;
  if (cVar7 != '\0') {
    DAT_00c3d5 = 0;
    uVar3 = DAT_00fd36;
    DAT_00fd36 = uVar3 | 0x200;
  }
  uVar3 = DAT_00fd0e;
  if ((uVar3 & 0x8000) == 0) {
    DAT_00f3ec = 0;
    DAT_00f694 = 0;
    bVar10 = DAT_00e007;
    DAT_00f696 = (ushort)bVar10;
  }
  else if ((DAT_0018b4 & 4) == 0) {
    DAT_00c3d3 = 2;
  }
  else {
    uVar3 = DAT_00c886;
    uVar3 = uVar3 & 0xfff;
    uVar8 = DAT_00f694;
    bVar10 = DAT_00e007;
    if ((bVar10 & uVar3) == uVar3) {
      if ((~uVar8 & uVar3) != 0) {
        DAT_00f3ec = 0;
      }
      DAT_00f3ed = '\x01';
    }
    else if ((~uVar8 & uVar3) == 0) {
      bVar10 = DAT_00e007;
      uVar8 = DAT_00f696;
      if ((~(ushort)bVar10 & uVar8 & uVar3) != 0) {
        DAT_00f3ed = '\x01';
      }
    }
    else {
      DAT_00f3ed = '\0';
    }
    if (DAT_00f3ed == '\0') {
      DAT_00c3d3 = 2;
    }
    else if (DAT_00f3ec < DAT_001957) {
      DAT_00f3ec = DAT_00f3ec + 1;
      DAT_00c3d3 = 2;
    }
    else {
      DAT_00c3d3 = 1;
    }
    DAT_00f694 = uVar3;
    bVar10 = DAT_00e007;
    DAT_00f696 = (ushort)bVar10;
  }
  for (bVar10 = 0; bVar2 = DAT_00c3d0, bVar10 < bVar2; bVar10 = bVar10 + 1) {
    sVar1 = *(short *)(uint3)((short)&DAT_00c3ec + (ushort)bVar10 * 10);
    bVar2 = *(byte *)(uint3)((*(byte *)(uint3)(*(short *)(uint3)(sVar1 * 10 + 0x631a) + 0x10) & 0xf)
                            + 0xcbe);
    if ((*(ushort *)(uint3)*(ushort *)(uint3)(sVar1 * 10 + 0x631c) & 0x100) != 0) {
      if ((bVar2 & 1) != 0) {
        DAT_00c3d4 = 1;
      }
      if ((bVar2 & 2) != 0) {
        DAT_00c3d5 = 1;
      }
      if (((bVar2 & 8) != 0) && (DAT_00c3d3 = 2, (DAT_0018b4 & 1) == 0)) {
        FUN_0b159e(bVar10,sVar1);
      }
    }
    cVar5 = DAT_00c3d3;
    if ((((cVar5 != '\x02') &&
         ((*(ushort *)(uint3)((short)&DAT_00c3ee + (ushort)bVar10 * 10) & 0x80) != 0)) &&
        ((bVar2 & 4) != 0)) && (DAT_00c3d3 = 1, (DAT_0018b4 & 1) == 0)) {
      FUN_0b159e(bVar10,sVar1);
    }
  }
  uVar3 = DAT_00fdaa;
  if (((uVar3 & 0x1000) == 0) || (DAT_002278 != '\0')) {
    uVar3 = DAT_00fd36;
    DAT_00fd36 = uVar3 & 0xfbff;
    uVar3 = DAT_00fd36;
    DAT_00fd36 = uVar3 & 0xefff;
  }
  else {
    uVar3 = DAT_00fd30;
    if ((uVar3 & 0x100) == 0) {
      uVar3 = DAT_00fd36;
      DAT_00fd36 = uVar3 & 0xfbff;
      uVar3 = DAT_00fd36;
      DAT_00fd36 = uVar3 & 0xefff;
    }
    else {
      uVar3 = DAT_00fd36;
      DAT_00fd36 = uVar3 | 0x400;
    }
  }
  if ((DAT_0018b5 & 1) == 0) {
    if (((DAT_0018b5 & 2) != 0) && (uVar3 = DAT_00fd36, (uVar3 & 0x2000) != 0)) {
      DAT_00c3d4 = 1;
    }
    cVar5 = DAT_00c3d4;
    if (((cVar5 == '\0') || (uVar3 = DAT_00fdaa, (uVar3 & 0x1000) == 0)) &&
       (uVar3 = DAT_00fd36, (uVar3 & 0x400) == 0)) {
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf;
    }
    else {
      uVar3 = PSW;
      PSW = uVar3 | 0x40;
    }
    uVar8 = PSW;
    uVar3 = DAT_00fd36;
    DAT_00fd36 = uVar3 & 0xffdf | ((uVar8 & 0x40) >> 6) << 5;
    if ((cVar6 == '\0') && (cVar6 = DAT_00c3d4, cVar6 != '\0')) {
      FUN_0b20f0();
    }
  }
  else {
    DAT_00c3d4 = 0;
    uVar3 = DAT_00fd36;
    DAT_00fd36 = uVar3 & 0xffdf;
  }
  if ((DAT_0018b6 & 1) == 0) {
    if (((DAT_0018b6 & 2) != 0) && (uVar3 = DAT_00fd36, (uVar3 & 0x4000) != 0)) {
      DAT_00c3d5 = 1;
    }
    cVar6 = DAT_00c3d5;
    if (((cVar6 == '\0') || (uVar3 = DAT_00fdaa, (uVar3 & 0x1000) == 0)) &&
       (uVar3 = DAT_00fd36, (uVar3 & 0x400) == 0)) {
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf;
    }
    else {
      uVar3 = PSW;
      PSW = uVar3 | 0x40;
    }
    uVar8 = PSW;
    uVar3 = DAT_00fd36;
    DAT_00fd36 = uVar3 & 0xffbf | uVar8 & 0x40;
    if ((cVar7 == '\0') && (cVar6 = DAT_00c3d5, cVar6 != '\0')) {
      FUN_0b211e();
    }
  }
  else {
    DAT_00c3d5 = 0;
    uVar3 = DAT_00fd36;
    DAT_00fd36 = uVar3 & 0xffbf;
  }
  if ((DAT_0018b4 & 1) == 0) {
    if ((((((DAT_0018b4 & 2) != 0) && (uVar3 = DAT_00fd22, (uVar3 & 0x200) != 0)) ||
         ((cVar6 = DAT_00c3d4, cVar6 != '\0' && ((DAT_0018b5 & 4) != 0)))) ||
        ((cVar6 = DAT_00c3d5, cVar6 != '\0' && ((DAT_0018b6 & 4) != 0)))) &&
       (cVar6 = DAT_00c3d3, cVar6 != '\x02')) {
      DAT_00c3d3 = 1;
    }
    if ((cVar4 == '\0') && (cVar4 = DAT_00c3d3, cVar4 != '\0')) {
      FUN_0b20ba();
    }
  }
  else {
    DAT_00c3d3 = 0;
  }
  uVar3 = DAT_00fd36;
  if ((uVar3 & 0x8000) == 0) {
    cVar4 = DAT_00c3d3;
    if (cVar4 == '\0') {
      uVar3 = DAT_00fd36;
      if ((((uVar3 & 0x400) == 0) || (uVar3 = DAT_00fd36, (uVar3 & 0x1000) != 0)) ||
         ((DAT_0018b4 & 1) != 0)) {
        uVar3 = PSW;
        PSW = uVar3 & 0xffbf;
      }
      else {
        uVar3 = PSW;
        PSW = uVar3 | 0x40;
      }
      uVar9 = DAT_00fd36;
      uVar8 = PSW;
      uVar3 = DAT_00fd36;
      DAT_00fd36 = uVar3 & 0xffef | ((uVar8 & 0x40) >> 6) << 4;
      DAT_00f3eb = '\0';
    }
    else if (cVar4 == '\x01') {
      uVar3 = DAT_00fdaa;
      if ((((uVar3 & 0x1000) == 0) || (uVar3 = DAT_00fd36, (uVar3 & 0x800) != 0)) &&
         ((uVar3 = DAT_00fd36, (uVar3 & 0x400) == 0 ||
          ((uVar3 = DAT_00fd36, (uVar3 & 0x800) == 0 || (uVar3 = DAT_00fd36, (uVar3 & 0x1000) != 0))
          )))) {
        uVar3 = PSW;
        PSW = uVar3 & 0xffbf;
      }
      else {
        uVar3 = PSW;
        PSW = uVar3 | 0x40;
      }
      uVar9 = DAT_00fd36;
      uVar8 = PSW;
      uVar3 = DAT_00fd36;
      DAT_00fd36 = uVar3 & 0xffef | ((uVar8 & 0x40) >> 6) << 4;
      DAT_00f3eb = '\0';
    }
    else if (cVar4 == '\x02') {
      uVar3 = DAT_00fdaa;
      if ((uVar3 & 0x1000) == 0) {
        uVar3 = DAT_00fd36;
        DAT_00fd36 = uVar3 & 0xffef;
      }
      else {
        if (DAT_00f3eb == '\0') {
          DAT_00f3eb = '\x05';
          uVar3 = DAT_00fd36;
          if ((uVar3 & 0x10) == 0) {
            uVar3 = DAT_00fd36;
            DAT_00fd36 = uVar3 | 0x10;
          }
          else {
            uVar3 = DAT_00fd36;
            DAT_00fd36 = uVar3 & 0xffef;
          }
        }
        DAT_00f3eb = DAT_00f3eb + -1;
      }
    }
  }
  else {
    uVar9 = DAT_00fd36;
    uVar8 = DAT_00fd38;
    uVar3 = DAT_00fd36;
    DAT_00fd36 = uVar3 & 0xffef | (uVar8 & 1) << 4;
  }
  return;
}


/* ---- disassembly ----
0b0c10  mov [-r0],r9
0b0c12  mov [-r0],r8
0b0c14  mov [-r0],r7
0b0c16  mov [-r0],r6
0b0c18  sub r0,#0x4
0b0c1a  movb RL4,0xc3d3
0b0c1e  cmpb RL4,#0x0
0b0c20  jmpr cc_EQ,0x0b0c2c
0b0c22  movb 0xc3d3,0xff1c
0b0c26  bset r9.0x0
0b0c28  bset 0xfd36.0x7
0b0c2a  jmpr cc_UC,0x0b0c2e
0b0c2c  LAB_0b0c2c: bclr r9.0x0
0b0c2e  LAB_0b0c2e: movb RL4,0xc3d4
0b0c32  cmpb RL4,#0x0
0b0c34  jmpr cc_EQ,0x0b0c40
0b0c36  movb 0xc3d4,0xff1c
0b0c3a  bset r9.0x1
0b0c3c  bset 0xfd36.0x8
0b0c3e  jmpr cc_UC,0x0b0c42
0b0c40  LAB_0b0c40: bclr r9.0x1
0b0c42  LAB_0b0c42: movb RL4,0xc3d5
0b0c46  cmpb RL4,#0x0
0b0c48  jmpr cc_EQ,0x0b0c54
0b0c4a  movb 0xc3d5,0xff1c
0b0c4e  bset r9.0x2
0b0c50  bset 0xfd36.0x9
0b0c52  jmpr cc_UC,0x0b0c56
0b0c54  LAB_0b0c54: bclr r9.0x2
0b0c56  LAB_0b0c56: jnb 0xfd0e.0xf,0x0b0cf8
0b0c5a  movbz r4,0x18b4
0b0c5e  and r4,#0x4
0b0c60  cmp r4,#0x0
0b0c62  jmpr cc_EQ,0x0b0cf0
0b0c64  mov r8,0xc886
0b0c68  and r8,#0xfff
0b0c6c  mov r4,0xf694
0b0c70  cpl r4
0b0c72  and r4,r8
0b0c74  mov [r0],r4
0b0c76  movbz r5,0xe007
0b0c7a  and r5,r8
0b0c7c  cmp r5,r8
0b0c7e  jmpr cc_NE,0x0b0c90
0b0c80  cmp r4,#0x0
0b0c82  jmpr cc_EQ,0x0b0c88
0b0c84  movb 0xf3ec,0xff1c
0b0c88  LAB_0b0c88: movb RL4,#0x1
0b0c8a  movb 0xf3ed,RL4
0b0c8e  jmpr cc_UC,0x0b0cb4
0b0c90  LAB_0b0c90: mov r4,[r0]
0b0c92  cmp r4,#0x0
0b0c94  jmpr cc_EQ,0x0b0c9c
0b0c96  movb 0xf3ed,0xff1c
0b0c9a  jmpr cc_UC,0x0b0cb4
0b0c9c  LAB_0b0c9c: movbz r4,0xe007
0b0ca0  cpl r4
0b0ca2  and r4,0xf696
0b0ca6  and r4,r8
0b0ca8  mov [r0],r4
0b0caa  cmp r4,#0x0
0b0cac  jmpr cc_EQ,0x0b0cb4
0b0cae  movb RL4,#0x1
0b0cb0  movb 0xf3ed,RL4
0b0cb4  LAB_0b0cb4: movb RL4,0xf3ed
0b0cb8  cmpb RL4,#0x0
0b0cba  jmpr cc_NE,0x0b0cc4
0b0cbc  movb RL5,#0x2
0b0cbe  movb 0xc3d3,RL5
0b0cc2  jmpr cc_UC,0x0b0ce0
0b0cc4  LAB_0b0cc4: movb RL4,0xf3ec
0b0cc8  cmpb RL4,0x1957
0b0ccc  jmpr cc_C,0x0b0cd6
0b0cce  movb RL5,#0x1
0b0cd0  movb 0xc3d3,RL5
0b0cd4  jmpr cc_UC,0x0b0ce0
0b0cd6  LAB_0b0cd6: subb 0xf3ec,0xff1e
0b0cda  movb RL4,#0x2
0b0cdc  movb 0xc3d3,RL4
0b0ce0  LAB_0b0ce0: mov r4,r8
0b0ce2  mov 0xf694,r4
0b0ce6  movbz r5,0xe007
0b0cea  mov 0xf696,r5
0b0cee  jmpr cc_UC,0x0b0d08
0b0cf0  LAB_0b0cf0: movb RL4,#0x2
0b0cf2  movb 0xc3d3,RL4
0b0cf6  jmpr cc_UC,0x0b0d08
0b0cf8  LAB_0b0cf8: movb 0xf3ec,0xff1c
0b0cfc  mov 0xf694,0xff1c
0b0d00  movbz r4,0xe007
0b0d04  mov 0xf696,r4
0b0d08  LAB_0b0d08: movb RL6,#0x0
0b0d0a  jmpr cc_UC,0x0b0db8
0b0d0c  LAB_0b0d0c: movbz r4,RL6
0b0d0e  mov r5,r4
0b0d10  shl r5,#0x2
0b0d12  add r5,r4
0b0d14  shl r5,#0x1
0b0d16  mov r4,[r5+#0xc3ec]
0b0d1a  mov [r0+#0x2],r4
0b0d1e  mov r1,r4
0b0d20  shl r1,#0x2
0b0d22  add r1,r4
0b0d24  shl r1,#0x1
0b0d26  mov r5,[r1+#0x631a]
0b0d2a  movb RL4,[r5+#0x10]
0b0d2e  movbz r4,RL4
0b0d30  and r4,#0xf
0b0d34  movb RL7,[r4+#0xcbe]
0b0d38  mov r4,[r1+#0x631c]
0b0d3c  mov r5,[r4]
0b0d3e  jnb r5.0x8,0x0b0d7e
0b0d42  movbz r4,RL7
0b0d44  and r4,#0x1
0b0d46  cmp r4,#0x0
0b0d48  jmpr cc_EQ,0x0b0d50
0b0d4a  movb RL4,#0x1
0b0d4c  movb 0xc3d4,RL4
0b0d50  LAB_0b0d50: movbz r4,RL7
0b0d52  and r4,#0x2
0b0d54  cmp r4,#0x0
0b0d56  jmpr cc_EQ,0x0b0d5e
0b0d58  movb RL4,#0x1
0b0d5a  movb 0xc3d5,RL4
0b0d5e  LAB_0b0d5e: movbz r4,RL7
0b0d60  and r4,#0x8
0b0d64  cmp r4,#0x0
0b0d66  jmpr cc_EQ,0x0b0d7e
0b0d68  movb RL4,#0x2
0b0d6a  movb 0xc3d3,RL4
0b0d6e  movbz r4,0x18b4
0b0d72  and r4,#0x1
0b0d74  cmp r4,#0x0
0b0d76  jmpr cc_NE,0x0b0d7e
0b0d78  movbz r12,RL6
0b0d7a  calls 0x0b159e
0b0d7e  LAB_0b0d7e: movb RL4,0xc3d3
0b0d82  cmpb RL4,#0x2
0b0d84  jmpr cc_EQ,0x0b0db6
0b0d86  movbz r4,RL6
0b0d88  mov r5,r4
0b0d8a  shl r5,#0x2
0b0d8c  add r5,r4
0b0d8e  shl r5,#0x1
0b0d90  mov r4,[r5+#0xc3ee]
0b0d94  jnb r4.0x7,0x0b0db6
0b0d98  movbz r4,RL7
0b0d9a  and r4,#0x4
0b0d9c  cmp r4,#0x0
0b0d9e  jmpr cc_EQ,0x0b0db6
0b0da0  movb RL4,#0x1
0b0da2  movb 0xc3d3,RL4
0b0da6  movbz r4,0x18b4
0b0daa  and r4,#0x1
0b0dac  cmp r4,#0x0
0b0dae  jmpr cc_NE,0x0b0db6
0b0db0  movbz r12,RL6
0b0db2  calls 0x0b159e
0b0db6  LAB_0b0db6: addb RL6,#0x1
0b0db8  LAB_0b0db8: cmpb RL6,0xc3d0
0b0dbc  jmpr cc_C,0x0b0d0c
0b0dbe  jnb 0xfdaa.0xc,0x0b0dd8
0b0dc2  movb RL4,0x2278
0b0dc6  cmpb RL4,#0x0
0b0dc8  jmpr cc_NE,0x0b0dd8
0b0dca  jnb 0xfd30.0x8,0x0b0dd2
0b0dce  bset 0xfd36.0xa
0b0dd0  jmpr cc_UC,0x0b0ddc
0b0dd2  LAB_0b0dd2: bclr 0xfd36.0xa
0b0dd4  bclr 0xfd36.0xc
0b0dd6  jmpr cc_UC,0x0b0ddc
0b0dd8  LAB_0b0dd8: bclr 0xfd36.0xa
0b0dda  bclr 0xfd36.0xc
0b0ddc  LAB_0b0ddc: movbz r4,0x18b5
0b0de0  and r4,#0x1
0b0de2  cmp r4,#0x0
0b0de4  jmpr cc_EQ,0x0b0dee
0b0de6  movb 0xc3d4,0xff1c
0b0dea  bclr 0xfd36.0x5
0b0dec  jmpr cc_UC,0x0b0e32
0b0dee  LAB_0b0dee: movb RL4,0x18b5
0b0df2  andb RL4,#0x2
0b0df4  cmpb RL4,#0x0
0b0df6  jmpr cc_EQ,0x0b0e02
0b0df8  jnb 0xfd36.0xd,0x0b0e02
0b0dfc  movb RL4,#0x1
0b0dfe  movb 0xc3d4,RL4
0b0e02  LAB_0b0e02: movb RL4,0xc3d4
0b0e06  cmpb RL4,#0x0
0b0e08  jmpr cc_EQ,0x0b0e12
0b0e0a  jmpr cc_UC,0x0b0e0c
0b0e0c  LAB_0b0e0c: jb 0xfdaa.0xc,0x0b0e18
0b0e10  jmpr cc_UC,0x0b0e12
0b0e12  LAB_0b0e12: jb 0xfd36.0xa,0x0b0e18
0b0e16  jmpr cc_UC,0x0b0e1c
0b0e18  LAB_0b0e18: bset 0xff10.0x6
0b0e1a  jmpr cc_UC,0x0b0e1e
0b0e1c  LAB_0b0e1c: bclr 0xff10.0x6
0b0e1e  LAB_0b0e1e: bmov 0xfd36.0x5,0xff10.0x6
0b0e22  jb r9.0x1,0x0b0e32
0b0e26  movb RL4,0xc3d4
0b0e2a  cmpb RL4,#0x0
0b0e2c  jmpr cc_EQ,0x0b0e32
0b0e2e  calls 0x0b20f0
0b0e32  LAB_0b0e32: movbz r4,0x18b6
0b0e36  and r4,#0x1
0b0e38  cmp r4,#0x0
0b0e3a  jmpr cc_EQ,0x0b0e44
0b0e3c  movb 0xc3d5,0xff1c
0b0e40  bclr 0xfd36.0x6
0b0e42  jmpr cc_UC,0x0b0e88
0b0e44  LAB_0b0e44: movb RL4,0x18b6
0b0e48  andb RL4,#0x2
0b0e4a  cmpb RL4,#0x0
0b0e4c  jmpr cc_EQ,0x0b0e58
0b0e4e  jnb 0xfd36.0xe,0x0b0e58
0b0e52  movb RL4,#0x1
0b0e54  movb 0xc3d5,RL4
0b0e58  LAB_0b0e58: movb RL4,0xc3d5
0b0e5c  cmpb RL4,#0x0
0b0e5e  jmpr cc_EQ,0x0b0e68
0b0e60  jmpr cc_UC,0x0b0e62
0b0e62  LAB_0b0e62: jb 0xfdaa.0xc,0x0b0e6e
0b0e66  jmpr cc_UC,0x0b0e68
0b0e68  LAB_0b0e68: jb 0xfd36.0xa,0x0b0e6e
0b0e6c  jmpr cc_UC,0x0b0e72
0b0e6e  LAB_0b0e6e: bset 0xff10.0x6
0b0e70  jmpr cc_UC,0x0b0e74
0b0e72  LAB_0b0e72: bclr 0xff10.0x6
0b0e74  LAB_0b0e74: bmov 0xfd36.0x6,0xff10.0x6
0b0e78  jb r9.0x2,0x0b0e88
0b0e7c  movb RL4,0xc3d5
0b0e80  cmpb RL4,#0x0
0b0e82  jmpr cc_EQ,0x0b0e88
0b0e84  calls 0x0b211e
0b0e88  LAB_0b0e88: movbz r4,0x18b4
0b0e8c  and r4,#0x1
0b0e8e  cmp r4,#0x0
0b0e90  jmpr cc_EQ,0x0b0e98
0b0e92  movb 0xc3d3,0xff1c
0b0e96  jmpr cc_UC,0x0b0ee8
0b0e98  LAB_0b0e98: movb RL4,0x18b4
0b0e9c  andb RL4,#0x2
0b0e9e  cmpb RL4,#0x0
0b0ea0  jmpr cc_EQ,0x0b0ea6
0b0ea2  jb 0xfd22.0x9,0x0b0eca
0b0ea6  LAB_0b0ea6: movb RL4,0xc3d4
0b0eaa  cmpb RL4,#0x0
0b0eac  jmpr cc_EQ,0x0b0eb8
0b0eae  movb RL5,0x18b5
0b0eb2  andb RL5,#0x4
0b0eb4  cmpb RL5,#0x0
0b0eb6  jmpr cc_NE,0x0b0eca
0b0eb8  LAB_0b0eb8: movb RL4,0xc3d5
0b0ebc  cmpb RL4,#0x0
0b0ebe  jmpr cc_EQ,0x0b0ed8
0b0ec0  movb RL5,0x18b6
0b0ec4  andb RL5,#0x4
0b0ec6  cmpb RL5,#0x0
0b0ec8  jmpr cc_EQ,0x0b0ed8
0b0eca  LAB_0b0eca: movb RL4,0xc3d3
0b0ece  cmpb RL4,#0x2
0b0ed0  jmpr cc_EQ,0x0b0ed8
0b0ed2  movb RL5,#0x1
0b0ed4  movb 0xc3d3,RL5
0b0ed8  LAB_0b0ed8: jb r9.0x0,0x0b0ee8
0b0edc  movb RL4,0xc3d3
0b0ee0  cmpb RL4,#0x0
0b0ee2  jmpr cc_EQ,0x0b0ee8
0b0ee4  calls 0x0b20ba
0b0ee8  LAB_0b0ee8: jb 0xfd36.0xf,0x0b0f7a
0b0eec  movb RL4,0xc3d3
0b0ef0  cmpb RL4,#0x0
0b0ef2  jmpr cc_EQ,0x0b0f52
0b0ef4  cmpb RL4,#0x1
0b0ef6  jmpr cc_EQ,0x0b0efe
0b0ef8  cmpb RL4,#0x2
0b0efa  jmpr cc_EQ,0x0b0f2c
0b0efc  jmpr cc_UC,0x0b0f7e
0b0efe  LAB_0b0efe: jnb 0xfdaa.0xc,0x0b0f0a
0b0f02  jmpr cc_UC,0x0b0f04
0b0f04  LAB_0b0f04: jb 0xfd36.0xb,0x0b0f0a
0b0f08  jmpr cc_UC,0x0b0f1c
0b0f0a  LAB_0b0f0a: jnb 0xfd36.0xa,0x0b0f20
0b0f0e  jmpr cc_UC,0x0b0f10
0b0f10  LAB_0b0f10: jb 0xfd36.0xb,0x0b0f16
0b0f14  jmpr cc_UC,0x0b0f20
0b0f16  LAB_0b0f16: jb 0xfd36.0xc,0x0b0f20
0b0f1a  jmpr cc_UC,0x0b0f1c
0b0f1c  LAB_0b0f1c: bset 0xff10.0x6
0b0f1e  jmpr cc_UC,0x0b0f22
0b0f20  LAB_0b0f20: bclr 0xff10.0x6
0b0f22  LAB_0b0f22: bmov 0xfd36.0x4,0xff10.0x6
0b0f26  movb 0xf3eb,0xff1c
0b0f2a  jmpr cc_UC,0x0b0f7e
0b0f2c  LAB_0b0f2c: jnb 0xfdaa.0xc,0x0b0f4e
0b0f30  movb RL4,0xf3eb
0b0f34  cmpb RL4,#0x0
0b0f36  jmpr cc_NE,0x0b0f48
0b0f38  movb RL5,#0x5
0b0f3a  movb 0xf3eb,RL5
0b0f3e  jb 0xfd36.0x4,0x0b0f46
0b0f42  bset 0xfd36.0x4
0b0f44  jmpr cc_UC,0x0b0f48
0b0f46  LAB_0b0f46: bclr 0xfd36.0x4
0b0f48  LAB_0b0f48: addb 0xf3eb,0xff1e
0b0f4c  jmpr cc_UC,0x0b0f7e
0b0f4e  LAB_0b0f4e: bclr 0xfd36.0x4
0b0f50  jmpr cc_UC,0x0b0f7e
0b0f52  LAB_0b0f52: jnb 0xfd36.0xa,0x0b0f6e
0b0f56  jmpr cc_UC,0x0b0f58
0b0f58  LAB_0b0f58: jb 0xfd36.0xc,0x0b0f6e
0b0f5c  jmpr cc_UC,0x0b0f5e
0b0f5e  LAB_0b0f5e: movb RL4,0x18b4
0b0f62  andb RL4,#0x1
0b0f64  cmpb RL4,#0x0
0b0f66  jmpr cc_EQ,0x0b0f6a
0b0f68  jmpr cc_UC,0x0b0f6e
0b0f6a  LAB_0b0f6a: bset 0xff10.0x6
0b0f6c  jmpr cc_UC,0x0b0f70
0b0f6e  LAB_0b0f6e: bclr 0xff10.0x6
0b0f70  LAB_0b0f70: bmov 0xfd36.0x4,0xff10.0x6
0b0f74  movb 0xf3eb,0xff1c
0b0f78  jmpr cc_UC,0x0b0f7e
0b0f7a  LAB_0b0f7a: bmov 0xfd36.0x4,0xfd38.0x0
0b0f7e  LAB_0b0f7e: add r0,#0x4
0b0f80  mov r6,[r0+]
0b0f82  mov r7,[r0+]
0b0f84  mov r8,[r0+]
0b0f86  mov r9,[r0+]
0b0f88  rets
*/
