// sens_oil_lvl_nvm_load @ 0c3b70  (244 bytes)

/* load or clear dynamic oil-level monitor counters/timers from adaptive NVM +0x100..+0x110 */

void sens_oil_lvl_nvm_load(void)

{
  ushort uVar1;
  ushort uVar2;
  
  if ((((DAT_00fd74 & 0x2000) != 0) && ((v_nvm_reset_mask_a & 0x2000) == 0)) &&
     ((v_nvm_flags & 0x10) != 0)) {
    uVar1 = v_nvm_blk_base;
    uVar2 = v_nvm_blk_base_hi;
    if ((v_nvm_flags & 0x40) != 0) {
      uVar1 = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
      uVar2 = v_nvm_slot_page >> 2;
    }
    v_oil_lvl_t1 = *(undefined2 *)(uVar1 + 0x100);
    v_oil_lvl_cnt1 =
         *(undefined1 *)((uint3)(uVar1 + 0x102) + (uint3)(uVar2 + (0xfefd < uVar1)) * 0x10000);
    v_oil_lvl_w1 = *(undefined2 *)(uVar1 + 0x104);
    v_oil_lvl_t2 = *(undefined2 *)(uVar1 + 0x106);
    v_oil_lvl_cnt2 =
         *(undefined1 *)((uint3)(uVar1 + 0x108) + (uint3)(uVar2 + (0xfef7 < uVar1)) * 0x10000);
    v_oil_lvl_w2 = *(undefined2 *)(uVar1 + 0x10a);
    v_oil_lvl_t3 = *(undefined2 *)(uVar1 + 0x10c);
    v_oil_lvl_cnt3 =
         *(undefined1 *)((uint3)(uVar1 + 0x10e) + (uint3)(uVar2 + (0xfef1 < uVar1)) * 0x10000);
    v_oil_lvl_w3 = *(undefined2 *)(uVar1 + 0x110);
    return;
  }
  v_oil_lvl_w3 = 0;
  v_oil_lvl_cnt3 = 0;
  v_oil_lvl_t3 = 0;
  v_oil_lvl_w2 = 0;
  v_oil_lvl_cnt2 = 0;
  v_oil_lvl_t2 = 0;
  v_oil_lvl_w1 = 0;
  v_oil_lvl_cnt1 = 0;
  v_oil_lvl_t1 = 0;
  return;
}


/* ---- disassembly ----
0c3b70  jnb 0xfd74.0xd,0x0c3c3e
0c3b74  mov r12,0xe776
0c3b78  jb r12.0xd,0x0c3c3e
0c3b7c  jnb 0xfd84.0x4,0x0c3c3e
0c3b80  jnb 0xfd84.0x6,0x0c3b96
0c3b84  mov r12,0xf68e
0c3b88  mov r13,0xf690
0c3b8c  mov r14,r13
0c3b8e  shl r14,#0xe
0c3b90  or r12,r14
0c3b92  shr r13,#0x2
0c3b94  jmpr cc_UC,0x0c3b9e
0c3b96  LAB_0c3b96: mov r12,0xe76e
0c3b9a  mov r13,0xe770
0c3b9e  LAB_0c3b9e: mov r14,r12
0c3ba0  mov r15,r13
0c3ba2  add r14,#0x100
0c3ba6  addc r15,#0x0
0c3ba8  exts r15, #0x1
0c3baa  mov r14,[r14]
0c3bac  mov 0xd6bc,r14
0c3bb0  mov r15,r12
0c3bb2  mov r1,r13
0c3bb4  add r15,#0x102
0c3bb8  addc r1,#0x0
0c3bba  exts r1, #0x1
0c3bbc  movb RL1,[r15]
0c3bbe  movb 0xca79,RL1
0c3bc2  mov r15,r12
0c3bc4  mov r2,r13
0c3bc6  add r15,#0x104
0c3bca  addc r2,#0x0
0c3bcc  exts r2, #0x1
0c3bce  mov r15,[r15]
0c3bd0  mov 0xd6be,r15
0c3bd4  mov r2,r12
0c3bd6  mov r3,r13
0c3bd8  add r2,#0x106
0c3bdc  addc r3,#0x0
0c3bde  exts r3, #0x1
0c3be0  mov r2,[r2]
0c3be2  mov 0xd6c0,r2
0c3be6  mov r3,r12
0c3be8  mov r4,r13
0c3bea  add r3,#0x108
0c3bee  addc r4,#0x0
0c3bf0  exts r4, #0x1
0c3bf2  movb RL3,[r3]
0c3bf4  movb 0xca7a,RL3
0c3bf8  mov r4,r12
0c3bfa  mov r5,r13
0c3bfc  add r4,#0x10a
0c3c00  addc r5,#0x0
0c3c02  exts r5, #0x1
0c3c04  mov r4,[r4]
0c3c06  mov 0xd6c2,r4
0c3c0a  mov r5,r12
0c3c0c  mov r10,r13
0c3c0e  add r5,#0x10c
0c3c12  addc r10,#0x0
0c3c14  exts r10, #0x1
0c3c16  mov r5,[r5]
0c3c18  mov 0xd6c4,r5
0c3c1c  mov r10,r12
0c3c1e  mov r11,r13
0c3c20  add r10,#0x10e
0c3c24  addc r11,#0x0
0c3c26  exts r11, #0x1
0c3c28  movb RL1,[r10]
0c3c2a  movb 0xca7b,RL1
0c3c2e  add r12,#0x110
0c3c32  addc r13,#0x0
0c3c34  exts r13, #0x1
0c3c36  mov r12,[r12]
0c3c38  mov 0xd6c6,r12
0c3c3c  rets
0c3c3e  LAB_0c3c3e: mov 0xd6c6,0xff1c
0c3c42  movb 0xca7b,0xff1c
0c3c46  mov 0xd6c4,0xff1c
0c3c4a  mov 0xd6c2,0xff1c
0c3c4e  movb 0xca7a,0xff1c
0c3c52  mov 0xd6c0,0xff1c
0c3c56  mov 0xd6be,0xff1c
0c3c5a  movb 0xca79,0xff1c
0c3c5e  mov 0xd6bc,0xff1c
0c3c62  rets
*/
