// FUN_0d93b4 @ 0d93b4  (222 bytes)

void FUN_0d93b4(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  
  uVar1 = DAT_00e2c0;
  FUN_0973ea(0x1249,0x3d,uVar1);
  uVar3 = DAT_00d046;
  FUN_097440(0x101e,0x3d,uVar3);
  uVar2 = FUN_0974f2(0x2b4e,0x3f);
  DAT_00d3bc = uVar2;
  uVar3 = DAT_00d01c;
  uVar2 = FUN_098ba0(uVar2,uVar3);
  DAT_00d3c2 = uVar2;
  uVar3 = DAT_00d384;
  uVar2 = FUN_098ba0(uVar2,uVar3);
  DAT_00d3c0 = uVar2;
  uVar3 = DAT_00cb0e;
  uVar3 = FUN_098ba0(uVar2,uVar3);
  DAT_00d3be = uVar3;
  uVar2 = DAT_00d3bc;
  uVar3 = DAT_00cb0e;
  uVar2 = FUN_098ba0(uVar2,uVar3);
  DAT_00d3c6 = uVar2;
  uVar3 = DAT_00d01c;
  uVar3 = FUN_098ba0(uVar2,uVar3);
  DAT_00d3c4 = uVar3;
  uVar2 = DAT_00d3c6;
  uVar3 = DAT_00d384;
  uVar3 = FUN_098ba0(uVar2,uVar3);
  DAT_00d3ca = uVar3;
  uVar2 = DAT_00d3bc;
  uVar3 = DAT_00d384;
  uVar3 = FUN_098ba0(uVar2,uVar3);
  DAT_00d3c8 = uVar3;
  uVar2 = DAT_00d3c2;
  uVar3 = DAT_00cb10;
  uVar3 = FUN_098ba0(uVar2,uVar3);
  DAT_00d3cc = uVar3;
  uVar3 = DAT_00cb0e;
  uVar2 = DAT_00d01c;
  uVar2 = FUN_098c60(uVar3,uVar2);
  uVar3 = DAT_00d384;
  uVar3 = FUN_098c60(uVar2,uVar3);
  DAT_00d3ce = uVar3;
  uVar3 = DAT_00cb12;
  uVar2 = DAT_00d01c;
  uVar2 = FUN_098c60(uVar3,uVar2);
  uVar3 = DAT_00d384;
  uVar3 = FUN_098c60(uVar2,uVar3);
  DAT_00d3d0 = uVar3;
  return;
}


/* ---- disassembly ----
0d93b4  mov r12,#0x1249
0d93b8  mov r13,#0x3d
0d93bc  movbz r14,0xe2c0
0d93c0  calls 0x0973ea
0d93c4  mov r12,#0x101e
0d93c8  mov r13,#0x3d
0d93cc  mov r14,0xd046
0d93d0  calls 0x097440
0d93d4  mov r12,#0x2b4e
0d93d8  mov r13,#0x3f
0d93dc  calls 0x0974f2
0d93e0  mov 0xd3bc,r4
0d93e4  mov r12,r4
0d93e6  mov r13,0xd01c
0d93ea  calls 0x098ba0
0d93ee  mov 0xd3c2,r4
0d93f2  mov r12,r4
0d93f4  mov r13,0xd384
0d93f8  calls 0x098ba0
0d93fc  mov 0xd3c0,r4
0d9400  mov r12,r4
0d9402  mov r13,0xcb0e
0d9406  calls 0x098ba0
0d940a  mov 0xd3be,r4
0d940e  mov r12,0xd3bc
0d9412  mov r13,0xcb0e
0d9416  calls 0x098ba0
0d941a  mov 0xd3c6,r4
0d941e  mov r12,r4
0d9420  mov r13,0xd01c
0d9424  calls 0x098ba0
0d9428  mov 0xd3c4,r4
0d942c  mov r12,0xd3c6
0d9430  mov r13,0xd384
0d9434  calls 0x098ba0
0d9438  mov 0xd3ca,r4
0d943c  mov r12,0xd3bc
0d9440  mov r13,0xd384
0d9444  calls 0x098ba0
0d9448  mov 0xd3c8,r4
0d944c  mov r12,0xd3c2
0d9450  mov r13,0xcb10
0d9454  calls 0x098ba0
0d9458  mov 0xd3cc,r4
0d945c  mov r12,0xcb0e
0d9460  mov r13,0xd01c
0d9464  calls 0x098c60
0d9468  mov r12,r4
0d946a  mov r13,0xd384
0d946e  calls 0x098c60
0d9472  mov 0xd3ce,r4
0d9476  mov r12,0xcb12
0d947a  mov r13,0xd01c
0d947e  calls 0x098c60
0d9482  mov r12,r4
0d9484  mov r13,0xd384
0d9488  calls 0x098c60
0d948c  mov 0xd3d0,r4
0d9490  rets
*/
