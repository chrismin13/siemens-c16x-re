// FUN_0e5a04 @ 0e5a04  (28 bytes)

void FUN_0e5a04(void)

{
  ushort uVar1;
  
  uVar1 = CC7IC;
  CC7IC = uVar1 & 0xffbf;
  uVar1 = C1CSR;
  C1CSR = uVar1 | 1;
  DAT_00f9da = 0;
  DAT_00f9dc = 0;
  DAT_00f9de = 0;
  return;
}


/* ---- disassembly ----
0e5a04  extr #0x1
0e5a06  bclr 0xff86.0x6
0e5a08  mov r12,#0xef00
0e5a0c  mov r4,[r12]
0e5a0e  or r4,#0x1
0e5a10  mov [r12],r4
0e5a12  movb 0xf9da,0xff1c
0e5a16  mov 0xf9dc,0xff1c
0e5a1a  mov 0xf9de,0xff1c
0e5a1e  rets
*/
