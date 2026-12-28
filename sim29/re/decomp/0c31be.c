// FUN_0c31be @ 0c31be  (292 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0c31be(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 uVar5;
  
  sVar2 = DAT_00d008;
  uVar1 = DAT_00fdb2;
  if (((uVar1 & 0x100) == 0) && (uVar1 = DAT_00fdae, (uVar1 & 1) != 0)) {
    uVar1 = DAT_00fdae;
    DAT_00fdae = uVar1 | 0x80;
  }
  else {
    uVar1 = DAT_00fdae;
    DAT_00fdae = uVar1 & 0xff7f;
  }
  uVar1 = DAT_00fdae;
  if ((((uVar1 & 0x80) != 0) && (uVar1 = DAT_00fdb2, (uVar1 & 0x200) == 0)) &&
     (uVar1 = DAT_00fdb6, (char)((uVar1 & 0x40) >> 6) == '\x01')) {
    uVar1 = DAT_00fdae;
    DAT_00fdae = uVar1 & 0xff7f;
  }
  uVar1 = sVar2 + 0x1c;
  if (*(short *)(uint3)uVar1 == 0) {
    uVar1 = DAT_00fdae;
    if ((uVar1 & 0x80) == 0) {
      *(undefined2 *)(uint3)(sVar2 + 0xc) = _DAT_001b10;
      *(undefined2 *)(uint3)(sVar2 + 0xe) = _DAT_001b0c;
    }
    else {
      *(undefined2 *)(uint3)(sVar2 + 0xc) = _DAT_001b0a;
      *(undefined2 *)(uint3)(sVar2 + 0xe) = _DAT_001b08;
    }
  }
  else if (*(short *)(uint3)uVar1 < 1) {
    uVar3 = DAT_00fdae;
    if ((uVar3 & 0x80) == 0) {
      uVar5 = FUN_09904a(_DAT_001b10,*(undefined2 *)(uint3)uVar1);
      *(undefined2 *)(uint3)(sVar2 + 0xc) = uVar5;
      *(undefined2 *)(uint3)(sVar2 + 0xe) = _DAT_001b0c;
    }
    else {
      uVar5 = FUN_09904a(_DAT_001b0a,*(undefined2 *)(uint3)uVar1);
      *(undefined2 *)(uint3)(sVar2 + 0xc) = uVar5;
      *(undefined2 *)(uint3)(sVar2 + 0xe) = _DAT_001b08;
    }
  }
  else {
    uVar3 = DAT_00fdae;
    if ((uVar3 & 0x80) == 0) {
      *(undefined2 *)(uint3)(sVar2 + 0xc) = _DAT_001b10;
      uVar5 = FUN_09904a(_DAT_001b0c,*(undefined2 *)(uint3)uVar1);
      *(undefined2 *)(uint3)(sVar2 + 0xe) = uVar5;
    }
    else {
      *(undefined2 *)(uint3)(sVar2 + 0xc) = _DAT_001b0a;
      uVar5 = FUN_09904a(_DAT_001b08,*(undefined2 *)(uint3)uVar1);
      *(undefined2 *)(uint3)(sVar2 + 0xe) = uVar5;
    }
  }
  uVar1 = DAT_00fdae;
  if ((uVar1 & 1) == 0) {
    FUN_0c39dc(sVar2);
  }
  else {
    FUN_0c3360(sVar2);
  }
  uVar1 = sVar2 + 0x3e;
  if (*(char *)(uint3)uVar1 == '\x01') {
    FUN_0c542c();
    FUN_0c53d2();
    FUN_0c3a08(sVar2);
  }
  uVar3 = DAT_00fdb2;
  uVar4 = DAT_00fdb6;
  DAT_00fdb6 = uVar4 & 0xffbf | ((uVar3 & 0x200) >> 9) << 6;
  if (*(char *)(uint3)uVar1 != '\0') {
    *(char *)(uint3)uVar1 = *(char *)(uint3)uVar1 + -1;
  }
  *(undefined2 *)(uint3)(sVar2 + 4) = *(undefined2 *)(uint3)(sVar2 + 0x46);
  *(undefined2 *)(uint3)(sVar2 + 8) = *(undefined2 *)(uint3)(sVar2 + 0x48);
  *(undefined2 *)(uint3)(sVar2 + 10) = *(undefined2 *)(uint3)(sVar2 + 0x4a);
  return;
}


/* ---- disassembly ----
0c31be  mov [-r0],r9
0c31c0  mov [-r0],r6
0c31c2  mov r9,0xd008
0c31c6  jb 0xfdb2.0x8,0x0c31d2
0c31ca  jnb 0xfdae.0x0,0x0c31d2
0c31ce  bset 0xfdae.0x7
0c31d0  jmpr cc_UC,0x0c31d4
0c31d2  LAB_0c31d2: bclr 0xfdae.0x7
0c31d4  LAB_0c31d4: jnb 0xfdae.0x7,0x0c31e8
0c31d8  jb 0xfdb2.0x9,0x0c31e8
0c31dc  movb RL4,#0x0
0c31de  bmov r4.0x0,0xfdb6.0x6
0c31e2  cmpb RL4,#0x1
0c31e4  jmpr cc_NE,0x0c31e8
0c31e6  bclr 0xfdae.0x7
0c31e8  LAB_0c31e8: mov r6,r9
0c31ea  add r6,#0x1c
0c31ee  mov r4,[r6]
0c31f0  cmp r4,#0x0
0c31f2  jmpr cc_NE,0x0c321c
0c31f4  jnb 0xfdae.0x7,0x0c320a
0c31f8  mov r4,0x1b0a
0c31fc  mov [r9+#0xc],r4
0c3200  mov r4,0x1b08
0c3204  mov [r9+#0xe],r4
0c3208  jmpr cc_UC,0x0c3288
0c320a  LAB_0c320a: mov r4,0x1b10
0c320e  mov [r9+#0xc],r4
0c3212  mov r4,0x1b0c
0c3216  mov [r9+#0xe],r4
0c321a  jmpr cc_UC,0x0c3288
0c321c  LAB_0c321c: mov r4,[r6]
0c321e  cmp r4,#0x0
0c3220  jmpr cc_SLE,0x0c3256
0c3222  jnb 0xfdae.0x7,0x0c323e
0c3226  mov r4,0x1b0a
0c322a  mov [r9+#0xc],r4
0c322e  mov r12,0x1b08
0c3232  mov r13,[r6]
0c3234  calls 0x09904a
0c3238  mov [r9+#0xe],r4
0c323c  jmpr cc_UC,0x0c3288
0c323e  LAB_0c323e: mov r4,0x1b10
0c3242  mov [r9+#0xc],r4
0c3246  mov r12,0x1b0c
0c324a  mov r13,[r6]
0c324c  calls 0x09904a
0c3250  mov [r9+#0xe],r4
0c3254  jmpr cc_UC,0x0c3288
0c3256  LAB_0c3256: jnb 0xfdae.0x7,0x0c3272
0c325a  mov r12,0x1b0a
0c325e  mov r13,[r6]
0c3260  calls 0x09904a
0c3264  mov [r9+#0xc],r4
0c3268  mov r4,0x1b08
0c326c  mov [r9+#0xe],r4
0c3270  jmpr cc_UC,0x0c3288
0c3272  LAB_0c3272: mov r12,0x1b10
0c3276  mov r13,[r6]
0c3278  calls 0x09904a
0c327c  mov [r9+#0xc],r4
0c3280  mov r4,0x1b0c
0c3284  mov [r9+#0xe],r4
0c3288  LAB_0c3288: jnb 0xfdae.0x0,0x0c3294
0c328c  mov r12,r9
0c328e  calls 0x0c3360
0c3292  jmpr cc_UC,0x0c329a
0c3294  LAB_0c3294: mov r12,r9
0c3296  calla cc_UC,0x0c39dc
0c329a  LAB_0c329a: mov r6,r9
0c329c  add r6,#0x3e
0c32a0  movb RL4,[r6]
0c32a2  cmpb RL4,#0x1
0c32a4  jmpr cc_NE,0x0c32b4
0c32a6  calls 0x0c542c
0c32aa  calls 0x0c53d2
0c32ae  mov r12,r9
0c32b0  calls 0x0c3a08
0c32b4  LAB_0c32b4: bmov 0xfdb6.0x6,0xfdb2.0x9
0c32b8  movb RL4,[r6]
0c32ba  cmpb RL4,#0x0
0c32bc  jmpr cc_EQ,0x0c32c4
0c32be  movb RL4,[r6]
0c32c0  subb RL4,#0x1
0c32c2  movb [r6],RL4
0c32c4  LAB_0c32c4: mov r4,[r9+#0x46]
0c32c8  mov [r9+#0x4],r4
0c32cc  mov r4,[r9+#0x48]
0c32d0  mov [r9+#0x8],r4
0c32d4  mov r4,[r9+#0x4a]
0c32d8  mov [r9+#0xa],r4
0c32dc  mov r6,[r0+]
0c32de  mov r9,[r0+]
0c32e0  rets
*/
