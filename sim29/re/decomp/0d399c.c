// FUN_0d399c @ 0d399c  (114 bytes)

void FUN_0d399c(void)

{
  int iVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd74;
  if ((uVar2 & 0x80) == 0) {
    uVar2 = DAT_00d2a6;
    if (uVar2 < 0xa605) {
      uVar2 = DAT_00d2a6;
      if (uVar2 < 0xaaaa) {
        DAT_00f8dc = (ushort)((uint)uVar2 * 0xc000) >> 0xf |
                     (short)((uint)uVar2 * 0xc000 >> 0x10) << 1;
      }
      else {
        DAT_00f8dc = 0xffff;
      }
      uVar2 = DAT_00fda2;
      DAT_00fda2 = uVar2 & 0xfeff;
      return;
    }
    if (uVar2 >> 1 < 0xaaaa) {
      uVar2 = DAT_00d2a6;
      iVar1 = (uint)(uVar2 >> 1) * 0xc000;
      DAT_00f8de = (ushort)iVar1 >> 0xf | (short)((uint)iVar1 >> 0x10) << 1;
    }
    else {
      DAT_00f8de = 0xffff;
    }
    uVar2 = DAT_00fda2;
    DAT_00fda2 = uVar2 | 0x100;
  }
  return;
}


/* ---- disassembly ----
0d399c  jb 0xfd74.0x7,0x0d3a0c
0d39a0  mov r4,0xd2a6
0d39a4  cmp r4,#0xa604
0d39a8  jmpr cc_ULE,0x0d39d6
0d39aa  shr r4,#0x1
0d39ac  cmp r4,#0xaaa9
0d39b0  jmpr cc_UGT,0x0d3a06
0d39b2  mov r4,0xd2a6
0d39b6  shr r4,#0x1
0d39b8  mov r2,#0xc000
0d39bc  mulu r4,r2
0d39be  mov r5,0xfe0c
0d39c2  mov r4,0xfe0e
0d39c6  mov r2,r5
0d39c8  shr r4,#0xf
0d39ca  shr r5,#0xf
0d39cc  shl r2,#0x1
0d39ce  or r4,r2
0d39d0  mov 0xf8de,r4
0d39d4  jmpr cc_UC,0x0d3a0a
0d39d6  LAB_0d39d6: mov r4,0xd2a6
0d39da  cmp r4,#0xaaa9
0d39de  jmpr cc_UGT,0x0d39fe
0d39e0  mov r2,#0xc000
0d39e4  mulu r4,r2
0d39e6  mov r5,0xfe0c
0d39ea  mov r4,0xfe0e
0d39ee  mov r2,r5
0d39f0  shr r4,#0xf
0d39f2  shr r5,#0xf
0d39f4  shl r2,#0x1
0d39f6  or r4,r2
0d39f8  mov 0xf8dc,r4
0d39fc  jmpr cc_UC,0x0d3a02
0d39fe  LAB_0d39fe: mov 0xf8dc,0xff1e
0d3a02  LAB_0d3a02: bclr 0xfda2.0x8
0d3a04  rets
0d3a06  LAB_0d3a06: mov 0xf8de,0xff1e
0d3a0a  LAB_0d3a0a: bset 0xfda2.0x8
0d3a0c  LAB_0d3a0c: rets
*/
