// lib_axis_idx_b_u8 @ 0a33e0  (64 bytes)

/* split axis B, byte axis, index only -> 0xCC46, count -> 0xCC47; frac not touched */

void lib_axis_idx_b_u8(ushort param_1,byte param_2)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  
  pbVar1 = (byte *)(param_1 + 1);
  v_lib_axis_b_cnt = *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000);
  pbVar2 = (byte *)(param_1 + v_lib_axis_b_cnt);
  pbVar3 = pbVar2;
  if ((param_2 < *pbVar2) && (pbVar3 = pbVar1, param_2 != *pbVar1 && *pbVar1 <= param_2)) {
    do {
      pbVar2 = pbVar2 + -1;
    } while (param_2 < *pbVar2);
    v_lib_axis_b_idx = (char)pbVar2 - (char)pbVar1;
    DPP0 = 0x1c;
    return;
  }
  v_lib_axis_b_idx = (char)pbVar3 - (char)pbVar1;
  DPP0 = 0x1c;
  return;
}


/* ---- disassembly ----
0a33e0  mov 0xfe00,r13
0a33e4  mov r1,r12
0a33e6  mov r4,r14
0a33e8  mov r2,r1
0a33ea  movb RL5,[r1+]
0a33ec  movbz r5,RL5
0a33ee  add r2,r5
0a33f0  cmpb RL4,[r2]
0a33f2  jmpr cc_NC,0x0a3410
0a33f4  cmpb RL4,[r1]
0a33f6  jmpr cc_ULE,0x0a340e
0a33f8  LAB_0a33f8: sub r2,#0x1
0a33fa  cmpb RL4,[r2]
0a33fc  jmpr cc_C,0x0a33f8
0a33fe  sub r2,r1
0a3400  movb 0xcc46,RL2
0a3404  movb 0xcc47,RL5
0a3408  mov 0xfe00,#0x1c
0a340c  rets
0a340e  LAB_0a340e: mov r2,r1
0a3410  LAB_0a3410: sub r2,r1
0a3412  movb 0xcc46,RL2
0a3416  movb 0xcc47,RL5
0a341a  mov 0xfe00,#0x1c
0a341e  rets
*/
