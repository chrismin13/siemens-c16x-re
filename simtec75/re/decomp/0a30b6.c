// lib_axis_set_a_u16 @ 0a30b6  (84 bytes)

/* split axis A, word axis (count word + n words) (R12 off, R13 page, R14 x) -> idx 0xCC45, frac
   0xE780 */

void lib_axis_set_a_u16(short *param_1,ushort param_2)

{
  ushort *puVar1;
  ushort *puVar2;
  ushort *puVar3;
  ushort *puVar4;
  
  puVar2 = (ushort *)(param_1 + 1);
  puVar1 = (ushort *)((short)param_1 + *param_1 + *param_1);
  puVar4 = puVar1;
  if ((param_2 < *puVar1) && (puVar4 = puVar2, param_2 != *puVar2 && *puVar2 <= param_2)) {
    do {
      puVar3 = puVar1;
      puVar1 = puVar3 + -1;
    } while (param_2 < *puVar1);
    puVar4 = puVar1;
    if (param_2 != *puVar1) {
      v_lib_axis_a_idx = (char)((ushort)((short)puVar1 - (short)puVar2) >> 1);
      v_lib_axis_a_frac =
           (short)(((uint)(param_2 - *puVar1) << 0x10) /
                  (uint)(*(short *)((uint3)((ushort)puVar3 & 0x3fff) + 0x70000) - *puVar1));
      DPP0 = 0x1c;
      return;
    }
  }
  v_lib_axis_a_idx = (char)((ushort)((short)puVar4 - (short)puVar2) >> 1);
  v_lib_axis_a_frac = 0;
  DPP0 = 0x1c;
  return;
}


/* ---- disassembly ----
0a30b6  mov 0xfe00,r13
0a30ba  mov r1,r12
0a30bc  mov r2,r1
0a30be  add r2,[r1]
0a30c0  add r2,[r1+]
0a30c2  cmp r14,[r2]
0a30c4  jmpr cc_NC,0x0a30f8
0a30c6  cmp r14,[r1]
0a30c8  jmpr cc_ULE,0x0a30f6
0a30ca  LAB_0a30ca: sub r2,#0x2
0a30cc  cmp r14,[r2]
0a30ce  jmpr cc_C,0x0a30ca
0a30d0  jmpr cc_EQ,0x0a30f8
0a30d2  sub r14,[r2]
0a30d4  mov 0xfe0c,r14
0a30d8  mov 0xfe0e,#0x0
0a30dc  mov r10,[r2+#0x2]
0a30e0  sub r10,[r2]
0a30e2  divlu r10
0a30e4  sub r2,r1
0a30e6  shr r2,#0x1
0a30e8  movb 0xcc45,RL2
0a30ec  mov 0xe780,0xfe0e
0a30f0  mov 0xfe00,#0x1c
0a30f4  rets
0a30f6  LAB_0a30f6: mov r2,r1
0a30f8  LAB_0a30f8: sub r2,r1
0a30fa  shr r2,#0x1
0a30fc  movb 0xcc45,RL2
0a3100  mov 0xe780,0xff1c
0a3104  mov 0xfe00,#0x1c
0a3108  rets
*/
