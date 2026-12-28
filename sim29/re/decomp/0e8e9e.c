// FUN_0e8e9e @ 0e8e9e  (50 bytes)

void FUN_0e8e9e(void)

{
  short sVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd90;
  DAT_00fd90 = uVar2 & 0xfffb;
  DAT_00f7cc = 0;
  uVar2 = DAT_00fd8e;
  DAT_00fd8e = uVar2 | 0x4000;
  sVar1 = DAT_00d4aa;
  if (6 < sVar1 - 3U) {
    DAT_00d4aa = 2;
    return;
  }
                    /* WARNING: Could not emulate address calculation at 0x0e8ebe */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)((sVar1 - 3U) * 2 + 0x49da & 0x3fff) | 0xe0000))();
  return;
}


/* ---- disassembly ----
0e8e9e  mov [-r0],r9
0e8ea0  mov [-r0],r7
0e8ea2  mov [-r0],r6
0e8ea4  bclr 0xfd90.0x2
0e8ea6  mov 0xf7cc,0xff1c
0e8eaa  bset 0xfd8e.0xe
0e8eac  mov r4,0xd4aa
0e8eb0  sub r4,#0x3
0e8eb2  cmp r4,#0x6
0e8eb4  jmpa cc_UGT,0x0e967c
0e8eb8  shl r4,#0x1
0e8eba  add r4,#0x49da
0e8ebe  mov r4,[r4]
0e8ec0  jmpi cc_UC,[r4]
0e967c  LAB_0e967c: mov r4,#0x2
0e967e  mov 0xd4aa,r4
0e9682  mov r6,[r0+]
0e9684  mov r7,[r0+]
0e9686  mov r9,[r0+]
0e9688  rets
*/
