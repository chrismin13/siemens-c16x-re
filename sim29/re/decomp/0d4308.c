// FUN_0d4308 @ 0d4308  (58 bytes)

void FUN_0d4308(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = DAT_00fdf8;
  if ((((uVar1 & 0x10) != 0) && (uVar1 = DAT_00fd30, (uVar1 & 0x8000) != 0)) &&
     (uVar1 = DAT_00fd74, (uVar1 & 0x1000) == 0)) {
    uVar2 = DAT_00c92c;
    FUN_09749e(0x176,0x3d,uVar2);
    uVar1 = FUN_0975ec((short)&DAT_002082,0x3d);
    uVar2 = DAT_00d2ac;
    uVar2 = FUN_098d34(uVar2,(uVar1 & 0xff) << 1);
    DAT_00d2aa = uVar2;
  }
  return;
}


/* ---- disassembly ----
0d4308  jnb 0xfdf8.0x4,0x0d4340
0d430c  jnb 0xfd30.0xf,0x0d4340
0d4310  jb 0xfd74.0xc,0x0d4340
0d4314  mov r12,#0x176
0d4318  mov r13,#0x3d
0d431c  mov r14,0xc92c
0d4320  calls 0x09749e
0d4324  mov r12,#0x2082
0d4328  mov r13,#0x3d
0d432c  calls 0x0975ec
0d4330  movbz r13,RL4
0d4332  shl r13,#0x1
0d4334  mov r12,0xd2ac
0d4338  calls 0x098d34
0d433c  mov 0xd2aa,r4
0d4340  LAB_0d4340: rets
*/
