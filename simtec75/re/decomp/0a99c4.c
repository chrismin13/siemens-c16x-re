// ccp_exchange_id_copy @ 0a99c4  (44 bytes)

/* CCP command EXCHANGE_ID: puts the identification of the ECU together at 0xCF32 to 0xCF55 and
   returns its length, 36 bytes. Piece list at program 0x90602: program 0x905FF (1), calibration
   0x70008 (6), program 0x90056 (6), services 0xC1A7 (1), the 4 tool bytes 0xC300, calibration
   0x70000 (8), program 0x9004E (8), program 0x90600 (2) (0a99c4). Dormant here */

char ccp_exchange_id_copy(ushort param_1)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  char cVar4;
  ushort uVar5;
  
  cVar4 = '\0';
  uVar3 = 0x8602;
  sVar1 = c_air_puls_max_dload;
  while (sVar1 != 0) {
    uVar5 = *(ushort *)((uint3)(uVar3 & 0x3fff) + 0x70000);
    for (sVar1 = *(short *)((uint3)(uVar3 + 2 & 0x3fff) + 0x70000); sVar1 != 0; sVar1 = sVar1 + -1)
    {
      uVar2 = uVar5 & 0x3fff;
      uVar5 = uVar5 + 1;
      *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0x70000) = *(undefined1 *)((uint3)uVar2 + 0x70000)
      ;
      param_1 = param_1 + 1;
      cVar4 = cVar4 + '\x01';
    }
    sVar1 = *(short *)((uint3)(uVar3 + 6 & 0x3fff) + 0x70000);
    uVar3 = uVar3 + 4;
  }
  return cVar4;
}


/* ---- disassembly ----
0a99c4  mov r13,#0x8602
0a99c8  mov r1,#0x0
0a99ca  mov r14,[r13+#0x2]
0a99ce  jmpr cc_EQ,0x0a99ec
0a99d0  LAB_0a99d0: mov r15,[r13]
0a99d2  mov r14,[r13+#0x2]
0a99d6  jmpr cc_EQ,0x0a99e4
0a99d8  LAB_0a99d8: movb RL2,[r15+]
0a99da  movb [r12],RL2
0a99dc  add r12,#0x1
0a99de  add r1,#0x1
0a99e0  sub r14,#0x1
0a99e2  jmpr cc_NE,0x0a99d8
0a99e4  LAB_0a99e4: add r13,#0x4
0a99e6  mov r14,[r13+#0x2]
0a99ea  jmpr cc_NE,0x0a99d0
0a99ec  LAB_0a99ec: movb RL4,RL1
0a99ee  rets
*/
