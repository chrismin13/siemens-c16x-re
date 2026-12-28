// imm_secret_clear @ 0b1dfe  (34 bytes)

/* immobiliser reset ($AE CPID 0x6E after a good code): code 0xCCEE/0xCCF0 = 0xFFFF, 0xCCF2 |= 2;
   start response then ignored until a 0x488 $3B 63 learn */

void imm_secret_clear(void)

{
  DAT_00ccee = 0xffff;
  DAT_00ccf0 = 0xffff;
  DAT_00ccf2 = DAT_00ccf2 | 2;
  DAT_00cc9d = DAT_00cc9d & 0xfe;
  DAT_00cc9e = DAT_00cc9e | 2;
  imm_response_timeout_cb();
  return;
}


/* ---- disassembly ----
0b1dfe  mov 0xccee,0xff1e
0b1e02  mov 0xccf0,0xff1e
0b1e06  mov r12,#0x2
0b1e08  or 0xccf2,r12
0b1e0c  movb RL1,#0xfe
0b1e10  andb 0xcc9d,RL1
0b1e14  movb RL2,#0x2
0b1e16  orb 0xcc9e,RL2
0b1e1a  calls 0x0b13fa
0b1e1e  rets
*/
