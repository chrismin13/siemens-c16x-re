// io_kl15_adc_check @ 0e8368  (52 bytes)

/* Takes 8 single ADC conversions (busy-wait ADCON.8), averages >>3, returns 1 if mean < 0xB1 (KL15
   low) else 0 */

bool io_kl15_adc_check(void)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  
  cVar2 = '\b';
  uVar3 = 0;
  while (cVar2 != '\0') {
    uVar1 = ADCON;
    if ((uVar1 & 0x100) == 0) {
      uVar1 = ADDAT;
      uVar3 = uVar3 + (uVar1 & 0x3ff);
      cVar2 = cVar2 + -1;
      uVar1 = ADCON;
      ADCON = uVar1 & 0xff7f;
      uVar1 = ADCON;
      ADCON = uVar1 | 0x80;
    }
  }
  return uVar3 >> 3 < 0xb1;
}


/* ---- disassembly ----
0e8368  mov [-r0],r6
0e836a  movb RL6,#0x8
0e836c  mov r12,#0x0
0e836e  jmpr cc_UC,0x0e8384
0e8370  LAB_0e8370: jb 0xffa0.0x8,0x0e8384
0e8374  mov r4,0xfea0
0e8378  and r4,#0x3ff
0e837c  add r12,r4
0e837e  subb RL6,#0x1
0e8380  bclr 0xffa0.0x7
0e8382  bset 0xffa0.0x7
0e8384  LAB_0e8384: cmpb RL6,#0x0
0e8386  jmpr cc_NE,0x0e8370
0e8388  mov r13,r12
0e838a  shr r13,#0x3
0e838c  cmp r13,#0xb1
0e8390  jmpr cc_NC,0x0e8396
0e8392  movb RL4,#0x1
0e8394  jmpr cc_UC,0x0e8398
0e8396  LAB_0e8396: movb RL4,#0x0
0e8398  LAB_0e8398: mov r6,[r0+]
0e839a  rets
*/
