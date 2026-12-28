// FUN_0d2912 @ 0d2912  (22 bytes)

void FUN_0d2912(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = DAT_00fdd4;
  if ((((uVar1 & 0x400) == 0) || (uVar1 = DAT_00fdd4, (uVar1 & 0x80) != 0)) &&
     (uVar1 = DAT_00fd30, (uVar1 & 0x100) != 0)) {
    uVar1 = DAT_00fd92;
    uVar2 = DAT_00fd92;
    DAT_00fd92 = uVar2 & 0xf7ff | ((uVar1 & 0x800) >> 0xb ^ 1) << 0xb;
    FUN_0e6a5a();
  }
  return;
}


/* ---- disassembly ----
0d2912  jnb 0xfdd4.0xa,0x0d291a
0d2916  jnb 0xfdd4.0x7,0x0d2926
0d291a  LAB_0d291a: jnb 0xfd30.0x8,0x0d2926
0d291e  bxor 0xfd92.0xb,0xfd1e.0x0
0d2922  calls 0x0e6a5a
0d2926  LAB_0d2926: rets
*/
