// misf_adapt_nvm_clear @ 0c9d10  (68 bytes)

/* Cold/NVM reset (0dde54): clears flywheel segment-error NVM adaptation 0xC344..0xC34C,
   accumulators 0xD128..0xD132, flags 0xFDF6.11/.12, and lifetime rev counter 0xC350:0xC352 */

void misf_adapt_nvm_clear(void)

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
0c9d10  mov [-r0],r6
0c9d12  movb RL6,#0x0
0c9d14  LAB_0c9d14: mov r4,#0x0
0c9d16  movbz r13,RL6
0c9d18  shl r13,#0x1
0c9d1a  mov [r13+#0xc344],r4
0c9d1e  mov [r13+#0xc348],r4
0c9d22  mov r5,#0x0
0c9d24  movbz r12,RL6
0c9d26  shl r12,#0x2
0c9d28  mov [r12+#0xd128],r4
0c9d2c  mov [r12+#0xd12a],r5
0c9d30  mov [r12+#0xd130],r4
0c9d34  mov [r12+#0xd132],r5
0c9d38  mov [r13+#0xc34c],r4
0c9d3c  addb RL6,#0x1
0c9d3e  movbz r4,RL6
0c9d40  cmp r4,#0x1
0c9d42  jmpr cc_SLE,0x0c9d14
0c9d44  bclr 0xfdf6.0xb
0c9d46  bclr 0xfdf6.0xc
0c9d48  mov 0xc350,0xff1c
0c9d4c  mov 0xc352,0xff1c
0c9d50  mov r6,[r0+]
0c9d52  rets
*/
