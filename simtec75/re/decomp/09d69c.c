// crk_ang_pregap_57 @ 09d69c  (96 bytes)

/* Crank interrupt at teeth 57 and 117, just before the missing teeth: loads timer T6 with 1.5 times
   the last tooth time so the ECU can make up the missing teeth itself; if the timer had already
   fired (0xFD8E.10) it switches the timer back to normal */

void crk_ang_pregap_57(void)

{
  ushort uVar1;
  
  if ((v_crk_flags2 & 4) == 0) {
    if ((v_crk_flags2 & 0x400) == 0) {
      uVar1 = *(short *)((uint3)DAT_00fcfe + 0xfffe) - *(short *)((uint3)DAT_00fcfe + 0xfffc);
      if (0x15 < uVar1) {
        v_tooth_period = uVar1;
      }
      T6IC = T6IC & 0xff7f;
      T6 = v_tooth_period + (v_tooth_period >> 1);
      T6CON = T6CON & 0xffbf | 0x40;
    }
    else {
      T78CON = T78CON & 0xffbf;
      T01CON = T01CON & 0xffbf;
      __atomic(1);
      CCM3 = CCM3 & 0xfff;
      CC15IC = 0;
      CRIC = 0x73;
      v_crk_flags2 = v_crk_flags2 & 0xb9ff | 0x800;
    }
  }
  FUN_09daf2();
  return;
}


/* ---- disassembly ----
09d69c  jnb 0xfd8e.0x2,0x09d6a2
09d6a0  jmpr cc_UC,0x09d6f8
09d6a2  LAB_09d6a2: jbc 0xfd8e.0xa,0x09d6de
09d6a6  mov r7,0xfcfe
09d6aa  mov r0,[r7+#0xfffc]
09d6ae  mov r7,[r7+#0xfffe]
09d6b2  sub r7,r0
09d6b4  cmp r7,#0x16
09d6b8  jmpr cc_NC,0x09d6c0
09d6ba  mov r7,0xf77c
09d6be  jmpr cc_UC,0x09d6c4
09d6c0  LAB_09d6c0: mov 0xf77c,r7
09d6c4  LAB_09d6c4: mov r8,0xfe9e
09d6c8  bclr 0xff48.0x6
09d6ca  mov r3,r7
09d6cc  bclr 0xff68.0x7
09d6ce  mov 0xfe48,r3
09d6d2  shr r3,#0x1
09d6d4  add 0xfe48,r3
09d6d8  bset 0xff48.0x6
09d6da  shr r3,#0x1
09d6dc  jmpr cc_UC,0x09d6f8
09d6de  LAB_09d6de: movb RL2,#0x2
09d6e0  bclr 0xff20.0x6
09d6e2  bclr 0xff50.0x6
09d6e4  bclr 0xfd8e.0x9
09d6e6  atomic #0x1
09d6e8  bfldh 0xff58,#0xf0,#0x0
09d6ec  mov 0xff96,#0x0
09d6f0  mov 0xff6a,#0x73
09d6f4  bclr 0xfd8e.0xe
09d6f6  bset 0xfd8e.0xb
09d6f8  LAB_09d6f8: jmpa cc_UC,0x09daf2
*/
