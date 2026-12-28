// lib_map2d_u8_x8y16 @ 0a37e4  (298 bytes)

/* 2D map: byte data, byte x axis (RL13), word y axis (R14); bilinear */

ushort lib_map2d_u8_x8y16(ushort param_1,byte param_2,ushort param_3)

{
  short sVar1;
  ushort uVar2;
  byte bVar3;
  byte *pbVar4;
  byte *pbVar5;
  short sVar6;
  ushort *puVar7;
  ushort *puVar8;
  uint uVar9;
  int iVar10;
  byte *pbVar11;
  byte *pbVar12;
  ushort *puVar13;
  ushort *puVar14;
  ushort uVar15;
  ushort uVar16;
  ushort uVar17;
  ushort uVar18;
  ushort uVar19;
  
  uVar19 = *(ushort *)((uint3)(param_1 + 4 & 0x3fff) + 0x70000);
  uVar18 = *(ushort *)((uint3)(param_1 + 8 & 0x3fff) + 0x70000);
  uVar2 = *(ushort *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  pbVar4 = (byte *)(*(byte *)((uint3)(uVar19 & 0x3fff) + 0x70000) + uVar19);
  pbVar5 = (byte *)(uVar19 + 1);
  pbVar12 = pbVar4;
  if ((param_2 < *pbVar4) && (pbVar12 = pbVar5, param_2 != *pbVar5 && *pbVar5 <= param_2)) {
    do {
      pbVar11 = pbVar4;
      pbVar12 = pbVar11 + -1;
      pbVar4 = pbVar12;
    } while (param_2 < *pbVar12);
    if (param_2 == *pbVar12) goto LAB_0a3836;
    uVar19 = (ushort)(((uint)(byte)(param_2 - *pbVar12) << 0x10) /
                     (uint)(byte)(*(char *)((uint3)((ushort)pbVar11 & 0x3fff) + 0x70000) - *pbVar12)
                     );
  }
  else {
LAB_0a3836:
    uVar19 = 0;
  }
  sVar1 = *(short *)((uint3)(uVar18 & 0x3fff) + 0x70000);
  sVar6 = *(short *)((uint3)(param_1 & 0x3fff) + 0x70000) + ((short)pbVar12 - (short)pbVar5) * sVar1
  ;
  puVar7 = (ushort *)(sVar1 * 2 + uVar18);
  puVar8 = (ushort *)(uVar18 + 2);
  puVar14 = puVar7;
  if ((param_3 < *puVar7) && (puVar14 = puVar8, param_3 != *puVar8 && *puVar8 <= param_3)) {
    do {
      puVar13 = puVar7;
      puVar7 = puVar13 + -1;
    } while (param_3 < *puVar7);
    puVar14 = puVar7;
    if (param_3 != *puVar7) {
      uVar9 = ((uint)(param_3 - *puVar7) << 0x10) /
              (uint)(*(short *)((uint3)((ushort)puVar13 & 0x3fff) + 0x70000) - *puVar7);
      uVar18 = ((ushort)((short)puVar7 - (short)puVar8) >> 1) + sVar6;
      bVar3 = *(byte *)((uint3)uVar18 + (uint3)uVar2 * 0x4000);
      uVar15 = (ushort)bVar3;
      uVar16 = (ushort)*(byte *)((uint3)(uVar18 + 1) + (uint3)uVar2 * 0x4000);
      uVar17 = uVar16 - uVar15;
      if (uVar16 < uVar15) {
        uVar17 = -uVar17;
        iVar10 = (uint)uVar17 * (uVar9 & 0xffff);
        uVar16 = (ushort)iVar10;
        uVar16 = (uVar15 - (short)((uint)iVar10 >> 0x10)) - (ushort)CARRY2(uVar16,uVar16);
      }
      else {
        iVar10 = (uint)uVar17 * (uVar9 & 0xffff);
        uVar16 = (ushort)(iVar10 + (uint)CONCAT12(bVar3,(short)iVar10) >> 0x10);
      }
      if (uVar19 == 0) {
        DPP0 = 0x1c;
        return uVar16;
      }
      uVar17 = CONCAT11((char)(uVar17 >> 8),
                        *(undefined1 *)((uint3)(uVar18 + sVar1) + (uint3)uVar2 * 0x4000));
      uVar2 = (ushort)*(byte *)((uint3)(uVar18 + sVar1 + 1) + (uint3)uVar2 * 0x4000);
      uVar18 = uVar2 - uVar17;
      if (uVar2 < uVar17) {
        iVar10 = (uint)-uVar18 * (uVar9 & 0xffff);
        uVar18 = (ushort)iVar10;
        uVar18 = (uVar17 - (short)((uint)iVar10 >> 0x10)) - (ushort)CARRY2(uVar18,uVar18);
      }
      else {
        iVar10 = (uint)uVar18 * (uVar9 & 0xffff);
        uVar18 = (ushort)((uint)(iVar10 + CONCAT22(uVar17,(short)iVar10)) >> 0x10);
      }
      goto LAB_0a38ea;
    }
  }
  DPP0 = 0x1c;
  uVar18 = ((ushort)((short)puVar14 - (short)puVar8) >> 1) + sVar6;
  if (uVar19 == 0) {
    return (ushort)*(byte *)((uint3)uVar18 + (uint3)uVar2 * 0x4000);
  }
  uVar16 = (ushort)*(byte *)((uint3)uVar18 + (uint3)uVar2 * 0x4000);
  uVar18 = (ushort)*(byte *)((uint3)(sVar1 + uVar18) + (uint3)uVar2 * 0x4000);
LAB_0a38ea:
  DPP0 = 0x1c;
  if (uVar16 <= uVar18) {
    iVar10 = (uint)(uVar18 - uVar16) * (uint)uVar19;
    DPP0 = 0x1c;
    return (ushort)((uint)(iVar10 + CONCAT22(uVar16,(short)iVar10)) >> 0x10);
  }
  iVar10 = (uint)-(uVar18 - uVar16) * (uint)uVar19;
  uVar19 = (ushort)iVar10;
  return (uVar16 - (short)((uint)iVar10 >> 0x10)) - (ushort)CARRY2(uVar19,uVar19);
}


/* ---- disassembly ----
0a37e4  mov r10,[r12]
0a37e6  mov r2,[r12+#0x4]
0a37ea  mov r3,[r12+#0x8]
0a37ee  mov r5,[r12+#0x6]
0a37f2  mov r11,[r12+#0xa]
0a37f6  mov r12,[r12+#0x2]
0a37fa  mov 0xfe00,r5
0a37fe  mov r4,r13
0a3800  movbz r4,RL4
0a3802  movb RL1,[r2]
0a3804  movbz r1,RL1
0a3806  add r1,r2
0a3808  add r2,#0x1
0a380a  cmpb RL4,[r1]
0a380c  jmpr cc_NC,0x0a3836
0a380e  cmpb RL4,[r2]
0a3810  jmpr cc_ULE,0x0a3834
0a3812  LAB_0a3812: sub r1,#0x1
0a3814  cmpb RL4,[r1]
0a3816  jmpr cc_C,0x0a3812
0a3818  jmpr cc_EQ,0x0a3836
0a381a  subb RL4,[r1]
0a381c  movbz 0xfe0c,RL4
0a3820  mov 0xfe0e,#0x0
0a3824  movb RL4,[r1+#0x1]
0a3828  subb RL4,[r1]
0a382a  movbz r4,RL4
0a382c  divlu r4
0a382e  mov r13,0xfe0e
0a3832  jmpr cc_UC,0x0a3838
0a3834  LAB_0a3834: mov r1,r2
0a3836  LAB_0a3836: xor r13,r13
0a3838  LAB_0a3838: mov 0xfe00,r11
0a383c  sub r1,r2
0a383e  mov r15,[r3]
0a3840  mulu r1,r15
0a3842  add r10,0xfe0e
0a3846  mov r1,r15
0a3848  add r1,r1
0a384a  add r1,r3
0a384c  add r3,#0x2
0a384e  cmp r14,[r1]
0a3850  jmpr cc_NC,0x0a38d2
0a3852  cmp r14,[r3]
0a3854  jmpr cc_ULE,0x0a38d0
0a3856  LAB_0a3856: sub r1,#0x2
0a3858  cmp r14,[r1]
0a385a  jmpr cc_C,0x0a3856
0a385c  jmpr cc_EQ,0x0a38d2
0a385e  sub r14,[r1]
0a3860  mov 0xfe0c,r14
0a3864  mov 0xfe0e,#0x0
0a3868  mov r5,[r1+#0x2]
0a386c  sub r5,[r1]
0a386e  divlu r5
0a3870  mov r14,0xfe0e
0a3874  mov 0xfe00,#0x1c
0a3878  sub r1,r3
0a387a  shr r1,#0x1
0a387c  add r1,r10
0a387e  extp r12, #0x3
0a3880  movb RL4,[r1]
0a3882  movb RL5,[r1+#0x1]
0a3886  movbz r5,RL5
0a3888  sub r5,r4
0a388a  jmpr cc_NC,0x0a389a
0a388c  neg r5
0a388e  mulu r5,r14
0a3890  add 0xfe0e,0xfe0e
0a3894  subc r4,0xfe0c
0a3898  jmpr cc_UC,0x0a38a4
0a389a  LAB_0a389a: mulu r5,r14
0a389c  add 0xfe0e,0xfe0e
0a38a0  addc r4,0xfe0c
0a38a4  LAB_0a38a4: or r13,r13
0a38a6  jmpr cc_EQ,0x0a3906
0a38a8  add r1,r15
0a38aa  extp r12, #0x2
0a38ac  movb RL5,[r1+]
0a38ae  movb RL2,[r1]
0a38b0  movbz r2,RL2
0a38b2  sub r2,r5
0a38b4  jmpr cc_NC,0x0a38c4
0a38b6  neg r2
0a38b8  mulu r2,r14
0a38ba  add 0xfe0e,0xfe0e
0a38be  subc r5,0xfe0c
0a38c2  jmpr cc_UC,0x0a38ea
0a38c4  LAB_0a38c4: mulu r2,r14
0a38c6  add 0xfe0e,0xfe0e
0a38ca  addc r5,0xfe0c
0a38ce  jmpr cc_UC,0x0a38ea
0a38d0  LAB_0a38d0: mov r1,r3
0a38d2  LAB_0a38d2: mov 0xfe00,#0x1c
0a38d6  sub r1,r3
0a38d8  shr r1,#0x1
0a38da  add r1,r10
0a38dc  or r13,r13
0a38de  jmpr cc_EQ,0x0a3908
0a38e0  add r15,r1
0a38e2  extp r12, #0x2
0a38e4  movb RL4,[r1]
0a38e6  movb RL5,[r15]
0a38e8  movbz r5,RL5
0a38ea  LAB_0a38ea: sub r5,r4
0a38ec  jmpr cc_NC,0x0a38fc
0a38ee  neg r5
0a38f0  mulu r5,r13
0a38f2  add 0xfe0e,0xfe0e
0a38f6  subc r4,0xfe0c
0a38fa  rets
0a38fc  LAB_0a38fc: mulu r5,r13
0a38fe  add 0xfe0e,0xfe0e
0a3902  addc r4,0xfe0c
0a3906  LAB_0a3906: rets
0a3908  LAB_0a3908: extp r12, #0x1
0a390a  movb RL4,[r1]
0a390c  rets
*/
