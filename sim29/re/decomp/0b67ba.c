// imm_reverify_timer_arm @ 0b67ba  (40 bytes)

/* Arm running-engine PATS re-verify countdown 0xD7FD = 0xF196A (0xD7F8.2) when not in bypass state
   5 */

void imm_reverify_timer_arm(void)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = DAT_00d7fd;
  if (cVar1 == '\0') {
    DAT_00d7fd = DAT_0f196a;
  }
  cVar1 = v_imm_state;
  if (cVar1 != '\x05') {
    bVar2 = DAT_00d7f7;
    DAT_00d7f7 = bVar2 & 0xfe;
    bVar2 = DAT_00d7f8;
    DAT_00d7f8 = bVar2 | 4;
  }
  return;
}


/* ---- disassembly ----
0b67ba  movb RL4,0xd7fd
0b67be  cmpb RL4,#0x0
0b67c0  jmpr cc_NE,0x0b67ca
0b67c2  movb RL5,0x196a
0b67c6  movb 0xd7fd,RL5
0b67ca  LAB_0b67ca: movb RL4,0xd7f4
0b67ce  cmpb RL4,#0x5
0b67d0  jmpr cc_EQ,0x0b67e0
0b67d2  movb RL5,#0xfe
0b67d6  andb 0xd7f7,RL5
0b67da  movb RL3,#0x4
0b67dc  orb 0xd7f8,RL3
0b67e0  LAB_0b67e0: rets
*/
