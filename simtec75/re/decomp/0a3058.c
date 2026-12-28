// lib_axis_set_b_u8 @ 0a3058  (94 bytes)

/* split axis B, byte axis (R12 off, R13 page, RL14 x) -> idx 0xCC46, axis count 0xCC47, frac 0xE782
    */

void lib_axis_set_b_u8(ushort param_1,byte param_2)

{
  byte *pbVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  
  pbVar2 = (byte *)(param_1 + 1);
  v_lib_axis_b_cnt = *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000);
  pbVar1 = (byte *)(param_1 + v_lib_axis_b_cnt);
  pbVar4 = pbVar1;
  if ((param_2 < *pbVar1) && (pbVar4 = pbVar2, param_2 != *pbVar2 && *pbVar2 <= param_2)) {
    do {
      pbVar3 = pbVar1;
      pbVar1 = pbVar3 + -1;
    } while (param_2 < *pbVar1);
    pbVar4 = pbVar1;
    if (param_2 != *pbVar1) {
      v_lib_axis_b_idx = (char)pbVar1 - (char)pbVar2;
      v_lib_axis_b_frac =
           (short)(((uint)(byte)(param_2 - *pbVar1) << 0x10) /
                  (uint)(byte)(*(char *)((uint3)((ushort)pbVar3 & 0x3fff) + 0x70000) - *pbVar1));
      DPP0 = 0x1c;
      return;
    }
  }
  v_lib_axis_b_idx = (char)pbVar4 - (char)pbVar2;
  v_lib_axis_b_frac = 0;
  DPP0 = 0x1c;
  return;
}


/* ---- disassembly ----
0a3058  mov 0xfe00,r13
0a305c  mov r1,r12
0a305e  mov r4,r14
0a3060  mov r2,r1
0a3062  movb RL5,[r1+]
0a3064  movbz r5,RL5
0a3066  add r2,r5
0a3068  cmpb RL4,[r2]
0a306a  jmpr cc_NC,0x0a30a2
0a306c  cmpb RL4,[r1]
0a306e  jmpr cc_ULE,0x0a30a0
0a3070  LAB_0a3070: sub r2,#0x1
0a3072  cmpb RL4,[r2]
0a3074  jmpr cc_C,0x0a3070
0a3076  jmpr cc_EQ,0x0a30a2
0a3078  subb RL4,[r2]
0a307a  movbz 0xfe0c,RL4
0a307e  mov 0xfe0e,#0x0
0a3082  movb RL4,[r2+#0x1]
0a3086  subb RL4,[r2]
0a3088  movbz r4,RL4
0a308a  divlu r4
0a308c  sub r2,r1
0a308e  movb 0xcc46,RL2
0a3092  movb 0xcc47,RL5
0a3096  mov 0xe782,0xfe0e
0a309a  mov 0xfe00,#0x1c
0a309e  rets
0a30a0  LAB_0a30a0: mov r2,r1
0a30a2  LAB_0a30a2: sub r2,r1
0a30a4  movb 0xcc46,RL2
0a30a8  movb 0xcc47,RL5
0a30ac  mov 0xe782,0xff1c
0a30b0  mov 0xfe00,#0x1c
0a30b4  rets
*/
