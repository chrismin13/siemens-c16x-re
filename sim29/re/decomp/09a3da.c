// sys_rst_log_clear @ 09a3da  (54 bytes)

/* Clears reset-reason counters 0xC1F8..0xC1FF and last-reset snapshot words 0xC288..0xC28A,
   0xC374..0xC37C (called by sys_warm_counters_reset 0e9a02) */

void sys_rst_log_clear(void)

{
  ushort uVar1;
  
  for (uVar1 = 0xc1f8; uVar1 < 0xc1ff; uVar1 = uVar1 + 2) {
    *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0;
  }
  DAT_00c374 = 0;
  DAT_00c288 = 0;
  DAT_00c289 = 0;
  DAT_00c28a = 0;
  DAT_00c376 = 0;
  DAT_00c378 = 0;
  DAT_00c37a = 0;
  DAT_00c37c = 0;
  return;
}


/* ---- disassembly ----
09a3da  mov r12,#0xc1f8
09a3de  jmpr cc_UC,0x09a3e8
09a3e0  LAB_09a3e0: mov r4,#0x0
09a3e2  mov r5,r12
09a3e4  add r12,#0x2
09a3e6  mov [r5],r4
09a3e8  LAB_09a3e8: cmp r12,#0xc1fe
09a3ec  jmpr cc_ULE,0x09a3e0
09a3ee  mov 0xc374,0xff1c
09a3f2  movb 0xc288,0xff1c
09a3f6  movb 0xc289,0xff1c
09a3fa  movb 0xc28a,0xff1c
09a3fe  mov 0xc376,0xff1c
09a402  mov 0xc378,0xff1c
09a406  mov 0xc37a,0xff1c
09a40a  mov 0xc37c,0xff1c
09a40e  rets
*/
