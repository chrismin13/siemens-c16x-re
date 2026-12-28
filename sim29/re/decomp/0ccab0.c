// FUN_0ccab0 @ 0ccab0  (64 bytes)

void FUN_0ccab0(void)

{
  byte bVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fdb8;
  if ((((uVar2 & 2) == 0) || (bVar1 = DAT_00e290, bVar1 <= DAT_001cf1)) ||
     (bVar1 = DAT_00e488, (bVar1 & 0xf) == 0)) {
    FUN_0cc5fe((short)&DAT_00e296,0);
  }
  else {
    FUN_0cc5d8((short)&DAT_00e296,0,DAT_00174b,DAT_0017a1);
    uVar2 = PSW;
    if ((uVar2 & 0x40) != 0) {
      uVar2 = DAT_00fdba;
      DAT_00fdba = uVar2 | 0x8000;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0ccab0  jnb 0xfdb8.0x1,0x0ccae4
0ccab4  movb RL4,0xe290
0ccab8  cmpb RL4,0x1cf1
0ccabc  jmpr cc_ULE,0x0ccae4
0ccabe  movb RL5,0xe488
0ccac2  andb RL5,#0xf
0ccac6  cmpb RL5,#0x0
0ccac8  jmpr cc_EQ,0x0ccae4
0ccaca  mov r12,#0xe296
0ccace  mov r13,#0x0
0ccad0  movbz r14,0x174b
0ccad4  movbz r15,0x17a1
0ccad8  calls 0x0cc5d8
0ccadc  jnb 0xff10.0x6,0x0ccaee
0ccae0  bset 0xfdba.0xf
0ccae2  rets
0ccae4  LAB_0ccae4: mov r12,#0xe296
0ccae8  mov r13,#0x0
0ccaea  calls 0x0cc5fe
0ccaee  LAB_0ccaee: rets
*/
