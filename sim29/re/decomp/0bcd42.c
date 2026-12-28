// FUN_0bcd42 @ 0bcd42  (60 bytes)

void FUN_0bcd42(void)

{
  byte bVar1;
  byte bVar2;
  undefined2 uVar3;
  
  bVar2 = DAT_00cca8;
  bVar1 = DAT_00cb92;
  uVar3 = FUN_0989e8(((((ushort)DAT_001866 + (ushort)DAT_001865 >> 1) + 200) - (ushort)bVar2) -
                     (ushort)bVar1,(short)&PECC5,0x1c7);
  DAT_00cb6e = uVar3;
  DAT_00cb70 = uVar3;
  DAT_00cb74 = uVar3;
  return;
}


/* ---- disassembly ----
0bcd42  mov [-r0],r9
0bcd44  movbz r9,0x1866
0bcd48  movbz r4,0x1865
0bcd4c  add r9,r4
0bcd4e  shr r9,#0x1
0bcd50  add r9,#0xc8
0bcd54  movbz r4,0xcca8
0bcd58  sub r9,r4
0bcd5a  movbz r4,0xcb92
0bcd5e  sub r9,r4
0bcd60  mov r12,r9
0bcd62  mov r13,#0xfeca
0bcd66  mov r14,#0x1c7
0bcd6a  calls 0x0989e8
0bcd6e  mov 0xcb6e,r4
0bcd72  mov 0xcb70,r4
0bcd76  mov 0xcb74,r4
0bcd7a  mov r9,[r0+]
0bcd7c  rets
*/
