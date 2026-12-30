// lib_rt_wordcopy_near @ 0df52c  (10 bytes)

/* Tasking C166 runtime struct word-copy: copies R3 words from [R4+] to [R10+] */

void lib_rt_wordcopy_near(void)

{
  bool bVar1;
  ushort uVar2;
  ushort in_r3;
  ushort in_r4;
  ushort in_r10;
  
  do {
    uVar2 = in_r4 & 0x3fff;
    in_r4 = in_r4 + 2;
    *(undefined2 *)((uint3)(in_r10 & 0x3fff) + 0xf0000) = *(undefined2 *)((uint3)uVar2 + 0xf0000);
    in_r10 = in_r10 + 2;
    bVar1 = 1 < in_r3;
    in_r3 = in_r3 - 1;
  } while (bVar1);
  return;
}


/* ---- disassembly ----
0df52c  mov [r10],[r4+]
0df52e  add r10,#0x2
0df530  cmpd1 r3,#0x1
0df532  jmpr cc_UGT,0x0df52c
0df534  rets
*/
