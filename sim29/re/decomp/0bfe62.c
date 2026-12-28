// FUN_0bfe62 @ 0bfe62  (196 bytes)

void FUN_0bfe62(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  short sVar4;
  ushort uVar5;
  
  uVar5 = DAT_00fd24;
  if ((uVar5 & 0x800) != 0) {
    uVar5 = DAT_00fd30;
    if ((uVar5 & 0x400) == 0) {
      sVar4 = DAT_00d3f6;
      FUN_09749e(0xda0,0x3d,sVar4 + -0x8000);
      uVar2 = DAT_00e2c0;
      FUN_09738c(0x560,0x3d,uVar2);
      uVar3 = FUN_0974f2(0x2954,0x3e);
    }
    else {
      sVar4 = DAT_00d3f6;
      FUN_09749e(0xd8e,0x3d,sVar4 + -0x8000);
      uVar2 = DAT_00e2c0;
      FUN_09738c(0x557,0x3d,uVar2);
      uVar3 = FUN_0974f2(0x28d4,0x3e);
    }
    uVar1 = DAT_00c92a;
    FUN_09749e(0x954,0x3d,uVar1);
    uVar2 = DAT_00e30e;
    FUN_09738c(0xa11,0x3d,uVar2);
    sVar4 = FUN_0974f2(0x2854,0x3e);
    uVar5 = FUN_0984de(uVar3,sVar4 + -0x8000);
    if (0x7fff < uVar5) {
      uVar5 = 0x7fff;
    }
    DAT_00d010 = uVar5;
    uVar3 = DAT_00d010;
    DAT_00d00e = uVar3;
  }
  return;
}


/* ---- disassembly ----
0bfe62  mov [-r0],r9
0bfe64  jnb 0xfd24.0xb,0x0bff22
0bfe68  jnb 0xfd30.0xa,0x0bfea0
0bfe6c  mov r12,#0xd8e
0bfe70  mov r13,#0x3d
0bfe74  mov r14,0xd3f6
0bfe78  add r14,#0x8000
0bfe7c  calls 0x09749e
0bfe80  mov r12,#0x557
0bfe84  mov r13,#0x3d
0bfe88  movbz r14,0xe2c0
0bfe8c  calls 0x09738c
0bfe90  mov r12,#0x28d4
0bfe94  mov r13,#0x3e
0bfe98  calls 0x0974f2
0bfe9c  mov r9,r4
0bfe9e  jmpr cc_UC,0x0bfed2
0bfea0  LAB_0bfea0: mov r12,#0xda0
0bfea4  mov r13,#0x3d
0bfea8  mov r14,0xd3f6
0bfeac  add r14,#0x8000
0bfeb0  calls 0x09749e
0bfeb4  mov r12,#0x560
0bfeb8  mov r13,#0x3d
0bfebc  movbz r14,0xe2c0
0bfec0  calls 0x09738c
0bfec4  mov r12,#0x2954
0bfec8  mov r13,#0x3e
0bfecc  calls 0x0974f2
0bfed0  mov r9,r4
0bfed2  LAB_0bfed2: mov r12,#0x954
0bfed6  mov r13,#0x3d
0bfeda  mov r14,0xc92a
0bfede  calls 0x09749e
0bfee2  mov r12,#0xa11
0bfee6  mov r13,#0x3d
0bfeea  movbz r14,0xe30e
0bfeee  calls 0x09738c
0bfef2  mov r12,#0x2854
0bfef6  mov r13,#0x3e
0bfefa  calls 0x0974f2
0bfefe  mov r13,r4
0bff00  sub r13,#0x8000
0bff04  mov r12,r9
0bff06  calls 0x0984de
0bff0a  mov r9,r4
0bff0c  cmp r9,#0x7fff
0bff10  jmpr cc_ULE,0x0bff16
0bff12  mov r9,#0x7fff
0bff16  LAB_0bff16: mov 0xd010,r9
0bff1a  mov r4,0xd010
0bff1e  mov 0xd00e,r4
0bff22  LAB_0bff22: mov r9,[r0+]
0bff24  rets
*/
