// diag_ae_cpid20 @ 0b949e  (126 bytes)

/* Tester $AE value controls, value kept in 0xC8EA+bit. CPID 20: opens the throttle to value x 64
   counts (cap cal 707ea), engine stopped, above 0xAE refused (E3). CPID 22/01,02,04,08: stops the
   fuel of cylinder 1, 2, 3, 4 at idle (CD26). CPID 26/10: purge valve duty value/255 at idle.
   Leaving idle ends CPID 22 with E3 16 07. Also ends on AE 00 or 5 s without the tester. Stores
   nothing */

void diag_ae_cpid20(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined4 uVar3;
  
  uVar2 = DAT_00d0f8;
  uVar1 = DAT_00d0f6;
  (&DAT_00c8ea)[*(byte *)((uint3)((ushort)DAT_00c739 * 10) + 0x91798)] = DAT_00c73a;
  if (DAT_00c736 == '\a') {
    DAT_00d352 = DAT_00d352 | uVar1;
    DAT_00d354 = DAT_00d354 | uVar2;
    uVar3 = lib_bitset_u32(0,0,0);
    uVar1 = uVar1 & (ushort)uVar3 | uVar2 & (ushort)((uint)uVar3 >> 0x10);
    if ((uVar1 != 0) && (0xae < DAT_00c73a)) {
      diag_devctl_abort_e3(uVar1);
      return;
    }
  }
  else {
    if (DAT_00c736 == '\0') {
      DAT_00d352 = DAT_00d352 & ~uVar1;
      DAT_00d354 = DAT_00d354 & ~uVar2;
      return;
    }
    v_diag_nrc = 0x31;
    diag_devctl_stop_all();
  }
  return;
}


/* ---- disassembly ----
0b949e  mov r12,0xd0f6
0b94a2  mov r13,0xd0f8
0b94a6  movb RL1,0xc73a
0b94aa  movbz r14,0xc739
0b94ae  mov r15,r14
0b94b0  shl r15,#0x2
0b94b2  add r15,r14
0b94b4  shl r15,#0x1
0b94b6  movb RL2,[r15+#0x9798]
0b94ba  movbz r14,RL2
0b94bc  movb [r14+#0xc8ea],RL1
0b94c0  movb RL1,0xc736
0b94c4  cmpb RL1,#0x7
0b94c6  jmpr cc_NE,0x0b94fa
0b94c8  or 0xd352,r12
0b94cc  or 0xd354,r13
0b94d0  mov [-r0],r12
0b94d2  mov [-r0],r13
0b94d4  mov r12,#0x0
0b94d6  mov r13,#0x0
0b94d8  mov r14,#0x0
0b94da  calls 0x0ae07a
0b94de  mov r13,[r0+]
0b94e0  mov r12,[r0+]
0b94e2  and r12,r4
0b94e4  and r13,r5
0b94e6  or r12,r13
0b94e8  jmpr cc_EQ,0x0b951a
0b94ea  movb RL1,0xc73a
0b94ee  cmpb RL1,#0xae
0b94f2  jmpr cc_ULE,0x0b951a
0b94f4  calls 0x0ae094
0b94f8  rets
0b94fa  LAB_0b94fa: movb RL1,0xc736
0b94fe  jmpr cc_NE,0x0b950e
0b9500  cpl r12
0b9502  cpl r13
0b9504  and 0xd352,r12
0b9508  and 0xd354,r13
0b950c  rets
0b950e  LAB_0b950e: movb RL1,#0x31
0b9512  movb 0xf435,RL1
0b9516  calls 0x0b908a
0b951a  LAB_0b951a: rets
*/
