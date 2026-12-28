// nvm_sector_scan @ 0e0600  (762 bytes)

/* scan the R15 (4) 2 KB slots of the sector at R13 : [R0+2], writing a status byte per slot to
   R12[]: bit0 slot blank, bit1 CRC at +0x7E2 matches content, bit2 CRC bad but +0xE blank
   (half-written), bit3 counter == ~complement at +0x7DC, bits4/5 counter continues the ring
   predecessor 0xF686/0xF68A, bit7 header blank. Tracks max counter 0xF67E/0xF680 and the newest
   valid slot 0xF682/0xF68E (0x0e075a). Sets 0xFD84.11 from the sector-state word +0x7D6 (0x383C
   done / 0x7C3E erasing). Called by nvm_scan_both (0e08fa) */

void nvm_sector_scan(short param_1,ushort param_2,short param_3,ushort param_4)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  undefined2 *puVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  short sVar11;
  ushort uVar12;
  
  v_nvm_flags = v_nvm_flags & 0xf7ff;
  uVar12 = 0;
  if (param_4 != 0) {
    do {
      uVar2 = param_2 + uVar12 * 0x800;
      uVar8 = (param_3 + (ushort)CARRY2(param_2,uVar12 * 0x800)) * 4 | uVar2 >> 0xe;
      uVar2 = uVar2 & 0x3fff;
      uVar3 = param_1 + uVar12;
      *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) = 0;
      sVar11 = nvm_is_erased(uVar2,uVar8,0x800);
      if (sVar11 == 0) {
        *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
             *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) | 1;
      }
      else {
        puVar4 = (undefined2 *)(uVar2 + 0x7da);
        if ((0x10 < *(ushort *)(ZEXT23(puVar4) + (uint3)uVar8 * 0x4000)) &&
           (*(ushort *)(ZEXT23(puVar4) + (uint3)uVar8 * 0x4000) < 0x7d7)) {
          sVar11 = nvm_crc16_far(uVar2,uVar8,*puVar4);
          if (sVar11 == *(short *)((uint3)(uVar2 + 0x7e2) + (uint3)uVar8 * 0x4000)) {
            *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
                 *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) | 2;
          }
          else if (*(short *)((uint3)(uVar2 + 0xe) + (uint3)uVar8 * 0x4000) == -1) {
            *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
                 *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) | 4;
          }
        }
        sVar11 = *(short *)((uint3)uVar2 + (uint3)uVar8 * 0x4000);
        if ((*(short *)((uint3)(uVar2 + 2) + (uint3)uVar8 * 0x4000) + 1U == (ushort)(sVar11 != -1)
             && sVar11 == -1) ||
           (uVar5 = uVar2 + 0x7dc, sVar11 = *(short *)((uint3)uVar5 + (uint3)uVar8 * 0x4000),
           *(short *)((uint3)(uVar2 + 0x7de) + (uint3)uVar8 * 0x4000) + 1U == (ushort)(sVar11 != -1)
           && sVar11 == -1)) {
          *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
               *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) | 0x80;
        }
        else {
          uVar1 = *(ushort *)((uint3)uVar2 + (uint3)uVar8 * 0x4000);
          uVar9 = ~*(ushort *)((uint3)uVar5 + (uint3)uVar8 * 0x4000);
          uVar10 = ~*(ushort *)((uint3)(uVar2 + 0x7de) + (uint3)uVar8 * 0x4000);
          if (*(short *)((uint3)(uVar2 + 2) + (uint3)uVar8 * 0x4000) - uVar10 ==
              (ushort)(uVar1 < uVar9) && uVar1 == uVar9) {
            *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
                 *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) | 8;
            uVar9 = *(ushort *)((uint3)(uVar2 + 2) + (uint3)uVar8 * 0x4000);
            uVar1 = *(ushort *)((uint3)uVar2 + (uint3)uVar8 * 0x4000);
            if ((uVar9 - DAT_00f680 != (ushort)(uVar1 < v_nvm_wr_counter) ||
                uVar1 != v_nvm_wr_counter) &&
                (DAT_00f680 <= uVar9 && (uVar9 != DAT_00f680 || uVar1 >= v_nvm_wr_counter))) {
              DAT_00f680 = *(ushort *)((uint3)(uVar2 + 2) + (uint3)uVar8 * 0x4000);
              v_nvm_wr_counter = *(ushort *)((uint3)uVar2 + (uint3)uVar8 * 0x4000);
              if ((*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) & 4) == 0) {
                v_nvm_flags = v_nvm_flags & 0xff7f;
              }
              else {
                v_nvm_flags = v_nvm_flags | 0x80;
              }
            }
            if (((*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) & 2) != 0) &&
               (uVar1 = *(ushort *)((uint3)(uVar2 + 2) + (uint3)uVar8 * 0x4000),
               uVar3 = *(ushort *)((uint3)uVar2 + (uint3)uVar8 * 0x4000),
               (uVar1 - DAT_00f684 != (ushort)(uVar3 < v_nvm_valid_counter) ||
               uVar3 != v_nvm_valid_counter) &&
               (DAT_00f684 <= uVar1 && (uVar1 != DAT_00f684 || uVar3 >= v_nvm_valid_counter)))) {
              uVar9 = *(ushort *)((uint3)uVar2 + (uint3)uVar8 * 0x4000);
              uVar10 = *(ushort *)((uint3)(uVar2 + 2) + (uint3)uVar8 * 0x4000);
              goto LAB_0e089c;
            }
          }
          else {
            uVar1 = *(ushort *)((uint3)uVar2 + (uint3)uVar8 * 0x4000);
            uVar6 = v_nvm_prev_counter + 1;
            uVar7 = DAT_00f688 + (ushort)(0xfffe < v_nvm_prev_counter);
            if (*(short *)((uint3)(uVar2 + 2) + (uint3)uVar8 * 0x4000) - uVar7 !=
                (ushort)(uVar1 < uVar6) || uVar1 != uVar6) {
              uVar1 = (PSW & 8) >> 3 ^ 1;
              PSW = PSW & 0xffbf | uVar1 << 6;
              if (uVar1 != 0) {
                uVar1 = *(ushort *)((uint3)uVar5 + (uint3)uVar8 * 0x4000);
                if ((*(short *)((uint3)(uVar2 + 0x7de) + (uint3)uVar8 * 0x4000) -
                     (DAT_00f68c - (ushort)(v_nvm_prev_counter_cpl == 0)) ==
                     (ushort)(uVar1 < v_nvm_prev_counter_cpl - 1U) &&
                     uVar1 == v_nvm_prev_counter_cpl - 1U) ||
                   (uVar1 = *(ushort *)((uint3)uVar5 + (uint3)uVar8 * 0x4000),
                   *(short *)((uint3)(uVar2 + 0x7de) + (uint3)uVar8 * 0x4000) - ~uVar7 ==
                   (ushort)(uVar1 < ~uVar6) && uVar1 == ~uVar6)) {
                  *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
                       *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) | 0x20;
                  if ((uVar10 - DAT_00f680 != (ushort)(uVar9 < v_nvm_wr_counter) ||
                      uVar9 != v_nvm_wr_counter) &&
                      (DAT_00f680 <= uVar10 && (uVar10 != DAT_00f680 || uVar9 >= v_nvm_wr_counter)))
                  {
                    v_nvm_wr_counter = uVar9;
                    DAT_00f680 = uVar10;
                    if ((*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) & 4) == 0) {
                      v_nvm_flags = v_nvm_flags & 0xff7f;
                    }
                    else {
                      v_nvm_flags = v_nvm_flags | 0x80;
                    }
                  }
                  if (((*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) & 2) != 0) &&
                     ((uVar10 - DAT_00f684 != (ushort)(uVar9 < v_nvm_valid_counter) ||
                      uVar9 != v_nvm_valid_counter) &&
                      (DAT_00f684 <= uVar10 &&
                      (uVar10 != DAT_00f684 || uVar9 >= v_nvm_valid_counter)))) goto LAB_0e089c;
                }
                goto LAB_0e089e;
              }
            }
            *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
                 *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) | 0x10;
            uVar9 = *(ushort *)((uint3)(uVar2 + 2) + (uint3)uVar8 * 0x4000);
            uVar1 = *(ushort *)((uint3)uVar2 + (uint3)uVar8 * 0x4000);
            if ((uVar9 - DAT_00f680 != (ushort)(uVar1 < v_nvm_wr_counter) ||
                uVar1 != v_nvm_wr_counter) &&
                (DAT_00f680 <= uVar9 && (uVar9 != DAT_00f680 || uVar1 >= v_nvm_wr_counter))) {
              DAT_00f680 = *(ushort *)((uint3)(uVar2 + 2) + (uint3)uVar8 * 0x4000);
              v_nvm_wr_counter = *(ushort *)((uint3)uVar2 + (uint3)uVar8 * 0x4000);
              if ((*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) & 4) == 0) {
                v_nvm_flags = v_nvm_flags & 0xff7f;
              }
              else {
                v_nvm_flags = v_nvm_flags | 0x80;
              }
            }
            if (((*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) & 2) != 0) &&
               (uVar1 = *(ushort *)((uint3)(uVar2 + 2) + (uint3)uVar8 * 0x4000),
               uVar3 = *(ushort *)((uint3)uVar2 + (uint3)uVar8 * 0x4000),
               (uVar1 - DAT_00f684 != (ushort)(uVar3 < v_nvm_valid_counter) ||
               uVar3 != v_nvm_valid_counter) &&
               (DAT_00f684 <= uVar1 && (uVar1 != DAT_00f684 || uVar3 >= v_nvm_valid_counter)))) {
              uVar9 = *(ushort *)((uint3)uVar2 + (uint3)uVar8 * 0x4000);
              uVar10 = *(ushort *)((uint3)(uVar2 + 2) + (uint3)uVar8 * 0x4000);
LAB_0e089c:
              DAT_00f684 = uVar10;
              v_nvm_valid_counter = uVar9;
              v_nvm_flags = v_nvm_flags | 0x100;
              v_nvm_slot_ptr = uVar2;
              v_nvm_slot_page = uVar8;
            }
          }
LAB_0e089e:
          DAT_00f688 = *(short *)((uint3)(uVar2 + 2) + (uint3)uVar8 * 0x4000);
          v_nvm_prev_counter = *(ushort *)((uint3)uVar2 + (uint3)uVar8 * 0x4000);
          v_nvm_prev_counter_cpl = *(short *)((uint3)uVar5 + (uint3)uVar8 * 0x4000);
          DAT_00f68c = *(short *)((uint3)(uVar2 + 0x7de) + (uint3)uVar8 * 0x4000);
        }
        if (*(short *)((uint3)(uVar2 + 0x7d6) + (uint3)uVar8 * 0x4000) == 0x383c) {
          v_nvm_flags = v_nvm_flags & 0xf7ff;
        }
        else if (*(short *)((uint3)(uVar2 + 0x7d6) + (uint3)uVar8 * 0x4000) == 0x7c3e) {
          v_nvm_flags = v_nvm_flags | 0x800;
        }
      }
      uVar12 = uVar12 + 1;
    } while (uVar12 < param_4);
  }
  return;
}


/* ---- disassembly ----
0e0600  mov [-r0],r9
0e0602  mov [-r0],r8
0e0604  mov [-r0],r7
0e0606  mov [-r0],r6
0e0608  mov [-r0],r14
0e060a  mov [-r0],r13
0e060c  mov [-r0],r12
0e060e  bclr 0xfd84.0xb
0e0610  mov r7,#0x0
0e0612  cmp r15,#0x0
0e0614  jmpa cc_ULE,0x0e08ee
0e0618  LAB_0e0618: mov r6,r7
0e061a  shl r6,#0xb
0e061c  mov r12,#0x0
0e061e  mov r8,[r0+#0x2]
0e0622  mov r9,[r0+#0x4]
0e0626  add r8,r6
0e0628  addc r9,r12
0e062a  mov [-r0],r8
0e062c  shr r8,#0xe
0e062e  shl r9,#0x2
0e0630  or r9,r8
0e0632  mov r8,[r0+]
0e0634  and r8,#0x3fff
0e0638  movb RL1,#0x0
0e063a  mov r6,[r0]
0e063c  add r6,r7
0e063e  movb [r6],RL1
0e0640  mov [-r0],r15
0e0642  mov r12,r8
0e0644  mov r13,r9
0e0646  mov r14,#0x800
0e064a  calls 0x0e05bc
0e064e  mov r15,[r0+]
0e0650  cmp r4,#0x0
0e0652  jmpr cc_NE,0x0e065e
0e0654  movb RL1,[r6]
0e0656  bset r1.0x0
0e0658  movb [r6],RL1
0e065a  jmpa cc_UC,0x0e08e6
0e065e  LAB_0e065e: mov r12,r8
0e0660  mov r13,r9
0e0662  add r12,#0x7da
0e0666  extp r13, #0x1
0e0668  mov r14,[r12]
0e066a  cmp r14,#0x10
0e066e  jmpr cc_ULE,0x0e06b2
0e0670  extp r13, #0x1
0e0672  mov r14,[r12]
0e0674  cmp r14,#0x7d6
0e0678  jmpr cc_UGT,0x0e06b2
0e067a  mov [-r0],r15
0e067c  mov r14,r12
0e067e  mov r1,r13
0e0680  mov r12,r8
0e0682  mov r13,r9
0e0684  extp r1, #0x1
0e0686  mov r14,[r14]
0e0688  calls 0x0e0000
0e068c  extp r9, #0x1
0e068e  mov r12,[r8+#0x7e2]
0e0692  mov r15,[r0+]
0e0694  cmp r4,r12
0e0696  jmpr cc_EQ,0x0e06ac
0e0698  extp r9, #0x1
0e069a  mov r12,[r8+#0xe]
0e069e  cmp r12,#0xffff
0e06a2  jmpr cc_NE,0x0e06b2
0e06a4  movb RL1,[r6]
0e06a6  bset r1.0x2
0e06a8  movb [r6],RL1
0e06aa  jmpr cc_UC,0x0e06b2
0e06ac  LAB_0e06ac: movb RL1,[r6]
0e06ae  bset r1.0x1
0e06b0  movb [r6],RL1
0e06b2  LAB_0e06b2: extp r9, #0x2
0e06b4  mov r13,[r8+#0x2]
0e06b8  mov r12,[r8]
0e06ba  sub r12,#0xffff
0e06be  subc r13,#0xffff
0e06c2  jmpa cc_EQ,0x0e08be
0e06c6  mov r12,r8
0e06c8  mov r13,r9
0e06ca  add r12,#0x7dc
0e06ce  extp r13, #0x2
0e06d0  mov r1,[r12+#0x2]
0e06d4  mov r14,[r12]
0e06d6  sub r14,#0xffff
0e06da  subc r1,#0xffff
0e06de  jmpa cc_EQ,0x0e08be
0e06e2  extp r9, #0x2
0e06e4  mov r1,[r8+#0x2]
0e06e8  mov r14,[r8]
0e06ea  mov r2,r14
0e06ec  mov r3,r1
0e06ee  extp r13, #0x2
0e06f0  mov r1,[r12+#0x2]
0e06f4  mov r14,[r12]
0e06f6  cpl r14
0e06f8  cpl r1
0e06fa  sub r2,r14
0e06fc  subc r3,r1
0e06fe  jmpr cc_NE,0x0e076e
0e0700  movb RL1,[r6]
0e0702  bset r1.0x3
0e0704  movb [r6],RL1
0e0706  extp r9, #0x2
0e0708  mov r1,[r8+#0x2]
0e070c  mov r14,[r8]
0e070e  sub r14,0xf67e
0e0712  subc r1,0xf680
0e0716  jmpr cc_ULE,0x0e0734
0e0718  extp r9, #0x2
0e071a  mov r1,[r8+#0x2]
0e071e  mov r14,[r8]
0e0720  mov 0xf67e,r14
0e0724  mov 0xf680,r1
0e0728  movb RL2,[r6]
0e072a  jnb r2.0x2,0x0e0732
0e072e  bset 0xfd84.0x7
0e0730  jmpr cc_UC,0x0e0734
0e0732  LAB_0e0732: bclr 0xfd84.0x7
0e0734  LAB_0e0734: movb RL6,[r6]
0e0736  jb r6.0x1,0x0e073e
0e073a  jmpa cc_UC,0x0e089e
0e073e  LAB_0e073e: extp r9, #0x2
0e0740  mov r14,[r8+#0x2]
0e0744  mov r6,[r8]
0e0746  sub r6,0xf682
0e074a  subc r14,0xf684
0e074e  jmpa cc_ULE,0x0e089e
0e0752  extp r9, #0x2
0e0754  mov r14,[r8+#0x2]
0e0758  mov r6,[r8]
0e075a  mov 0xf682,r6
0e075e  mov 0xf684,r14
0e0762  mov 0xf68e,r8
0e0766  mov 0xf690,r9
0e076a  jmpa cc_UC,0x0e089c
0e076e  LAB_0e076e: extp r9, #0x2
0e0770  mov r3,[r8+#0x2]
0e0774  mov r2,[r8]
0e0776  mov r10,0xf686
0e077a  mov r11,0xf688
0e077e  add r10,#0x1
0e0780  addc r11,#0x0
0e0782  sub r2,r10
0e0784  subc r3,r11
0e0786  jmpr cc_EQ,0x0e07c6
0e0788  extp r9, #0x2
0e078a  mov r3,[r8+#0x2]
0e078e  mov r2,[r8]
0e0790  mov r4,r2
0e0792  mov r5,r3
0e0794  mov r2,0xf68a
0e0798  mov r3,0xf68c
0e079c  sub r2,#0x1
0e079e  subc r3,#0x0
0e07a0  mov [-r0],r5
0e07a2  mov [-r0],r15
0e07a4  mov r5,r2
0e07a6  mov r15,r3
0e07a8  cpl r5
0e07aa  cpl r15
0e07ac  mov [-r0],r7
0e07ae  mov r7,r4
0e07b0  mov r4,[r0+#0x4]
0e07b4  sub r7,r5
0e07b6  subc r4,r15
0e07b8  bmovn 0xff10.0x6,0xff10.0x3
0e07bc  mov r7,[r0+]
0e07be  mov r15,[r0+]
0e07c0  add r0,#0x2
0e07c2  jb 0xff10.0x6,0x0e0830
0e07c6  LAB_0e07c6: movb RL1,[r6]
0e07c8  bset r1.0x4
0e07ca  movb [r6],RL1
0e07cc  extp r9, #0x2
0e07ce  mov r1,[r8+#0x2]
0e07d2  mov r14,[r8]
0e07d4  sub r14,0xf67e
0e07d8  subc r1,0xf680
0e07dc  jmpr cc_ULE,0x0e07fa
0e07de  extp r9, #0x2
0e07e0  mov r1,[r8+#0x2]
0e07e4  mov r14,[r8]
0e07e6  mov 0xf67e,r14
0e07ea  mov 0xf680,r1
0e07ee  movb RL2,[r6]
0e07f0  jnb r2.0x2,0x0e07f8
0e07f4  bset 0xfd84.0x7
0e07f6  jmpr cc_UC,0x0e07fa
0e07f8  LAB_0e07f8: bclr 0xfd84.0x7
0e07fa  LAB_0e07fa: movb RL6,[r6]
0e07fc  jnb r6.0x1,0x0e089e
0e0800  extp r9, #0x2
0e0802  mov r14,[r8+#0x2]
0e0806  mov r6,[r8]
0e0808  sub r6,0xf682
0e080c  subc r14,0xf684
0e0810  jmpa cc_ULE,0x0e089e
0e0814  extp r9, #0x2
0e0816  mov r14,[r8+#0x2]
0e081a  mov r6,[r8]
0e081c  mov 0xf682,r6
0e0820  mov 0xf684,r14
0e0824  mov 0xf68e,r8
0e0828  mov 0xf690,r9
0e082c  jmpa cc_UC,0x0e089c
0e0830  LAB_0e0830: extp r13, #0x2
0e0832  mov r5,[r12+#0x2]
0e0836  mov r4,[r12]
0e0838  sub r4,r2
0e083a  subc r5,r3
0e083c  jmpr cc_EQ,0x0e0850
0e083e  extp r13, #0x2
0e0840  mov r3,[r12+#0x2]
0e0844  mov r2,[r12]
0e0846  cpl r10
0e0848  cpl r11
0e084a  sub r2,r10
0e084c  subc r3,r11
0e084e  jmpr cc_NE,0x0e089e
0e0850  LAB_0e0850: movb RL2,[r6]
0e0852  bset r2.0x5
0e0854  movb [r6],RL2
0e0856  mov r2,r14
0e0858  mov r3,r1
0e085a  sub r2,0xf67e
0e085e  subc r3,0xf680
0e0862  jmpr cc_ULE,0x0e0878
0e0864  mov 0xf67e,r14
0e0868  mov 0xf680,r1
0e086c  movb RL2,[r6]
0e086e  jnb r2.0x2,0x0e0876
0e0872  bset 0xfd84.0x7
0e0874  jmpr cc_UC,0x0e0878
0e0876  LAB_0e0876: bclr 0xfd84.0x7
0e0878  LAB_0e0878: movb RL6,[r6]
0e087a  jnb r6.0x1,0x0e089e
0e087e  mov r6,r14
0e0880  mov r2,r1
0e0882  sub r6,0xf682
0e0886  subc r2,0xf684
0e088a  jmpr cc_ULE,0x0e089e
0e088c  mov 0xf682,r14
0e0890  mov 0xf684,r1
0e0894  mov 0xf68e,r8
0e0898  mov 0xf690,r9
0e089c  LAB_0e089c: bset 0xfd84.0x8
0e089e  LAB_0e089e: extp r9, #0x2
0e08a0  mov r14,[r8+#0x2]
0e08a4  mov r6,[r8]
0e08a6  mov 0xf686,r6
0e08aa  mov 0xf688,r14
0e08ae  extp r13, #0x2
0e08b0  mov r1,[r12+]
0e08b2  mov r2,[r12]
0e08b4  mov 0xf68a,r1
0e08b8  mov 0xf68c,r2
0e08bc  jmpr cc_UC,0x0e08c4
0e08be  LAB_0e08be: movb RL1,[r6]
0e08c0  bset r1.0x7
0e08c2  movb [r6],RL1
0e08c4  LAB_0e08c4: mov r12,r8
0e08c6  mov r13,r9
0e08c8  add r12,#0x7d6
0e08cc  extp r13, #0x1
0e08ce  mov r8,[r12]
0e08d0  cmp r8,#0x383c
0e08d4  jmpr cc_NE,0x0e08da
0e08d6  bclr 0xfd84.0xb
0e08d8  jmpr cc_UC,0x0e08e6
0e08da  LAB_0e08da: extp r13, #0x1
0e08dc  mov r8,[r12]
0e08de  cmp r8,#0x7c3e
0e08e2  jmpr cc_NE,0x0e08e6
0e08e4  bset 0xfd84.0xb
0e08e6  LAB_0e08e6: add r7,#0x1
0e08e8  cmp r7,r15
0e08ea  jmpa cc_C,0x0e0618
0e08ee  LAB_0e08ee: add r0,#0x6
0e08f0  mov r6,[r0+]
0e08f2  mov r7,[r0+]
0e08f4  mov r8,[r0+]
0e08f6  mov r9,[r0+]
0e08f8  rets
*/
