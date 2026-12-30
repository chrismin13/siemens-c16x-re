// obd_dc_end_eval @ 0afc48  (24 bytes)

/* Called on boot/KL15/powerdown (0b0392): when stopped (0xFD30.8) & DC active (0xFD36.0), closes
   driving cycle via 0b134c & 0b036a and clears 0xFD36.0..2 */

void obd_dc_end_eval(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  if (((uVar1 & 0x100) != 0) && (uVar1 = v_obd_dc_mil_flags, (uVar1 & 1) != 0)) {
    uVar1 = v_obd_dc_mil_flags;
    v_obd_dc_mil_flags = uVar1 & 0xfffe;
    obd_dc_end_mon_stub();
    obd_dc_end_group();
    uVar1 = v_obd_dc_mil_flags;
    v_obd_dc_mil_flags = uVar1 & 0xfffb;
    uVar1 = v_obd_dc_mil_flags;
    v_obd_dc_mil_flags = uVar1 & 0xfffd;
  }
  return;
}


/* ---- disassembly ----
0afc48  jnb 0xfd30.0x8,0x0afc5e
0afc4c  jnb 0xfd36.0x0,0x0afc5e
0afc50  bclr 0xfd36.0x0
0afc52  calls 0x0b134c
0afc56  calls 0x0b036a
0afc5a  bclr 0xfd36.0x2
0afc5c  bclr 0xfd36.0x1
0afc5e  LAB_0afc5e: rets
*/
