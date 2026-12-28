// FUN_0d3a0e @ 0d3a0e  (60 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort FUN_0d3a0e(void)

{
  ushort uVar1;
  ushort in_r5;
  
  uVar1 = DAT_00fd80;
  if (((uVar1 & 0x40) == 0) && (uVar1 = DAT_00fd30, (uVar1 & 0x200) == 0)) {
    if (_DAT_002016 < 0xaaaa) {
      DAT_00f8da = (ushort)((uint)_DAT_002016 * 0xc000) >> 0xf |
                   (short)((uint)_DAT_002016 * 0xc000 >> 0x10) << 1;
      return _DAT_002016 / 0xaaab;
    }
    DAT_00f8da = 0xffff;
    return in_r5;
  }
  DAT_00f8da = 0xffff;
  return in_r5;
}


/* ---- disassembly ----
0d3a0e  jb 0xfd80.0x6,0x0d3a44
0d3a12  jb 0xfd30.0x9,0x0d3a44
0d3a16  mov r4,0x2016
0d3a1a  cmp r4,#0xaaa9
0d3a1e  jmpr cc_UGT,0x0d3a3e
0d3a20  mov r2,#0xc000
0d3a24  mulu r4,r2
0d3a26  mov r5,0xfe0c
0d3a2a  mov r4,0xfe0e
0d3a2e  mov r2,r5
0d3a30  shr r4,#0xf
0d3a32  shr r5,#0xf
0d3a34  shl r2,#0x1
0d3a36  or r4,r2
0d3a38  mov 0xf8da,r4
0d3a3c  rets
0d3a3e  LAB_0d3a3e: mov 0xf8da,0xff1e
0d3a42  rets
0d3a44  LAB_0d3a44: mov 0xf8da,0xff1e
0d3a48  rets
*/
