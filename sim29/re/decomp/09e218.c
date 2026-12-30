// alt_lamp_freeze_clr @ 09e218  (16 bytes)

/* NVRAM freeze-clear hook (0ddee4): sets charge-warning lamp flag 0xFDFE.2=1 & redundant check
   bytes 0xE7A4=2, 0xE7A5=3 */

void alt_lamp_freeze_clr(void)

{
  ushort uVar1;
  
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 | 4;
  v_alt_lamp_chk1 = 2;
  v_alt_lamp_chk2 = 3;
  return;
}


/* ---- disassembly ----
09e218  bset 0xfdfe.0x2
09e21a  movb RL4,#0x2
09e21c  movb 0xe7a4,RL4
09e220  movb RL5,#0x3
09e222  movb 0xe7a5,RL5
09e226  rets
*/
