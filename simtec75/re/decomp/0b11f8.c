// imm_stop_kl15off_hook @ 0b11f8  (74 bytes)

/* immobiliser: engine stopped with the ignition off: keeps an existing release for another 5 s
   (0xF60C = 500 x 10 ms, 0xCC9E.4), so a quick restart needs no new challenge. CORRECTS
   imm_timeout_cb in 05_0aa.tsv: it is called by the power-state code (0dfa86, 0dfb4c, 0dfc24), not
   by a timer */

void imm_stop_kl15off_hook(void)

{
  if (((DAT_00f60a != 0) && ((DAT_00fd34 & 0x1000) == 0)) && (DAT_00cca3 == -0x5b)) {
    DAT_00cca3 = '\0';
  }
  DAT_00f60a = 0;
  if (((DAT_00f60c == 0) && (DAT_00ccac != '\0')) &&
     (((DAT_00fd34 & 0x1000) != 0 && (DAT_00cc80 != -1)))) {
    DAT_00f60c = 500;
    DAT_00cc9e = DAT_00cc9e | 0x10;
  }
  v_can_flags = v_can_flags & 0xfffd;
  return;
}


/* ---- disassembly ----
0b11f8  mov r12,0xf60a
0b11fc  jmpr cc_EQ,0x0b1210
0b11fe  jb 0xfd34.0xc,0x0b1210
0b1202  movb RL1,0xcca3
0b1206  cmpb RL1,#0xa5
0b120a  jmpr cc_NE,0x0b1210
0b120c  movb 0xcca3,0xff1c
0b1210  LAB_0b1210: mov 0xf60a,0xff1c
0b1214  mov r12,0xf60c
0b1218  jmpr cc_NE,0x0b123e
0b121a  movb RL1,0xccac
0b121e  jmpr cc_EQ,0x0b123e
0b1220  jnb 0xfd34.0xc,0x0b123e
0b1224  movb RL2,0xcc80
0b1228  cmpb RL2,#0xff
0b122c  jmpr cc_EQ,0x0b123e
0b122e  mov r13,#0x1f4
0b1232  mov 0xf60c,r13
0b1236  movb RL3,#0x10
0b123a  orb 0xcc9e,RL3
0b123e  LAB_0b123e: bclr 0xfd36.0x1
0b1240  rets
*/
