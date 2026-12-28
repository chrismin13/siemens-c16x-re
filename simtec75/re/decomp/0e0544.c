// nvm_write_cur_word @ 0e0544  (88 bytes)

/* dead/unreferenced helper (88 B, 0e0544..0e059b): no calls/far ptrs in O758301C.BIN, not in boot
   table 0x90410, absent from forum dump boot block; writes 2 bytes from R12 to slot 0xF68E with
   keys 65/AC/CA/35 */

void nvm_write_cur_word(undefined2 param_1)

{
  PSW = PSW & 0xf7ff;
  sys_call_far_r4r5();
  v_flash_unlock_keys = 0x65;
  DAT_00f3b7 = 0xac;
  DAT_00f3b8 = 0xca;
  DAT_00f3b9 = 0x35;
  nvm_flash_write(v_nvm_slot_ptr | v_nvm_slot_page << 0xe,v_nvm_slot_page >> 2,param_1,2);
  sys_call_far_r4r5();
  return;
}


/* ---- disassembly ----
0e0544  bclr 0xff10.0xb
0e0546  mov [-r0],r12
0e0548  mov r4,0x8420
0e054c  mov r5,0x8422
0e0550  calls 0x0bfff8
0e0554  mov r12,[r0+]
0e0556  movb RL1,#0x65
0e055a  movb 0xf3b6,RL1
0e055e  movb RL2,#0xac
0e0562  movb 0xf3b7,RL2
0e0566  movb RL3,#0xca
0e056a  movb 0xf3b8,RL3
0e056e  movb RL4,#0x35
0e0572  movb 0xf3b9,RL4
0e0576  mov r14,r12
0e0578  mov r12,0xf68e
0e057c  mov r13,0xf690
0e0580  mov r15,r13
0e0582  shl r15,#0xe
0e0584  or r12,r15
0e0586  shr r13,#0x2
0e0588  mov r15,#0x2
0e058a  calls 0x0dfa30
0e058e  mov r4,0x842c
0e0592  mov r5,0x842e
0e0596  calls 0x0bfff8
0e059a  rets
*/
