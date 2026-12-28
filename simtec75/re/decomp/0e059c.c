// nvm_slot_first_flag0 @ 0e059c  (32 bytes)

/* return the index of the first of R13 slot-status bytes at R12 whose bit0 (erased) is set (R13 if
   none). Helper of nvm_blk_write (0e0022) */

ushort nvm_slot_first_flag0(ushort param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = 0;
  if (param_2 != 0) {
    bVar1 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000);
    while (((bVar1 & 1) == 0 && (uVar2 = uVar2 + 1, uVar2 < param_2))) {
      bVar1 = *(byte *)((uint3)(param_1 + uVar2 & 0x3fff) + 0x70000);
    }
  }
  return uVar2;
}


/* ---- disassembly ----
0e059c  mov r14,#0x0
0e059e  cmp r13,#0x0
0e05a0  jmpr cc_ULE,0x0e05b8
0e05a2  movb RL1,[r12]
0e05a4  jb r1.0x0,0x0e05b8
0e05a8  LAB_0e05a8: add r14,#0x1
0e05aa  cmp r14,r13
0e05ac  jmpr cc_NC,0x0e05b8
0e05ae  mov r15,r12
0e05b0  add r15,r14
0e05b2  movb RL1,[r15]
0e05b4  jnb r1.0x0,0x0e05a8
0e05b8  LAB_0e05b8: mov r4,r14
0e05ba  rets
*/
