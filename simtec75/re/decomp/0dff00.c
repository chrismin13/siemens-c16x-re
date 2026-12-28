// lib_ldl_far @ 0dff00  (14 bytes)

/* R11:R10 = 32-bit word at far address R5:R4 (EXTS) */

void lib_ldl_far(void)

{
  return;
}


/* ---- disassembly ----
0dff00  exts r5, #0x1
0dff02  mov r10,[r4]
0dff04  add r4,#0x2
0dff06  addc r5,#0x0
0dff08  exts r5, #0x1
0dff0a  mov r11,[r4]
0dff0c  rets
*/
