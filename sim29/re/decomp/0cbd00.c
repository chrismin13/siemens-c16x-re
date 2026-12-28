// FUN_0cbd00 @ 0cbd00  (444 bytes)

/* WARNING: Removing unreachable block (ram,0x0cbd3c) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0cbd00(void)

{
  bool bVar1;
  ushort uVar2;
  int iVar3;
  char cVar4;
  undefined2 uVar5;
  byte bVar6;
  ushort uVar7;
  short sVar8;
  ushort uVar9;
  
  uVar7 = 0;
  sVar8 = 0;
  uVar9 = 0;
  uVar2 = DAT_00fdd4;
  if (((uVar2 & 0x200) != 0) && (DAT_00e284 = DAT_00f573 + 1U, 3 < (byte)(DAT_00f573 + 1U))) {
    DAT_00e284 = 0;
  }
  bVar6 = 0;
  do {
    iVar3 = (uint)*(ushort *)(uint3)((short)&DAT_00f9a6 + (ushort)bVar6 * 2) * 0x5555;
    *(ushort *)(uint3)((short)&DAT_00d16a + (ushort)bVar6 * 2) =
         (ushort)iVar3 >> 0xf | (short)((uint)iVar3 >> 0x10) << 1;
    uVar2 = *(ushort *)(uint3)((short)&DAT_00d16a + (ushort)bVar6 * 2);
    bVar1 = CARRY2(uVar7,uVar2);
    uVar7 = uVar7 + uVar2;
    sVar8 = sVar8 + (ushort)bVar1;
    bVar6 = bVar6 + 1;
  } while (bVar6 < 6);
  uVar2 = DAT_00fd30;
  if (((uVar2 & 0x200) == 0) || (bVar6 = DAT_00e2c0, DAT_001c86 <= bVar6)) {
    uVar5 = FUN_098f72(uVar7,sVar8,2);
    DAT_00d17a = uVar5;
  }
  else {
    DAT_00d17a = 0xffff;
  }
  cVar4 = DAT_00e284;
  if (cVar4 == '\0') {
    uVar7 = DAT_00fd52;
    if (((uVar7 & 0x80) != 0) && (uVar7 = DAT_00fdf6, (uVar7 & 0x1000) != 0)) {
      uVar9 = 0x10;
      uVar7 = DAT_00fdf6;
      if ((uVar7 & 0x800) == 0) {
        uVar9 = 0x11;
      }
    }
    *(ushort *)(uint3)_DAT_0064fc = *(ushort *)(uint3)_DAT_0064fc & 0xffef | (uVar9 >> 4) << 4;
    if ((uVar9 >> 4 != 0) &&
       (((*(ushort *)(uint3)_DAT_0064fc & 0x200) == 0 || ((uVar9 & 0xf) != 0)))) {
      FUN_0ae28c(0x30,uVar9,DAT_00173e,DAT_001794,1);
    }
    uVar7 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar2 = PSW;
    uVar7 = DAT_00fd56;
    DAT_00fd56 = uVar7 & 0xbfff | ((uVar2 & 0x40) >> 6) << 0xe;
  }
  uVar7 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
  uVar2 = PSW;
  uVar7 = DAT_00fd58;
  DAT_00fd58 = uVar7 & 0xfdff | ((uVar2 & 0x40) >> 6) << 9;
  uVar7 = DAT_00fdf6;
  if (((uVar7 & 0x2000) == 0) && (uVar7 = DAT_00fd58, (uVar7 & 0x200) != 0)) {
    DAT_00e28c = 4;
  }
  else {
    cVar4 = DAT_00e28c;
    if (cVar4 != '\0') {
      DAT_00e28c = cVar4 + -1;
    }
  }
  cVar4 = DAT_00e28c;
  if (cVar4 == '\0') {
    uVar7 = DAT_00fd58;
    DAT_00fd58 = uVar7 & 0xff7f;
    uVar7 = DAT_00fd58;
    DAT_00fd58 = uVar7 & 0xfeff;
  }
  else {
    if (DAT_002260 == '\0') {
      uVar7 = DAT_00fd58;
      DAT_00fd58 = uVar7 & 0xff7f;
    }
    else {
      uVar7 = DAT_00fd58;
      DAT_00fd58 = uVar7 | 0x80;
      FUN_0c9d54();
    }
    if ((DAT_00229a == '\0') || (DAT_002259 == '\0')) {
      uVar7 = PSW;
      PSW = uVar7 & 0xffbf;
    }
    else {
      uVar7 = PSW;
      PSW = uVar7 | 0x40;
    }
    uVar5 = DAT_00fd58;
    uVar2 = PSW;
    uVar7 = DAT_00fd58;
    DAT_00fd58 = uVar7 & 0xfeff | ((uVar2 & 0x40) >> 6) << 8;
  }
  uVar5 = DAT_00fdf6;
  uVar7 = DAT_00fd58;
  uVar2 = DAT_00fdf6;
  DAT_00fdf6 = uVar2 & 0xdfff | ((uVar7 & 0x200) >> 9) << 0xd;
  return;
}


/* ---- disassembly ----
0cbd00  mov [-r0],r9
0cbd02  mov [-r0],r8
0cbd04  mov [-r0],r7
0cbd06  mov [-r0],r6
0cbd08  mov r7,#0x0
0cbd0a  mov r8,#0x0
0cbd0c  mov r9,#0x0
0cbd0e  jnb 0xfdd4.0x9,0x0cbd24
0cbd12  movb RL4,0xf573
0cbd16  addb RL4,#0x1
0cbd18  movb 0xe284,RL4
0cbd1c  cmpb RL4,#0x4
0cbd1e  jmpr cc_C,0x0cbd24
0cbd20  movb 0xe284,0xff1c
0cbd24  LAB_0cbd24: movb RL6,#0x0
0cbd26  LAB_0cbd26: mov r4,#0xf9a6
0cbd2a  movbz r5,RL6
0cbd2c  shl r5,#0x1
0cbd2e  add r4,r5
0cbd30  mov r5,[r4]
0cbd32  mov r10,r5
0cbd34  mov r11,#0x0
0cbd36  sub r10,#0x7ffe
0cbd3a  subc r11,#0x1
0cbd3c  jmpr cc_UGT,0x0cbd68
0cbd3e  movbz r4,RL6
0cbd40  shl r4,#0x1
0cbd42  mov r5,[r4+#0xf9a6]
0cbd46  mov r2,#0x5555
0cbd4a  mulu r5,r2
0cbd4c  mov r5,0xfe0c
0cbd50  mov r4,0xfe0e
0cbd54  mov r2,r5
0cbd56  shr r4,#0xf
0cbd58  shr r5,#0xf
0cbd5a  shl r2,#0x1
0cbd5c  or r4,r2
0cbd5e  movbz r5,RL6
0cbd60  shl r5,#0x1
0cbd62  mov [r5+#0xd16a],r4
0cbd66  jmpr cc_UC,0x0cbd74
0cbd68  LAB_0cbd68: mov r4,#0xffff
0cbd6c  movbz r5,RL6
0cbd6e  shl r5,#0x1
0cbd70  mov [r5+#0xd16a],r4
0cbd74  LAB_0cbd74: movbz r4,RL6
0cbd76  shl r4,#0x1
0cbd78  mov r5,[r4+#0xd16a]
0cbd7c  mov r10,r5
0cbd7e  mov r11,#0x0
0cbd80  add r7,r10
0cbd82  addc r8,r11
0cbd84  addb RL6,#0x1
0cbd86  movbz r4,RL6
0cbd88  cmp r4,#0x5
0cbd8a  jmpr cc_SLE,0x0cbd26
0cbd8c  jnb 0xfd30.0x9,0x0cbda0
0cbd90  movb RL4,0xe2c0
0cbd94  cmpb RL4,0x1c86
0cbd98  jmpr cc_NC,0x0cbda0
0cbd9a  mov 0xd17a,0xff1e
0cbd9e  jmpr cc_UC,0x0cbdae
0cbda0  LAB_0cbda0: mov r12,r7
0cbda2  mov r13,r8
0cbda4  mov r14,#0x2
0cbda6  calls 0x098f72
0cbdaa  mov 0xd17a,r4
0cbdae  LAB_0cbdae: movb RL4,0xe284
0cbdb2  cmpb RL4,#0x0
0cbdb4  jmpr cc_NE,0x0cbe3e
0cbdb6  jnb 0xfd52.0x7,0x0cbdca
0cbdba  jnb 0xfdf6.0xc,0x0cbdca
0cbdbe  mov r9,#0x10
0cbdc2  jb 0xfdf6.0xb,0x0cbdca
0cbdc6  mov r9,#0x11
0cbdca  LAB_0cbdca: mov r4,#0x10
0cbdce  and r4,r9
0cbdd0  shr r4,#0x4
0cbdd2  mov r5,0x64fc
0cbdd6  and r4,#0x1
0cbdd8  shl r4,#0x4
0cbdda  mov r2,[r5]
0cbddc  and r2,#0xffef
0cbde0  or r2,r4
0cbde2  shr r4,#0x4
0cbde4  mov [r5],r2
0cbde6  cmp r4,#0x0
0cbde8  jmpr cc_EQ,0x0cbe28
0cbdea  jmpr cc_UC,0x0cbdec
0cbdec  LAB_0cbdec: mov r4,0x64fc
0cbdf0  mov r5,[r4]
0cbdf2  jnb r5.0x9,0x0cbe06
0cbdf6  jmpr cc_UC,0x0cbdf8
0cbdf8  LAB_0cbdf8: mov r4,#0xf
0cbdfa  and r4,r9
0cbdfc  cmp r4,#0x0
0cbdfe  jmpr cc_NE,0x0cbe06
0cbe00  jmpr cc_UC,0x0cbe02
0cbe02  LAB_0cbe02: movb RL4,#0x0
0cbe04  jmpr cc_UC,0x0cbe24
0cbe06  LAB_0cbe06: mov r4,#0x1
0cbe08  mov [-r0],r4
0cbe0a  mov r12,#0x30
0cbe0e  mov r13,r9
0cbe10  movbz r14,0x173e
0cbe14  movbz r15,0x1794
0cbe18  calls 0x0ae28c
0cbe1c  add r0,#0x2
0cbe1e  movb RL4,#0x0
0cbe20  bmov r4.0x0,0xff10.0x6
0cbe24  LAB_0cbe24: movbs r4,RL4
0cbe26  jmpr cc_UC,0x0cbe34
0cbe28  LAB_0cbe28: mov r4,0x64fc
0cbe2c  mov r5,[r4]
0cbe2e  shr r5,#0x8
0cbe30  and r5,#0x1
0cbe32  mov r4,r5
0cbe34  LAB_0cbe34: cmp r4,#0x0
0cbe36  bmovn 0xff10.0x6,0xff10.0x3
0cbe3a  bmov 0xfd56.0xe,0xff10.0x6
0cbe3e  LAB_0cbe3e: mov r4,0x64fc
0cbe42  mov r5,[r4]
0cbe44  shr r5,#0x6
0cbe46  and r5,#0x1
0cbe48  cmp r5,#0x0
0cbe4a  bmovn 0xff10.0x6,0xff10.0x3
0cbe4e  bmov 0xfd58.0x9,0xff10.0x6
0cbe52  jb 0xfdf6.0xd,0x0cbe62
0cbe56  jnb 0xfd58.0x9,0x0cbe62
0cbe5a  movb RL4,#0x4
0cbe5c  movb 0xe28c,RL4
0cbe60  jmpr cc_UC,0x0cbe70
0cbe62  LAB_0cbe62: movb RL4,0xe28c
0cbe66  cmpb RL4,#0x0
0cbe68  jmpr cc_EQ,0x0cbe70
0cbe6a  subb RL4,#0x1
0cbe6c  movb 0xe28c,RL4
0cbe70  LAB_0cbe70: movb RL4,0xe28c
0cbe74  cmpb RL4,#0x0
0cbe76  jmpr cc_EQ,0x0cbeaa
0cbe78  movb RL5,0x2260
0cbe7c  cmpb RL5,#0x0
0cbe7e  jmpr cc_EQ,0x0cbe88
0cbe80  bset 0xfd58.0x7
0cbe82  calls 0x0c9d54
0cbe86  jmpr cc_UC,0x0cbe8a
0cbe88  LAB_0cbe88: bclr 0xfd58.0x7
0cbe8a  LAB_0cbe8a: movb RL4,0x229a
0cbe8e  cmpb RL4,#0x0
0cbe90  jmpr cc_EQ,0x0cbea2
0cbe92  jmpr cc_UC,0x0cbe94
0cbe94  LAB_0cbe94: movb RL4,0x2259
0cbe98  cmpb RL4,#0x0
0cbe9a  jmpr cc_EQ,0x0cbea2
0cbe9c  jmpr cc_UC,0x0cbe9e
0cbe9e  LAB_0cbe9e: bset 0xff10.0x6
0cbea0  jmpr cc_UC,0x0cbea4
0cbea2  LAB_0cbea2: bclr 0xff10.0x6
0cbea4  LAB_0cbea4: bmov 0xfd58.0x8,0xff10.0x6
0cbea8  jmpr cc_UC,0x0cbeae
0cbeaa  LAB_0cbeaa: bclr 0xfd58.0x7
0cbeac  bclr 0xfd58.0x8
0cbeae  LAB_0cbeae: bmov 0xfdf6.0xd,0xfd58.0x9
0cbeb2  mov r6,[r0+]
0cbeb4  mov r7,[r0+]
0cbeb6  mov r8,[r0+]
0cbeb8  mov r9,[r0+]
0cbeba  rets
*/
