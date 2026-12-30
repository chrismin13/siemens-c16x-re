// can2_msgobj_int_ack @ 0e375a  (36 bytes)

/* Acknowledge highest-priority set bit in CAN2 pending bitmask [R12] via PRIOR and clear mask table
   0x902CA with XP1IC masked; returns bit index in RL4 */

undefined2 can2_msgobj_int_ack(ushort param_1)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  
  sVar1 = *(short *)((uint3)(param_1 & 0x3fff) + 0xf0000);
  bVar4 = 0;
  if (sVar1 != 0) {
    bVar4 = (byte)LZCOUNT(sVar1);
  }
  uVar2 = CC11IC;
  CC11IC = uVar2 & 0xffbf;
  uVar2 = *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) & *(ushort *)((uint3)bVar4 * 2 + 0x902ca)
  ;
  *(ushort *)((uint3)(param_1 & 0x3fff) + 0xf0000) = uVar2;
  uVar3 = CC11IC;
  CC11IC = uVar3 | 0x40;
  return CONCAT11((char)(uVar2 >> 8),bVar4);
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
