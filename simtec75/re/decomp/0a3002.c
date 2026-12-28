// lib_axis_set_a_u8 @ 0a3002  (86 bytes)

/* split axis A, byte axis (n,x0..xn-1) far ptr R12=off R13=page(DPP0), x=RL14 -> idx 0xCC45, frac
   0xE780 = (x-a[i])*65536/(a[i+1]-a[i]), clamped ends frac 0 */

void lib_axis_set_a_u8(ushort param_1,byte param_2)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  
  pbVar2 = (byte *)(param_1 + 1);
  pbVar1 = (byte *)(param_1 + *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000));
  pbVar4 = pbVar1;
  if ((param_2 < *pbVar1) && (pbVar4 = pbVar2, param_2 != *pbVar2 && *pbVar2 <= param_2)) {
    do {
      pbVar3 = pbVar1;
      pbVar1 = pbVar3 + -1;
    } while (param_2 < *pbVar1);
    pbVar4 = pbVar1;
    if (param_2 != *pbVar1) {
      v_lib_axis_a_idx = (char)pbVar1 - (char)pbVar2;
      v_lib_axis_a_frac =
           (short)(((uint)(byte)(param_2 - *pbVar1) << 0x10) /
                  (uint)(byte)(*(char *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x70000) - *pbVar1));
      DPP0 = 0x1c;
      return;
    }
  }
  v_lib_axis_a_idx = (char)pbVar4 - (char)pbVar2;
  v_lib_axis_a_frac = 0;
  DPP0 = 0x1c;
  return;
}


/* ---- disassembly ----
0a3002  mov 0xfe00,r13
0a3006  mov r1,r12
0a3008  mov r4,r14
0a300a  mov r2,r1
0a300c  movb RL5,[r1+]
0a300e  movbz r5,RL5
0a3010  add r2,r5
0a3012  cmpb RL4,[r2]
0a3014  jmpr cc_NC,0x0a3048
0a3016  cmpb RL4,[r1]
0a3018  jmpr cc_ULE,0x0a3046
0a301a  LAB_0a301a: sub r2,#0x1
0a301c  cmpb RL4,[r2]
0a301e  jmpr cc_C,0x0a301a
0a3020  jmpr cc_EQ,0x0a3048
0a3022  subb RL4,[r2]
0a3024  movbz 0xfe0c,RL4
0a3028  mov 0xfe0e,#0x0
0a302c  movb RL4,[r2+#0x1]
0a3030  subb RL4,[r2]
0a3032  movbz r4,RL4
0a3034  divlu r4
0a3036  sub r2,r1
0a3038  movb 0xcc45,RL2
0a303c  mov 0xe780,0xfe0e
0a3040  mov 0xfe00,#0x1c
0a3044  rets
0a3046  LAB_0a3046: mov r2,r1
0a3048  LAB_0a3048: sub r2,r1
0a304a  movb 0xcc45,RL2
0a304e  mov 0xe780,0xff1c
0a3052  mov 0xfe00,#0x1c
0a3056  rets
*/
