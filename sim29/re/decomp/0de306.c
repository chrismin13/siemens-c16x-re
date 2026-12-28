// FUN_0de306 @ 0de306  (32 bytes)

undefined1 FUN_0de306(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  uVar4 = 0;
  uVar3 = DAT_00fd30;
  if ((((uVar3 & 0x100) == 0) || (sVar1 = DAT_00d198, sVar1 != 0)) ||
     (cVar2 = DAT_00e39e, cVar2 != '\0')) {
    uVar4 = 1;
  }
  return uVar4;
}


/* ---- disassembly ----
0de306  mov [-r0],r6
0de308  movb RL6,#0x0
0de30a  jnb 0xfd30.0x8,0x0de31e
0de30e  mov r4,0xd198
0de312  cmp r4,#0x0
0de314  jmpr cc_NE,0x0de31e
0de316  movb RL4,0xe39e
0de31a  cmpb RL4,#0x0
0de31c  jmpr cc_EQ,0x0de320
0de31e  LAB_0de31e: movb RL6,#0x1
0de320  LAB_0de320: movb RL4,RL6
0de322  mov r6,[r0+]
0de324  rets
*/
