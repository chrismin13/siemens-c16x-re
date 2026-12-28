// FUN_0b182c @ 0b182c  (98 bytes)

void FUN_0b182c(void)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  
  bVar2 = DAT_00c7d3;
  DAT_00c7d3 = bVar2 & 0xe9;
  bVar2 = DAT_00c7dd;
  DAT_00c7dd = bVar2 & 0xe9;
  bVar2 = DAT_00c7e7;
  DAT_00c7e7 = bVar2 & 0xe9;
  bVar2 = DAT_00c7f1;
  DAT_00c7f1 = bVar2 & 0xe9;
  bVar2 = DAT_00c7fb;
  DAT_00c7fb = bVar2 & 0xe9;
  uVar3 = 0;
  do {
    sVar1 = uVar3 * 0xc;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00f6a2 + sVar1) = 0;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00f6a0 + sVar1) = 0x1fe0;
    *(undefined1 *)(uint3)(ushort)((short)&DAT_00f69f + sVar1) = 0;
    *(undefined1 *)(uint3)(ushort)((short)&DAT_00f69e + sVar1) = 0xff;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00f69c + sVar1) = 0;
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00f69a + sVar1) = 0x1fe0;
    *(undefined1 *)(uint3)(ushort)((short)&DAT_00f699 + sVar1) = 0;
    *(undefined1 *)(uint3)(ushort)((short)&DAT_00f698 + sVar1) = 0xff;
    uVar3 = uVar3 + 1;
  } while (uVar3 < 4);
  return;
}


/* ---- disassembly ----
0b182c  movb RL4,#0xe9
0b1830  andb 0xc7d3,RL4
0b1834  andb 0xc7dd,RL4
0b1838  andb 0xc7e7,RL4
0b183c  andb 0xc7f1,RL4
0b1840  andb 0xc7fb,RL4
0b1844  mov r12,#0x0
0b1846  LAB_0b1846: mov r4,#0x0
0b1848  mov r13,r12
0b184a  shl r13,#0x2
0b184c  sub r13,r12
0b184e  shl r13,#0x2
0b1850  mov [r13+#0xf6a2],r4
0b1854  mov r4,#0x1fe0
0b1858  mov [r13+#0xf6a0],r4
0b185c  movb RL4,#0x0
0b185e  movb [r13+#0xf69f],RL4
0b1862  movb RL4,#0xff
0b1866  movb [r13+#0xf69e],RL4
0b186a  mov r4,#0x0
0b186c  mov [r13+#0xf69c],r4
0b1870  mov r4,#0x1fe0
0b1874  mov [r13+#0xf69a],r4
0b1878  movb RL4,#0x0
0b187a  movb [r13+#0xf699],RL4
0b187e  movb RL4,#0xff
0b1882  movb [r13+#0xf698],RL4
0b1886  add r12,#0x1
0b1888  cmp r12,#0x4
0b188a  jmpr cc_C,0x0b1846
0b188c  rets
*/
