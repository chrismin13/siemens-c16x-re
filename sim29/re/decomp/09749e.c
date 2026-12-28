// FUN_09749e @ 09749e  (84 bytes)

void FUN_09749e(short *param_1,undefined2 param_2,ushort param_3)

{
  ushort *puVar1;
  ushort *puVar2;
  ushort *puVar3;
  ushort *puVar4;
  
  DPP0 = param_2;
  puVar2 = (ushort *)(param_1 + 1);
  puVar1 = (ushort *)((short)param_1 + *param_1 + *param_1);
  puVar4 = puVar1;
  if ((param_3 < *puVar1) && (puVar4 = puVar2, param_3 != *puVar2 && *puVar2 <= param_3)) {
    do {
      puVar3 = puVar1;
      puVar1 = puVar3 + -1;
    } while (param_3 < *puVar1);
    puVar4 = puVar1;
    if (param_3 != *puVar1) {
      DAT_00f411 = (char)((ushort)((short)puVar1 - (short)puVar2) >> 1);
      DAT_00f718 = (short)(((uint)(param_3 - *puVar1) << 0x10) /
                          (uint)(*(short *)ZEXT23(puVar3) - *puVar1));
      DPP0 = 0x3c;
      return;
    }
  }
  DAT_00f411 = (char)((ushort)((short)puVar4 - (short)puVar2) >> 1);
  DAT_00f718 = 0;
  DPP0 = 0x3c;
  return;
}


/* ---- disassembly ----
09749e  mov 0xfe00,r13
0974a2  mov r1,r12
0974a4  mov r2,r1
0974a6  add r2,[r1]
0974a8  add r2,[r1+]
0974aa  cmp r14,[r2]
0974ac  jmpr cc_NC,0x0974e0
0974ae  cmp r14,[r1]
0974b0  jmpr cc_ULE,0x0974de
0974b2  LAB_0974b2: sub r2,#0x2
0974b4  cmp r14,[r2]
0974b6  jmpr cc_C,0x0974b2
0974b8  jmpr cc_EQ,0x0974e0
0974ba  sub r14,[r2]
0974bc  mov 0xfe0c,r14
0974c0  mov 0xfe0e,#0x0
0974c4  mov r10,[r2+#0x2]
0974c8  sub r10,[r2]
0974ca  divlu r10
0974cc  sub r2,r1
0974ce  shr r2,#0x1
0974d0  movb 0xf411,RL2
0974d4  mov 0xf718,0xfe0e
0974d8  mov 0xfe00,#0x3c
0974dc  rets
0974de  LAB_0974de: mov r2,r1
0974e0  LAB_0974e0: sub r2,r1
0974e2  shr r2,#0x1
0974e4  movb 0xf411,RL2
0974e8  mov 0xf718,0xff1c
0974ec  mov 0xfe00,#0x3c
0974f0  rets
*/
