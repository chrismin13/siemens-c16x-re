// FUN_0e3e64 @ 0e3e64  (44 bytes)

void FUN_0e3e64(void)

{
  ushort uVar1;
  
  DAT_00e6cc = 0x1e;
  FUN_0e3216((short)&DAT_00e6cc);
  FUN_0e3df0(0x6e);
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 2) != 0) {
    FUN_0e3e90((short)&DAT_00e408);
    uVar1 = DAT_00fdaa;
    DAT_00fdaa = uVar1 & 0xfffd;
  }
  DAT_00e6d4 = 0;
  return;
}


/* ---- disassembly ----
0e3e64  movb RL4,#0x1e
0e3e68  movb 0xe6cc,RL4
0e3e6c  mov r12,#0xe6cc
0e3e70  calls 0x0e3216
0e3e74  mov r12,#0x6e
0e3e78  calls 0x0e3df0
0e3e7c  jnb 0xfdaa.0x1,0x0e3e8a
0e3e80  mov r12,#0xe408
0e3e84  calls 0x0e3e90
0e3e88  bclr 0xfdaa.0x1
0e3e8a  LAB_0e3e8a: mov 0xe6d4,0xff1c
0e3e8e  rets
*/
