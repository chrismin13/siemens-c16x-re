// FUN_0d0a44 @ 0d0a44  (216 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0d0a44(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd62;
  DAT_00fd62 = uVar1 | 0x800;
  uVar3 = 0x10;
  uVar1 = DAT_00fd94;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = DAT_00d204;
    if ((uVar1 < _DAT_001a56) && (uVar1 = DAT_00fd94, (uVar1 & 0x40) != 0)) {
      uVar3 = 0x12;
    }
    else {
      uVar1 = DAT_00d204;
      if ((_DAT_001a54 < uVar1) && (uVar1 = DAT_00fd94, (uVar1 & 0x40) != 0)) {
        uVar3 = 0x14;
      }
      else {
        uVar1 = DAT_00fd62;
        DAT_00fd62 = uVar1 & 0xf7ff;
      }
    }
  }
  else {
    uVar3 = 0x11;
  }
  *(ushort *)(uint3)_DAT_0064de = *(ushort *)(uint3)_DAT_0064de & 0xffef | (uVar3 >> 4) << 4;
  if ((uVar3 >> 4 != 0) && (((*(ushort *)(uint3)_DAT_0064de & 0x200) == 0 || ((uVar3 & 0xf) != 0))))
  {
    FUN_0ae28c(0x2d,uVar3,DAT_00173b,DAT_001791,1);
    uVar2 = PSW;
  }
  uVar2 = PSW;
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar2 = DAT_00fd60;
  uVar3 = PSW;
  uVar1 = DAT_00fd60;
  DAT_00fd60 = uVar1 & 0xfbff | ((uVar3 & 0x40) >> 6) << 10;
  uVar2 = PSW;
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar2 = DAT_00fd62;
  uVar3 = PSW;
  uVar1 = DAT_00fd62;
  DAT_00fd62 = uVar1 & 0xfffe | (uVar3 & 0x40) >> 6;
  DAT_00e2d9 = (byte)*(undefined2 *)(uint3)_DAT_0064de & 0xf;
  uVar1 = DAT_00fd60;
  if ((uVar1 & 0x400) != 0) {
    uVar1 = DAT_00fd62;
    DAT_00fd62 = uVar1 & 0xf7ff;
  }
  return;
}


/* ---- disassembly ----
0d0a44  mov [-r0],r9
0d0a46  bset 0xfd62.0xb
0d0a48  mov r9,#0x10
0d0a4c  jnb 0xfd94.0x7,0x0d0a56
0d0a50  mov r9,#0x11
0d0a54  jmpr cc_UC,0x0d0a80
0d0a56  LAB_0d0a56: mov r4,0xd204
0d0a5a  cmp r4,0x1a56
0d0a5e  jmpr cc_NC,0x0d0a6a
0d0a60  jnb 0xfd94.0x6,0x0d0a6a
0d0a64  mov r9,#0x12
0d0a68  jmpr cc_UC,0x0d0a80
0d0a6a  LAB_0d0a6a: mov r4,0xd204
0d0a6e  cmp r4,0x1a54
0d0a72  jmpr cc_ULE,0x0d0a7e
0d0a74  jnb 0xfd94.0x6,0x0d0a7e
0d0a78  mov r9,#0x14
0d0a7c  jmpr cc_UC,0x0d0a80
0d0a7e  LAB_0d0a7e: bclr 0xfd62.0xb
0d0a80  LAB_0d0a80: mov r4,#0x10
0d0a84  and r4,r9
0d0a86  shr r4,#0x4
0d0a88  mov r5,0x64de
0d0a8c  and r4,#0x1
0d0a8e  shl r4,#0x4
0d0a90  mov r2,[r5]
0d0a92  and r2,#0xffef
0d0a96  or r2,r4
0d0a98  shr r4,#0x4
0d0a9a  mov [r5],r2
0d0a9c  cmp r4,#0x0
0d0a9e  jmpr cc_EQ,0x0d0ade
0d0aa0  jmpr cc_UC,0x0d0aa2
0d0aa2  LAB_0d0aa2: mov r4,0x64de
0d0aa6  mov r5,[r4]
0d0aa8  jnb r5.0x9,0x0d0abc
0d0aac  jmpr cc_UC,0x0d0aae
0d0aae  LAB_0d0aae: mov r4,#0xf
0d0ab0  and r4,r9
0d0ab2  cmp r4,#0x0
0d0ab4  jmpr cc_NE,0x0d0abc
0d0ab6  jmpr cc_UC,0x0d0ab8
0d0ab8  LAB_0d0ab8: movb RL4,#0x0
0d0aba  jmpr cc_UC,0x0d0ada
0d0abc  LAB_0d0abc: mov r4,#0x1
0d0abe  mov [-r0],r4
0d0ac0  mov r12,#0x2d
0d0ac4  mov r13,r9
0d0ac6  movbz r14,0x173b
0d0aca  movbz r15,0x1791
0d0ace  calls 0x0ae28c
0d0ad2  add r0,#0x2
0d0ad4  movb RL4,#0x0
0d0ad6  bmov r4.0x0,0xff10.0x6
0d0ada  LAB_0d0ada: movbs r4,RL4
0d0adc  jmpr cc_UC,0x0d0aea
0d0ade  LAB_0d0ade: mov r4,0x64de
0d0ae2  mov r5,[r4]
0d0ae4  shr r5,#0x8
0d0ae6  and r5,#0x1
0d0ae8  mov r4,r5
0d0aea  LAB_0d0aea: cmp r4,#0x0
0d0aec  bmovn 0xff10.0x6,0xff10.0x3
0d0af0  bmov 0xfd60.0xa,0xff10.0x6
0d0af4  mov r4,0x64de
0d0af8  mov r5,[r4]
0d0afa  shr r5,#0x4
0d0afc  and r5,#0x1
0d0afe  cmp r5,#0x0
0d0b00  bmovn 0xff10.0x6,0xff10.0x3
0d0b04  bmov 0xfd62.0x0,0xff10.0x6
0d0b08  mov r5,[r4]
0d0b0a  and r5,#0xf
0d0b0e  movb 0xe2d9,RL5
0d0b12  jnb 0xfd60.0xa,0x0d0b18
0d0b16  bclr 0xfd62.0xb
0d0b18  LAB_0d0b18: mov r9,[r0+]
0d0b1a  ret
*/
