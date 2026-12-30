// nvm_flash_bank_scan @ 0deef2  (968 bytes)

/* scans R15 x 2 KB slots in flash bank (R14:R13), checks blankness (0deebe) and CRC-16 (0dee80) at
   +0x7F6/+0x7FE, tracks newest valid slot & seq 0xF728:2A */

void nvm_flash_bank_scan(short param_1,ushort param_2,short param_3,ushort param_4)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  short sVar8;
  short sVar9;
  ushort uVar10;
  
  uVar10 = DAT_00fd90;
  DAT_00fd90 = uVar10 & 0xbfff;
  uVar10 = 0;
  do {
    if (param_4 <= uVar10) {
      return;
    }
    uVar3 = param_2 + uVar10 * 0x800;
    uVar5 = (param_3 + (ushort)CARRY2(param_2,uVar10 * 0x800)) * 4 | uVar3 >> 0xe;
    uVar3 = uVar3 & 0x3fff;
    *(undefined1 *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) = 0;
    sVar9 = nvm_flash_blank_check_thunk(uVar3,uVar5,0x800);
    if (sVar9 == 0) {
      *(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) =
           *(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) | 1;
    }
    else {
      if ((0xc < *(ushort *)((uint3)(uVar3 + 0x7f6) + (uint3)uVar5 * 0x4000)) &&
         (*(ushort *)((uint3)(uVar3 + 0x7f6) + (uint3)uVar5 * 0x4000) < 0x7f3)) {
        sVar9 = lib_crc16_arc_far(0,uVar3,uVar5,
                                  *(undefined2 *)((uint3)(uVar3 + 0x7f6) + (uint3)uVar5 * 0x4000));
        if (sVar9 == *(short *)((uint3)(uVar3 + 0x7fe) + (uint3)uVar5 * 0x4000)) {
          *(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) =
               *(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) | 2;
        }
        else if (*(short *)((uint3)(uVar3 + 10) + (uint3)uVar5 * 0x4000) == -1) {
          *(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) =
               *(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) | 4;
        }
      }
      sVar9 = *(short *)((uint3)uVar3 + (uint3)uVar5 * 0x4000);
      if ((*(short *)((uint3)(uVar3 + 2) + (uint3)uVar5 * 0x4000) + 1U == (ushort)(sVar9 != -1) &&
           sVar9 == -1) ||
         (uVar4 = uVar3 + 0x7f8, sVar9 = *(short *)((uint3)uVar4 + (uint3)uVar5 * 0x4000),
         *(short *)((uint3)(uVar3 + 0x7fa) + (uint3)uVar5 * 0x4000) + 1U == (ushort)(sVar9 != -1) &&
         sVar9 == -1)) {
        *(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) =
             *(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) | 0x80;
      }
      else {
        uVar1 = *(ushort *)((uint3)uVar4 + (uint3)uVar5 * 0x4000);
        uVar6 = 0xa746 - uVar1;
        uVar2 = *(ushort *)((uint3)uVar3 + (uint3)uVar5 * 0x4000);
        if (*(short *)((uint3)(uVar3 + 2) + (uint3)uVar5 * 0x4000) -
            ((0x5cb4 - *(short *)((uint3)(uVar3 + 0x7fa) + (uint3)uVar5 * 0x4000)) -
            (ushort)(0xa746 < uVar1)) == (ushort)(uVar2 < uVar6) && uVar2 == uVar6) {
          *(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) =
               *(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) | 8;
          uVar2 = *(ushort *)((uint3)(uVar3 + 2) + (uint3)uVar5 * 0x4000);
          uVar1 = *(ushort *)((uint3)uVar3 + (uint3)uVar5 * 0x4000);
          uVar6 = v_nvm_latest_seq;
          uVar7 = DAT_00f72a;
          if ((uVar2 - uVar7 != (ushort)(uVar1 < uVar6) || uVar1 != uVar6) &&
              (uVar7 <= uVar2 && (uVar2 != uVar7 || uVar1 >= uVar6))) {
            v_nvm_latest_seq = *(undefined2 *)((uint3)uVar3 + (uint3)uVar5 * 0x4000);
            DAT_00f72a = *(undefined2 *)((uint3)(uVar3 + 2) + (uint3)uVar5 * 0x4000);
            if ((*(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) & 4) == 0) {
              uVar1 = DAT_00fd90;
              DAT_00fd90 = uVar1 & 0xfbff;
            }
            else {
              uVar1 = DAT_00fd90;
              DAT_00fd90 = uVar1 | 0x400;
            }
          }
          if ((*(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) & 2) != 0) {
            uVar2 = *(ushort *)((uint3)(uVar3 + 2) + (uint3)uVar5 * 0x4000);
            uVar1 = *(ushort *)((uint3)uVar3 + (uint3)uVar5 * 0x4000);
            uVar6 = DAT_00f72c;
            uVar7 = DAT_00f72e;
            if ((uVar2 - uVar7 != (ushort)(uVar1 < uVar6) || uVar1 != uVar6) &&
                (uVar7 <= uVar2 && (uVar2 != uVar7 || uVar1 >= uVar6))) {
              DAT_00f72c = *(undefined2 *)((uint3)uVar3 + (uint3)uVar5 * 0x4000);
              DAT_00f72e = *(undefined2 *)((uint3)(uVar3 + 2) + (uint3)uVar5 * 0x4000);
              v_nvm_latest_ptr = uVar3;
              DAT_00f722 = uVar5;
              uVar1 = DAT_00fd90;
              DAT_00fd90 = uVar1 | 0x800;
            }
          }
        }
        else {
          uVar2 = DAT_00f730;
          sVar9 = DAT_00f732;
          uVar1 = *(ushort *)((uint3)uVar3 + (uint3)uVar5 * 0x4000);
          if (*(short *)((uint3)(uVar3 + 2) + (uint3)uVar5 * 0x4000) -
              (sVar9 + (ushort)(0xfffe < uVar2)) != (ushort)(uVar1 < uVar2 + 1) ||
              uVar1 != uVar2 + 1) {
            sVar9 = DAT_00f734;
            sVar8 = DAT_00f736;
            uVar2 = 0xa746 - (sVar9 - 1U);
            uVar1 = *(ushort *)((uint3)uVar3 + (uint3)uVar5 * 0x4000);
            if (*(short *)((uint3)(uVar3 + 2) + (uint3)uVar5 * 0x4000) -
                ((0x5cb4 - (sVar8 - (ushort)(sVar9 == 0))) - (ushort)(0xa746 < sVar9 - 1U)) !=
                (ushort)(uVar1 < uVar2) || uVar1 != uVar2) {
              uVar1 = *(ushort *)((uint3)uVar4 + (uint3)uVar5 * 0x4000);
              sVar9 = DAT_00f734;
              sVar8 = DAT_00f736;
              if (*(short *)((uint3)(uVar3 + 0x7fa) + (uint3)uVar5 * 0x4000) -
                  (sVar8 - (ushort)(sVar9 == 0)) != (ushort)(uVar1 < sVar9 - 1U) ||
                  uVar1 != sVar9 - 1U) {
                uVar1 = *(ushort *)((uint3)uVar4 + (uint3)uVar5 * 0x4000);
                uVar6 = DAT_00f730;
                sVar9 = DAT_00f732;
                uVar2 = 0xa746 - (uVar6 + 1);
                if (*(short *)((uint3)(uVar3 + 0x7fa) + (uint3)uVar5 * 0x4000) -
                    ((0x5cb4 - (sVar9 + (ushort)(0xfffe < uVar6))) - (ushort)(0xa746 < uVar6 + 1))
                    != (ushort)(uVar1 < uVar2) || uVar1 != uVar2) goto LAB_0df252;
              }
              *(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) =
                   *(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) | 0x20;
              uVar1 = *(ushort *)((uint3)uVar4 + (uint3)uVar5 * 0x4000);
              uVar2 = 0xa746 - uVar1;
              uVar1 = (0x5cb4 - *(short *)((uint3)(uVar3 + 0x7fa) + (uint3)uVar5 * 0x4000)) -
                      (ushort)(0xa746 < uVar1);
              uVar6 = v_nvm_latest_seq;
              uVar7 = DAT_00f72a;
              if ((uVar1 - uVar7 != (ushort)(uVar2 < uVar6) || uVar2 != uVar6) &&
                  (uVar7 <= uVar1 && (uVar1 != uVar7 || uVar2 >= uVar6))) {
                uVar1 = *(ushort *)((uint3)uVar4 + (uint3)uVar5 * 0x4000);
                v_nvm_latest_seq = -0x58ba - uVar1;
                DAT_00f72a = (0x5cb4 - *(short *)((uint3)(uVar3 + 0x7fa) + (uint3)uVar5 * 0x4000)) -
                             (ushort)(0xa746 < uVar1);
                if ((*(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) & 4) == 0) {
                  uVar1 = DAT_00fd90;
                  DAT_00fd90 = uVar1 & 0xfbff;
                }
                else {
                  uVar1 = DAT_00fd90;
                  DAT_00fd90 = uVar1 | 0x400;
                }
              }
              if ((*(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) & 2) != 0) {
                uVar1 = *(ushort *)((uint3)uVar4 + (uint3)uVar5 * 0x4000);
                uVar2 = 0xa746 - uVar1;
                uVar1 = (0x5cb4 - *(short *)((uint3)(uVar3 + 0x7fa) + (uint3)uVar5 * 0x4000)) -
                        (ushort)(0xa746 < uVar1);
                uVar6 = DAT_00f72c;
                uVar7 = DAT_00f72e;
                if ((uVar1 - uVar7 != (ushort)(uVar2 < uVar6) || uVar2 != uVar6) &&
                    (uVar7 <= uVar1 && (uVar1 != uVar7 || uVar2 >= uVar6))) {
                  uVar1 = *(ushort *)((uint3)uVar4 + (uint3)uVar5 * 0x4000);
                  DAT_00f72c = -0x58ba - uVar1;
                  DAT_00f72e = (0x5cb4 - *(short *)((uint3)(uVar3 + 0x7fa) + (uint3)uVar5 * 0x4000))
                               - (ushort)(0xa746 < uVar1);
                  v_nvm_latest_ptr = uVar3;
                  DAT_00f722 = uVar5;
                  uVar1 = DAT_00fd90;
                  DAT_00fd90 = uVar1 | 0x800;
                }
              }
              goto LAB_0df252;
            }
          }
          *(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) =
               *(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) | 0x10;
          uVar2 = *(ushort *)((uint3)(uVar3 + 2) + (uint3)uVar5 * 0x4000);
          uVar1 = *(ushort *)((uint3)uVar3 + (uint3)uVar5 * 0x4000);
          uVar6 = v_nvm_latest_seq;
          uVar7 = DAT_00f72a;
          if ((uVar2 - uVar7 != (ushort)(uVar1 < uVar6) || uVar1 != uVar6) &&
              (uVar7 <= uVar2 && (uVar2 != uVar7 || uVar1 >= uVar6))) {
            v_nvm_latest_seq = *(undefined2 *)((uint3)uVar3 + (uint3)uVar5 * 0x4000);
            DAT_00f72a = *(undefined2 *)((uint3)(uVar3 + 2) + (uint3)uVar5 * 0x4000);
            if ((*(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) & 4) == 0) {
              uVar1 = DAT_00fd90;
              DAT_00fd90 = uVar1 & 0xfbff;
            }
            else {
              uVar1 = DAT_00fd90;
              DAT_00fd90 = uVar1 | 0x400;
            }
          }
          if ((*(byte *)((uint3)(param_1 + uVar10 & 0x3fff) + 0xf0000) & 2) != 0) {
            uVar2 = *(ushort *)((uint3)(uVar3 + 2) + (uint3)uVar5 * 0x4000);
            uVar1 = *(ushort *)((uint3)uVar3 + (uint3)uVar5 * 0x4000);
            uVar6 = DAT_00f72c;
            uVar7 = DAT_00f72e;
            if ((uVar2 - uVar7 != (ushort)(uVar1 < uVar6) || uVar1 != uVar6) &&
                (uVar7 <= uVar2 && (uVar2 != uVar7 || uVar1 >= uVar6))) {
              DAT_00f72c = *(undefined2 *)((uint3)uVar3 + (uint3)uVar5 * 0x4000);
              DAT_00f72e = *(undefined2 *)((uint3)(uVar3 + 2) + (uint3)uVar5 * 0x4000);
              v_nvm_latest_ptr = uVar3;
              DAT_00f722 = uVar5;
              uVar1 = DAT_00fd90;
              DAT_00fd90 = uVar1 | 0x800;
            }
          }
        }
LAB_0df252:
        DAT_00f730 = *(undefined2 *)((uint3)uVar3 + (uint3)uVar5 * 0x4000);
        DAT_00f732 = *(undefined2 *)((uint3)(uVar3 + 2) + (uint3)uVar5 * 0x4000);
        DAT_00f734 = *(undefined2 *)((uint3)uVar4 + (uint3)uVar5 * 0x4000);
        DAT_00f736 = *(undefined2 *)((uint3)(uVar3 + 0x7fa) + (uint3)uVar5 * 0x4000);
      }
      if (*(short *)((uint3)(uVar3 + 0x7f2) + (uint3)uVar5 * 0x4000) == 0x383c) {
        uVar3 = DAT_00fd90;
        DAT_00fd90 = uVar3 & 0xbfff;
      }
      else if (*(short *)((uint3)(uVar3 + 0x7f2) + (uint3)uVar5 * 0x4000) == 0x7c3e) {
        uVar3 = DAT_00fd90;
        DAT_00fd90 = uVar3 | 0x4000;
      }
    }
    uVar10 = uVar10 + 1;
  } while( true );
}


/* ---- disassembly ----
0deef2  mov [-r0],r15
0deef4  mov [-r0],r14
0deef6  mov [-r0],r13
0deef8  mov [-r0],r9
0deefa  mov [-r0],r8
0deefc  mov [-r0],r7
0deefe  mov [-r0],r6
0def00  mov r6,r12
0def02  bclr 0xfd90.0xe
0def04  mov r7,#0x0
0def06  jmpa cc_UC,0x0df2a4
0def0a  LAB_0def0a: mov r4,r7
0def0c  shl r4,#0xb
0def0e  mov r5,#0x0
0def10  mov r8,[r0+#0x8]
0def14  mov r9,[r0+#0xa]
0def18  add r8,r4
0def1a  addc r9,r5
0def1c  mov [-r0],r8
0def1e  shr r8,#0xe
0def20  shl r9,#0x2
0def22  or r9,r8
0def24  mov r8,[r0+]
0def26  and r8,#0x3fff
0def2a  movb RL4,#0x0
0def2c  mov r5,r6
0def2e  add r5,r7
0def30  movb [r5],RL4
0def32  mov r12,r8
0def34  mov r13,r9
0def36  mov r14,#0x800
0def3a  calls 0x0deebe
0def3e  cmp r4,#0x0
0def40  jmpr cc_NE,0x0def50
0def42  mov r4,r6
0def44  add r4,r7
0def46  movb RL5,[r4]
0def48  orb RL5,#0x1
0def4a  movb [r4],RL5
0def4c  jmpa cc_UC,0x0df2a2
0def50  LAB_0def50: mov r4,r8
0def52  mov r5,r9
0def54  add r4,#0x7f6
0def58  extp r5, #0x1
0def5a  mov r2,[r4]
0def5c  cmp r2,#0xc
0def60  jmpr cc_ULE,0x0defb2
0def62  extp r9, #0x2
0def64  mov r4,[r8+#0x7f6]
0def68  nop
0def6a  cmp r4,#0x7f2
0def6e  jmpr cc_UGT,0x0defb2
0def70  mov r12,#0x0
0def72  mov r13,r8
0def74  mov r14,r9
0def76  extp r9, #0x2
0def78  mov r15,[r8+#0x7f6]
0def7c  nop
0def7e  calls 0x0dee80
0def82  extp r9, #0x2
0def84  mov r5,[r8+#0x7fe]
0def88  nop
0def8a  cmp r4,r5
0def8c  jmpr cc_EQ,0x0defa8
0def8e  extp r9, #0x2
0def90  mov r4,[r8+#0xa]
0def94  nop
0def96  cmp r4,#0xffff
0def9a  jmpr cc_NE,0x0defb2
0def9c  mov r4,r6
0def9e  add r4,r7
0defa0  movb RL5,[r4]
0defa2  orb RL5,#0x4
0defa4  movb [r4],RL5
0defa6  jmpr cc_UC,0x0defb2
0defa8  LAB_0defa8: mov r4,r6
0defaa  add r4,r7
0defac  movb RL5,[r4]
0defae  orb RL5,#0x2
0defb0  movb [r4],RL5
0defb2  LAB_0defb2: extp r9, #0x2
0defb4  mov r5,[r8+#0x2]
0defb8  mov r4,[r8]
0defba  sub r4,#0xffff
0defbe  subc r5,#0xffff
0defc2  jmpa cc_EQ,0x0df274
0defc6  mov r2,r8
0defc8  mov r3,r9
0defca  add r2,#0x7f8
0defce  extp r3, #0x2
0defd0  mov r5,[r2+#0x2]
0defd4  mov r4,[r2]
0defd6  sub r4,#0xffff
0defda  subc r5,#0xffff
0defde  jmpa cc_EQ,0x0df274
0defe2  extp r3, #0x2
0defe4  mov r5,[r2+#0x2]
0defe8  mov r4,[r2]
0defea  mov r10,#0xa746
0defee  mov r11,#0x5cb4
0deff2  sub r10,r4
0deff4  subc r11,r5
0deff6  extp r9, #0x2
0deff8  mov r5,[r8+#0x2]
0deffc  mov r4,[r8]
0deffe  sub r4,r10
0df000  subc r5,r11
0df002  jmpr cc_NE,0x0df08e
0df004  mov r4,r6
0df006  add r4,r7
0df008  movb RL5,[r4]
0df00a  orb RL5,#0x8
0df00e  movb [r4],RL5
0df010  extp r9, #0x2
0df012  mov r5,[r8+#0x2]
0df016  mov r4,[r8]
0df018  sub r4,0xf728
0df01c  subc r5,0xf72a
0df020  jmpr cc_ULE,0x0df046
0df022  extp r9, #0x2
0df024  mov r5,[r8+#0x2]
0df028  mov r4,[r8]
0df02a  mov 0xf728,r4
0df02e  mov 0xf72a,r5
0df032  mov r1,r6
0df034  add r1,r7
0df036  movb RL4,[r1]
0df038  movbz r4,RL4
0df03a  and r4,#0x4
0df03c  cmp r4,#0x0
0df03e  jmpr cc_EQ,0x0df044
0df040  bset 0xfd90.0xa
0df042  jmpr cc_UC,0x0df046
0df044  LAB_0df044: bclr 0xfd90.0xa
0df046  LAB_0df046: mov r4,r6
0df048  add r4,r7
0df04a  movb RL5,[r4]
0df04c  andb RL5,#0x2
0df04e  cmpb RL5,#0x0
0df050  jmpa cc_EQ,0x0df252
0df054  extp r9, #0x2
0df056  mov r5,[r8+#0x2]
0df05a  mov r4,[r8]
0df05c  sub r4,0xf72c
0df060  subc r5,0xf72e
0df064  jmpa cc_ULE,0x0df252
0df068  extp r9, #0x2
0df06a  mov r5,[r8+#0x2]
0df06e  mov r4,[r8]
0df070  mov 0xf72c,r4
0df074  mov 0xf72e,r5
0df078  extp 0x3, #0x1
0df07c  mov 0x3720,r8
0df080  extp 0x3, #0x1
0df084  mov 0x3722,r9
0df088  bset 0xfd90.0xb
0df08a  jmpa cc_UC,0x0df252
0df08e  LAB_0df08e: mov r4,0xf730
0df092  mov r5,0xf732
0df096  add r4,#0x1
0df098  addc r5,#0x0
0df09a  extp r9, #0x2
0df09c  mov r11,[r8+#0x2]
0df0a0  mov r10,[r8]
0df0a2  sub r10,r4
0df0a4  subc r11,r5
0df0a6  jmpr cc_EQ,0x0df0ce
0df0a8  mov r4,0xf734
0df0ac  mov r5,0xf736
0df0b0  sub r4,#0x1
0df0b2  subc r5,#0x0
0df0b4  mov r10,#0xa746
0df0b8  mov r11,#0x5cb4
0df0bc  sub r10,r4
0df0be  subc r11,r5
0df0c0  extp r9, #0x2
0df0c2  mov r5,[r8+#0x2]
0df0c6  mov r4,[r8]
0df0c8  sub r4,r10
0df0ca  subc r5,r11
0df0cc  jmpr cc_NE,0x0df158
0df0ce  LAB_0df0ce: mov r4,r6
0df0d0  add r4,r7
0df0d2  movb RL5,[r4]
0df0d4  orb RL5,#0x10
0df0d8  movb [r4],RL5
0df0da  extp r9, #0x2
0df0dc  mov r5,[r8+#0x2]
0df0e0  mov r4,[r8]
0df0e2  sub r4,0xf728
0df0e6  subc r5,0xf72a
0df0ea  jmpr cc_ULE,0x0df110
0df0ec  extp r9, #0x2
0df0ee  mov r5,[r8+#0x2]
0df0f2  mov r4,[r8]
0df0f4  mov 0xf728,r4
0df0f8  mov 0xf72a,r5
0df0fc  mov r1,r6
0df0fe  add r1,r7
0df100  movb RL4,[r1]
0df102  movbz r4,RL4
0df104  and r4,#0x4
0df106  cmp r4,#0x0
0df108  jmpr cc_EQ,0x0df10e
0df10a  bset 0xfd90.0xa
0df10c  jmpr cc_UC,0x0df110
0df10e  LAB_0df10e: bclr 0xfd90.0xa
0df110  LAB_0df110: mov r4,r6
0df112  add r4,r7
0df114  movb RL5,[r4]
0df116  andb RL5,#0x2
0df118  cmpb RL5,#0x0
0df11a  jmpa cc_EQ,0x0df252
0df11e  extp r9, #0x2
0df120  mov r5,[r8+#0x2]
0df124  mov r4,[r8]
0df126  sub r4,0xf72c
0df12a  subc r5,0xf72e
0df12e  jmpa cc_ULE,0x0df252
0df132  extp r9, #0x2
0df134  mov r5,[r8+#0x2]
0df138  mov r4,[r8]
0df13a  mov 0xf72c,r4
0df13e  mov 0xf72e,r5
0df142  extp 0x3, #0x1
0df146  mov 0x3720,r8
0df14a  extp 0x3, #0x1
0df14e  mov 0x3722,r9
0df152  bset 0xfd90.0xb
0df154  jmpa cc_UC,0x0df252
0df158  LAB_0df158: extp r3, #0x2
0df15a  mov r5,[r2+#0x2]
0df15e  mov r4,[r2]
0df160  mov r10,0xf734
0df164  mov r11,0xf736
0df168  sub r10,#0x1
0df16a  subc r11,#0x0
0df16c  sub r4,r10
0df16e  subc r5,r11
0df170  jmpr cc_EQ,0x0df1a0
0df172  extp r3, #0x2
0df174  mov r5,[r2+#0x2]
0df178  mov r4,[r2]
0df17a  mov r10,0xf730
0df17e  mov r11,0xf732
0df182  add r10,#0x1
0df184  addc r11,#0x0
0df186  mov [-r0],r4
0df188  mov [-r0],r5
0df18a  mov r4,#0xa746
0df18e  mov r5,#0x5cb4
0df192  sub r4,r10
0df194  subc r5,r11
0df196  mov r11,[r0+]
0df198  mov r10,[r0+]
0df19a  sub r10,r4
0df19c  subc r11,r5
0df19e  jmpr cc_NE,0x0df252
0df1a0  LAB_0df1a0: mov r4,r6
0df1a2  add r4,r7
0df1a4  movb RL5,[r4]
0df1a6  orb RL5,#0x20
0df1aa  movb [r4],RL5
0df1ac  extp r3, #0x2
0df1ae  mov r5,[r2+#0x2]
0df1b2  mov r4,[r2]
0df1b4  mov r10,#0xa746
0df1b8  mov r11,#0x5cb4
0df1bc  sub r10,r4
0df1be  subc r11,r5
0df1c0  sub r10,0xf728
0df1c4  subc r11,0xf72a
0df1c8  jmpr cc_ULE,0x0df1fa
0df1ca  extp r3, #0x2
0df1cc  mov r5,[r2+#0x2]
0df1d0  mov r4,[r2]
0df1d2  mov r10,#0xa746
0df1d6  mov r11,#0x5cb4
0df1da  sub r10,r4
0df1dc  subc r11,r5
0df1de  mov 0xf728,r10
0df1e2  mov 0xf72a,r11
0df1e6  mov r4,r6
0df1e8  add r4,r7
0df1ea  movb RL5,[r4]
0df1ec  movbz r4,RL5
0df1ee  and r4,#0x4
0df1f0  cmp r4,#0x0
0df1f2  jmpr cc_EQ,0x0df1f8
0df1f4  bset 0xfd90.0xa
0df1f6  jmpr cc_UC,0x0df1fa
0df1f8  LAB_0df1f8: bclr 0xfd90.0xa
0df1fa  LAB_0df1fa: mov r4,r6
0df1fc  add r4,r7
0df1fe  movb RL5,[r4]
0df200  andb RL5,#0x2
0df202  cmpb RL5,#0x0
0df204  jmpr cc_EQ,0x0df252
0df206  extp r3, #0x2
0df208  mov r5,[r2+#0x2]
0df20c  mov r4,[r2]
0df20e  mov r10,#0xa746
0df212  mov r11,#0x5cb4
0df216  sub r10,r4
0df218  subc r11,r5
0df21a  sub r10,0xf72c
0df21e  subc r11,0xf72e
0df222  jmpr cc_ULE,0x0df252
0df224  extp r3, #0x2
0df226  mov r5,[r2+#0x2]
0df22a  mov r4,[r2]
0df22c  mov r10,#0xa746
0df230  mov r11,#0x5cb4
0df234  sub r10,r4
0df236  subc r11,r5
0df238  mov 0xf72c,r10
0df23c  mov 0xf72e,r11
0df240  extp 0x3, #0x1
0df244  mov 0x3720,r8
0df248  extp 0x3, #0x1
0df24c  mov 0x3722,r9
0df250  bset 0xfd90.0xb
0df252  LAB_0df252: extp r9, #0x2
0df254  mov r5,[r8+#0x2]
0df258  mov r4,[r8]
0df25a  mov 0xf730,r4
0df25e  mov 0xf732,r5
0df262  extp r3, #0x2
0df264  mov r5,[r2+#0x2]
0df268  mov r4,[r2]
0df26a  mov 0xf734,r4
0df26e  mov 0xf736,r5
0df272  jmpr cc_UC,0x0df280
0df274  LAB_0df274: mov r4,r6
0df276  add r4,r7
0df278  movb RL5,[r4]
0df27a  orb RL5,#0x80
0df27e  movb [r4],RL5
0df280  LAB_0df280: mov r2,r8
0df282  mov r3,r9
0df284  add r2,#0x7f2
0df288  extp r3, #0x1
0df28a  mov r4,[r2]
0df28c  cmp r4,#0x383c
0df290  jmpr cc_NE,0x0df296
0df292  bclr 0xfd90.0xe
0df294  jmpr cc_UC,0x0df2a2
0df296  LAB_0df296: extp r3, #0x1
0df298  mov r4,[r2]
0df29a  cmp r4,#0x7c3e
0df29e  jmpr cc_NE,0x0df2a2
0df2a0  bset 0xfd90.0xe
0df2a2  LAB_0df2a2: add r7,#0x1
0df2a4  LAB_0df2a4: mov r4,[r0+#0xc]
0df2a8  cmp r7,r4
0df2aa  jmpa cc_C,0x0def0a
0df2ae  mov r6,[r0+]
0df2b0  mov r7,[r0+]
0df2b2  mov r8,[r0+]
0df2b4  mov r9,[r0+]
0df2b6  add r0,#0x6
0df2b8  rets
*/
