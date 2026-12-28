// ign_trap69_reset @ 0a1668  (30 bytes)

/* TRAP #0x69 (ignition bank): 0xCD2A..0xCD2D = 0x14 (all coil state machines idle); sync loss
   (names swapped 2026-12-19, see notes/19_inj_ign_outputs.md) */

void ign_trap69_reset(void)

{
  v_ign_state = 0x14;
  DAT_00cd2b = 0x14;
  DAT_00cd2c = 0x14;
  DAT_00cd2d = 0x14;
  return;
}


/* ---- disassembly ----
0a1668  scxt 0xfe10,#0xf304
0a166c  nop
0a166e  movb RL0,#0x14
0a1672  movb 0xcd2a,RL0
0a1676  movb 0xcd2b,RL0
0a167a  movb 0xcd2c,RL0
0a167e  movb 0xcd2d,RL0
0a1682  pop 0xfe10
0a1684  reti
*/
