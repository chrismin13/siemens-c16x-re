// lib_axis_idx_b_u16 @ 0a3458  (66 bytes)

/* split axis B, word axis, index only -> 0xCC46, count -> 0xCC47 */

void lib_axis_idx_b_u16(ushort param_1,ushort param_2)

{
  short sVar1;
  ushort *puVar2;
  ushort *puVar3;
  ushort *puVar4;
  
  puVar2 = (ushort *)(param_1 + 2);
  sVar1 = *(short *)((uint3)(param_1 & 0x3fff) + 0x70000);
  puVar3 = (ushort *)(param_1 + sVar1 * 2);
  v_lib_axis_b_cnt = (undefined1)sVar1;
  puVar4 = puVar3;
  if ((param_2 < *puVar3) && (puVar4 = puVar2, param_2 != *puVar2 && *puVar2 <= param_2)) {
    do {
      puVar3 = puVar3 + -1;
    } while (param_2 < *puVar3);
    v_lib_axis_b_idx = (char)((ushort)((short)puVar3 - (short)puVar2) >> 1);
    DPP0 = 0x1c;
    return;
  }
  v_lib_axis_b_idx = (char)((ushort)((short)puVar4 - (short)puVar2) >> 1);
  DPP0 = 0x1c;
  return;
}


/* ---- disassembly ----
0a3458  mov 0xfe00,r13
0a345c  mov r1,r12
0a345e  mov r2,r1
0a3460  mov r4,[r1+]
0a3462  add r2,r4
0a3464  add r2,r4
0a3466  cmp r14,[r2]
0a3468  jmpr cc_NC,0x0a3488
0a346a  cmp r14,[r1]
0a346c  jmpr cc_ULE,0x0a3486
0a346e  LAB_0a346e: sub r2,#0x2
0a3470  cmp r14,[r2]
0a3472  jmpr cc_C,0x0a346e
0a3474  sub r2,r1
0a3476  shr r2,#0x1
0a3478  movb 0xcc46,RL2
0a347c  movb 0xcc47,RL4
0a3480  mov 0xfe00,#0x1c
0a3484  rets
0a3486  LAB_0a3486: mov r2,r1
0a3488  LAB_0a3488: sub r2,r1
0a348a  shr r2,#0x1
0a348c  movb 0xcc46,RL2
0a3490  movb 0xcc47,RL4
0a3494  mov 0xfe00,#0x1c
0a3498  rets
*/
