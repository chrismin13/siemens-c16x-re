// FUN_0b98e2 @ 0b98e2  (190 bytes)

void FUN_0b98e2(undefined2 param_1)

{
  ushort uVar1;
  char cVar2;
  undefined1 uVar3;
  short sVar4;
  short sVar5;
  
  sVar5 = DAT_00cdac;
  if (sVar5 == (short)&DAT_00cb7e) {
    uVar1 = DAT_00fd40;
    DAT_00fd40 = uVar1 & 0xffbf;
  }
  else {
    cVar2 = DAT_00cb7e;
    if ((cVar2 == '\0') || (sVar5 != (short)&DAT_00cc94)) {
      uVar1 = DAT_00fd40;
      DAT_00fd40 = uVar1 | 0x40;
    }
    else {
      uVar1 = DAT_00fd40;
      DAT_00fd40 = uVar1 & 0xffbf;
    }
  }
  cVar2 = DAT_00cb5a._0_1_;
  if (*(char *)(uint3)(sVar5 + 0x1eU) != cVar2) {
    sVar4 = DAT_00cb5a;
    if (sVar4 == 3) {
      uVar1 = DAT_00fd40;
      DAT_00fd40 = uVar1 & 0xffdf;
    }
    else if (((sVar4 == 1) || (sVar4 == 7)) || (sVar4 == 0xe)) {
      uVar1 = DAT_00fd40;
      DAT_00fd40 = uVar1 & 0xffdf;
      DAT_00f824 = 0;
      uVar1 = DAT_00fd40;
      DAT_00fd40 = uVar1 & 0xfff7;
      uVar1 = DAT_00fd40;
      DAT_00fd40 = uVar1 & 0xfffb;
      *(undefined1 *)(uint3)(sVar5 + 0x1f) = 0;
      DAT_00e19c = 0x40;
    }
  }
  uVar3 = DAT_00cb5a._0_1_;
  *(undefined1 *)(uint3)(sVar5 + 0x1eU) = uVar3;
  uVar1 = DAT_00cb58;
  if (uVar1 < 5) {
                    /* WARNING: Could not emulate address calculation at 0x0b996c */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)(uVar1 * 2 + 0x6ef6 & 0x3fff) | 0xb0000))(param_1);
    return;
  }
  *(undefined1 *)(uint3)(sVar5 + 0x19) = *(undefined1 *)(uint3)(sVar5 + 0x18U);
  *(undefined1 *)(uint3)(sVar5 + 0x18U) = *(undefined1 *)(uint3)(sVar5 + 0x14);
  *(undefined1 *)(uint3)(sVar5 + 0x1b) = *(undefined1 *)(uint3)(sVar5 + 0x1aU);
  *(undefined1 *)(uint3)(sVar5 + 0x1aU) = *(undefined1 *)(uint3)(sVar5 + 2);
  return;
}


/* ---- disassembly ----
0b98e2  mov [-r0],r12
0b98e4  mov [-r0],r9
0b98e6  mov [-r0],r8
0b98e8  mov [-r0],r7
0b98ea  mov [-r0],r6
0b98ec  mov r8,0xcdac
0b98f0  mov r9,0xcdaa
0b98f4  cmp r8,#0xcb7e
0b98f8  jmpr cc_NE,0x0b98fe
0b98fa  bclr 0xfd40.0x6
0b98fc  jmpr cc_UC,0x0b9912
0b98fe  LAB_0b98fe: movb RL4,0xcb7e
0b9902  cmpb RL4,#0x0
0b9904  jmpr cc_EQ,0x0b9910
0b9906  cmp r8,#0xcc94
0b990a  jmpr cc_NE,0x0b9910
0b990c  bclr 0xfd40.0x6
0b990e  jmpr cc_UC,0x0b9912
0b9910  LAB_0b9910: bset 0xfd40.0x6
0b9912  LAB_0b9912: mov r1,r8
0b9914  add r1,#0x1e
0b9918  movb RL4,[r1]
0b991a  movb RL5,0xcb5a
0b991e  cmpb RL4,RL5
0b9920  jmpr cc_EQ,0x0b9956
0b9922  mov r4,0xcb5a
0b9926  cmp r4,#0x3
0b9928  jmpr cc_EQ,0x0b9954
0b992a  cmp r4,#0x1
0b992c  jmpr cc_EQ,0x0b993a
0b992e  cmp r4,#0x7
0b9930  jmpr cc_EQ,0x0b993a
0b9932  cmp r4,#0xe
0b9936  jmpr cc_EQ,0x0b993a
0b9938  jmpr cc_UC,0x0b9956
0b993a  LAB_0b993a: bclr 0xfd40.0x5
0b993c  mov 0xf824,0xff1c
0b9940  bclr 0xfd40.0x3
0b9942  bclr 0xfd40.0x2
0b9944  movb RL4,#0x0
0b9946  movb [r8+#0x1f],RL4
0b994a  movb RL4,#0x40
0b994e  movb 0xe19c,RL4
0b9952  jmpr cc_UC,0x0b9956
0b9954  LAB_0b9954: bclr 0xfd40.0x5
0b9956  LAB_0b9956: movb RL4,0xcb5a
0b995a  movb [r1],RL4
0b995c  mov r4,0xcb58
0b9960  cmp r4,#0x4
0b9962  jmpa cc_UGT,0x0ba0c8
0b9966  shl r4,#0x1
0b9968  add r4,#0x6ef6
0b996c  mov r4,[r4]
0b996e  jmpi cc_UC,[r4]
0ba0c8  LAB_0ba0c8: mov r1,r8
0ba0ca  add r1,#0x18
0ba0ce  movb RL4,[r1]
0ba0d0  movb [r8+#0x19],RL4
0ba0d4  movb RL4,[r8+#0x14]
0ba0d8  movb [r1],RL4
0ba0da  mov r1,r8
0ba0dc  add r1,#0x1a
0ba0e0  movb RL4,[r1]
0ba0e2  movb [r8+#0x1b],RL4
0ba0e6  movb RL4,[r8+#0x2]
0ba0ea  movb [r1],RL4
0ba0ec  mov r6,[r0+]
0ba0ee  mov r7,[r0+]
0ba0f0  mov r8,[r0+]
0ba0f2  mov r9,[r0+]
0ba0f4  add r0,#0x2
0ba0f6  rets
*/
