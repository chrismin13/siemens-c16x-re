// FUN_0ce36e @ 0ce36e  (38 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0ce36e(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  DAT_00d1de = 0;
  DAT_00d1e0 = 0;
  DAT_00d1e2 = _DAT_001ef2;
  DAT_00d1e4 = _DAT_001ef2;
  FUN_0b15ae(0x72);
  uVar1 = DAT_00fd5c;
  uVar3 = PSW;
  uVar2 = DAT_00fd5c;
  DAT_00fd5c = uVar2 & 0xfdff | ((uVar3 & 0x40) >> 6) << 9;
  return;
}


/* ---- disassembly ----
0ce36e  mov 0xd1de,0xff1c
0ce372  mov 0xd1e0,0xff1c
0ce376  mov r4,0x1ef2
0ce37a  mov 0xd1e2,r4
0ce37e  mov r5,0x1ef2
0ce382  mov 0xd1e4,r5
0ce386  mov r12,#0x72
0ce38a  calls 0x0b15ae
0ce38e  bmov 0xfd5c.0x9,0xff10.0x6
0ce392  rets
*/
