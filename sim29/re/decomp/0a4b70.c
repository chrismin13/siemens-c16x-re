// ccp_odt_init_entry @ 0a4b70  (2 bytes)

/* Entry thunk jumping to ccp_odt_init_loop 0a4ba2 */

void ccp_odt_init_entry(ushort param_1,short param_2,char param_3)

{
  while (param_2 != 0) {
    *(char *)((uint3)(param_1 + 1 & 0x3fff) + 0xf0000) = param_3;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = 0;
    *(undefined2 *)((uint3)(param_1 + 0xe & 0x3fff) + 0xf0000) = 0x599e;
    *(undefined2 *)((uint3)(param_1 + 0xc & 0x3fff) + 0xf0000) = 0x599e;
    *(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0xf0000) = 0x599e;
    *(undefined2 *)((uint3)(param_1 + 8 & 0x3fff) + 0xf0000) = 0x599e;
    *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000) = 0x599e;
    *(undefined2 *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000) = 0x599e;
    *(undefined2 *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) = 0x599e;
    param_1 = param_1 + 0x10;
    param_2 = param_2 + -1;
    param_3 = param_3 + '\x01';
  }
  return;
}


/* ---- disassembly ----
0a4b70  jmpr cc_UC,0x0a4ba2
*/
