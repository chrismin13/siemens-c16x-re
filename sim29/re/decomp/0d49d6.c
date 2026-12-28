// FUN_0d49d6 @ 0d49d6  (62 bytes)

void FUN_0d49d6(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  ushort uVar5;
  
  uVar5 = DAT_00fd76;
  if ((uVar5 & 0x8000) == 0) {
    DAT_00d2c8 = 0x4000;
  }
  else {
    uVar3 = DAT_00e2c0;
    uVar2 = DAT_00d046._1_1_;
    uVar5 = FUN_0978a6(0x7936,uVar3,uVar2);
    bVar4 = DAT_00e31f;
    sVar1 = (uVar5 & 0xff) * (ushort)bVar4 + 0x4000;
    DAT_00d2c8 = sVar1;
    if (sVar1 == 0x4000) {
      uVar5 = DAT_00fd76;
      DAT_00fd76 = uVar5 & 0x7fff;
      uVar5 = DAT_00fd78;
      DAT_00fd78 = uVar5 | 1;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0d49d6  jnb 0xfd76.0xf,0x0d4a0a
0d49da  mov r12,#0x7936
0d49de  movbz r13,0xe2c0
0d49e2  movbz r14,0xd047
0d49e6  calls 0x0978a6
0d49ea  movbz r4,RL4
0d49ec  movbz r5,0xe31f
0d49f0  mul r4,r5
0d49f2  mov r4,0xfe0e
0d49f6  add r4,#0x4000
0d49fa  mov 0xd2c8,r4
0d49fe  cmp r4,#0x4000
0d4a02  jmpr cc_NE,0x0d4a12
0d4a04  bclr 0xfd76.0xf
0d4a06  bset 0xfd78.0x0
0d4a08  rets
0d4a0a  LAB_0d4a0a: mov r4,#0x4000
0d4a0e  mov 0xd2c8,r4
0d4a12  LAB_0d4a12: rets
*/
