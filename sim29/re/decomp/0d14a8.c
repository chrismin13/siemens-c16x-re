// FUN_0d14a8 @ 0d14a8  (48 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0d14a8(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar3 = DAT_00d198;
  uVar1 = DAT_00f6e2;
  uVar3 = FUN_09778e(0x76f2,uVar3,uVar1);
  uVar2 = DAT_00fd7a;
  if ((uVar2 & 0x10) == 0) {
    DAT_00d24a = uVar3;
  }
  else {
    uVar3 = FUN_0984de(uVar3,_DAT_001826);
    DAT_00d24a = uVar3;
  }
  return;
}


/* ---- disassembly ----
0d14a8  mov [-r0],r9
0d14aa  mov r12,#0x76f2
0d14ae  mov r13,0xd198
0d14b2  mov r14,0xf6e2
0d14b6  calls 0x09778e
0d14ba  mov r9,r4
0d14bc  jnb 0xfd7a.0x4,0x0d14d0
0d14c0  mov r12,r9
0d14c2  mov r13,0x1826
0d14c6  calls 0x0984de
0d14ca  mov 0xd24a,r4
0d14ce  jmpr cc_UC,0x0d14d4
0d14d0  LAB_0d14d0: mov 0xd24a,r9
0d14d4  LAB_0d14d4: mov r9,[r0+]
0d14d6  rets
*/
