// can2_nm_go_offline @ 09c2fa  (44 bytes)

/* CAN2 network manager goes offline: driver request 0x1E, mode "n" to the upper layers, counts the
   event in 0xCC55 (max 255) if it was online, state 0 */

void can2_nm_go_offline(void)

{
  DAT_00fb6c = 0x1e;
  can2_il_request(0xfb6c);
  can2_mode_broadcast(0x6e);
  if ((DAT_00fd92 & 0x400) != 0) {
    lib_inc_sat_u8(0xcc55);
    DAT_00fd92 = DAT_00fd92 & 0xfbff;
  }
  v_can2_nm_state = 0;
  return;
}


/* ---- disassembly ----
09c2fa  movb RL1,#0x1e
09c2fe  movb 0xfb6c,RL1
09c302  mov r12,#0xfb6c
09c306  calls 0x09b774
09c30a  mov r12,#0x6e
09c30e  calls 0x09c288
09c312  jnb 0xfd92.0xa,0x09c320
09c316  mov r12,#0xcc55
09c31a  calls 0x09c326
09c31e  bclr 0xfd92.0xa
09c320  LAB_09c320: mov 0xfb74,0xff1c
09c324  rets
*/
