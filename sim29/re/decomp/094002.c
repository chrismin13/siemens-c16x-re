// FUN_094002 @ 094002  (68 bytes)

void FUN_094002(ushort param_1,ushort param_2,short param_3,ushort param_4)

{
  undefined2 uVar1;
  ushort uVar2;
  byte bVar3;
  ushort uVar4;
  
  if (*(byte *)(uint3)param_1 != (byte)~*(byte *)(uint3)param_2) {
    uVar4 = DAT_00fd9a;
    DAT_00fd9a = uVar4 | 0x80;
    uVar4 = DAT_00fdf0;
    DAT_00fdf0 = uVar4 & 0xbfff;
  }
  uVar4 = (ushort)*(byte *)(uint3)param_1 + param_3;
  if (param_4 <= uVar4) {
    uVar4 = param_4;
  }
  bVar3 = (byte)uVar4;
  *(byte *)(uint3)param_1 = bVar3;
  *(byte *)(uint3)param_2 = ~bVar3;
  if (*(byte *)(uint3)param_1 != bVar3) {
    uVar4 = DAT_00fd9a;
    DAT_00fd9a = uVar4 | 0x80;
    uVar4 = DAT_00fdf0;
    DAT_00fdf0 = uVar4 & 0xbfff;
  }
  uVar1 = PSW;
  uVar4 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
  return;
}


/* ---- disassembly ----
094002  mov [-r0],r9
094004  mov [-r0],r6
094006  movb RL4,[r12]
094008  movbz r9,RL4
09400a  movb RL4,[r12]
09400c  movb RL5,[r13]
09400e  cplb RL5
094010  cmpb RL4,RL5
094012  jmpr cc_EQ,0x094018
094014  bset 0xfd9a.0x7
094016  bclr 0xfdf0.0xe
094018  LAB_094018: add r9,r14
09401a  cmp r9,r15
09401c  jmpr cc_NC,0x094022
09401e  movb RL6,#0x0
094020  jmpr cc_UC,0x094026
094022  LAB_094022: mov r9,r15
094024  movb RL6,#0x1
094026  LAB_094026: mov r1,r9
094028  movb [r12],RL1
09402a  mov r4,r9
09402c  cplb RL4
09402e  movb [r13],RL4
094030  movb RL4,[r12]
094032  cmpb RL4,RL1
094034  jmpr cc_EQ,0x09403a
094036  bset 0xfd9a.0x7
094038  bclr 0xfdf0.0xe
09403a  LAB_09403a: cmpb RL6,#0x0
09403c  bmovn 0xff10.0x6,0xff10.0x3
094040  mov r6,[r0+]
094042  mov r9,[r0+]
094044  rets
*/
