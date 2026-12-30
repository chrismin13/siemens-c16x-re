// io_starter_stall_hook @ 0d23f0  (6 bytes)

/* Engine-stall hook (0ddcb2): sets 0xFD70.15 (stalled) and clears 0xFD70.14 (crank req) */

void io_starter_stall_hook(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd70;
  DAT_00fd70 = uVar1 | 0x8000;
  uVar1 = DAT_00fd70;
  DAT_00fd70 = uVar1 & 0xbfff;
  return;
}


/* ---- disassembly ----
0d23f0  bset 0xfd70.0xf
0d23f2  bclr 0xfd70.0xe
0d23f4  rets
*/
