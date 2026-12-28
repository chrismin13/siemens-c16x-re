// FUN_0d41ae @ 0d41ae  (122 bytes)

void FUN_0d41ae(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fdf8;
  if ((uVar2 & 0x10) == 0) {
    DAT_00e31b = 0x40;
    DAT_00e31c = 0x40;
  }
  else {
    uVar1 = DAT_00e26a;
    FUN_0973ea(0xc4e,0x3d,uVar1);
    uVar1 = FUN_0975ec(0xa0,0x3e);
    DAT_00e31b = uVar1;
    uVar1 = FUN_0975ec(0x3ff6,0x3d);
    DAT_00e31c = uVar1;
  }
  uVar1 = DAT_00e26a;
  FUN_0973ea(0xc49,0x3d,uVar1);
  uVar1 = DAT_00e310;
  FUN_09738c(0xb4f,0x3d,uVar1);
  uVar2 = FUN_097624((short)&DAT_002088,0x3d);
  DAT_00d2ac = uVar2 & 0xff;
  return;
}


/* ---- disassembly ----
0d41ae  jnb 0xfdf8.0x4,0x0d41e4
0d41b2  mov r12,#0xc4e
0d41b6  mov r13,#0x3d
0d41ba  movbz r14,0xe26a
0d41be  calls 0x0973ea
0d41c2  mov r12,#0xa0
0d41c6  mov r13,#0x3e
0d41ca  calls 0x0975ec
0d41ce  movb 0xe31b,RL4
0d41d2  mov r12,#0x3ff6
0d41d6  mov r13,#0x3d
0d41da  calls 0x0975ec
0d41de  movb 0xe31c,RL4
0d41e2  jmpr cc_UC,0x0d41f4
0d41e4  LAB_0d41e4: movb RL4,#0x40
0d41e8  movb 0xe31b,RL4
0d41ec  movb RL5,#0x40
0d41f0  movb 0xe31c,RL5
0d41f4  LAB_0d41f4: mov r12,#0xc49
0d41f8  mov r13,#0x3d
0d41fc  movbz r14,0xe26a
0d4200  calls 0x0973ea
0d4204  mov r12,#0xb4f
0d4208  mov r13,#0x3d
0d420c  movbz r14,0xe310
0d4210  calls 0x09738c
0d4214  mov r12,#0x2088
0d4218  mov r13,#0x3d
0d421c  calls 0x097624
0d4220  movbz r4,RL4
0d4222  mov 0xd2ac,r4
0d4226  rets
*/
