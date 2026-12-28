// FUN_0dba1a @ 0dba1a  (292 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ushort FUN_0dba1a(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  char cVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar6 = 0;
  sVar1 = DAT_00d008;
  uVar5 = DAT_00fdae;
  if ((uVar5 & 1) == 0) {
    *(undefined1 *)(uint3)(sVar1 + 0x31) = 0;
  }
  else {
    cVar4 = DAT_00e39d;
    if ((*(char *)(uint3)(sVar1 + 0x2f) != cVar4) &&
       (uVar5 = sVar1 + 0x31, *(char *)(uint3)uVar5 != -1)) {
      *(char *)(uint3)uVar5 = *(char *)(uint3)uVar5 + '\x01';
    }
  }
  uVar5 = (ushort)*(byte *)(uint3)(sVar1 + 0x2f);
  DAT_00e39d = *(byte *)(uint3)(sVar1 + 0x2f);
  uVar2 = DAT_00fd8a;
  if (((((uVar2 & 0x100) == 0) && (uVar2 = DAT_00fd4a, (uVar2 & 8) == 0)) &&
      (uVar5 = DAT_00d03a, uVar5 == 4)) &&
     ((uVar5 = (ushort)*(byte *)(uint3)(sVar1 + 0x31), DAT_001b20 < *(byte *)(uint3)(sVar1 + 0x31)
      && (uVar2 = DAT_00fdb2, (uVar2 & 0x2000) != 0)))) {
    uVar5 = *(ushort *)(uint3)(sVar1 + 4U);
    if (((*(short *)(uint3)(sVar1 + 0xc) < (short)uVar5) &&
        ((uVar5 = *(ushort *)(uint3)(sVar1 + 4U), (short)uVar5 < *(short *)(uint3)(sVar1 + 0xe) &&
         (uVar5 = (ushort)*(byte *)(uint3)(sVar1 + 0x87),
         *(byte *)(uint3)(sVar1 + 0x87) < DAT_001f0f)))) &&
       (uVar5 = (ushort)*(byte *)(uint3)(sVar1 + 0x86), *(byte *)(uint3)(sVar1 + 0x86) < DAT_001f0f)
       ) {
      uVar5 = FUN_09909e(*(undefined2 *)(uint3)(sVar1 + 0x90),*(undefined2 *)(uint3)(sVar1 + 0x92));
      if (uVar5 < _DAT_002190) {
        uVar6 = 0x18;
      }
      else {
        uVar6 = 0x10;
      }
    }
  }
  uVar2 = DAT_00fd4a;
  if ((uVar2 & 8) == 0) {
    *(ushort *)(uint3)_DAT_0065f6 = *(ushort *)(uint3)_DAT_0065f6 & 0xffef | (uVar6 >> 4) << 4;
    if (uVar6 >> 4 == 0) {
      uVar5 = *(ushort *)(uint3)_DAT_0065f6 >> 8 & 1;
    }
    else {
      if (((*(ushort *)(uint3)_DAT_0065f6 & 0x200) == 0) || ((uVar6 & 0xf) != 0)) {
        FUN_0ae28c(0x49,uVar6,DAT_001757,DAT_0017ad,1);
        uVar5 = PSW;
        cVar4 = (char)((uVar5 & 0x40) >> 6);
      }
      else {
        cVar4 = '\0';
      }
      uVar5 = (ushort)cVar4;
    }
    uVar3 = PSW;
    uVar6 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
    uVar3 = DAT_00fdf8;
    uVar2 = PSW;
    uVar6 = DAT_00fdf8;
    DAT_00fdf8 = uVar6 & 0xff7f | ((uVar2 & 0x40) >> 6) << 7;
  }
  return uVar5;
}


/* ---- disassembly ----
0dba1a  mov [-r0],r9
0dba1c  mov [-r0],r8
0dba1e  mov [-r0],r6
0dba20  mov r8,#0x0
0dba22  mov r9,0xd008
0dba26  jnb 0xfdae.0x0,0x0dba4a
0dba2a  movb RL4,[r9+#0x2f]
0dba2e  cmpb RL4,0xe39d
0dba32  jmpr cc_EQ,0x0dba50
0dba34  mov r6,r9
0dba36  add r6,#0x31
0dba3a  movb RL4,[r6]
0dba3c  cmpb RL4,#0xff
0dba40  jmpr cc_NC,0x0dba50
0dba42  movb RL4,[r6]
0dba44  addb RL4,#0x1
0dba46  movb [r6],RL4
0dba48  jmpr cc_UC,0x0dba50
0dba4a  LAB_0dba4a: movb RL4,#0x0
0dba4c  movb [r9+#0x31],RL4
0dba50  LAB_0dba50: movb RL4,[r9+#0x2f]
0dba54  movb 0xe39d,RL4
0dba58  jb 0xfd8a.0x8,0x0dbabe
0dba5c  jb 0xfd4a.0x3,0x0dbabe
0dba60  mov r4,0xd03a
0dba64  cmp r4,#0x4
0dba66  jmpr cc_NE,0x0dbabe
0dba68  movb RL4,[r9+#0x31]
0dba6c  cmpb RL4,0x1b20
0dba70  jmpr cc_ULE,0x0dbabe
0dba72  jnb 0xfdb2.0xd,0x0dbabe
0dba76  mov r6,r9
0dba78  add r6,#0x4
0dba7a  mov r4,[r6]
0dba7c  mov r5,[r9+#0xc]
0dba80  cmp r4,r5
0dba82  jmpr cc_SLE,0x0dbabe
0dba84  mov r4,[r6]
0dba86  mov r5,[r9+#0xe]
0dba8a  cmp r4,r5
0dba8c  jmpr cc_SGE,0x0dbabe
0dba8e  movb RL4,[r9+#0x87]
0dba92  cmpb RL4,0x1f0f
0dba96  jmpr cc_NC,0x0dbabe
0dba98  movb RL4,[r9+#0x86]
0dba9c  cmpb RL4,0x1f0f
0dbaa0  jmpr cc_NC,0x0dbabe
0dbaa2  mov r12,[r9+#0x90]
0dbaa6  mov r13,[r9+#0x92]
0dbaaa  calls 0x09909e
0dbaae  cmp r4,0x2190
0dbab2  jmpr cc_C,0x0dbaba
0dbab4  mov r8,#0x10
0dbab8  jmpr cc_UC,0x0dbabe
0dbaba  LAB_0dbaba: mov r8,#0x18
0dbabe  LAB_0dbabe: jb 0xfd4a.0x3,0x0dbb36
0dbac2  mov r4,#0x10
0dbac6  and r4,r8
0dbac8  shr r4,#0x4
0dbaca  mov r5,0x65f6
0dbace  and r4,#0x1
0dbad0  shl r4,#0x4
0dbad2  mov r2,[r5]
0dbad4  and r2,#0xffef
0dbad8  or r2,r4
0dbada  shr r4,#0x4
0dbadc  mov [r5],r2
0dbade  cmp r4,#0x0
0dbae0  jmpr cc_EQ,0x0dbb20
0dbae2  jmpr cc_UC,0x0dbae4
0dbae4  LAB_0dbae4: mov r4,0x65f6
0dbae8  mov r5,[r4]
0dbaea  jnb r5.0x9,0x0dbafe
0dbaee  jmpr cc_UC,0x0dbaf0
0dbaf0  LAB_0dbaf0: mov r4,#0xf
0dbaf2  and r4,r8
0dbaf4  cmp r4,#0x0
0dbaf6  jmpr cc_NE,0x0dbafe
0dbaf8  jmpr cc_UC,0x0dbafa
0dbafa  LAB_0dbafa: movb RL4,#0x0
0dbafc  jmpr cc_UC,0x0dbb1c
0dbafe  LAB_0dbafe: mov r4,#0x1
0dbb00  mov [-r0],r4
0dbb02  mov r12,#0x49
0dbb06  mov r13,r8
0dbb08  movbz r14,0x1757
0dbb0c  movbz r15,0x17ad
0dbb10  calls 0x0ae28c
0dbb14  add r0,#0x2
0dbb16  movb RL4,#0x0
0dbb18  bmov r4.0x0,0xff10.0x6
0dbb1c  LAB_0dbb1c: movbs r4,RL4
0dbb1e  jmpr cc_UC,0x0dbb2c
0dbb20  LAB_0dbb20: mov r4,0x65f6
0dbb24  mov r5,[r4]
0dbb26  shr r5,#0x8
0dbb28  and r5,#0x1
0dbb2a  mov r4,r5
0dbb2c  LAB_0dbb2c: cmp r4,#0x0
0dbb2e  bmovn 0xff10.0x6,0xff10.0x3
0dbb32  bmov 0xfdf8.0x7,0xff10.0x6
0dbb36  LAB_0dbb36: mov r6,[r0+]
0dbb38  mov r8,[r0+]
0dbb3a  mov r9,[r0+]
0dbb3c  rets
*/
