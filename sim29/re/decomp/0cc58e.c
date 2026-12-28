// FUN_0cc58e @ 0cc58e  (44 bytes)

void FUN_0cc58e(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = 0;
  do {
    *(undefined1 *)(uint3)((short)&DAT_00e286 + (ushort)bVar2) = 0x3f;
    bVar2 = bVar2 + 1;
  } while (bVar2 < 3);
  DAT_00e289 = 0;
  DAT_00e28a = 0;
  uVar1 = DAT_00fd56;
  DAT_00fd56 = uVar1 & 0xf7ff;
  DAT_00d182 = 0;
  DAT_00d17a = 0xffff;
  return;
}


/* ---- disassembly ----
0cc58e  mov [-r0],r6
0cc590  movb RL6,#0x0
0cc592  LAB_0cc592: movb RL4,#0x3f
0cc596  movbz r5,RL6
0cc598  movb [r5+#0xe286],RL4
0cc59c  addb RL6,#0x1
0cc59e  movbz r4,RL6
0cc5a0  cmp r4,#0x2
0cc5a2  jmpr cc_SLE,0x0cc592
0cc5a4  movb 0xe289,0xff1c
0cc5a8  movb 0xe28a,0xff1c
0cc5ac  bclr 0xfd56.0xb
0cc5ae  mov 0xd182,0xff1c
0cc5b2  mov 0xd17a,0xff1e
0cc5b6  mov r6,[r0+]
0cc5b8  ret
*/
