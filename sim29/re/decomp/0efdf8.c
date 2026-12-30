// io_isr_cc14_trip_latch @ 0efdf8  (52 bytes)

/* vec 0x1E CC14IC (P2.14, bank 0xFCA4): debounced (200 us T1) falling-edge overcurrent trip latch
   on P2.14 -> sets 0xFD94.11, clears P7.7; unknown: load on P7.7 */

void io_isr_cc14_trip_latch(void)

{
  ushort uVar1;
  short sVar2;
  
  uVar1 = DAT_00fd94;
  if ((uVar1 & 0x1000) == 0) {
    uVar1 = DAT_00fd94;
    DAT_00fd94 = uVar1 | 0x1000;
    __atomic(3);
    sVar2 = CC14;
    CC14 = sVar2 + 0x4b;
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xf8ff | 0x600;
    uVar1 = CC14IC;
    CC14IC = uVar1 & 0xff7f;
  }
  else {
    uVar1 = P2;
    if ((uVar1 & 0x4000) == 0) {
      uVar1 = DAT_00fd94;
      DAT_00fd94 = uVar1 | 0x800;
      uVar1 = CC14IC;
      CC14IC = uVar1 & 0xffbf;
      uVar1 = P7;
      P7 = uVar1 & 0xff7f;
    }
    uVar1 = DAT_00fd94;
    DAT_00fd94 = uVar1 & 0xefff;
    uVar1 = CC14IC;
    CC14IC = uVar1 & 0xff7f;
    uVar1 = CCM3;
    CCM3 = uVar1 & 0xf8ff | 0x200;
  }
  return;
}


/* ---- disassembly ----
0efdf8  scxt 0xfe10,#0xfca4
0efdfc  nop
0efdfe  jb 0xfd94.0xc,0x0efe16
0efe02  bset 0xfd94.0xc
0efe04  mov r0,#0x4b
0efe08  atomic #0x3
0efe0a  add 0xfe9c,r0
0efe0e  bfldh 0xff58,#0x7,#0x6
0efe12  bclr 0xff94.0x7
0efe14  jmpr cc_UC,0x0efe28
0efe16  LAB_0efe16: jb 0xffc0.0xe,0x0efe20
0efe1a  bset 0xfd94.0xb
0efe1c  bclr 0xff94.0x6
0efe1e  bclr 0xffd0.0x7
0efe20  LAB_0efe20: bclr 0xfd94.0xc
0efe22  bclr 0xff94.0x7
0efe24  bfldh 0xff58,#0x7,#0x2
0efe28  LAB_0efe28: pop 0xfe10
0efe2a  reti
*/
