// sys_wdm_qa_deb_inc @ 0c7362  (30 bytes)

/* increments byte counter *R12 by R13 clamped to limit R14; returns PSW.USR0=1 when limit reached
    */

void sys_wdm_qa_deb_inc(ushort param_1,short param_2,ushort param_3)

{
  ushort uVar1;
  
  uVar1 = (ushort)*(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) + param_2;
  if (param_3 <= uVar1) {
    uVar1 = param_3;
  }
  *(char *)((uint3)(param_1 & 0x3fff) + 0x70000) = (char)uVar1;
  PSW = PSW & 0xffbf | ((PSW & 8) >> 3 ^ 1) << 6;
  return;
}


/* ---- disassembly ----
0c7362  movb RL1,[r12]
0c7364  movbz r13,RL1
0c7366  add r13,r14
0c7368  cmp r13,r15
0c736a  jmpr cc_NC,0x0c7370
0c736c  movb RL1,#0x0
0c736e  jmpr cc_UC,0x0c7374
0c7370  LAB_0c7370: mov r13,r15
0c7372  movb RL1,#0x1
0c7374  LAB_0c7374: mov r2,r13
0c7376  movb [r12],RL2
0c7378  cmpb RL1,#0x0
0c737a  bmovn 0xff10.0x6,0xff10.0x3
0c737e  rets
*/
