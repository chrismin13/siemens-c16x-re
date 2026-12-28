// FUN_0a38b6 @ 0a38b6  (272 bytes)

void FUN_0a38b6(void)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  ushort uVar5;
  
  uVar5 = 0;
  do {
    *(undefined1 *)(uint3)((short)&DAT_00e56d + uVar5) = 0x55;
    uVar5 = uVar5 + 1;
  } while (uVar5 < 5);
  DAT_00e572 = 0;
  DAT_00e56b = 0;
  cVar1 = DAT_00e094;
  if (cVar1 == '\0') {
    uVar3 = DAT_00e563;
    uVar2 = DAT_00e562;
    cVar1 = DAT_00e560;
    if (cVar1 == '\x01') {
      bVar4 = DAT_00e568;
      if ((3 < bVar4) && (CONCAT11(uVar3,uVar2) == 1)) {
        DAT_00e572 = 3;
        DAT_00e094 = 1;
      }
    }
    else if (((cVar1 == '\x05') && (bVar4 = DAT_00e568, 3 < bVar4)) && (CONCAT11(uVar3,uVar2) == 1))
    {
      DAT_00e572 = 3;
    }
  }
  else if (cVar1 == '\x01') {
    cVar1 = DAT_00e560;
    if ((byte)(cVar1 - 1U) < 0x23) {
                    /* WARNING: Could not emulate address calculation at 0x0a395a */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((uint3)*(ushort *)((ushort)(byte)(cVar1 - 1U) * 2 + 0x5cbc & 0x3fff) | 0xa0000))();
      return;
    }
    DAT_00e56b = 0x30;
  }
  cVar1 = DAT_00e56b;
  if (cVar1 != '\0') {
    DAT_00e572 = 3;
  }
  DAT_00e56a = 0xff;
  uVar2 = DAT_00e561;
  DAT_00e56c = uVar2;
  cVar1 = DAT_00e572;
  if (cVar1 != '\0') {
    *(undefined1 *)(uint3)(DAT_00f433 - 0xbaa) = 3;
    DAT_00f433 = DAT_00f433 + 1 & 0x7f;
    if (DAT_00f433 == DAT_00f432) {
      uVar5 = DAT_00fd96;
      DAT_00fd96 = uVar5 | 0x80;
      DAT_00f432 = DAT_00f432 + 1 & 0x7f;
    }
  }
  return;
}


/* ---- disassembly ----
0a38b6  mov [-r0],r9
0a38b8  mov [-r0],r8
0a38ba  mov [-r0],r7
0a38bc  mov [-r0],r6
0a38be  sub r0,#0x4
0a38c0  sub r0,#0x8
0a38c4  mov r8,#0x0
0a38c6  LAB_0a38c6: movb RL4,#0x55
0a38ca  movb [r8+#0xe56d],RL4
0a38ce  add r8,#0x1
0a38d0  cmp r8,#0x5
0a38d2  jmpr cc_C,0x0a38c6
0a38d4  movb 0xe572,0xff1c
0a38d8  movb 0xe56b,0xff1c
0a38dc  movb RL4,0xe094
0a38e0  cmpb RL4,#0x0
0a38e2  jmpr cc_EQ,0x0a38ec
0a38e4  cmpb RL4,#0x1
0a38e6  jmpr cc_EQ,0x0a3944
0a38e8  jmpa cc_UC,0x0a495a
0a38ec  LAB_0a38ec: movbz r9,0xe563
0a38f0  shl r9,#0x8
0a38f2  movbz r4,0xe562
0a38f6  or r9,r4
0a38f8  movb RL4,0xe560
0a38fc  cmpb RL4,#0x1
0a38fe  jmpr cc_EQ,0x0a3908
0a3900  cmpb RL4,#0x5
0a3902  jmpr cc_EQ,0x0a391a
0a3904  jmpa cc_UC,0x0a495a
0a3908  LAB_0a3908: movb RL4,0xe568
0a390c  cmpb RL4,#0x4
0a390e  jmpa cc_C,0x0a495a
0a3912  cmp r9,#0x1
0a3914  jmpa cc_NE,0x0a495a
0a3918  jmpr cc_UC,0x0a3934
0a391a  LAB_0a391a: movb RL4,0xe568
0a391e  cmpb RL4,#0x4
0a3920  jmpa cc_C,0x0a495a
0a3924  cmp r9,#0x1
0a3926  jmpa cc_NE,0x0a495a
0a392a  movb RL5,#0x3
0a392c  movb 0xe572,RL5
0a3930  jmpa cc_UC,0x0a495a
0a3934  LAB_0a3934: movb RL4,#0x3
0a3936  movb 0xe572,RL4
0a393a  movb RL5,#0x1
0a393c  movb 0xe094,RL5
0a3940  jmpa cc_UC,0x0a495a
0a3944  LAB_0a3944: movb RL4,0xe560
0a3948  subb RL4,#0x1
0a394a  cmpb RL4,#0x22
0a394e  jmpa cc_UGT,0x0a4952
0a3952  movbz r4,RL4
0a3954  shl r4,#0x1
0a3956  add r4,#0x5cbc
0a395a  mov r4,[r4]
0a395c  jmpi cc_UC,[r4]
0a4952  LAB_0a4952: movb RL4,#0x30
0a4956  movb 0xe56b,RL4
0a495a  LAB_0a495a: movb RL4,0xe56b
0a495e  cmpb RL4,#0x0
0a4960  jmpr cc_EQ,0x0a4968
0a4962  movb RL5,#0x3
0a4964  movb 0xe572,RL5
0a4968  LAB_0a4968: movb 0xe56a,0xff1e
0a496c  movb RL4,0xe561
0a4970  movb 0xe56c,RL4
0a4974  movb RL5,0xe572
0a4978  cmpb RL5,#0x0
0a497a  jmpr cc_EQ,0x0a49aa
0a497c  movb RL3,#0x3
0a497e  movbz r4,0xf433
0a4982  movb [r4+#0xf456],RL3
0a4986  movb RL4,0xf433
0a498a  addb RL4,#0x1
0a498c  andb RL4,#0x7f
0a4990  movb 0xf433,RL4
0a4994  cmpb RL4,0xf432
0a4998  jmpr cc_NE,0x0a49aa
0a499a  bset 0xfd96.0x7
0a499c  movb RL5,0xf432
0a49a0  addb RL5,#0x1
0a49a2  andb RL5,#0x7f
0a49a6  movb 0xf432,RL5
0a49aa  LAB_0a49aa: add r0,#0x8
0a49ae  add r0,#0x4
0a49b0  mov r6,[r0+]
0a49b2  mov r7,[r0+]
0a49b4  mov r8,[r0+]
0a49b6  mov r9,[r0+]
0a49b8  rets
*/
