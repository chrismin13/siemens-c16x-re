// FUN_0df52c @ 0df52c  (10 bytes)

void FUN_0df52c(void)

{
  undefined2 *puVar1;
  bool bVar2;
  ushort in_r3;
  ushort in_r4;
  ushort in_r10;
  
  do {
    puVar1 = (undefined2 *)(uint3)in_r4;
    in_r4 = in_r4 + 2;
    *(undefined2 *)(uint3)in_r10 = *puVar1;
    in_r10 = in_r10 + 2;
    bVar2 = 1 < in_r3;
    in_r3 = in_r3 - 1;
  } while (bVar2);
  return;
}


/* ---- disassembly ----
0df52c  mov [r10],[r4+]
0df52e  add r10,#0x2
0df530  cmpd1 r3,#0x1
0df532  jmpr cc_UGT,0x0df52c
0df534  rets
*/
