// idle_ctrl_flags_init @ 0b79bc  (6 bytes)

/* Set idle init flag 0xFD3C.11 and clear preseed latch 0xFD3C.12 */

void idle_ctrl_flags_init(void)

{
  ushort uVar1;
  
  uVar1 = v_idle_flags;
  v_idle_flags = uVar1 | 0x800;
  uVar1 = v_idle_flags;
  v_idle_flags = uVar1 & 0xefff;
  return;
}


/* ---- disassembly ----
0b79bc  bset 0xfd3c.0xb
0b79be  bclr 0xfd3c.0xc
0b79c0  rets
*/
