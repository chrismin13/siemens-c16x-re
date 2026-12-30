// knk_ic_gain_adapt_clear @ 0bfb38  (26 bytes)

/* NVM adaptive clear hook (09b054): zeroes 0xE794[0..3] via protected NVM write 09aa26 */

void knk_ic_gain_adapt_clear(void)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    sys_ram_csum_write_u8(uVar1 + 0xe794,0);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 4);
  return;
}


/* ---- disassembly ----
0bfb38  mov [-r0],r9
0bfb3a  mov r9,#0x0
0bfb3c  LAB_0bfb3c: mov r12,#0xe794
0bfb40  add r12,r9
0bfb42  mov r13,#0x0
0bfb44  calls 0x09aa26
0bfb48  add r9,#0x1
0bfb4a  cmp r9,#0x4
0bfb4c  jmpr cc_C,0x0bfb3c
0bfb4e  mov r9,[r0+]
0bfb50  rets
*/
