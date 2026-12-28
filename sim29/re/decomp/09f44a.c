// FUN_09f44a @ 09f44a  (82 bytes)

void FUN_09f44a(void)

{
  undefined2 uVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  short sVar5;
  
  bVar2 = DAT_00e061;
  if (bVar2 < 0x3c) {
    cVar3 = DAT_00e061;
    DAT_00e061 = cVar3 + '\x01';
    return;
  }
  uVar4 = DAT_00e76e;
  sVar5 = DAT_00e770;
  DAT_00c926 = uVar4;
  DAT_00c928 = sVar5;
  DAT_00c926 = uVar4 + 1;
  DAT_00c928 = sVar5 + (ushort)(0xfffe < uVar4);
  uVar1 = DAT_00c928;
  FUN_09aa76((short)&DAT_00e770,(short)&UNK_00e774,uVar1);
  uVar1 = DAT_00c926;
  FUN_09aa76((short)&DAT_00e76e,(short)&UNK_00e772,uVar1);
  DAT_00e061 = 0;
  return;
}


/* ---- disassembly ----
09f44a  movb RL4,0xe061
09f44e  cmpb RL4,#0x3c
09f452  jmpr cc_C,0x09f496
09f454  mov r4,0xe76e
09f458  mov r5,0xe770
09f45c  mov 0xc926,r4
09f460  mov 0xc928,r5
09f464  add r4,#0x1
09f466  addc r5,#0x0
09f468  mov 0xc926,r4
09f46c  mov 0xc928,r5
09f470  mov r12,#0xe770
09f474  mov r13,#0xe774
09f478  mov r14,0xc928
09f47c  calls 0x09aa76
09f480  mov r12,#0xe76e
09f484  mov r13,#0xe772
09f488  mov r14,0xc926
09f48c  calls 0x09aa76
09f490  movb 0xe061,0xff1c
09f494  rets
09f496  LAB_09f496: subb 0xe061,0xff1e
09f49a  rets
*/
