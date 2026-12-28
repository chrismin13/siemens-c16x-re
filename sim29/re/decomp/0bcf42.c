// FUN_0bcf42 @ 0bcf42  (22 bytes)

void FUN_0bcf42(void)

{
  short sVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd44;
  if (((uVar2 & 4) != 0) && (sVar1 = DAT_00cb78, sVar1 != -1)) {
    DAT_00cb78 = sVar1 + 1;
  }
  return;
}


/* ---- disassembly ----
0bcf42  jnb 0xfd44.0x2,0x0bcf56
0bcf46  mov r4,0xcb78
0bcf4a  cmp r4,#0xffff
0bcf4e  jmpr cc_NC,0x0bcf56
0bcf50  add r4,#0x1
0bcf52  mov 0xcb78,r4
0bcf56  LAB_0bcf56: rets
*/
