// FUN_0bc928 @ 0bc928  (220 bytes)

void FUN_0bc928(short param_1)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  
  sVar1 = DAT_00cdaa;
  uVar2 = DAT_00e382;
  FUN_0973ea((short)&DAT_00174a,0x3d,uVar2);
  uVar3 = FUN_0975b4(0x1546,0x3e);
  DAT_00cb6a = uVar3;
  uVar3 = FUN_0975b4(0x154e,0x3e);
  DAT_00cb6c = uVar3;
  uVar2 = DAT_00e382;
  FUN_0973ea((short)&DAT_001738,0x3d,uVar2);
  uVar2 = DAT_00e326;
  FUN_09738c(0x168e,0x3d,uVar2);
  uVar2 = FUN_097624(0x3ef5,0x3d);
  DAT_00e1ab = uVar2;
  uVar2 = FUN_097624(0x3eb5,0x3d);
  DAT_00e1ac = uVar2;
  if (sVar1 == (short)&DAT_00cc6c) {
    uVar2 = DAT_00e1ab;
    uVar2 = FUN_098bdc(uVar2,*(undefined1 *)(uint3)*(ushort *)(uint3)(param_1 + 4));
    DAT_00cc80 = uVar2;
    uVar2 = DAT_00e1ac;
    uVar2 = FUN_098bdc(uVar2,*(undefined1 *)(uint3)*(ushort *)(uint3)(param_1 + 6));
    DAT_00cc81 = uVar2;
  }
  if (sVar1 == (short)&DAT_00cd82) {
    uVar2 = DAT_00e1ac;
    uVar2 = FUN_098bdc(uVar2,*(undefined1 *)(uint3)*(ushort *)(uint3)(param_1 + 4));
    DAT_00cd96 = uVar2;
    uVar2 = DAT_00e1ab;
    uVar2 = FUN_098bdc(uVar2,*(undefined1 *)(uint3)*(ushort *)(uint3)(param_1 + 6));
    DAT_00cd97 = uVar2;
  }
  return;
}


/* ---- disassembly ----
0bc928  mov [-r0],r9
0bc92a  mov [-r0],r8
0bc92c  mov r8,r12
0bc92e  mov r9,0xcdaa
0bc932  mov r12,#0x174a
0bc936  mov r13,#0x3d
0bc93a  movbz r14,0xe382
0bc93e  calls 0x0973ea
0bc942  mov r12,#0x1546
0bc946  mov r13,#0x3e
0bc94a  calls 0x0975b4
0bc94e  mov 0xcb6a,r4
0bc952  mov r12,#0x154e
0bc956  mov r13,#0x3e
0bc95a  calls 0x0975b4
0bc95e  mov 0xcb6c,r4
0bc962  mov r12,#0x1738
0bc966  mov r13,#0x3d
0bc96a  movbz r14,0xe382
0bc96e  calls 0x0973ea
0bc972  mov r12,#0x168e
0bc976  mov r13,#0x3d
0bc97a  movbz r14,0xe326
0bc97e  calls 0x09738c
0bc982  mov r12,#0x3ef5
0bc986  mov r13,#0x3d
0bc98a  calls 0x097624
0bc98e  movb 0xe1ab,RL4
0bc992  mov r12,#0x3eb5
0bc996  mov r13,#0x3d
0bc99a  calls 0x097624
0bc99e  movb 0xe1ac,RL4
0bc9a2  cmp r9,#0xcc6c
0bc9a6  jmpr cc_NE,0x0bc9d0
0bc9a8  movbz r12,0xe1ab
0bc9ac  mov r4,[r8+#0x4]
0bc9b0  movb RL5,[r4]
0bc9b2  movbz r13,RL5
0bc9b4  calls 0x098bdc
0bc9b8  movb [r9+#0x14],RL4
0bc9bc  movbz r12,0xe1ac
0bc9c0  mov r4,[r8+#0x6]
0bc9c4  movb RL5,[r4]
0bc9c6  movbz r13,RL5
0bc9c8  calls 0x098bdc
0bc9cc  movb [r9+#0x15],RL4
0bc9d0  LAB_0bc9d0: cmp r9,#0xcd82
0bc9d4  jmpr cc_NE,0x0bc9fe
0bc9d6  movbz r12,0xe1ac
0bc9da  mov r4,[r8+#0x4]
0bc9de  movb RL5,[r4]
0bc9e0  movbz r13,RL5
0bc9e2  calls 0x098bdc
0bc9e6  movb [r9+#0x14],RL4
0bc9ea  movbz r12,0xe1ab
0bc9ee  mov r4,[r8+#0x6]
0bc9f2  movb RL5,[r4]
0bc9f4  movbz r13,RL5
0bc9f6  calls 0x098bdc
0bc9fa  movb [r9+#0x15],RL4
0bc9fe  LAB_0bc9fe: mov r8,[r0+]
0bca00  mov r9,[r0+]
0bca02  rets
*/
