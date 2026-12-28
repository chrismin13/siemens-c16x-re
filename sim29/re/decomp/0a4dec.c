// FUN_0a4dec @ 0a4dec  (96 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0a4dec(void)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  uVar1 = DAT_00fdf2;
  if (((((uVar1 & 1) == 0) && (uVar1 = DAT_00fd22, (uVar1 & 4) == 0)) &&
      (uVar1 = DAT_00fdaa, (uVar1 & 0x4000) != 0)) &&
     ((DAT_002225 == '\x01' && (uVar1 = DAT_00fd22, (uVar1 & 0x20) == 0)))) {
    uVar1 = DAT_00f922;
    if (_DAT_0017c0 < (uVar1 & 0x3ff)) {
      uVar2 = DAT_00e09c;
      uVar2 = FUN_09853e(uVar2,1);
      DAT_00e09c = uVar2;
    }
    uVar2 = DAT_00e09b;
    bVar3 = FUN_09853e(uVar2,1);
    DAT_00e09b = bVar3;
    if (DAT_0018f9 <= bVar3) {
      bVar3 = DAT_00e09c;
      if (bVar3 < DAT_0018f8) {
        uVar1 = DAT_00fd22;
        DAT_00fd22 = uVar1 & 0xffef;
      }
      else {
        uVar1 = DAT_00fd22;
        DAT_00fd22 = uVar1 | 0x10;
      }
      uVar1 = DAT_00fd22;
      DAT_00fd22 = uVar1 | 0x20;
    }
  }
  return;
}


/* ---- disassembly ----
0a4dec  mov [-r0],r9
0a4dee  jb 0xfdf2.0x0,0x0a4e48
0a4df2  jb 0xfd22.0x2,0x0a4e48
0a4df6  jnb 0xfdaa.0xe,0x0a4e48
0a4dfa  movb RL4,0x2225
0a4dfe  cmpb RL4,#0x1
0a4e00  jmpr cc_NE,0x0a4e48
0a4e02  jb 0xfd22.0x5,0x0a4e48
0a4e06  mov r9,0xf922
0a4e0a  and r9,#0x3ff
0a4e0e  cmp r9,0x17c0
0a4e12  jmpr cc_ULE,0x0a4e22
0a4e14  movbz r12,0xe09c
0a4e18  mov r13,#0x1
0a4e1a  calls 0x09853e
0a4e1e  movb 0xe09c,RL4
0a4e22  LAB_0a4e22: movbz r12,0xe09b
0a4e26  mov r13,#0x1
0a4e28  calls 0x09853e
0a4e2c  movb 0xe09b,RL4
0a4e30  cmpb RL4,0x18f9
0a4e34  jmpr cc_C,0x0a4e48
0a4e36  movb RL5,0xe09c
0a4e3a  cmpb RL5,0x18f8
0a4e3e  jmpr cc_C,0x0a4e44
0a4e40  bset 0xfd22.0x4
0a4e42  jmpr cc_UC,0x0a4e46
0a4e44  LAB_0a4e44: bclr 0xfd22.0x4
0a4e46  LAB_0a4e46: bset 0xfd22.0x5
0a4e48  LAB_0a4e48: mov r9,[r0+]
0a4e4a  rets
*/
