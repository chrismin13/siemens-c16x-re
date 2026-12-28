// obd_misf_emiss2_mon_done @ 0c9322  (102 bytes)

/* called by 0c6b3a after subsequent 1000-rev windows: sets test-ran bit 0x20 on 0xE22A[0..3]+4 and
   v_flt_id_state[0x26..0x29], clears v_flt_not_complete if not stored */

void obd_misf_emiss2_mon_done(void)

{
  byte bVar1;
  ushort uVar2;
  byte bVar3;
  
  bVar3 = 0;
  do {
    uVar2 = (ushort)bVar3 * 6 + 0xe22e;
    *(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) | 0x20;
    bVar1 = *(byte *)((uint3)bVar3 + 0x91fa2);
    uVar2 = (ushort)bVar1 * 2 + 0xe24e;
    *(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) | 0x20;
    uVar2 = (ushort)(bVar1 >> 4) * 2;
    if ((*(ushort *)((int3)&v_flt_present_bits + (uint3)uVar2) & 1 << (ushort)(bVar1 & 0xf)) == 0) {
      uVar2 = uVar2 + 0xe1d0;
      *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x70000) & ~(1 << (bVar1 & 0xf));
    }
    bVar3 = bVar3 + 1;
  } while (bVar3 < 4);
  return;
}


/* ---- disassembly ----
0c9322  movb RL1,#0x0
0c9324  LAB_0c9324: mov r12,#0xe22e
0c9328  movbz r13,RL1
0c932a  mov r14,r13
0c932c  shl r14,#0x2
0c932e  sub r14,r13
0c9330  shl r14,#0x1
0c9332  add r12,r14
0c9334  movb RL2,[r12]
0c9336  bset r2.0x5
0c9338  movb [r12],RL2
0c933a  movbz r12,RL1
0c933c  movb RL2,[r12+#0x9fa2]
0c9340  mov r12,#0xe24e
0c9344  movbz r13,RL2
0c9346  shl r13,#0x1
0c9348  add r12,r13
0c934a  movb RL3,[r12]
0c934c  bset r3.0x5
0c934e  movb [r12],RL3
0c9350  movbz r3,RL2
0c9352  shr r3,#0x4
0c9354  mov r12,r3
0c9356  shl r12,#0x1
0c9358  mov r13,[r12+#0xfd9e]
0c935c  movb RL3,#0xf
0c935e  andb RL3,RL2
0c9360  movbz r14,RL3
0c9362  mov r15,#0x1
0c9364  shl r15,r14
0c9366  and r13,r15
0c9368  jmpr cc_NE,0x0c9380
0c936a  mov r13,#0xe1d0
0c936e  add r13,r12
0c9370  mov r12,[r13]
0c9372  and r2,#0xf
0c9376  mov r14,#0x1
0c9378  shl r14,r2
0c937a  cpl r14
0c937c  and r12,r14
0c937e  mov [r13],r12
0c9380  LAB_0c9380: addb RL1,#0x1
0c9382  cmpb RL1,#0x4
0c9384  jmpr cc_C,0x0c9324
0c9386  rets
*/
