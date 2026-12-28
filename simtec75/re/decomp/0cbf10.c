// sys_ols_init @ 0cbf10  (18 bytes)

/* called by sys_app_init: zeroes 0xE418 and sets oil-life remaining 0xCB21 = 0xFF */

void sys_ols_init(void)

{
  if ((DAT_00fd74 & 0x4000) != 0) {
    v_ols_life_pct = 0xff;
    DAT_00e418 = 0x3ff;
  }
  return;
}


/* ---- disassembly ----
0cbf10  jnb 0xfd74.0xe,0x0cbf20
0cbf14  movb 0xcb21,0xff1e
0cbf18  mov r12,#0x3ff
0cbf1c  mov 0xe418,r12
0cbf20  LAB_0cbf20: rets
*/
