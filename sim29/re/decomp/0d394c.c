// FUN_0d394c @ 0d394c  (40 bytes)

void FUN_0d394c(void)

{
  if (DAT_00f3fa < 8) {
                    /* WARNING: Could not emulate address calculation at 0x0d395c */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)((ushort)DAT_00f3fa * 2 + 0x78d2 & 0x3fff) | 0xd0000))();
    return;
  }
  DAT_00f3fa = DAT_00f3fa + 1;
  if (9 < DAT_00f3fa) {
    DAT_00f3fa = 0;
  }
  return;
}


/* ---- disassembly ----
0d394c  movb RL4,0xf3fa
0d3950  cmpb RL4,#0x7
0d3952  jmpr cc_UGT,0x0d3988
0d3954  movbz r4,RL4
0d3956  shl r4,#0x1
0d3958  add r4,#0x78d2
0d395c  mov r4,[r4]
0d395e  jmpi cc_UC,[r4]
0d3988  LAB_0d3988: subb 0xf3fa,0xff1e
0d398c  movb RL4,0xf3fa
0d3990  cmpb RL4,#0xa
0d3994  jmpr cc_C,0x0d399a
0d3996  movb 0xf3fa,0xff1c
0d399a  LAB_0d399a: rets
*/
