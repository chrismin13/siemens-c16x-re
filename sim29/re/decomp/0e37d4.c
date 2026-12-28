// FUN_0e37d4 @ 0e37d4  (172 bytes)

ushort FUN_0e37d4(short param_1)

{
  short sVar1;
  ushort uVar2;
  byte bVar3;
  ushort uVar4;
  
  uVar4 = DAT_00fda8;
  if ((uVar4 & 0x2000) == 0) {
    uVar4 = DAT_00fda8;
    DAT_00fda8 = uVar4 | 0x2000;
    DAT_00e512 = 0xe;
    FUN_0e3216((short)&DAT_00e512);
  }
  bVar3 = FUN_0e375a(param_1 + 6);
  DAT_00e504 = 0xf;
  sVar1 = *(short *)(uint3)((short)&DAT_00e51a + (ushort)bVar3 * 2);
  uVar4 = *(ushort *)(uint3)(sVar1 + 4);
  DAT_00e506 = sVar1;
  DAT_00e508 = *(byte *)(uint3)(uVar4 + 6) >> 4;
  thunk_FUN_0e3b02((short)&UNK_00e509,uVar4 + 7,8);
  if (bVar3 == 0xe) {
    DAT_00fb46 = *(undefined2 *)(uint3)(uVar4 + 2);
    FUN_0e32ee((short)&DAT_00e504);
    *(undefined2 *)(uint3)uVar4 = 0x55df;
    *(undefined2 *)(uint3)uVar4 = 0xfffd;
  }
  else {
    FUN_0e32ee((short)&DAT_00e504);
  }
  uVar4 = CC11IC;
  CC11IC = uVar4 & 0xffbf;
  uVar4 = *(ushort *)(uint3)(param_1 + 6);
  if (uVar4 == 0) {
    uVar4 = param_1 + 2;
    *(byte *)(uint3)uVar4 = *(byte *)(uint3)uVar4 & 0xfd;
  }
  uVar2 = CC11IC;
  CC11IC = uVar2 | 0x40;
  return uVar4 & 0xff00;
}


/* ---- disassembly ----
0e37d4  mov [-r0],r9
0e37d6  mov [-r0],r8
0e37d8  mov [-r0],r7
0e37da  mov [-r0],r6
0e37dc  mov r7,r12
0e37de  jb 0xfda8.0xd,0x0e37f2
0e37e2  bset 0xfda8.0xd
0e37e4  movb RL4,#0xe
0e37e6  movb 0xe512,RL4
0e37ea  mov r12,#0xe512
0e37ee  calls 0x0e3216
0e37f2  LAB_0e37f2: mov r12,r7
0e37f4  add r12,#0x6
0e37f6  calls 0x0e375a
0e37fa  movb RL6,RL4
0e37fc  movb RL4,#0xf
0e37fe  movb 0xe504,RL4
0e3802  movbz r4,RL6
0e3804  shl r4,#0x1
0e3806  mov r8,[r4+#0xe51a]
0e380a  mov r9,[r8+#0x4]
0e380e  mov 0xe506,r8
0e3812  movb RL4,[r9+#0x6]
0e3816  movbz r4,RL4
0e3818  shr r4,#0x4
0e381a  movb 0xe508,RL4
0e381e  mov r12,#0xe509
0e3822  mov r13,r9
0e3824  add r13,#0x7
0e3826  mov r14,#0x8
0e3828  calls 0x0e3afc
0e382c  cmpb RL6,#0xe
0e3830  jmpr cc_NE,0x0e3850
0e3832  mov r4,[r9+#0x2]
0e3836  mov 0xfb46,r4
0e383a  mov r12,#0xe504
0e383e  calls 0x0e32ee
0e3842  mov r4,#0x55df
0e3846  mov [r9],r4
0e3848  mov r4,#0xfffd
0e384c  mov [r9],r4
0e384e  jmpr cc_UC,0x0e3858
0e3850  LAB_0e3850: mov r12,#0xe504
0e3854  calls 0x0e32ee
0e3858  LAB_0e3858: extr #0x1
0e385a  bclr 0xff8e.0x6
0e385c  mov r4,[r7+#0x6]
0e3860  cmp r4,#0x0
0e3862  jmpr cc_NE,0x0e3870
0e3864  mov r4,r7
0e3866  add r4,#0x2
0e3868  movb RL5,[r4]
0e386a  andb RL5,#0xfd
0e386e  movb [r4],RL5
0e3870  LAB_0e3870: extr #0x1
0e3872  bset 0xff8e.0x6
0e3874  movb RL4,#0x0
0e3876  mov r6,[r0+]
0e3878  mov r7,[r0+]
0e387a  mov r8,[r0+]
0e387c  mov r9,[r0+]
0e387e  rets
*/
