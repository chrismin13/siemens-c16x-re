// FUN_0d258a @ 0d258a  (46 bytes)

void FUN_0d258a(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar2 = DAT_00e30e;
  uVar2 = FUN_0979ca(0x774e,uVar2);
  DAT_00e302 = uVar2;
  uVar1 = DAT_00fd72;
  DAT_00fd72 = uVar1 | 0x10;
  FUN_0d2662();
  uVar1 = DAT_00fdaa;
  if (((((uVar1 & 0x2000) != 0) && (uVar1 = DAT_00fd72, (uVar1 & 0x20) == 0)) &&
      (uVar1 = DAT_00fd72, (uVar1 & 0x40) == 0)) && (uVar1 = DAT_00fdec, (uVar1 & 0x10) != 0)) {
    uVar1 = P2;
    P2 = uVar1 | 0x400;
    return;
  }
  uVar1 = P2;
  P2 = uVar1 & 0xfbff;
  return;
}


/* ---- disassembly ----
0d258a  mov r12,#0x774e
0d258e  movbz r13,0xe30e
0d2592  calls 0x0979ca
0d2596  movb 0xe302,RL4
0d259a  bset 0xfd72.0x4
0d259c  calls 0x0d2662
0d25a0  jnb 0xfdaa.0xd,0x0d25b4
0d25a4  jb 0xfd72.0x5,0x0d25b4
0d25a8  jb 0xfd72.0x6,0x0d25b4
0d25ac  jnb 0xfdec.0x4,0x0d25b4
0d25b0  bset 0xffc0.0xa
0d25b2  rets
0d25b4  LAB_0d25b4: bclr 0xffc0.0xa
0d25b6  rets
*/
