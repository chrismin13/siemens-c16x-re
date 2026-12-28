// FUN_0a9284 @ 0a9284  (428 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0a9284(void)

{
  short sVar1;
  undefined2 uVar2;
  byte bVar3;
  ushort uVar4;
  char cVar5;
  undefined2 uVar6;
  ushort uVar7;
  ushort uVar8;
  
  uVar2 = DAT_00d0d8;
  uVar6 = DAT_00d05c;
  uVar6 = FUN_098ffa(uVar2,uVar6);
  DAT_00c984 = uVar6;
  uVar7 = FUN_09909e(_DAT_001ce0,_DAT_001cd4);
  uVar8 = DAT_00d198;
  uVar4 = DAT_00d198;
  if (uVar7 == uVar4 || uVar7 < uVar8) {
    uVar8 = DAT_00d198;
    if (_DAT_001ce0 < uVar8) {
      uVar8 = DAT_00fd28;
      DAT_00fd28 = uVar8 | 0x80;
    }
  }
  else {
    uVar8 = DAT_00fd28;
    DAT_00fd28 = uVar8 & 0xff7f;
  }
  uVar6 = DAT_00c98a;
  uVar2 = DAT_00d046;
  uVar8 = FUN_099070(uVar6,uVar2);
  if (uVar8 < _DAT_001b6c) {
    uVar6 = DAT_00c988;
    uVar2 = DAT_00d198;
    uVar8 = FUN_099070(uVar6,uVar2);
    if (uVar8 < _DAT_001cc2) {
      uVar8 = DAT_00fd28;
      if ((uVar8 & 0x20) == 0) {
        uVar8 = DAT_00c986;
        if (uVar8 < _DAT_00195e) {
          DAT_00c986 = uVar8 + 1;
        }
        else {
          uVar8 = DAT_00fd28;
          DAT_00fd28 = uVar8 | 0x20;
        }
      }
      goto LAB_0a930a;
    }
  }
  uVar8 = DAT_00fd28;
  DAT_00fd28 = uVar8 & 0xffdf;
  DAT_00c986 = 0;
  uVar6 = DAT_00d046;
  DAT_00c98a = uVar6;
  uVar6 = DAT_00d198;
  DAT_00c988 = uVar6;
LAB_0a930a:
  uVar8 = DAT_00fd30;
  if ((uVar8 & 0x1000) == 0) {
    uVar8 = DAT_00fd28;
    DAT_00fd28 = uVar8 & 0xf7ff;
  }
  else {
    uVar8 = DAT_00fd28;
    if ((uVar8 & 0x800) == 0) {
      uVar8 = DAT_00fd28;
      DAT_00fd28 = uVar8 | 0x40;
      DAT_00f81a = _DAT_001e3e;
      uVar8 = DAT_00fd28;
      DAT_00fd28 = uVar8 | 0x800;
    }
  }
  uVar8 = DAT_00ce28;
  if (((uVar8 & 4) == 0) && (uVar8 = DAT_00ce28, (uVar8 & 8) == 0)) {
    uVar8 = DAT_00fd28;
    if ((uVar8 & 0x100) == 0) {
      uVar8 = DAT_00fd28;
      DAT_00fd28 = uVar8 | 0x100;
      DAT_00f81c = _DAT_001e86;
    }
  }
  else {
    uVar8 = DAT_00fd28;
    DAT_00fd28 = uVar8 | 0x200;
    uVar8 = DAT_00fd28;
    DAT_00fd28 = uVar8 & 0xfeff;
  }
  sVar1 = DAT_00ce74;
  if (((sVar1 <= _DAT_001afe) || (_DAT_001b00 <= sVar1)) &&
     (uVar8 = DAT_00fd28, (uVar8 & 0x400) == 0)) {
    uVar8 = DAT_00fd28;
    DAT_00fd28 = uVar8 | 0x400;
    DAT_00f834 = _DAT_001e78;
  }
  uVar6 = DAT_00c9f0;
  uVar8 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar8 & 8) >> 3 ^ 1) << 6;
  uVar4 = PSW;
  uVar8 = DAT_00fd28;
  DAT_00fd28 = uVar8 & 0xffef | ((uVar4 & 0x40) >> 6) << 4;
  DAT_00e0e4 = 0;
  uVar8 = DAT_00fd3e;
  if ((((((uVar8 & 0x20) == 0) && (uVar8 = DAT_00fd12, (uVar8 & 1) == 0)) &&
       ((sVar1 = DAT_00c984, _DAT_001d52 <= sVar1 &&
        ((uVar8 = DAT_00fd30, (uVar8 & 0x400) == 0 || (bVar3 = DAT_00e26b, DAT_00200a <= bVar3))))))
      && (uVar8 = DAT_00fd28, (uVar8 & 0x40) == 0)) && (uVar8 = DAT_00fd28, (uVar8 & 0x80) == 0)) {
    uVar8 = DAT_00ce28;
    if (((((uVar8 & 1) == 0) || (uVar8 = DAT_00fd12, (uVar8 & 2) != 0)) ||
        (uVar8 = DAT_00fd28, (uVar8 & 0x200) != 0)) || (uVar8 = DAT_00fd30, (uVar8 & 0x1000) != 0))
    {
      DAT_00e0e4 = 2;
    }
    else {
      uVar8 = DAT_00fd28;
      if (((uVar8 & 0x400) == 0) && (uVar8 = DAT_00fd28, (uVar8 & 0x20) != 0)) {
        DAT_00e0e4 = 4;
        bVar3 = DAT_00e2c0;
        if (((DAT_001c95 < bVar3) &&
            ((bVar3 < DAT_001c96 && (bVar3 = DAT_00d046._1_1_, DAT_001b54 < bVar3)))) &&
           (bVar3 < DAT_001b55)) {
          DAT_00e0e4 = 3;
          cVar5 = DAT_00e0e9;
          if (cVar5 == '\x03') {
            uVar8 = DAT_00fd28;
            DAT_00fd28 = uVar8 | 0x10;
          }
        }
      }
    }
    uVar8 = DAT_00fd12;
    if ((((uVar8 & 4) != 0) || (uVar8 = DAT_00fd12, (uVar8 & 8) != 0)) ||
       (uVar8 = DAT_00fd12, (uVar8 & 0x10) != 0)) {
      DAT_00e0e4 = 1;
    }
    return;
  }
  DAT_00e0e4 = 1;
  return;
}


/* ---- disassembly ----
0a9284  mov r12,0xd0d8
0a9288  mov r13,0xd05c
0a928c  calls 0x098ffa
0a9290  mov 0xc984,r4
0a9294  mov r12,0x1ce0
0a9298  mov r13,0x1cd4
0a929c  calls 0x09909e
0a92a0  cmp r4,0xd198
0a92a4  jmpr cc_ULE,0x0a92aa
0a92a6  bclr 0xfd28.0x7
0a92a8  jmpr cc_UC,0x0a92b6
0a92aa  LAB_0a92aa: mov r4,0xd198
0a92ae  cmp r4,0x1ce0
0a92b2  jmpr cc_ULE,0x0a92b6
0a92b4  bset 0xfd28.0x7
0a92b6  LAB_0a92b6: mov r12,0xc98a
0a92ba  mov r13,0xd046
0a92be  calls 0x099070
0a92c2  cmp r4,0x1b6c
0a92c6  jmpr cc_NC,0x0a92f4
0a92c8  mov r12,0xc988
0a92cc  mov r13,0xd198
0a92d0  calls 0x099070
0a92d4  cmp r4,0x1cc2
0a92d8  jmpr cc_NC,0x0a92f4
0a92da  jb 0xfd28.0x5,0x0a930a
0a92de  mov r4,0xc986
0a92e2  cmp r4,0x195e
0a92e6  jmpr cc_NC,0x0a92f0
0a92e8  add r4,#0x1
0a92ea  mov 0xc986,r4
0a92ee  jmpr cc_UC,0x0a930a
0a92f0  LAB_0a92f0: bset 0xfd28.0x5
0a92f2  jmpr cc_UC,0x0a930a
0a92f4  LAB_0a92f4: bclr 0xfd28.0x5
0a92f6  mov 0xc986,0xff1c
0a92fa  mov r4,0xd046
0a92fe  mov 0xc98a,r4
0a9302  mov r5,0xd198
0a9306  mov 0xc988,r5
0a930a  LAB_0a930a: jnb 0xfd30.0xc,0x0a9320
0a930e  jb 0xfd28.0xb,0x0a9322
0a9312  bset 0xfd28.0x6
0a9314  mov r4,0x1e3e
0a9318  mov 0xf81a,r4
0a931c  bset 0xfd28.0xb
0a931e  jmpr cc_UC,0x0a9322
0a9320  LAB_0a9320: bclr 0xfd28.0xb
0a9322  LAB_0a9322: mov r4,0xce28
0a9326  and r4,#0x4
0a9328  cmp r4,#0x0
0a932a  jmpr cc_NE,0x0a9348
0a932c  mov r4,0xce28
0a9330  and r4,#0x8
0a9334  cmp r4,#0x0
0a9336  jmpr cc_NE,0x0a9348
0a9338  jb 0xfd28.0x8,0x0a934c
0a933c  bset 0xfd28.0x8
0a933e  mov r4,0x1e86
0a9342  mov 0xf81c,r4
0a9346  jmpr cc_UC,0x0a934c
0a9348  LAB_0a9348: bset 0xfd28.0x9
0a934a  bclr 0xfd28.0x8
0a934c  LAB_0a934c: mov r4,0xce74
0a9350  cmp r4,0x1afe
0a9354  jmpr cc_SLE,0x0a935c
0a9356  cmp r4,0x1b00
0a935a  jmpr cc_SLT,0x0a936a
0a935c  LAB_0a935c: jb 0xfd28.0xa,0x0a936a
0a9360  bset 0xfd28.0xa
0a9362  mov r4,0x1e78
0a9366  mov 0xf834,r4
0a936a  LAB_0a936a: mov r4,0xc9f0
0a936e  cmp r4,0x189a
0a9372  jmpr cc_ULE,0x0a9378
0a9374  movb RL4,#0x1
0a9376  jmpr cc_UC,0x0a937a
0a9378  LAB_0a9378: movb RL4,#0x0
0a937a  LAB_0a937a: movb RL5,#0x0
0a937c  bmov r5.0x0,0xfd28.0xc
0a9380  andb RL5,RL4
0a9382  cmpb RL5,#0x0
0a9384  bmovn 0xff10.0x6,0xff10.0x3
0a9388  bmov 0xfd28.0x4,0xff10.0x6
0a938c  movb 0xe0e4,0xff1c
0a9390  jb 0xfd3e.0x5,0x0a93b8
0a9394  jb 0xfd12.0x0,0x0a93b8
0a9398  mov r4,0xc984
0a939c  cmp r4,0x1d52
0a93a0  jmpr cc_SLT,0x0a93b8
0a93a2  jnb 0xfd30.0xa,0x0a93b0
0a93a6  movb RL4,0xe26b
0a93aa  cmpb RL4,0x200a
0a93ae  jmpr cc_C,0x0a93b8
0a93b0  LAB_0a93b0: jb 0xfd28.0x6,0x0a93b8
0a93b4  jnb 0xfd28.0x7,0x0a93c0
0a93b8  LAB_0a93b8: movb RL4,#0x1
0a93ba  movb 0xe0e4,RL4
0a93be  rets
0a93c0  LAB_0a93c0: mov r4,0xce28
0a93c4  and r4,#0x1
0a93c6  cmp r4,#0x0
0a93c8  jmpr cc_EQ,0x0a93d6
0a93ca  jb 0xfd12.0x1,0x0a93d6
0a93ce  jb 0xfd28.0x9,0x0a93d6
0a93d2  jnb 0xfd30.0xc,0x0a93de
0a93d6  LAB_0a93d6: movb RL4,#0x2
0a93d8  movb 0xe0e4,RL4
0a93dc  jmpr cc_UC,0x0a941c
0a93de  LAB_0a93de: jb 0xfd28.0xa,0x0a941c
0a93e2  jnb 0xfd28.0x5,0x0a941c
0a93e6  movb RL4,#0x4
0a93e8  movb 0xe0e4,RL4
0a93ec  movb RL5,0xe2c0
0a93f0  cmpb RL5,0x1c95
0a93f4  jmpr cc_ULE,0x0a941c
0a93f6  cmpb RL5,0x1c96
0a93fa  jmpr cc_NC,0x0a941c
0a93fc  movb RL3,0xd047
0a9400  cmpb RL3,0x1b54
0a9404  jmpr cc_ULE,0x0a941c
0a9406  cmpb RL3,0x1b55
0a940a  jmpr cc_NC,0x0a941c
0a940c  movb RL2,#0x3
0a940e  movb 0xe0e4,RL2
0a9412  movb RL4,0xe0e9
0a9416  cmpb RL4,#0x3
0a9418  jmpr cc_NE,0x0a941c
0a941a  bset 0xfd28.0x4
0a941c  LAB_0a941c: jb 0xfd12.0x2,0x0a9428
0a9420  jb 0xfd12.0x3,0x0a9428
0a9424  jnb 0xfd12.0x4,0x0a942e
0a9428  LAB_0a9428: movb RL4,#0x1
0a942a  movb 0xe0e4,RL4
0a942e  LAB_0a942e: rets
*/
