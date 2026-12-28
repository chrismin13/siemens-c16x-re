// FUN_094b38 @ 094b38  (88 bytes)

void FUN_094b38(void)

{
  ushort uVar1;
  
  FUN_09acd8((short)&UNK_00e7b4,(short)&UNK_00e7b9);
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    FUN_09acd8((short)&UNK_00e7b5,(short)&UNK_00e7ba);
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) {
      FUN_09acd8((short)&UNK_00e7b6,(short)&UNK_00e7bb);
      uVar1 = PSW;
      if ((uVar1 & 0x40) == 0) {
        FUN_09acd8((short)&UNK_00e7b7,(short)&UNK_00e7bc);
        uVar1 = PSW;
        if ((uVar1 & 0x40) == 0) {
          FUN_09acd8((short)&DAT_00e7b8,(short)&UNK_00e7bd);
          uVar1 = PSW;
          if ((uVar1 & 0x40) == 0) {
            uVar1 = PSW;
            PSW = uVar1 & 0xffbf;
            return;
          }
        }
      }
    }
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
094b38  mov r12,#0xe7b4
094b3c  mov r13,#0xe7b9
094b40  calls 0x09acd8
094b44  jb 0xff10.0x6,0x094b88
094b48  mov r12,#0xe7b5
094b4c  mov r13,#0xe7ba
094b50  calls 0x09acd8
094b54  jb 0xff10.0x6,0x094b88
094b58  mov r12,#0xe7b6
094b5c  mov r13,#0xe7bb
094b60  calls 0x09acd8
094b64  jb 0xff10.0x6,0x094b88
094b68  mov r12,#0xe7b7
094b6c  mov r13,#0xe7bc
094b70  calls 0x09acd8
094b74  jb 0xff10.0x6,0x094b88
094b78  mov r12,#0xe7b8
094b7c  mov r13,#0xe7bd
094b80  calls 0x09acd8
094b84  jnb 0xff10.0x6,0x094b8c
094b88  LAB_094b88: bset 0xff10.0x6
094b8a  rets
094b8c  LAB_094b8c: bclr 0xff10.0x6
094b8e  rets
*/
