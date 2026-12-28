// FUN_0bb20a @ 0bb20a  (240 bytes)

void FUN_0bb20a(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  short sVar4;
  byte bVar5;
  char cVar6;
  ushort uVar7;
  ushort uVar8;
  
  cVar6 = DAT_00e1a2;
  if (cVar6 == '\0') {
    bVar5 = DAT_00e1a0;
    if ((bVar5 <= DAT_0018fd) && (uVar7 = DAT_00fd42, (uVar7 & 0x100) != 0)) {
      DAT_00e1a2 = 1;
      uVar7 = DAT_00fd40;
      DAT_00fd40 = uVar7 & 0xfbff;
      DAT_00e1a1 = 1;
    }
  }
  else {
    bVar5 = DAT_00e1a0;
    if ((DAT_0018fd < bVar5) || (uVar7 = DAT_00fd42, (uVar7 & 0x100) == 0)) {
      uVar7 = DAT_00fd40;
      DAT_00fd40 = uVar7 & 0xfdff;
      DAT_00e1a2 = 0;
    }
  }
  uVar7 = DAT_00fd40;
  if (((uVar7 & 0x800) == 0) && (uVar7 = DAT_00fd42, (uVar7 & 0x200) != 0)) {
    DAT_00e1a0 = 1;
  }
  uVar8 = DAT_00fd42;
  uVar7 = DAT_00fd40;
  DAT_00fd40 = uVar7 & 0xf7ff | ((uVar8 & 0x200) >> 9) << 0xb;
  cVar6 = DAT_00e1a2;
  if (cVar6 != '\0') {
    uVar7 = DAT_00fd40;
    if ((uVar7 & 0x400) == 0) {
      uVar7 = DAT_00fd40;
      DAT_00fd40 = uVar7 | 0x400;
      uVar3 = DAT_00cdae;
      DAT_00cb68 = uVar3;
    }
    else {
      sVar4 = DAT_00cdae;
      sVar1 = DAT_00cb68;
      uVar7 = DAT_00fd40;
      if (((uVar7 & 0x200) == 0) &&
         ((((ushort)DAT_001e46 <= (ushort)(sVar4 - sVar1) &&
           (uVar7 = DAT_00fdaa, (uVar7 & 0x1000) != 0)) ||
          (((ushort)DAT_001e42 <= (ushort)(sVar4 - sVar1) &&
           (uVar7 = DAT_00fdaa, (uVar7 & 0x1000) == 0)))))) {
        uVar7 = DAT_00fd40;
        DAT_00fd40 = uVar7 | 0x200;
      }
    }
    uVar7 = DAT_00fd40;
    if ((uVar7 & 0x200) != 0) {
      bVar5 = DAT_00e1a1;
      if (DAT_00191d < bVar5) {
        uVar2 = DAT_00cc80;
        DAT_00e19e = uVar2;
        uVar2 = DAT_00cd97;
        DAT_00e19f = uVar2;
      }
      else {
        uVar2 = DAT_00cc81;
        DAT_00e19e = uVar2;
        uVar2 = DAT_00cd96;
        DAT_00e19f = uVar2;
      }
      cVar6 = DAT_00e1a1;
      if (cVar6 != -1) {
        DAT_00e1a1 = cVar6 + '\x01';
      }
      bVar5 = DAT_00e1a1;
      if ((ushort)DAT_00191d * 2 < (ushort)bVar5) {
        DAT_00e1a1 = 1;
        cVar6 = DAT_00e1a0;
        if (cVar6 != -1) {
          DAT_00e1a0 = cVar6 + '\x01';
        }
      }
    }
  }
  return;
}


/* ---- disassembly ----
0bb20a  movb RL4,0xe1a2
0bb20e  cmpb RL4,#0x0
0bb210  jmpr cc_NE,0x0bb230
0bb212  movb RL5,0xe1a0
0bb216  cmpb RL5,0x18fd
0bb21a  jmpr cc_UGT,0x0bb244
0bb21c  jnb 0xfd42.0x8,0x0bb244
0bb220  movb RL3,#0x1
0bb222  movb 0xe1a2,RL3
0bb226  bclr 0xfd40.0xa
0bb228  movb RL4,#0x1
0bb22a  movb 0xe1a1,RL4
0bb22e  jmpr cc_UC,0x0bb244
0bb230  LAB_0bb230: movb RL4,0xe1a0
0bb234  cmpb RL4,0x18fd
0bb238  jmpr cc_UGT,0x0bb23e
0bb23a  jb 0xfd42.0x8,0x0bb244
0bb23e  LAB_0bb23e: bclr 0xfd40.0x9
0bb240  movb 0xe1a2,0xff1c
0bb244  LAB_0bb244: jb 0xfd40.0xb,0x0bb252
0bb248  jnb 0xfd42.0x9,0x0bb252
0bb24c  movb RL4,#0x1
0bb24e  movb 0xe1a0,RL4
0bb252  LAB_0bb252: bmov 0xfd40.0xb,0xfd42.0x9
0bb256  movb RL4,0xe1a2
0bb25a  cmpb RL4,#0x0
0bb25c  jmpr cc_EQ,0x0bb2f8
0bb25e  jb 0xfd40.0xa,0x0bb26e
0bb262  bset 0xfd40.0xa
0bb264  mov r4,0xcdae
0bb268  mov 0xcb68,r4
0bb26c  jmpr cc_UC,0x0bb294
0bb26e  LAB_0bb26e: mov r12,0xcdae
0bb272  sub r12,0xcb68
0bb276  jb 0xfd40.0x9,0x0bb294
0bb27a  movbz r4,0x1e46
0bb27e  cmp r12,r4
0bb280  jmpr cc_C,0x0bb286
0bb282  jb 0xfdaa.0xc,0x0bb292
0bb286  LAB_0bb286: movbz r4,0x1e42
0bb28a  cmp r12,r4
0bb28c  jmpr cc_C,0x0bb294
0bb28e  jb 0xfdaa.0xc,0x0bb294
0bb292  LAB_0bb292: bset 0xfd40.0x9
0bb294  LAB_0bb294: jnb 0xfd40.0x9,0x0bb2f8
0bb298  movb RL4,0xe1a1
0bb29c  cmpb RL4,0x191d
0bb2a0  jmpr cc_UGT,0x0bb2b4
0bb2a2  movb RL5,0xcc81
0bb2a6  movb 0xe19e,RL5
0bb2aa  movb RL3,0xcd96
0bb2ae  movb 0xe19f,RL3
0bb2b2  jmpr cc_UC,0x0bb2c4
0bb2b4  LAB_0bb2b4: movb RL4,0xcc80
0bb2b8  movb 0xe19e,RL4
0bb2bc  movb RL5,0xcd97
0bb2c0  movb 0xe19f,RL5
0bb2c4  LAB_0bb2c4: movb RL4,0xe1a1
0bb2c8  cmpb RL4,#0xff
0bb2cc  jmpr cc_NC,0x0bb2d4
0bb2ce  addb RL4,#0x1
0bb2d0  movb 0xe1a1,RL4
0bb2d4  LAB_0bb2d4: movbz r4,0xe1a1
0bb2d8  movbz r5,0x191d
0bb2dc  shl r5,#0x1
0bb2de  cmp r4,r5
0bb2e0  jmpr cc_ULE,0x0bb2f8
0bb2e2  movb RL4,#0x1
0bb2e4  movb 0xe1a1,RL4
0bb2e8  movb RL5,0xe1a0
0bb2ec  cmpb RL5,#0xff
0bb2f0  jmpr cc_NC,0x0bb2f8
0bb2f2  addb RL5,#0x1
0bb2f4  movb 0xe1a0,RL5
0bb2f8  LAB_0bb2f8: rets
*/
