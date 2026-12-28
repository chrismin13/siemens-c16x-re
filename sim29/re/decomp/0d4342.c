// FUN_0d4342 @ 0d4342  (36 bytes)

undefined2 FUN_0d4342(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd76;
  DAT_00fd76 = uVar1 & 0xfbff;
  DAT_00f556 = 0;
  return 0;
}


/* ---- disassembly ----
0d4342  bclr 0xfd76.0xa
0d4344  mov r4,#0x0
0d4346  mov r2,#0x999a
0d434a  mulu r4,r2
0d434c  mov r5,0xfe0c
0d4350  mov r4,0xfe0e
0d4354  add r4,#0x8000
0d4358  addc r5,#0x0
0d435a  mov r4,r5
0d435c  mov r5,0xff1c
0d4360  movb 0xf556,RL4
0d4364  rets
*/
