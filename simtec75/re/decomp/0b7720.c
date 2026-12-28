// obd_fault_mil_cond @ 0b7720  (70 bytes)

/* Tells whether a memory slot asks for the engine warning lamp: 1 if its symptom has flag 0x02
   without 0x20, or has both and its trip count (+7) has reached the number in the fault record
   (+7); else 0. Used by 0b6f18, 0b71b0, 0b73a8, 0b7816, 0c8ff2 and 0ccd46 */

undefined1 obd_fault_mil_cond(ushort param_1)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  uVar4 = 0;
  uVar3 = (param_1 & 0xff) << 5;
  sVar1 = *(short *)((uint3)(byte)(&v_flt_tab)[uVar3] * 8 + 0x90e90);
  bVar2 = *(byte *)((uint3)(sVar1 + 0xf + (ushort)*(byte *)((int3)&DAT_00d1fc + (uint3)uVar3) &
                           0x3fff) + 0x70000) & 0x22;
  if ((bVar2 == 2) ||
     ((bVar2 == 0x22 && ((&DAT_00d201)[uVar3] == *(char *)((uint3)(sVar1 + 7U & 0x3fff) + 0x70000)))
     )) {
    uVar4 = 1;
  }
  return uVar4;
}


/* ---- disassembly ----
0b7720  movb RL2,#0x0
0b7722  mov r3,r12
0b7724  movbz r13,RL3
0b7726  shl r13,#0x5
0b7728  movb RL1,[r13+#0xd1fa]
0b772c  movbz r14,RL1
0b772e  shl r14,#0x3
0b7730  mov r12,[r14+#0x8e90]
0b7734  movb RL3,[r13+#0xd1fc]
0b7738  movbz r14,RL3
0b773a  mov r15,r12
0b773c  add r15,#0xf
0b7740  add r15,r14
0b7742  movb RL1,[r15]
0b7744  movbz r14,RL1
0b7746  and r14,#0x22
0b774a  cmp r14,#0x2
0b774c  jmpr cc_EQ,0x0b7760
0b774e  cmp r14,#0x22
0b7752  jmpr cc_NE,0x0b7762
0b7754  movb RL1,[r13+#0xd201]
0b7758  movb RL3,[r12+#0x7]
0b775c  cmpb RL1,RL3
0b775e  jmpr cc_NE,0x0b7762
0b7760  LAB_0b7760: movb RL2,#0x1
0b7762  LAB_0b7762: movb RL4,RL2
0b7764  rets
*/
