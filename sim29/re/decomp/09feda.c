// FUN_09feda @ 09feda  (20 bytes)

void FUN_09feda(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = DAT_00fd30;
  if ((uVar1 & 0x8000) != 0) {
    uVar2 = DAT_00c92a;
    uVar2 = FUN_09854e(uVar2,1);
    DAT_00c92a = uVar2;
  }
  return;
}


/* ---- disassembly ----
09feda  jnb 0xfd30.0xf,0x09feec
09fede  mov r12,0xc92a
09fee2  mov r13,#0x1
09fee4  calls 0x09854e
09fee8  mov 0xc92a,r4
09feec  LAB_09feec: rets
*/
