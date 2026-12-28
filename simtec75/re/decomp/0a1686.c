// ign_isr_t2_abort @ 0a1686  (156 bytes)

/* Interrupt T2, protects a coil that is shorted to battery voltage. Timer T2 runs only while a coil
   is charging and the feedback line on its own pin is high. After 46 ticks (245 us) in total it
   interrupts here: every coil that began charging within the last 2 ms (0x177 ticks, stamps 0xF712
   to 0xF718) is switched off at once and flagged in FD88.4 to .7. ign_coil_diag 0b9c22 makes that
   symptom 1 of P0351 to P0354, fault text code 01, which TIS2000 calls "Circuit High Voltage, short
   circuit to voltage" */

void ign_isr_t2_abort(void)

{
  __atomic(1);
  PSW = PSW & 0xfff | 0x9000;
  T2CON = 0;
  if (((DAT_00fd88 & 0x1000) != 0) && ((ushort)(T1 - v_coil_on_stamp) < 0x178)) {
    CCM1 = CCM1 | 0xf;
    v_ign_state = 10;
    CC4IC = CC4IC | 0x80;
    P2 = P2 & 0xffef;
    DAT_00fd88 = DAT_00fd88 | 0x10;
  }
  if (((DAT_00fd88 & 0x2000) != 0) && ((ushort)(T1 - DAT_00f714) < 0x178)) {
    CCM1 = CCM1 & 0xf0ff;
    DAT_00cd2b = 10;
    CC6IC = CC6IC | 0x80;
    P2 = P2 & 0xffbf;
    DAT_00fd88 = DAT_00fd88 | 0x20;
  }
  if (((DAT_00fd88 & 0x4000) != 0) && ((ushort)(T1 - DAT_00f716) < 0x178)) {
    CCM1 = CCM1 & 0xfff;
    DAT_00cd2c = 10;
    CC7IC = CC7IC | 0x80;
    P2 = P2 & 0xff7f;
    DAT_00fd88 = DAT_00fd88 | 0x40;
  }
  if (((DAT_00fd88 & 0x8000) != 0) && ((ushort)(T1 - DAT_00f718) < 0x178)) {
    CCM1 = CCM1 | 0xf0;
    DAT_00cd2d = 10;
    CC5IC = CC5IC | 0x80;
    P2 = P2 & 0xffdf;
    DAT_00fd88 = DAT_00fd88 | 0x80;
  }
  return;
}


/* ---- disassembly ----
0a1686  scxt 0xfe10,#0xf318
0a168a  atomic #0x1
0a168c  bfldh 0xff10,#0xf0,#0x90
0a1690  nop
0a1692  mov 0xff40,#0x0
0a1696  jnb 0xfd88.0xc,0x0a16b8
0a169a  mov r0,0xfe52
0a169e  sub r0,0xf712
0a16a2  cmp r0,#0x177
0a16a6  jmpr cc_UGT,0x0a16b8
0a16a8  bfldl 0xff54,#0x0,#0xf
0a16ac  movb RL0,#0xa
0a16ae  movb 0xcd2a,RL0
0a16b2  bset 0xff80.0x7
0a16b4  bclr 0xffc0.0x4
0a16b6  bset 0xfd88.0x4
0a16b8  LAB_0a16b8: jnb 0xfd88.0xd,0x0a16da
0a16bc  mov r0,0xfe52
0a16c0  sub r0,0xf714
0a16c4  cmp r0,#0x177
0a16c8  jmpr cc_UGT,0x0a16da
0a16ca  bfldh 0xff54,#0xf,#0x0
0a16ce  movb RL0,#0xa
0a16d0  movb 0xcd2b,RL0
0a16d4  bset 0xff84.0x7
0a16d6  bclr 0xffc0.0x6
0a16d8  bset 0xfd88.0x5
0a16da  LAB_0a16da: jnb 0xfd88.0xe,0x0a16fc
0a16de  mov r0,0xfe52
0a16e2  sub r0,0xf716
0a16e6  cmp r0,#0x177
0a16ea  jmpr cc_UGT,0x0a16fc
0a16ec  bfldh 0xff54,#0xf0,#0x0
0a16f0  movb RL0,#0xa
0a16f2  movb 0xcd2c,RL0
0a16f6  bset 0xff86.0x7
0a16f8  bclr 0xffc0.0x7
0a16fa  bset 0xfd88.0x6
0a16fc  LAB_0a16fc: jnb 0xfd88.0xf,0x0a171e
0a1700  mov r0,0xfe52
0a1704  sub r0,0xf718
0a1708  cmp r0,#0x177
0a170c  jmpr cc_UGT,0x0a171e
0a170e  bfldl 0xff54,#0x0,#0xf0
0a1712  movb RL0,#0xa
0a1714  movb 0xcd2d,RL0
0a1718  bset 0xff82.0x7
0a171a  bclr 0xffc0.0x5
0a171c  bset 0xfd88.0x7
0a171e  LAB_0a171e: pop 0xfe10
0a1720  reti
*/
