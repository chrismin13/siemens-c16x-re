// FUN_0cc60e @ 0cc60e  (336 bytes)

void FUN_0cc60e(void)

{
  short sVar1;
  ushort uVar2;
  byte bVar3;
  
  bVar3 = DAT_00e3cb;
  uVar2 = (ushort)bVar3;
  DAT_00e28e = *(undefined1 *)((uint3)(uVar2 + 0x1c2c) + 0xf4000);
  DAT_00e28f = *(undefined1 *)((uint3)((short)&DAT_0018f0 + uVar2) + 0xf4000);
  DAT_00e290 = *(undefined1 *)((uint3)((short)&DAT_001b3a + uVar2) + 0xf4000);
  sVar1 = uVar2 * 2;
  DAT_00e47a = *(undefined2 *)((uint3)(ushort)((short)&DAT_001f02 + sVar1) + 0xf4000);
  DAT_00e299 = *(undefined1 *)((uint3)((short)&DAT_0018ba + uVar2) + 0xf4000);
  DAT_00e298 = *(undefined1 *)((uint3)((short)&DAT_001f2a + uVar2) + 0xf4000);
  DAT_00e47c = *(undefined2 *)((uint3)(ushort)((short)&DAT_001e86 + sVar1) + 0xf4000);
  DAT_00e47e = *(undefined2 *)((uint3)(ushort)((short)&DAT_001eae + sVar1) + 0xf4000);
  DAT_00e480 = *(undefined2 *)((uint3)(sVar1 + 0x1e9a) + 0xf4000);
  DAT_00e482 = *(undefined2 *)((uint3)(sVar1 + 0x1e72) + 0xf4000);
  DAT_00e484._1_1_ = *(undefined1 *)((uint3)((short)&DAT_001f20 + uVar2) + 0xf4000);
  DAT_00e484._0_1_ = 0;
  DAT_00e29a = *(undefined1 *)((uint3)((short)&DAT_001f16 + uVar2) + 0xf4000);
  DAT_00e291 = *(undefined1 *)((uint3)((short)&DAT_001dfc + uVar2) + 0xf4000);
  DAT_00e292 = *(undefined1 *)((uint3)((short)&DAT_001a00 + uVar2) + 0xf4000);
  DAT_00e293 = *(undefined1 *)((uint3)((short)&DAT_00196a + uVar2) + 0xf4000);
  DAT_00e294 = *(undefined1 *)((uint3)((short)&DAT_001974 + uVar2) + 0xf4000);
  DAT_00e295 = *(undefined1 *)((uint3)((short)&DAT_0017a8 + uVar2) + 0xf4000);
  DAT_00e296 = *(undefined1 *)((uint3)((short)&DAT_0017b2 + uVar2) + 0xf4000);
  DAT_00e486 = *(undefined2 *)((uint3)(ushort)((short)&DAT_0019a0 + sVar1) + 0xf4000);
  DAT_00e488 = *(undefined1 *)((uint3)((short)&DAT_001c12 + uVar2) + 0xf4000);
  DAT_00fdb8 = *(undefined2 *)((uint3)(ushort)((short)&DAT_001d44 + sVar1) + 0xf4000);
  DAT_00fdba = *(undefined2 *)((uint3)(sVar1 + 0x1d58) + 0xf4000);
  DAT_00e297 = *(undefined1 *)((uint3)((short)&DAT_001996 + uVar2) + 0xf4000);
  return;
}


/* ---- disassembly ----
0cc60e  movbz r12,0xe3cb
0cc612  extp 0x3d, #0x2
0cc616  movb RL4,[r12+#0x1c2c]
0cc61a  nop
0cc61c  movb 0xe28e,RL4
0cc620  extp 0x3d, #0x2
0cc624  movb RL5,[r12+#0x18f0]
0cc628  nop
0cc62a  movb 0xe28f,RL5
0cc62e  extp 0x3d, #0x2
0cc632  movb RL3,[r12+#0x1b3a]
0cc636  nop
0cc638  movb 0xe290,RL3
0cc63c  mov r13,r12
0cc63e  shl r13,#0x1
0cc640  extp 0x3d, #0x2
0cc644  mov r4,[r13+#0x1f02]
0cc648  nop
0cc64a  mov 0xe47a,r4
0cc64e  extp 0x3d, #0x2
0cc652  movb RL4,[r12+#0x18ba]
0cc656  nop
0cc658  movb 0xe299,RL4
0cc65c  extp 0x3d, #0x2
0cc660  movb RL2,[r12+#0x1f2a]
0cc664  nop
0cc666  movb 0xe298,RL2
0cc66a  extp 0x3d, #0x2
0cc66e  mov r4,[r13+#0x1e86]
0cc672  nop
0cc674  mov 0xe47c,r4
0cc678  extp 0x3d, #0x2
0cc67c  mov r5,[r13+#0x1eae]
0cc680  nop
0cc682  mov 0xe47e,r5
0cc686  extp 0x3d, #0x2
0cc68a  mov r2,[r13+#0x1e9a]
0cc68e  nop
0cc690  mov 0xe480,r2
0cc694  extp 0x3d, #0x2
0cc698  mov r3,[r13+#0x1e72]
0cc69c  nop
0cc69e  mov 0xe482,r3
0cc6a2  extp 0x3d, #0x2
0cc6a6  movb RL4,[r12+#0x1f20]
0cc6aa  nop
0cc6ac  movb 0xe485,RL4
0cc6b0  movb 0xe484,0xff1c
0cc6b4  extp 0x3d, #0x2
0cc6b8  movb RL5,[r12+#0x1f16]
0cc6bc  nop
0cc6be  movb 0xe29a,RL5
0cc6c2  extp 0x3d, #0x2
0cc6c6  movb RL3,[r12+#0x1dfc]
0cc6ca  nop
0cc6cc  movb 0xe291,RL3
0cc6d0  extp 0x3d, #0x2
0cc6d4  movb RL2,[r12+#0x1a00]
0cc6d8  nop
0cc6da  movb 0xe292,RL2
0cc6de  extp 0x3d, #0x2
0cc6e2  movb RL1,[r12+#0x196a]
0cc6e6  nop
0cc6e8  movb 0xe293,RL1
0cc6ec  extp 0x3d, #0x2
0cc6f0  movb RL4,[r12+#0x1974]
0cc6f4  nop
0cc6f6  movb 0xe294,RL4
0cc6fa  extp 0x3d, #0x2
0cc6fe  movb RL4,[r12+#0x17a8]
0cc702  nop
0cc704  movb 0xe295,RL4
0cc708  extp 0x3d, #0x2
0cc70c  movb RL4,[r12+#0x17b2]
0cc710  nop
0cc712  movb 0xe296,RL4
0cc716  extp 0x3d, #0x2
0cc71a  mov r4,[r13+#0x19a0]
0cc71e  nop
0cc720  mov 0xe486,r4
0cc724  extp 0x3d, #0x2
0cc728  movb RL4,[r12+#0x1c12]
0cc72c  nop
0cc72e  movb 0xe488,RL4
0cc732  extp 0x3d, #0x2
0cc736  mov r4,[r13+#0x1d44]
0cc73a  nop
0cc73c  mov 0xfdb8,r4
0cc740  extp 0x3d, #0x2
0cc744  mov r4,[r13+#0x1d58]
0cc748  nop
0cc74a  mov 0xfdba,r4
0cc74e  extp 0x3d, #0x2
0cc752  movb RL4,[r12+#0x1996]
0cc756  nop
0cc758  movb 0xe297,RL4
0cc75c  rets
*/
