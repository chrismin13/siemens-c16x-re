// sens_psp_boot_init @ 0cff62  (14 bytes)

/* Boot init (0dd90c): latches initial 10-bit power-steering pressure ADC 0xD4F8 & 0x3FF -> 0xE48C
    */

void sens_psp_boot_init(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00d4f8;
  v_psp_adc_10b = uVar1 & 0x3ff;
  return;
}


/* ---- disassembly ----
0cff62  mov r4,0xd4f8
0cff66  and r4,#0x3ff
0cff6a  mov 0xe48c,r4
0cff6e  rets
*/
