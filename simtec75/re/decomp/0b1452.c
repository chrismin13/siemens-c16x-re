// imm_state_clear @ 0b1452  (76 bytes)

/* immobiliser: forgets the release and the start counter, so the next start needs a new challenge.
   Callback of the 5 s timer 0xF60C after the engine stopped; also called when a new secret is
   loaded */

void imm_state_clear(void)

{
  ushort uVar1;
  
  DAT_00ccac = 0;
  DAT_00fd34 = DAT_00fd34 & 0xe7ff;
  DAT_00e7ea = 0;
  DAT_00e7e8 = 0;
  v_imm_start_cnt = 0;
  v_imm_start_cnt_ok = 0;
  uVar1 = v_can_flags & 0xfffb;
  if (DAT_00cc80 != -1) {
    DAT_00f60a = 0;
    DAT_00cc9e = DAT_00cc9e & 0xe7 | 0x20;
    uVar1 = v_can_flags & 0xffdb;
  }
  v_can_flags = uVar1;
  return;
}


/* ---- disassembly ----
0b1452  movb 0xccac,0xff1c
0b1456  bclr 0xfd36.0x2
0b1458  bclr 0xfd34.0xb
0b145a  bclr 0xfd34.0xc
0b145c  mov 0xe7ea,0xff1c
0b1460  mov r12,0xe7ea
0b1464  mov 0xe7e8,r12
0b1468  movb 0xcc99,0xff1c
0b146c  movb RL1,0xcc99
0b1470  movb 0xcc9a,RL1
0b1474  movb RL2,0xcc80
0b1478  cmpb RL2,#0xff
0b147c  jmpr cc_EQ,0x0b149c
0b147e  mov 0xf60a,0xff1c
0b1482  bclr 0xfd36.0x5
0b1484  movb RL3,#0xf7
0b1488  andb 0xcc9e,RL3
0b148c  movb RL4,#0xef
0b1490  andb 0xcc9e,RL4
0b1494  movb RL5,#0x20
0b1498  orb 0xcc9e,RL5
0b149c  LAB_0b149c: rets
*/
