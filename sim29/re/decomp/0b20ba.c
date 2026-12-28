// FUN_0b20ba @ 0b20ba  (54 bytes)

void FUN_0b20ba(void)

{
  undefined2 uVar1;
  undefined4 uVar2;
  
  DAT_00c3e9 = 0;
  DAT_00c816 = 0;
  DAT_00c7fe = 0;
  uVar1 = DAT_00c2b8;
  uVar1 = DAT_00c2ba;
  uVar2 = FUN_0df670();
  uVar1 = (undefined2)((uint)uVar2 >> 0x10);
  DAT_00c826 = (short)uVar2;
  DAT_00c828 = uVar1;
  DAT_00c806 = (short)uVar2;
  DAT_00c808 = uVar1;
  DAT_00c3e5 = DAT_00190f;
  return;
}


/* ---- disassembly ----
0b20ba  movb 0xc3e9,0xff1c
0b20be  mov 0xc816,0xff1c
0b20c2  mov 0xc7fe,0xff1c
0b20c6  mov r4,0xc2b8
0b20ca  mov r5,0xc2ba
0b20ce  mov r10,#0xa
0b20d0  mov r11,#0x0
0b20d2  calls 0x0df670
0b20d6  mov 0xc826,r4
0b20da  mov 0xc828,r5
0b20de  mov 0xc806,r4
0b20e2  mov 0xc808,r5
0b20e6  movb RL4,0x190f
0b20ea  movb 0xc3e5,RL4
0b20ee  rets
*/
