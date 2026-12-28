// ign_coil_diag_init @ 0ba0bc  (48 bytes)

/* Resets the coil check: per coil the event counter 0xC907, bad-spark counter 0xC90B and retry
   counter 0xC90F to 0, both masks 0xC913 and 0xC918 to 0, coil-cut bits FD88.0 to .3 off, and the
   smoothing weight 0xC915 of the feedback time to 0x7F (half new value, half old) */

void ign_coil_diag_init(void)

{
  ushort uVar1;
  
  DAT_00c915 = 0x7f;
  uVar1 = 0;
  do {
    (&v_coil_retry_cnt)[uVar1] = 0;
    (&v_coil_fault_cnt)[uVar1] = 0;
    (&v_coil_retry_wait)[uVar1] = 0;
    uVar1 = uVar1 + 1;
  } while (uVar1 < 4);
  v_coil_fault_mask = 0;
  DAT_00fd88 = DAT_00fd88 & 0xfff0;
  v_coil_cut_mask = 0;
  return;
}


/* ---- disassembly ----
0ba0bc  movb RL1,#0x7f
0ba0c0  movb 0xc915,RL1
0ba0c4  mov r12,#0x0
0ba0c6  LAB_0ba0c6: movb RL1,#0x0
0ba0c8  movb [r12+#0xc907],RL1
0ba0cc  movb [r12+#0xc90b],RL1
0ba0d0  movb [r12+#0xc90f],RL1
0ba0d4  add r12,#0x1
0ba0d6  cmp r12,#0x4
0ba0d8  jmpr cc_C,0x0ba0c6
0ba0da  movb 0xc918,0xff1c
0ba0de  bclr 0xfd88.0x0
0ba0e0  bclr 0xfd88.0x1
0ba0e2  bclr 0xfd88.0x2
0ba0e4  bclr 0xfd88.0x3
0ba0e6  movb 0xc913,0xff1c
0ba0ea  rets
*/
