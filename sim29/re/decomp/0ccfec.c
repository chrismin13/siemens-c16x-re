// FUN_0ccfec @ 0ccfec  (58 bytes)

void FUN_0ccfec(void)

{
  short sVar1;
  
  DAT_00d19c = 0;
  DAT_00d19a = 0;
  DAT_00e2c0 = 0;
  DAT_00d198 = 0;
  sVar1 = 0;
  do {
    *(undefined2 *)(uint3)(ushort)((short)&DAT_00d1a0 + sVar1 * 2) = 0xffff;
    sVar1 = sVar1 + 1;
  } while (sVar1 < 4);
  DAT_00d19e = 0xffff;
  DAT_00d1aa = 0xffff;
  DAT_00d1a8 = 0xffff;
  DAT_00e2c2 = 0;
  DAT_00e2c1 = 0;
  return;
}


/* ---- disassembly ----
0ccfec  mov 0xd19c,0xff1c
0ccff0  mov 0xd19a,0xff1c
0ccff4  movb 0xe2c0,0xff1c
0ccff8  mov 0xd198,0xff1c
0ccffc  mov r12,#0x0
0ccffe  LAB_0ccffe: mov r4,0xff1e
0cd002  mov r5,r12
0cd004  shl r5,#0x1
0cd006  mov [r5+#0xd1a0],r4
0cd00a  add r12,#0x1
0cd00c  cmp r12,#0x4
0cd00e  jmpr cc_SLT,0x0ccffe
0cd010  mov 0xd19e,0xff1e
0cd014  mov 0xd1aa,0xff1e
0cd018  mov 0xd1a8,0xff1e
0cd01c  movb 0xe2c2,0xff1c
0cd020  movb 0xe2c1,0xff1c
0cd024  rets
*/
