// mon_cnt_inc @ 0a4f16  (58 bytes)

/* complement-checked byte debounce counter [R12]/~[R13] += R14 clamped at R15; PSW.USR0=1 when
   limit reached; mismatch sets 0xFD94.7/clears 0xFDFE.11 */

void mon_cnt_inc(ushort param_1,ushort param_2,short param_3,ushort param_4)

{
  byte bVar1;
  ushort uVar2;
  
  if (*(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) !=
      (byte)~*(byte *)((uint3)(param_2 & 0x3fff) + 0x70000)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  uVar2 = (ushort)*(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) + param_3;
  if (param_4 <= uVar2) {
    uVar2 = param_4;
  }
  bVar1 = (byte)uVar2;
  *(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) = bVar1;
  *(byte *)((uint3)(param_2 & 0x3fff) + 0x70000) = ~bVar1;
  if (*(byte *)((uint3)(param_1 & 0x3fff) + 0x70000) != bVar1) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  PSW = PSW & 0xffbf | ((PSW & 8) >> 3 ^ 1) << 6;
  return;
}


/* ---- disassembly ----
0a4f16  movb RL1,[r12]
0a4f18  movbz r2,RL1
0a4f1a  movb RL1,[r12]
0a4f1c  movb RL3,[r13]
0a4f1e  cplb RL3
0a4f20  cmpb RL1,RL3
0a4f22  jmpr cc_EQ,0x0a4f28
0a4f24  bset 0xfd94.0x7
0a4f26  bclr 0xfdfe.0xb
0a4f28  LAB_0a4f28: add r2,r14
0a4f2a  cmp r2,r15
0a4f2c  jmpr cc_NC,0x0a4f32
0a4f2e  movb RL1,#0x0
0a4f30  jmpr cc_UC,0x0a4f36
0a4f32  LAB_0a4f32: mov r2,r15
0a4f34  movb RL1,#0x1
0a4f36  LAB_0a4f36: movb [r12],RL2
0a4f38  movb RL3,RL2
0a4f3a  cplb RL3
0a4f3c  movb [r13],RL3
0a4f3e  movb RL3,[r12]
0a4f40  cmpb RL3,RL2
0a4f42  jmpr cc_EQ,0x0a4f48
0a4f44  bset 0xfd94.0x7
0a4f46  bclr 0xfdfe.0xb
0a4f48  LAB_0a4f48: cmpb RL1,#0x0
0a4f4a  bmovn 0xff10.0x6,0xff10.0x3
0a4f4e  rets
*/
