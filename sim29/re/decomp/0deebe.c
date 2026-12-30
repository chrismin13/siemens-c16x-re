// nvm_flash_blank_check_thunk @ 0deebe  (2 bytes)

/* 2-byte jump thunk into nvm_flash_blank_check (0deec4) */

short nvm_flash_blank_check_thunk(ushort param_1,ushort param_2,short param_3)

{
  for (; (*(short *)((uint3)param_1 + (uint3)param_2 * 0x4000) == -1 && (param_3 != 0));
      param_3 = param_3 + -2) {
    param_1 = param_1 + 2;
  }
  return param_3;
}


/* ---- disassembly ----
0deebe  jmpr cc_UC,0x0deec4
*/
