// nvm_vmax_read @ 0b84d2  (92 bytes)

/* reads top-speed limit from adaptive block +0x114 into 0xC8B7, validated against its complement at
   +0x115 (0x0b850e); sets 0xFD48.8 when valid, else 0xC8B7 = 0xFF. Then drv_vmax_select (0b852e).
   From nvm_app_restore_all (0dcc36) */

void nvm_vmax_read(void)

{
  ushort uVar1;
  ushort uVar2;
  
  DAT_00fd48 = DAT_00fd48 & 0xfeff;
  if ((v_nvm_flags & 0x10) != 0) {
    uVar1 = v_nvm_blk_base;
    uVar2 = v_nvm_blk_base_hi;
    if ((v_nvm_flags & 0x40) != 0) {
      uVar1 = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
      uVar2 = v_nvm_slot_page >> 2;
    }
    v_vmax_nvm = *(byte *)((uint3)(uVar1 + 0x114) + (uint3)(uVar2 + (0xfeeb < uVar1)) * 0x10000);
    if ((v_vmax_nvm != 0xff) &&
       (*(byte *)((uint3)(uVar1 + 0x115) + (uint3)(uVar2 + (0xfeea < uVar1)) * 0x10000) ==
        (byte)~v_vmax_nvm)) {
      DAT_00fd48 = DAT_00fd48 | 0x100;
    }
  }
  if ((DAT_00fd48 & 0x100) == 0) {
    v_vmax_nvm = 0xff;
  }
  drv_vmax_select();
  return;
}


/* ---- disassembly ----
0b84d2  bclr 0xfd48.0x8
0b84d4  jnb 0xfd84.0x4,0x0b8520
0b84d8  jnb 0xfd84.0x6,0x0b84ee
0b84dc  mov r12,0xf68e
0b84e0  mov r13,0xf690
0b84e4  mov r14,r13
0b84e6  shl r14,#0xe
0b84e8  or r12,r14
0b84ea  shr r13,#0x2
0b84ec  jmpr cc_UC,0x0b84f6
0b84ee  LAB_0b84ee: mov r12,0xe76e
0b84f2  mov r13,0xe770
0b84f6  LAB_0b84f6: mov r14,r12
0b84f8  mov r15,r13
0b84fa  add r14,#0x114
0b84fe  addc r15,#0x0
0b8500  exts r15, #0x1
0b8502  movb RL1,[r14]
0b8504  movb 0xc8b7,RL1
0b8508  cmpb RL1,#0xff
0b850c  jmpr cc_EQ,0x0b8520
0b850e  add r12,#0x115
0b8512  addc r13,#0x0
0b8514  exts r13, #0x1
0b8516  movb RL2,[r12]
0b8518  cplb RL1
0b851a  cmpb RL2,RL1
0b851c  jmpr cc_NE,0x0b8520
0b851e  bset 0xfd48.0x8
0b8520  LAB_0b8520: jb 0xfd48.0x8,0x0b8528
0b8524  movb 0xc8b7,0xff1e
0b8528  LAB_0b8528: calls 0x0b852e
0b852c  rets
*/
