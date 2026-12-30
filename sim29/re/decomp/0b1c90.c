// obd_simcond_clear @ 0b1c90  (224 bytes)

/* Clear single similar-conditions record for DTC R12 (or all 5 records and 4 buckets when R12 ==
   -1) */

void obd_simcond_clear(short param_1)

{
  ushort uVar1;
  bool bVar2;
  ushort uVar3;
  
  if (param_1 == -1) {
    uVar3 = 0;
    do {
      uVar1 = *(ushort *)((uint3)(uVar3 << 2) + 0x92a6a);
      *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0xff;
      *(undefined1 *)((uint3)(uVar1 + 1 & 0x3fff) + 0xf0000) = 0;
      *(undefined2 *)((uint3)(uVar1 + 2 & 0x3fff) + 0xf0000) = 0x1fe0;
      *(undefined2 *)((uint3)(uVar1 + 4 & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(uVar1 + 6 & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(uVar1 + 7 & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(uVar1 + 8 & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(uVar1 + 9 & 0x3fff) + 0xf0000) = 0;
      uVar3 = uVar3 + 1;
    } while (uVar3 < 5);
    uVar3 = 0;
    do {
      uVar1 = uVar3 * 0xc;
      *(undefined2 *)((int3)&DAT_00f6a2 + (uint3)uVar1) = 0;
      *(undefined2 *)((int3)&DAT_00f6a0 + (uint3)uVar1) = 0x1fe0;
      (&DAT_00f69f)[uVar1] = 0;
      (&DAT_00f69e)[uVar1] = 0xff;
      *(undefined2 *)((int3)&DAT_00f69c + (uint3)uVar1) = 0;
      *(undefined2 *)((int3)&DAT_00f69a + (uint3)uVar1) = 0x1fe0;
      (&DAT_00f699)[uVar1] = 0;
      (&DAT_00f698)[uVar1] = 0xff;
      uVar3 = uVar3 + 1;
    } while (uVar3 < 4);
  }
  else {
    bVar2 = false;
    uVar3 = 0;
    while ((uVar3 < 5 && (!bVar2))) {
      if (*(short *)((uint3)(uVar3 << 2) + 0x92a6c) == param_1) {
        uVar1 = *(ushort *)((uint3)(uVar3 << 2) + 0x92a6a);
        *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0xff;
        *(undefined1 *)((uint3)(uVar1 + 1 & 0x3fff) + 0xf0000) = 0;
        *(undefined2 *)((uint3)(uVar1 + 2 & 0x3fff) + 0xf0000) = 0x1fe0;
        *(undefined2 *)((uint3)(uVar1 + 4 & 0x3fff) + 0xf0000) = 0;
        *(undefined1 *)((uint3)(uVar1 + 6 & 0x3fff) + 0xf0000) = 0;
        *(undefined1 *)((uint3)(uVar1 + 7 & 0x3fff) + 0xf0000) = 0;
        *(undefined1 *)((uint3)(uVar1 + 8 & 0x3fff) + 0xf0000) = 0;
        *(undefined1 *)((uint3)(uVar1 + 9 & 0x3fff) + 0xf0000) = 0;
        bVar2 = true;
      }
      uVar3 = uVar3 + 1;
    }
  }
  return;
}


/* ---- disassembly ----
0b1c90  mov [-r0],r9
0b1c92  cmp r12,#0xffff
0b1c96  jmpr cc_NE,0x0b1d1e
0b1c98  mov r13,#0x0
0b1c9a  LAB_0b1c9a: mov r4,r13
0b1c9c  shl r4,#0x2
0b1c9e  mov r14,[r4+#0x6a6a]
0b1ca2  movb RL4,#0xff
0b1ca6  movb [r14],RL4
0b1ca8  movb RL4,#0x0
0b1caa  movb [r14+#0x1],RL4
0b1cae  mov r4,#0x1fe0
0b1cb2  mov [r14+#0x2],r4
0b1cb6  mov r4,#0x0
0b1cb8  mov [r14+#0x4],r4
0b1cbc  movb RL4,#0x0
0b1cbe  movb [r14+#0x6],RL4
0b1cc2  movb [r14+#0x7],RL4
0b1cc6  movb [r14+#0x8],RL4
0b1cca  movb [r14+#0x9],RL4
0b1cce  add r13,#0x1
0b1cd0  cmp r13,#0x5
0b1cd2  jmpr cc_C,0x0b1c9a
0b1cd4  mov r13,#0x0
0b1cd6  LAB_0b1cd6: mov r4,#0x0
0b1cd8  mov r15,r13
0b1cda  shl r15,#0x2
0b1cdc  sub r15,r13
0b1cde  shl r15,#0x2
0b1ce0  mov [r15+#0xf6a2],r4
0b1ce4  mov r4,#0x1fe0
0b1ce8  mov [r15+#0xf6a0],r4
0b1cec  movb RL4,#0x0
0b1cee  movb [r15+#0xf69f],RL4
0b1cf2  movb RL4,#0xff
0b1cf6  movb [r15+#0xf69e],RL4
0b1cfa  mov r4,#0x0
0b1cfc  mov [r15+#0xf69c],r4
0b1d00  mov r4,#0x1fe0
0b1d04  mov [r15+#0xf69a],r4
0b1d08  movb RL4,#0x0
0b1d0a  movb [r15+#0xf699],RL4
0b1d0e  movb RL4,#0xff
0b1d12  movb [r15+#0xf698],RL4
0b1d16  add r13,#0x1
0b1d18  cmp r13,#0x4
0b1d1a  jmpr cc_C,0x0b1cd6
0b1d1c  jmpr cc_UC,0x0b1d6c
0b1d1e  LAB_0b1d1e: bclr r9.0x0
0b1d20  mov r13,#0x0
0b1d22  jmpr cc_UC,0x0b1d64
0b1d24  LAB_0b1d24: mov r15,r13
0b1d26  shl r15,#0x2
0b1d28  mov r4,[r15+#0x6a6c]
0b1d2c  cmp r4,r12
0b1d2e  jmpr cc_NE,0x0b1d62
0b1d30  mov r14,[r15+#0x6a6a]
0b1d34  movb RL4,#0xff
0b1d38  movb [r14],RL4
0b1d3a  movb RL4,#0x0
0b1d3c  movb [r14+#0x1],RL4
0b1d40  mov r4,#0x1fe0
0b1d44  mov [r14+#0x2],r4
0b1d48  mov r4,#0x0
0b1d4a  mov [r14+#0x4],r4
0b1d4e  movb RL4,#0x0
0b1d50  movb [r14+#0x6],RL4
0b1d54  movb [r14+#0x7],RL4
0b1d58  movb [r14+#0x8],RL4
0b1d5c  movb [r14+#0x9],RL4
0b1d60  bset r9.0x0
0b1d62  LAB_0b1d62: add r13,#0x1
0b1d64  LAB_0b1d64: cmp r13,#0x5
0b1d66  jmpr cc_NC,0x0b1d6c
0b1d68  jnb r9.0x0,0x0b1d24
0b1d6c  LAB_0b1d6c: mov r9,[r0+]
0b1d6e  rets
*/
