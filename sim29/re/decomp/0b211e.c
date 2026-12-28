// FUN_0b211e @ 0b211e  (46 bytes)

void FUN_0b211e(void)

{
  undefined2 uVar1;
  undefined4 uVar2;
  
  DAT_00c802 = 0;
  uVar1 = DAT_00c2b8;
  uVar1 = DAT_00c2ba;
  uVar2 = FUN_0df670();
  uVar1 = (undefined2)((uint)uVar2 >> 0x10);
  DAT_00c826 = (short)uVar2;
  DAT_00c828 = uVar1;
  DAT_00c80e = (short)uVar2;
  DAT_00c810 = uVar1;
  DAT_00c3e7 = DAT_00190f;
  return;
}


/* ---- disassembly ----
0b211e  mov 0xc802,0xff1c
0b2122  mov r4,0xc2b8
0b2126  mov r5,0xc2ba
0b212a  mov r10,#0xa
0b212c  mov r11,#0x0
0b212e  calls 0x0df670
0b2132  mov 0xc826,r4
0b2136  mov 0xc828,r5
0b213a  mov 0xc80e,r4
0b213e  mov 0xc810,r5
0b2142  movb RL4,0x190f
0b2146  movb 0xc3e7,RL4
0b214a  rets
*/
