// knk_adapt_nvm_clear @ 0c12c4  (30 bytes)

/* NVM adaptive-clear hook (09b054): zeroes 0xE790[0..3] via 09aa26 and clears 0xE21B */

void knk_adapt_nvm_clear(void)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    sys_ram_csum_write_u8(uVar1 + 0xe790,0);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 4);
  DAT_00e21b = 0;
  return;
}


/* ---- disassembly ----
0c12c4  mov [-r0],r9
0c12c6  mov r9,#0x0
0c12c8  LAB_0c12c8: mov r12,#0xe790
0c12cc  add r12,r9
0c12ce  mov r13,#0x0
0c12d0  calls 0x09aa26
0c12d4  add r9,#0x1
0c12d6  cmp r9,#0x4
0c12d8  jmpr cc_C,0x0c12c8
0c12da  movb 0xe21b,0xff1c
0c12de  mov r9,[r0+]
0c12e0  rets
*/
