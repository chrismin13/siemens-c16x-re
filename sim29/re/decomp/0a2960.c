// kwp_memcpy_rev @ 0a2960  (30 bytes)

/* Byte-reversal memcpy helper (endian swap BE<->LE for KWP 16/32-bit fields): copies param_3 bytes
   from param_2++ to param_1-- */

ushort kwp_memcpy_rev(ushort param_1,ushort param_2,short param_3)

{
  ushort uVar1;
  
  uVar1 = param_1;
  while (param_3 != 0) {
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
         *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000);
    param_2 = param_2 + 1;
    param_3 = param_3 + -1;
    uVar1 = uVar1 - 1;
  }
  return param_1;
}


/* ---- disassembly ----
0a2960  mov r15,r12
0a2962  jmpr cc_UC,0x0a2972
0a2964  LAB_0a2964: mov r4,r13
0a2966  mov r5,r15
0a2968  sub r15,#0x1
0a296a  movb [r5],[r4]
0a296c  mov r4,r13
0a296e  add r4,#0x1
0a2970  mov r13,r4
0a2972  LAB_0a2972: mov r4,r14
0a2974  sub r14,#0x1
0a2976  cmp r4,#0x0
0a2978  jmpr cc_NE,0x0a2964
0a297a  mov r4,r12
0a297c  rets
*/
