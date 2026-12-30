// lam_isr_cc23_htr2_pwm @ 0ef8ee  (74 bytes)

/* vec 0x37 CC23IC (P8.7, bank 0xFC68): 8.0 Hz (0xB71B=46875 T8 ticks=125 ms) soft PWM on P8.7 (duty
   0xF7C2, downstream O2 heater 2) */

void lam_isr_cc23_htr2_pwm(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  short unaff_r6;
  
  uVar2 = P8;
  if ((uVar2 & 0x80) == 0) {
    uVar2 = v_lam_htr2_duty;
    sVar3 = CC23;
    sVar1 = CC23;
    CC23 = sVar1 + uVar2;
    sVar1 = T8;
    if (uVar2 <= (ushort)(sVar1 - sVar3)) {
      uVar2 = P8;
      P8 = uVar2 | 0x80;
      uVar2 = S0RIC;
      S0RIC = uVar2 | 0x80;
    }
  }
  else {
    sVar3 = CC23;
    sVar1 = CC23;
    CC23 = sVar1 + (0xb71bU - unaff_r6);
    sVar1 = T8;
    if (0xb71bU - unaff_r6 <= (ushort)(sVar1 - sVar3)) {
      uVar2 = P8;
      P8 = uVar2 & 0xff7f;
      uVar2 = S0RIC;
      S0RIC = uVar2 | 0x80;
    }
  }
  return;
}


/* ---- disassembly ----
0ef8ee  scxt 0xfe10,#0xfc68
0ef8f2  nop
0ef8f4  jb 0xffd4.0x7,0x0ef916
0ef8f8  mov r6,0xf7c2
0ef8fc  mov r2,0xfe6e
0ef900  add 0xfe6e,r6
0ef904  neg r2
0ef906  add r2,0xf052
0ef90a  cmp r2,r6
0ef90c  jmpr cc_C,0x0ef934
0ef90e  bset 0xffd4.0x7
0ef910  extr #0x1
0ef912  bset 0xff6e.0x7
0ef914  jmpr cc_UC,0x0ef934
0ef916  LAB_0ef916: neg r6
0ef918  add r6,#0xb71b
0ef91c  mov r2,0xfe6e
0ef920  add 0xfe6e,r6
0ef924  neg r2
0ef926  add r2,0xf052
0ef92a  cmp r2,r6
0ef92c  jmpr cc_C,0x0ef934
0ef92e  bclr 0xffd4.0x7
0ef930  extr #0x1
0ef932  bset 0xff6e.0x7
0ef934  LAB_0ef934: pop 0xfe10
0ef936  reti
*/
