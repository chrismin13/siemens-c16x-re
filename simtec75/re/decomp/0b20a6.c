// imm_lockout_timer_cb @ 0b20a6  (64 bytes)

/* immobiliser: end of the Car Pass waiting time (1 s timer 0xF676): the first time it loads the
   same time again, the second time it allows code checks again */

void imm_lockout_timer_cb(void)

{
  byte bVar1;
  
  bVar1 = v_imm_attempts;
  if ((DAT_00fd34 & 0x8000) == 0) {
    v_imm_attempts = v_imm_attempts & 0xf;
    DAT_00ccf2 = DAT_00ccf2 & 0xfffb;
    DAT_00cc9d = DAT_00cc9d & 0xb | bVar1 << 4;
    return;
  }
  DAT_00f676 = *(undefined2 *)((uint3)((v_imm_attempts & 0xf) << 1) + 0x90c0c);
  DAT_00fd34 = DAT_00fd34 & 0x7fff;
  return;
}


/* ---- disassembly ----
0b20a6  jnb 0xfd34.0xf,0x0b20c0
0b20aa  movb RL1,0xcca0
0b20ae  and r1,#0xf
0b20b2  shl r1,#0x1
0b20b4  mov r12,[r1+#0x8c0c]
0b20b8  mov 0xf676,r12
0b20bc  bclr 0xfd34.0xf
0b20be  rets
0b20c0  LAB_0b20c0: movb RL1,#0xf
0b20c2  andb 0xcca0,RL1
0b20c6  mov r12,#0xfffb
0b20ca  and 0xccf2,r12
0b20ce  andb 0xcc9d,RL1
0b20d2  movbz r2,0xcca0
0b20d6  shl r2,#0x4
0b20d8  orb 0xcc9d,RL2
0b20dc  movb RL2,#0xfb
0b20e0  andb 0xcc9d,RL2
0b20e4  rets
*/
