// FUN_0df466 @ 0df466  (78 bytes)

void FUN_0df466(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  
  uVar2 = DAT_00f71c;
  sVar3 = DAT_00f71e;
  if (sVar3 == 0) {
    sVar3 = 0;
  }
  else {
    sVar3 = sVar3 * 0x4e6d;
  }
  uVar1 = (ushort)((uint)uVar2 * 0x4e6d);
  DAT_00f71c = uVar1 + 0x3039;
  DAT_00f71e = sVar3 + uVar2 * 0x41c6 + (short)((uint)uVar2 * 0x4e6d >> 0x10) +
               (ushort)((ushort)&UNK_00cfc6 < uVar1);
  FUN_0df670();
  FUN_0df6e2();
  return;
}


/* ---- disassembly ----
0df466  mov r4,0xf71c
0df46a  mov r5,0xf71e
0df46e  mov r10,#0x4e6d
0df472  mov r11,#0x41c6
0df476  or r5,r5
0df478  jmpr cc_EQ,0x0df480
0df47a  mulu r5,r10
0df47c  mov r5,0xfe0e
0df480  LAB_0df480: mulu r11,r4
0df482  add r5,0xfe0e
0df486  mulu r4,r10
0df488  add r5,0xfe0c
0df48c  mov r4,0xfe0e
0df490  add r4,#0x3039
0df494  addc r5,#0x0
0df496  mov 0xf71c,r4
0df49a  mov 0xf71e,r5
0df49e  mov r10,#0x0
0df4a0  mov r11,#0x1
0df4a2  calls 0x0df670
0df4a6  mov r5,#0x0
0df4a8  mov r10,#0x8000
0df4ac  mov r11,#0x0
0df4ae  calls 0x0df6e2
0df4b2  rets
*/
