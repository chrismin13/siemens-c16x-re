// evap_lam_pi_hook @ 0aa5e4  (8 bytes)

/* Called from lam_pi_ctrl_core 0c3360: clears EVAP lambda-settle flag 0xFD2A.1 and counter 0xC9FE
    */

void evap_lam_pi_hook(void)

{
  ushort uVar1;
  
  uVar1 = v_evap_flags_fd2a;
  v_evap_flags_fd2a = uVar1 & 0xfffd;
  DAT_00c9fe = 0;
  return;
}


/* ---- disassembly ----
0aa5e4  bclr 0xfd2a.0x1
0aa5e6  mov 0xc9fe,0xff1c
0aa5ea  rets
*/
