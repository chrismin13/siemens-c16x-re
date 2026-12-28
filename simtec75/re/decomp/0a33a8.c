// lib_axis_idx_a_u8 @ 0a33a8  (56 bytes)

/* split axis A, byte axis, index only (largest i with a[i]<=x) -> 0xCC45; frac not touched */

void lib_axis_idx_a_u8(ushort param_1,byte param_2)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  
  pbVar1 = (byte *)(param_1 + 1);
  pbVar2 = (byte *)(param_1 + *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000));
  pbVar3 = pbVar2;
  if ((param_2 < *pbVar2) && (pbVar3 = pbVar1, param_2 != *pbVar1 && *pbVar1 <= param_2)) {
    do {
      pbVar2 = pbVar2 + -1;
    } while (param_2 < *pbVar2);
    v_lib_axis_a_idx = (char)pbVar2 - (char)pbVar1;
    DPP0 = 0x1c;
    return;
  }
  v_lib_axis_a_idx = (char)pbVar3 - (char)pbVar1;
  DPP0 = 0x1c;
  return;
}


/* ---- disassembly ----
0a33a8  mov 0xfe00,r13
0a33ac  mov r1,r12
0a33ae  mov r4,r14
0a33b0  mov r2,r1
0a33b2  movb RL5,[r1+]
0a33b4  movbz r5,RL5
0a33b6  add r2,r5
0a33b8  cmpb RL4,[r2]
0a33ba  jmpr cc_NC,0x0a33d4
0a33bc  cmpb RL4,[r1]
0a33be  jmpr cc_ULE,0x0a33d2
0a33c0  LAB_0a33c0: sub r2,#0x1
0a33c2  cmpb RL4,[r2]
0a33c4  jmpr cc_C,0x0a33c0
0a33c6  sub r2,r1
0a33c8  movb 0xcc45,RL2
0a33cc  mov 0xfe00,#0x1c
0a33d0  rets
0a33d2  LAB_0a33d2: mov r2,r1
0a33d4  LAB_0a33d4: sub r2,r1
0a33d6  movb 0xcc45,RL2
0a33da  mov 0xfe00,#0x1c
0a33de  rets
*/
