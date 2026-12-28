// io_spi_stop @ 0964b4  (132 bytes)

/* WARNING: Removing unreachable block (ram,0x096516) */
/* WARNING: Removing unreachable block (ram,0x096522) */
/* Stops the SPI bus: serial unit off, its three interrupts and CC20 off, all four chip selects
   (latch bits 3 to 6) high, 5 timer ticks (27 us) wait, P3.8 input, P3.9 and P3.13 high, bus-busy
   flag FD92.12 and all requests FDEA cleared. Called from 09796c and 097aea */

void io_spi_stop(void)

{
  __atomic(4);
  __atomic(3);
  __atomic(3);
  __atomic(3);
  __atomic(3);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


/* ---- disassembly ----
0964b4  bclr 0xffb2.0xf
0964b6  atomic #0x4
0964b8  mov 0xff74,#0x0
0964bc  mov 0xff72,#0x0
0964c0  mov 0xff76,#0x0
0964c4  extr #0x1
0964c6  mov 0xff68,#0x0
0964ca  bset 0xfd06.0x5
0964cc  atomic #0x3
0964ce  mov r12,0xfd06
0964d2  extp 0x2, #0x1
0964d6  mov 0x2000,r12
0964da  bset 0xfd06.0x6
0964dc  atomic #0x3
0964de  mov r12,0xfd06
0964e2  extp 0x2, #0x1
0964e6  mov 0x2000,r12
0964ea  bset 0xfd06.0x3
0964ec  atomic #0x3
0964ee  mov r12,0xfd06
0964f2  extp 0x2, #0x1
0964f6  mov 0x2000,r12
0964fa  bset 0xfd06.0x4
0964fc  atomic #0x3
0964fe  mov r12,0xfd06
096502  extp 0x2, #0x1
096506  mov 0x2000,r12
09650a  mov r12,0xfe52
09650e  mov r13,0xfe52
096512  sub r13,r12
096514  cmp r13,#0x5
096516  jmpr cc_NC,0x096522
096518  LAB_096518: mov r13,0xfe52
09651c  sub r13,r12
09651e  cmp r13,#0x5
096520  jmpr cc_C,0x096518
096522  LAB_096522: bclr 0xffc6.0x8
096524  nop
096526  bset 0xffc4.0x9
096528  bset 0xffc6.0x9
09652a  nop
09652c  bset 0xffc4.0xd
09652e  bset 0xffc6.0xd
096530  bclr 0xfd92.0xc
096532  mov 0xfdea,0xff1c
096536  rets
*/
