// cool_thst_htr_boot_init @ 0ab916  (28 bytes)

/* Boot init: initializes thermostat controller state 0xE107/08=0x40 and filtered ECT
   0xCA5C=v_ect<<8 */

void cool_thst_htr_boot_init(void)

{
  byte bVar1;
  
  DAT_00e107 = 0x40;
  DAT_00e108 = 0x40;
  bVar1 = v_ect;
  v_cool_thst_ect_filt = (ushort)bVar1 << 8;
  return;
}


/* ---- disassembly ----
0ab916  movb RL4,#0x40
0ab91a  movb 0xe107,RL4
0ab91e  movb RL5,#0x40
0ab922  movb 0xe108,RL5
0ab926  movbz r4,0xe30e
0ab92a  shl r4,#0x8
0ab92c  mov 0xca5c,r4
0ab930  rets
*/
