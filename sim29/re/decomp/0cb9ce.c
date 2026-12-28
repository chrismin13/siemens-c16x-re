// FUN_0cb9ce @ 0cb9ce  (450 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0cb9ce(void)

{
  ushort uVar1;
  char cVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  undefined1 uVar8;
  short sVar9;
  
  uVar8 = DAT_00e2c0;
  FUN_0973ea(0x5cd,0x3d,uVar8);
  uVar3 = DAT_00d17e;
  FUN_097440(0x2d6,0x3d,uVar3);
  DAT_00e282 = 0;
  DAT_00e283 = 0;
  cVar2 = DAT_00e273;
  if (cVar2 == '\0') {
    DAT_00e281 = 0;
  }
  else {
    uVar8 = FUN_097624(0x3e40,0x3d);
    DAT_00e281 = uVar8;
  }
  cVar2 = DAT_00e284;
  if (cVar2 == '\0') {
    if ((*(ushort *)(uint3)_DAT_0066fa & 0xf) != 0) {
      uVar8 = FUN_097624(0x3e91,0x3d);
      DAT_00e283 = uVar8;
    }
  }
  else if (cVar2 == '\x01') {
    if ((*(ushort *)(uint3)_DAT_006704 & 0xf) != 0) {
      uVar8 = FUN_097624(0x3e91,0x3d);
      DAT_00e283 = uVar8;
    }
  }
  else if (cVar2 == '\x02') {
    if ((*(ushort *)(uint3)_DAT_00670e & 0xf) != 0) {
      uVar8 = FUN_097624(0x3e91,0x3d);
      DAT_00e283 = uVar8;
    }
  }
  else if ((cVar2 == '\x03') && ((*(ushort *)(uint3)_DAT_006718 & 0xf) != 0)) {
    uVar8 = FUN_097624(0x3e91,0x3d);
    DAT_00e283 = uVar8;
  }
  uVar1 = DAT_00fd3a;
  if ((uVar1 & 0x80) != 0) {
    bVar5 = DAT_00e008;
    if (bVar5 < DAT_001c14) {
      uVar8 = FUN_097624(0x3e6d,0x3d);
      DAT_00e282 = uVar8;
    }
    else {
      DAT_00e282 = 0x80;
    }
  }
  bVar5 = DAT_00e281;
  bVar6 = DAT_00e282;
  bVar7 = DAT_00e283;
  DAT_00d166 = ((ushort)bVar5 + (ushort)bVar6 + (ushort)bVar7) * 2;
  cVar2 = DAT_00d166._1_1_;
  if (cVar2 == '\0') {
    uVar1 = DAT_00fd56;
    DAT_00fd56 = uVar1 & 0xfffb;
  }
  else {
    uVar1 = DAT_00fd56;
    DAT_00fd56 = uVar1 | 4;
  }
  uVar1 = DAT_00fd54;
  DAT_00fd54 = uVar1 & 0xbfff;
  uVar1 = DAT_00fd54;
  DAT_00fd54 = uVar1 & 0x7fff;
  uVar1 = DAT_00fd56;
  DAT_00fd56 = uVar1 & 0xfffe;
  uVar1 = DAT_00fd36;
  if ((uVar1 & 1) != 0) {
    sVar9 = 3;
    do {
      *(undefined1 *)(uint3)(ushort)((short)&DAT_00e27d + sVar9) =
           *(undefined1 *)(uint3)(ushort)((short)&DAT_00e27c + sVar9);
      sVar9 = sVar9 + -1;
    } while (sVar9 != 0);
    uVar4 = DAT_00d198;
    uVar3 = DAT_00d17e;
    uVar8 = FUN_0981a0(0x7574,uVar4,uVar3);
    DAT_00e27d = uVar8;
    uVar8 = DAT_00e280;
    DAT_00e27b = uVar8;
    uVar1 = DAT_00c946;
    if (((uVar1 & 0x10) == 0) || (DAT_002266 == '\0')) {
      uVar1 = DAT_00fd56;
      DAT_00fd56 = uVar1 & 0xff7f;
    }
    else {
      uVar1 = DAT_00fd56;
      DAT_00fd56 = uVar1 | 0x80;
    }
    uVar1 = DAT_00d266;
    if (_DAT_001fa4 < uVar1) {
      uVar1 = DAT_00fd56;
      DAT_00fd56 = uVar1 | 2;
    }
    else {
      uVar1 = DAT_00fd56;
      DAT_00fd56 = uVar1 & 0xfffd;
    }
    uVar8 = DAT_00e284;
    uVar8 = FUN_09836c(0x7580,uVar8);
    DAT_00e27c = uVar8;
    if ((DAT_00224a == '\0') ||
       ((DAT_00224a != '\0' &&
        ((uVar1 = DAT_00fd54, (uVar1 & 0x200) != 0 ||
         ((uVar1 = DAT_00fd52, (uVar1 & 0x200) != 0 && (DAT_00224b != '\0')))))))) {
      uVar1 = DAT_00fd54;
      DAT_00fd54 = uVar1 | 0x4000;
      uVar1 = DAT_00fd10;
      if ((uVar1 & 0x80) == 0) {
        uVar1 = DAT_00fd54;
        DAT_00fd54 = uVar1 | 0x8000;
      }
      else {
        uVar1 = DAT_00fd56;
        DAT_00fd56 = uVar1 | 1;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0cb9ce  mov [-r0],r9
0cb9d0  mov r12,#0x5cd
0cb9d4  mov r13,#0x3d
0cb9d8  movbz r14,0xe2c0
0cb9dc  calls 0x0973ea
0cb9e0  mov r12,#0x2d6
0cb9e4  mov r13,#0x3d
0cb9e8  mov r14,0xd17e
0cb9ec  calls 0x097440
0cb9f0  movb 0xe282,0xff1c
0cb9f4  movb 0xe283,0xff1c
0cb9f8  movb RL4,0xe273
0cb9fc  cmpb RL4,#0x0
0cb9fe  jmpr cc_EQ,0x0cba12
0cba00  mov r12,#0x3e40
0cba04  mov r13,#0x3d
0cba08  calls 0x097624
0cba0c  movb 0xe281,RL4
0cba10  jmpr cc_UC,0x0cba16
0cba12  LAB_0cba12: movb 0xe281,0xff1c
0cba16  LAB_0cba16: movb RL4,0xe284
0cba1a  cmpb RL4,#0x0
0cba1c  jmpr cc_EQ,0x0cba2c
0cba1e  cmpb RL4,#0x1
0cba20  jmpr cc_EQ,0x0cba3c
0cba22  cmpb RL4,#0x2
0cba24  jmpr cc_EQ,0x0cba5c
0cba26  cmpb RL4,#0x3
0cba28  jmpr cc_EQ,0x0cba7c
0cba2a  jmpr cc_UC,0x0cbaac
0cba2c  LAB_0cba2c: mov r4,0x66fa
0cba30  mov r5,[r4]
0cba32  and r5,#0xf
0cba36  cmp r5,#0x0
0cba38  jmpr cc_EQ,0x0cbaac
0cba3a  jmpr cc_UC,0x0cba9c
0cba3c  LAB_0cba3c: mov r4,0x6704
0cba40  mov r5,[r4]
0cba42  and r5,#0xf
0cba46  cmp r5,#0x0
0cba48  jmpr cc_EQ,0x0cbaac
0cba4a  mov r12,#0x3e91
0cba4e  mov r13,#0x3d
0cba52  calls 0x097624
0cba56  movb 0xe283,RL4
0cba5a  jmpr cc_UC,0x0cbaac
0cba5c  LAB_0cba5c: mov r4,0x670e
0cba60  mov r5,[r4]
0cba62  and r5,#0xf
0cba66  cmp r5,#0x0
0cba68  jmpr cc_EQ,0x0cbaac
0cba6a  mov r12,#0x3e91
0cba6e  mov r13,#0x3d
0cba72  calls 0x097624
0cba76  movb 0xe283,RL4
0cba7a  jmpr cc_UC,0x0cbaac
0cba7c  LAB_0cba7c: mov r4,0x6718
0cba80  mov r5,[r4]
0cba82  and r5,#0xf
0cba86  cmp r5,#0x0
0cba88  jmpr cc_EQ,0x0cbaac
0cba8a  mov r12,#0x3e91
0cba8e  mov r13,#0x3d
0cba92  calls 0x097624
0cba96  movb 0xe283,RL4
0cba9a  jmpr cc_UC,0x0cbaac
0cba9c  LAB_0cba9c: mov r12,#0x3e91
0cbaa0  mov r13,#0x3d
0cbaa4  calls 0x097624
0cbaa8  movb 0xe283,RL4
0cbaac  LAB_0cbaac: jnb 0xfd3a.0x7,0x0cbad4
0cbab0  movb RL4,0xe008
0cbab4  cmpb RL4,0x1c14
0cbab8  jmpr cc_NC,0x0cbacc
0cbaba  mov r12,#0x3e6d
0cbabe  mov r13,#0x3d
0cbac2  calls 0x097624
0cbac6  movb 0xe282,RL4
0cbaca  jmpr cc_UC,0x0cbad4
0cbacc  LAB_0cbacc: movb RL4,#0x80
0cbad0  movb 0xe282,RL4
0cbad4  LAB_0cbad4: movbz r4,0xe281
0cbad8  movbz r5,0xe282
0cbadc  add r4,r5
0cbade  movbz r5,0xe283
0cbae2  add r4,r5
0cbae4  shl r4,#0x1
0cbae6  mov 0xd166,r4
0cbaea  movb RL4,0xd167
0cbaee  cmpb RL4,#0x0
0cbaf0  jmpr cc_EQ,0x0cbaf6
0cbaf2  bset 0xfd56.0x2
0cbaf4  jmpr cc_UC,0x0cbaf8
0cbaf6  LAB_0cbaf6: bclr 0xfd56.0x2
0cbaf8  LAB_0cbaf8: bclr 0xfd54.0xe
0cbafa  bclr 0xfd54.0xf
0cbafc  bclr 0xfd56.0x0
0cbafe  jnb 0xfd36.0x0,0x0cbb8c
0cbb02  mov r9,#0x3
0cbb04  LAB_0cbb04: movb RL4,[r9+#0xe27c]
0cbb08  movb [r9+#0xe27d],RL4
0cbb0c  sub r9,#0x1
0cbb0e  cmp r9,#0x0
0cbb10  jmpr cc_UGT,0x0cbb04
0cbb12  mov r12,#0x7574
0cbb16  mov r13,0xd198
0cbb1a  mov r14,0xd17e
0cbb1e  calls 0x0981a0
0cbb22  movb 0xe27d,RL4
0cbb26  movb RL5,0xe280
0cbb2a  movb 0xe27b,RL5
0cbb2e  mov r4,0xc946
0cbb32  jnb r4.0x4,0x0cbb42
0cbb36  movb RL4,0x2266
0cbb3a  cmpb RL4,#0x0
0cbb3c  jmpr cc_EQ,0x0cbb42
0cbb3e  bset 0xfd56.0x7
0cbb40  jmpr cc_UC,0x0cbb44
0cbb42  LAB_0cbb42: bclr 0xfd56.0x7
0cbb44  LAB_0cbb44: mov r4,0xd266
0cbb48  cmp r4,0x1fa4
0cbb4c  jmpr cc_ULE,0x0cbb52
0cbb4e  bset 0xfd56.0x1
0cbb50  jmpr cc_UC,0x0cbb54
0cbb52  LAB_0cbb52: bclr 0xfd56.0x1
0cbb54  LAB_0cbb54: mov r12,#0x7580
0cbb58  movbz r13,0xe284
0cbb5c  calls 0x09836c
0cbb60  movb 0xe27c,RL4
0cbb64  movb RL5,0x224a
0cbb68  cmpb RL5,#0x0
0cbb6a  jmpr cc_EQ,0x0cbb80
0cbb6c  cmpb RL5,#0x0
0cbb6e  jmpr cc_EQ,0x0cbb8c
0cbb70  jb 0xfd54.0x9,0x0cbb80
0cbb74  jnb 0xfd52.0x9,0x0cbb8c
0cbb78  movb RL3,0x224b
0cbb7c  cmpb RL3,#0x0
0cbb7e  jmpr cc_EQ,0x0cbb8c
0cbb80  LAB_0cbb80: bset 0xfd54.0xe
0cbb82  jb 0xfd10.0x7,0x0cbb8a
0cbb86  bset 0xfd54.0xf
0cbb88  jmpr cc_UC,0x0cbb8c
0cbb8a  LAB_0cbb8a: bset 0xfd56.0x0
0cbb8c  LAB_0cbb8c: mov r9,[r0+]
0cbb8e  rets
*/
