// misf_dtc_kl15_clear @ 0cbc7e  (32 bytes)

/* KL15-on (0ddb62): clears misfire enable flags 0xFD54.14/.15, 0xFD56.0 and resets DTCs 0x79..0x7B
   via 0ae63c */

void misf_dtc_kl15_clear(void)

{
  ushort uVar1;
  
  uVar1 = v_misf_flags_a;
  v_misf_flags_a = uVar1 & 0xbfff;
  uVar1 = v_misf_flags_a;
  v_misf_flags_a = uVar1 & 0x7fff;
  uVar1 = v_misf_flags_b;
  v_misf_flags_b = uVar1 & 0xfffe;
  obd_fault_status_clr(0x79);
  obd_fault_status_clr(0x7a);
  obd_fault_status_clr(0x7b);
  return;
}


/* ---- disassembly ----
0cbc7e  bclr 0xfd54.0xe
0cbc80  bclr 0xfd54.0xf
0cbc82  bclr 0xfd56.0x0
0cbc84  mov r12,#0x79
0cbc88  calls 0x0ae63c
0cbc8c  mov r12,#0x7a
0cbc90  calls 0x0ae63c
0cbc94  mov r12,#0x7b
0cbc98  calls 0x0ae63c
0cbc9c  rets
*/
