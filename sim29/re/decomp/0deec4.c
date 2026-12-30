// nvm_flash_blank_check @ 0deec4  (22 bytes)

/* checks if R14 bytes at far (R13:R12) are all 0xFFFF; returns remaining non-zero byte count (0 =
   completely blank) */

short nvm_flash_blank_check(ushort param_1,ushort param_2,short param_3)

{
  for (; (*(short *)((uint3)param_1 + (uint3)param_2 * 0x4000) == -1 && (param_3 != 0));
      param_3 = param_3 + -2) {
    param_1 = param_1 + 2;
  }
  return param_3;
}


/* ---- disassembly ----
0deec0  LAB_0deec0: add r12,#0x2
0deec2  sub r14,#0x2
0deec4  extp r13, #0x1
0deec6  mov r4,[r12]
0deec8  cmp r4,#0xffff
0deecc  jmpr cc_NE,0x0deed2
0deece  cmp r14,#0x0
0deed0  jmpr cc_NE,0x0deec0
0deed2  LAB_0deed2: mov r4,r14
0deed4  rets
*/
