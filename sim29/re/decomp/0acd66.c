// FUN_0acd66 @ 0acd66  (34 bytes)

ushort FUN_0acd66(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  
  sVar1 = DAT_00c92a;
  uVar3 = (ushort)(sVar1 == -1);
  uVar2 = DAT_00fd24;
  if ((uVar2 & 0x1000) != 0) {
    uVar3 = FUN_0a7942();
  }
  uVar2 = DAT_00fd70;
  if ((uVar2 & 0x80) == 0) {
    uVar3 = FUN_0d23ae();
  }
  return uVar3;
}


/* ---- disassembly ----
0acd66  mov r4,0xc92a
0acd6a  cmp r4,#0xffff
0acd6e  jmpr cc_NE,0x0acd74
0acd70  mov r5,#0x1
0acd72  jmpr cc_UC,0x0acd76
0acd74  LAB_0acd74: mov r5,#0x0
0acd76  LAB_0acd76: jnb 0xfd24.0xc,0x0acd7e
0acd7a  calls 0x0a7942
0acd7e  LAB_0acd7e: jb 0xfd70.0x7,0x0acd86
0acd82  calls 0x0d23ae
0acd86  LAB_0acd86: rets
*/
