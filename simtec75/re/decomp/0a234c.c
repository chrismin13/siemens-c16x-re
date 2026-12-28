// io_isr_cc19 @ 0a234c  (174 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Switch with 1 destination removed at 0x0a236c : 256 cases all go to same destination */
/* Plays one timed pulse on the intake cam valve (P7.2): stores the hold drive level, drives the
   pulse of total length 0xF93E (on-time 0xF940 of each 0xF942), then puts the hold level back and
   notes the end time in 0xF93A/0xF93C for cam_pos_ctrl */

void io_isr_cc19(void)

{
  short sVar1;
  ushort uVar2;
  ushort in_r2;
  ushort in_r3;
  short in_r4;
  
  __atomic(1);
  CCM4 = CCM4 & 0xfff;
  if (DAT_00cddd != '\0') {
    DAT_00cddd = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_r2 == 0) {
    P7 = P7 & 0xfffb;
    PWMCON1 = PWMCON1 | 4;
    PWMCON0 = PWMCON0 | 4;
    PW2 = DAT_00f938;
    DAT_00f93c = v_t8_ovf;
    if (CC19 < 0) {
      if ((-1 - T8 < 0) && ((T8IC & 0x80) == 0)) {
        DAT_00f93c = v_t8_ovf + -1;
      }
    }
    else if ((CC2IC & 0x80) != 0) {
      DAT_00f93c = v_t8_ovf + 1;
    }
    DAT_00f93a = CC19;
    DAT_00cddc = 0xff;
  }
  else {
    if ((P7 & 4) == 0) {
      P7 = P7 | 4;
      in_r3 = in_r4 - in_r3;
    }
    else {
      P7 = P7 & 0xfffb;
    }
    if (in_r3 < in_r2) {
      in_r2 = in_r3;
    }
    sVar1 = CC19 + in_r2;
    CCM4 = CCM4 | 0xe000;
    uVar2 = T8 - CC19;
    CC19 = sVar1;
    if (in_r2 <= uVar2) {
      T5IC = T5IC & 0xff2a | 0xff;
    }
  }
  return;
}


/* ---- disassembly ----
0a234c  scxt 0xfe10,#0xf366
0a2350  nop
0a2352  atomic #0x1
0a2354  bfldh 0xff22,#0xf0,#0x0
0a2358  movbz r0,0xcddd
0a235c  jmpr cc_EQ,0x0a242a
0a235e  movb 0xcddd,0xff1c
0a2362  movbz r0,0xcddb
0a2366  shl r0,#0x1
0a2368  mov r0,[r0+#0xb700]
0a236c  jmpi cc_UC,[r0]
0a242a  LAB_0a242a: cmp r2,0xff1c
0a242e  jmpr cc_EQ,0x0a2470
0a2430  jnb 0xffd0.0x2,0x0a243a
0a2434  bclr 0xffd0.0x2
0a2436  mov r1,r3
0a2438  jmpr cc_UC,0x0a2442
0a243a  LAB_0a243a: bset 0xffd0.0x2
0a243c  mov r1,r3
0a243e  neg r1
0a2440  add r1,r4
0a2442  LAB_0a2442: mov r0,r2
0a2444  sub r0,r1
0a2446  jmpr cc_UGT,0x0a2450
0a2448  mov r1,r2
0a244a  mov r2,0xff1c
0a244e  jmpr cc_UC,0x0a2452
0a2450  LAB_0a2450: mov r2,r0
0a2452  LAB_0a2452: mov r0,0xfe66
0a2456  add 0xfe66,r1
0a245a  bfldh 0xff22,#0xf0,#0xe0
0a245e  neg r0
0a2460  add r0,0xf052
0a2464  cmp r0,r1
0a2466  jmpr cc_C,0x0a24b2
0a2468  extr #0x1
0a246a  bfldl 0xff66,#0xd5,#0xff
0a246e  jmpr cc_UC,0x0a24b2
0a2470  LAB_0a2470: bclr 0xffd0.0x2
0a2472  bset 0xff32.0x2
0a2474  bset 0xff30.0x2
0a2476  mov 0xfe34,0xf938
0a247a  mov r0,0xfe66
0a247e  jmpr cc_N,0x0a248e
0a2480  extr #0x2
0a2482  mov r1,0xf958
0a2486  jnb 0xff7c.0x7,0x0a24a6
0a248a  add r1,#0x1
0a248c  jmpr cc_UC,0x0a24a6
0a248e  LAB_0a248e: mov r1,0xf958
0a2492  cmp 0xff1e,0xf052
0a2496  jmpr cc_NN,0x0a24a6
0a2498  extr #0x2
0a249a  jnb 0xf17c.0x7,0x0a24a0
0a249e  jmpr cc_UC,0x0a24a6
0a24a0  LAB_0a24a0: mov r1,0xf958
0a24a4  sub r1,#0x1
0a24a6  LAB_0a24a6: mov 0xf93a,r0
0a24aa  mov 0xf93c,r1
0a24ae  movb 0xcddc,0xff1e
0a24b2  LAB_0a24b2: pop 0xfe10
0a24b4  reti
*/
