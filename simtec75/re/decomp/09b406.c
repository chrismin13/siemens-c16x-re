// nvm_calram_copy @ 09b406  (102 bytes)

/* copies 0xEFF0 bytes (0x70000..0x7EFEF) to overlay RAM (page 0x14 addr 0x8000, ADDRSEL2=0x405),
   restores DPP0=0x1C/DPP2=0x24/ADDRSEL2=0x402 */

void nvm_calram_copy(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  undefined1 auStack_2 [2];
  
  uVar1 = 0;
  uVar4 = 0;
  sVar5 = -0x1010;
  while( true ) {
    *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(uVar1 + 2 & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)(uVar4 + 2 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(uVar1 + 4 & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)(uVar4 + 4 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(uVar1 + 6 & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)(uVar4 + 6 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(uVar1 + 8 & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)(uVar4 + 8 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(uVar1 + 10 & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)(uVar4 + 10 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000);
    uVar2 = uVar1 + 0xe;
    *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(uVar1 + 0xc & 0x3fff) + 0x70000);
    uVar3 = uVar4 + 0xe;
    *(undefined2 *)((uint3)(uVar4 + 0xc & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000);
    uVar1 = uVar1 + 0x10;
    *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(uVar2 & 0x3fff) + 0x70000);
    uVar4 = uVar4 + 0x10;
    *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)((ushort)auStack_2 & 0x3fff) + 0x70000);
    sVar5 = sVar5 + -0x10;
    if (sVar5 == 0) break;
    if (uVar1 == 0x4000) {
      uVar1 = 0;
      uVar4 = 0;
    }
  }
  DPP0 = 0x1c;
  DPP2 = 0x24;
  ADDRSEL2 = 0x402;
  return;
}


/* ---- disassembly ----
09b406  sub r0,#0x2
09b408  mov r4,r0
09b40a  mov 0xfe1a,#0x405
09b40e  mov 0xfe00,#0x1c
09b412  mov 0xfe04,#0x14
09b416  mov r12,#0x0
09b418  mov r13,#0x8000
09b41c  mov r14,#0xeff0
09b420  LAB_09b420: mov [r4],[r12+]
09b422  mov [r13+],[r4]
09b424  mov [r4],[r12+]
09b426  mov [r13+],[r4]
09b428  mov [r4],[r12+]
09b42a  mov [r13+],[r4]
09b42c  mov [r4],[r12+]
09b42e  mov [r13+],[r4]
09b430  mov [r4],[r12+]
09b432  mov [r13+],[r4]
09b434  mov [r4],[r12+]
09b436  mov [r13+],[r4]
09b438  mov [r4],[r12+]
09b43a  mov [r13+],[r4]
09b43c  mov [r4],[r12+]
09b43e  mov [r13+],[r4]
09b440  sub r14,#0x10
09b444  jmpr cc_EQ,0x09b45c
09b446  cmp r12,#0x4000
09b44a  jmpr cc_NE,0x09b420
09b44c  mov r12,#0x0
09b44e  mov r13,#0x8000
09b452  sub 0xfe00,0xff1e
09b456  sub 0xfe04,0xff1e
09b45a  jmpr cc_UC,0x09b420
09b45c  LAB_09b45c: mov 0xfe00,#0x1c
09b460  mov 0xfe04,#0x24
09b464  mov 0xfe1a,#0x402
09b468  add r0,#0x2
09b46a  rets
*/
