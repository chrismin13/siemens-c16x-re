// cam_nvm_adapt_clear @ 0c0b46  (74 bytes)

/* NVM adaptive-reset hook (from 0de1be): clear cam adaptation tables and diag counters */

void cam_nvm_adapt_clear(void)

{
  if (v_cam_in_struct == '\0') {
    v_cam_param_ptr = 0xd504;
    v_cam_struct_ptr = 0xd40c;
    cam_hold_adapt_init();
    cam_struct_init_b(0x9bb4);
  }
  if (v_cam_ex_struct == '\0') {
    v_cam_param_ptr = 0xd638;
    v_cam_struct_ptr = 0xd540;
    cam_hold_adapt_init();
    cam_struct_init_b(0x9bbc);
  }
  cam_diag_nvm_clear();
  return;
}


/* ---- disassembly ----
0c0b46  movb RL1,0xd40c
0c0b4a  jmpr cc_NE,0x0c0b68
0c0b4c  mov r12,#0xd504
0c0b50  mov 0xd674,r12
0c0b54  mov r13,#0xd40c
0c0b58  mov 0xd676,r13
0c0b5c  calls 0x0aa30a
0c0b60  mov r12,#0x9bb4
0c0b64  calls 0x0bcb4a
0c0b68  LAB_0c0b68: movb RL1,0xd540
0c0b6c  jmpr cc_NE,0x0c0b8a
0c0b6e  mov r12,#0xd638
0c0b72  mov 0xd674,r12
0c0b76  mov r13,#0xd540
0c0b7a  mov 0xd676,r13
0c0b7e  calls 0x0aa30a
0c0b82  mov r12,#0x9bbc
0c0b86  calls 0x0bcb4a
0c0b8a  LAB_0c0b8a: calls 0x0be9c2
0c0b8e  rets
*/
