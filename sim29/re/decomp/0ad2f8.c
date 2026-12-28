// FUN_0ad2f8 @ 0ad2f8  (106 bytes)

void FUN_0ad2f8(undefined1 param_1)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  char cVar4;
  ushort uVar5;
  undefined1 uVar6;
  byte bVar7;
  
  cVar4 = DAT_00e798;
  if (cVar4 == '\0') {
    uVar5 = DAT_00fd14;
    if ((uVar5 & 0x8000) == 0) {
      uVar3 = DAT_00e30e;
      uVar6 = DAT_00e062;
      uVar6 = FUN_0983a4(0x5fd4,uVar3,uVar6);
      DAT_00e11b = uVar6;
    }
    else {
      uVar3 = DAT_00e30e;
      uVar6 = DAT_00e062;
      uVar6 = FUN_0983a4(0x5fe0,uVar3,uVar6);
      DAT_00e11b = uVar6;
    }
  }
  else {
    uVar3 = DAT_00e30e;
    uVar6 = DAT_00e062;
    uVar6 = FUN_0983a4(0x5ff4,uVar3,uVar6);
    DAT_00e11b = uVar6;
  }
  uVar6 = DAT_00e11b;
  bVar7 = FUN_09853e(uVar6,param_1);
  bVar1 = DAT_00e2c0;
  bVar2 = DAT_00e2c0;
  if (bVar7 == bVar2 || bVar7 < bVar1) {
    uVar5 = PSW;
    PSW = uVar5 | 0x40;
  }
  else {
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf;
  }
  return;
}


/* ---- disassembly ----
0ad2f8  mov [-r0],r12
0ad2fa  movb RL4,0xe798
0ad2fe  cmpb RL4,#0x0
0ad300  jmpr cc_NE,0x0ad332
0ad302  jnb 0xfd14.0xf,0x0ad31c
0ad306  mov r12,#0x5fe0
0ad30a  movbz r13,0xe30e
0ad30e  movbz r14,0xe062
0ad312  calls 0x0983a4
0ad316  movb 0xe11b,RL4
0ad31a  jmpr cc_UC,0x0ad346
0ad31c  LAB_0ad31c: mov r12,#0x5fd4
0ad320  movbz r13,0xe30e
0ad324  movbz r14,0xe062
0ad328  calls 0x0983a4
0ad32c  movb 0xe11b,RL4
0ad330  jmpr cc_UC,0x0ad346
0ad332  LAB_0ad332: mov r12,#0x5ff4
0ad336  movbz r13,0xe30e
0ad33a  movbz r14,0xe062
0ad33e  calls 0x0983a4
0ad342  movb 0xe11b,RL4
0ad346  LAB_0ad346: movbz r12,0xe11b
0ad34a  movb RL4,[r0]
0ad34c  movbz r13,RL4
0ad34e  calls 0x09853e
0ad352  cmpb RL4,0xe2c0
0ad356  jmpr cc_UGT,0x0ad35c
0ad358  bset 0xff10.0x6
0ad35a  jmpr cc_UC,0x0ad35e
0ad35c  LAB_0ad35c: bclr 0xff10.0x6
0ad35e  LAB_0ad35e: add r0,#0x2
0ad360  rets
*/
