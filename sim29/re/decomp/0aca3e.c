// FUN_0aca3e @ 0aca3e  (42 bytes)

void FUN_0aca3e(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd30;
  if (((((uVar1 & 2) == 0) && (uVar1 = DAT_00fd86, (uVar1 & 8) == 0)) &&
      (uVar1 = DAT_00fdf4, (uVar1 & 0x100) == 0)) &&
     ((uVar1 = DAT_00fdf4, (uVar1 & 0x400) == 0 && (uVar1 = DAT_00fd9e, (uVar1 & 4) == 0)))) {
    uVar1 = PSW;
    PSW = uVar1 & 0xffbf;
  }
  else {
    uVar1 = PSW;
    PSW = uVar1 | 0x40;
  }
  uVar2 = DAT_00fd30;
  uVar3 = PSW;
  uVar1 = DAT_00fd30;
  DAT_00fd30 = uVar1 & 0xfffe | (uVar3 & 0x40) >> 6;
  return;
}


/* ---- disassembly ----
0aca3e  jb 0xfd30.0x1,0x0aca5c
0aca42  jmpr cc_UC,0x0aca44
0aca44  LAB_0aca44: jb 0xfd86.0x3,0x0aca5c
0aca48  jmpr cc_UC,0x0aca4a
0aca4a  LAB_0aca4a: jb 0xfdf4.0x8,0x0aca5c
0aca4e  jmpr cc_UC,0x0aca50
0aca50  LAB_0aca50: jb 0xfdf4.0xa,0x0aca5c
0aca54  jmpr cc_UC,0x0aca56
0aca56  LAB_0aca56: jb 0xfd9e.0x2,0x0aca5c
0aca5a  jmpr cc_UC,0x0aca60
0aca5c  LAB_0aca5c: bset 0xff10.0x6
0aca5e  jmpr cc_UC,0x0aca62
0aca60  LAB_0aca60: bclr 0xff10.0x6
0aca62  LAB_0aca62: bmov 0xfd30.0x0,0xff10.0x6
0aca66  rets
*/
