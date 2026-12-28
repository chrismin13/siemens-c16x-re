// FUN_09d7d0 @ 09d7d0  (42 bytes)

void FUN_09d7d0(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  char cVar4;
  
  uVar3 = DAT_00fd30;
  if ((uVar3 & 0x100) == 0) {
    uVar1 = DAT_00e02f;
    uVar2 = DAT_00e311;
    cVar4 = FUN_098580(uVar1,uVar2,(ushort)DAT_0018c6 << 8);
    DAT_00e01c = cVar4;
    if (cVar4 == -1) {
      DAT_00e01c = 0xfe;
    }
  }
  return;
}


/* ---- disassembly ----
09d7d0  jb 0xfd30.0x8,0x09d7f8
09d7d4  movbz r12,0xe02f
09d7d8  movbz r13,0xe311
09d7dc  movbz r14,0x18c6
09d7e0  shl r14,#0x8
09d7e2  calls 0x098580
09d7e6  movb 0xe01c,RL4
09d7ea  cmpb RL4,#0xfe
09d7ee  jmpr cc_ULE,0x09d7f8
09d7f0  movb RL5,#0xfe
09d7f4  movb 0xe01c,RL5
09d7f8  LAB_09d7f8: rets
*/
