// nvm_load_brake_ref @ 0de52c  (42 bytes)

/* restore the brake-decel reference 0xD110 from adaptive +0x558 (0x0de544) only when a valid
   same-id block exists (0xFD84.4 and not 0xFD84.6); else 0xD702. From nvm_app_restore_all (0dcc36).
   Paired with drv_brake_decel_eval (0afb92) */

void nvm_load_brake_ref(void)

{
  if (((v_nvm_flags & 0x10) != 0) && ((v_nvm_flags & 0x40) == 0)) {
    v_booster_p_event = *(undefined2 *)(v_nvm_blk_base + 0x558);
    return;
  }
  v_booster_p_event = v_air_p_man;
  return;
}


/* ---- disassembly ----
0de52c  jnb 0xfd84.0x4,0x0de54c
0de530  jb 0xfd84.0x6,0x0de54c
0de534  mov r12,0xe76e
0de538  mov r13,0xe770
0de53c  add r12,#0x558
0de540  addc r13,#0x0
0de542  exts r13, #0x1
0de544  mov r12,[r12]
0de546  mov 0xd110,r12
0de54a  rets
0de54c  LAB_0de54c: mov r12,0xd702
0de550  mov 0xd110,r12
0de554  rets
*/
