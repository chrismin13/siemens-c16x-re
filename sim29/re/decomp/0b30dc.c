// FUN_0b30dc @ 0b30dc  (334 bytes)

void FUN_0b30dc(void)

{
  byte bVar1;
  ushort uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  char cVar5;
  char cVar6;
  undefined2 uVar7;
  char extraout_RH4;
  
  FUN_0b3526();
  FUN_0b32be();
  FUN_0aff98();
  FUN_0b39fc();
  cVar6 = DAT_00e159;
  if ((((cVar6 == '\0') || (cVar6 == '\x02')) || (cVar6 == '\x04')) ||
     ((cVar6 == '\x06' || (cVar6 == '\b')))) {
    FUN_0b45f8();
  }
  FUN_0b404a();
  FUN_0b457e();
  FUN_0b3230();
  FUN_0b3404();
  uVar2 = DAT_00fd30;
  if (((uVar2 & 0x200) == 0) || (uVar2 = DAT_00fd38, (uVar2 & 0x2000) == 0)) {
    uVar4 = DAT_00e171;
    cVar6 = DAT_00e1fe;
    uVar3 = FUN_098516(uVar4,(short)cVar6);
    DAT_00e150 = uVar3;
    uVar4 = DAT_00e174;
    uVar4 = FUN_099064(uVar4,uVar3);
    DAT_00e14f = uVar4;
    uVar7 = FUN_09808a(0x6d04,uVar4);
    DAT_00cb0e = uVar7;
    uVar4 = DAT_00e15d;
    uVar7 = FUN_09808a(0x6d04,uVar4);
    DAT_00cb10 = uVar7;
  }
  else {
    DAT_00cb10 = 0x8000;
    DAT_00cb0e = 0x8000;
  }
  cVar6 = DAT_00e159;
  if (cVar6 == '\0') {
    FUN_0b39b2();
  }
  FUN_0b35a4();
  bVar1 = DAT_00e2c0;
  if (bVar1 < 0x5f) {
    FUN_0b2d82();
  }
  uVar2 = DAT_00fd30;
  if (((uVar2 & 0x200) == 0) || (uVar2 = DAT_00fd38, (uVar2 & 0x2000) == 0)) {
    uVar3 = DAT_00e174;
    uVar4 = DAT_00e147;
    uVar4 = FUN_099064(uVar3,uVar4);
    DAT_00e14e = uVar4;
    uVar7 = FUN_09808a(0x6d04,uVar4);
    DAT_00cb0c = uVar7;
    cVar5 = DAT_00e1fe;
    cVar6 = DAT_00e151;
    FUN_09904a((short)cVar5 << 8,(short)cVar6 << 8);
    cVar5 = FUN_098b2c((short)extraout_RH4,DAT_0018d0);
    cVar6 = DAT_00e151;
    cVar6 = FUN_0984c2((short)cVar6,(short)cVar5);
    DAT_00e151 = cVar6;
    uVar4 = DAT_00e171;
    uVar3 = FUN_098516(uVar4,(short)cVar6);
    DAT_00e152 = uVar3;
    uVar4 = DAT_00e174;
    uVar4 = FUN_099064(uVar4,uVar3);
    DAT_00e148 = uVar4;
    uVar7 = FUN_09808a(0x6d04,uVar4);
    DAT_00cb12 = uVar7;
  }
  else {
    DAT_00cb12 = 0x8000;
    DAT_00cb0c = 0x8000;
  }
  FUN_0b3802();
  cVar6 = DAT_00e159;
  DAT_00e159 = cVar6 + '\x01';
  bVar1 = DAT_00e159;
  if (9 < bVar1) {
    DAT_00e159 = 0;
  }
  return;
}


/* ---- disassembly ----
0b30dc  calls 0x0b3526
0b30e0  calls 0x0b32be
0b30e4  calls 0x0aff98
0b30e8  calls 0x0b39fc
0b30ec  movb RL4,0xe159
0b30f0  cmpb RL4,#0x0
0b30f2  jmpr cc_EQ,0x0b3106
0b30f4  cmpb RL4,#0x2
0b30f6  jmpr cc_EQ,0x0b3106
0b30f8  cmpb RL4,#0x4
0b30fa  jmpr cc_EQ,0x0b3106
0b30fc  cmpb RL4,#0x6
0b30fe  jmpr cc_EQ,0x0b3106
0b3100  cmpb RL4,#0x8
0b3104  jmpr cc_NE,0x0b310a
0b3106  LAB_0b3106: calls 0x0b45f8
0b310a  LAB_0b310a: calls 0x0b404a
0b310e  calls 0x0b457e
0b3112  calls 0x0b3230
0b3116  calls 0x0b3404
0b311a  jnb 0xfd30.0x9,0x0b3130
0b311e  jnb 0xfd38.0xd,0x0b3130
0b3122  mov r4,#0x8000
0b3126  mov 0xcb10,r4
0b312a  mov 0xcb0e,r4
0b312e  jmpr cc_UC,0x0b316c
0b3130  LAB_0b3130: movbz r12,0xe171
0b3134  movbs r13,0xe1fe
0b3138  calls 0x098516
0b313c  movb 0xe150,RL4
0b3140  movbz r12,0xe174
0b3144  movbz r13,RL4
0b3146  calls 0x099064
0b314a  movb 0xe14f,RL4
0b314e  mov r12,#0x6d04
0b3152  movbz r13,RL4
0b3154  calls 0x09808a
0b3158  mov 0xcb0e,r4
0b315c  mov r12,#0x6d04
0b3160  movbz r13,0xe15d
0b3164  calls 0x09808a
0b3168  mov 0xcb10,r4
0b316c  LAB_0b316c: movb RL4,0xe159
0b3170  cmpb RL4,#0x0
0b3172  jmpr cc_NE,0x0b3178
0b3174  calls 0x0b39b2
0b3178  LAB_0b3178: calls 0x0b35a4
0b317c  movb RL4,0xe2c0
0b3180  cmpb RL4,#0x5e
0b3184  jmpr cc_UGT,0x0b318a
0b3186  calls 0x0b2d82
0b318a  LAB_0b318a: jnb 0xfd30.0x9,0x0b31a0
0b318e  jnb 0xfd38.0xd,0x0b31a0
0b3192  mov r4,#0x8000
0b3196  mov 0xcb12,r4
0b319a  mov 0xcb0c,r4
0b319e  jmpr cc_UC,0x0b3212
0b31a0  LAB_0b31a0: movbz r12,0xe174
0b31a4  movbz r13,0xe147
0b31a8  calls 0x099064
0b31ac  movb 0xe14e,RL4
0b31b0  mov r12,#0x6d04
0b31b4  movbz r13,RL4
0b31b6  calls 0x09808a
0b31ba  mov 0xcb0c,r4
0b31be  movbs r12,0xe1fe
0b31c2  shl r12,#0x8
0b31c4  movbs r13,0xe151
0b31c8  shl r13,#0x8
0b31ca  calls 0x09904a
0b31ce  ashr r4,#0x8
0b31d0  movbs r12,RL4
0b31d2  movbz r13,0x18d0
0b31d6  calls 0x098b2c
0b31da  movbs r13,RL4
0b31dc  movbs r12,0xe151
0b31e0  calls 0x0984c2
0b31e4  movb 0xe151,RL4
0b31e8  movbz r12,0xe171
0b31ec  movbs r13,RL4
0b31ee  calls 0x098516
0b31f2  movb 0xe152,RL4
0b31f6  movbz r12,0xe174
0b31fa  movbz r13,RL4
0b31fc  calls 0x099064
0b3200  movb 0xe148,RL4
0b3204  mov r12,#0x6d04
0b3208  movbz r13,RL4
0b320a  calls 0x09808a
0b320e  mov 0xcb12,r4
0b3212  LAB_0b3212: calls 0x0b3802
0b3216  subb 0xe159,0xff1e
0b321a  movb RL4,0xe159
0b321e  cmpb RL4,#0xa
0b3222  jmpr cc_C,0x0b3228
0b3224  movb 0xe159,0xff1c
0b3228  LAB_0b3228: rets
*/
