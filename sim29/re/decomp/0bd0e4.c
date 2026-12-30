// cam_nvm_adapt_clear @ 0bd0e4  (78 bytes)

/* Master VVT NVM adaptive-reset hook (0dde54): clears hold-duty tables, learned park angles & diag
   counters (S75 twin 0c0b46) */

void cam_nvm_adapt_clear(void)

{
  char cVar1;
  
  cVar1 = v_cam_in_struct;
  if (cVar1 == '\0') {
    v_cam_param_ptr = 0xcc6c;
    v_cam_struct_ptr = 0xcb7e;
    cam_hold_adapt_nvm_clear();
    cam_park_nvm_clear(0x6eee);
  }
  cVar1 = v_cam_ex_struct;
  if (cVar1 == '\0') {
    v_cam_param_ptr = 0xcd82;
    v_cam_struct_ptr = 0xcc94;
    cam_hold_adapt_nvm_clear();
    cam_park_nvm_clear(0x6ef2);
  }
  cam_diag_nvm_clear();
  return;
}


/* ---- disassembly ----
0bd0e4  movb RL4,0xcb7e
0bd0e8  cmpb RL4,#0x0
0bd0ea  jmpr cc_NE,0x0bd108
0bd0ec  mov r4,#0xcc6c
0bd0f0  mov 0xcdaa,r4
0bd0f4  mov r5,#0xcb7e
0bd0f8  mov 0xcdac,r5
0bd0fc  calls 0x0b9318
0bd100  mov r12,#0x6eee
0bd104  calls 0x0b989c
0bd108  LAB_0bd108: movb RL4,0xcc94
0bd10c  cmpb RL4,#0x0
0bd10e  jmpr cc_NE,0x0bd12c
0bd110  mov r4,#0xcd82
0bd114  mov 0xcdaa,r4
0bd118  mov r5,#0xcc94
0bd11c  mov 0xcdac,r5
0bd120  calls 0x0b9318
0bd124  mov r12,#0x6ef2
0bd128  calls 0x0b989c
0bd12c  LAB_0bd12c: calls 0x0bb7aa
0bd130  rets
*/
