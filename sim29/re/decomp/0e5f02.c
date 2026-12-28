// FUN_0e5f02 @ 0e5f02  (238 bytes)

void FUN_0e5f02(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 uVar4;
  
  FUN_0e600e();
  if (((DAT_00f507 == '\0') || (uVar2 = DAT_00fd98, (uVar2 & 0x10) != 0)) ||
     (uVar2 = DAT_00fd98, (uVar2 & 2) != 0)) {
    uVar2 = DAT_00fd98;
    if ((uVar2 & 0x10) == 0) {
      uVar2 = DAT_00fd98;
      if ((uVar2 & 2) == 0) {
        uVar2 = DAT_00fd98;
        DAT_00fd98 = uVar2 | 0x10;
        uVar2 = DAT_00fd98;
        DAT_00fd98 = uVar2 | 0x20;
      }
      else {
        uVar2 = DAT_00fd98;
        DAT_00fd98 = uVar2 & 0xffdf;
      }
    }
    else {
      uVar2 = DAT_00fd98;
      if ((uVar2 & 2) == 0) {
        uVar2 = DAT_00fd98;
        DAT_00fd98 = uVar2 | 0x20;
      }
    }
    __atomic(1);
    uVar2 = T2IC;
    T2IC = uVar2 & 0xff3f | 0xc0;
    if (DAT_00f507 == '\0') {
      DAT_00f507 = '\r';
    }
  }
  DAT_00f507 = DAT_00f507 + -1;
  FUN_0e6ccc();
  uVar2 = DAT_00fd96;
  if ((uVar2 & 0x8000) != 0) {
    if (DAT_00f506 == '\0') {
      uVar2 = DAT_00f862;
      DAT_00f862 = uVar2 | 0x20;
      uVar2 = DAT_00fd9c;
      DAT_00fd9c = uVar2 | 0x10;
      uVar2 = DAT_00fdc4;
      DAT_00fdc4 = uVar2 | 0x400;
      DAT_00f506 = '\x01';
    }
    else if (DAT_00f506 == '\x01') {
      DAT_00f506 = '\x02';
    }
    else if (DAT_00f506 == '\x02') {
      uVar2 = DAT_00f85c;
      DAT_00f85c = uVar2 & 0xffdf;
      uVar2 = DAT_00fd9c;
      uVar3 = DAT_00fdc4;
      DAT_00fdc4 = uVar3 & 0xfbff | ((uVar2 & 0x20) >> 5) << 10;
      uVar2 = DAT_00fd9c;
      DAT_00fd9c = uVar2 & 0xffef;
      uVar2 = DAT_00f862;
      DAT_00f862 = uVar2 & 0xffdf;
      DAT_00f506 = '\x03';
    }
    else if (DAT_00f506 == '\x03') {
      uVar2 = DAT_00f85c;
      if ((uVar2 & 0x20) != 0) {
        uVar2 = DAT_00fd98;
        DAT_00fd98 = uVar2 | 1;
      }
      uVar2 = DAT_00fd96;
      DAT_00fd96 = uVar2 & 0x7fff;
      DAT_00f506 = '\0';
    }
    else {
      DAT_00f506 = '\0';
    }
  }
  sVar1 = DAT_00f854;
  uVar2 = DAT_00f856;
  if ((uVar2 & 0xff) - 0xff != (ushort)(sVar1 != -1) || sVar1 != -1) {
    uVar2 = DAT_00f85c;
    DAT_00f85c = uVar2 & 0xffdf;
    uVar2 = DAT_00f85a;
    DAT_00f85a = uVar2 & 0xffdf;
  }
  uVar4 = DAT_00fdc4;
  FUN_0e6ab2(uVar4);
  FUN_0e85d8();
  FUN_0e85c8();
  func_0x00018c();
  return;
}


/* ---- disassembly ----
0e5f02  calls 0x0e600e
0e5f06  movb RL4,0xf507
0e5f0a  cmpb RL4,#0x0
0e5f0c  jmpr cc_EQ,0x0e5f16
0e5f0e  jb 0xfd98.0x4,0x0e5f16
0e5f12  jnb 0xfd98.0x1,0x0e5f44
0e5f16  LAB_0e5f16: jnb 0xfd98.0x4,0x0e5f22
0e5f1a  jb 0xfd98.0x1,0x0e5f2e
0e5f1e  bset 0xfd98.0x5
0e5f20  jmpr cc_UC,0x0e5f2e
0e5f22  LAB_0e5f22: jnb 0xfd98.0x1,0x0e5f2a
0e5f26  bclr 0xfd98.0x5
0e5f28  jmpr cc_UC,0x0e5f2e
0e5f2a  LAB_0e5f2a: bset 0xfd98.0x4
0e5f2c  bset 0xfd98.0x5
0e5f2e  LAB_0e5f2e: atomic #0x1
0e5f30  extr #0x1
0e5f32  bfldl 0xff60,#0xc0,#0xc0
0e5f36  movb RL4,0xf507
0e5f3a  cmpb RL4,#0x0
0e5f3c  jmpr cc_NE,0x0e5f44
0e5f3e  movb RL5,#0xd
0e5f40  movb 0xf507,RL5
0e5f44  LAB_0e5f44: addb 0xf507,0xff1e
0e5f48  calls 0x0e6ccc
0e5f4c  jnb 0xfd96.0xf,0x0e5fb6
0e5f50  movb RL4,0xf506
0e5f54  cmpb RL4,#0x0
0e5f56  jmpr cc_EQ,0x0e5f66
0e5f58  cmpb RL4,#0x1
0e5f5a  jmpr cc_EQ,0x0e5f7a
0e5f5c  cmpb RL4,#0x2
0e5f5e  jmpr cc_EQ,0x0e5f82
0e5f60  cmpb RL4,#0x3
0e5f62  jmpr cc_EQ,0x0e5f9c
0e5f64  jmpr cc_UC,0x0e5fb2
0e5f66  LAB_0e5f66: mov r4,#0x20
0e5f6a  or 0xf862,r4
0e5f6e  bset 0xfd9c.0x4
0e5f70  bset 0xfdc4.0xa
0e5f72  movb RL4,#0x1
0e5f74  movb 0xf506,RL4
0e5f78  jmpr cc_UC,0x0e5fb6
0e5f7a  LAB_0e5f7a: movb RL4,#0x2
0e5f7c  movb 0xf506,RL4
0e5f80  jmpr cc_UC,0x0e5fb6
0e5f82  LAB_0e5f82: mov r4,#0xffdf
0e5f86  and 0xf85c,r4
0e5f8a  bmov 0xfdc4.0xa,0xfd9c.0x5
0e5f8e  bclr 0xfd9c.0x4
0e5f90  and 0xf862,r4
0e5f94  movb RL4,#0x3
0e5f96  movb 0xf506,RL4
0e5f9a  jmpr cc_UC,0x0e5fb6
0e5f9c  LAB_0e5f9c: mov r4,0xf85c
0e5fa0  and r4,#0x20
0e5fa4  cmp r4,#0x0
0e5fa6  jmpr cc_EQ,0x0e5faa
0e5fa8  bset 0xfd98.0x0
0e5faa  LAB_0e5faa: bclr 0xfd96.0xf
0e5fac  movb 0xf506,0xff1c
0e5fb0  jmpr cc_UC,0x0e5fb6
0e5fb2  LAB_0e5fb2: movb 0xf506,0xff1c
0e5fb6  LAB_0e5fb6: mov r4,0xf854
0e5fba  mov r5,0xf856
0e5fbe  and r4,#0xffff
0e5fc2  and r5,#0xff
0e5fc6  sub r4,#0xffff
0e5fca  subc r5,#0xff
0e5fce  jmpr cc_EQ,0x0e5fdc
0e5fd0  mov r4,#0xffdf
0e5fd4  and 0xf85c,r4
0e5fd8  and 0xf85a,r4
0e5fdc  LAB_0e5fdc: mov r12,0xfdc4
0e5fe0  calls 0x0e6ab2
0e5fe4  calls 0x0e85d8
0e5fe8  calls 0x0e85c8
0e5fec  trap #0x00018c
0e5fee  rets
*/
