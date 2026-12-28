// FUN_09f50a @ 09f50a  (56 bytes)

void FUN_09f50a(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  FUN_09aa9e((short)&DAT_00e770,(short)&UNK_00e774);
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    FUN_09aa9e((short)&DAT_00e76e,(short)&UNK_00e772);
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
      goto LAB_09f536;
    }
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
LAB_09f536:
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | uVar1 & 0x40;
  return;
}


/* ---- disassembly ----
09f50a  mov [-r0],r9
09f50c  mov r12,#0xe770
09f510  mov r13,#0xe774
09f514  calls 0x09aa9e
09f518  jb 0xff10.0x6,0x09f530
09f51c  jmpr cc_UC,0x09f51e
09f51e  LAB_09f51e: mov r12,#0xe76e
09f522  mov r13,#0xe772
09f526  calls 0x09aa9e
09f52a  jb 0xff10.0x6,0x09f530
09f52e  jmpr cc_UC,0x09f534
09f530  LAB_09f530: bset 0xff10.0x6
09f532  jmpr cc_UC,0x09f536
09f534  LAB_09f534: bclr 0xff10.0x6
09f536  LAB_09f536: bmov r9.0x0,0xff10.0x6
09f53a  bmov 0xff10.0x6,r9.0x0
09f53e  mov r9,[r0+]
09f540  rets
*/
