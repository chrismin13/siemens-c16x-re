// FUN_09d7fa @ 09d7fa  (74 bytes)

void FUN_09d7fa(void)

{
  char cVar1;
  ushort uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  
  cVar1 = DAT_00e021;
  DAT_00e021 = cVar1 + '\x01';
  uVar2 = DAT_00fd30;
  if (((uVar2 & 0x100) == 0) && (cVar1 = DAT_00e021, cVar1 == '\x04')) {
    uVar2 = DAT_00fdf2;
    if (((uVar2 & 1) != 0) && (DAT_002225 != '\0')) {
      uVar4 = DAT_00e01c;
      uVar3 = FUN_0979ca(0x50ec,uVar4);
      DAT_00e01d = uVar3;
      uVar4 = DAT_00e01b;
      uVar4 = FUN_099064(uVar4,uVar3);
      DAT_00e01e = uVar4;
      DAT_00e021 = 0;
      return;
    }
    DAT_00e01d = 0;
    DAT_00e021 = 0;
  }
  return;
}


/* ---- disassembly ----
09d7fa  subb 0xe021,0xff1e
09d7fe  jb 0xfd30.0x8,0x09d842
09d802  movb RL4,0xe021
09d806  cmpb RL4,#0x4
09d808  jmpr cc_NE,0x09d842
09d80a  jnb 0xfdf2.0x0,0x09d83a
09d80e  movb RL5,0x2225
09d812  cmpb RL5,#0x0
09d814  jmpr cc_EQ,0x09d83a
09d816  mov r12,#0x50ec
09d81a  movbz r13,0xe01c
09d81e  calls 0x0979ca
09d822  movb 0xe01d,RL4
09d826  movbz r12,0xe01b
09d82a  movbz r13,RL4
09d82c  calls 0x099064
09d830  movb 0xe01e,RL4
09d834  movb 0xe021,0xff1c
09d838  rets
09d83a  LAB_09d83a: movb 0xe01d,0xff1c
09d83e  movb 0xe021,0xff1c
09d842  LAB_09d842: rets
*/
