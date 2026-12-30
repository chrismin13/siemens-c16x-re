// diag_sec_seed_key_gen @ 0a8a7e  (1992 bytes)

/* Called from 0a24a6 (UDS/KWP $27 SecurityAccess): generates 24-bit seed from T1*T1 (0xE080..82 or
   0xE088..8A) and computes expected 24-bit key via 64-step LFSR (init 0xC541A9) into 0xE083..85 /
   0xE08B..8D */

void diag_sec_seed_key_gen(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  short sVar6;
  byte bVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  short sVar11;
  ushort uVar12;
  ushort uVar13;
  undefined2 local_18;
  undefined1 local_16 [6];
  byte local_10;
  byte local_f;
  byte local_e;
  byte local_a;
  
  cVar5 = DAT_00e075;
  if (cVar5 == '\x01') {
    sVar11 = T1;
    sVar6 = T1;
    local_18 = sVar11 * sVar6;
    cVar5 = DAT_00e076;
    if (cVar5 == '\x02') {
      if (local_18 == 0) {
        local_18 = 1;
      }
    }
    else {
      cVar5 = DAT_00e076;
      if ((cVar5 == '\x03') && (local_18 == 0)) {
        local_18 = 1;
      }
    }
    DAT_00e082 = *(undefined1 *)((uint3)((ushort)&local_18 & 0x3fff) + 0xf0000);
    DAT_00e081 = *(undefined1 *)((uint3)((short)&local_18 + 1U & 0x3fff) + 0xf0000);
    v_diag_sec_seed_l1 = *(undefined1 *)((uint3)((ushort)local_16 & 0x3fff) + 0xf0000);
    local_10 = 0;
    uVar12 = 0x41a9;
    uVar13 = 0xc5;
    uVar10 = local_18 & 0xff00;
    uVar9 = (ushort)DAT_003ed7 * 0x100 + (local_18 & 0xff);
    while (local_10 < 0x40) {
      uVar3 = uVar12 & 1 ^ uVar10 & 1;
      uVar8 = uVar12 >> 1 | uVar13 << 0xf;
      uVar4 = uVar3 << 7;
      uVar2 = uVar13 >> 1 | uVar4;
      bVar7 = (byte)uVar3;
      if (((byte)(uVar8 >> 3) & 1) == bVar7) {
        uVar8 = uVar12 >> 1 & 0x7ff7 | uVar13 << 0xf;
      }
      else {
        uVar8 = uVar8 | 8;
      }
      if (((byte)(uVar8 >> 5) & 1) == bVar7) {
        uVar8 = uVar8 & 0xffdf;
      }
      else {
        uVar8 = uVar8 | 0x20;
      }
      if (((byte)(uVar8 >> 0xc) & 1) == bVar7) {
        uVar8 = uVar8 & 0xefff;
      }
      else {
        uVar8 = uVar8 | 0x1000;
      }
      if ((byte)(uVar8 >> 0xf) == bVar7) {
        uVar12 = uVar8 & 0x7fff;
      }
      else {
        uVar12 = uVar8 | 0x8000;
      }
      if (((byte)(uVar2 >> 4) & 1) == bVar7) {
        uVar13 = uVar13 >> 1 & 0xffef | uVar4;
      }
      else {
        uVar13 = uVar2 | 0x10;
      }
      uVar8 = uVar10 >> 1;
      uVar3 = uVar9 << 0xf;
      uVar2 = uVar9 >> 1;
      local_10 = local_10 + 1;
      uVar10 = (ushort)DAT_003ed9 * 0x100 + (ushort)DAT_003ed8;
      uVar9 = (ushort)DAT_003edb * 0x100 + (ushort)DAT_003eda +
              (ushort)CARRY2((ushort)DAT_003ed9 * 0x100,(ushort)DAT_003ed8);
      if (local_10 != 0x20) {
        uVar10 = uVar8 | uVar3;
        uVar9 = uVar2;
      }
    }
    local_a = 0;
    sVar11 = 0;
    do {
      sVar6 = 0xb - sVar11;
      uVar9 = uVar12;
      uVar10 = uVar13;
      while (bVar1 = sVar6 != 0, sVar6 = sVar6 + -1, bVar1) {
        uVar9 = uVar9 >> 1 | uVar10 << 0xf;
        uVar10 = uVar10 >> 1;
      }
      local_a = local_a | (byte)((uVar9 & 1) << 7 - sVar11);
      sVar11 = sVar11 + 1;
    } while (sVar11 < 8);
    local_f = 0;
    sVar11 = 0;
    do {
      sVar6 = 0xf - sVar11;
      uVar9 = uVar12;
      uVar10 = uVar13;
      while (bVar1 = sVar6 != 0, sVar6 = sVar6 + -1, bVar1) {
        uVar9 = uVar9 >> 1 | uVar10 << 0xf;
        uVar10 = uVar10 >> 1;
      }
      local_f = local_f | (byte)((uVar9 & 1) << 7 - sVar11);
      sVar11 = sVar11 + 1;
    } while (sVar11 < 4);
    sVar11 = 0;
    do {
      sVar6 = 0x17 - sVar11;
      uVar9 = uVar12;
      uVar10 = uVar13;
      while (bVar1 = sVar6 != 0, sVar6 = sVar6 + -1, bVar1) {
        uVar9 = uVar9 >> 1 | uVar10 << 0xf;
        uVar10 = uVar10 >> 1;
      }
      local_f = local_f | (byte)((uVar9 & 1) << 3 - sVar11);
      sVar11 = sVar11 + 1;
    } while (sVar11 < 4);
    local_e = 0;
    sVar11 = 0;
    do {
      sVar6 = 3 - sVar11;
      uVar9 = uVar12;
      uVar10 = uVar13;
      while (bVar1 = sVar6 != 0, sVar6 = sVar6 + -1, bVar1) {
        uVar9 = uVar9 >> 1 | uVar10 << 0xf;
        uVar10 = uVar10 >> 1;
      }
      local_e = local_e | (byte)((uVar9 & 1) << 7 - sVar11);
      sVar11 = sVar11 + 1;
    } while (sVar11 < 4);
    sVar11 = 0;
    do {
      sVar6 = 0x13 - sVar11;
      uVar9 = uVar12;
      uVar10 = uVar13;
      while (bVar1 = sVar6 != 0, sVar6 = sVar6 + -1, bVar1) {
        uVar9 = uVar9 >> 1 | uVar10 << 0xf;
        uVar10 = uVar10 >> 1;
      }
      local_e = local_e | (byte)((uVar9 & 1) << 3 - sVar11);
      sVar11 = sVar11 + 1;
    } while (sVar11 < 4);
    v_diag_sec_key_l1 = local_a;
    DAT_00e084 = local_f;
    DAT_00e085 = local_e;
  }
  else {
    sVar11 = T1;
    sVar6 = T1;
    local_18 = sVar11 * sVar6;
    cVar5 = DAT_00e076;
    if (cVar5 == '\x02') {
      if (local_18 == 0) {
        local_18 = 1;
      }
    }
    else {
      cVar5 = DAT_00e076;
      if ((cVar5 == '\x03') && (local_18 == 0)) {
        local_18 = 1;
      }
    }
    DAT_00e08a = *(undefined1 *)((uint3)((ushort)&local_18 & 0x3fff) + 0xf0000);
    DAT_00e089 = *(undefined1 *)((uint3)((short)&local_18 + 1U & 0x3fff) + 0xf0000);
    v_diag_sec_seed_l2 = *(undefined1 *)((uint3)((ushort)local_16 & 0x3fff) + 0xf0000);
    local_10 = 0;
    uVar12 = 0x41a9;
    uVar13 = 0xc5;
    uVar10 = local_18 & 0xff00;
    uVar9 = (ushort)DAT_003edc * 0x100 + (local_18 & 0xff);
    while (local_10 < 0x40) {
      uVar3 = uVar12 & 1 ^ uVar10 & 1;
      uVar8 = uVar12 >> 1 | uVar13 << 0xf;
      uVar4 = uVar3 << 7;
      uVar2 = uVar13 >> 1 | uVar4;
      bVar7 = (byte)uVar3;
      if (((byte)(uVar8 >> 3) & 1) == bVar7) {
        uVar8 = uVar12 >> 1 & 0x7ff7 | uVar13 << 0xf;
      }
      else {
        uVar8 = uVar8 | 8;
      }
      if (((byte)(uVar8 >> 5) & 1) == bVar7) {
        uVar8 = uVar8 & 0xffdf;
      }
      else {
        uVar8 = uVar8 | 0x20;
      }
      if (((byte)(uVar8 >> 0xc) & 1) == bVar7) {
        uVar8 = uVar8 & 0xefff;
      }
      else {
        uVar8 = uVar8 | 0x1000;
      }
      if ((byte)(uVar8 >> 0xf) == bVar7) {
        uVar12 = uVar8 & 0x7fff;
      }
      else {
        uVar12 = uVar8 | 0x8000;
      }
      if (((byte)(uVar2 >> 4) & 1) == bVar7) {
        uVar13 = uVar13 >> 1 & 0xffef | uVar4;
      }
      else {
        uVar13 = uVar2 | 0x10;
      }
      uVar8 = uVar10 >> 1;
      uVar3 = uVar9 << 0xf;
      uVar2 = uVar9 >> 1;
      local_10 = local_10 + 1;
      uVar10 = (ushort)DAT_003ede * 0x100 + (ushort)DAT_003edd;
      uVar9 = (ushort)DAT_003ee0 * 0x100 + (ushort)DAT_003edf +
              (ushort)CARRY2((ushort)DAT_003ede * 0x100,(ushort)DAT_003edd);
      if (local_10 != 0x20) {
        uVar10 = uVar8 | uVar3;
        uVar9 = uVar2;
      }
    }
    local_a = 0;
    sVar11 = 0;
    do {
      sVar6 = 0xb - sVar11;
      uVar9 = uVar12;
      uVar10 = uVar13;
      while (bVar1 = sVar6 != 0, sVar6 = sVar6 + -1, bVar1) {
        uVar9 = uVar9 >> 1 | uVar10 << 0xf;
        uVar10 = uVar10 >> 1;
      }
      local_a = local_a | (byte)((uVar9 & 1) << 7 - sVar11);
      sVar11 = sVar11 + 1;
    } while (sVar11 < 8);
    local_f = 0;
    sVar11 = 0;
    do {
      sVar6 = 0xf - sVar11;
      uVar9 = uVar12;
      uVar10 = uVar13;
      while (bVar1 = sVar6 != 0, sVar6 = sVar6 + -1, bVar1) {
        uVar9 = uVar9 >> 1 | uVar10 << 0xf;
        uVar10 = uVar10 >> 1;
      }
      local_f = local_f | (byte)((uVar9 & 1) << 7 - sVar11);
      sVar11 = sVar11 + 1;
    } while (sVar11 < 4);
    sVar11 = 0;
    do {
      sVar6 = 0x17 - sVar11;
      uVar9 = uVar12;
      uVar10 = uVar13;
      while (bVar1 = sVar6 != 0, sVar6 = sVar6 + -1, bVar1) {
        uVar9 = uVar9 >> 1 | uVar10 << 0xf;
        uVar10 = uVar10 >> 1;
      }
      local_f = local_f | (byte)((uVar9 & 1) << 3 - sVar11);
      sVar11 = sVar11 + 1;
    } while (sVar11 < 4);
    local_e = 0;
    sVar11 = 0;
    do {
      sVar6 = 3 - sVar11;
      uVar9 = uVar12;
      uVar10 = uVar13;
      while (bVar1 = sVar6 != 0, sVar6 = sVar6 + -1, bVar1) {
        uVar9 = uVar9 >> 1 | uVar10 << 0xf;
        uVar10 = uVar10 >> 1;
      }
      local_e = local_e | (byte)((uVar9 & 1) << 7 - sVar11);
      sVar11 = sVar11 + 1;
    } while (sVar11 < 4);
    sVar11 = 0;
    do {
      sVar6 = 0x13 - sVar11;
      uVar9 = uVar12;
      uVar10 = uVar13;
      while (bVar1 = sVar6 != 0, sVar6 = sVar6 + -1, bVar1) {
        uVar9 = uVar9 >> 1 | uVar10 << 0xf;
        uVar10 = uVar10 >> 1;
      }
      local_e = local_e | (byte)((uVar9 & 1) << 3 - sVar11);
      sVar11 = sVar11 + 1;
    } while (sVar11 < 4);
    v_diag_sec_key_l2 = local_a;
    DAT_00e08c = local_f;
    DAT_00e08d = local_e;
  }
  return;
}


/* ---- disassembly ----
0a8a7e  mov [-r0],r9
0a8a80  mov [-r0],r8
0a8a82  mov [-r0],r7
0a8a84  mov [-r0],r6
0a8a86  sub r0,#0x10
0a8a8a  movb RL4,0xe075
0a8a8e  cmpb RL4,#0x1
0a8a90  jmpa cc_NE,0x0a8e68
0a8a94  mov r4,0xfe52
0a8a98  mov r5,0xfe52
0a8a9c  mulu r4,r5
0a8a9e  mov r4,0xfe0e
0a8aa2  mov r5,#0x0
0a8aa4  mov [r0],r4
0a8aa6  mov [r0+#0x2],r5
0a8aaa  mov r2,r0
0a8aac  mov [r0+#0xc],r2
0a8ab0  movb RL4,0xe076
0a8ab4  cmpb RL4,#0x2
0a8ab6  jmpr cc_NE,0x0a8aca
0a8ab8  mov r4,[r0]
0a8aba  and r4,#0xffff
0a8abe  mov [r0],r4
0a8ac0  cmp r4,#0x0
0a8ac2  jmpr cc_NE,0x0a8af6
0a8ac4  mov r3,#0x1
0a8ac6  mov [r0],r3
0a8ac8  jmpr cc_UC,0x0a8af6
0a8aca  LAB_0a8aca: movb RL4,0xe076
0a8ace  cmpb RL4,#0x3
0a8ad0  jmpr cc_NE,0x0a8af6
0a8ad2  mov r4,[r0]
0a8ad4  mov r5,[r0+#0x2]
0a8ad8  and r4,#0xffff
0a8adc  and r5,#0xff
0a8ae0  mov [r0],r4
0a8ae2  mov [r0+#0x2],r5
0a8ae6  mov r2,r4
0a8ae8  or r2,r5
0a8aea  jmpr cc_NE,0x0a8af6
0a8aec  mov r4,#0x1
0a8aee  mov r5,#0x0
0a8af0  mov [r0],r4
0a8af2  mov [r0+#0x2],r5
0a8af6  LAB_0a8af6: mov r4,[r0+#0xc]
0a8afa  movb 0xe082,[r4]
0a8afe  movb RL5,[r4+#0x1]
0a8b02  movb 0xe081,RL5
0a8b06  movb RL3,[r4+#0x2]
0a8b0a  movb 0xe080,RL3
0a8b0e  movb RL4,#0x0
0a8b10  movb [r0+#0x8],RL4
0a8b14  mov r8,#0x0
0a8b16  mov r9,#0x0
0a8b18  mov r13,#0x41a9
0a8b1c  mov r14,#0xc5
0a8b20  extp 0x0, #0x1
0a8b24  movbz r4,0x3edb
0a8b28  mov r5,#0x0
0a8b2a  mov r5,r4
0a8b2c  shl r5,#0x8
0a8b2e  mov r4,0xff1c
0a8b32  mov [r0+#0x4],r4
0a8b36  mov [r0+#0x6],r5
0a8b3a  extp 0x0, #0x1
0a8b3e  movbz r4,0x3eda
0a8b42  mov r5,#0x0
0a8b44  mov r5,r4
0a8b46  mov r4,0xff1c
0a8b4a  mov r10,[r0+#0x4]
0a8b4e  mov r11,[r0+#0x6]
0a8b52  add r10,r4
0a8b54  addc r11,r5
0a8b56  mov [r0+#0x4],r10
0a8b5a  mov [r0+#0x6],r11
0a8b5e  extp 0x0, #0x1
0a8b62  movbz r4,0x3ed9
0a8b66  mov r5,#0x0
0a8b68  movb RH5,RL5
0a8b6a  movb RL5,RH4
0a8b6c  shl r4,#0x8
0a8b6e  add r10,r4
0a8b70  addc r11,r5
0a8b72  mov [r0+#0x4],r10
0a8b76  mov [r0+#0x6],r11
0a8b7a  extp 0x0, #0x1
0a8b7e  movbz r4,0x3ed8
0a8b82  mov r5,#0x0
0a8b84  add r10,r4
0a8b86  addc r11,r5
0a8b88  mov [r0+#0x4],r10
0a8b8c  mov [r0+#0x6],r11
0a8b90  extp 0x0, #0x1
0a8b94  movbz r4,0x3ed7
0a8b98  mov r5,r4
0a8b9a  shl r5,#0x8
0a8b9c  mov r4,0xff1c
0a8ba0  add r8,r4
0a8ba2  addc r9,r5
0a8ba4  mov r4,[r0]
0a8ba6  mov r5,[r0+#0x2]
0a8baa  and r4,#0x0
0a8bac  and r5,#0xff
0a8bb0  mov r4,r5
0a8bb2  mov r5,0xff1c
0a8bb6  add r8,r4
0a8bb8  addc r9,r5
0a8bba  mov r4,[r0]
0a8bbc  mov r5,[r0+#0x2]
0a8bc0  and r4,#0xff00
0a8bc4  and r5,#0x0
0a8bc6  add r8,r4
0a8bc8  addc r9,r5
0a8bca  mov r4,[r0]
0a8bcc  mov r5,[r0+#0x2]
0a8bd0  and r4,#0xff
0a8bd4  and r5,#0x0
0a8bd6  mov r5,r4
0a8bd8  mov r4,0xff1c
0a8bdc  add r8,r4
0a8bde  addc r9,r5
0a8be0  jmpa cc_UC,0x0a8d1e
0a8be4  LAB_0a8be4: mov r4,#0x1
0a8be6  mov r5,#0x0
0a8be8  and r4,r13
0a8bea  and r5,r14
0a8bec  mov r10,#0x1
0a8bee  mov r11,#0x0
0a8bf0  and r10,r8
0a8bf2  and r11,r9
0a8bf4  xor r4,r10
0a8bf6  xor r5,r11
0a8bf8  mov r15,r4
0a8bfa  mov r4,r13
0a8bfc  mov r5,r14
0a8bfe  shr r4,#0x1
0a8c00  bmov r4.0xf,r5.0x0
0a8c04  shr r5,#0x1
0a8c06  and r4,#0xffff
0a8c0a  and r5,#0x7f
0a8c0e  mov r13,r4
0a8c10  mov r14,r5
0a8c12  mov r4,r15
0a8c14  movbz r10,RL4
0a8c16  mov r11,#0x0
0a8c18  mov r11,r10
0a8c1a  shl r11,#0x7
0a8c1c  mov r10,0xff1c
0a8c20  or r13,r10
0a8c22  or r14,r11
0a8c24  mov r4,r13
0a8c26  mov r5,r14
0a8c28  mov r2,r5
0a8c2a  shr r4,#0x3
0a8c2c  shr r5,#0x3
0a8c2e  shl r2,#0xd
0a8c30  or r4,r2
0a8c32  and r4,#0x1
0a8c34  and r5,#0x0
0a8c36  movb RL6,RL4
0a8c38  mov r4,r15
0a8c3a  xorb RL6,RL4
0a8c3c  cmpb RL6,#0x0
0a8c3e  jmpr cc_NE,0x0a8c4a
0a8c40  and r13,#0xfff7
0a8c44  and r14,#0xffff
0a8c48  jmpr cc_UC,0x0a8c50
0a8c4a  LAB_0a8c4a: or r13,#0x8
0a8c4e  or r14,#0x0
0a8c50  LAB_0a8c50: mov r4,r13
0a8c52  mov r5,r14
0a8c54  mov r2,r5
0a8c56  shr r4,#0x5
0a8c58  shr r5,#0x5
0a8c5a  shl r2,#0xb
0a8c5c  or r4,r2
0a8c5e  and r4,#0x1
0a8c60  and r5,#0x0
0a8c62  movb RL6,RL4
0a8c64  mov r4,r15
0a8c66  xorb RL6,RL4
0a8c68  cmpb RL6,#0x0
0a8c6a  jmpr cc_NE,0x0a8c76
0a8c6c  and r13,#0xffdf
0a8c70  and r14,#0xffff
0a8c74  jmpr cc_UC,0x0a8c7c
0a8c76  LAB_0a8c76: or r13,#0x20
0a8c7a  or r14,#0x0
0a8c7c  LAB_0a8c7c: mov r4,r13
0a8c7e  mov r5,r14
0a8c80  mov r2,r5
0a8c82  shr r4,#0xc
0a8c84  shr r5,#0xc
0a8c86  shl r2,#0x4
0a8c88  or r4,r2
0a8c8a  and r4,#0x1
0a8c8c  and r5,#0x0
0a8c8e  movb RL6,RL4
0a8c90  mov r4,r15
0a8c92  xorb RL6,RL4
0a8c94  cmpb RL6,#0x0
0a8c96  jmpr cc_NE,0x0a8ca2
0a8c98  and r13,#0xefff
0a8c9c  and r14,#0xffff
0a8ca0  jmpr cc_UC,0x0a8ca8
0a8ca2  LAB_0a8ca2: or r13,#0x1000
0a8ca6  or r14,#0x0
0a8ca8  LAB_0a8ca8: mov r4,r13
0a8caa  mov r5,r14
0a8cac  mov r2,r5
0a8cae  shr r4,#0xf
0a8cb0  shr r5,#0xf
0a8cb2  shl r2,#0x1
0a8cb4  or r4,r2
0a8cb6  and r4,#0x1
0a8cb8  and r5,#0x0
0a8cba  movb RL6,RL4
0a8cbc  mov r4,r15
0a8cbe  xorb RL6,RL4
0a8cc0  cmpb RL6,#0x0
0a8cc2  jmpr cc_NE,0x0a8cce
0a8cc4  and r13,#0x7fff
0a8cc8  and r14,#0xffff
0a8ccc  jmpr cc_UC,0x0a8cd4
0a8cce  LAB_0a8cce: or r13,#0x8000
0a8cd2  or r14,#0x0
0a8cd4  LAB_0a8cd4: mov r4,r13
0a8cd6  mov r5,r14
0a8cd8  mov r4,r5
0a8cda  shr r4,#0x4
0a8cdc  mov r5,0xff1c
0a8ce0  and r4,#0x1
0a8ce2  and r5,#0x0
0a8ce4  movb RL6,RL4
0a8ce6  mov r4,r15
0a8ce8  xorb RL6,RL4
0a8cea  cmpb RL6,#0x0
0a8cec  jmpr cc_NE,0x0a8cf8
0a8cee  and r13,#0xffff
0a8cf2  and r14,#0xffef
0a8cf6  jmpr cc_UC,0x0a8cfe
0a8cf8  LAB_0a8cf8: or r13,#0x0
0a8cfa  or r14,#0x10
0a8cfe  LAB_0a8cfe: shr r8,#0x1
0a8d00  bmov r8.0xf,r9.0x0
0a8d04  shr r9,#0x1
0a8d06  movb RL4,[r0+#0x8]
0a8d0a  addb RL4,#0x1
0a8d0c  movb [r0+#0x8],RL4
0a8d10  cmpb RL4,#0x20
0a8d14  jmpr cc_NE,0x0a8d1e
0a8d16  mov r8,[r0+#0x4]
0a8d1a  mov r9,[r0+#0x6]
0a8d1e  LAB_0a8d1e: movb RL4,[r0+#0x8]
0a8d22  cmpb RL4,#0x40
0a8d26  jmpa cc_C,0x0a8be4
0a8d2a  movb RL5,#0x0
0a8d2c  movb [r0+#0xe],RL5
0a8d30  mov r12,#0x0
0a8d32  LAB_0a8d32: mov r2,#0xb
0a8d34  sub r2,r12
0a8d36  mov r4,r13
0a8d38  mov r5,r14
0a8d3a  jmpr cc_UC,0x0a8d44
0a8d3c  LAB_0a8d3c: shr r4,#0x1
0a8d3e  bmov r4.0xf,r5.0x0
0a8d42  shr r5,#0x1
0a8d44  LAB_0a8d44: cmpd1 r2,#0x0
0a8d46  jmpr cc_NE,0x0a8d3c
0a8d48  and r4,#0x1
0a8d4a  and r5,#0x0
0a8d4c  movb RL7,RL4
0a8d4e  mov r4,#0x7
0a8d50  sub r4,r12
0a8d52  movbz r5,RL7
0a8d54  shl r5,r4
0a8d56  movb RL4,[r0+#0xe]
0a8d5a  orb RL4,RL5
0a8d5c  movb [r0+#0xe],RL4
0a8d60  add r12,#0x1
0a8d62  cmp r12,#0x8
0a8d66  jmpr cc_SLT,0x0a8d32
0a8d68  movb RL5,#0x0
0a8d6a  movb [r0+#0x9],RL5
0a8d6e  mov r12,#0x0
0a8d70  LAB_0a8d70: mov r2,#0xf
0a8d72  sub r2,r12
0a8d74  mov r4,r13
0a8d76  mov r5,r14
0a8d78  jmpr cc_UC,0x0a8d82
0a8d7a  LAB_0a8d7a: shr r4,#0x1
0a8d7c  bmov r4.0xf,r5.0x0
0a8d80  shr r5,#0x1
0a8d82  LAB_0a8d82: cmpd1 r2,#0x0
0a8d84  jmpr cc_NE,0x0a8d7a
0a8d86  and r4,#0x1
0a8d88  and r5,#0x0
0a8d8a  movb RL7,RL4
0a8d8c  mov r4,#0x7
0a8d8e  sub r4,r12
0a8d90  movbz r5,RL7
0a8d92  shl r5,r4
0a8d94  movb RL4,[r0+#0x9]
0a8d98  orb RL4,RL5
0a8d9a  movb [r0+#0x9],RL4
0a8d9e  add r12,#0x1
0a8da0  cmp r12,#0x4
0a8da2  jmpr cc_SLT,0x0a8d70
0a8da4  mov r12,#0x0
0a8da6  LAB_0a8da6: mov r2,#0x17
0a8daa  sub r2,r12
0a8dac  mov r4,r13
0a8dae  mov r5,r14
0a8db0  jmpr cc_UC,0x0a8dba
0a8db2  LAB_0a8db2: shr r4,#0x1
0a8db4  bmov r4.0xf,r5.0x0
0a8db8  shr r5,#0x1
0a8dba  LAB_0a8dba: cmpd1 r2,#0x0
0a8dbc  jmpr cc_NE,0x0a8db2
0a8dbe  and r4,#0x1
0a8dc0  and r5,#0x0
0a8dc2  movb RL7,RL4
0a8dc4  mov r4,#0x3
0a8dc6  sub r4,r12
0a8dc8  movbz r5,RL7
0a8dca  shl r5,r4
0a8dcc  movb RL4,[r0+#0x9]
0a8dd0  orb RL4,RL5
0a8dd2  movb [r0+#0x9],RL4
0a8dd6  add r12,#0x1
0a8dd8  cmp r12,#0x4
0a8dda  jmpr cc_SLT,0x0a8da6
0a8ddc  movb RL5,#0x0
0a8dde  movb [r0+#0xa],RL5
0a8de2  mov r12,#0x0
0a8de4  LAB_0a8de4: mov r2,#0x3
0a8de6  sub r2,r12
0a8de8  mov r4,r13
0a8dea  mov r5,r14
0a8dec  jmpr cc_UC,0x0a8df6
0a8dee  LAB_0a8dee: shr r4,#0x1
0a8df0  bmov r4.0xf,r5.0x0
0a8df4  shr r5,#0x1
0a8df6  LAB_0a8df6: cmpd1 r2,#0x0
0a8df8  jmpr cc_NE,0x0a8dee
0a8dfa  and r4,#0x1
0a8dfc  and r5,#0x0
0a8dfe  movb RL7,RL4
0a8e00  mov r4,#0x7
0a8e02  sub r4,r12
0a8e04  movbz r5,RL7
0a8e06  shl r5,r4
0a8e08  movb RL4,[r0+#0xa]
0a8e0c  orb RL4,RL5
0a8e0e  movb [r0+#0xa],RL4
0a8e12  add r12,#0x1
0a8e14  cmp r12,#0x4
0a8e16  jmpr cc_SLT,0x0a8de4
0a8e18  mov r12,#0x0
0a8e1a  LAB_0a8e1a: mov r2,#0x13
0a8e1e  sub r2,r12
0a8e20  mov r4,r13
0a8e22  mov r5,r14
0a8e24  jmpr cc_UC,0x0a8e2e
0a8e26  LAB_0a8e26: shr r4,#0x1
0a8e28  bmov r4.0xf,r5.0x0
0a8e2c  shr r5,#0x1
0a8e2e  LAB_0a8e2e: cmpd1 r2,#0x0
0a8e30  jmpr cc_NE,0x0a8e26
0a8e32  and r4,#0x1
0a8e34  and r5,#0x0
0a8e36  movb RL7,RL4
0a8e38  mov r4,#0x3
0a8e3a  sub r4,r12
0a8e3c  movbz r5,RL7
0a8e3e  shl r5,r4
0a8e40  movb RL4,[r0+#0xa]
0a8e44  orb RL4,RL5
0a8e46  movb [r0+#0xa],RL4
0a8e4a  add r12,#0x1
0a8e4c  cmp r12,#0x4
0a8e4e  jmpr cc_SLT,0x0a8e1a
0a8e50  movb RL5,[r0+#0xe]
0a8e54  movb 0xe083,RL5
0a8e58  movb RL3,[r0+#0x9]
0a8e5c  movb 0xe084,RL3
0a8e60  movb 0xe085,RL4
0a8e64  jmpa cc_UC,0x0a9238
0a8e68  LAB_0a8e68: mov r4,0xfe52
0a8e6c  mov r5,0xfe52
0a8e70  mulu r4,r5
0a8e72  mov r4,0xfe0e
0a8e76  mov r5,#0x0
0a8e78  mov [r0],r4
0a8e7a  mov [r0+#0x2],r5
0a8e7e  mov r2,r0
0a8e80  mov [r0+#0xc],r2
0a8e84  movb RL4,0xe076
0a8e88  cmpb RL4,#0x2
0a8e8a  jmpr cc_NE,0x0a8e9e
0a8e8c  mov r4,[r0]
0a8e8e  and r4,#0xffff
0a8e92  mov [r0],r4
0a8e94  cmp r4,#0x0
0a8e96  jmpr cc_NE,0x0a8eca
0a8e98  mov r3,#0x1
0a8e9a  mov [r0],r3
0a8e9c  jmpr cc_UC,0x0a8eca
0a8e9e  LAB_0a8e9e: movb RL4,0xe076
0a8ea2  cmpb RL4,#0x3
0a8ea4  jmpr cc_NE,0x0a8eca
0a8ea6  mov r4,[r0]
0a8ea8  mov r5,[r0+#0x2]
0a8eac  and r4,#0xffff
0a8eb0  and r5,#0xff
0a8eb4  mov [r0],r4
0a8eb6  mov [r0+#0x2],r5
0a8eba  mov r2,r4
0a8ebc  or r2,r5
0a8ebe  jmpr cc_NE,0x0a8eca
0a8ec0  mov r4,#0x1
0a8ec2  mov r5,#0x0
0a8ec4  mov [r0],r4
0a8ec6  mov [r0+#0x2],r5
0a8eca  LAB_0a8eca: mov r4,[r0+#0xc]
0a8ece  movb 0xe08a,[r4]
0a8ed2  movb RL5,[r4+#0x1]
0a8ed6  movb 0xe089,RL5
0a8eda  movb RL3,[r4+#0x2]
0a8ede  movb 0xe088,RL3
0a8ee2  movb RL4,#0x0
0a8ee4  movb [r0+#0x8],RL4
0a8ee8  mov r8,#0x0
0a8eea  mov r9,#0x0
0a8eec  mov r13,#0x41a9
0a8ef0  mov r14,#0xc5
0a8ef4  extp 0x0, #0x1
0a8ef8  movbz r4,0x3ee0
0a8efc  mov r5,#0x0
0a8efe  mov r5,r4
0a8f00  shl r5,#0x8
0a8f02  mov r4,0xff1c
0a8f06  mov [r0+#0x4],r4
0a8f0a  mov [r0+#0x6],r5
0a8f0e  extp 0x0, #0x1
0a8f12  movbz r4,0x3edf
0a8f16  mov r5,#0x0
0a8f18  mov r5,r4
0a8f1a  mov r4,0xff1c
0a8f1e  mov r10,[r0+#0x4]
0a8f22  mov r11,[r0+#0x6]
0a8f26  add r10,r4
0a8f28  addc r11,r5
0a8f2a  mov [r0+#0x4],r10
0a8f2e  mov [r0+#0x6],r11
0a8f32  extp 0x0, #0x1
0a8f36  movbz r4,0x3ede
0a8f3a  mov r5,#0x0
0a8f3c  movb RH5,RL5
0a8f3e  movb RL5,RH4
0a8f40  shl r4,#0x8
0a8f42  add r10,r4
0a8f44  addc r11,r5
0a8f46  mov [r0+#0x4],r10
0a8f4a  mov [r0+#0x6],r11
0a8f4e  extp 0x0, #0x1
0a8f52  movbz r4,0x3edd
0a8f56  mov r5,#0x0
0a8f58  add r10,r4
0a8f5a  addc r11,r5
0a8f5c  mov [r0+#0x4],r10
0a8f60  mov [r0+#0x6],r11
0a8f64  extp 0x0, #0x1
0a8f68  movbz r4,0x3edc
0a8f6c  mov r5,r4
0a8f6e  shl r5,#0x8
0a8f70  mov r4,0xff1c
0a8f74  add r8,r4
0a8f76  addc r9,r5
0a8f78  mov r4,[r0]
0a8f7a  mov r5,[r0+#0x2]
0a8f7e  and r4,#0x0
0a8f80  and r5,#0xff
0a8f84  mov r4,r5
0a8f86  mov r5,0xff1c
0a8f8a  add r8,r4
0a8f8c  addc r9,r5
0a8f8e  mov r4,[r0]
0a8f90  mov r5,[r0+#0x2]
0a8f94  and r4,#0xff00
0a8f98  and r5,#0x0
0a8f9a  add r8,r4
0a8f9c  addc r9,r5
0a8f9e  mov r4,[r0]
0a8fa0  mov r5,[r0+#0x2]
0a8fa4  and r4,#0xff
0a8fa8  and r5,#0x0
0a8faa  mov r5,r4
0a8fac  mov r4,0xff1c
0a8fb0  add r8,r4
0a8fb2  addc r9,r5
0a8fb4  jmpa cc_UC,0x0a90f2
0a8fb8  LAB_0a8fb8: mov r4,#0x1
0a8fba  mov r5,#0x0
0a8fbc  and r4,r13
0a8fbe  and r5,r14
0a8fc0  mov r10,#0x1
0a8fc2  mov r11,#0x0
0a8fc4  and r10,r8
0a8fc6  and r11,r9
0a8fc8  xor r4,r10
0a8fca  xor r5,r11
0a8fcc  mov r15,r4
0a8fce  mov r4,r13
0a8fd0  mov r5,r14
0a8fd2  shr r4,#0x1
0a8fd4  bmov r4.0xf,r5.0x0
0a8fd8  shr r5,#0x1
0a8fda  and r4,#0xffff
0a8fde  and r5,#0x7f
0a8fe2  mov r13,r4
0a8fe4  mov r14,r5
0a8fe6  mov r4,r15
0a8fe8  movbz r10,RL4
0a8fea  mov r11,#0x0
0a8fec  mov r11,r10
0a8fee  shl r11,#0x7
0a8ff0  mov r10,0xff1c
0a8ff4  or r13,r10
0a8ff6  or r14,r11
0a8ff8  mov r4,r13
0a8ffa  mov r5,r14
0a8ffc  mov r2,r5
0a8ffe  shr r4,#0x3
0a9000  shr r5,#0x3
0a9002  shl r2,#0xd
0a9004  or r4,r2
0a9006  and r4,#0x1
0a9008  and r5,#0x0
0a900a  movb RL6,RL4
0a900c  mov r4,r15
0a900e  xorb RL6,RL4
0a9010  cmpb RL6,#0x0
0a9012  jmpr cc_NE,0x0a901e
0a9014  and r13,#0xfff7
0a9018  and r14,#0xffff
0a901c  jmpr cc_UC,0x0a9024
0a901e  LAB_0a901e: or r13,#0x8
0a9022  or r14,#0x0
0a9024  LAB_0a9024: mov r4,r13
0a9026  mov r5,r14
0a9028  mov r2,r5
0a902a  shr r4,#0x5
0a902c  shr r5,#0x5
0a902e  shl r2,#0xb
0a9030  or r4,r2
0a9032  and r4,#0x1
0a9034  and r5,#0x0
0a9036  movb RL6,RL4
0a9038  mov r4,r15
0a903a  xorb RL6,RL4
0a903c  cmpb RL6,#0x0
0a903e  jmpr cc_NE,0x0a904a
0a9040  and r13,#0xffdf
0a9044  and r14,#0xffff
0a9048  jmpr cc_UC,0x0a9050
0a904a  LAB_0a904a: or r13,#0x20
0a904e  or r14,#0x0
0a9050  LAB_0a9050: mov r4,r13
0a9052  mov r5,r14
0a9054  mov r2,r5
0a9056  shr r4,#0xc
0a9058  shr r5,#0xc
0a905a  shl r2,#0x4
0a905c  or r4,r2
0a905e  and r4,#0x1
0a9060  and r5,#0x0
0a9062  movb RL6,RL4
0a9064  mov r4,r15
0a9066  xorb RL6,RL4
0a9068  cmpb RL6,#0x0
0a906a  jmpr cc_NE,0x0a9076
0a906c  and r13,#0xefff
0a9070  and r14,#0xffff
0a9074  jmpr cc_UC,0x0a907c
0a9076  LAB_0a9076: or r13,#0x1000
0a907a  or r14,#0x0
0a907c  LAB_0a907c: mov r4,r13
0a907e  mov r5,r14
0a9080  mov r2,r5
0a9082  shr r4,#0xf
0a9084  shr r5,#0xf
0a9086  shl r2,#0x1
0a9088  or r4,r2
0a908a  and r4,#0x1
0a908c  and r5,#0x0
0a908e  movb RL6,RL4
0a9090  mov r4,r15
0a9092  xorb RL6,RL4
0a9094  cmpb RL6,#0x0
0a9096  jmpr cc_NE,0x0a90a2
0a9098  and r13,#0x7fff
0a909c  and r14,#0xffff
0a90a0  jmpr cc_UC,0x0a90a8
0a90a2  LAB_0a90a2: or r13,#0x8000
0a90a6  or r14,#0x0
0a90a8  LAB_0a90a8: mov r4,r13
0a90aa  mov r5,r14
0a90ac  mov r4,r5
0a90ae  shr r4,#0x4
0a90b0  mov r5,0xff1c
0a90b4  and r4,#0x1
0a90b6  and r5,#0x0
0a90b8  movb RL6,RL4
0a90ba  mov r4,r15
0a90bc  xorb RL6,RL4
0a90be  cmpb RL6,#0x0
0a90c0  jmpr cc_NE,0x0a90cc
0a90c2  and r13,#0xffff
0a90c6  and r14,#0xffef
0a90ca  jmpr cc_UC,0x0a90d2
0a90cc  LAB_0a90cc: or r13,#0x0
0a90ce  or r14,#0x10
0a90d2  LAB_0a90d2: shr r8,#0x1
0a90d4  bmov r8.0xf,r9.0x0
0a90d8  shr r9,#0x1
0a90da  movb RL4,[r0+#0x8]
0a90de  addb RL4,#0x1
0a90e0  movb [r0+#0x8],RL4
0a90e4  cmpb RL4,#0x20
0a90e8  jmpr cc_NE,0x0a90f2
0a90ea  mov r8,[r0+#0x4]
0a90ee  mov r9,[r0+#0x6]
0a90f2  LAB_0a90f2: movb RL4,[r0+#0x8]
0a90f6  cmpb RL4,#0x40
0a90fa  jmpa cc_C,0x0a8fb8
0a90fe  movb RL5,#0x0
0a9100  movb [r0+#0xe],RL5
0a9104  mov r12,#0x0
0a9106  LAB_0a9106: mov r2,#0xb
0a9108  sub r2,r12
0a910a  mov r4,r13
0a910c  mov r5,r14
0a910e  jmpr cc_UC,0x0a9118
0a9110  LAB_0a9110: shr r4,#0x1
0a9112  bmov r4.0xf,r5.0x0
0a9116  shr r5,#0x1
0a9118  LAB_0a9118: cmpd1 r2,#0x0
0a911a  jmpr cc_NE,0x0a9110
0a911c  and r4,#0x1
0a911e  and r5,#0x0
0a9120  movb RL7,RL4
0a9122  mov r4,#0x7
0a9124  sub r4,r12
0a9126  movbz r5,RL7
0a9128  shl r5,r4
0a912a  movb RL4,[r0+#0xe]
0a912e  orb RL4,RL5
0a9130  movb [r0+#0xe],RL4
0a9134  add r12,#0x1
0a9136  cmp r12,#0x8
0a913a  jmpr cc_SLT,0x0a9106
0a913c  movb RL5,#0x0
0a913e  movb [r0+#0x9],RL5
0a9142  mov r12,#0x0
0a9144  LAB_0a9144: mov r2,#0xf
0a9146  sub r2,r12
0a9148  mov r4,r13
0a914a  mov r5,r14
0a914c  jmpr cc_UC,0x0a9156
0a914e  LAB_0a914e: shr r4,#0x1
0a9150  bmov r4.0xf,r5.0x0
0a9154  shr r5,#0x1
0a9156  LAB_0a9156: cmpd1 r2,#0x0
0a9158  jmpr cc_NE,0x0a914e
0a915a  and r4,#0x1
0a915c  and r5,#0x0
0a915e  movb RL7,RL4
0a9160  mov r4,#0x7
0a9162  sub r4,r12
0a9164  movbz r5,RL7
0a9166  shl r5,r4
0a9168  movb RL4,[r0+#0x9]
0a916c  orb RL4,RL5
0a916e  movb [r0+#0x9],RL4
0a9172  add r12,#0x1
0a9174  cmp r12,#0x4
0a9176  jmpr cc_SLT,0x0a9144
0a9178  mov r12,#0x0
0a917a  LAB_0a917a: mov r2,#0x17
0a917e  sub r2,r12
0a9180  mov r4,r13
0a9182  mov r5,r14
0a9184  jmpr cc_UC,0x0a918e
0a9186  LAB_0a9186: shr r4,#0x1
0a9188  bmov r4.0xf,r5.0x0
0a918c  shr r5,#0x1
0a918e  LAB_0a918e: cmpd1 r2,#0x0
0a9190  jmpr cc_NE,0x0a9186
0a9192  and r4,#0x1
0a9194  and r5,#0x0
0a9196  movb RL7,RL4
0a9198  mov r4,#0x3
0a919a  sub r4,r12
0a919c  movbz r5,RL7
0a919e  shl r5,r4
0a91a0  movb RL4,[r0+#0x9]
0a91a4  orb RL4,RL5
0a91a6  movb [r0+#0x9],RL4
0a91aa  add r12,#0x1
0a91ac  cmp r12,#0x4
0a91ae  jmpr cc_SLT,0x0a917a
0a91b0  movb RL5,#0x0
0a91b2  movb [r0+#0xa],RL5
0a91b6  mov r12,#0x0
0a91b8  LAB_0a91b8: mov r2,#0x3
0a91ba  sub r2,r12
0a91bc  mov r4,r13
0a91be  mov r5,r14
0a91c0  jmpr cc_UC,0x0a91ca
0a91c2  LAB_0a91c2: shr r4,#0x1
0a91c4  bmov r4.0xf,r5.0x0
0a91c8  shr r5,#0x1
0a91ca  LAB_0a91ca: cmpd1 r2,#0x0
0a91cc  jmpr cc_NE,0x0a91c2
0a91ce  and r4,#0x1
0a91d0  and r5,#0x0
0a91d2  movb RL7,RL4
0a91d4  mov r4,#0x7
0a91d6  sub r4,r12
0a91d8  movbz r5,RL7
0a91da  shl r5,r4
0a91dc  movb RL4,[r0+#0xa]
0a91e0  orb RL4,RL5
0a91e2  movb [r0+#0xa],RL4
0a91e6  add r12,#0x1
0a91e8  cmp r12,#0x4
0a91ea  jmpr cc_SLT,0x0a91b8
0a91ec  mov r12,#0x0
0a91ee  LAB_0a91ee: mov r2,#0x13
0a91f2  sub r2,r12
0a91f4  mov r4,r13
0a91f6  mov r5,r14
0a91f8  jmpr cc_UC,0x0a9202
0a91fa  LAB_0a91fa: shr r4,#0x1
0a91fc  bmov r4.0xf,r5.0x0
0a9200  shr r5,#0x1
0a9202  LAB_0a9202: cmpd1 r2,#0x0
0a9204  jmpr cc_NE,0x0a91fa
0a9206  and r4,#0x1
0a9208  and r5,#0x0
0a920a  movb RL7,RL4
0a920c  mov r4,#0x3
0a920e  sub r4,r12
0a9210  movbz r5,RL7
0a9212  shl r5,r4
0a9214  movb RL4,[r0+#0xa]
0a9218  orb RL4,RL5
0a921a  movb [r0+#0xa],RL4
0a921e  add r12,#0x1
0a9220  cmp r12,#0x4
0a9222  jmpr cc_SLT,0x0a91ee
0a9224  movb RL5,[r0+#0xe]
0a9228  movb 0xe08b,RL5
0a922c  movb RL3,[r0+#0x9]
0a9230  movb 0xe08c,RL3
0a9234  movb 0xe08d,RL4
0a9238  LAB_0a9238: add r0,#0x10
0a923c  mov r6,[r0+]
0a923e  mov r7,[r0+]
0a9240  mov r8,[r0+]
0a9242  mov r9,[r0+]
0a9244  rets
*/
