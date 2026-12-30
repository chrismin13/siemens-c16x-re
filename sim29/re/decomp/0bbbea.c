// cam_diag_init @ 0bbbea  (16 bytes)

/* Power-on init: inhibits cam tracking diagnostics (0xCC66=1, 0xCD7C=1) and sets 0xFD42.3 (S75 twin
   0bf1fc) */

void cam_diag_init(void)

{
  ushort uVar1;
  
  DAT_00cc66 = 1;
  DAT_00cd7c = 1;
  uVar1 = v_cam_flags_b;
  v_cam_flags_b = uVar1 | 8;
  return;
}


/* ---- disassembly ----
0bbbea  movb RL4,#0x1
0bbbec  movb 0xcc66,RL4
0bbbf0  movb RL5,#0x1
0bbbf2  movb 0xcd7c,RL5
0bbbf6  bset 0xfd42.0x3
0bbbf8  rets
*/
