// evap_sm_flags_clr @ 0aa3aa  (6 bytes)

/* Clears EVAP SM transition/ramp bits 0xFD2A.9 and 0xFD2A.10 */

void evap_sm_flags_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_evap_flags_fd2a;
  v_evap_flags_fd2a = uVar1 & 0xfdff;
  uVar1 = v_evap_flags_fd2a;
  v_evap_flags_fd2a = uVar1 & 0xfbff;
  return;
}


/* ---- disassembly ----
0aa3aa  bclr 0xfd2a.0x9
0aa3ac  bclr 0xfd2a.0xa
0aa3ae  rets
*/
