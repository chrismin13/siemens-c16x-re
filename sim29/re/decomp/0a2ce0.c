// FUN_0a2ce0 @ 0a2ce0  (118 bytes)

void FUN_0a2ce0(void)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  
  uVar1 = DAT_00c0f6;
  if (*(byte *)(uint3)uVar1 < 4) {
    bVar2 = DAT_00e091;
    if ((bVar2 >> (ushort)*(byte *)(uint3)uVar1 & 1) == 0) {
      cVar3 = FUN_0ad386(0,0x18,*(undefined1 *)(uint3)uVar1);
      uVar1 = DAT_00c0f6;
      bVar2 = DAT_00e091;
      DAT_00e091 = bVar2 | (byte)(1 << (ushort)*(byte *)(uint3)uVar1);
    }
    else {
      uVar1 = DAT_00c0f6;
      cVar3 = FUN_0ad386(1,0x18,*(undefined1 *)(uint3)uVar1);
      DAT_00e091 = 0;
    }
    if (cVar3 == '\x03') {
      DAT_00c061 = 0;
    }
    else {
      DAT_00c061 = 0x22;
    }
  }
  else {
    DAT_00c061 = 0x22;
  }
  return;
}


/* ---- disassembly ----
0a2ce0  mov [-r0],r6
0a2ce2  mov r4,0xc0f6
0a2ce6  movb RL5,[r4]
0a2ce8  cmpb RL5,#0x4
0a2cea  jmpr cc_NC,0x0a2d4a
0a2cec  movb RL5,[r4]
0a2cee  movbz r5,RL5
0a2cf0  movbz r2,0xe091
0a2cf4  shr r2,r5
0a2cf6  andb RL2,#0x1
0a2cf8  cmpb RL2,#0x0
0a2cfa  jmpr cc_NE,0x0a2d1e
0a2cfc  mov r12,#0x0
0a2cfe  mov r13,#0x18
0a2d02  movb RL5,[r4]
0a2d04  movbz r14,RL5
0a2d06  calls 0x0ad386
0a2d0a  movb RL6,RL4
0a2d0c  mov r4,0xc0f6
0a2d10  movb RL5,[r4]
0a2d12  movbz r5,RL5
0a2d14  mov r2,#0x1
0a2d16  shl r2,r5
0a2d18  orb 0xe091,RL2
0a2d1c  jmpr cc_UC,0x0a2d36
0a2d1e  LAB_0a2d1e: mov r12,#0x1
0a2d20  mov r13,#0x18
0a2d24  mov r4,0xc0f6
0a2d28  movb RL5,[r4]
0a2d2a  movbz r14,RL5
0a2d2c  calls 0x0ad386
0a2d30  movb RL6,RL4
0a2d32  movb 0xe091,0xff1c
0a2d36  LAB_0a2d36: cmpb RL6,#0x3
0a2d38  jmpr cc_NE,0x0a2d40
0a2d3a  movb 0xc061,0xff1c
0a2d3e  jmpr cc_UC,0x0a2d52
0a2d40  LAB_0a2d40: movb RL4,#0x22
0a2d44  movb 0xc061,RL4
0a2d48  jmpr cc_UC,0x0a2d52
0a2d4a  LAB_0a2d4a: movb RL4,#0x22
0a2d4e  movb 0xc061,RL4
0a2d52  LAB_0a2d52: mov r6,[r0+]
0a2d54  rets
*/
