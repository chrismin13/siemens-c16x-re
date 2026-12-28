// FUN_098410 @ 098410  (112 bytes)

undefined2 FUN_098410(ushort param_1,byte param_2,byte param_3)

{
  byte *pbVar1;
  ushort uVar2;
  ushort uVar3;
  byte *pbVar4;
  ushort uVar5;
  
  uVar5 = *(ushort *)(uint3)param_1;
  uVar2 = *(ushort *)(uint3)(param_1 + 4);
  uVar3 = *(ushort *)(uint3)(param_1 + 8);
  DPP0 = *(undefined2 *)(uint3)(param_1 + 10);
  DPP0 = *(undefined2 *)(uint3)(param_1 + 6);
  pbVar4 = (byte *)(*(byte *)(uint3)uVar2 + uVar2);
  if (param_2 < *pbVar4) {
    pbVar1 = (byte *)(uVar2 + 1);
    if (param_2 != *pbVar1 && *pbVar1 <= param_2) {
      do {
        pbVar4 = pbVar4 + -1;
      } while (param_2 < *pbVar4);
      goto LAB_09844c;
    }
  }
  else {
LAB_09844c:
    uVar5 = uVar5 + ((short)pbVar4 - (short)(uVar2 + 1)) * 2 * (ushort)*(byte *)(uint3)uVar3;
  }
  DPP0 = *(undefined2 *)(uint3)(param_1 + 10);
  pbVar4 = (byte *)(*(byte *)(uint3)uVar3 + uVar3);
  if (param_3 < *pbVar4) {
    pbVar1 = (byte *)(uVar3 + 1);
    if (param_3 == *pbVar1 || param_3 < *pbVar1) goto LAB_098476;
    do {
      pbVar4 = pbVar4 + -1;
    } while (param_3 < *pbVar4);
  }
  uVar5 = uVar5 + ((short)pbVar4 - (short)(uVar3 + 1)) * 2;
LAB_098476:
  DPP0 = 0x3c;
  return *(undefined2 *)((uint3)uVar5 + (uint3)*(ushort *)(uint3)(param_1 + 2) * 0x4000);
}


/* ---- disassembly ----
098410  mov r10,[r12]
098412  mov r2,[r12+#0x4]
098416  mov r3,[r12+#0x8]
09841a  mov r5,[r12+#0x6]
09841e  mov r11,[r12+#0xa]
098422  mov r12,[r12+#0x2]
098426  mov 0xfe00,r11
09842a  nop
09842c  movb RL4,[r3]
09842e  movbz r15,RL4
098430  mov 0xfe00,r5
098434  mov r4,r13
098436  movb RL1,[r2]
098438  movbz r1,RL1
09843a  add r1,r2
09843c  add r2,#0x1
09843e  cmpb RL4,[r1]
098440  jmpr cc_NC,0x09844c
098442  cmpb RL4,[r2]
098444  jmpr cc_ULE,0x098456
098446  LAB_098446: sub r1,#0x1
098448  cmpb RL4,[r1]
09844a  jmpr cc_C,0x098446
09844c  LAB_09844c: sub r1,r2
09844e  shl r1,#0x1
098450  mulu r1,r15
098452  add r10,0xfe0e
098456  LAB_098456: mov 0xfe00,r11
09845a  mov r4,r14
09845c  mov r1,r15
09845e  add r1,r3
098460  add r3,#0x1
098462  cmpb RL4,[r1]
098464  jmpr cc_NC,0x098470
098466  cmpb RL4,[r3]
098468  jmpr cc_ULE,0x098476
09846a  LAB_09846a: sub r1,#0x1
09846c  cmpb RL4,[r1]
09846e  jmpr cc_C,0x09846a
098470  LAB_098470: sub r1,r3
098472  shl r1,#0x1
098474  add r10,r1
098476  LAB_098476: extp r12, #0x1
098478  mov r4,[r10]
09847a  mov 0xfe00,#0x3c
09847e  rets
*/
