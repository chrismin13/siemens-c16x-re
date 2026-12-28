// nvm_calram_patch_restore @ 09b46c  (138 bytes)

/* CORRECTS nvm_calram_patch_restore in 03_099.tsv: patch list is at PROGRAM 0x908A4 (DPP2 0x88A4,
   NOT cal 0x708A4!): 9 (ram,len) records covering 0xC300..0xC735 (0x3E6 B), restored from 0x7F004
   after length (0x7F000) and CRC-16 (0x7F002) check */

void nvm_calram_patch_restore(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  short sVar6;
  ushort uVar7;
  
  sVar6 = 0;
  if (DAT_00f000 != -1) {
    uVar7 = 0x88a4;
    sVar4 = c_cru_overspeed_thr;
    while (sVar4 != 0) {
      sVar6 = sVar6 + *(short *)((uint3)(uVar7 + 2 & 0x3fff) + 0x70000);
      uVar7 = uVar7 + 4;
      sVar4 = *(short *)((uint3)(uVar7 & 0x3fff) + 0x70000);
    }
    if ((DAT_00f000 != sVar6) || (sVar4 = nvm_crc16_far(0x3004,0x1f,sVar6), DAT_00f002 != sVar4)) {
      sVar6 = 0;
    }
  }
  if (sVar6 != 0) {
    uVar7 = (ushort)&DAT_07f004;
    uVar3 = 7;
    uVar5 = 0x88a4;
    sVar6 = c_cru_overspeed_thr;
    while (sVar6 != 0) {
      uVar2 = *(ushort *)((uint3)(uVar5 & 0x3fff) + 0x70000);
      for (sVar6 = *(short *)((uint3)(uVar5 + 2 & 0x3fff) + 0x70000); sVar6 != 0; sVar6 = sVar6 + -1
          ) {
        *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
             *(undefined1 *)((uint3)uVar7 + (uint3)uVar3 * 0x10000);
        uVar2 = uVar2 + 1;
        bVar1 = 0xfffe < uVar7;
        uVar7 = uVar7 + 1;
        uVar3 = uVar3 + bVar1;
      }
      uVar5 = uVar5 + 4;
      sVar6 = *(short *)((uint3)(uVar5 & 0x3fff) + 0x70000);
    }
  }
  return;
}


/* ---- disassembly ----
09b46c  mov r13,#0x0
09b46e  mov r12,#0xf000
09b472  mov r14,#0x7
09b474  exts r14, #0x1
09b476  mov r12,[r12]
09b478  cmp r12,#0xffff
09b47c  jmpr cc_EQ,0x09b4c4
09b47e  mov r12,#0x88a4
09b482  mov r14,[r12]
09b484  jmpr cc_EQ,0x09b492
09b486  LAB_09b486: mov r14,[r12+#0x2]
09b48a  add r13,r14
09b48c  add r12,#0x4
09b48e  mov r14,[r12]
09b490  jmpr cc_NE,0x09b486
09b492  LAB_09b492: mov r12,#0xf000
09b496  mov r14,#0x7
09b498  exts r14, #0x1
09b49a  mov r12,[r12]
09b49c  cmp r12,r13
09b49e  jmpr cc_NE,0x09b4c2
09b4a0  mov [-r0],r13
09b4a2  mov r12,#0x3004
09b4a6  mov r13,#0x1f
09b4aa  mov r14,[r0]
09b4ac  calls 0x0e0000
09b4b0  mov r12,r4
09b4b2  mov r13,[r0+]
09b4b4  mov r14,#0xf002
09b4b8  mov r15,#0x7
09b4ba  exts r15, #0x1
09b4bc  mov r14,[r14]
09b4be  cmp r14,r12
09b4c0  jmpr cc_EQ,0x09b4c4
09b4c2  LAB_09b4c2: mov r13,#0x0
09b4c4  LAB_09b4c4: cmp r13,#0x0
09b4c6  jmpr cc_EQ,0x09b4f4
09b4c8  mov r15,#0xf004
09b4cc  mov r1,#0x7
09b4ce  mov r12,#0x88a4
09b4d2  mov r13,[r12]
09b4d4  jmpr cc_EQ,0x09b4f4
09b4d6  LAB_09b4d6: mov r14,[r12]
09b4d8  mov r13,[r12+#0x2]
09b4dc  jmpr cc_EQ,0x09b4ee
09b4de  LAB_09b4de: exts r1, #0x1
09b4e0  movb RL2,[r15]
09b4e2  movb [r14],RL2
09b4e4  add r14,#0x1
09b4e6  add r15,#0x1
09b4e8  addc r1,#0x0
09b4ea  sub r13,#0x1
09b4ec  jmpr cc_NE,0x09b4de
09b4ee  LAB_09b4ee: add r12,#0x4
09b4f0  mov r13,[r12]
09b4f2  jmpr cc_NE,0x09b4d6
09b4f4  LAB_09b4f4: rets
*/
