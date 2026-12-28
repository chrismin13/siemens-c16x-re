// FUN_0c8f2e @ 0c8f2e  (26 bytes)

void FUN_0c8f2e(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = DAT_00fd4e;
  if ((uVar1 & 0x800) == 0) {
    uVar2 = DAT_00d08a;
  }
  else {
    uVar2 = DAT_00d0e6;
  }
  DAT_00d0da = uVar2;
  DAT_00d0dc = uVar2;
  return;
}


/* ---- disassembly ----
0c8f2e  jnb 0xfd4e.0xb,0x0c8f38
0c8f32  mov r12,0xd0e6
0c8f36  jmpr cc_UC,0x0c8f3c
0c8f38  LAB_0c8f38: mov r12,0xd08a
0c8f3c  LAB_0c8f3c: mov 0xd0da,r12
0c8f40  mov r4,r12
0c8f42  mov 0xd0dc,r4
0c8f46  rets
*/
