// diag_3b_did41 @ 0b82d2  (72 bytes)

/* Tester write $3B 41 = the real 'reset learned values'. Takes a 32-bit mask (E776/E778, FD48.5);
   each set bit puts one learned group back to its default and the memory block is rewritten at once
   (dispatcher 0b80c2). Bits: 0 knock, 2 fuel trims, 5 cam reference, 7 throttle stops, 8 idle, 14
   fault memory, 15 oil life; second word: 10 cam adaptation, 11 start adaptation. Engine stopped,
   no security access needed */

void diag_3b_did41(void)

{
  ushort uVar1;
  ushort uVar2;
  
  DAT_00fd48 = DAT_00fd48 | 0x20;
  uVar2 = v_diag_req_ptr + 2;
  v_nvm_reset_mask_a =
       CONCAT11(*(undefined1 *)((uint3)(v_diag_req_ptr + 1 & 0x3fff) + 0x70000),
                *(undefined1 *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000));
  uVar1 = v_diag_req_ptr + 3;
  v_diag_req_ptr = v_diag_req_ptr + 4;
  v_nvm_reset_mask_b =
       CONCAT11(*(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000),
                *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000));
  return;
}


/* ---- disassembly ----
0b82d2  bset 0xfd48.0x5
0b82d4  mov r12,0xf422
0b82d8  movb RL1,[r12+]
0b82da  mov 0xf422,r12
0b82de  movbz r13,RL1
0b82e0  mov 0xe776,r13
0b82e4  mov r14,0xf422
0b82e8  movb RL1,[r14+]
0b82ea  mov 0xf422,r14
0b82ee  movbz r12,RL1
0b82f0  shl r12,#0x8
0b82f2  or 0xe776,r12
0b82f6  mov r12,0xf422
0b82fa  movb RL1,[r12+]
0b82fc  mov 0xf422,r12
0b8300  movbz r13,RL1
0b8302  mov 0xe778,r13
0b8306  mov r14,0xf422
0b830a  movb RL1,[r14+]
0b830c  mov 0xf422,r14
0b8310  movbz r12,RL1
0b8312  shl r12,#0x8
0b8314  or 0xe778,r12
0b8318  rets
*/
