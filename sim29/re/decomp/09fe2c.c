// diag_hist_memcpy_u8 @ 09fe2c  (28 bytes)

/* Byte-copy helper (09fc80): copies param_2 bytes from linear RAM ptr param_1 to param_3 */

void diag_hist_memcpy_u8(ushort param_1,byte param_2,short param_3)

{
  byte bVar1;
  
  for (bVar1 = 0; bVar1 < param_2; bVar1 = bVar1 + 1) {
    *(undefined1 *)((uint3)(param_3 + (ushort)bVar1 & 0x3fff) + 0xf0000) =
         *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000);
    param_1 = param_1 + 1;
  }
  return;
}


/* ---- disassembly ----
09fe2c  mov [-r0],r6
09fe2e  movb RL6,#0x0
09fe30  jmpr cc_UC,0x09fe3e
09fe32  LAB_09fe32: movbz r4,RL6
09fe34  mov r5,r14
09fe36  add r5,r4
09fe38  movb [r5],[r12]
09fe3a  add r12,#0x1
09fe3c  addb RL6,#0x1
09fe3e  LAB_09fe3e: mov r4,r13
09fe40  cmpb RL6,RL4
09fe42  jmpr cc_C,0x09fe32
09fe44  mov r6,[r0+]
09fe46  ret
*/
