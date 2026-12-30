// lam_isr_cc18_htr1_pwm @ 0ef8a4  (74 bytes)

/* vec 0x32 CC18IC (P8.2, bank 0xFC68): 8.0 Hz (0xB71B=46875 T8 ticks=125 ms) soft PWM on P8.2 (duty
   0xF7C0, upstream O2 heater 1) */

void lam_isr_cc18_htr1_pwm(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  short in_r4;
  
  uVar2 = P8;
  if ((uVar2 & 4) == 0) {
    uVar2 = v_lam_htr1_duty;
    sVar3 = CC18;
    sVar1 = CC18;
    CC18 = sVar1 + uVar2;
    sVar1 = T8;
    if (uVar2 <= (ushort)(sVar1 - sVar3)) {
      uVar2 = P8;
      P8 = uVar2 | 4;
      uVar2 = T4IC;
      T4IC = uVar2 | 0x80;
    }
  }
  else {
    sVar3 = CC18;
    sVar1 = CC18;
    CC18 = sVar1 + (0xb71bU - in_r4);
    sVar1 = T8;
    if (0xb71bU - in_r4 <= (ushort)(sVar1 - sVar3)) {
      uVar2 = P8;
      P8 = uVar2 & 0xfffb;
      uVar2 = T4IC;
      T4IC = uVar2 | 0x80;
    }
  }
  return;
}


/* ---- disassembly ----
0ef8a4  scxt 0xfe10,#0xfc68
0ef8a8  nop
0ef8aa  jb 0xffd4.0x2,0x0ef8cc
0ef8ae  mov r4,0xf7c0
0ef8b2  mov r0,0xfe64
0ef8b6  add 0xfe64,r4
0ef8ba  neg r0
0ef8bc  add r0,0xf052
0ef8c0  cmp r0,r4
0ef8c2  jmpr cc_C,0x0ef8ea
0ef8c4  bset 0xffd4.0x2
0ef8c6  extr #0x1
0ef8c8  bset 0xff64.0x7
0ef8ca  jmpr cc_UC,0x0ef8ea
0ef8cc  LAB_0ef8cc: neg r4
0ef8ce  add r4,#0xb71b
0ef8d2  mov r0,0xfe64
0ef8d6  add 0xfe64,r4
0ef8da  neg r0
0ef8dc  add r0,0xf052
0ef8e0  cmp r0,r4
0ef8e2  jmpr cc_C,0x0ef8ea
0ef8e4  bclr 0xffd4.0x2
0ef8e6  extr #0x1
0ef8e8  bset 0xff64.0x7
0ef8ea  LAB_0ef8ea: pop 0xfe10
0ef8ec  reti
*/
