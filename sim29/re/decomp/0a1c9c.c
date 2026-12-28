// FUN_0a1c9c @ 0a1c9c  (94 bytes)

void FUN_0a1c9c(void)

{
  char cVar1;
  short sVar2;
  byte bVar3;
  ushort uVar4;
  
  sVar2 = DAT_00c0f6;
  cVar1 = DAT_00c05f;
  if ((*(char *)(uint3)(sVar2 + 1) == cVar1) && (uVar4 = DAT_00fd06, (uVar4 & 0x80) != 0)) {
    if (*(char *)(uint3)(sVar2 + 2) == '\0') {
      bVar3 = DAT_00c940;
      if (*(char *)(uint3)((ushort)bVar3 * 0xe + 0x5321) == '\0') {
        FUN_0df536();
      }
      else {
        DAT_00c061 = 0x22;
      }
    }
    else {
      DAT_00c061 = 0x31;
    }
  }
  else {
    DAT_00c061 = 0x22;
  }
  return;
}


/* ---- disassembly ----
0a1c9c  mov [-r0],r6
0a1c9e  mov r4,0xc0f6
0a1ca2  movb RL5,[r4+#0x1]
0a1ca6  cmpb RL5,0xc05f
0a1caa  jmpr cc_NE,0x0a1cee
0a1cac  jnb 0xfd06.0x7,0x0a1cee
0a1cb0  movb RL5,[r4+#0x2]
0a1cb4  cmpb RL5,#0x0
0a1cb6  jmpr cc_NE,0x0a1ce4
0a1cb8  movbz r5,0xc940
0a1cbc  mov r6,r5
0a1cbe  shl r6,#0x3
0a1cc0  sub r6,r5
0a1cc2  shl r6,#0x1
0a1cc4  movb RL4,[r6+#0x5321]
0a1cc8  cmpb RL4,#0x0
0a1cca  jmpr cc_NE,0x0a1cda
0a1ccc  mov r4,[r6+#0x5326]
0a1cd0  mov r5,[r6+#0x5328]
0a1cd4  calls 0x0df536
0a1cd8  jmpr cc_UC,0x0a1cf6
0a1cda  LAB_0a1cda: movb RL4,#0x22
0a1cde  movb 0xc061,RL4
0a1ce2  jmpr cc_UC,0x0a1cf6
0a1ce4  LAB_0a1ce4: movb RL4,#0x31
0a1ce8  movb 0xc061,RL4
0a1cec  jmpr cc_UC,0x0a1cf6
0a1cee  LAB_0a1cee: movb RL4,#0x22
0a1cf2  movb 0xc061,RL4
0a1cf6  LAB_0a1cf6: mov r6,[r0+]
0a1cf8  rets
*/
