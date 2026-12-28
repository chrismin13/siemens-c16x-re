// obd_blink_start @ 0b6ae2  (74 bytes)

/* Starts the blink codes (0b69b6): takes the DTC of the first memory slot, clears the flash
   counters and waits 0.5 s */

void obd_blink_start(void)

{
  v_blink_dtc = (ushort)DAT_00d205 + (ushort)DAT_00d206 * 0x100;
  DAT_00c818 = 0;
  DAT_00c817 = 0;
  DAT_00c813 = 0;
  DAT_00fd46 = DAT_00fd46 & 0xf7ff;
  DAT_00fdd2 = DAT_00fdd2 & 0xfdff;
  v_odrvB_out = v_odrvB_out & 0xfdff;
  DAT_00c816 = 2;
  DAT_00c815 = 2;
  DAT_00c814 = *(char *)((uint3)(v_blink_dtc >> 0xc) + 0x90e80);
  if (DAT_00c814 == -1) {
    DAT_00c818 = 3;
    DAT_00c815 = 1;
  }
  return;
}


/* ---- disassembly ----
0b6ae2  movbz r12,0xd205
0b6ae6  movbz r13,0xd206
0b6aea  shl r13,#0x8
0b6aec  add r12,r13
0b6aee  mov 0xd1f2,r12
0b6af2  movb 0xc818,0xff1c
0b6af6  movb 0xc817,0xff1c
0b6afa  movb 0xc813,0xff1c
0b6afe  bclr 0xfd46.0xb
0b6b00  bclr 0xfdd2.0x9
0b6b02  bclr 0xfdd0.0x9
0b6b04  movb RL1,#0x2
0b6b06  movb 0xc816,RL1
0b6b0a  movb 0xc815,RL1
0b6b0e  shr r12,#0xc
0b6b10  movb RL2,[r12+#0x8e80]
0b6b14  movb 0xc814,RL2
0b6b18  cmpb RL2,#0xff
0b6b1c  jmpr cc_NE,0x0b6b2a
0b6b1e  movb RL3,#0x3
0b6b20  movb 0xc818,RL3
0b6b24  movb RL4,#0x1
0b6b26  movb 0xc815,RL4
0b6b2a  LAB_0b6b2a: rets
*/
