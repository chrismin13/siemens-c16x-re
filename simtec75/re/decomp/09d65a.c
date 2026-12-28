// crk_ang_pregap_56 @ 09d65a  (66 bytes)

/* Runs at teeth 56 and 116, two teeth before the gap: takes the last tooth time from the ring
   0xF758 and sets timer T6 to 1.5 times it, as a guard in case tooth 57 or 58 comes late. Skipped
   when running on the cam alone */

void crk_ang_pregap_56(void)

{
  ushort uVar1;
  
  if ((v_crk_flags2 & 4) == 0) {
    uVar1 = *(short *)((uint3)DAT_00fcfe + 0xfffe) - *(short *)((uint3)DAT_00fcfe + 0xfffc);
    if (0x15 < uVar1) {
      v_tooth_period = uVar1;
    }
    v_crk_flags2 = v_crk_flags2 & 0xfbff;
    T6IC = T6IC & 0xff7f;
    T6 = v_tooth_period + (v_tooth_period >> 1);
    T6CON = T6CON & 0xffbf | 0x40;
  }
  FUN_09daf2();
  return;
}


/* ---- disassembly ----
09d65a  jnb 0xfd8e.0x2,0x09d660
09d65e  jmpr cc_UC,0x09d698
09d660  LAB_09d660: mov r7,0xfcfe
09d664  mov r0,[r7+#0xfffc]
09d668  mov r7,[r7+#0xfffe]
09d66c  sub r7,r0
09d66e  cmp r7,#0x16
09d672  jmpr cc_NC,0x09d67a
09d674  mov r7,0xf77c
09d678  jmpr cc_UC,0x09d67e
09d67a  LAB_09d67a: mov 0xf77c,r7
09d67e  LAB_09d67e: mov r8,0xfe9e
09d682  bclr 0xfd8e.0xa
09d684  bclr 0xff48.0x6
09d686  mov r3,r7
09d688  bclr 0xff68.0x7
09d68a  mov 0xfe48,r3
09d68e  shr r3,#0x1
09d690  add 0xfe48,r3
09d694  bset 0xff48.0x6
09d696  shr r3,#0x1
09d698  LAB_09d698: jmpa cc_UC,0x09daf2
*/
