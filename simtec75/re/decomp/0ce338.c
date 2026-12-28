// sys_starter_boot_init @ 0ce338  (36 bytes)

/* boot starter check: clears v_starter_aux_cnt; if reset during cranking latches P7.7/0xFDE8.15 and
   0xFD66.5 for c_starter_boot_hold (0x702F7 = 100) */

void sys_starter_boot_init(void)

{
  ushort uVar1;
  
  v_starter_aux_cnt = 0;
  uVar1 = (PSW & 8) >> 3 ^ 1;
  PSW = PSW & 0xffbf | uVar1 << 6;
  if (uVar1 != 0) {
    v_out_cmd_flags = v_out_cmd_flags | 0x8000;
    P7 = P7 | 0x80;
    v_ped_start_cat_flags = v_ped_start_cat_flags | 0x20;
    v_starter_boot_tmr = c_starter_boot_hold;
  }
  return;
}


/* ---- disassembly ----
0ce338  movb 0xcb3e,0xff1c
0ce33c  mov r12,#0x0
0ce33e  bmov r12.0x0,0xffcc.0x7
0ce342  xor r12,#0x1
0ce344  bmovn 0xff10.0x6,0xff10.0x3
0ce348  jnb 0xff10.0x6,0x0ce35a
0ce34c  bset 0xfde8.0xf
0ce34e  bset 0xffd0.0x7
0ce350  bset 0xfd66.0x5
0ce352  movb RL1,0x2f7
0ce356  movb 0xcb42,RL1
0ce35a  LAB_0ce35a: rets
*/
