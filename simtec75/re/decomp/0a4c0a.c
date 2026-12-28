// lib_argmax_u16 @ 0a4c0a  (32 bytes)

/* index of the largest u16 in array R12[count RL13]; ties -> last index */

ushort lib_argmax_u16(ushort *param_1,ushort param_2)

{
  ushort *puVar1;
  ushort *puVar2;
  ushort uVar3;
  
  param_2 = param_2 & 0xff;
  uVar3 = 0;
  puVar1 = param_1;
  puVar2 = param_1;
  do {
    if (uVar3 == *puVar1 || uVar3 < *puVar1) {
      uVar3 = *(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000);
      puVar2 = puVar1;
    }
    puVar1 = puVar1 + 1;
    param_2 = param_2 - 1;
  } while (param_2 != 0);
  return (ushort)((short)puVar2 - (short)param_1) >> 1;
}


/* ---- disassembly ----
0a4c0a  mov r4,r13
0a4c0c  movbz r13,RL4
0a4c0e  mov r1,r12
0a4c10  mov r5,#0x0
0a4c12  mov r4,r1
0a4c14  caseD_27: cmp r5,[r1]
0a4c16  jmpr cc_UGT,0x0a4c1c
0a4c18  mov r5,[r1]
0a4c1a  mov r4,r1
0a4c1c  LAB_0a4c1c: add r1,#0x2
0a4c1e  sub r13,#0x1
0a4c20  cmp r13,#0x0
0a4c22  jmpr cc_UGT,0x0a4c14
0a4c24  sub r4,r12
0a4c26  shr r4,#0x1
0a4c28  rets
*/
