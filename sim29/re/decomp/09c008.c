// misf_cut_mask_clear @ 09c008  (30 bytes)

/* Engine-stop/clear hook (0ddcb2): clears misfire fuel-cut cylinder mask 0xE007, cut count 0xE008,
   overrun timer 0xC896, and recovery counter 0xE00C */

void misf_cut_mask_clear(void)

{
  char cVar1;
  char cVar2;
  ushort uVar3;
  
  v_misf_cut_cyl_mask = 0;
  cVar1 = DAT_00e008;
  cVar2 = DAT_00e00d;
  DAT_00e00d = cVar2 - cVar1;
  DAT_00e008 = 0;
  DAT_00c896 = 0;
  uVar3 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar3 & 0xf7ff;
  DAT_00e00c = 0;
  uVar3 = v_misf_ubatt_flags;
  v_misf_ubatt_flags = uVar3 & 0xefff;
  return;
}


/* ---- disassembly ----
09c008  movb 0xe007,0xff1c
09c00c  movb RL4,0xe008
09c010  subb 0xe00d,RL4
09c014  movb 0xe008,0xff1c
09c018  mov 0xc896,0xff1c
09c01c  bclr 0xfd10.0xb
09c01e  movb 0xe00c,0xff1c
09c022  bclr 0xfd10.0xc
09c024  rets
*/
