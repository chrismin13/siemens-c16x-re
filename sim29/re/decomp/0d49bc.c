// FUN_0d49bc @ 0d49bc  (26 bytes)

void FUN_0d49bc(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar2 = DAT_00fd76;
  if ((uVar2 & 0x8000) != 0) {
    uVar3 = DAT_00e30e;
    uVar1 = DAT_00e310;
    uVar3 = FUN_0978a6(0x792a,uVar3,uVar1);
    DAT_00e31f = uVar3;
  }
  return;
}


/* ---- disassembly ----
0d49bc  jnb 0xfd76.0xf,0x0d49d4
0d49c0  mov r12,#0x792a
0d49c4  movbz r13,0xe30e
0d49c8  movbz r14,0xe310
0d49cc  calls 0x0978a6
0d49d0  movb 0xe31f,RL4
0d49d4  LAB_0d49d4: rets
*/
