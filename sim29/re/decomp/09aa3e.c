// FUN_09aa3e @ 09aa3e  (40 bytes)

void FUN_09aa3e(ushort param_1,ushort param_2)

{
  short sVar1;
  
  sVar1 = DAT_00e776;
  DAT_00e776 = (((ushort)*(byte *)(uint3)param_1 + sVar1 + (ushort)*(byte *)(uint3)(param_1 + 1)) -
               (param_2 & 0xff)) - (param_2 >> 8);
  *(ushort *)(uint3)param_1 = param_2;
  return;
}


/* ---- disassembly ----
09aa3e  mov r14,r12
09aa40  movb RL4,[r14]
09aa42  movbz r4,RL4
09aa44  add r4,0xe776
09aa48  movb RL5,[r14+#0x1]
09aa4c  movbz r5,RL5
09aa4e  add r4,r5
09aa50  mov r5,#0xff
09aa54  and r5,r13
09aa56  sub r4,r5
09aa58  mov r5,r13
09aa5a  shr r5,#0x8
09aa5c  sub r4,r5
09aa5e  mov 0xe776,r4
09aa62  mov [r12],r13
09aa64  rets
*/
