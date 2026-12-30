// fuel_afterstart_stall_clr @ 0d3b7a  (10 bytes)

/* Engine-stall hook (0ddcb2): clears after-start enrichment flags 0xFD74.11/.12 and zeroes 0xD29A
    */

void fuel_afterstart_stall_clr(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd74;
  DAT_00fd74 = uVar1 & 0xf7ff;
  uVar1 = DAT_00fd74;
  DAT_00fd74 = uVar1 & 0xefff;
  DAT_00d29a = 0;
  return;
}


/* ---- disassembly ----
0d3b7a  bclr 0xfd74.0xb
0d3b7c  bclr 0xfd74.0xc
0d3b7e  mov 0xd29a,0xff1c
0d3b82  rets
*/
