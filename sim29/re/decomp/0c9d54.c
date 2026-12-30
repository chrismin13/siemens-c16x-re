// misf_adapt_diag_clear @ 0c9d54  (68 bytes)

/* Diag reset (09b054) & sub-seg fault (0cbd00): clears flywheel segment-error adaptation & rev
   counters (identical to 0c9d10) */

void misf_adapt_diag_clear(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = 0;
  do {
    (&v_misf_fw_adapt_a_nvm)[bVar2] = 0;
    (&v_misf_fw_adapt_b_nvm)[bVar2] = 0;
    (&DAT_00d128)[(uint3)bVar2 * 2] = 0;
    (&DAT_00d12a)[(uint3)bVar2 * 2] = 0;
    (&DAT_00d130)[(uint3)bVar2 * 2] = 0;
    (&DAT_00d132)[(uint3)bVar2 * 2] = 0;
    (&DAT_00c34c)[bVar2] = 0;
    bVar2 = bVar2 + 1;
  } while (bVar2 < 2);
  uVar1 = v_ign_coil_fault_flags;
  v_ign_coil_fault_flags = uVar1 & 0xf7ff;
  uVar1 = v_ign_coil_fault_flags;
  v_ign_coil_fault_flags = uVar1 & 0xefff;
  v_misf_rev_cnt_32 = 0;
  DAT_00c352 = 0;
  return;
}


/* ---- disassembly ----
0c9d54  mov [-r0],r6
0c9d56  movb RL6,#0x0
0c9d58  LAB_0c9d58: mov r4,#0x0
0c9d5a  movbz r13,RL6
0c9d5c  shl r13,#0x1
0c9d5e  mov [r13+#0xc344],r4
0c9d62  mov [r13+#0xc348],r4
0c9d66  mov r5,#0x0
0c9d68  movbz r12,RL6
0c9d6a  shl r12,#0x2
0c9d6c  mov [r12+#0xd128],r4
0c9d70  mov [r12+#0xd12a],r5
0c9d74  mov [r12+#0xd130],r4
0c9d78  mov [r12+#0xd132],r5
0c9d7c  mov [r13+#0xc34c],r4
0c9d80  addb RL6,#0x1
0c9d82  movbz r4,RL6
0c9d84  cmp r4,#0x1
0c9d86  jmpr cc_SLE,0x0c9d58
0c9d88  bclr 0xfdf6.0xb
0c9d8a  bclr 0xfdf6.0xc
0c9d8c  mov 0xc350,0xff1c
0c9d90  mov 0xc352,0xff1c
0c9d94  mov r6,[r0+]
0c9d96  rets
*/
