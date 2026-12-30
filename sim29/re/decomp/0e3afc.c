// can2_memcpy_thunk @ 0e3afc  (2 bytes)

/* Thunk entry into can2_memcpy_loop 0e3b02 (S75 09bf64) */

void can2_memcpy_thunk(ushort param_1,ushort param_2,short param_3)

{
  bool bVar1;
  ushort uVar2;
  
  while (bVar1 = param_3 != 0, param_3 = param_3 + -1, bVar1) {
    uVar2 = param_2 & 0x3fff;
    param_2 = param_2 + 1;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = *(undefined1 *)((uint3)uVar2 + 0xf0000);
    param_1 = param_1 + 1;
  }
  return;
}


/* ---- disassembly ----
0e3afc  jmpr cc_UC,0x0e3b02
*/
