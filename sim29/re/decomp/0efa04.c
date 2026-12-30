// io_isr_cc30_pwm @ 0efa04  (98 bytes)

/* vec 0x45 CC30IC (P7.6, bank 0xFC82): variable-period soft PWM on P7.6 via T8 (period 0xF7B8, on
   0xF7BA, lock 0xFD94.15, toggle 0xFD96.0); unknown: load on P7.6 */

void io_isr_cc30_pwm(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  ushort in_r1;
  ushort in_r2;
  
  __atomic(1);
  uVar2 = CCM7;
  CCM7 = uVar2 & 0xf8ff;
  uVar2 = DAT_00fd96;
  if ((uVar2 & 1) == 0) {
    uVar2 = CCM7;
    CCM7 = uVar2 & 0xf8ff | 0x600;
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 | 1;
    uVar2 = DAT_00fd94;
    if ((uVar2 & 0x8000) == 0) {
      in_r1 = DAT_00f7ba;
    }
    sVar3 = CC30;
    sVar1 = CC30;
    CC30 = sVar1 + in_r1;
    sVar1 = T8;
    if ((ushort)(sVar1 - sVar3) < in_r1) {
      uVar2 = P7;
      P7 = uVar2 & 0xffbf;
    }
    else {
      uVar2 = CC10IC;
      CC10IC = uVar2 | 0x80;
    }
  }
  else {
    uVar2 = CCM7;
    CCM7 = uVar2 & 0xf8ff | 0x600;
    uVar2 = DAT_00fd96;
    DAT_00fd96 = uVar2 & 0xfffe;
    sVar3 = CC30;
    sVar1 = CC30;
    CC30 = sVar1 + in_r2;
    sVar1 = T8;
    if ((ushort)(sVar1 - sVar3) < in_r2) {
      uVar2 = P7;
      P7 = uVar2 | 0x40;
    }
    else {
      uVar2 = CC10IC;
      CC10IC = uVar2 | 0x80;
    }
  }
  return;
}


/* ---- disassembly ----
0efa04  scxt 0xfe10,#0xfc82
0efa08  atomic #0x1
0efa0a  bfldh 0xff28,#0x7,#0x0
0efa0e  jb 0xfd96.0x0,0x0efa42
0efa12  bfldh 0xff28,#0x7,#0x6
0efa16  bset 0xfd96.0x0
0efa18  jb 0xfd94.0xf,0x0efa26
0efa1c  mov r1,0xf7ba
0efa20  mov r2,0xf7b8
0efa24  sub r2,r1
0efa26  LAB_0efa26: mov r0,0xfe7c
0efa2a  add 0xfe7c,r1
0efa2e  neg r0
0efa30  add r0,0xf052
0efa34  cmp r0,r1
0efa36  jmpr cc_C,0x0efa3e
0efa38  extr #0x1
0efa3a  bset 0xff8c.0x7
0efa3c  jmpr cc_UC,0x0efa62
0efa3e  LAB_0efa3e: bclr 0xffd0.0x6
0efa40  jmpr cc_UC,0x0efa62
0efa42  LAB_0efa42: bfldh 0xff28,#0x7,#0x6
0efa46  bclr 0xfd96.0x0
0efa48  mov r0,0xfe7c
0efa4c  add 0xfe7c,r2
0efa50  neg r0
0efa52  add r0,0xf052
0efa56  cmp r0,r2
0efa58  jmpr cc_C,0x0efa60
0efa5a  extr #0x1
0efa5c  bset 0xff8c.0x7
0efa5e  jmpr cc_UC,0x0efa62
0efa60  LAB_0efa60: bset 0xffd0.0x6
0efa62  LAB_0efa62: pop 0xfe10
0efa64  reti
*/
