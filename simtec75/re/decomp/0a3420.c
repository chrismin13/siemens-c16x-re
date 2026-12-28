// lib_axis_idx_a_u16 @ 0a3420  (56 bytes)

/* split axis A, word axis, index only -> 0xCC45 */

void lib_axis_idx_a_u16(short *param_1,ushort param_2)

{
  ushort *puVar1;
  ushort *puVar2;
  ushort *puVar3;
  
  puVar1 = (ushort *)(param_1 + 1);
  puVar2 = (ushort *)((short)param_1 + *param_1 + *param_1);
  puVar3 = puVar2;
  if ((param_2 < *puVar2) && (puVar3 = puVar1, param_2 != *puVar1 && *puVar1 <= param_2)) {
    do {
      puVar2 = puVar2 + -1;
    } while (param_2 < *puVar2);
    v_lib_axis_a_idx = (char)((ushort)((short)puVar2 - (short)puVar1) >> 1);
    DPP0 = 0x1c;
    return;
  }
  v_lib_axis_a_idx = (char)((ushort)((short)puVar3 - (short)puVar1) >> 1);
  DPP0 = 0x1c;
  return;
}


/* ---- disassembly ----
0a3420  mov 0xfe00,r13
0a3424  mov r1,r12
0a3426  mov r2,r1
0a3428  add r2,[r1]
0a342a  add r2,[r1+]
0a342c  cmp r14,[r2]
0a342e  jmpr cc_NC,0x0a344a
0a3430  cmp r14,[r1]
0a3432  jmpr cc_ULE,0x0a3448
0a3434  LAB_0a3434: sub r2,#0x2
0a3436  cmp r14,[r2]
0a3438  jmpr cc_C,0x0a3434
0a343a  sub r2,r1
0a343c  shr r2,#0x1
0a343e  movb 0xcc45,RL2
0a3442  mov 0xfe00,#0x1c
0a3446  rets
0a3448  LAB_0a3448: mov r2,r1
0a344a  LAB_0a344a: sub r2,r1
0a344c  shr r2,#0x1
0a344e  movb 0xcc45,RL2
0a3452  mov 0xfe00,#0x1c
0a3456  rets
*/
