// FUN_09eef6 @ 09eef6  (38 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_09eef6(void)

{
  undefined2 uVar1;
  
  if (DAT_002230 == '\0') {
    DAT_00c8f2 = _DAT_001e02;
    DAT_00f826 = (ushort)DAT_001dff;
  }
  uVar1 = DAT_00c298;
  DAT_00c8ee = uVar1;
  DAT_00c8ea = uVar1;
  return;
}


/* ---- disassembly ----
09eef6  movb RL4,0x2230
09eefa  cmpb RL4,#0x0
09eefc  jmpr cc_NE,0x09ef0e
09eefe  mov r4,0x1e02
09ef02  mov 0xc8f2,r4
09ef06  movbz r5,0x1dff
09ef0a  mov 0xf826,r5
09ef0e  LAB_09ef0e: mov r4,0xc298
09ef12  mov 0xc8ee,r4
09ef16  mov 0xc8ea,r4
09ef1a  rets
*/
