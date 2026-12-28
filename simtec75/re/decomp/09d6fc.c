// crk_ang_gap_58 @ 09d6fc  (198 bytes)

/* Runs at teeth 58 and 118, the last real tooth before the gap: stops the crank input and the tooth
   counters and lets timer T6 make the 2 missing teeth, one tooth time apart. Sets 0xFD8E.11 (inside
   the gap, 09d73e) so that edges coming now are counted as noise. Below 500 rpm (0xFD8E.8) and
   speeding up, the tooth time is first shortened for the expected speed-up */

void crk_ang_gap_58(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  undefined1 *puVar6;
  ushort unaff_r7;
  undefined2 in_MDH;
  undefined2 in_MDL;
  undefined2 in_MDC;
  
  sVar5 = CC15;
  uVar2 = v_crk_flags2;
  if ((v_crk_flags2 & 4) == 0) {
    if ((v_crk_flags2 & 0x400) == 0) {
      sVar1 = *(short *)(ZEXT23(DAT_00fcfe) + 0xfffc);
      uVar2 = *(short *)(ZEXT23(DAT_00fcfe) + 0xfffe) - sVar1;
      if (0x15 < uVar2) {
        v_tooth_period = uVar2;
      }
      uVar4 = v_tooth_period;
      T78CON = T78CON & 0xffbf;
      T01CON = T01CON & 0xffbf;
      __atomic(1);
      CCM3 = CCM3 & 0xfff;
      CC15IC = 0;
      CRIC = 0x73;
      uVar2 = v_crk_flags2 & 0xbdff | 0x800;
      uVar3 = v_crk_flags2 & 0x100;
      T6 = v_tooth_period;
      v_crk_flags2 = uVar2;
      if ((uVar3 != 0) && (v_tooth_period < unaff_r7)) {
        *(undefined2 *)(sVar1 + -2) = in_MDC;
        *(undefined2 *)(sVar1 + -4) = in_MDH;
        *(undefined2 *)(sVar1 + -6) = in_MDL;
        T6 = (ushort)(((((uint)uVar4 * (uint)uVar4) / (uint)unaff_r7 << 0x10) / (uint)unaff_r7 &
                      0xffff) * (uint)uVar4 >> 0x10);
        if ((byte)PECC7 < 3) {
          PECC7 = 0x212;
          puVar6 = (undefined1 *)0xf758;
        }
        else {
          PECC7 = PECC7 + -2;
          puVar6 = DAT_00fcfe + 4;
        }
        DAT_00fcfe = puVar6;
        *(short *)(puVar6 + -2) = sVar5;
        *(ushort *)(puVar6 + -4) = sVar5 - T6;
      }
      T6IC = T6IC & 0xff7f;
      uVar2 = v_crk_flags2;
    }
    else {
      uVar2 = v_crk_flags2 & 0xfbff;
      if ((v_crk_flags2 & 0x800) == 0) {
        T78CON = T78CON & 0xffbf;
        T01CON = T01CON & 0xffbf;
        __atomic(1);
        CCM3 = CCM3 & 0xfff;
        CC15IC = 0;
        CRIC = 0x73;
        uVar2 = v_crk_flags2 & 0xb9ff | 0x800;
      }
    }
  }
  v_crk_flags2 = uVar2;
  FUN_09daf2();
  return;
}


/* ---- disassembly ----
09d6fc  jnb 0xfd8e.0x2,0x09d702
09d700  jmpr cc_UC,0x09d7be
09d702  LAB_09d702: jbc 0xfd8e.0xa,0x09d7a0
09d706  mov r3,0xfcfe
09d70a  mov r0,[r3+#0xfffc]
09d70e  mov r3,[r3+#0xfffe]
09d712  sub r3,r0
09d714  cmp r3,#0x16
09d718  jmpr cc_NC,0x09d720
09d71a  mov r3,0xf77c
09d71e  jmpr cc_UC,0x09d724
09d720  LAB_09d720: mov 0xf77c,r3
09d724  LAB_09d724: mov r8,0xfe9e
09d728  bclr 0xff20.0x6
09d72a  bclr 0xff50.0x6
09d72c  bclr 0xfd8e.0x9
09d72e  atomic #0x1
09d730  bfldh 0xff58,#0xf0,#0x0
09d734  mov 0xff96,#0x0
09d738  mov 0xff6a,#0x73
09d73c  bclr 0xfd8e.0xe
09d73e  bset 0xfd8e.0xb
09d740  jnb 0xfd8e.0x8,0x09d796
09d744  cmp r3,r7
09d746  jmpr cc_NC,0x09d796
09d748  scxt 0xff0e,#0x0
09d74c  push 0xfe0c
09d74e  push 0xfe0e
09d750  mulu r3,r3
09d752  divlu r7
09d754  mov 0xfe0c,0xfe0e
09d758  mov 0xfe0e,#0x0
09d75c  divlu r7
09d75e  mov r7,0xfe0e
09d762  mulu r7,r3
09d764  mov r3,0xfe0c
09d768  mov r0,0xfece
09d76c  cmpb RL0,#0x2
09d76e  jmpr cc_ULE,0x09d77c
09d770  sub 0xfece,#0x2
09d774  mov r0,0xfcfe
09d778  add r0,#0x4
09d77a  jmpr cc_UC,0x09d784
09d77c  LAB_09d77c: mov 0xfece,#0x212
09d780  mov r0,#0xf758
09d784  LAB_09d784: mov 0xfcfe,r0
09d788  mov r1,r8
09d78a  mov [-r0],r1
09d78c  sub r1,r3
09d78e  mov [-r0],r1
09d790  pop 0xfe0e
09d792  pop 0xfe0c
09d794  pop 0xff0e
09d796  LAB_09d796: mov r7,r3
09d798  mov 0xfe48,r3
09d79c  bclr 0xff68.0x7
09d79e  jmpr cc_UC,0x09d7be
09d7a0  LAB_09d7a0: jb 0xfd8e.0xb,0x09d7be
09d7a4  movb RL2,#0x1
09d7a6  bclr 0xff20.0x6
09d7a8  bclr 0xff50.0x6
09d7aa  bclr 0xfd8e.0x9
09d7ac  atomic #0x1
09d7ae  bfldh 0xff58,#0xf0,#0x0
09d7b2  mov 0xff96,#0x0
09d7b6  mov 0xff6a,#0x73
09d7ba  bclr 0xfd8e.0xe
09d7bc  bset 0xfd8e.0xb
09d7be  LAB_09d7be: jmpa cc_UC,0x09daf2
*/
