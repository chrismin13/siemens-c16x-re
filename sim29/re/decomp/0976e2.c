// lib_axis_idx_b_u8 @ 0976e2  (64 bytes)

/* split axis B, byte axis, index only -> 0xF412, count -> 0xF413; frac untouched; restores
   DPP0=0x3C */

void lib_axis_idx_b_u8(ushort param_1,undefined2 param_2,byte param_3)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  
  DPP0 = param_2;
  pbVar1 = (byte *)(param_1 + 1);
  v_lib_axis_b_cnt = *(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  pbVar2 = (byte *)(param_1 + v_lib_axis_b_cnt);
  pbVar3 = pbVar2;
  if ((param_3 < *pbVar2) && (pbVar3 = pbVar1, param_3 != *pbVar1 && *pbVar1 <= param_3)) {
    do {
      pbVar2 = pbVar2 + -1;
    } while (param_3 < *pbVar2);
    v_lib_axis_b_idx = (char)pbVar2 - (char)pbVar1;
    DPP0 = 0x3c;
    return;
  }
  v_lib_axis_b_idx = (char)pbVar3 - (char)pbVar1;
  DPP0 = 0x3c;
  return;
}


/* ---- disassembly ----
0976e2  mov 0xfe00,r13
0976e6  mov r1,r12
0976e8  mov r4,r14
0976ea  mov r2,r1
0976ec  movb RL5,[r1+]
0976ee  movbz r5,RL5
0976f0  add r2,r5
0976f2  cmpb RL4,[r2]
0976f4  jmpr cc_NC,0x097712
0976f6  cmpb RL4,[r1]
0976f8  jmpr cc_ULE,0x097710
0976fa  LAB_0976fa: sub r2,#0x1
0976fc  cmpb RL4,[r2]
0976fe  jmpr cc_C,0x0976fa
097700  sub r2,r1
097702  movb 0xf412,RL2
097706  movb 0xf413,RL5
09770a  mov 0xfe00,#0x3c
09770e  rets
097710  LAB_097710: mov r2,r1
097712  LAB_097712: sub r2,r1
097714  movb 0xf412,RL2
097718  movb 0xf413,RL5
09771c  mov 0xfe00,#0x3c
097720  rets
*/
