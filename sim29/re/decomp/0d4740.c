// fuel_bank_mask_boot_init @ 0d4740  (178 bytes)

/* Boot init (0dd90c): initializes cylinder bank injector masks 0xF54F/0xF550 and bit indices
   0xF551/0xF552 from 0xF1935/0xF1936, plus timing offsets 0xF54D/0xF54E */

void fuel_bank_mask_boot_init(void)

{
  short sVar1;
  ushort uVar2;
  
  DAT_00f54e = lib_add_sat_u8(DAT_0f2031,DAT_0f2030);
  DAT_00f54d = DAT_0f2030;
  if ((DAT_0f1935 >> 4 == 0) && (DAT_0f1935 != 0)) {
    DAT_00f54f = DAT_0f1935;
    sVar1 = 0;
    for (uVar2 = 8; (DAT_0f1935 & uVar2) == 0; uVar2 = uVar2 >> 1) {
      sVar1 = sVar1 + 1;
    }
    if (sVar1 == 0) {
      DAT_00f551 = '\0';
    }
    else {
      DAT_00f551 = '\x04' - (char)sVar1;
    }
  }
  else {
    DAT_00f54f = 0;
    DAT_00f551 = -1;
  }
  if ((DAT_0f1936 >> 4 == 0) && (DAT_0f1936 != 0)) {
    DAT_00f550 = DAT_0f1936;
    sVar1 = 0;
    for (uVar2 = 8; (DAT_0f1936 & uVar2) == 0; uVar2 = uVar2 >> 1) {
      sVar1 = sVar1 + 1;
    }
    if (sVar1 == 0) {
      DAT_00f552 = '\0';
    }
    else {
      DAT_00f552 = '\x04' - (char)sVar1;
    }
  }
  else {
    DAT_00f550 = 0;
    DAT_00f552 = -1;
  }
  return;
}


/* ---- disassembly ----
0d4740  mov [-r0],r9
0d4742  mov [-r0],r8
0d4744  mov [-r0],r7
0d4746  mov [-r0],r6
0d4748  movbz r12,0x2031
0d474c  movbz r13,0x2030
0d4750  calls 0x09853e
0d4754  movb 0xf54e,RL4
0d4758  movb RL4,0x2030
0d475c  movb 0xf54d,RL4
0d4760  movb RL6,0x1935
0d4764  movbz r4,RL6
0d4766  shr r4,#0x4
0d4768  cmpb RL4,#0x0
0d476a  jmpr cc_NE,0x0d479c
0d476c  cmpb RL6,#0x0
0d476e  jmpr cc_EQ,0x0d479c
0d4770  movb RL4,RL6
0d4772  movb 0xf54f,RL4
0d4776  mov r8,#0x0
0d4778  mov r9,#0x8
0d477a  jmpr cc_UC,0x0d4780
0d477c  LAB_0d477c: add r8,#0x1
0d477e  shr r9,#0x1
0d4780  LAB_0d4780: movbz r4,RL6
0d4782  and r4,r9
0d4784  cmp r4,#0x0
0d4786  jmpr cc_EQ,0x0d477c
0d4788  cmp r8,#0x0
0d478a  jmpr cc_EQ,0x0d4796
0d478c  mov r4,#0x4
0d478e  sub r4,r8
0d4790  movb 0xf551,RL4
0d4794  jmpr cc_UC,0x0d47a4
0d4796  LAB_0d4796: movb 0xf551,0xff1c
0d479a  jmpr cc_UC,0x0d47a4
0d479c  LAB_0d479c: movb 0xf54f,0xff1c
0d47a0  movb 0xf551,0xff1e
0d47a4  LAB_0d47a4: movb RL7,0x1936
0d47a8  movbz r4,RL7
0d47aa  shr r4,#0x4
0d47ac  cmpb RL4,#0x0
0d47ae  jmpr cc_NE,0x0d47e0
0d47b0  cmpb RL7,#0x0
0d47b2  jmpr cc_EQ,0x0d47e0
0d47b4  movb RL4,RL7
0d47b6  movb 0xf550,RL4
0d47ba  mov r8,#0x0
0d47bc  mov r9,#0x8
0d47be  jmpr cc_UC,0x0d47c4
0d47c0  LAB_0d47c0: add r8,#0x1
0d47c2  shr r9,#0x1
0d47c4  LAB_0d47c4: movbz r4,RL7
0d47c6  and r4,r9
0d47c8  cmp r4,#0x0
0d47ca  jmpr cc_EQ,0x0d47c0
0d47cc  cmp r8,#0x0
0d47ce  jmpr cc_EQ,0x0d47da
0d47d0  mov r4,#0x4
0d47d2  sub r4,r8
0d47d4  movb 0xf552,RL4
0d47d8  jmpr cc_UC,0x0d47e8
0d47da  LAB_0d47da: movb 0xf552,0xff1c
0d47de  jmpr cc_UC,0x0d47e8
0d47e0  LAB_0d47e0: movb 0xf550,0xff1c
0d47e4  movb 0xf552,0xff1e
0d47e8  LAB_0d47e8: mov r6,[r0+]
0d47ea  mov r7,[r0+]
0d47ec  mov r8,[r0+]
0d47ee  mov r9,[r0+]
0d47f0  rets
*/
