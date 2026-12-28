// nvm_blk_find @ 0e047e  (150 bytes)

/* scan both sectors (0e08fa), pick newest CRC-valid slot -> 0xF68E/0xF690 (data start); 0xFD84.4
   found, .5 newest written slot was not valid (fell back), .6 id differs from R13:R12 (10 bytes) */

void nvm_blk_find(ushort param_1,ushort param_2)

{
  uint3 uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  
  v_nvm_flags = v_nvm_flags & 0xfe0f;
  v_nvm_slot_ptr = 0;
  v_nvm_slot_page = 0;
  v_nvm_wr_counter = 0;
  DAT_00f680 = 0;
  v_nvm_valid_counter = 0;
  DAT_00f684 = 0;
  nvm_scan_both();
  sVar2 = v_nvm_slot_ptr;
  uVar3 = v_nvm_flags;
  if ((v_nvm_flags & 0x100) != 0) {
    if (DAT_00f684 - DAT_00f680 != (ushort)(v_nvm_valid_counter < v_nvm_wr_counter) ||
        v_nvm_valid_counter != v_nvm_wr_counter) {
      v_nvm_flags = v_nvm_flags | 0x20;
    }
    uVar4 = 0;
    do {
      uVar1 = (uint3)param_1;
      param_1 = param_1 + 1;
      sVar2 = v_nvm_slot_ptr + 0x10;
      if (*(char *)(uVar1 + (uint3)param_2 * 0x4000) !=
          *(char *)((uint3)(v_nvm_slot_ptr + 4 + uVar4) + (uint3)v_nvm_slot_page * 0x4000)) {
        uVar3 = v_nvm_flags | 0x50;
        break;
      }
      uVar4 = uVar4 + 1;
      uVar3 = v_nvm_flags | 0x10;
    } while (uVar4 < 10);
  }
  v_nvm_flags = uVar3;
  v_nvm_slot_ptr = sVar2;
  v_nvm_flags = v_nvm_flags & 0xf8ff;
  v_flash_unlock_keys = 0;
  DAT_00f3b7 = 0;
  DAT_00f3b8 = 0;
  DAT_00f3b9 = 0;
  return;
}


/* ---- disassembly ----
0e047e  bclr 0xfd84.0x4
0e0480  bclr 0xfd84.0x5
0e0482  bclr 0xfd84.0x6
0e0484  bclr 0xfd84.0x7
0e0486  bclr 0xfd84.0x8
0e0488  mov r14,#0x0
0e048a  mov r15,#0x0
0e048c  mov 0xf68e,r14
0e0490  mov 0xf690,r15
0e0494  mov 0xf67e,0xff1c
0e0498  mov 0xf680,0xff1c
0e049c  mov 0xf682,0xff1c
0e04a0  mov 0xf684,0xff1c
0e04a4  mov [-r0],r12
0e04a6  mov [-r0],r13
0e04a8  calls 0x0e08fa
0e04ac  mov r13,[r0+]
0e04ae  mov r12,[r0+]
0e04b0  jnb 0xfd84.0x8,0x0e04fc
0e04b4  mov r15,0xf68e
0e04b8  mov r1,0xf690
0e04bc  mov r14,0xf682
0e04c0  mov r2,0xf684
0e04c4  sub r14,0xf67e
0e04c8  subc r2,0xf680
0e04cc  jmpr cc_EQ,0x0e04d0
0e04ce  bset 0xfd84.0x5
0e04d0  LAB_0e04d0: mov r14,#0x10
0e04d4  add 0xf68e,r14
0e04d8  bset 0xfd84.0x4
0e04da  mov r14,#0x0
0e04dc  LAB_0e04dc: extp r13, #0x1
0e04de  movb RL2,[r12+]
0e04e0  mov r3,r15
0e04e2  mov r4,r1
0e04e4  add r3,#0x4
0e04e6  add r3,r14
0e04e8  extp r4, #0x1
0e04ea  movb RL3,[r3]
0e04ec  cmpb RL2,RL3
0e04ee  jmpr cc_NE,0x0e04fa
0e04f0  add r14,#0x1
0e04f2  cmp r14,#0xa
0e04f6  jmpr cc_C,0x0e04dc
0e04f8  jmpr cc_UC,0x0e04fc
0e04fa  LAB_0e04fa: bset 0xfd84.0x6
0e04fc  LAB_0e04fc: bclr 0xfd84.0x8
0e04fe  bclr 0xfd84.0x9
0e0500  bclr 0xfd84.0xa
0e0502  movb 0xf3b6,0xff1c
0e0506  movb 0xf3b7,0xff1c
0e050a  movb 0xf3b8,0xff1c
0e050e  movb 0xf3b9,0xff1c
0e0512  rets
*/
