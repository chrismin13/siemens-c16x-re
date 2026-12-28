// io_isr_cc16 @ 0a2302  (74 bytes)

/* Makes the drive signal of the thermostat heater: 10 ms cycle on P8.0, on-time 0xF724 from
   cool_thst_ctrl (0b5caa) */

void io_isr_cc16(void)

{
  short sVar1;
  ushort uVar2;
  short in_r1;
  
  if ((P8 & 1) == 0) {
    sVar1 = CC16 + DAT_00f724;
    uVar2 = T8 - CC16;
    CC16 = sVar1;
    if (DAT_00f724 <= uVar2) {
      P8 = P8 | 1;
      T2IC = T2IC | 0x80;
    }
  }
  else {
    sVar1 = CC16 + (DAT_00f722 - in_r1);
    uVar2 = T8 - CC16;
    CC16 = sVar1;
    if ((ushort)(DAT_00f722 - in_r1) <= uVar2) {
      P8 = P8 & 0xfffe;
      T2IC = T2IC | 0x80;
    }
  }
  return;
}


/* ---- disassembly ----
0a2302  scxt 0xfe10,#0xf362
0a2306  nop
0a2308  jb 0xffd4.0x0,0x0a232a
0a230c  mov r1,0xf724
0a2310  mov r0,0xfe60
0a2314  add 0xfe60,r1
0a2318  neg r0
0a231a  add r0,0xf052
0a231e  cmp r0,r1
0a2320  jmpr cc_C,0x0a2348
0a2322  bset 0xffd4.0x0
0a2324  extr #0x1
0a2326  bset 0xff60.0x7
0a2328  jmpr cc_UC,0x0a2348
0a232a  LAB_0a232a: neg r1
0a232c  add r1,0xf722
0a2330  mov r0,0xfe60
0a2334  add 0xfe60,r1
0a2338  neg r0
0a233a  add r0,0xf052
0a233e  cmp r0,r1
0a2340  jmpr cc_C,0x0a2348
0a2342  bclr 0xffd4.0x0
0a2344  extr #0x1
0a2346  bset 0xff60.0x7
0a2348  LAB_0a2348: pop 0xfe10
0a234a  reti
*/
