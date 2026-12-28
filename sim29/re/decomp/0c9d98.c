// FUN_0c9d98 @ 0c9d98  (182 bytes)

void FUN_0c9d98(void)

{
  bool bVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  byte bVar5;
  short sVar6;
  
  uVar4 = DAT_00fdd4;
  if ((uVar4 & 0x200) == 0) {
    FUN_0cb5a6();
  }
  else {
    uVar3 = DAT_00d142;
    DAT_00d114 = uVar3;
    uVar3 = DAT_00d112;
    DAT_00d142 = uVar3;
    uVar3 = DAT_00d140;
    DAT_00d112 = uVar3;
    uVar3 = DAT_00d17e;
    DAT_00d140 = uVar3;
    FUN_0cbebc();
    uVar3 = DAT_00d116;
    DAT_00d118 = uVar3;
    uVar3 = DAT_00d110;
    DAT_00d116 = uVar3;
    uVar4 = DAT_00d16a;
    sVar6 = 0;
    bVar5 = 1;
    do {
      uVar2 = *(ushort *)(uint3)((short)&DAT_00d16a + (ushort)bVar5 * 2);
      bVar1 = CARRY2(uVar4,uVar2);
      uVar4 = uVar4 + uVar2;
      sVar6 = sVar6 + (ushort)bVar1;
      bVar5 = bVar5 + 1;
    } while (bVar5 < 6);
    uVar4 = uVar4 >> 4 | sVar6 * 0x1000;
    DAT_00d110 = uVar4;
    uVar3 = DAT_00d11a;
    DAT_00d10a = uVar3;
    uVar3 = DAT_00d108;
    DAT_00d11a = uVar3;
    uVar4 = FUN_09888e(0x70e0,0x72,uVar4);
    if (uVar4 < 0x1fe1) {
      DAT_00d108 = uVar4;
    }
    else {
      DAT_00d108 = 0x1fe0;
    }
  }
  return;
}


/* ---- disassembly ----
0c9d98  mov [-r0],r9
0c9d9a  mov [-r0],r8
0c9d9c  mov [-r0],r7
0c9d9e  mov [-r0],r6
0c9da0  jnb 0xfdd4.0x9,0x0c9e40
0c9da4  mov r4,0xd142
0c9da8  mov 0xd114,r4
0c9dac  mov r5,0xd112
0c9db0  mov 0xd142,r5
0c9db4  mov r2,0xd140
0c9db8  mov 0xd112,r2
0c9dbc  mov r3,0xd17e
0c9dc0  mov 0xd140,r3
0c9dc4  calls 0x0cbebc
0c9dc8  mov r4,0xd116
0c9dcc  mov 0xd118,r4
0c9dd0  mov r5,0xd110
0c9dd4  mov 0xd116,r5
0c9dd8  mov r7,0xd16a
0c9ddc  mov r8,#0x0
0c9dde  movb RL6,#0x1
0c9de0  LAB_0c9de0: movbz r4,RL6
0c9de2  shl r4,#0x1
0c9de4  mov r5,[r4+#0xd16a]
0c9de8  mov r10,r5
0c9dea  mov r11,#0x0
0c9dec  add r7,r10
0c9dee  addc r8,r11
0c9df0  addb RL6,#0x1
0c9df2  movbz r4,RL6
0c9df4  cmp r4,#0x5
0c9df6  jmpr cc_SLE,0x0c9de0
0c9df8  mov r4,r7
0c9dfa  mov r5,r8
0c9dfc  mov r2,r5
0c9dfe  shr r4,#0x4
0c9e00  shr r5,#0x4
0c9e02  shl r2,#0xc
0c9e04  or r4,r2
0c9e06  mov 0xd110,r4
0c9e0a  mov r5,0xd11a
0c9e0e  mov 0xd10a,r5
0c9e12  mov r2,0xd108
0c9e16  mov 0xd11a,r2
0c9e1a  mov r12,#0x70e0
0c9e1e  mov r13,#0x72
0c9e22  mov r14,r4
0c9e24  calls 0x09888e
0c9e28  mov r9,r4
0c9e2a  cmp r9,#0x1fe0
0c9e2e  jmpr cc_UGT,0x0c9e36
0c9e30  mov 0xd108,r9
0c9e34  jmpr cc_UC,0x0c9e44
0c9e36  LAB_0c9e36: mov r4,#0x1fe0
0c9e3a  mov 0xd108,r4
0c9e3e  jmpr cc_UC,0x0c9e44
0c9e40  LAB_0c9e40: calls 0x0cb5a6
0c9e44  LAB_0c9e44: mov r6,[r0+]
0c9e46  mov r7,[r0+]
0c9e48  mov r8,[r0+]
0c9e4a  mov r9,[r0+]
0c9e4c  rets
*/
