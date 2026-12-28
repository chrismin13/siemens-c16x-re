// FUN_0d3512 @ 0d3512  (226 bytes)

void FUN_0d3512(void)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  undefined2 uVar5;
  
  DAT_00e311 = DAT_002014;
  DAT_00e314 = 0;
  FUN_0d2b24();
  FUN_0d4a14();
  FUN_0d37a6();
  cVar1 = DAT_00e303;
  if (cVar1 == '\0') {
    uVar4 = DAT_00f916;
    DAT_00d282 = uVar4 & 0x3ff;
    uVar5 = FUN_097dbc(0x7896,uVar4 & 0x3ff);
    DAT_00d280 = uVar5;
    DAT_00e30e = (char)((ushort)uVar5 >> 8);
  }
  else {
    uVar4 = DAT_00fd74;
    if ((uVar4 & 0x20) == 0) {
      bVar2 = DAT_00e7c4;
      DAT_00e30e = bVar2;
      DAT_00d280 = (ushort)bVar2 << 8;
    }
    else {
      cVar1 = DAT_00e321;
      if (cVar1 == '\0') {
        bVar2 = DAT_00e311;
        DAT_00e30e = bVar2;
        DAT_00d280 = (ushort)bVar2 << 8;
      }
      else {
        DAT_00e30e = DAT_001f6b;
        DAT_00d280 = (ushort)DAT_001f6b << 8;
      }
    }
  }
  uVar4 = DAT_00fd74;
  if ((uVar4 & 0x20) == 0) {
    bVar2 = DAT_00e7c4;
    DAT_00d28a = 0;
    DAT_00d28c = (ushort)bVar2 << 8;
    uVar5 = DAT_00d28c;
    DAT_00d28e = uVar5;
  }
  else {
    bVar2 = DAT_00e30e;
    DAT_00d28a = 0;
    DAT_00d28c = (ushort)bVar2 << 8;
    uVar3 = DAT_00e30e;
    FUN_09aac4((short)&DAT_00e7c4,(short)&UNK_00e7c5,uVar3);
    uVar5 = DAT_00d280;
    DAT_00d28e = uVar5;
  }
  uVar4 = DAT_00fd30;
  if ((uVar4 & 0x100) != 0) {
    uVar3 = DAT_00e30e;
    DAT_00e310 = uVar3;
  }
  return;
}


/* ---- disassembly ----
0d3512  movb RL4,0x2014
0d3516  movb 0xe311,RL4
0d351a  movb 0xe314,0xff1c
0d351e  calls 0x0d2b24
0d3522  calls 0x0d4a14
0d3526  calls 0x0d37a6
0d352a  movb RL4,0xe303
0d352e  cmpb RL4,#0x0
0d3530  jmpr cc_EQ,0x0d3574
0d3532  jnb 0xfd74.0x5,0x0d3562
0d3536  movb RL5,0xe321
0d353a  cmpb RL5,#0x0
0d353c  jmpr cc_EQ,0x0d3550
0d353e  movb RL3,0x1f6b
0d3542  movb 0xe30e,RL3
0d3546  movbz r4,RL3
0d3548  shl r4,#0x8
0d354a  mov 0xd280,r4
0d354e  jmpr cc_UC,0x0d3594
0d3550  LAB_0d3550: movb RL4,0xe311
0d3554  movb 0xe30e,RL4
0d3558  movbz r4,RL4
0d355a  shl r4,#0x8
0d355c  mov 0xd280,r4
0d3560  jmpr cc_UC,0x0d3594
0d3562  LAB_0d3562: movb RL4,0xe7c4
0d3566  movb 0xe30e,RL4
0d356a  movbz r4,RL4
0d356c  shl r4,#0x8
0d356e  mov 0xd280,r4
0d3572  jmpr cc_UC,0x0d3594
0d3574  LAB_0d3574: mov r4,0xf916
0d3578  and r4,#0x3ff
0d357c  mov 0xd282,r4
0d3580  mov r12,#0x7896
0d3584  mov r13,r4
0d3586  calls 0x097dbc
0d358a  mov 0xd280,r4
0d358e  shr r4,#0x8
0d3590  movb 0xe30e,RL4
0d3594  LAB_0d3594: jnb 0xfd74.0x5,0x0d35c8
0d3598  movbz r4,0xe30e
0d359c  mov r5,#0x0
0d359e  mov r5,r4
0d35a0  shl r5,#0x8
0d35a2  mov r4,0xff1c
0d35a6  mov 0xd28a,r4
0d35aa  mov 0xd28c,r5
0d35ae  mov r12,#0xe7c4
0d35b2  mov r13,#0xe7c5
0d35b6  movbz r14,0xe30e
0d35ba  calls 0x09aac4
0d35be  mov r4,0xd280
0d35c2  mov 0xd28e,r4
0d35c6  jmpr cc_UC,0x0d35e6
0d35c8  LAB_0d35c8: movbz r4,0xe7c4
0d35cc  mov r5,#0x0
0d35ce  mov r5,r4
0d35d0  shl r5,#0x8
0d35d2  mov r4,0xff1c
0d35d6  mov 0xd28a,r4
0d35da  mov 0xd28c,r5
0d35de  mov r2,0xd28c
0d35e2  mov 0xd28e,r2
0d35e6  LAB_0d35e6: jnb 0xfd30.0x8,0x0d35f2
0d35ea  movb RL4,0xe30e
0d35ee  movb 0xe310,RL4
0d35f2  LAB_0d35f2: rets
*/
