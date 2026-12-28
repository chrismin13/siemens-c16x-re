// FUN_09853e @ 09853e  (16 bytes)

ushort FUN_09853e(short param_1,short param_2)

{
  if ((param_1 + param_2 & 0x100U) != 0) {
    return 0xff;
  }
  return param_1 + param_2;
}


/* ---- disassembly ----
09853e  add r12,r13
098540  jb r12.0x8,0x098548
098544  mov r4,r12
098546  rets
098548  LAB_098548: movb RL4,#0xff
09854c  rets
*/
