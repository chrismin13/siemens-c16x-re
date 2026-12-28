// FUN_0ccb7c @ 0ccb7c  (46 bytes)

void FUN_0ccb7c(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  
  bVar5 = DAT_00e484._1_1_;
  bVar4 = DAT_00e29c;
  bVar3 = DAT_00e29b;
  bVar1 = DAT_00e295;
  bVar2 = DAT_00e296;
  uVar6 = DAT_00fdba;
  DAT_00d4d6 = ((ushort)bVar5 - (ushort)bVar4) + (ushort)bVar3 + (ushort)bVar1 +
               (ushort)bVar2 * 0x100 ^ uVar6 & 0xff00;
  return;
}


/* ---- disassembly ----
0ccb7c  movbz r4,0xe485
0ccb80  movbz r5,0xe29c
0ccb84  sub r4,r5
0ccb86  movbz r5,0xe29b
0ccb8a  add r4,r5
0ccb8c  movbz r5,0xe295
0ccb90  add r4,r5
0ccb92  movbz r5,0xe296
0ccb96  shl r5,#0x8
0ccb98  add r4,r5
0ccb9a  mov r5,0xfdba
0ccb9e  and r5,#0xff00
0ccba2  xor r4,r5
0ccba4  mov 0xd4d6,r4
0ccba8  rets
*/
