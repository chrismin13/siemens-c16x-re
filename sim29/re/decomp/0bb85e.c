// FUN_0bb85e @ 0bb85e  (612 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0bb85e(ushort param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  byte bVar7;
  undefined1 uVar8;
  ushort uVar9;
  undefined2 uVar10;
  
  sVar3 = DAT_00cdac;
  sVar2 = DAT_00cdaa;
  uVar8 = 0;
  sVar1 = DAT_00cb58;
  if (((sVar1 == 2) && (*(char *)(uint3)(sVar3 + 0xe8) == '\0')) &&
     (uVar9 = DAT_00fd42, (uVar9 & 2) == 0)) {
    if (*(char *)(uint3)(sVar3 + 0xe4U) == '\0') {
      *(undefined2 *)(uint3)(sVar2 + 0x16) = 0;
      *(undefined1 *)(uint3)(sVar3 + 0xe4U) = 1;
    }
    uVar6 = FUN_099064(*(undefined1 *)(uint3)*(ushort *)(uint3)param_1,
                       *(undefined1 *)(uint3)*(ushort *)(uint3)(param_1 + 8));
    DAT_00e1a3 = uVar6;
    bVar7 = DAT_00e1a3;
    bVar4 = DAT_00e1a3;
    if (*(byte *)(uint3)(sVar2 + 4) == bVar4 || *(byte *)(uint3)(sVar2 + 4) < bVar7) {
      *(undefined2 *)(uint3)(sVar2 + 0x16) = 0;
    }
    else {
      uVar9 = sVar2 + 0x16;
      if (*(ushort *)(uint3)uVar9 < (ushort)&DAT_001770) {
        *(short *)(uint3)uVar9 = *(short *)(uint3)uVar9 + 1;
      }
    }
    if (*(char *)(uint3)(sVar2 + 0xd) != '\0') {
      bVar7 = DAT_00e1a3;
      bVar4 = DAT_00e1a3;
      if (*(byte *)(uint3)(sVar2 + 4) != bVar4 && bVar7 <= *(byte *)(uint3)(sVar2 + 4)) {
        bVar7 = DAT_00e1a3;
        bVar4 = DAT_00e1a3;
        if (*(byte *)(uint3)(sVar3 + 0x14) != bVar4 && bVar7 <= *(byte *)(uint3)(sVar3 + 0x14))
        goto LAB_0bb9f6;
        bVar7 = DAT_00e1a3;
        bVar4 = DAT_00e1a3;
        if (*(byte *)(uint3)(sVar2 + 4) == bVar4 || *(byte *)(uint3)(sVar2 + 4) < bVar7)
        goto LAB_0bb9f6;
        uVar6 = DAT_00e2c0;
        uVar5 = DAT_00e2d4;
        uVar9 = FUN_097e3e(0x6f50,uVar6,uVar5);
        if (*(ushort *)(uint3)(sVar2 + 0x16) < uVar9) goto LAB_0bb9f6;
      }
      bVar7 = FUN_09853e(*(undefined1 *)(uint3)(sVar2 + 4),DAT_001858);
      if ((bVar7 < *(byte *)(uint3)(sVar3 + 0x14)) ||
         (bVar7 = FUN_099064(*(undefined1 *)(uint3)(sVar2 + 4),DAT_001858),
         *(byte *)(uint3)(sVar3 + 0x14) < bVar7)) {
        uVar10 = DAT_00d19e;
        uVar10 = FUN_098b66(*(undefined2 *)(uint3)(sVar3 + 0x38),uVar10,0x400);
        uVar10 = FUN_098f44(uVar10);
        uVar10 = FUN_09854e(*(undefined2 *)(uint3)(sVar3 + 0xd8),uVar10);
        *(undefined2 *)(uint3)(sVar3 + 0xd8) = uVar10;
      }
      else {
        *(undefined2 *)(uint3)(sVar3 + 0xd8) = 0;
        uVar10 = DAT_00d19e;
        uVar10 = FUN_098cda(uVar10,DAT_001858,10);
        uVar10 = FUN_09854e(*(undefined2 *)(uint3)(sVar3 + 0xda),uVar10);
        *(undefined2 *)(uint3)(sVar3 + 0xda) = uVar10;
      }
      uVar9 = sVar3 + 0xd8;
      if (*(ushort *)(uint3)uVar9 < _DAT_00184a) {
        if (_DAT_00184a <= *(ushort *)(uint3)(sVar3 + 0xdaU)) {
          uVar8 = 0x10;
          *(undefined2 *)(uint3)*(ushort *)(uint3)(sVar3 + 0xde) = *(undefined2 *)(uint3)uVar9;
          *(undefined2 *)(uint3)uVar9 = 0;
          *(undefined2 *)(uint3)(sVar3 + 0xdaU) = 0;
        }
      }
      else {
        uVar8 = 0x11;
        *(undefined2 *)(uint3)*(ushort *)(uint3)(sVar3 + 0xde) = *(undefined2 *)(uint3)uVar9;
        *(undefined2 *)(uint3)uVar9 = 0;
        *(undefined2 *)(uint3)(sVar3 + 0xda) = 0;
      }
    }
  }
  else {
    *(undefined1 *)(uint3)(sVar3 + 0xe4) = 0;
  }
LAB_0bb9f6:
  FUN_0bbd20(uVar8);
  uVar9 = PSW;
  *(char *)(uint3)(sVar3 + 0xe3) = (char)((uVar9 & 0x40) >> 6);
  uVar9 = DAT_00fd42;
  if ((uVar9 & 0x10) == 0) {
    uVar9 = DAT_00fd42;
    if ((uVar9 & 2) != 0) {
      uVar9 = DAT_00fd42;
      DAT_00fd42 = uVar9 & 0xfffd;
      DAT_00cc5e = 0;
      DAT_00cd74 = 0;
    }
  }
  else if (*(ushort *)(uint3)(sVar3 + 0xe0) < 6) {
                    /* WARNING: Could not emulate address calculation at 0x0bba24 */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)(*(ushort *)(uint3)(sVar3 + 0xe0) * 2 + 0x6f70 & 0x3fff) | 0xb0000)
    )();
    return;
  }
  FUN_0bbe38(0);
  uVar9 = PSW;
  *(char *)(uint3)(sVar3 + 0xe5) = (char)((uVar9 & 0x40) >> 6);
  sVar1 = DAT_00cb58;
  if (sVar1 == 2) {
    uVar8 = FUN_099064(*(undefined1 *)(uint3)*(ushort *)(uint3)param_1,
                       *(undefined1 *)(uint3)*(ushort *)(uint3)(param_1 + 2));
    DAT_00e1a3 = uVar8;
    bVar7 = DAT_00e1a3;
    if ((*(byte *)(uint3)(sVar2 + 4) < bVar7) ||
       (bVar7 = DAT_00e1a3, *(byte *)(uint3)(sVar3 + 0x14) < bVar7)) {
      *(undefined1 *)(uint3)(sVar3 + 0xe6) = 0;
    }
    else {
      uVar8 = DAT_00e1a3;
      uVar8 = FUN_09853e(uVar8,DAT_001857);
      DAT_00e1a3 = uVar8;
      bVar7 = DAT_00e1a3;
      if ((*(byte *)(uint3)(sVar2 + 4) < bVar7) &&
         (bVar7 = DAT_00e1a3, *(byte *)(uint3)(sVar3 + 0x14) < bVar7)) {
        *(undefined1 *)(uint3)(sVar3 + 0xe6) = 1;
      }
      else {
        *(undefined1 *)(uint3)(sVar3 + 0xe6) = 0;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0bb85e  mov [-r0],r9
0bb860  mov [-r0],r8
0bb862  mov [-r0],r7
0bb864  mov [-r0],r6
0bb866  mov r7,r12
0bb868  mov r8,0xcdac
0bb86c  mov r9,0xcdaa
0bb870  movb RL6,#0x0
0bb872  mov r4,0xcb58
0bb876  cmp r4,#0x2
0bb878  jmpa cc_NE,0x0bb9f0
0bb87c  movb RL4,[r8+#0xe8]
0bb880  cmpb RL4,#0x0
0bb882  jmpa cc_NE,0x0bb9f0
0bb886  jnb 0xfd42.0x1,0x0bb88e
0bb88a  jmpa cc_UC,0x0bb9f0
0bb88e  LAB_0bb88e: mov r1,r8
0bb890  add r1,#0xe4
0bb894  movb RL4,[r1]
0bb896  cmpb RL4,#0x0
0bb898  jmpr cc_NE,0x0bb8a4
0bb89a  mov r4,#0x0
0bb89c  mov [r9+#0x16],r4
0bb8a0  movb RL4,#0x1
0bb8a2  movb [r1],RL4
0bb8a4  LAB_0bb8a4: mov r4,[r7]
0bb8a6  movb RL5,[r4]
0bb8a8  movbz r12,RL5
0bb8aa  mov r4,[r7+#0x8]
0bb8ae  movb RL5,[r4]
0bb8b0  movbz r13,RL5
0bb8b2  calls 0x099064
0bb8b6  movb 0xe1a3,RL4
0bb8ba  mov r4,r9
0bb8bc  add r4,#0x4
0bb8be  movb RL5,[r4]
0bb8c0  cmpb RL5,0xe1a3
0bb8c4  jmpr cc_ULE,0x0bb8dc
0bb8c6  mov r1,r9
0bb8c8  add r1,#0x16
0bb8cc  mov r4,[r1]
0bb8ce  cmp r4,#0x1770
0bb8d2  jmpr cc_NC,0x0bb8e2
0bb8d4  mov r4,[r1]
0bb8d6  add r4,#0x1
0bb8d8  mov [r1],r4
0bb8da  jmpr cc_UC,0x0bb8e2
0bb8dc  LAB_0bb8dc: mov r4,#0x0
0bb8de  mov [r9+#0x16],r4
0bb8e2  LAB_0bb8e2: movb RL4,[r9+#0xd]
0bb8e6  cmpb RL4,#0x0
0bb8e8  jmpa cc_EQ,0x0bb9f6
0bb8ec  movb RL4,[r9+#0x4]
0bb8f0  cmpb RL4,0xe1a3
0bb8f4  jmpr cc_ULE,0x0bb926
0bb8f6  movb RL4,[r8+#0x14]
0bb8fa  cmpb RL4,0xe1a3
0bb8fe  jmpa cc_UGT,0x0bb9f6
0bb902  movb RL4,[r9+#0x4]
0bb906  cmpb RL4,0xe1a3
0bb90a  jmpa cc_ULE,0x0bb9f6
0bb90e  mov r12,#0x6f50
0bb912  movbz r13,0xe2c0
0bb916  movbz r14,0xe2d4
0bb91a  calls 0x097e3e
0bb91e  mov r5,[r9+#0x16]
0bb922  cmp r5,r4
0bb924  jmpr cc_C,0x0bb9f6
0bb926  LAB_0bb926: movb RL4,[r9+#0x4]
0bb92a  movbz r12,RL4
0bb92c  movbz r13,0x1858
0bb930  calls 0x09853e
0bb934  mov r5,r8
0bb936  add r5,#0x14
0bb93a  movb RL3,[r5]
0bb93c  cmpb RL3,RL4
0bb93e  jmpr cc_UGT,0x0bb956
0bb940  movb RL4,[r9+#0x4]
0bb944  movbz r12,RL4
0bb946  movbz r13,0x1858
0bb94a  calls 0x099064
0bb94e  movb RL5,[r8+#0x14]
0bb952  cmpb RL5,RL4
0bb954  jmpr cc_NC,0x0bb984
0bb956  LAB_0bb956: mov r12,[r8+#0x38]
0bb95a  mov r13,0xd19e
0bb95e  mov r14,#0x400
0bb962  calls 0x098b66
0bb966  mov r12,r4
0bb968  calls 0x098f44
0bb96c  mov r13,r4
0bb96e  mov r4,r8
0bb970  add r4,#0xd8
0bb974  mov r12,[r4]
0bb976  calls 0x09854e
0bb97a  mov r5,r8
0bb97c  add r5,#0xd8
0bb980  mov [r5],r4
0bb982  jmpr cc_UC,0x0bb9ae
0bb984  LAB_0bb984: mov r4,#0x0
0bb986  mov [r8+#0xd8],r4
0bb98a  mov r12,0xd19e
0bb98e  movbz r13,0x1858
0bb992  mov r14,#0xa
0bb994  calls 0x098cda
0bb998  mov r13,r4
0bb99a  mov r4,r8
0bb99c  add r4,#0xda
0bb9a0  mov r12,[r4]
0bb9a2  calls 0x09854e
0bb9a6  mov r5,r8
0bb9a8  add r5,#0xda
0bb9ac  mov [r5],r4
0bb9ae  LAB_0bb9ae: mov r1,r8
0bb9b0  add r1,#0xd8
0bb9b4  mov r4,[r1]
0bb9b6  cmp r4,0x184a
0bb9ba  jmpr cc_C,0x0bb9d0
0bb9bc  movb RL6,#0x11
0bb9c0  mov r4,[r8+#0xde]
0bb9c4  mov [r4],[r1]
0bb9c6  mov r4,#0x0
0bb9c8  mov [r1],r4
0bb9ca  mov [r8+#0xda],r4
0bb9ce  jmpr cc_UC,0x0bb9f6
0bb9d0  LAB_0bb9d0: mov r2,r8
0bb9d2  add r2,#0xda
0bb9d6  mov r4,[r2]
0bb9d8  cmp r4,0x184a
0bb9dc  jmpr cc_C,0x0bb9f6
0bb9de  movb RL6,#0x10
0bb9e2  mov r4,[r8+#0xde]
0bb9e6  mov [r4],[r1]
0bb9e8  mov r4,#0x0
0bb9ea  mov [r1],r4
0bb9ec  mov [r2],r4
0bb9ee  jmpr cc_UC,0x0bb9f6
0bb9f0  LAB_0bb9f0: movb RL4,#0x0
0bb9f2  movb [r8+#0xe4],RL4
0bb9f6  LAB_0bb9f6: movbz r12,RL6
0bb9f8  calls 0x0bbd20
0bb9fc  movb RL4,#0x0
0bb9fe  bmov r4.0x0,0xff10.0x6
0bba02  movb [r8+#0xe3],RL4
0bba06  movb RL6,#0x0
0bba08  jb 0xfd42.0x4,0x0bba10
0bba0c  jmpa cc_UC,0x0bbb50
0bba10  LAB_0bba10: mov r4,r8
0bba12  add r4,#0xe0
0bba16  mov r5,[r4]
0bba18  cmp r5,#0x5
0bba1a  jmpa cc_UGT,0x0bbb5e
0bba1e  shl r5,#0x1
0bba20  add r5,#0x6f70
0bba24  mov r5,[r5]
0bba26  jmpi cc_UC,[r5]
0bbb50  LAB_0bbb50: jnb 0xfd42.0x1,0x0bbb5e
0bbb54  bclr 0xfd42.0x1
0bbb56  mov 0xcc5e,0xff1c
0bbb5a  mov 0xcd74,0xff1c
0bbb5e  LAB_0bbb5e: movbz r12,RL6
0bbb60  calls 0x0bbe38
0bbb64  movb RL4,#0x0
0bbb66  bmov r4.0x0,0xff10.0x6
0bbb6a  movb [r8+#0xe5],RL4
0bbb6e  mov r4,0xcb58
0bbb72  cmp r4,#0x2
0bbb74  jmpr cc_NE,0x0bbbe0
0bbb76  mov r5,[r7]
0bbb78  movb RL4,[r5]
0bbb7a  movbz r12,RL4
0bbb7c  mov r4,[r7+#0x2]
0bbb80  movb RL5,[r4]
0bbb82  movbz r13,RL5
0bbb84  calls 0x099064
0bbb88  movb 0xe1a3,RL4
0bbb8c  mov r4,r9
0bbb8e  add r4,#0x4
0bbb90  movb RL5,[r4]
0bbb92  cmpb RL5,0xe1a3
0bbb96  jmpr cc_C,0x0bbbd2
0bbb98  mov r4,r8
0bbb9a  add r4,#0x14
0bbb9e  movb RL5,[r4]
0bbba0  cmpb RL5,0xe1a3
0bbba4  jmpr cc_C,0x0bbbd2
0bbba6  movbz r12,0xe1a3
0bbbaa  movbz r13,0x1857
0bbbae  calls 0x09853e
0bbbb2  movb 0xe1a3,RL4
0bbbb6  movb RL5,[r9+#0x4]
0bbbba  cmpb RL5,0xe1a3
0bbbbe  jmpr cc_NC,0x0bbbca
0bbbc0  movb RL5,[r8+#0x14]
0bbbc4  cmpb RL5,0xe1a3
0bbbc8  jmpr cc_C,0x0bbbda
0bbbca  LAB_0bbbca: movb RL4,#0x0
0bbbcc  movb [r8+#0xe6],RL4
0bbbd0  jmpr cc_UC,0x0bbbe0
0bbbd2  LAB_0bbbd2: movb RL4,#0x0
0bbbd4  movb [r8+#0xe6],RL4
0bbbd8  jmpr cc_UC,0x0bbbe0
0bbbda  LAB_0bbbda: movb RL4,#0x1
0bbbdc  movb [r8+#0xe6],RL4
0bbbe0  LAB_0bbbe0: mov r6,[r0+]
0bbbe2  mov r7,[r0+]
0bbbe4  mov r8,[r0+]
0bbbe6  mov r9,[r0+]
0bbbe8  rets
*/
