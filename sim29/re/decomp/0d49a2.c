// fuel_warmup_stall_clr @ 0d49a2  (14 bytes)

/* Engine-stall hook (0ddcb2): clears warmup active/done flags 0xFD76.15 & 0xFD78.0 and resets
   0xD2C8 = 0x4000 */

void fuel_warmup_stall_clr(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 & 0x7fff;
  uVar1 = DAT_00fd78;
  DAT_00fd78 = uVar1 & 0xfffe;
  v_fuel_warmup_fac = 0x4000;
  return;
}


/* ---- disassembly ----
0d49a2  bclr 0xfd76.0xf
0d49a4  bclr 0xfd78.0x0
0d49a6  mov r4,#0x4000
0d49aa  mov 0xd2c8,r4
0d49ae  rets
*/
