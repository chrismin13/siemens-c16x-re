// diag_ae_cpid21_20 @ 0b95ca  (114 bytes)

/* Tester $AE 21/20: takes four values (D35E, D35C, C8FB, C8FC) and sets FD4A.1, but no instruction
   reads any of them, so nothing happens. Needs factory test mode, so refused on this car anyway */

void diag_ae_cpid21_20(void)

{
  (&DAT_00c8ea)[*(byte *)((uint3)((ushort)DAT_00c739 * 10) + 0x91798)] = DAT_00c73a;
  if (DAT_00c736 == '\a') {
    DAT_00d35e = lib_mul_u16_shrn_sat(DAT_00c73a,0xc411,0xb);
    DAT_00d35c = lib_mul_u16_shrn_sat(DAT_00c73b,0xc411,0xb);
    DAT_00c8fb = DAT_00c73c;
    DAT_00c8fc = DAT_00c73e;
    v_diag_ign_flags = v_diag_ign_flags | 2;
    return;
  }
  if (DAT_00c736 != '\0') {
    v_diag_nrc = 0x31;
    diag_devctl_stop_all();
    return;
  }
  v_diag_ign_flags = v_diag_ign_flags & 0xfffd;
  return;
}


/* ---- disassembly ----
0b95ca  movb RL1,0xc73a
0b95ce  movbz r12,0xc739
0b95d2  mov r13,r12
0b95d4  shl r13,#0x2
0b95d6  add r13,r12
0b95d8  shl r13,#0x1
0b95da  movb RL2,[r13+#0x9798]
0b95de  movbz r12,RL2
0b95e0  movb [r12+#0xc8ea],RL1
0b95e4  movb RL1,0xc736
0b95e8  cmpb RL1,#0x7
0b95ea  jmpr cc_NE,0x0b9624
0b95ec  movbz r12,0xc73a
0b95f0  mov r13,#0xc411
0b95f4  mov r14,#0xb
0b95f6  calls 0x0a4b52
0b95fa  mov 0xd35e,r4
0b95fe  movbz r12,0xc73b
0b9602  mov r13,#0xc411
0b9606  mov r14,#0xb
0b9608  calls 0x0a4b52
0b960c  mov 0xd35c,r4
0b9610  movb RL1,0xc73c
0b9614  movb 0xc8fb,RL1
0b9618  movb RL2,0xc73e
0b961c  movb 0xc8fc,RL2
0b9620  bset 0xfd4a.0x1
0b9622  rets
0b9624  LAB_0b9624: movb RL1,0xc736
0b9628  jmpr cc_NE,0x0b962e
0b962a  bclr 0xfd4a.0x1
0b962c  rets
0b962e  LAB_0b962e: movb RL1,#0x31
0b9632  movb 0xf435,RL1
0b9636  calls 0x0b908a
0b963a  rets
*/
