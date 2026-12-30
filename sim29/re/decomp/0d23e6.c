// io_starter_wakeup_init @ 0d23e6  (10 bytes)

/* KL15-on init (0ddb62): resets starter SM 0xE2FF=0 if engine stopped (0xFD30.8) */

void io_starter_wakeup_init(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x100) != 0) {
    v_starter_state = 0;
  }
  return;
}


/* ---- disassembly ----
0d23e6  jnb 0xfd30.0x8,0x0d23ee
0d23ea  movb 0xe2ff,0xff1c
0d23ee  LAB_0d23ee: rets
*/
