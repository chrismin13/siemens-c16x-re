// FUN_0b2048 @ 0b2048  (114 bytes)

void FUN_0b2048(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  
  DAT_00c818 = 0;
  DAT_00c3e9 = 0;
  DAT_00c816 = 0;
  DAT_00c825 = 0;
  DAT_00c824 = 0;
  DAT_00c804 = 0;
  DAT_00c802 = 0;
  DAT_00c800 = 0;
  DAT_00c7fe = 0;
  uVar1 = DAT_00c2b8;
  uVar1 = DAT_00c2ba;
  uVar3 = FUN_0df670();
  uVar2 = (undefined2)((uint)uVar3 >> 0x10);
  uVar1 = (undefined2)uVar3;
  DAT_00c826 = uVar1;
  DAT_00c828 = uVar2;
  DAT_00c812 = uVar1;
  DAT_00c814 = uVar2;
  DAT_00c80e = uVar1;
  DAT_00c810 = uVar2;
  DAT_00c80a = uVar1;
  DAT_00c80c = uVar2;
  DAT_00c806 = uVar1;
  DAT_00c808 = uVar2;
  DAT_00c3e8 = 0;
  DAT_00c3e7 = DAT_00190f;
  DAT_00c3e6 = DAT_00190f;
  DAT_00c3e5 = DAT_00190f;
  return;
}


/* ---- disassembly ----
0b2048  mov 0xc818,0xff1c
0b204c  movb 0xc3e9,0xff1c
0b2050  mov 0xc816,0xff1c
0b2054  movb 0xc825,0xff1c
0b2058  movb 0xc824,0xff1c
0b205c  mov 0xc804,0xff1c
0b2060  mov 0xc802,0xff1c
0b2064  mov 0xc800,0xff1c
0b2068  mov 0xc7fe,0xff1c
0b206c  mov r4,0xc2b8
0b2070  mov r5,0xc2ba
0b2074  mov r10,#0xa
0b2076  mov r11,#0x0
0b2078  calls 0x0df670
0b207c  mov 0xc826,r4
0b2080  mov 0xc828,r5
0b2084  mov 0xc812,r4
0b2088  mov 0xc814,r5
0b208c  mov 0xc80e,r4
0b2090  mov 0xc810,r5
0b2094  mov 0xc80a,r4
0b2098  mov 0xc80c,r5
0b209c  mov 0xc806,r4
0b20a0  mov 0xc808,r5
0b20a4  movb 0xc3e8,0xff1c
0b20a8  movb RL4,0x190f
0b20ac  movb 0xc3e7,RL4
0b20b0  movb 0xc3e6,RL4
0b20b4  movb 0xc3e5,RL4
0b20b8  rets
*/
