// nvm_c8b5_read @ 0b86a8  (76 bytes)

/* at ECU start: loads the spare byte 0xC8B5 from the learned-values block (+0x112, checked against
   its complement), else 0. Nothing in the program uses the value */

void nvm_c8b5_read(void)

{
  ushort uVar1;
  ushort uVar2;
  
  if ((v_nvm_flags & 0x10) != 0) {
    uVar1 = v_nvm_blk_base;
    uVar2 = v_nvm_blk_base_hi;
    if ((v_nvm_flags & 0x40) != 0) {
      uVar1 = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
      uVar2 = v_nvm_slot_page >> 2;
    }
    v_nvm_c8b5 = *(byte *)((uint3)(uVar1 + 0x112) + (uint3)(uVar2 + (0xfeed < uVar1)) * 0x10000);
    if ((byte)~*(byte *)((uint3)(uVar1 + 0x113) + (uint3)(uVar2 + (0xfeec < uVar1)) * 0x10000) ==
        v_nvm_c8b5) {
      return;
    }
  }
  v_nvm_c8b5 = 0;
  return;
}


/* ---- disassembly ----
0b86a8  jnb 0xfd84.0x4,0x0b86ee
0b86ac  jnb 0xfd84.0x6,0x0b86c2
0b86b0  mov r12,0xf68e
0b86b4  mov r13,0xf690
0b86b8  mov r14,r13
0b86ba  shl r14,#0xe
0b86bc  or r12,r14
0b86be  shr r13,#0x2
0b86c0  jmpr cc_UC,0x0b86ca
0b86c2  LAB_0b86c2: mov r12,0xe76e
0b86c6  mov r13,0xe770
0b86ca  LAB_0b86ca: mov r14,r12
0b86cc  mov r15,r13
0b86ce  add r14,#0x112
0b86d2  addc r15,#0x0
0b86d4  exts r15, #0x1
0b86d6  movb RL1,[r14]
0b86d8  movb 0xc8b5,RL1
0b86dc  add r12,#0x113
0b86e0  addc r13,#0x0
0b86e2  exts r13, #0x1
0b86e4  movb RL2,[r12]
0b86e6  cplb RL2
0b86e8  cmpb RL2,0xc8b5
0b86ec  jmpr cc_EQ,0x0b86f2
0b86ee  LAB_0b86ee: movb 0xc8b5,0xff1c
0b86f2  LAB_0b86f2: rets
*/
