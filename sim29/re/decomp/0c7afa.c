// FUN_0c7afa @ 0c7afa  (30 bytes)

void FUN_0c7afa(void)

{
  short sVar1;
  ushort uVar2;
  
  sVar1 = DAT_00d042;
  if (sVar1 == 0) {
    uVar2 = DAT_00fd4c;
    DAT_00fd4c = uVar2 | 0x800;
    DAT_00f810 = 0;
    return;
  }
  DAT_00d042 = sVar1 + -1;
  DAT_00f810 = 1;
  return;
}


/* ---- disassembly ----
0c7afa  mov r4,0xd042
0c7afe  cmp r4,#0x0
0c7b00  jmpr cc_EQ,0x0c7b10
0c7b02  sub r4,#0x1
0c7b04  mov 0xd042,r4
0c7b08  mov r5,#0x1
0c7b0a  mov 0xf810,r5
0c7b0e  rets
0c7b10  LAB_0c7b10: bset 0xfd4c.0xb
0c7b12  mov 0xf810,0xff1c
0c7b16  rets
*/
