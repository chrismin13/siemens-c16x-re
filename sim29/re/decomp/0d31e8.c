// FUN_0d31e8 @ 0d31e8  (218 bytes)

ushort FUN_0d31e8(void)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  short sVar5;
  short sVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  ushort uVar9;
  
  uVar1 = DAT_00e2c0;
  uVar4 = DAT_00d046._1_1_;
  sVar5 = FUN_097e3e(0x7776,uVar1,uVar4);
  uVar7 = DAT_00e4ba;
  uVar8 = DAT_00d0da;
  sVar6 = FUN_09778e(0x7782,uVar7,uVar8);
  uVar9 = sVar5 + sVar6;
  if (0x7ff0 < uVar9) {
    uVar9 = 0x7ff0;
  }
  uVar4 = DAT_00e39e;
  uVar4 = FUN_0979ca(0x77a6,uVar4);
  uVar7 = FUN_098e08(uVar9,uVar4);
  uVar8 = DAT_00d022;
  uVar8 = FUN_097dbc(0x778e,uVar8);
  uVar8 = FUN_098cda(uVar7,uVar8,0xe);
  uVar4 = DAT_00e30d;
  uVar4 = FUN_09836c(0x7796,uVar4);
  DAT_00e30a = uVar4;
  cVar2 = DAT_00e30a;
  sVar5 = FUN_098c20(uVar8,(ushort)(byte)(-cVar2 - 0x40) * 0x155);
  uVar8 = DAT_00d0da;
  sVar6 = FUN_097dbc(0x779e,uVar8);
  bVar3 = DAT_00e30e;
  uVar9 = (ushort)bVar3 + sVar6;
  if (uVar9 < 0x40) {
    uVar9 = 0x40;
  }
  bVar3 = DAT_00e30a;
  sVar6 = FUN_098df0(uVar9 - 0x40,(ushort)bVar3 << 4);
  uVar8 = DAT_00d27c;
  uVar9 = FUN_0984de(sVar5 + sVar6,uVar8);
  if (0x7ff0 < uVar9) {
    uVar9 = 0x7ff0;
  }
  return uVar9;
}


/* ---- disassembly ----
0d31e8  mov [-r0],r9
0d31ea  mov [-r0],r8
0d31ec  mov r12,#0x7776
0d31f0  movbz r13,0xe2c0
0d31f4  movbz r14,0xd047
0d31f8  calls 0x097e3e
0d31fc  mov r8,r4
0d31fe  mov r12,#0x7782
0d3202  mov r13,0xe4ba
0d3206  mov r14,0xd0da
0d320a  calls 0x09778e
0d320e  add r8,r4
0d3210  cmp r8,#0x7ff0
0d3214  jmpr cc_ULE,0x0d321a
0d3216  mov r8,#0x7ff0
0d321a  LAB_0d321a: mov r12,#0x77a6
0d321e  movbz r13,0xe39e
0d3222  calls 0x0979ca
0d3226  movbz r13,RL4
0d3228  mov r12,r8
0d322a  calls 0x098e08
0d322e  mov r8,r4
0d3230  mov r12,#0x778e
0d3234  mov r13,0xd022
0d3238  calls 0x097dbc
0d323c  mov r13,r4
0d323e  mov r12,r8
0d3240  mov r14,#0xe
0d3242  calls 0x098cda
0d3246  mov r8,r4
0d3248  mov r12,#0x7796
0d324c  movbz r13,0xe30d
0d3250  calls 0x09836c
0d3254  movb 0xe30a,RL4
0d3258  mov r12,r8
0d325a  movb RL5,#0xc0
0d325e  subb RL5,0xe30a
0d3262  movbz r13,RL5
0d3264  mov r4,#0x155
0d3268  mul r13,r4
0d326a  mov r13,0xfe0e
0d326e  calls 0x098c20
0d3272  mov r8,r4
0d3274  mov r12,#0x779e
0d3278  mov r13,0xd0da
0d327c  calls 0x097dbc
0d3280  movbz r9,0xe30e
0d3284  add r9,r4
0d3286  cmp r9,#0x40
0d328a  jmpr cc_NC,0x0d3290
0d328c  mov r9,#0x40
0d3290  LAB_0d3290: mov r12,r9
0d3292  sub r12,#0x40
0d3296  movbz r13,0xe30a
0d329a  shl r13,#0x4
0d329c  calls 0x098df0
0d32a0  mov r9,r4
0d32a2  mov r12,r8
0d32a4  add r12,r9
0d32a6  mov r13,0xd27c
0d32aa  calls 0x0984de
0d32ae  mov r8,r4
0d32b0  cmp r8,#0x7ff0
0d32b4  jmpr cc_ULE,0x0d32ba
0d32b6  mov r8,#0x7ff0
0d32ba  LAB_0d32ba: mov r4,r8
0d32bc  mov r8,[r0+]
0d32be  mov r9,[r0+]
0d32c0  rets
*/
