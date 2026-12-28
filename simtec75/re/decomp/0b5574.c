// cool_thst_init @ 0b5574  (40 bytes)

/* thermostat init: sets C7FD/C7FE=0x40, coolant filter 0xD1CC=ECT<<8, start delay 0xC7FC=70306,
   duty 0xD1C0=7057e */

void cool_thst_init(void)

{
  v_thst_target_load = 0x40;
  DAT_00c7fe = 0x40;
  v_coolant_f = (ushort)v_ect << 8;
  DAT_00c7fc = c_thst_start_delay;
  v_thst_duty = c_thst_duty_init;
  return;
}


/* ---- disassembly ----
0b5574  movb RL1,#0x40
0b5578  movb 0xc7fd,RL1
0b557c  movb 0xc7fe,RL1
0b5580  movbz r12,0xcb55
0b5584  shl r12,#0x8
0b5586  mov 0xd1cc,r12
0b558a  movb RL2,0x306
0b558e  movb 0xc7fc,RL2
0b5592  mov r13,0x57e
0b5596  mov 0xd1c0,r13
0b559a  rets
*/
