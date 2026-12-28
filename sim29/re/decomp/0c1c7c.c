// FUN_0c1c7c @ 0c1c7c  (386 bytes)

void FUN_0c1c7c(void)

{
  ushort uVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  byte bVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar7 = DAT_00fd46;
  DAT_00fd46 = uVar7 & 0xbfff;
  DAT_00cdf8 = 0;
  FUN_0ae4fc(0x1e,0x80,1);
  uVar4 = DAT_00fd46;
  uVar6 = PSW;
  uVar7 = DAT_00fd46;
  DAT_00fd46 = uVar7 & 0xfbff | ((uVar6 & 0x40) >> 6) << 10;
  FUN_0ae4fc(0x1c,0x80,1);
  uVar4 = DAT_00fd46;
  uVar6 = PSW;
  uVar7 = DAT_00fd46;
  DAT_00fd46 = uVar7 & 0xfdff | ((uVar6 & 0x40) >> 6) << 9;
  FUN_0ae4fc(0x20,0x80,1);
  uVar6 = PSW;
  uVar7 = DAT_00fd46;
  DAT_00fd46 = uVar7 & 0xfffe | (uVar6 & 0x40) >> 6;
  DAT_00e207 = 0;
  DAT_00ce02 = 0;
  DAT_00e206 = 0;
  uVar7 = DAT_00fd44;
  DAT_00fd44 = uVar7 & 0x7fff;
  uVar7 = DAT_00fd44;
  DAT_00fd44 = uVar7 & 0xbfff;
  DAT_00e205 = 4;
  DAT_00e20c = DAT_001abc;
  uVar6 = 1;
  DAT_00cdfc = 0;
  DAT_00e21e = 0;
  DAT_00e21d = 0;
  DAT_00e21f = 0;
  DAT_00e21b = 0;
  DAT_00e21c = 0;
  DAT_00e1fe = 0;
  uVar7 = 0;
  do {
    *(undefined1 *)(uint3)(uVar7 + 0xe1ff) = 0;
    *(undefined1 *)(uint3)((short)&DAT_00e216 + uVar7) = 0;
    uVar1 = (short)&DAT_00e790 + uVar7;
    bVar5 = DAT_001af0;
    if (*(byte *)(uint3)uVar1 < DAT_001af0) {
      bVar5 = *(byte *)(uint3)uVar1;
    }
    FUN_09aa26(uVar1,bVar5);
    bVar5 = DAT_00e21c;
    bVar2 = DAT_00e21c;
    if (*(byte *)(uint3)uVar1 != bVar2 && bVar5 <= *(byte *)(uint3)uVar1) {
      DAT_00e21c = *(undefined1 *)(uint3)uVar1;
    }
    *(undefined1 *)(uint3)((short)&DAT_00e212 + uVar7) = 0;
    *(undefined2 *)(uint3)((short)&DAT_00ce10 + uVar7 * 2) = 0;
    *(undefined1 *)(uint3)((short)&DAT_00e1fa + uVar7) = 0;
    if (uVar7 == 0) {
      if ((DAT_001ab8 & uVar6) == 0) {
        uVar1 = DAT_00fd46;
        DAT_00fd46 = uVar1 & 0xfff7;
      }
      else {
        uVar1 = DAT_00fd46;
        DAT_00fd46 = uVar1 | 8;
      }
      uVar6 = uVar6 << 1;
    }
    else if (uVar7 == 1) {
      if ((DAT_001ab8 & uVar6) == 0) {
        uVar1 = DAT_00fd46;
        DAT_00fd46 = uVar1 & 0xffef;
      }
      else {
        uVar1 = DAT_00fd46;
        DAT_00fd46 = uVar1 | 0x10;
      }
      uVar6 = uVar6 << 1;
    }
    else if (uVar7 == 2) {
      if ((DAT_001ab8 & uVar6) == 0) {
        uVar1 = DAT_00fd46;
        DAT_00fd46 = uVar1 & 0xffdf;
      }
      else {
        uVar1 = DAT_00fd46;
        DAT_00fd46 = uVar1 | 0x20;
      }
      uVar6 = uVar6 << 1;
    }
    else if (uVar7 == 3) {
      if ((DAT_001ab8 & uVar6) == 0) {
        uVar1 = DAT_00fd46;
        DAT_00fd46 = uVar1 & 0xffbf;
      }
      else {
        uVar1 = DAT_00fd46;
        DAT_00fd46 = uVar1 | 0x40;
      }
      uVar6 = uVar6 << 1;
    }
    uVar7 = uVar7 + 1;
  } while (uVar7 < 4);
  uVar3 = DAT_00e21c;
  DAT_00e21b = uVar3;
  DAT_00e21c = 0;
  FUN_0ae4fc(0x1f,0x80,1);
  uVar4 = DAT_00fd48;
  uVar6 = PSW;
  uVar7 = DAT_00fd48;
  DAT_00fd48 = uVar7 & 0xfffb | ((uVar6 & 0x40) >> 6) << 2;
  FUN_0ae4fc(0x1d,0x80,1);
  uVar4 = DAT_00fd48;
  uVar6 = PSW;
  uVar7 = DAT_00fd48;
  DAT_00fd48 = uVar7 & 0xfffd | ((uVar6 & 0x40) >> 6) << 1;
  DAT_00e220 = 0;
  DAT_00ce22 = 0;
  uVar7 = DAT_00fd46;
  DAT_00fd46 = uVar7 & 0xfffb;
  uVar7 = DAT_00fd46;
  DAT_00fd46 = uVar7 & 0xfffd;
  DAT_00e225 = DAT_001abc;
  return;
}


/* ---- disassembly ----
0c1c7c  mov [-r0],r9
0c1c7e  mov [-r0],r8
0c1c80  mov [-r0],r6
0c1c82  bclr 0xfd46.0xe
0c1c84  mov 0xcdf8,0xff1c
0c1c88  mov r12,#0x1e
0c1c8c  mov r13,#0x80
0c1c90  mov r14,#0x1
0c1c92  calls 0x0ae4fc
0c1c96  bmov 0xfd46.0xa,0xff10.0x6
0c1c9a  mov r12,#0x1c
0c1c9e  mov r13,#0x80
0c1ca2  mov r14,#0x1
0c1ca4  calls 0x0ae4fc
0c1ca8  bmov 0xfd46.0x9,0xff10.0x6
0c1cac  mov r12,#0x20
0c1cb0  mov r13,#0x80
0c1cb4  mov r14,#0x1
0c1cb6  calls 0x0ae4fc
0c1cba  bmov 0xfd46.0x0,0xff10.0x6
0c1cbe  movb 0xe207,0xff1c
0c1cc2  mov 0xce02,0xff1c
0c1cc6  movb 0xe206,0xff1c
0c1cca  bclr 0xfd44.0xf
0c1ccc  bclr 0xfd44.0xe
0c1cce  movb RL4,#0x4
0c1cd0  movb 0xe205,RL4
0c1cd4  movb RL5,0x1abc
0c1cd8  movb 0xe20c,RL5
0c1cdc  mov r8,#0x1
0c1cde  mov 0xcdfc,0xff1c
0c1ce2  movb 0xe21e,0xff1c
0c1ce6  movb 0xe21d,0xff1c
0c1cea  movb 0xe21f,0xff1c
0c1cee  movb 0xe21b,0xff1c
0c1cf2  movb 0xe21c,0xff1c
0c1cf6  movb 0xe1fe,0xff1c
0c1cfa  mov r9,#0x0
0c1cfc  LAB_0c1cfc: movb RL4,#0x0
0c1cfe  movb [r9+#0xe1ff],RL4
0c1d02  movb [r9+#0xe216],RL4
0c1d06  mov r6,#0xe790
0c1d0a  add r6,r9
0c1d0c  mov r12,r6
0c1d0e  movb RL4,[r6]
0c1d10  cmpb RL4,0x1af0
0c1d14  jmpr cc_NC,0x0c1d1c
0c1d16  jmpr cc_UC,0x0c1d18
0c1d18  LAB_0c1d18: movb RL4,[r6]
0c1d1a  jmpr cc_UC,0x0c1d20
0c1d1c  LAB_0c1d1c: movb RL4,0x1af0
0c1d20  LAB_0c1d20: movbz r13,RL4
0c1d22  calls 0x09aa26
0c1d26  movb RL4,[r6]
0c1d28  cmpb RL4,0xe21c
0c1d2c  jmpr cc_ULE,0x0c1d36
0c1d2e  jmpr cc_UC,0x0c1d30
0c1d30  LAB_0c1d30: movb 0xe21c,[r6]
0c1d34  jmpr cc_UC,0x0c1d36
0c1d36  LAB_0c1d36: movb RL4,#0x0
0c1d38  movb [r9+#0xe212],RL4
0c1d3c  mov r4,#0x0
0c1d3e  mov r5,r9
0c1d40  shl r5,#0x1
0c1d42  mov [r5+#0xce10],r4
0c1d46  movb RL4,#0x0
0c1d48  movb [r9+#0xe1fa],RL4
0c1d4c  cmp r9,#0x0
0c1d4e  jmpr cc_EQ,0x0c1d5e
0c1d50  cmp r9,#0x1
0c1d52  jmpr cc_EQ,0x0c1d72
0c1d54  cmp r9,#0x2
0c1d56  jmpr cc_EQ,0x0c1d86
0c1d58  cmp r9,#0x3
0c1d5a  jmpr cc_EQ,0x0c1d9a
0c1d5c  jmpr cc_UC,0x0c1dac
0c1d5e  LAB_0c1d5e: movbz r4,0x1ab8
0c1d62  and r4,r8
0c1d64  cmp r4,#0x0
0c1d66  jmpr cc_EQ,0x0c1d6c
0c1d68  bset 0xfd46.0x3
0c1d6a  jmpr cc_UC,0x0c1d6e
0c1d6c  LAB_0c1d6c: bclr 0xfd46.0x3
0c1d6e  LAB_0c1d6e: shl r8,#0x1
0c1d70  jmpr cc_UC,0x0c1dac
0c1d72  LAB_0c1d72: movbz r4,0x1ab8
0c1d76  and r4,r8
0c1d78  cmp r4,#0x0
0c1d7a  jmpr cc_EQ,0x0c1d80
0c1d7c  bset 0xfd46.0x4
0c1d7e  jmpr cc_UC,0x0c1d82
0c1d80  LAB_0c1d80: bclr 0xfd46.0x4
0c1d82  LAB_0c1d82: shl r8,#0x1
0c1d84  jmpr cc_UC,0x0c1dac
0c1d86  LAB_0c1d86: movbz r4,0x1ab8
0c1d8a  and r4,r8
0c1d8c  cmp r4,#0x0
0c1d8e  jmpr cc_EQ,0x0c1d94
0c1d90  bset 0xfd46.0x5
0c1d92  jmpr cc_UC,0x0c1d96
0c1d94  LAB_0c1d94: bclr 0xfd46.0x5
0c1d96  LAB_0c1d96: shl r8,#0x1
0c1d98  jmpr cc_UC,0x0c1dac
0c1d9a  LAB_0c1d9a: movbz r4,0x1ab8
0c1d9e  and r4,r8
0c1da0  cmp r4,#0x0
0c1da2  jmpr cc_EQ,0x0c1da8
0c1da4  bset 0xfd46.0x6
0c1da6  jmpr cc_UC,0x0c1daa
0c1da8  LAB_0c1da8: bclr 0xfd46.0x6
0c1daa  LAB_0c1daa: shl r8,#0x1
0c1dac  LAB_0c1dac: add r9,#0x1
0c1dae  cmp r9,#0x4
0c1db0  jmpr cc_C,0x0c1cfc
0c1db2  movb RL4,0xe21c
0c1db6  movb 0xe21b,RL4
0c1dba  movb 0xe21c,0xff1c
0c1dbe  mov r12,#0x1f
0c1dc2  mov r13,#0x80
0c1dc6  mov r14,#0x1
0c1dc8  calls 0x0ae4fc
0c1dcc  bmov 0xfd48.0x2,0xff10.0x6
0c1dd0  mov r12,#0x1d
0c1dd4  mov r13,#0x80
0c1dd8  mov r14,#0x1
0c1dda  calls 0x0ae4fc
0c1dde  bmov 0xfd48.0x1,0xff10.0x6
0c1de2  movb 0xe220,0xff1c
0c1de6  mov 0xce22,0xff1c
0c1dea  bclr 0xfd46.0x2
0c1dec  bclr 0xfd46.0x1
0c1dee  movb RL4,0x1abc
0c1df2  movb 0xe225,RL4
0c1df6  mov r6,[r0+]
0c1df8  mov r8,[r0+]
0c1dfa  mov r9,[r0+]
0c1dfc  ret
*/
