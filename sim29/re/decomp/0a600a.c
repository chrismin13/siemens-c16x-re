// FUN_0a600a @ 0a600a  (58 bytes)

void FUN_0a600a(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fdf4;
  if ((uVar2 & 0x400) == 0) {
    bVar1 = DAT_00c938;
    DAT_00e0a7 = bVar1;
    if (bVar1 == 0xff) {
      uVar2 = DAT_00c946;
      DAT_00c946 = uVar2 & 0xffef;
    }
    else if (bVar1 < DAT_001a58) {
      uVar2 = DAT_00c946;
      DAT_00c946 = uVar2 | 0x10;
    }
    else {
      uVar2 = DAT_00c946;
      DAT_00c946 = uVar2 & 0xffef;
    }
  }
  return;
}


/* ---- disassembly ----
0a600a  mov [-r0],r6
0a600c  jb 0xfdf4.0xa,0x0a6040
0a6010  movb RL6,0xc938
0a6014  movb 0xe0a7,RL6
0a6018  cmpb RL6,#0xff
0a601c  jmpr cc_EQ,0x0a6038
0a601e  cmpb RL6,0x1a58
0a6022  jmpr cc_NC,0x0a602e
0a6024  mov r4,#0x10
0a6028  or 0xc946,r4
0a602c  jmpr cc_UC,0x0a6040
0a602e  LAB_0a602e: mov r4,#0xffef
0a6032  and 0xc946,r4
0a6036  jmpr cc_UC,0x0a6040
0a6038  LAB_0a6038: mov r4,#0xffef
0a603c  and 0xc946,r4
0a6040  LAB_0a6040: mov r6,[r0+]
0a6042  rets
*/
