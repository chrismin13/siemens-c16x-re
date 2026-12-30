// io_cc28_app1_stop @ 0e82ea  (6 bytes)

/* Disable CC28 APP1 pedal PWM capture interrupt (clears ESFR CC28IC.IE at 0xF178.6) */

void io_cc28_app1_stop(void)

{
  ushort uVar1;
  
  uVar1 = CC0IC;
  CC0IC = uVar1 & 0xffbf;
  return;
}


/* ---- disassembly ----
0e82ea  extr #0x1
0e82ec  bclr 0xff78.0x6
0e82ee  rets
*/
