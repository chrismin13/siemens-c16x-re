// FUN_0d3938 @ 0d3938  (20 bytes)

void FUN_0d3938(void)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    FUN_0d394c();
    uVar1 = uVar1 + 1;
  } while (uVar1 < 10);
  return;
}


/* ---- disassembly ----
0d3938  mov [-r0],r9
0d393a  mov r9,#0x0
0d393c  LAB_0d393c: calls 0x0d394c
0d3940  add r9,#0x1
0d3942  cmp r9,#0xa
0d3946  jmpr cc_C,0x0d393c
0d3948  mov r9,[r0+]
0d394a  rets
*/
