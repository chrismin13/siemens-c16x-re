// drv_isr_cc28_vss @ 0a1e02  (124 bytes)

/* Interrupt for the separate speed sensor on P7.4 (CC28, started through the vector copy at
   0x90300). Every 0xCD4D (= 4) pulses it adds 4 to the pulse count 0xF78C and stores the time since
   the last stored edge as a 32-bit number of T8 ticks (5.333 us) in the 16-entry ring 0xF78E at
   index 0xCD4E. Read by the speed calculation (0d4150 to 0d4192) and the rough-road detection
   (0cb3ea), both only when speed does not come over CAN (0xFD36.7 = 0), so it has no effect on this
   car */

void drv_isr_cc28_vss(void)

{
  bool bVar1;
  short sVar2;
  short sVar3;
  
  DAT_00cd4c = DAT_00cd4c - 1;
  if (DAT_00cd4c == 0) {
    DAT_00cd4c = DAT_00cd4d;
    v_vss_pulse_cnt = v_vss_pulse_cnt + (ushort)DAT_00cd4d;
    sVar3 = v_t8_ovf;
    if ((short)CC28 < 0) {
      if ((-1 - T8 < 0) && ((T8IC & 0x80) == 0)) {
        sVar3 = v_t8_ovf + -1;
      }
    }
    else if ((CC2IC & 0x80) != 0) {
      sVar3 = v_t8_ovf + 1;
    }
    bVar1 = CC28 < DAT_00f7ce;
    sVar2 = CC28 - DAT_00f7ce;
    DAT_00f7ce = CC28;
    *(short *)((ushort)DAT_00cd4e * 4 + -0x872) = sVar2;
    sVar2 = sVar3 - DAT_00f7d0;
    DAT_00f7d0 = sVar3;
    *(ushort *)((ushort)DAT_00cd4e * 4 + -0x870) = sVar2 - (ushort)bVar1;
    DAT_00cd4e = DAT_00cd4e + 1 & 0xf;
  }
  CC0IC = CC0IC | 0x80;
  return;
}


/* ---- disassembly ----
0a1e02  addb 0xcd4c,0xff1e
0a1e06  jmpr cc_NE,0x0a1e76
0a1e08  scxt 0xfe10,#0xf332
0a1e0c  nop
0a1e0e  movbz r0,0xcd4d
0a1e12  movb 0xcd4c,RL0
0a1e16  add 0xf78c,r0
0a1e1a  movbz r0,0xcd4e
0a1e1e  shl r0,#0x2
0a1e20  mov r2,0xfe78
0a1e24  jmpr cc_N,0x0a1e34
0a1e26  extr #0x2
0a1e28  mov r3,0xf958
0a1e2c  jnb 0xff7c.0x7,0x0a1e4c
0a1e30  add r3,#0x1
0a1e32  jmpr cc_UC,0x0a1e4c
0a1e34  LAB_0a1e34: mov r3,0xf958
0a1e38  cmp 0xff1e,0xf052
0a1e3c  jmpr cc_NN,0x0a1e4c
0a1e3e  extr #0x2
0a1e40  jnb 0xf17c.0x7,0x0a1e46
0a1e44  jmpr cc_UC,0x0a1e4c
0a1e46  LAB_0a1e46: mov r3,0xf958
0a1e4a  sub r3,#0x1
0a1e4c  LAB_0a1e4c: mov r1,r2
0a1e4e  sub r1,0xf7ce
0a1e52  mov 0xf7ce,r2
0a1e56  mov [r0+#0xf78e],r1
0a1e5a  mov r1,r3
0a1e5c  subc r1,0xf7d0
0a1e60  mov 0xf7d0,r3
0a1e64  mov [r0+#0xf790],r1
0a1e68  shr r0,#0x2
0a1e6a  add r0,#0x1
0a1e6c  and r0,#0xf
0a1e70  movb 0xcd4e,RL0
0a1e74  pop 0xfe10
0a1e76  LAB_0a1e76: extr #0x1
0a1e78  bfldl 0xff78,#0x0,#0x80
0a1e7c  reti
*/
