// FUN_0afc48 @ 0afc48  (24 bytes)

void FUN_0afc48(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd30;
  if (((uVar1 & 0x100) != 0) && (uVar1 = DAT_00fd36, (uVar1 & 1) != 0)) {
    uVar1 = DAT_00fd36;
    DAT_00fd36 = uVar1 & 0xfffe;
    FUN_0b134c();
    FUN_0b036a();
    uVar1 = DAT_00fd36;
    DAT_00fd36 = uVar1 & 0xfffb;
    uVar1 = DAT_00fd36;
    DAT_00fd36 = uVar1 & 0xfffd;
  }
  return;
}


/* ---- disassembly ----
0afc48  jnb 0xfd30.0x8,0x0afc5e
0afc4c  jnb 0xfd36.0x0,0x0afc5e
0afc50  bclr 0xfd36.0x0
0afc52  calls 0x0b134c
0afc56  calls 0x0b036a
0afc5a  bclr 0xfd36.0x2
0afc5c  bclr 0xfd36.0x1
0afc5e  LAB_0afc5e: rets
*/
