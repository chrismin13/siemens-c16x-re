// FUN_0c4e74 @ 0c4e74  (202 bytes)

void FUN_0c4e74(void)

{
  short sVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined1 uVar4;
  ushort uVar5;
  short sVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  
  sVar1 = DAT_00d008;
  uVar5 = DAT_00fd4a;
  if (((((uVar5 & 0x20) == 0) && (uVar5 = DAT_00fdae, (uVar5 & 1) != 0)) &&
      (uVar5 = DAT_00fdb0, (uVar5 & 1) != 0)) &&
     ((bVar3 = DAT_00d262._1_1_, DAT_001b28 < bVar3 &&
      (*(byte *)(uint3)(sVar1 + 0x150) < DAT_00188e)))) {
    uVar7 = FUN_0984b2(*(short *)(uint3)(sVar1 + 4) >> 1,*(undefined2 *)(uint3)(sVar1 + 0x14));
    sVar6 = FUN_0984b2(uVar7,*(short *)(uint3)(sVar1 + 0x1c) >> 1);
    if ((*(short *)(uint3)(sVar1 + 0xc) >> 1 < sVar6) &&
       (sVar6 < *(short *)(uint3)(sVar1 + 0xe) >> 1)) {
      uVar5 = DAT_00fdb4;
      if ((uVar5 & 0x2000) == 0) {
        uVar5 = DAT_00fdb2;
        if ((uVar5 & 8) == 0) {
          *(undefined2 *)(uint3)(sVar1 + 100) = 0;
          uVar5 = DAT_00fdb2;
          DAT_00fdb2 = uVar5 | 8;
        }
        else {
          FUN_0c5128(sVar1);
        }
      }
      else {
        uVar5 = DAT_00fdb2;
        DAT_00fdb2 = uVar5 | 4;
        FUN_0c53c4(sVar1);
      }
    }
    else {
      uVar5 = DAT_00fdb2;
      DAT_00fdb2 = uVar5 & 0xfffb;
      FUN_0c53c4(sVar1);
    }
  }
  else {
    uVar5 = DAT_00fdb2;
    DAT_00fdb2 = uVar5 & 0xfffb;
    uVar5 = DAT_00fdb2;
    DAT_00fdb2 = uVar5 & 0xfffe;
    FUN_0c53c4(sVar1);
  }
  sVar6 = *(short *)(uint3)(sVar1 + 0x6e);
  uVar4 = DAT_00e2c0;
  uVar2 = DAT_00d046._1_1_;
  uVar7 = FUN_097e3e(0x7364,uVar4,uVar2);
  uVar8 = FUN_0984b2(*(undefined2 *)(uint3)(sVar1 + 0x6a),sVar6 >> 2);
  uVar7 = FUN_098b66(uVar8,uVar7,0x4000);
  *(undefined2 *)(uint3)(sVar1 + 0x5e) = uVar7;
  return;
}


/* ---- disassembly ----
0c4e74  mov [-r0],r9
0c4e76  mov [-r0],r8
0c4e78  mov r9,0xd008
0c4e7c  jb 0xfd4a.0x5,0x0c4efc
0c4e80  jnb 0xfdae.0x0,0x0c4efc
0c4e84  jnb 0xfdb0.0x0,0x0c4efc
0c4e88  movb RL4,0xd263
0c4e8c  cmpb RL4,0x1b28
0c4e90  jmpr cc_ULE,0x0c4efc
0c4e92  movb RL5,[r9+#0x150]
0c4e96  cmpb RL5,0x188e
0c4e9a  jmpr cc_NC,0x0c4efc
0c4e9c  mov r12,[r9+#0x4]
0c4ea0  ashr r12,#0x1
0c4ea2  mov r13,[r9+#0x14]
0c4ea6  calls 0x0984b2
0c4eaa  mov r8,r4
0c4eac  mov r12,r8
0c4eae  mov r13,[r9+#0x1c]
0c4eb2  ashr r13,#0x1
0c4eb4  calls 0x0984b2
0c4eb8  mov r8,r4
0c4eba  mov r4,[r9+#0xc]
0c4ebe  ashr r4,#0x1
0c4ec0  cmp r8,r4
0c4ec2  jmpr cc_SLE,0x0c4ef2
0c4ec4  mov r4,[r9+#0xe]
0c4ec8  ashr r4,#0x1
0c4eca  cmp r8,r4
0c4ecc  jmpr cc_SGE,0x0c4ef2
0c4ece  jb 0xfdb4.0xd,0x0c4ee8
0c4ed2  jb 0xfdb2.0x3,0x0c4ee0
0c4ed6  mov r4,#0x0
0c4ed8  mov [r9+#0x64],r4
0c4edc  bset 0xfdb2.0x3
0c4ede  jmpr cc_UC,0x0c4f06
0c4ee0  LAB_0c4ee0: mov r12,r9
0c4ee2  calla cc_UC,0x0c5128
0c4ee6  jmpr cc_UC,0x0c4f06
0c4ee8  LAB_0c4ee8: bset 0xfdb2.0x2
0c4eea  mov r12,r9
0c4eec  calla cc_UC,0x0c53c4
0c4ef0  jmpr cc_UC,0x0c4f06
0c4ef2  LAB_0c4ef2: bclr 0xfdb2.0x2
0c4ef4  mov r12,r9
0c4ef6  calla cc_UC,0x0c53c4
0c4efa  jmpr cc_UC,0x0c4f06
0c4efc  LAB_0c4efc: bclr 0xfdb2.0x2
0c4efe  bclr 0xfdb2.0x0
0c4f00  mov r12,r9
0c4f02  calla cc_UC,0x0c53c4
0c4f06  LAB_0c4f06: mov r8,[r9+#0x6e]
0c4f0a  ashr r8,#0x2
0c4f0c  mov r12,#0x7364
0c4f10  movbz r13,0xe2c0
0c4f14  movbz r14,0xd047
0c4f18  calls 0x097e3e
0c4f1c  mov [-r0],r4
0c4f1e  mov r12,[r9+#0x6a]
0c4f22  mov r13,r8
0c4f24  calls 0x0984b2
0c4f28  mov r12,r4
0c4f2a  mov r14,#0x4000
0c4f2e  mov r13,[r0+]
0c4f30  calls 0x098b66
0c4f34  mov [r9+#0x5e],r4
0c4f38  mov r8,[r0+]
0c4f3a  mov r9,[r0+]
0c4f3c  rets
*/
