// thunk_FUN_0e3b02 @ 0e3afc  (2 bytes)

void thunk_FUN_0e3b02(ushort param_1,ushort param_2,short param_3)

{
  bool bVar1;
  undefined1 *puVar2;
  
  while (bVar1 = param_3 != 0, param_3 = param_3 + -1, bVar1) {
    puVar2 = (undefined1 *)(uint3)param_2;
    param_2 = param_2 + 1;
    *(undefined1 *)(uint3)param_1 = *puVar2;
    param_1 = param_1 + 1;
  }
  return;
}


/* ---- disassembly ----
0e3afc  jmpr cc_UC,0x0e3b02
*/
