// FUN_097440 @ 097440  (94 bytes)

void FUN_097440(ushort param_1,undefined2 param_2,ushort param_3)

{
  ushort *puVar1;
  ushort *puVar2;
  ushort *puVar3;
  ushort *puVar4;
  
  DPP0 = param_2;
  puVar2 = (ushort *)(param_1 + 2);
  puVar1 = (ushort *)(param_1 + *(short *)(uint3)param_1 * 2);
  DAT_00f413 = (undefined1)*(short *)(uint3)param_1;
  puVar4 = puVar1;
  if ((param_3 < *puVar1) && (puVar4 = puVar2, param_3 != *puVar2 && *puVar2 <= param_3)) {
    do {
      puVar3 = puVar1;
      puVar1 = puVar3 + -1;
    } while (param_3 < *puVar1);
    puVar4 = puVar1;
    if (param_3 != *puVar1) {
      DAT_00f412 = (char)((ushort)((short)puVar1 - (short)puVar2) >> 1);
      DAT_00f71a = (short)(((uint)(param_3 - *puVar1) << 0x10) /
                          (uint)(*(short *)ZEXT23(puVar3) - *puVar1));
      DPP0 = 0x3c;
      return;
    }
  }
  DAT_00f412 = (char)((ushort)((short)puVar4 - (short)puVar2) >> 1);
  DAT_00f71a = 0;
  DPP0 = 0x3c;
  return;
}


/* ---- disassembly ----
097440  mov 0xfe00,r13
097444  mov r1,r12
097446  mov r2,r1
097448  mov r4,[r1+]
09744a  add r2,r4
09744c  add r2,r4
09744e  cmp r14,[r2]
097450  jmpr cc_NC,0x097488
097452  cmp r14,[r1]
097454  jmpr cc_ULE,0x097486
097456  LAB_097456: sub r2,#0x2
097458  cmp r14,[r2]
09745a  jmpr cc_C,0x097456
09745c  jmpr cc_EQ,0x097488
09745e  sub r14,[r2]
097460  mov 0xfe0c,r14
097464  mov 0xfe0e,#0x0
097468  mov r10,[r2+#0x2]
09746c  sub r10,[r2]
09746e  divlu r10
097470  sub r2,r1
097472  shr r2,#0x1
097474  movb 0xf412,RL2
097478  movb 0xf413,RL4
09747c  mov 0xf71a,0xfe0e
097480  mov 0xfe00,#0x3c
097484  rets
097486  LAB_097486: mov r2,r1
097488  LAB_097488: sub r2,r1
09748a  shr r2,#0x1
09748c  movb 0xf412,RL2
097490  movb 0xf413,RL4
097494  mov 0xf71a,0xff1c
097498  mov 0xfe00,#0x3c
09749c  rets
*/
