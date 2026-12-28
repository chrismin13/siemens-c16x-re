// FUN_0c3a08 @ 0c3a08  (120 bytes)

void FUN_0c3a08(short param_1)

{
  ushort uVar1;
  byte bVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar1 = DAT_00fdae;
  if ((((((uVar1 & 1) == 0) || (bVar2 = DAT_00e30e, bVar2 <= DAT_001f47)) ||
       (bVar2 = DAT_00e2c0, bVar2 <= DAT_001c7e)) ||
      ((bVar2 = DAT_00e2c0, DAT_001c7d <= bVar2 || (bVar2 = DAT_00e254, bVar2 <= DAT_001b9f)))) ||
     ((bVar2 = DAT_00e254, DAT_001b9e <= bVar2 || (uVar1 = DAT_00fd28, (uVar1 & 0x8000) != 0)))) {
    *(undefined1 *)(uint3)(param_1 + 0x5a) = 0;
    uVar1 = DAT_00fdb6;
    DAT_00fdb6 = uVar1 & 0xfbff;
  }
  else {
    uVar1 = param_1 + 0x5a;
    if (*(byte *)(uint3)uVar1 < DAT_001b21) {
      *(char *)(uint3)uVar1 = *(char *)(uint3)uVar1 + '\x01';
      uVar1 = DAT_00fdb6;
      DAT_00fdb6 = uVar1 & 0xfbff;
    }
    else {
      uVar1 = DAT_00fdb6;
      DAT_00fdb6 = uVar1 | 0x400;
      uVar1 = DAT_00fdb6;
      if (((uVar1 & 0x800) == 0) && (DAT_002280 != '\0')) {
        DAT_00c32a = 0;
        DAT_00c32c = 0;
      }
    }
  }
  uVar3 = DAT_00fdb6;
  uVar1 = DAT_00fdb6;
  uVar4 = DAT_00fdb6;
  DAT_00fdb6 = uVar4 & 0xf7ff | ((uVar1 & 0x400) >> 10) << 0xb;
  return;
}


/* ---- disassembly ----
0c3a08  jnb 0xfdae.0x0,0x0c3a72
0c3a0c  movb RL4,0xe30e
0c3a10  cmpb RL4,0x1f47
0c3a14  jmpr cc_ULE,0x0c3a72
0c3a16  movb RL5,0x1c7e
0c3a1a  cmpb RL5,0xe2c0
0c3a1e  jmpr cc_NC,0x0c3a72
0c3a20  movb RL3,0xe2c0
0c3a24  cmpb RL3,0x1c7d
0c3a28  jmpr cc_NC,0x0c3a72
0c3a2a  movb RL2,0x1b9f
0c3a2e  cmpb RL2,0xe254
0c3a32  jmpr cc_NC,0x0c3a72
0c3a34  movb RL1,0xe254
0c3a38  cmpb RL1,0x1b9e
0c3a3c  jmpr cc_NC,0x0c3a72
0c3a3e  jb 0xfd28.0xf,0x0c3a72
0c3a42  mov r13,r12
0c3a44  add r13,#0x5a
0c3a48  movb RL4,[r13]
0c3a4a  cmpb RL4,0x1b21
0c3a4e  jmpr cc_NC,0x0c3a5a
0c3a50  movb RL4,[r13]
0c3a52  addb RL4,#0x1
0c3a54  movb [r13],RL4
0c3a56  bclr 0xfdb6.0xa
0c3a58  jmpr cc_UC,0x0c3a7a
0c3a5a  LAB_0c3a5a: bset 0xfdb6.0xa
0c3a5c  jb 0xfdb6.0xb,0x0c3a7a
0c3a60  movb RL4,0x2280
0c3a64  cmpb RL4,#0x0
0c3a66  jmpr cc_EQ,0x0c3a7a
0c3a68  mov 0xc32a,0xff1c
0c3a6c  mov 0xc32c,0xff1c
0c3a70  jmpr cc_UC,0x0c3a7a
0c3a72  LAB_0c3a72: movb RL4,#0x0
0c3a74  movb [r12+#0x5a],RL4
0c3a78  bclr 0xfdb6.0xa
0c3a7a  LAB_0c3a7a: bmov 0xfdb6.0xb,0xfdb6.0xa
0c3a7e  rets
*/
