// nvm_load_thst_flags @ 0de4d6  (86 bytes)

/* id-independent: restore the two thermostat-fault 0x33 latch bits 0xFD80.15 / 0xFD80.14 from
   adaptive +0x556 / +0x557 (== 0xAA, 0x0de504/0x0de51a), reading the newest slot even on id
   mismatch so they survive a reflash. From nvm_app_restore_all (0dcc36) */

void nvm_load_thst_flags(void)

{
  ushort uVar1;
  ushort uVar2;
  
  if ((v_nvm_flags & 0x10) == 0) {
    v_eng_fc_flags = v_eng_fc_flags & 0x7fff;
  }
  else {
    uVar1 = v_nvm_blk_base;
    uVar2 = v_nvm_blk_base_hi;
    if ((v_nvm_flags & 0x40) != 0) {
      uVar1 = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
      uVar2 = v_nvm_slot_page >> 2;
    }
    if (*(char *)((uint3)(uVar1 + 0x556) + (uint3)(uVar2 + (0xfaa9 < uVar1)) * 0x10000) == -0x56) {
      v_eng_fc_flags = v_eng_fc_flags | 0x8000;
    }
    else {
      v_eng_fc_flags = v_eng_fc_flags & 0x7fff;
    }
    if (*(char *)((uint3)(uVar1 + 0x557) + (uint3)(uVar2 + (0xfaa8 < uVar1)) * 0x10000) == -0x56) {
      v_eng_fc_flags = v_eng_fc_flags | 0x4000;
      return;
    }
  }
  v_eng_fc_flags = v_eng_fc_flags & 0xbfff;
  return;
}


/* ---- disassembly ----
0de4d6  jnb 0xfd84.0x4,0x0de526
0de4da  jnb 0xfd84.0x6,0x0de4f0
0de4de  mov r12,0xf68e
0de4e2  mov r13,0xf690
0de4e6  mov r14,r13
0de4e8  shl r14,#0xe
0de4ea  or r12,r14
0de4ec  shr r13,#0x2
0de4ee  jmpr cc_UC,0x0de4f8
0de4f0  LAB_0de4f0: mov r12,0xe76e
0de4f4  mov r13,0xe770
0de4f8  LAB_0de4f8: mov r14,r12
0de4fa  mov r15,r13
0de4fc  add r14,#0x556
0de500  addc r15,#0x0
0de502  exts r15, #0x1
0de504  movb RL1,[r14]
0de506  cmpb RL1,#0xaa
0de50a  jmpr cc_NE,0x0de510
0de50c  bset 0xfd80.0xf
0de50e  jmpr cc_UC,0x0de512
0de510  LAB_0de510: bclr 0xfd80.0xf
0de512  LAB_0de512: add r12,#0x557
0de516  addc r13,#0x0
0de518  exts r13, #0x1
0de51a  movb RL1,[r12]
0de51c  cmpb RL1,#0xaa
0de520  jmpr cc_NE,0x0de528
0de522  bset 0xfd80.0xe
0de524  rets
0de526  LAB_0de526: bclr 0xfd80.0xf
0de528  LAB_0de528: bclr 0xfd80.0xe
0de52a  rets
*/
