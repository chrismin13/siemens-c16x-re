// nvm_prog_counter_read @ 0b8352  (98 bytes)

/* at ECU start: loads the counter 0xC8A1 from the learned-values block (+0xD0, checked against its
   complement; 255 if missing) if the ECU is not yet secured (boot byte 0x3D00 = 0xFF), else sets it
   to 0 */

void nvm_prog_counter_read(void)

{
  ushort uVar1;
  ushort uVar2;
  
  if (DAT_003d00 != -1) {
    v_prog_counter = 0;
    return;
  }
  if ((v_nvm_flags & 0x10) != 0) {
    uVar1 = v_nvm_blk_base;
    uVar2 = v_nvm_blk_base_hi;
    if ((v_nvm_flags & 0x40) != 0) {
      uVar1 = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
      uVar2 = v_nvm_slot_page >> 2;
    }
    v_prog_counter = *(byte *)((uint3)(uVar1 + 0xd0) + (uint3)(uVar2 + (0xff2f < uVar1)) * 0x10000);
    if (*(byte *)((uint3)(uVar1 + 0xd1) + (uint3)(uVar2 + (0xff2e < uVar1)) * 0x10000) ==
        (byte)~v_prog_counter) {
      return;
    }
  }
  v_prog_counter = 0xff;
  return;
}


/* ---- disassembly ----
0b8352  extp 0x0, #0x1
0b8356  movb RL1,0x3d00
0b835a  cmpb RL1,#0xff
0b835e  jmpr cc_NE,0x0b83ae
0b8360  jnb 0xfd84.0x4,0x0b83a8
0b8364  jnb 0xfd84.0x6,0x0b837a
0b8368  mov r12,0xf68e
0b836c  mov r13,0xf690
0b8370  mov r14,r13
0b8372  shl r14,#0xe
0b8374  or r12,r14
0b8376  shr r13,#0x2
0b8378  jmpr cc_UC,0x0b8382
0b837a  LAB_0b837a: mov r12,0xe76e
0b837e  mov r13,0xe770
0b8382  LAB_0b8382: mov r14,r12
0b8384  mov r15,r13
0b8386  add r14,#0xd0
0b838a  addc r15,#0x0
0b838c  exts r15, #0x1
0b838e  movb RL1,[r14]
0b8390  add r12,#0xd1
0b8394  addc r13,#0x0
0b8396  exts r13, #0x1
0b8398  movb RL2,[r12]
0b839a  movb RL3,RL1
0b839c  cplb RL3
0b839e  cmpb RL2,RL3
0b83a0  jmpr cc_NE,0x0b83a8
0b83a2  movb 0xc8a1,RL1
0b83a6  rets
0b83a8  LAB_0b83a8: movb 0xc8a1,0xff1e
0b83ac  rets
0b83ae  LAB_0b83ae: movb 0xc8a1,0xff1c
0b83b2  rets
*/
