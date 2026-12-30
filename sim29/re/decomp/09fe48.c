// diag_hist_gather_ptrs @ 09fe48  (30 bytes)

/* Indirect scatter-gather copy helper (09fac2/09fc80): copies param_3 single bytes dereferenced
   from u16 pointer table param_2 into buffer param_1 */

void diag_hist_gather_ptrs(short param_1,ushort param_2,byte param_3)

{
  byte bVar1;
  
  for (bVar1 = 0; bVar1 < param_3; bVar1 = bVar1 + 1) {
    *(undefined1 *)((uint3)(param_1 + (ushort)bVar1 & 0x3fff) + 0xf0000) =
         *(undefined1 *)
          ((uint3)(*(ushort *)((uint3)(param_2 & 0x3fff) + 0xf0000) & 0x3fff) + 0xf0000);
    param_2 = param_2 + 2;
  }
  return;
}


/* ---- disassembly ----
09fe48  mov [-r0],r6
09fe4a  movb RL6,#0x0
09fe4c  jmpr cc_UC,0x09fe5c
09fe4e  LAB_09fe4e: mov r4,[r13]
09fe50  movbz r5,RL6
09fe52  mov r2,r12
09fe54  add r2,r5
09fe56  movb [r2],[r4]
09fe58  add r13,#0x2
09fe5a  addb RL6,#0x1
09fe5c  LAB_09fe5c: mov r4,r14
09fe5e  cmpb RL6,RL4
09fe60  jmpr cc_C,0x09fe4e
09fe62  mov r6,[r0+]
09fe64  ret
*/
