// FUN_0af982 @ 0af982  (98 bytes)

undefined2 FUN_0af982(short param_1)

{
  ushort uVar1;
  undefined1 extraout_RH4;
  undefined1 extraout_RH4_00;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  
  uVar3 = 1;
  bVar4 = DAT_00c3d0;
  if (param_1 == 1) {
    FUN_0b03dc(0xffff);
    uVar3 = 0;
    uVar2 = extraout_RH4_00;
  }
  else {
    while (bVar4 != 0) {
      bVar4 = bVar4 - 1;
      FUN_0ae684((short)&DAT_00c3ea + (ushort)bVar4 * 10,param_1);
      uVar1 = PSW;
      if ((uVar1 & 0x40) != 0) {
        FUN_0b03dc(*(undefined2 *)(uint3)((short)&DAT_00c3ec + (ushort)bVar4 * 10));
        uVar3 = 0;
      }
    }
    FUN_0b1794();
    FUN_0b2048();
    uVar2 = extraout_RH4;
  }
  return CONCAT11(uVar2,uVar3);
}


/* ---- disassembly ----
0af982  mov [-r0],r9
0af984  mov [-r0],r8
0af986  mov [-r0],r7
0af988  mov [-r0],r6
0af98a  mov r8,r12
0af98c  movb RL6,#0x1
0af98e  movb RL7,0xc3d0
0af992  cmp r8,#0x1
0af994  jmpr cc_EQ,0x0af9ce
0af996  jmpr cc_UC,0x0af9c0
0af998  LAB_0af998: subb RL7,#0x1
0af99a  mov r9,#0xc3ea
0af99e  movbz r4,RL7
0af9a0  mov r5,r4
0af9a2  shl r5,#0x2
0af9a4  add r5,r4
0af9a6  shl r5,#0x1
0af9a8  add r9,r5
0af9aa  mov r12,r9
0af9ac  mov r13,r8
0af9ae  calls 0x0ae684
0af9b2  jnb 0xff10.0x6,0x0af9c0
0af9b6  mov r12,[r9+#0x2]
0af9ba  calls 0x0b03dc
0af9be  movb RL6,#0x0
0af9c0  LAB_0af9c0: cmpb RL7,#0x0
0af9c2  jmpr cc_NE,0x0af998
0af9c4  calls 0x0b1794
0af9c8  calls 0x0b2048
0af9cc  jmpr cc_UC,0x0af9d8
0af9ce  LAB_0af9ce: mov r12,#0xffff
0af9d2  calls 0x0b03dc
0af9d6  movb RL6,#0x0
0af9d8  LAB_0af9d8: movb RL4,RL6
0af9da  mov r6,[r0+]
0af9dc  mov r7,[r0+]
0af9de  mov r8,[r0+]
0af9e0  mov r9,[r0+]
0af9e2  rets
*/
