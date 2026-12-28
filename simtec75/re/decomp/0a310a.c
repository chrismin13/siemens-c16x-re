// lib_axis_set_b_u16 @ 0a310a  (94 bytes)

/* split axis B, word axis (R12 off, R13 page, R14 x) -> idx 0xCC46, count 0xCC47 (low byte), frac
   0xE782 */

void lib_axis_set_b_u16(ushort param_1,ushort param_2)

{
  short sVar1;
  ushort *puVar2;
  ushort *puVar3;
  ushort *puVar4;
  ushort *puVar5;
  
  puVar3 = (ushort *)(param_1 + 2);
  sVar1 = *(short *)((uint3)(param_1 & 0x3fff) + 0x70000);
  puVar2 = (ushort *)(param_1 + sVar1 * 2);
  v_lib_axis_b_cnt = (undefined1)sVar1;
  puVar5 = puVar2;
  if ((param_2 < *puVar2) && (puVar5 = puVar3, param_2 != *puVar3 && *puVar3 <= param_2)) {
    do {
      puVar4 = puVar2;
      puVar2 = puVar4 + -1;
    } while (param_2 < *puVar2);
    puVar5 = puVar2;
    if (param_2 != *puVar2) {
      v_lib_axis_b_idx = (char)((ushort)((short)puVar2 - (short)puVar3) >> 1);
      v_lib_axis_b_frac =
           (short)(((uint)(param_2 - *puVar2) << 0x10) /
                  (uint)(*(short *)((uint3)((ushort)puVar4 & 0x3fff) + 0x70000) - *puVar2));
      DPP0 = 0x1c;
      return;
    }
  }
  v_lib_axis_b_idx = (char)((ushort)((short)puVar5 - (short)puVar3) >> 1);
  v_lib_axis_b_frac = 0;
  DPP0 = 0x1c;
  return;
}


/* ---- disassembly ----
0a310a  mov 0xfe00,r13
0a310e  mov r1,r12
0a3110  mov r2,r1
0a3112  mov r4,[r1+]
0a3114  add r2,r4
0a3116  add r2,r4
0a3118  cmp r14,[r2]
0a311a  jmpr cc_NC,0x0a3152
0a311c  cmp r14,[r1]
0a311e  jmpr cc_ULE,0x0a3150
0a3120  LAB_0a3120: sub r2,#0x2
0a3122  cmp r14,[r2]
0a3124  jmpr cc_C,0x0a3120
0a3126  jmpr cc_EQ,0x0a3152
0a3128  sub r14,[r2]
0a312a  mov 0xfe0c,r14
0a312e  mov 0xfe0e,#0x0
0a3132  mov r10,[r2+#0x2]
0a3136  sub r10,[r2]
0a3138  divlu r10
0a313a  sub r2,r1
0a313c  shr r2,#0x1
0a313e  movb 0xcc46,RL2
0a3142  movb 0xcc47,RL4
0a3146  mov 0xe782,0xfe0e
0a314a  mov 0xfe00,#0x1c
0a314e  rets
0a3150  LAB_0a3150: mov r2,r1
0a3152  LAB_0a3152: sub r2,r1
0a3154  shr r2,#0x1
0a3156  movb 0xcc46,RL2
0a315a  movb 0xcc47,RL4
0a315e  mov 0xe782,0xff1c
0a3162  mov 0xfe00,#0x1c
0a3166  rets
*/
