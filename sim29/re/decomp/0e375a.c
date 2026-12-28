// FUN_0e375a @ 0e375a  (36 bytes)

undefined2 FUN_0e375a(ushort param_1)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  
  bVar3 = 0;
  if (*(short *)(uint3)param_1 != 0) {
    bVar3 = (byte)LZCOUNT(*(short *)(uint3)param_1);
  }
  uVar1 = CC11IC;
  CC11IC = uVar1 & 0xffbf;
  uVar1 = *(ushort *)(uint3)param_1 & *(ushort *)(uint3)((ushort)bVar3 * 2 + 0x42ca);
  *(ushort *)(uint3)param_1 = uVar1;
  uVar2 = CC11IC;
  CC11IC = uVar2 | 0x40;
  return CONCAT11((char)(uVar1 >> 8),bVar3);
}


/* ---- disassembly ----
0e375a  mov [-r0],r6
0e375c  mov r5,[r12]
0e375e  prior r4,r5
0e3760  movb RL6,RL4
0e3762  extr #0x1
0e3764  bclr 0xff8e.0x6
0e3766  movbz r4,RL6
0e3768  shl r4,#0x1
0e376a  mov r5,[r4+#0x42ca]
0e376e  mov r4,[r12]
0e3770  and r4,r5
0e3772  mov [r12],r4
0e3774  extr #0x1
0e3776  bset 0xff8e.0x6
0e3778  movb RL4,RL6
0e377a  mov r6,[r0+]
0e377c  rets
*/
