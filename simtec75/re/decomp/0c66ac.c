// sens_map_nostart_task @ 0c66ac  (40 bytes)

/* task 0x23 (10 ms Q2 while no crank signal): swaps MAP ADC double-buffer bank 0xFD18.0, clears
   inactive bank, calls sens_map_seg_task */

void sens_map_nostart_task(void)

{
  if ((DAT_00fd18 & 1) == 0) {
    DAT_00fcb8 = 0;
    DAT_00fcba = 0;
    DAT_00fcbc = 0;
    DAT_00fd18 = DAT_00fd18 | 1;
  }
  else {
    DAT_00fcb2 = 0;
    DAT_00fcb4 = 0;
    DAT_00fcb6 = 0;
    DAT_00fd18 = DAT_00fd18 & 0xfffe;
  }
  sens_map_seg_task();
  return;
}


/* ---- disassembly ----
0c66ac  jb 0xfd18.0x0,0x0c66c0
0c66b0  mov 0xfcb8,0xff1c
0c66b4  mov 0xfcba,0xff1c
0c66b8  mov 0xfcbc,0xff1c
0c66bc  bset 0xfd18.0x0
0c66be  jmpr cc_UC,0x0c66ce
0c66c0  LAB_0c66c0: mov 0xfcb2,0xff1c
0c66c4  mov 0xfcb4,0xff1c
0c66c8  mov 0xfcb6,0xff1c
0c66cc  bclr 0xfd18.0x0
0c66ce  LAB_0c66ce: calls 0x0c6656
0c66d2  rets
*/
