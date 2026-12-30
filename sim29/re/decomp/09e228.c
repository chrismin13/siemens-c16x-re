// alt_lamp_kl15_init @ 09e228  (16 bytes)

/* KL15-on init (0ddb62): illuminates charge-warning lamp 0xFDFE.2=1 with redundant check bytes
   0xE7A4=2, 0xE7A5=3 */

void alt_lamp_kl15_init(void)

{
  ushort uVar1;
  
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 | 4;
  v_alt_lamp_chk1 = 2;
  v_alt_lamp_chk2 = 3;
  return;
}


/* ---- disassembly ----
09e228  bset 0xfdfe.0x2
09e22a  movb RL4,#0x2
09e22c  movb 0xe7a4,RL4
09e230  movb RL5,#0x3
09e232  movb 0xe7a5,RL5
09e236  rets
*/
