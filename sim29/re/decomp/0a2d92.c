// FUN_0a2d92 @ 0a2d92  (28 bytes)

undefined1 FUN_0a2d92(void)

{
  undefined2 uVar1;
  
  uVar1 = DAT_00c350;
  uVar1 = DAT_00c352;
  return (char)((ushort)uVar1 >> 8);
}


/* ---- disassembly ----
0a2d92  mov [-r0],r6
0a2d94  movb RL6,#0x0
0a2d96  mov r4,0xc350
0a2d9a  mov r5,0xc352
0a2d9e  mov r4,r5
0a2da0  shr r4,#0x8
0a2da2  mov r5,0xff1c
0a2da6  orb RL6,RL4
0a2da8  movb RL4,RL6
0a2daa  mov r6,[r0+]
0a2dac  rets
*/
