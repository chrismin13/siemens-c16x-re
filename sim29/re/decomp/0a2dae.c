// FUN_0a2dae @ 0a2dae  (28 bytes)

undefined1 FUN_0a2dae(void)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar1 = DAT_00fd2c;
  if ((uVar1 & 0x2000) == 0) {
    uVar1 = DAT_00fd30;
    if ((uVar1 & 0x4000) == 0) {
      uVar2 = 0;
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 0xff;
  }
  return uVar2;
}


/* ---- disassembly ----
0a2dae  mov [-r0],r6
0a2db0  jnb 0xfd2c.0xd,0x0a2dba
0a2db4  movb RL6,#0xff
0a2db8  jmpr cc_UC,0x0a2dc4
0a2dba  LAB_0a2dba: jb 0xfd30.0xe,0x0a2dc2
0a2dbe  movb RL6,#0x0
0a2dc0  jmpr cc_UC,0x0a2dc4
0a2dc2  LAB_0a2dc2: movb RL6,#0x1
0a2dc4  LAB_0a2dc4: movb RL4,RL6
0a2dc6  mov r6,[r0+]
0a2dc8  rets
*/
