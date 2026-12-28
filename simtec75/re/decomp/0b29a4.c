// can_rx_esp_status @ 0b29a4  (44 bytes)

/* ESP status, CAN2 0x383 byte 2 (0xCEEE): bit 4 -> 0xFD3A.1, bit 5 -> 0xFD3A.2 (only once missing
   messages are watched, 0xFD36.13); notes in 0xD152.10 that the message came; ignored while the ABS
   counts as lost (0b29a4). The cruise control cancels when .1 is on and .2 is off (0b3620, 0b3624);
   inferred: .1 = "ESP button and status known" and .2 = "ESP ready", a CAN2 recording with ESP
   switched off and with the brake used would settle it */

void can_rx_esp_status(void)

{
  DAT_00d152 = DAT_00d152 | 0x400;
  if ((v_flt_active_50 & 0x40) == 0) {
    DAT_00fdb2 = (ushort)DAT_00ceee;
    if (((DAT_00ceee & 0x20) == 0) || ((v_can_flags & 0x2000) == 0)) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    v_drv_misc_flags =
         v_drv_misc_flags & 0xfff9 | ((PSW & 0x40) >> 6) << 2 | ((DAT_00fdb2 & 0x10) >> 4) << 1;
  }
  return;
}


/* ---- disassembly ----
0b29a4  mov r12,#0x400
0b29a8  or 0xd152,r12
0b29ac  jb 0xfda8.0x6,0x0b29ce
0b29b0  movbz r12,0xceee
0b29b4  mov 0xfdb2,r12
0b29b8  jnb 0xfdb2.0x5,0x0b29c4
0b29bc  jnb 0xfd36.0xd,0x0b29c4
0b29c0  bset 0xff10.0x6
0b29c2  jmpr cc_UC,0x0b29c6
0b29c4  LAB_0b29c4: bclr 0xff10.0x6
0b29c6  LAB_0b29c6: bmov 0xfd3a.0x2,0xff10.0x6
0b29ca  bmov 0xfd3a.0x1,0xfdb2.0x4
0b29ce  LAB_0b29ce: rets
*/
