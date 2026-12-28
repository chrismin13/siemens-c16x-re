// can_memcpy_thunk @ 0997ca  (2 bytes)

/* thunk into can_memcpy_loop (byte copy R12<-R13, R14 bytes) */

void can_memcpy_thunk(ushort param_1,ushort param_2,short param_3)

{
  bool bVar1;
  ushort uVar2;
  
  while (bVar1 = param_3 != 0, param_3 = param_3 + -1, bVar1) {
    uVar2 = param_2 & 0x3fff;
    param_2 = param_2 + 1;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = *(undefined1 *)((uint3)uVar2 + 0x70000);
    param_1 = param_1 + 1;
  }
  return;
}


/* ---- disassembly ----
0997ca  jmpr cc_UC,0x0997d0
*/
