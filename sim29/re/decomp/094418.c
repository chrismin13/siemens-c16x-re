// mon_reaction_init @ 094418  (62 bytes)

/* clears L2 reaction bits 0xFD34.9/.10/.11/.12 and 0xFD9A.8 (~0xFDEE.2-.6) (S75 0a5002) */

void mon_reaction_init(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_reaction_flags;
  v_mon_reaction_flags = uVar1 & 0xfdff;
  uVar1 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar1 | 4;
  uVar1 = v_mon_reaction_flags;
  if ((uVar1 & 0x200) != 0) {
    uVar1 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar1 | 0x80;
    uVar1 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar1 & 0xbfff;
  }
  uVar1 = v_mon_reaction_flags;
  v_mon_reaction_flags = uVar1 & 0xfbff;
  uVar1 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar1 | 0x10;
  uVar1 = v_mon_reaction_flags;
  if ((uVar1 & 0x400) != 0) {
    uVar1 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar1 | 0x80;
    uVar1 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar1 & 0xbfff;
  }
  uVar1 = v_mon_reaction_flags;
  v_mon_reaction_flags = uVar1 & 0xf7ff;
  uVar1 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar1 | 0x20;
  uVar1 = v_mon_reaction_flags;
  if ((uVar1 & 0x800) != 0) {
    uVar1 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar1 | 0x80;
    uVar1 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar1 & 0xbfff;
  }
  uVar1 = v_mon_wdm_flags;
  v_mon_wdm_flags = uVar1 & 0xfeff;
  uVar1 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar1 | 8;
  uVar1 = v_mon_wdm_flags;
  if ((uVar1 & 0x100) != 0) {
    uVar1 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar1 | 0x80;
    uVar1 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar1 & 0xbfff;
  }
  uVar1 = v_mon_reaction_flags;
  v_mon_reaction_flags = uVar1 & 0xefff;
  uVar1 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar1 | 0x40;
  uVar1 = v_mon_reaction_flags;
  if ((uVar1 & 0x1000) != 0) {
    uVar1 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar1 | 0x80;
    uVar1 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar1 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
094418  bclr 0xfd34.0x9
09441a  bset 0xfdee.0x2
09441c  jnb 0xfd34.0x9,0x094424
094420  bset 0xfd9a.0x7
094422  bclr 0xfdf0.0xe
094424  LAB_094424: bclr 0xfd34.0xa
094426  bset 0xfdee.0x4
094428  jnb 0xfd34.0xa,0x094430
09442c  bset 0xfd9a.0x7
09442e  bclr 0xfdf0.0xe
094430  LAB_094430: bclr 0xfd34.0xb
094432  bset 0xfdee.0x5
094434  jnb 0xfd34.0xb,0x09443c
094438  bset 0xfd9a.0x7
09443a  bclr 0xfdf0.0xe
09443c  LAB_09443c: bclr 0xfd9a.0x8
09443e  bset 0xfdee.0x3
094440  jnb 0xfd9a.0x8,0x094448
094444  bset 0xfd9a.0x7
094446  bclr 0xfdf0.0xe
094448  LAB_094448: bclr 0xfd34.0xc
09444a  bset 0xfdee.0x6
09444c  jnb 0xfd34.0xc,0x094454
094450  bset 0xfd9a.0x7
094452  bclr 0xfdf0.0xe
094454  LAB_094454: rets
*/
