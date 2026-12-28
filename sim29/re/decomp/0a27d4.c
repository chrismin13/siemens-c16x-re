// FUN_0a27d4 @ 0a27d4  (50 bytes)

void FUN_0a27d4(void)

{
  short sVar1;
  ushort uVar2;
  char cVar3;
  
  cVar3 = FUN_09f2f4(0);
  if (cVar3 == '\x01') {
    DAT_00c170 = 0x71;
    sVar1 = DAT_00c0f6;
    DAT_00c171 = *(undefined1 *)(uint3)(sVar1 + 1);
    uVar2 = DAT_00fd06;
    DAT_00fd06 = uVar2 | 0x20;
  }
  else {
    DAT_00c061 = 0x22;
  }
  return;
}


/* ---- disassembly ----
0a27d4  mov [-r0],r6
0a27d6  mov r12,#0x0
0a27d8  calls 0x09f2f4
0a27dc  movb RL6,RL4
0a27de  cmpb RL6,#0x1
0a27e0  jmpr cc_NE,0x0a27fa
0a27e2  movb RL4,#0x71
0a27e6  movb 0xc170,RL4
0a27ea  mov r4,0xc0f6
0a27ee  movb RL5,[r4+#0x1]
0a27f2  movb 0xc171,RL5
0a27f6  bset 0xfd06.0x5
0a27f8  jmpr cc_UC,0x0a2802
0a27fa  LAB_0a27fa: movb RL4,#0x22
0a27fe  movb 0xc061,RL4
0a2802  LAB_0a2802: mov r6,[r0+]
0a2804  rets
*/
