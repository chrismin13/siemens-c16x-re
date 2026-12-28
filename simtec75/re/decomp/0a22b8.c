// io_isr_cc29 @ 0a22b8  (74 bytes)

/* Makes the drive signal of the tank vent (purge) valve: 50 ms cycle on P7.5, on-time 0xF720 from
   evap_valve_pwm (0ac6d8) */

void io_isr_cc29(void)

{
  short sVar1;
  ushort uVar2;
  short in_r1;
  
  if ((P7 & 0x20) == 0) {
    sVar1 = CC29 + DAT_00f720;
    uVar2 = T8 - CC29;
    CC29 = sVar1;
    if (DAT_00f720 <= uVar2) {
      P7 = P7 | 0x20;
      CC6IC = CC6IC | 0x80;
    }
  }
  else {
    sVar1 = CC29 + (DAT_00f71e - in_r1);
    uVar2 = T8 - CC29;
    CC29 = sVar1;
    if ((ushort)(DAT_00f71e - in_r1) <= uVar2) {
      P7 = P7 & 0xffdf;
      CC6IC = CC6IC | 0x80;
    }
  }
  return;
}


/* ---- disassembly ----
0a22b8  scxt 0xfe10,#0xf35e
0a22bc  nop
0a22be  jb 0xffd0.0x5,0x0a22e0
0a22c2  mov r1,0xf720
0a22c6  mov r0,0xfe7a
0a22ca  add 0xfe7a,r1
0a22ce  neg r0
0a22d0  add r0,0xf052
0a22d4  cmp r0,r1
0a22d6  jmpr cc_C,0x0a22fe
0a22d8  bset 0xffd0.0x5
0a22da  extr #0x1
0a22dc  bset 0xff84.0x7
0a22de  jmpr cc_UC,0x0a22fe
0a22e0  LAB_0a22e0: neg r1
0a22e2  add r1,0xf71e
0a22e6  mov r0,0xfe7a
0a22ea  add 0xfe7a,r1
0a22ee  neg r0
0a22f0  add r0,0xf052
0a22f4  cmp r0,r1
0a22f6  jmpr cc_C,0x0a22fe
0a22f8  bclr 0xffd0.0x5
0a22fa  extr #0x1
0a22fc  bset 0xff84.0x7
0a22fe  LAB_0a22fe: pop 0xfe10
0a2300  reti
*/
