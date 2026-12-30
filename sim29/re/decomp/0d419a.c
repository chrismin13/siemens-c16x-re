// fuel_hotsoak_stall_flag @ 0d419a  (4 bytes)

/* Engine-stall hook (0ddcb2): latches engine-ran flag 0xFD76.9 for hot-soak detection */

void fuel_hotsoak_stall_flag(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 | 0x200;
  return;
}


/* ---- disassembly ----
0d419a  bset 0xfd76.0x9
0d419c  rets
*/
