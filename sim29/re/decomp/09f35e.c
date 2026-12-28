// FUN_09f35e @ 09f35e  (18 bytes)

void FUN_09f35e(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  FUN_09f50a();
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | uVar1 & 0x40;
  return;
}


/* ---- disassembly ----
09f35e  mov [-r0],r9
09f360  calls 0x09f50a
09f364  bmov r9.0x0,0xff10.0x6
09f368  bmov 0xff10.0x6,r9.0x0
09f36c  mov r9,[r0+]
09f36e  rets
*/
