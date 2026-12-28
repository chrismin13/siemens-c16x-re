// io_isr_cc30 @ 0a2620  (28 bytes)

/* Drives the fuel pump relay output P7.6 from the wish bit 0xFDE8.14 and first samples the relay
   feedback: P4.4 low sets 0xFD90.8, old state of P7.6 goes to 0xFD90.9 (used by obd_fuel_pump_diag)
    */

void io_isr_cc30(void)

{
  CCM7 = CCM7 & 0xf8ff;
  if ((P4 & 0x10) == 0) {
    v_crk_flags3 = v_crk_flags3 | 0x100;
  }
  v_crk_flags3 = v_crk_flags3 & 0xfdff | ((P7 & 0x40) >> 6) << 9;
  if ((v_out_cmd_flags & 0x4000) == 0) {
    P7 = P7 & 0xffbf;
  }
  else {
    P7 = P7 | 0x40;
  }
  DAT_00fde0 = DAT_00fde0 & 0xfffe;
  return;
}


/* ---- disassembly ----
0a2620  bfldh 0xff28,#0x7,#0x0
0a2624  caseD_81: jb 0xffc8.0x4,0x0a262a
0a2628  bset 0xfd90.0x8
0a262a  LAB_0a262a: bmov 0xfd90.0x9,0xffd0.0x6
0a262e  jb 0xfde8.0xe,0x0a2636
0a2632  bclr 0xffd0.0x6
0a2634  jmpr cc_UC,0x0a2638
0a2636  LAB_0a2636: bset 0xffd0.0x6
0a2638  LAB_0a2638: bclr 0xfde0.0x0
0a263a  reti
*/
