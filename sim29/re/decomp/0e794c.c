// sys_rstcnt_a_check @ 0e794c  (40 bytes)

/* Validates complement pairs 0xE7D6/0xE7D8 (last fault code) and 0xE7D7/0xE7DB (WDM SRST count) via
   09acd8; sets PSW.C=1 if either corrupt (S75 099b34) */

void sys_rstcnt_a_check(void)

{
  ushort uVar1;
  
  sys_pair8_check(0xe7d6,0xe7d8);
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    sys_pair8_check(0xe7d7,0xe7db);
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
      return;
    }
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0e794c  mov r12,#0xe7d6
0e7950  mov r13,#0xe7d8
0e7954  calls 0x09acd8
0e7958  jb 0xff10.0x6,0x0e796c
0e795c  mov r12,#0xe7d7
0e7960  mov r13,#0xe7db
0e7964  calls 0x09acd8
0e7968  jnb 0xff10.0x6,0x0e7970
0e796c  LAB_0e796c: bset 0xff10.0x6
0e796e  rets
0e7970  LAB_0e7970: bclr 0xff10.0x6
0e7972  rets
*/
