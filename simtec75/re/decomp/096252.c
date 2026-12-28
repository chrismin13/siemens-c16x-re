// io_dig_inputs_sample @ 096252  (358 bytes)

/* WARNING: Removing unreachable block (ram,0x0962b6) */
/* WARNING: Removing unreachable block (ram,0x0962c2) */
/* WARNING: Removing unreachable block (ram,0x0962c6) */
/* WARNING: Removing unreachable block (ram,0x0962c4) */
/* WARNING: Removing unreachable block (ram,0x0962dc) */
/* WARNING: Removing unreachable block (ram,0x0962e0) */
/* WARNING: Removing unreachable block (ram,0x0962de) */
/* WARNING: Removing unreachable block (ram,0x0962fa) */
/* WARNING: Removing unreachable block (ram,0x0962fe) */
/* WARNING: Removing unreachable block (ram,0x0962fc) */
/* WARNING: Removing unreachable block (ram,0x096322) */
/* WARNING: Removing unreachable block (ram,0x096326) */
/* WARNING: Removing unreachable block (ram,0x096324) */
/* WARNING: Removing unreachable block (ram,0x096344) */
/* WARNING: Removing unreachable block (ram,0x096348) */
/* WARNING: Removing unreachable block (ram,0x096346) */
/* WARNING: Removing unreachable block (ram,0x096362) */
/* WARNING: Removing unreachable block (ram,0x096370) */
/* WARNING: Removing unreachable block (ram,0x09636e) */
/* WARNING: Removing unreachable block (ram,0x096382) */
/* WARNING: Removing unreachable block (ram,0x096380) */
/* WARNING: Removing unreachable block (ram,0x096384) */
/* WARNING: Removing unreachable block (ram,0x096396) */
/* WARNING: Removing unreachable block (ram,0x096394) */
/* WARNING: Removing unreachable block (ram,0x0963a8) */
/* WARNING: Removing unreachable block (ram,0x0963a6) */
/* WARNING: Removing unreachable block (ram,0x0963aa) */
/* Reads the switch inputs every 10 ms (0d5040) and once at start (09796c). Each port is read twice,
   3 timer ticks (16 us) apart, and only a pin that differs in both readings is taken over. P2.10
   and P2.11 go to FDE2.10 and .11, P3.3 (inverted, clutch switch) and P3.11 to FDE4, P4.4
   (inverted) to FDE6.12, P6.6 and P6.7 (inverted) to FDE6.6 and .7, P8.3 to FDE8.3. Of these copies
   only FDE2.10 is read (099c34, 0d53fa); the clutch, brake test, oil level and generator inputs are
   read straight from their pins by 0b4d7e. The brake light voltage 0xF99C becomes FD86.0 (on above
   0x1A9, off below 0xEB; read by Level 2 at 0a6bca) and 0xF99A becomes FD86.1 with its opposite
   FD86.2 (same limits; read 0b4e86) */

void io_dig_inputs_sample(void)

{
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* ---- disassembly ----
096252  mov r14,0xffc0
096256  xor r14,0xfde2
09625a  and r14,#0xc00
09625e  mov r13,0xffc4
096262  xor r13,0xfde4
096266  xor r13,#0x8
09626a  and r13,#0x808
09626e  mov r12,0xfde6
096272  shr r12,#0x8
096274  mov r2,r12
096276  movbz r12,RL2
096278  xor r12,0xffc8
09627c  xor r12,#0x10
096280  and r12,#0x10
096284  mov r1,r12
096286  movb RL3,0xfde6
09628a  movbz r12,RL3
09628c  xor r12,0xffcc
096290  xor r12,#0xc0
096294  and r12,#0xc0
096298  mov r2,r12
09629a  movb RL4,0xfde8
09629e  movbz r12,RL4
0962a0  xor r12,0xffd4
0962a4  and r12,#0x8
0962a8  mov r3,r12
0962aa  mov r12,0xfe52
0962ae  mov r15,0xfe52
0962b2  sub r15,r12
0962b4  cmp r15,#0x3
0962b6  jmpr cc_NC,0x0962c2
0962b8  LAB_0962b8: mov r15,0xfe52
0962bc  sub r15,r12
0962be  cmp r15,#0x3
0962c0  jmpr cc_C,0x0962b8
0962c2  LAB_0962c2: cmp r14,#0x0
0962c4  jmpr cc_EQ,0x0962dc
0962c6  mov r12,0xffc0
0962ca  xor r12,0xfde2
0962ce  and r12,r14
0962d0  and r12,#0xc00
0962d4  xor r12,0xfde2
0962d8  mov 0xfde2,r12
0962dc  LAB_0962dc: cmp r13,#0x0
0962de  jmpr cc_EQ,0x0962fa
0962e0  mov r12,0xffc4
0962e4  xor r12,0xfde4
0962e8  xor r12,#0x8
0962ec  and r12,r13
0962ee  and r12,#0x808
0962f2  xor r12,0xfde4
0962f6  mov 0xfde4,r12
0962fa  LAB_0962fa: cmpb RL1,#0x0
0962fc  jmpr cc_EQ,0x096322
0962fe  mov r12,0xfde6
096302  shr r12,#0x8
096304  mov r4,r12
096306  movbz r12,RL4
096308  xor r12,0xffc8
09630c  xor r12,#0x10
096310  movbz r13,RL1
096312  and r12,r13
096314  and r12,#0x10
096318  shl r12,#0x8
09631a  xor r12,0xfde6
09631e  mov 0xfde6,r12
096322  LAB_096322: cmpb RL2,#0x0
096324  jmpr cc_EQ,0x096344
096326  movb RL1,0xfde6
09632a  movbz r12,RL1
09632c  xor r12,0xffcc
096330  xor r12,#0xc0
096334  movbz r13,RL2
096336  and r12,r13
096338  and r12,#0xc0
09633c  xor r12,0xfde6
096340  mov 0xfde6,r12
096344  LAB_096344: cmpb RL3,#0x0
096346  jmpr cc_EQ,0x096362
096348  movb RL1,0xfde8
09634c  movbz r12,RL1
09634e  xor r12,0xffd4
096352  movbz r13,RL3
096354  and r12,r13
096356  and r12,#0x8
09635a  xor r12,0xfde8
09635e  mov 0xfde8,r12
096362  LAB_096362: mov r12,0xf99c
096366  and r12,#0x3ff
09636a  cmp r12,#0x1a9
09636e  jmpr cc_ULE,0x096374
096370  bset 0xfd84.0xf
096372  jmpr cc_UC,0x096384
096374  LAB_096374: mov r12,0xf99c
096378  and r12,#0x3ff
09637c  cmp r12,#0xeb
096380  jmpr cc_NC,0x096384
096382  bclr 0xfd84.0xf
096384  LAB_096384: bmov 0xfd86.0x0,0xfd84.0xf
096388  mov r12,0xf99a
09638c  and r12,#0x3ff
096390  cmp r12,#0x1a9
096394  jmpr cc_ULE,0x09639a
096396  bset 0xfd86.0x1
096398  jmpr cc_UC,0x0963aa
09639a  LAB_09639a: mov r12,0xf99a
09639e  and r12,#0x3ff
0963a2  cmp r12,#0xeb
0963a6  jmpr cc_NC,0x0963aa
0963a8  bclr 0xfd86.0x1
0963aa  LAB_0963aa: bmovn 0xfd86.0x2,0xfd86.0x1
0963ae  mov r12,0xfdda
0963b2  mov 0xfddc,0xff1c
0963b6  rets
*/
