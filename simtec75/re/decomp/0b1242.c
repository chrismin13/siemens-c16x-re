// imm_stall_hook @ 0b1242  (50 bytes)

/* immobiliser: engine stalled or cranking stopped with the ignition on: keeps an existing release
   for 5 s as imm_stop_kl15off_hook does, if the engine had really turned (0xFD36.1). CORRECTS
   imm_retry_cb in 05_0aa.tsv: called by the power-state code (0dfbae, 0dfbd8), not by a timer */

void imm_stall_hook(void)

{
  if ((((DAT_00f60c == 0) && (DAT_00ccac != '\0')) && ((DAT_00fd34 & 0x1000) != 0)) &&
     ((DAT_00cc80 != -1 && ((v_can_flags & 2) != 0)))) {
    DAT_00f60c = 500;
    DAT_00cc9e = DAT_00cc9e | 0x10;
  }
  v_can_flags = v_can_flags & 0xfffd;
  return;
}


/* ---- disassembly ----
0b1242  mov r12,0xf60c
0b1246  jmpr cc_NE,0x0b1270
0b1248  movb RL1,0xccac
0b124c  jmpr cc_EQ,0x0b1270
0b124e  jnb 0xfd34.0xc,0x0b1270
0b1252  movb RL2,0xcc80
0b1256  cmpb RL2,#0xff
0b125a  jmpr cc_EQ,0x0b1270
0b125c  jnb 0xfd36.0x1,0x0b1270
0b1260  mov r13,#0x1f4
0b1264  mov 0xf60c,r13
0b1268  movb RL3,#0x10
0b126c  orb 0xcc9e,RL3
0b1270  LAB_0b1270: bclr 0xfd36.0x1
0b1272  rets
*/
