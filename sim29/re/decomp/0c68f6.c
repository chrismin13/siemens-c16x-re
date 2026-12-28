// FUN_0c68f6 @ 0c68f6  (34 bytes)

int FUN_0c68f6(void)

{
  byte bVar1;
  
  DAT_00d03e = 0;
  DAT_00d03c = 0;
  bVar1 = DAT_00d03c;
  DAT_00f7c0 = (short)((uint)bVar1 * 12000000 >> 0x10);
  return (uint)bVar1 * 12000000;
}


/* ---- disassembly ----
0c68f6  movb 0xd03e,0xff1c
0c68fa  movb 0xd03c,0xff1c
0c68fe  movbz r4,0xd03c
0c6902  shl r4,#0x8
0c6904  mov r2,#0xb71b
0c6908  mulu r4,r2
0c690a  mov r5,0xfe0c
0c690e  mov r4,0xfe0e
0c6912  mov 0xf7c0,0xfe0c
0c6916  rets
*/
