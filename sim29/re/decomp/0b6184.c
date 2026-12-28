// FUN_0b6184 @ 0b6184  (44 bytes)

void FUN_0b6184(void)

{
  byte bVar1;
  char cVar2;
  undefined2 uVar3;
  
  uVar3 = DAT_00fdec;
  if (((byte)((ushort)uVar3 >> 8) & 4) == 4) {
    cVar2 = DAT_00d7f5;
    DAT_00d7f5 = cVar2 + -1;
    cVar2 = DAT_00d7f5;
    if ((cVar2 == '\0') && (bVar1 = DAT_00d7f4, bVar1 < 5)) {
                    /* WARNING: Could not emulate address calculation at 0x0b61aa */
                    /* WARNING: Treating indirect jump as call */
      (*(code *)((uint3)*(ushort *)((ushort)bVar1 * 2 + 0x6da4 & 0x3fff) | 0xb0000))();
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0b6184  movb RL4,#0x0
0b6186  bmov r4.0x0,0xfdec.0xa
0b618a  cmpb RL4,#0x1
0b618c  jmpr cc_NE,0x0b6246
0b618e  addb 0xd7f5,0xff1e
0b6192  movb RL4,0xd7f5
0b6196  cmpb RL4,#0x0
0b6198  jmpr cc_UGT,0x0b6246
0b619a  movb RL5,0xd7f4
0b619e  cmpb RL5,#0x4
0b61a0  jmpr cc_UGT,0x0b6246
0b61a2  movbz r5,RL5
0b61a4  shl r5,#0x1
0b61a6  add r5,#0x6da4
0b61aa  mov r5,[r5]
0b61ac  jmpi cc_UC,[r5]
0b6246  LAB_0b6246: rets
*/
