// thr_trap7b_pwm0_hbridge @ 0ef938  (48 bytes)

/* vec 0x7B TRAP 0x7B (PWM0, bank 0xFC7A): ETC throttle H-bridge direction (P7.0/P6.5) & PW0
   (0xF784) update; inhibit 0xFD92.14, lock 0xFD92.13 */

void thr_trap7b_pwm0_hbridge(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar2 = DAT_00fd94;
  if ((uVar2 & 2) == 0) {
    uVar2 = P7;
    P7 = uVar2 | 1;
    uVar2 = P6;
    P6 = uVar2 & 0xffdf;
  }
  else {
    uVar2 = P7;
    P7 = uVar2 & 0xfffe;
    uVar2 = P6;
    P6 = uVar2 | 0x20;
  }
  uVar2 = DAT_00fd92;
  if ((uVar2 & 0x4000) == 0) {
    uVar2 = DAT_00fd92;
    if ((uVar2 & 0x2000) == 0) {
      uVar1 = v_thr_pwm0_duty;
      PW0 = uVar1;
      uVar1 = DAT_00fd94;
      uVar2 = DAT_00fd92;
      uVar3 = DAT_00fd94;
      DAT_00fd94 = uVar3 & 0xfffd | ((uVar2 & 0x1000) >> 0xc) << 1;
    }
  }
  else {
    PW0 = 0;
    uVar2 = DAT_00fd94;
    DAT_00fd94 = uVar2 & 0xfffd;
  }
  return;
}


/* ---- disassembly ----
0ef938  scxt 0xfe10,#0xfc7a
0ef93c  jnb 0xfd94.0x1,0x0ef946
0ef940  bclr 0xffd0.0x0
0ef942  bset 0xffcc.0x5
0ef944  jmpr cc_UC,0x0ef94a
0ef946  LAB_0ef946: bset 0xffd0.0x0
0ef948  bclr 0xffcc.0x5
0ef94a  LAB_0ef94a: jnb 0xfd92.0xe,0x0ef956
0ef94e  mov 0xfe30,0xff1c
0ef952  bclr 0xfd94.0x1
0ef954  jmpr cc_UC,0x0ef964
0ef956  LAB_0ef956: jb 0xfd92.0xd,0x0ef964
0ef95a  mov 0xfe30,0xf784
0ef95e  bmov 0xfd94.0x1,0xfd92.0xc
0ef962  jmpr cc_UC,0x0ef964
0ef964  LAB_0ef964: pop 0xfe10
0ef966  reti
*/
