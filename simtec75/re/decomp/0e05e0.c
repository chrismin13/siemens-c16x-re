// nvm_slot_count_flag0 @ 0e05e0  (32 bytes)

/* return the count of leading slot-status bytes at R12 (max R13) whose bit0 (erased) is set; 4
   means the sector is empty. Helper of nvm_blk_write (0e0022) */

ushort nvm_slot_count_flag0(ushort param_1,ushort param_2)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = 0;
  if (param_2 != 0) {
    bVar1 = *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000);
    while (((bVar1 & 1) != 0 && (uVar2 = uVar2 + 1, uVar2 < param_2))) {
      bVar1 = *(byte *)((uint3)(param_1 + uVar2 & 0x3fff) + 0x70000);
    }
  }
  return uVar2;
}


/* ---- disassembly ----
0e05e0  mov r14,#0x0
0e05e2  cmp r13,#0x0
0e05e4  jmpr cc_ULE,0x0e05fc
0e05e6  movb RL1,[r12]
0e05e8  jnb r1.0x0,0x0e05fc
0e05ec  LAB_0e05ec: add r14,#0x1
0e05ee  cmp r14,r13
0e05f0  jmpr cc_NC,0x0e05fc
0e05f2  mov r15,r12
0e05f4  add r15,r14
0e05f6  movb RL1,[r15]
0e05f8  jb r1.0x0,0x0e05ec
0e05fc  LAB_0e05fc: mov r4,r14
0e05fe  rets
*/
