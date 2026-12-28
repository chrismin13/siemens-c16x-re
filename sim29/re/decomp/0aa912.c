// FUN_0aa912 @ 0aa912  (80 bytes)

void FUN_0aa912(ushort param_1,undefined2 param_2,undefined2 param_3)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  
  uVar4 = FUN_098cda(param_3,param_2,0xe);
  uVar1 = DAT_00c9f4;
  uVar2 = DAT_00c9f4;
  if (param_1 == uVar2 || param_1 < uVar1) {
    sVar3 = DAT_00c9f4;
    if (uVar4 < sVar3 - param_1) {
      sVar3 = DAT_00c9f4;
      DAT_00c9f4 = sVar3 - uVar4;
    }
    else {
      DAT_00c9f4 = param_1;
    }
  }
  else {
    sVar3 = DAT_00c9f4;
    if (uVar4 < param_1 - sVar3) {
      sVar3 = DAT_00c9f4;
      DAT_00c9f4 = sVar3 + uVar4;
    }
    else {
      DAT_00c9f4 = param_1;
    }
  }
  return;
}


/* ---- disassembly ----
0aa912  mov [-r0],r13
0aa914  mov [-r0],r9
0aa916  mov [-r0],r8
0aa918  mov r8,r12
0aa91a  mov r9,r14
0aa91c  mov r12,r9
0aa91e  mov r13,[r0+#0x4]
0aa922  mov r14,#0xe
0aa924  calls 0x098cda
0aa928  mov r9,r4
0aa92a  cmp r8,0xc9f4
0aa92e  jmpr cc_UGT,0x0aa946
0aa930  mov r4,0xc9f4
0aa934  sub r4,r8
0aa936  cmp r4,r9
0aa938  jmpr cc_UGT,0x0aa940
0aa93a  mov 0xc9f4,r8
0aa93e  jmpr cc_UC,0x0aa95a
0aa940  LAB_0aa940: sub 0xc9f4,r9
0aa944  jmpr cc_UC,0x0aa95a
0aa946  LAB_0aa946: mov r4,r8
0aa948  sub r4,0xc9f4
0aa94c  cmp r4,r9
0aa94e  jmpr cc_UGT,0x0aa956
0aa950  mov 0xc9f4,r8
0aa954  jmpr cc_UC,0x0aa95a
0aa956  LAB_0aa956: add 0xc9f4,r9
0aa95a  LAB_0aa95a: mov r8,[r0+]
0aa95c  mov r9,[r0+]
0aa95e  add r0,#0x2
0aa960  rets
*/
