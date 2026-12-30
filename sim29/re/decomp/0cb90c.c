// misf_test_fuel_cut_set @ 0cb90c  (70 bytes)

/* Sets per-cylinder fuel-cut mask 0xF6CA from shift register 0xF6D0 when 0xF227C!=0 (called by
   0cb64e) */

void misf_test_fuel_cut_set(ushort param_1)

{
  ushort uVar1;
  short sVar2;
  
  sVar2 = (ushort)DAT_00f3f3 - (param_1 & 0xff);
  if (sVar2 < 0) {
    sVar2 = sVar2 + 4;
  }
  if (DAT_0f227c != '\0') {
    uVar1 = DAT_00f6d0;
    if ((1 << (param_1 & 0xff) & uVar1) != 0) {
      uVar1 = DAT_00f6ca;
      DAT_00f6ca = uVar1 | 1 << sVar2;
      return;
    }
    uVar1 = DAT_00f6ca;
    DAT_00f6ca = uVar1 & ~(1 << sVar2);
    return;
  }
  DAT_00f6ca = 0;
  return;
}


/* ---- disassembly ----
0cb90c  movbz r13,0xf3f3
0cb910  mov r4,r12
0cb912  movbz r4,RL4
0cb914  sub r13,r4
0cb916  mov r4,r13
0cb918  cmp r4,#0x0
0cb91a  jmpr cc_SGE,0x0cb91e
0cb91c  add r13,#0x4
0cb91e  LAB_0cb91e: mov r4,#0x1
0cb920  shl r4,r13
0cb922  mov r13,r4
0cb924  movb RL4,0x227c
0cb928  cmpb RL4,#0x0
0cb92a  jmpr cc_EQ,0x0cb94c
0cb92c  mov r5,r12
0cb92e  movbz r4,RL5
0cb930  mov r5,#0x1
0cb932  shl r5,r4
0cb934  and r5,0xf6d0
0cb938  cmp r5,#0x0
0cb93a  jmpr cc_EQ,0x0cb942
0cb93c  or 0xf6ca,r13
0cb940  rets
0cb942  LAB_0cb942: mov r4,r13
0cb944  cpl r4
0cb946  and 0xf6ca,r4
0cb94a  rets
0cb94c  LAB_0cb94c: mov 0xf6ca,0xff1c
0cb950  rets
*/
