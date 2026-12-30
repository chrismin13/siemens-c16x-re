// ac_pulse_flag_clear @ 09cbbc  (16 bytes)

/* Clears triplicated A/C cold-start break-in pulse done flag 0xFDFE.1=0 with check bytes 0xE7A2=1,
   0xE7A3=2 (called by 0ddee4) */

void ac_pulse_flag_clear(void)

{
  ushort uVar1;
  
  uVar1 = v_imm_sec_flags;
  v_imm_sec_flags = uVar1 & 0xfffd;
  DAT_00e7a2 = 1;
  DAT_00e7a3 = 2;
  return;
}


/* ---- disassembly ----
09cbbc  bclr 0xfdfe.0x1
09cbbe  movb RL4,#0x1
09cbc0  movb 0xe7a2,RL4
09cbc4  movb RL5,#0x2
09cbc6  movb 0xe7a3,RL5
09cbca  rets
*/
