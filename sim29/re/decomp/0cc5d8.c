// sys_wdm_qa_cnt_inc @ 0cc5d8  (38 bytes)

/* Level-3 WDM Q/A self-test byte debounce increment helper (+R14 clamped to R15, PSW.USR0=limit;
   S75 counterpart of mon_cnt_inc) */

void sys_wdm_qa_cnt_inc(ushort param_1,short param_2,ushort param_3)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = (ushort)*(byte *)((uint3)(param_1 & 0x3fff) + 0xf0000) + param_2;
  if (param_3 <= uVar3) {
    uVar3 = param_3;
  }
  *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) = (char)uVar3;
  uVar1 = PSW;
  uVar3 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  return;
}


/* ---- disassembly ----
0cc5d8  mov [-r0],r9
0cc5da  mov [-r0],r6
0cc5dc  movb RL4,[r12]
0cc5de  movbz r9,RL4
0cc5e0  add r9,r14
0cc5e2  cmp r9,r15
0cc5e4  jmpr cc_NC,0x0cc5ea
0cc5e6  movb RL6,#0x0
0cc5e8  jmpr cc_UC,0x0cc5ee
0cc5ea  LAB_0cc5ea: mov r9,r15
0cc5ec  movb RL6,#0x1
0cc5ee  LAB_0cc5ee: mov r4,r9
0cc5f0  movb [r12],RL4
0cc5f2  cmpb RL6,#0x0
0cc5f4  bmovn 0xff10.0x6,0xff10.0x3
0cc5f8  mov r6,[r0+]
0cc5fa  mov r9,[r0+]
0cc5fc  rets
*/
