// FUN_0b5f32 @ 0b5f32  (38 bytes)

void FUN_0b5f32(void)

{
  undefined2 uVar1;
  byte bVar2;
  short sVar3;
  short sVar4;
  
  sVar3 = T1;
  sVar4 = DAT_00d7ca;
  DAT_00d7ca = sVar4 + sVar3;
  bVar2 = DAT_00e799;
  sVar4 = DAT_00d7ca;
  DAT_00d7ca = sVar4 + (ushort)bVar2;
  uVar1 = DAT_00d7ca;
  FUN_0df4b4(uVar1);
  sVar4 = FUN_0df466();
  DAT_00d7ca = sVar4 * 2 + 1;
  return;
}


/* ---- disassembly ----
0b5f32  mov r4,0xfe52
0b5f36  add 0xd7ca,r4
0b5f3a  movbz r4,0xe799
0b5f3e  add 0xd7ca,r4
0b5f42  mov r12,0xd7ca
0b5f46  calls 0x0df4b4
0b5f4a  calls 0x0df466
0b5f4e  shl r4,#0x1
0b5f50  add r4,#0x1
0b5f52  mov 0xd7ca,r4
0b5f56  rets
*/
