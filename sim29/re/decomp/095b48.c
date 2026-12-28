// FUN_095b48 @ 095b48  (214 bytes)

void FUN_095b48(void)

{
  short sVar1;
  char cVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fd64;
  DAT_00fd64 = uVar3 & 0xbfff;
  uVar3 = DAT_00fdf0;
  DAT_00fdf0 = uVar3 | 4;
  uVar3 = DAT_00fd64;
  if ((uVar3 & 0x4000) != 0) {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  uVar3 = DAT_00fd64;
  DAT_00fd64 = uVar3 & 0xdfff;
  uVar3 = DAT_00fdf0;
  DAT_00fdf0 = uVar3 | 2;
  uVar3 = DAT_00fd64;
  if ((uVar3 & 0x2000) != 0) {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  uVar3 = DAT_00fd64;
  DAT_00fd64 = uVar3 & 0x7fff;
  uVar3 = DAT_00fdf0;
  DAT_00fdf0 = uVar3 | 8;
  uVar3 = DAT_00fd64;
  if ((uVar3 & 0x8000) != 0) {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  uVar3 = DAT_00fd66;
  DAT_00fd66 = uVar3 & 0xfffe;
  uVar3 = DAT_00fdf0;
  DAT_00fdf0 = uVar3 | 0x10;
  uVar3 = DAT_00fd66;
  if ((uVar3 & 1) != 0) {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  DAT_00e2e1 = 0;
  DAT_00e2e8 = 0xff;
  cVar2 = DAT_00e2e1;
  if (cVar2 != '\0') {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  DAT_00e2e2 = 0;
  DAT_00e2e9 = 0xff;
  cVar2 = DAT_00e2e2;
  if (cVar2 != '\0') {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  DAT_00e2e3 = 0;
  DAT_00e2ea = 0xff;
  cVar2 = DAT_00e2e3;
  if (cVar2 != '\0') {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  DAT_00d246 = 0;
  DAT_00e2e4 = 0;
  DAT_00e2eb = 0xff;
  cVar2 = DAT_00e2e4;
  if (cVar2 != '\0') {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  DAT_00e2e5 = 0;
  DAT_00e2ec = 0xff;
  cVar2 = DAT_00e2e5;
  if (cVar2 != '\0') {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  DAT_00e2e6 = 0;
  DAT_00e2ed = 0xff;
  cVar2 = DAT_00e2e6;
  if (cVar2 != '\0') {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  DAT_00e2e7 = 0;
  DAT_00e2ee = 0xff;
  cVar2 = DAT_00e2e7;
  if (cVar2 != '\0') {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  DAT_00d244 = 0;
  DAT_00d248 = 0xffff;
  sVar1 = DAT_00d244;
  if (sVar1 != 0) {
    uVar3 = DAT_00fd9a;
    DAT_00fd9a = uVar3 | 0x80;
    uVar3 = DAT_00fdf0;
    DAT_00fdf0 = uVar3 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
095b48  bclr 0xfd64.0xe
095b4a  bset 0xfdf0.0x2
095b4c  jnb 0xfd64.0xe,0x095b54
095b50  bset 0xfd9a.0x7
095b52  bclr 0xfdf0.0xe
095b54  LAB_095b54: bclr 0xfd64.0xd
095b56  bset 0xfdf0.0x1
095b58  jnb 0xfd64.0xd,0x095b60
095b5c  bset 0xfd9a.0x7
095b5e  bclr 0xfdf0.0xe
095b60  LAB_095b60: bclr 0xfd64.0xf
095b62  bset 0xfdf0.0x3
095b64  jnb 0xfd64.0xf,0x095b6c
095b68  bset 0xfd9a.0x7
095b6a  bclr 0xfdf0.0xe
095b6c  LAB_095b6c: bclr 0xfd66.0x0
095b6e  bset 0xfdf0.0x4
095b70  jnb 0xfd66.0x0,0x095b78
095b74  bset 0xfd9a.0x7
095b76  bclr 0xfdf0.0xe
095b78  LAB_095b78: movb 0xe2e1,0xff1c
095b7c  movb 0xe2e8,0xff1e
095b80  movb RL4,0xe2e1
095b84  cmpb RL4,#0x0
095b86  jmpr cc_EQ,0x095b8c
095b88  bset 0xfd9a.0x7
095b8a  bclr 0xfdf0.0xe
095b8c  LAB_095b8c: movb 0xe2e2,0xff1c
095b90  movb 0xe2e9,0xff1e
095b94  movb RL4,0xe2e2
095b98  cmpb RL4,#0x0
095b9a  jmpr cc_EQ,0x095ba0
095b9c  bset 0xfd9a.0x7
095b9e  bclr 0xfdf0.0xe
095ba0  LAB_095ba0: movb 0xe2e3,0xff1c
095ba4  movb 0xe2ea,0xff1e
095ba8  movb RL4,0xe2e3
095bac  cmpb RL4,#0x0
095bae  jmpr cc_EQ,0x095bb4
095bb0  bset 0xfd9a.0x7
095bb2  bclr 0xfdf0.0xe
095bb4  LAB_095bb4: mov 0xd246,0xff1c
095bb8  movb 0xe2e4,0xff1c
095bbc  movb 0xe2eb,0xff1e
095bc0  movb RL4,0xe2e4
095bc4  cmpb RL4,#0x0
095bc6  jmpr cc_EQ,0x095bcc
095bc8  bset 0xfd9a.0x7
095bca  bclr 0xfdf0.0xe
095bcc  LAB_095bcc: movb 0xe2e5,0xff1c
095bd0  movb 0xe2ec,0xff1e
095bd4  movb RL4,0xe2e5
095bd8  cmpb RL4,#0x0
095bda  jmpr cc_EQ,0x095be0
095bdc  bset 0xfd9a.0x7
095bde  bclr 0xfdf0.0xe
095be0  LAB_095be0: movb 0xe2e6,0xff1c
095be4  movb 0xe2ed,0xff1e
095be8  movb RL4,0xe2e6
095bec  cmpb RL4,#0x0
095bee  jmpr cc_EQ,0x095bf4
095bf0  bset 0xfd9a.0x7
095bf2  bclr 0xfdf0.0xe
095bf4  LAB_095bf4: movb 0xe2e7,0xff1c
095bf8  movb 0xe2ee,0xff1e
095bfc  movb RL4,0xe2e7
095c00  cmpb RL4,#0x0
095c02  jmpr cc_EQ,0x095c08
095c04  bset 0xfd9a.0x7
095c06  bclr 0xfdf0.0xe
095c08  LAB_095c08: mov 0xd244,0xff1c
095c0c  mov 0xd248,0xff1e
095c10  mov r4,0xd244
095c14  cmp r4,#0x0
095c16  jmpr cc_EQ,0x095c1c
095c18  bset 0xfd9a.0x7
095c1a  bclr 0xfdf0.0xe
095c1c  LAB_095c1c: rets
*/
