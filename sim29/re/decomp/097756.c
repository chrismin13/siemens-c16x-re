// lib_axis_idx_a_u8 @ 097756  (56 bytes)

/* split axis A, byte axis, index only (largest i with a[i]<=x) -> 0xF411; frac untouched; restores
   DPP0=0x3C */

void lib_axis_idx_a_u8(ushort param_1,undefined2 param_2,byte param_3)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  
  DPP0 = param_2;
  pbVar1 = (byte *)(param_1 + 1);
  pbVar2 = (byte *)(param_1 + *(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000));
  pbVar3 = pbVar2;
  if ((param_3 < *pbVar2) && (pbVar3 = pbVar1, param_3 != *pbVar1 && *pbVar1 <= param_3)) {
    do {
      pbVar2 = pbVar2 + -1;
    } while (param_3 < *pbVar2);
    v_lib_axis_a_idx = (char)pbVar2 - (char)pbVar1;
    DPP0 = 0x3c;
    return;
  }
  v_lib_axis_a_idx = (char)pbVar3 - (char)pbVar1;
  DPP0 = 0x3c;
  return;
}


/* ---- disassembly ----
097756  mov 0xfe00,r13
09775a  mov r1,r12
09775c  mov r4,r14
09775e  mov r2,r1
097760  movb RL5,[r1+]
097762  movbz r5,RL5
097764  add r2,r5
097766  cmpb RL4,[r2]
097768  jmpr cc_NC,0x097782
09776a  cmpb RL4,[r1]
09776c  jmpr cc_ULE,0x097780
09776e  LAB_09776e: sub r2,#0x1
097770  cmpb RL4,[r2]
097772  jmpr cc_C,0x09776e
097774  sub r2,r1
097776  movb 0xf411,RL2
09777a  mov 0xfe00,#0x3c
09777e  rets
097780  LAB_097780: mov r2,r1
097782  LAB_097782: sub r2,r1
097784  movb 0xf411,RL2
097788  mov 0xfe00,#0x3c
09778c  rets
*/
