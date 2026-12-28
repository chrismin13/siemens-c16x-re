// io_isr_cc9 @ 0a24b6  (174 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Switch with 1 destination removed at 0x0a24d6 : 256 cases all go to same destination */
/* Plays one timed pulse on the exhaust cam valve (P7.0): twin of 0a234c with 0xF950, 0xF952, 0xF954
   and the end time in 0xF94C/0xF94E */

void io_isr_cc9(void)

{
  short sVar1;
  ushort uVar2;
  ushort in_r2;
  ushort in_r3;
  short in_r4;
  
  __atomic(1);
  CCM2 = CCM2 | 0xf0;
  if (DAT_00cde2 != '\0') {
    DAT_00cde2 = 0;
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
  if (in_r2 == 0) {
    P7 = P7 & 0xfffe;
    PWMCON1 = PWMCON1 | 1;
    PWMCON0 = PWMCON0 | 1;
    PW0 = DAT_00f94a;
    DAT_00f94e = v_t1_ovf;
    if (CC9 < 0) {
      if ((-1 - T1 < 0) && (__atomic(2), (T1IC & 0x80) == 0)) {
        DAT_00f94e = v_t1_ovf + -1;
      }
    }
    else {
      __atomic(2);
      if ((T1IC & 0x80) != 0) {
        DAT_00f94e = v_t1_ovf + 1;
      }
    }
    DAT_00f94c = CC9;
    DAT_00cde1 = 0xff;
  }
  else {
    if ((P7 & 1) == 0) {
      P7 = P7 | 1;
      in_r3 = in_r4 - in_r3;
    }
    else {
      P7 = P7 & 0xfffe;
    }
    if (in_r3 < in_r2) {
      in_r2 = in_r3;
    }
    sVar1 = CC9 + in_r2;
    CCM2 = CCM2 & 0xff1f | 0xf0;
    uVar2 = T1 - CC9;
    CC9 = sVar1;
    if (in_r2 <= uVar2) {
      __atomic(1);
      CC9IC = CC9IC & 0xff2b | 0xff;
    }
  }
  return;
}


/* ---- disassembly ----
0a24b6  scxt 0xfe10,#0xf456
0a24ba  nop
0a24bc  atomic #0x1
0a24be  bfldl 0xff56,#0x0,#0xf0
0a24c2  movbz r0,0xcde2
0a24c6  jmpr cc_EQ,0x0a2594
0a24c8  movb 0xcde2,0xff1c
0a24cc  movbz r0,0xcde0
0a24d0  shl r0,#0x1
0a24d2  mov r0,[r0+#0xb706]
0a24d6  jmpi cc_UC,[r0]
0a2594  LAB_0a2594: cmp r2,0xff1c
0a2598  jmpr cc_EQ,0x0a25da
0a259a  jnb 0xffd0.0x0,0x0a25a4
0a259e  bclr 0xffd0.0x0
0a25a0  mov r1,r3
0a25a2  jmpr cc_UC,0x0a25ac
0a25a4  LAB_0a25a4: bset 0xffd0.0x0
0a25a6  mov r1,r3
0a25a8  neg r1
0a25aa  add r1,r4
0a25ac  LAB_0a25ac: mov r0,r2
0a25ae  sub r0,r1
0a25b0  jmpr cc_UGT,0x0a25ba
0a25b2  mov r1,r2
0a25b4  mov r2,0xff1c
0a25b8  jmpr cc_UC,0x0a25bc
0a25ba  LAB_0a25ba: mov r2,r0
0a25bc  LAB_0a25bc: mov r0,0xfe92
0a25c0  add 0xfe92,r1
0a25c4  bfldl 0xff56,#0xe0,#0xf0
0a25c8  neg r0
0a25ca  add r0,0xfe52
0a25ce  cmp r0,r1
0a25d0  jmpr cc_C,0x0a261c
0a25d2  atomic #0x1
0a25d4  bfldl 0xff8a,#0xd4,#0xff
0a25d8  jmpr cc_UC,0x0a261c
0a25da  LAB_0a25da: bclr 0xffd0.0x0
0a25dc  bset 0xff32.0x0
0a25de  bset 0xff30.0x0
0a25e0  mov 0xfe30,0xf94a
0a25e4  mov r0,0xfe92
0a25e8  jmpr cc_N,0x0a25f8
0a25ea  atomic #0x2
0a25ec  mov r1,0xf956
0a25f0  jnb 0xff9e.0x7,0x0a2610
0a25f4  add r1,#0x1
0a25f6  jmpr cc_UC,0x0a2610
0a25f8  LAB_0a25f8: mov r1,0xf956
0a25fc  cmp 0xff1e,0xfe52
0a2600  jmpr cc_NN,0x0a2610
0a2602  atomic #0x2
0a2604  jnb 0xff9e.0x7,0x0a260a
0a2608  jmpr cc_UC,0x0a2610
0a260a  LAB_0a260a: mov r1,0xf956
0a260e  sub r1,#0x1
0a2610  LAB_0a2610: mov 0xf94c,r0
0a2614  mov 0xf94e,r1
0a2618  movb 0xcde1,0xff1e
0a261c  LAB_0a261c: pop 0xfe10
0a261e  reti
*/
