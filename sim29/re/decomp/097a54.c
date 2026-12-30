// lib_map2d_u8_x8y16 @ 097a54  (296 bytes)

/* 2D map via DPP1 descriptor R12 {data,x,y}: u8 data, u8 x (RL13), u16 y (R14); bilinear rounded */

ushort lib_map2d_u8_x8y16(ushort param_1,ushort param_2,ushort param_3)

{
  short sVar1;
  ushort uVar2;
  byte *pbVar3;
  byte *pbVar4;
  short sVar5;
  ushort *puVar6;
  ushort *puVar7;
  uint uVar8;
  int iVar9;
  byte *pbVar10;
  byte *pbVar11;
  ushort *puVar12;
  ushort *puVar13;
  byte bVar14;
  undefined1 uVar17;
  ushort uVar15;
  ushort uVar16;
  ushort uVar18;
  ushort uVar19;
  ushort uVar20;
  
  uVar20 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000);
  uVar19 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0xf0000);
  uVar2 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
  DPP0 = *(undefined2 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000);
  pbVar3 = (byte *)(*(byte *)((uint3)(uVar20 & 0x3fff) + 0xf0000) + uVar20);
  pbVar4 = (byte *)(uVar20 + 1);
  bVar14 = (byte)param_2;
  pbVar11 = pbVar3;
  if ((bVar14 < *pbVar3) && (pbVar11 = pbVar4, bVar14 != *pbVar4 && *pbVar4 <= bVar14)) {
    do {
      pbVar10 = pbVar3;
      pbVar11 = pbVar10 + -1;
      pbVar3 = pbVar11;
    } while (bVar14 < *pbVar11);
    if (bVar14 == *pbVar11) goto LAB_097aa4;
    param_2 = (ushort)(byte)(*(char *)((uint3)((ushort)pbVar10 & 0x3fff) + 0xf0000) - *pbVar11);
    uVar20 = (ushort)(((uint)(byte)(bVar14 - *pbVar11) << 0x10) / (uint)param_2);
  }
  else {
LAB_097aa4:
    uVar20 = 0;
  }
  DPP0 = *(undefined2 *)((uint3)(param_1 + 10 & 0x3fff) + 0xf0000);
  sVar1 = *(short *)((uint3)(uVar19 & 0x3fff) + 0xf0000);
  sVar5 = *(short *)((uint3)(param_1 & 0x3fff) + 0xf0000) + ((short)pbVar11 - (short)pbVar4) * sVar1
  ;
  puVar6 = (ushort *)(sVar1 * 2 + uVar19);
  puVar7 = (ushort *)(uVar19 + 2);
  uVar17 = (undefined1)(param_2 >> 8);
  puVar13 = puVar6;
  if ((param_3 < *puVar6) && (puVar13 = puVar7, param_3 != *puVar7 && *puVar7 <= param_3)) {
    do {
      puVar12 = puVar6;
      puVar6 = puVar12 + -1;
    } while (param_3 < *puVar6);
    puVar13 = puVar6;
    if (param_3 != *puVar6) {
      uVar8 = ((uint)(param_3 - *puVar6) << 0x10) /
              (uint)(*(short *)((uint3)((ushort)puVar12 & 0x3fff) + 0xf0000) - *puVar6);
      DPP0 = 0x3c;
      uVar19 = ((ushort)((short)puVar6 - (short)puVar7) >> 1) + sVar5;
      uVar15 = CONCAT11(uVar17,*(undefined1 *)((uint3)uVar19 + (uint3)uVar2 * 0x4000));
      uVar16 = (ushort)*(byte *)((uint3)(uVar19 + 1) + (uint3)uVar2 * 0x4000);
      uVar18 = uVar16 - uVar15;
      if (uVar16 < uVar15) {
        uVar18 = -uVar18;
        iVar9 = (uint)uVar18 * (uVar8 & 0xffff);
        uVar16 = (ushort)iVar9;
        uVar16 = (uVar15 - (short)((uint)iVar9 >> 0x10)) - (ushort)CARRY2(uVar16,uVar16);
      }
      else {
        iVar9 = (uint)uVar18 * (uVar8 & 0xffff);
        uVar16 = (ushort)((uint)(iVar9 + CONCAT22(uVar15,(short)iVar9)) >> 0x10);
      }
      if (uVar20 == 0) {
        return uVar16;
      }
      uVar18 = CONCAT11((char)(uVar18 >> 8),
                        *(undefined1 *)((uint3)(uVar19 + sVar1) + (uint3)uVar2 * 0x4000));
      uVar2 = (ushort)*(byte *)((uint3)(uVar19 + sVar1 + 1) + (uint3)uVar2 * 0x4000);
      uVar19 = uVar2 - uVar18;
      if (uVar2 < uVar18) {
        iVar9 = (uint)-uVar19 * (uVar8 & 0xffff);
        uVar19 = (ushort)iVar9;
        uVar19 = (uVar18 - (short)((uint)iVar9 >> 0x10)) - (ushort)CARRY2(uVar19,uVar19);
      }
      else {
        iVar9 = (uint)uVar19 * (uVar8 & 0xffff);
        uVar19 = (ushort)((uint)(iVar9 + CONCAT22(uVar18,(short)iVar9)) >> 0x10);
      }
      goto LAB_097b58;
    }
  }
  DPP0 = 0x3c;
  uVar19 = ((ushort)((short)puVar13 - (short)puVar7) >> 1) + sVar5;
  if (uVar20 == 0) {
    return CONCAT11(uVar17,*(undefined1 *)((uint3)uVar19 + (uint3)uVar2 * 0x4000));
  }
  uVar16 = CONCAT11(uVar17,*(undefined1 *)((uint3)uVar19 + (uint3)uVar2 * 0x4000));
  uVar19 = (ushort)*(byte *)((uint3)(sVar1 + uVar19) + (uint3)uVar2 * 0x4000);
LAB_097b58:
  if (uVar16 <= uVar19) {
    iVar9 = (uint)(uVar19 - uVar16) * (uint)uVar20;
    return (ushort)((uint)(iVar9 + CONCAT22(uVar16,(short)iVar9)) >> 0x10);
  }
  iVar9 = (uint)-(uVar19 - uVar16) * (uint)uVar20;
  uVar20 = (ushort)iVar9;
  return (uVar16 - (short)((uint)iVar9 >> 0x10)) - (ushort)CARRY2(uVar20,uVar20);
}


/* ---- disassembly ----
097a54  mov r10,[r12]
097a56  mov r2,[r12+#0x4]
097a5a  mov r3,[r12+#0x8]
097a5e  mov r5,[r12+#0x6]
097a62  mov r11,[r12+#0xa]
097a66  mov r12,[r12+#0x2]
097a6a  mov 0xfe00,r5
097a6e  mov r4,r13
097a70  movb RL1,[r2]
097a72  movbz r1,RL1
097a74  add r1,r2
097a76  add r2,#0x1
097a78  cmpb RL4,[r1]
097a7a  jmpr cc_NC,0x097aa4
097a7c  cmpb RL4,[r2]
097a7e  jmpr cc_ULE,0x097aa2
097a80  LAB_097a80: sub r1,#0x1
097a82  cmpb RL4,[r1]
097a84  jmpr cc_C,0x097a80
097a86  jmpr cc_EQ,0x097aa4
097a88  subb RL4,[r1]
097a8a  movbz 0xfe0c,RL4
097a8e  mov 0xfe0e,#0x0
097a92  movb RL4,[r1+#0x1]
097a96  subb RL4,[r1]
097a98  movbz r4,RL4
097a9a  divlu r4
097a9c  mov r13,0xfe0e
097aa0  jmpr cc_UC,0x097aa6
097aa2  LAB_097aa2: mov r1,r2
097aa4  LAB_097aa4: xor r13,r13
097aa6  LAB_097aa6: mov 0xfe00,r11
097aaa  sub r1,r2
097aac  mov r15,[r3]
097aae  mulu r1,r15
097ab0  add r10,0xfe0e
097ab4  mov r1,r15
097ab6  add r1,r1
097ab8  add r1,r3
097aba  add r3,#0x2
097abc  cmp r14,[r1]
097abe  jmpr cc_NC,0x097b40
097ac0  cmp r14,[r3]
097ac2  jmpr cc_ULE,0x097b3e
097ac4  LAB_097ac4: sub r1,#0x2
097ac6  cmp r14,[r1]
097ac8  jmpr cc_C,0x097ac4
097aca  jmpr cc_EQ,0x097b40
097acc  sub r14,[r1]
097ace  mov 0xfe0c,r14
097ad2  mov 0xfe0e,#0x0
097ad6  mov r5,[r1+#0x2]
097ada  sub r5,[r1]
097adc  divlu r5
097ade  mov r14,0xfe0e
097ae2  mov 0xfe00,#0x3c
097ae6  sub r1,r3
097ae8  shr r1,#0x1
097aea  add r1,r10
097aec  extp r12, #0x3
097aee  movb RL4,[r1]
097af0  movb RL5,[r1+#0x1]
097af4  movbz r5,RL5
097af6  sub r5,r4
097af8  jmpr cc_NC,0x097b08
097afa  neg r5
097afc  mulu r5,r14
097afe  add 0xfe0e,0xfe0e
097b02  subc r4,0xfe0c
097b06  jmpr cc_UC,0x097b12
097b08  LAB_097b08: mulu r5,r14
097b0a  add 0xfe0e,0xfe0e
097b0e  addc r4,0xfe0c
097b12  LAB_097b12: or r13,r13
097b14  jmpr cc_EQ,0x097b74
097b16  add r1,r15
097b18  extp r12, #0x2
097b1a  movb RL5,[r1+]
097b1c  movb RL2,[r1]
097b1e  movbz r2,RL2
097b20  sub r2,r5
097b22  jmpr cc_NC,0x097b32
097b24  neg r2
097b26  mulu r2,r14
097b28  add 0xfe0e,0xfe0e
097b2c  subc r5,0xfe0c
097b30  jmpr cc_UC,0x097b58
097b32  LAB_097b32: mulu r2,r14
097b34  add 0xfe0e,0xfe0e
097b38  addc r5,0xfe0c
097b3c  jmpr cc_UC,0x097b58
097b3e  LAB_097b3e: mov r1,r3
097b40  LAB_097b40: mov 0xfe00,#0x3c
097b44  sub r1,r3
097b46  shr r1,#0x1
097b48  add r1,r10
097b4a  or r13,r13
097b4c  jmpr cc_EQ,0x097b76
097b4e  add r15,r1
097b50  extp r12, #0x2
097b52  movb RL4,[r1]
097b54  movb RL5,[r15]
097b56  movbz r5,RL5
097b58  LAB_097b58: sub r5,r4
097b5a  jmpr cc_NC,0x097b6a
097b5c  neg r5
097b5e  mulu r5,r13
097b60  add 0xfe0e,0xfe0e
097b64  subc r4,0xfe0c
097b68  rets
097b6a  LAB_097b6a: mulu r5,r13
097b6c  add 0xfe0e,0xfe0e
097b70  addc r4,0xfe0c
097b74  LAB_097b74: rets
097b76  LAB_097b76: extp r12, #0x1
097b78  movb RL4,[r1]
097b7a  rets
*/
