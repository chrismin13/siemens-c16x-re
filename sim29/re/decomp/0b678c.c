// imm_limp_run_count_inc @ 0b678c  (46 bytes)

/* Increment limp-mode run counter 0xD7FF (up to 0xF191C) every 10 s while in PATS state 3 with
   0xFDFE.5 active */

void imm_limp_run_count_inc(void)

{
  char cVar1;
  byte bVar2;
  ushort uVar3;
  
  cVar1 = v_imm_state;
  if (((cVar1 == '\x03') && (bVar2 = DAT_00d7ff, bVar2 < DAT_0f191c)) &&
     (uVar3 = v_imm_sec_flags, (char)((uVar3 & 0x20) >> 5) == '\x01')) {
    DAT_00d7ff = bVar2 + 1;
    return;
  }
  bVar2 = DAT_00d7f8;
  DAT_00d7f8 = bVar2 & 0xf7;
  return;
}


/* ---- disassembly ----
0b678c  movb RL4,0xd7f4
0b6790  cmpb RL4,#0x3
0b6792  jmpr cc_NE,0x0b67b0
0b6794  movb RL5,0xd7ff
0b6798  cmpb RL5,0x191c
0b679c  jmpr cc_NC,0x0b67b0
0b679e  movb RL3,#0x0
0b67a0  bmov r3.0x0,0xfdfe.0x5
0b67a4  cmpb RL3,#0x1
0b67a6  jmpr cc_NE,0x0b67b0
0b67a8  addb RL5,#0x1
0b67aa  movb 0xd7ff,RL5
0b67ae  rets
0b67b0  LAB_0b67b0: movb RL4,#0xf7
0b67b4  andb 0xd7f8,RL4
0b67b8  rets
*/
