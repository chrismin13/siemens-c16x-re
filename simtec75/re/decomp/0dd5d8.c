// nvm_load_pump_prime_cnt @ 0dd5d8  (50 bytes)

/* restore the lifetime extra-prime-seconds count 0xCBD5 from adaptive +0x116 (newest slot even on
   id mismatch, 0x0dd5fa); read by fuel_pump_prime_end_cb. From nvm_app_restore_all (0dcc36) */

void nvm_load_pump_prime_cnt(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = v_nvm_blk_base;
  uVar2 = v_nvm_blk_base_hi;
  if (((v_nvm_flags & 0x10) != 0) && ((v_nvm_flags & 0x40) != 0)) {
    uVar1 = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
    uVar2 = v_nvm_slot_page >> 2;
  }
  v_pump_prime_cnt =
       *(undefined1 *)((uint3)(uVar1 + 0x116) + (uint3)(uVar2 + (0xfee9 < uVar1)) * 0x10000);
  return;
}


/* ---- disassembly ----
0dd5d8  jnb 0xfd84.0x4,0x0dd5f2
0dd5dc  jnb 0xfd84.0x6,0x0dd5f2
0dd5e0  mov r12,0xf68e
0dd5e4  mov r13,0xf690
0dd5e8  mov r14,r13
0dd5ea  shl r14,#0xe
0dd5ec  or r12,r14
0dd5ee  shr r13,#0x2
0dd5f0  jmpr cc_UC,0x0dd5fa
0dd5f2  LAB_0dd5f2: mov r12,0xe76e
0dd5f6  mov r13,0xe770
0dd5fa  LAB_0dd5fa: add r12,#0x116
0dd5fe  addc r13,#0x0
0dd600  exts r13, #0x1
0dd602  movb RL1,[r12]
0dd604  movb 0xcbd5,RL1
0dd608  rets
*/
