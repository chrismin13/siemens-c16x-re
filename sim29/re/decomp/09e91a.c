// alt_temp_kl15_init @ 09e91a  (16 bytes)

/* KL15-on init (0ddb62) for ambient/battery thermal model: resets 1 s tick counters 0xE032/0xE033,
   clears 0xFD1A.11/.12/.14, refreshes validated ambient temp 0xE02F via 09eeae */

void alt_temp_kl15_init(void)

{
  ushort uVar1;
  
  uVar1 = v_alt_ctrl_flags;
  v_alt_ctrl_flags = uVar1 & 0xefff;
  DAT_00e032 = 0;
  DAT_00e033 = 0;
  amb_temp_u16_to_u8();
  return;
}


/* ---- disassembly ----
09e91a  bclr 0xfd1a.0xc
09e91c  movb 0xe032,0xff1c
09e920  movb 0xe033,0xff1c
09e924  calls 0x09eeae
09e928  rets
*/
