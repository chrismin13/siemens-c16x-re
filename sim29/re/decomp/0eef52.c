// io_trap62_cc16_reset @ 0eef52  (30 bytes)

/* vec 0x62 TRAP 0x62 (bank 0xFC4E): resets output-driver IC fault-retry timer CC16 state pointer
   R0=0x90C72 & disables CC16IC */

void io_trap62_cc16_reset(void)

{
  ushort uVar1;
  
  uVar1 = T2IC;
  T2IC = uVar1 & 0xffdd | 0x3f;
  uVar1 = T2IC;
  T2IC = uVar1 | 0xc0;
  uVar1 = CCM4;
  CCM4 = uVar1 & 0xfff7 | 7;
  return;
}


/* ---- disassembly ----
0eef52  scxt 0xfe10,#0xfc4e
0eef56  nop
0eef58  mov r0,#0x4c72
0eef5c  extr #0x1
0eef5e  bfldl 0xff60,#0x22,#0x3f
0eef62  extr #0x1
0eef64  bfldl 0xff60,#0x0,#0xc0
0eef68  bfldl 0xff22,#0x8,#0x7
0eef6c  pop 0xfe10
0eef6e  reti
*/
