// FUN_0b404a @ 0b404a  (48 bytes)

void FUN_0b404a(void)

{
  short sVar1;
  byte bVar2;
  char cVar3;
  char cVar4;
  undefined1 uVar5;
  
  bVar2 = DAT_00e15c;
  cVar4 = DAT_00e175;
  cVar3 = DAT_00e16e;
  sVar1 = (ushort)bVar2 + (short)cVar4 + (short)cVar3;
  if (sVar1 < 0x100) {
    if (sVar1 < 0) {
      uVar5 = 0;
    }
    else {
      uVar5 = (undefined1)sVar1;
    }
  }
  else {
    uVar5 = 0xff;
  }
  DAT_00e171 = uVar5;
  return;
}


/* ---- disassembly ----
0b404a  movbz r12,0xe15c
0b404e  movbs r4,0xe175
0b4052  add r12,r4
0b4054  movbs r4,0xe16e
0b4058  add r12,r4
0b405a  cmp r12,#0xff
0b405e  jmpr cc_SLE,0x0b4068
0b4060  jmpr cc_UC,0x0b4062
0b4062  LAB_0b4062: mov r4,#0xff
0b4066  jmpr cc_UC,0x0b4074
0b4068  LAB_0b4068: cmp r12,#0x0
0b406a  jmpr cc_SGE,0x0b4072
0b406c  jmpr cc_UC,0x0b406e
0b406e  LAB_0b406e: mov r4,#0x0
0b4070  jmpr cc_UC,0x0b4074
0b4072  LAB_0b4072: mov r4,r12
0b4074  LAB_0b4074: movb 0xe171,RL4
0b4078  rets
*/
