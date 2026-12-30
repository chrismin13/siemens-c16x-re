// lib_axis_set_b_u8 @ 09738c  (94 bytes)

/* split axis B, byte axis (R12 off, R13 page, RL14 x) -> idx 0xF412, count 0xF413, frac 0xF71A;
   restores DPP0=0x3C */

void lib_axis_set_b_u8(ushort param_1,undefined2 param_2,byte param_3)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  
  DPP0 = param_2;
  pbVar2 = (byte *)(param_1 + 1);
  v_lib_axis_b_cnt = *(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  pbVar1 = (byte *)(param_1 + v_lib_axis_b_cnt);
  pbVar4 = pbVar1;
  if ((param_3 < *pbVar1) && (pbVar4 = pbVar2, param_3 != *pbVar2 && *pbVar2 <= param_3)) {
    do {
      pbVar3 = pbVar1;
      pbVar1 = pbVar3 + -1;
    } while (param_3 < *pbVar1);
    pbVar4 = pbVar1;
    if (param_3 != *pbVar1) {
      v_lib_axis_b_idx = (char)pbVar1 - (char)pbVar2;
      v_lib_axis_b_frac =
           (short)(((uint)(byte)(param_3 - *pbVar1) << 0x10) /
                  (uint)(byte)(*(char *)((uint3)((ushort)pbVar3 & 0x3fff) + 0xf0000) - *pbVar1));
      DPP0 = 0x3c;
      return;
    }
  }
  v_lib_axis_b_idx = (char)pbVar4 - (char)pbVar2;
  v_lib_axis_b_frac = 0;
  DPP0 = 0x3c;
  return;
}


/* ---- disassembly ----
09738c  mov 0xfe00,r13
097390  mov r1,r12
097392  mov r4,r14
097394  mov r2,r1
097396  movb RL5,[r1+]
097398  movbz r5,RL5
09739a  add r2,r5
09739c  cmpb RL4,[r2]
09739e  jmpr cc_NC,0x0973d6
0973a0  cmpb RL4,[r1]
0973a2  jmpr cc_ULE,0x0973d4
0973a4  LAB_0973a4: sub r2,#0x1
0973a6  cmpb RL4,[r2]
0973a8  jmpr cc_C,0x0973a4
0973aa  jmpr cc_EQ,0x0973d6
0973ac  subb RL4,[r2]
0973ae  movbz 0xfe0c,RL4
0973b2  mov 0xfe0e,#0x0
0973b6  movb RL4,[r2+#0x1]
0973ba  subb RL4,[r2]
0973bc  movbz r4,RL4
0973be  divlu r4
0973c0  sub r2,r1
0973c2  movb 0xf412,RL2
0973c6  movb 0xf413,RL5
0973ca  mov 0xf71a,0xfe0e
0973ce  mov 0xfe00,#0x3c
0973d2  rets
0973d4  LAB_0973d4: mov r2,r1
0973d6  LAB_0973d6: sub r2,r1
0973d8  movb 0xf412,RL2
0973dc  movb 0xf413,RL5
0973e0  mov 0xf71a,0xff1c
0973e4  mov 0xfe00,#0x3c
0973e8  rets
*/
