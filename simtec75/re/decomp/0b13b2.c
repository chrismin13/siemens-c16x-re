// imm_lockout_start @ 0b13b2  (72 bytes)

/* immobiliser: at every ECU start: blocks Car Pass checks for the time in table 0x90C0C (15 s with
   8 or more attempts left, up to 38,400 s with none; imm_lockout_timer_cb adds a second round) */

void imm_lockout_start(void)

{
  DAT_00f676 = *(undefined2 *)((uint3)((v_imm_attempts & 0xf) << 1) + 0x90c0c);
  DAT_00fd34 = DAT_00fd34 | 0x8000;
  if (DAT_003d00 != -1) {
    DAT_00cc9d = DAT_00cc9d | 4;
  }
  DAT_00ccf2 = DAT_00ccf2 | 4;
  DAT_00cc9d = DAT_00cc9d & 0xd | v_imm_attempts << 4;
  return;
}


/* ---- disassembly ----
0b13b2  movb RL1,0xcca0
0b13b6  and r1,#0xf
0b13ba  shl r1,#0x1
0b13bc  mov r12,[r1+#0x8c0c]
0b13c0  mov 0xf676,r12
0b13c4  bset 0xfd34.0xf
0b13c6  extp 0x0, #0x1
0b13ca  movb RL1,0x3d00
0b13ce  cmpb RL1,#0xff
0b13d2  jmpr cc_EQ,0x0b13da
0b13d4  movb RL2,#0x4
0b13d6  orb 0xcc9d,RL2
0b13da  LAB_0b13da: mov r12,#0x4
0b13dc  or 0xccf2,r12
0b13e0  movb RL1,#0xf
0b13e2  andb 0xcc9d,RL1
0b13e6  movbz r2,0xcca0
0b13ea  shl r2,#0x4
0b13ec  orb 0xcc9d,RL2
0b13f0  movb RL2,#0xfd
0b13f4  andb 0xcc9d,RL2
0b13f8  rets
*/
