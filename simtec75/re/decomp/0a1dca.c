// io_isr_cc23_rpm_out @ 0a1dca  (56 bytes)

/* ISR CC23 (T7 tooth compare): toggles P8.7 every 15 teeth (CC23 += 15 mod 120): square-wave
   engine-speed output, 2 periods per revolution (tach/TD signal), started at sync on tooth 31/91 */

void io_isr_cc23_rpm_out(void)

{
  undefined1 *puVar1;
  
  if ((P8 & 0x80) == 0) {
    puVar1 = (undefined1 *)((short)CC23 + 0xf);
    if (0x78 < puVar1) {
      puVar1 = (undefined1 *)((short)CC23 + -0x69);
    }
  }
  else {
    puVar1 = (undefined1 *)((short)CC23 + 0xf);
    if ((undefined1 *)((short)&DAT_070077 + 1) < puVar1) {
      puVar1 = (undefined1 *)((short)CC23 + -0x69);
    }
  }
  CC23 = puVar1;
  return;
}


/* ---- disassembly ----
0a1dca  scxt 0xfe10,#0xf330
0a1dce  nop
0a1dd0  jb 0xffd4.0x7,0x0a1de8
0a1dd4  mov r0,0xfe6e
0a1dd8  add r0,#0xf
0a1ddc  cmp r0,#0x78
0a1de0  jmpr cc_ULE,0x0a1dfa
0a1de2  sub r0,#0x78
0a1de6  jmpr cc_UC,0x0a1dfa
0a1de8  LAB_0a1de8: mov r0,0xfe6e
0a1dec  add r0,#0xf
0a1df0  cmp r0,#0x78
0a1df4  jmpr cc_ULE,0x0a1dfa
0a1df6  sub r0,#0x78
0a1dfa  LAB_0a1dfa: mov 0xfe6e,r0
0a1dfe  pop 0xfe10
0a1e00  caseD_ec: reti
*/
