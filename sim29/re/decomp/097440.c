// lib_axis_set_b_u16 @ 097440  (94 bytes)

/* split axis B, word axis (R12 off, R13 page, R14 x) -> idx 0xF412, count 0xF413, frac 0xF71A;
   restores DPP0=0x3C */

void lib_axis_set_b_u16(ushort param_1,undefined2 param_2,ushort param_3)

{
  short sVar1;
  ushort *puVar2;
  ushort *puVar3;
  ushort *puVar4;
  ushort *puVar5;
  
  DPP0 = param_2;
  puVar3 = (ushort *)(param_1 + 2);
  sVar1 = *(short *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  puVar2 = (ushort *)(param_1 + sVar1 * 2);
  v_lib_axis_b_cnt = (undefined1)sVar1;
  puVar5 = puVar2;
  if ((param_3 < *puVar2) && (puVar5 = puVar3, param_3 != *puVar3 && *puVar3 <= param_3)) {
    do {
      puVar4 = puVar2;
      puVar2 = puVar4 + -1;
    } while (param_3 < *puVar2);
    puVar5 = puVar2;
    if (param_3 != *puVar2) {
      v_lib_axis_b_idx = (char)((ushort)((short)puVar2 - (short)puVar3) >> 1);
      v_lib_axis_b_frac =
           (short)(((uint)(param_3 - *puVar2) << 0x10) /
                  (uint)(*(short *)((uint3)((ushort)puVar4 & 0x3fff) + 0xf0000) - *puVar2));
      DPP0 = 0x3c;
      return;
    }
  }
  v_lib_axis_b_idx = (char)((ushort)((short)puVar5 - (short)puVar3) >> 1);
  v_lib_axis_b_frac = 0;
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
