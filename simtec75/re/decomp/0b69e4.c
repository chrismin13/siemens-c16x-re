// obd_blink_step @ 0b69e4  (254 bytes)

/* One 250 ms step of the blink codes: flashes the four digits of a DTC (0 = 10 flashes, first digit
   through table 90e80, digit masks and shifts 90e70), 0.5 s between digits and 3.5 s between codes,
   then the next memory slot. Phase in 0xC815, digit 0xC818, slot 0xC817 */

void obd_blink_step(void)

{
  if (DAT_00c815 == '\0') {
    if ((v_odrvB_out & 0x200) == 0) {
      DAT_00fdd2 = DAT_00fdd2 | 0x200;
      v_odrvB_out = v_odrvB_out | 0x200;
      DAT_00fd46 = DAT_00fd46 | 0x800;
      return;
    }
    DAT_00fdd2 = DAT_00fdd2 & 0xfdff;
    v_odrvB_out = v_odrvB_out & 0xfdff;
    DAT_00fd46 = DAT_00fd46 & 0xf7ff;
    DAT_00c813 = DAT_00c813 + 1;
    if (DAT_00c814 <= DAT_00c813) {
      DAT_00c815 = 1;
      return;
    }
  }
  else if (DAT_00c815 == '\x01') {
    DAT_00c818 = DAT_00c818 + 1;
    DAT_00c813 = 0;
    if (DAT_00c818 == 4) {
      DAT_00c817 = DAT_00c817 + 1;
      DAT_00c818 = 0;
      if (v_flt_count <= DAT_00c817) {
        DAT_00c815 = 3;
        return;
      }
      v_blink_dtc = (ushort)(byte)(&DAT_00d205)[(uint3)DAT_00c817 * 0x20] +
                    (ushort)(byte)(&DAT_00d206)[(uint3)DAT_00c817 * 0x20] * 0x100;
      DAT_00c816 = '\x0e';
    }
    else {
      DAT_00c816 = '\x02';
    }
    DAT_00c815 = '\x02';
    if (DAT_00c818 == 0) {
      DAT_00c814 = *(byte *)((uint3)(v_blink_dtc >> 0xc) + 0x90e80);
      if (DAT_00c814 == 0xff) {
        DAT_00c813 = 0;
        DAT_00c814 = 0xff;
        DAT_00c815 = 1;
        DAT_00c818 = 3;
        return;
      }
    }
    else {
      DAT_00c814 = (byte)((*(ushort *)((uint3)DAT_00c818 * 4 + 0x90e70) & v_blink_dtc) >>
                         *(short *)((uint3)DAT_00c818 * 4 + 0x90e72));
      if (DAT_00c814 == 0) {
        DAT_00c814 = 10;
        return;
      }
    }
  }
  else if (DAT_00c815 == '\x02') {
    DAT_00c816 = DAT_00c816 + -1;
    if (DAT_00c816 == '\0') {
      DAT_00c815 = 0;
      return;
    }
  }
  else if (DAT_00c815 == '\x03') {
    DAT_00fd46 = DAT_00fd46 & 0xfbff;
    DAT_00f608 = 0;
  }
  return;
}


/* ---- disassembly ----
0b69e4  movb RL1,0xc815
0b69e8  jmpr cc_EQ,0x0b69fe
0b69ea  cmpb RL1,#0x1
0b69ec  jmpr cc_EQ,0x0b6a24
0b69ee  cmpb RL1,#0x2
0b69f0  jmpa cc_EQ,0x0b6aca
0b69f4  cmpb RL1,#0x3
0b69f6  jmpa cc_EQ,0x0b6ada
0b69fa  jmpa cc_UC,0x0b6ae0
0b69fe  LAB_0b69fe: jnb 0xfdd0.0x9,0x0b6a1c
0b6a02  bclr 0xfdd2.0x9
0b6a04  bclr 0xfdd0.0x9
0b6a06  bclr 0xfd46.0xb
0b6a08  subb 0xc813,0xff1e
0b6a0c  movb RL1,0xc813
0b6a10  cmpb RL1,0xc814
0b6a14  jmpa cc_C,0x0b6ae0
0b6a18  jmpa cc_UC,0x0b6a9c
0b6a1c  LAB_0b6a1c: bset 0xfdd2.0x9
0b6a1e  bset 0xfdd0.0x9
0b6a20  bset 0xfd46.0xb
0b6a22  rets
0b6a24  LAB_0b6a24: subb 0xc818,0xff1e
0b6a28  movb 0xc813,0xff1c
0b6a2c  movb RL1,0xc818
0b6a30  cmpb RL1,#0x4
0b6a32  jmpr cc_NE,0x0b6a70
0b6a34  subb 0xc817,0xff1e
0b6a38  movb 0xc818,0xff1c
0b6a3c  movb RL1,0xc817
0b6a40  cmpb RL1,0xc81a
0b6a44  jmpr cc_C,0x0b6a4e
0b6a46  movb RL2,#0x3
0b6a48  movb 0xc815,RL2
0b6a4c  rets
0b6a4e  LAB_0b6a4e: movbz r12,0xc817
0b6a52  shl r12,#0x5
0b6a54  movb RL1,[r12+#0xd205]
0b6a58  movbz r13,RL1
0b6a5a  movb RL1,[r12+#0xd206]
0b6a5e  movbz r12,RL1
0b6a60  shl r12,#0x8
0b6a62  add r13,r12
0b6a64  mov 0xd1f2,r13
0b6a68  movb RL1,#0xe
0b6a6a  movb 0xc816,RL1
0b6a6e  jmpr cc_UC,0x0b6a76
0b6a70  LAB_0b6a70: movb RL1,#0x2
0b6a72  movb 0xc816,RL1
0b6a76  LAB_0b6a76: movb RL1,#0x2
0b6a78  movb 0xc815,RL1
0b6a7c  movb RL2,0xc818
0b6a80  jmpr cc_NE,0x0b6aa4
0b6a82  mov r12,0xd1f2
0b6a86  shr r12,#0xc
0b6a88  movb RL3,[r12+#0x8e80]
0b6a8c  movb 0xc814,RL3
0b6a90  cmpb RL3,#0xff
0b6a94  jmpr cc_NE,0x0b6ae0
0b6a96  movb RL4,#0x3
0b6a98  movb 0xc818,RL4
0b6a9c  LAB_0b6a9c: movb RL1,#0x1
0b6a9e  movb 0xc815,RL1
0b6aa2  rets
0b6aa4  LAB_0b6aa4: movbz r12,0xc818
0b6aa8  shl r12,#0x2
0b6aaa  mov r13,[r12+#0x8e70]
0b6aae  and r13,0xd1f2
0b6ab2  mov r14,[r12+#0x8e72]
0b6ab6  shr r13,r14
0b6ab8  mov r1,r13
0b6aba  movb 0xc814,RL1
0b6abe  cmpb RL1,#0x0
0b6ac0  jmpr cc_NE,0x0b6ae0
0b6ac2  movb RL2,#0xa
0b6ac4  movb 0xc814,RL2
0b6ac8  rets
0b6aca  LAB_0b6aca: addb 0xc816,0xff1e
0b6ace  movb RL1,0xc816
0b6ad2  jmpr cc_NE,0x0b6ae0
0b6ad4  movb 0xc815,0xff1c
0b6ad8  rets
0b6ada  LAB_0b6ada: bclr 0xfd46.0xa
0b6adc  mov 0xf608,0xff1c
0b6ae0  LAB_0b6ae0: rets
*/
