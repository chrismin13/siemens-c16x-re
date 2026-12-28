// FUN_0c53c4 @ 0c53c4  (14 bytes)

void FUN_0c53c4(short param_1)

{
  ushort uVar1;
  
  *(undefined2 *)(uint3)(param_1 + 0x6a) = 0;
  uVar1 = DAT_00fdb2;
  DAT_00fdb2 = uVar1 & 0xffbf;
  uVar1 = DAT_00fdb2;
  DAT_00fdb2 = uVar1 & 0xfff7;
  uVar1 = DAT_00fdb2;
  DAT_00fdb2 = uVar1 & 0xffdf;
  return;
}


/* ---- disassembly ----
0c53c4  mov r4,#0x0
0c53c6  mov [r12+#0x6a],r4
0c53ca  bclr 0xfdb2.0x6
0c53cc  bclr 0xfdb2.0x3
0c53ce  bclr 0xfdb2.0x5
0c53d0  ret
*/
