// FUN_0b45ae @ 0b45ae  (74 bytes)

void FUN_0b45ae(void)

{
  undefined1 uVar1;
  char cVar2;
  
  uVar1 = DAT_00e30e;
  FUN_0973ea(0x15ca,0x3d,uVar1);
  uVar1 = DAT_00e311;
  FUN_09738c(0x1666,0x3d,uVar1);
  cVar2 = FUN_097624((short)&DAT_001dc0,0x3e);
  DAT_00e177 = cVar2 + -0x80;
  cVar2 = FUN_097624(0x162a,0x3e);
  DAT_00e178 = cVar2 + -0x80;
  return;
}


/* ---- disassembly ----
0b45ae  mov r12,#0x15ca
0b45b2  mov r13,#0x3d
0b45b6  movbz r14,0xe30e
0b45ba  calls 0x0973ea
0b45be  mov r12,#0x1666
0b45c2  mov r13,#0x3d
0b45c6  movbz r14,0xe311
0b45ca  calls 0x09738c
0b45ce  mov r12,#0x1dc0
0b45d2  mov r13,#0x3e
0b45d6  calls 0x097624
0b45da  subb RL4,#0x80
0b45de  movb 0xe177,RL4
0b45e2  mov r12,#0x162a
0b45e6  mov r13,#0x3e
0b45ea  calls 0x097624
0b45ee  subb RL4,#0x80
0b45f2  movb 0xe178,RL4
0b45f6  rets
*/
