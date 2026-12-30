// sens_vref_diag @ 0dae54  (732 bytes)

/* 10 ms (task 0x0E, /0xF1F0E): monitors 5V sensor references VREF1 (0xF91A->0xD470) & VREF2
   (0xF91C) range + step noise -> DTC 0x3F & 0x40 via 0ae28c */

void sens_vref_diag(void)

{
  undefined2 uVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  undefined2 uVar5;
  byte bVar6;
  short sVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  
  cVar4 = DAT_00e389;
  DAT_00e389 = cVar4 + -1;
  cVar4 = DAT_00e389;
  if (cVar4 == '\0') {
    DAT_00e389 = DAT_0f1f0e;
    uVar8 = v_vid_o2_flags;
    v_vid_o2_flags = uVar8 & 0xfffe;
    uVar8 = v_vid_o2_flags;
    v_vid_o2_flags = uVar8 & 0xfffd;
    uVar8 = DAT_00f91a;
    v_adc_vref1 = uVar8 & 0x3ff;
    uVar9 = 0x10;
    if (DAT_0f216c < (uVar8 & 0x3ff)) {
      uVar8 = v_sens_pwr_flags;
      v_sens_pwr_flags = uVar8 | 0x400;
      uVar9 = 0x11;
    }
    else {
      uVar8 = v_adc_vref1;
      if (uVar8 < DAT_0f216e) {
        uVar8 = v_sens_pwr_flags;
        v_sens_pwr_flags = uVar8 | 0x400;
        uVar9 = 0x12;
      }
      else {
        uVar1 = v_adc_vref1;
        uVar5 = DAT_00e4ea;
        sVar7 = lib_sub_u16_sat_s16(uVar1,uVar5);
        uVar1 = DAT_00e4ee;
        if (sVar7 < 0) {
          sVar7 = -sVar7;
        }
        uVar8 = lib_lerp_u16(uVar1,sVar7,DAT_0f2176);
        DAT_00e4ee = uVar8;
        if (DAT_0f216a < uVar8) {
          uVar8 = v_sens_pwr_flags;
          v_sens_pwr_flags = uVar8 | 0x400;
          uVar9 = 0x14;
        }
        else {
          uVar8 = v_sens_pwr_flags;
          v_sens_pwr_flags = uVar8 & 0xfbff;
        }
      }
    }
    uVar8 = v_adc_vref1;
    bVar6 = (byte)(uVar8 >> 2);
    bVar2 = DAT_00e385;
    bVar3 = DAT_00e385;
    if (bVar6 == bVar3 || bVar6 < bVar2) {
      DAT_00e385 = bVar6;
    }
    bVar2 = DAT_00e387;
    if (bVar2 <= bVar6) {
      DAT_00e387 = bVar6;
    }
    uVar1 = v_adc_vref1;
    DAT_00e4ea = uVar1;
    *(ushort *)((uint3)((ushort)PTR_DAT_092592 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_092592 & 0x3fff) + 0xf0000) & 0xffef |
         (uVar9 >> 4) << 4;
    if ((uVar9 >> 4 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_092592 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((uVar9 & 0xf) != 0)))) {
      obd_fault_report_deb(0x3f,uVar9,DAT_0f174e,DAT_0f17a4,1);
    }
    uVar8 = PSW;
    uVar9 = PSW;
    PSW = uVar9 & 0xffbf | ((uVar8 & 8) >> 3 ^ 1) << 6;
    uVar9 = PSW;
    uVar8 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar8 & 0xefff | ((uVar9 & 0x40) >> 6) << 0xc;
    uVar10 = 0;
    uVar8 = DAT_00f91c;
    DAT_00d472 = uVar8 & 0x3ff;
    uVar9 = v_vid_o2_flags;
    if ((uVar9 & 2) == 0) {
      uVar10 = 0x10;
      if (DAT_0f2172 < (uVar8 & 0x3ff)) {
        uVar8 = v_sens_pwr_flags;
        v_sens_pwr_flags = uVar8 | 0x800;
        uVar10 = 0x11;
      }
      else {
        uVar8 = DAT_00d472;
        if (uVar8 < DAT_0f2174) {
          uVar8 = v_sens_pwr_flags;
          v_sens_pwr_flags = uVar8 | 0x800;
          uVar10 = 0x12;
        }
        else {
          uVar1 = DAT_00d472;
          uVar5 = DAT_00e4ec;
          sVar7 = lib_sub_u16_sat_s16(uVar1,uVar5);
          uVar1 = DAT_00e4f0;
          if (sVar7 < 0) {
            sVar7 = -sVar7;
          }
          uVar8 = lib_lerp_u16(uVar1,sVar7,DAT_0f2176);
          DAT_00e4f0 = uVar8;
          if (DAT_0f2170 < uVar8) {
            uVar8 = v_sens_pwr_flags;
            v_sens_pwr_flags = uVar8 | 0x800;
            uVar10 = 0x14;
          }
          else {
            uVar8 = v_sens_pwr_flags;
            v_sens_pwr_flags = uVar8 & 0xf7ff;
          }
        }
      }
      uVar8 = DAT_00d472;
      bVar6 = (byte)(uVar8 >> 2);
      bVar2 = DAT_00e386;
      bVar3 = DAT_00e386;
      if (bVar6 == bVar3 || bVar6 < bVar2) {
        DAT_00e386 = bVar6;
      }
      bVar2 = DAT_00e388;
      if (bVar2 <= bVar6) {
        DAT_00e388 = bVar6;
      }
      uVar1 = DAT_00d472;
      DAT_00e4ec = uVar1;
    }
    *(ushort *)((uint3)((ushort)PTR_DAT_09259c & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_09259c & 0x3fff) + 0xf0000) & 0xffef |
         (uVar10 >> 4) << 4;
    if ((uVar10 >> 4 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_09259c & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((uVar10 & 0xf) != 0)))) {
      obd_fault_report_deb(0x40,uVar10,DAT_0f174f,DAT_0f17a5,1);
    }
    uVar1 = PSW;
    uVar8 = PSW;
    uVar9 = PSW;
    PSW = uVar9 & 0xffbf | ((uVar8 & 8) >> 3 ^ 1) << 6;
    uVar1 = v_sens_pwr_flags;
    uVar9 = PSW;
    uVar8 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar8 & 0xdfff | ((uVar9 & 0x40) >> 6) << 0xd;
    uVar1 = v_sens_pwr_flags;
    uVar8 = v_sens_pwr_flags;
    uVar9 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar9 & 0xffef | ((uVar8 & 0x800) >> 0xb) << 4;
    uVar8 = v_sens_pwr_flags;
    if (((uVar8 & 0x8000) == 0) && (uVar8 = v_sens_pwr_flags, (uVar8 & 0x2000) != 0)) {
      uVar8 = v_imm_sec_flags;
      v_imm_sec_flags = uVar8 | 0x400;
      DAT_00e7c9 = 2;
      DAT_00e7ca = 3;
    }
    uVar1 = v_sens_pwr_flags;
    uVar8 = v_sens_pwr_flags;
    uVar9 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar9 & 0xffdf | ((uVar8 & 0x400) >> 10) << 5;
    uVar8 = v_sens_pwr_flags;
    if (((uVar8 & 0x4000) == 0) && (uVar8 = v_sens_pwr_flags, (uVar8 & 0x1000) != 0)) {
      uVar8 = v_imm_sec_flags;
      v_imm_sec_flags = uVar8 | 0x800;
      DAT_00e7cb = 2;
      DAT_00e7cc = 3;
    }
    uVar1 = v_sens_pwr_flags;
    uVar8 = v_sens_pwr_flags;
    uVar9 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar9 & 0xffbf | ((uVar8 & 0x800) >> 0xb) << 6;
    uVar8 = v_sens_pwr_flags;
    if (((uVar8 & 0x8000) == 0) && (uVar8 = v_sens_pwr_flags, (uVar8 & 0x2000) != 0)) {
      uVar8 = v_imm_sec_flags;
      v_imm_sec_flags = uVar8 | 0x1000;
      DAT_00e7cd = 2;
      DAT_00e7ce = 3;
    }
    uVar1 = v_sens_pwr_flags;
    uVar8 = v_sens_pwr_flags;
    uVar9 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar9 & 0xff7f | ((uVar8 & 0x400) >> 10) << 7;
    uVar8 = v_sens_pwr_flags;
    if (((uVar8 & 0x4000) == 0) && (uVar8 = v_sens_pwr_flags, (uVar8 & 0x1000) != 0)) {
      uVar8 = v_imm_sec_flags;
      v_imm_sec_flags = uVar8 | 0x2000;
      DAT_00e7cf = 2;
      DAT_00e7d0 = 3;
    }
    uVar1 = v_sens_pwr_flags;
    uVar8 = v_sens_pwr_flags;
    uVar9 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar9 & 0xfeff | ((uVar8 & 0x400) >> 10) << 8;
    uVar8 = v_sens_pwr_flags;
    if (((uVar8 & 0x4000) == 0) && (uVar8 = v_sens_pwr_flags, (uVar8 & 0x1000) != 0)) {
      uVar8 = v_imm_sec_flags;
      v_imm_sec_flags = uVar8 | 0x4000;
      DAT_00e7d1 = 2;
      DAT_00e7d2 = 3;
    }
    uVar1 = v_sens_pwr_flags;
    uVar8 = v_sens_pwr_flags;
    uVar9 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar9 & 0xbfff | ((uVar8 & 0x1000) >> 0xc) << 0xe;
    uVar1 = v_sens_pwr_flags;
    uVar8 = v_sens_pwr_flags;
    uVar9 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar9 & 0x7fff | ((uVar8 & 0x2000) >> 0xd) << 0xf;
    uVar1 = v_sens_pwr_flags;
    uVar1 = v_sens_pwr_flags;
    uVar1 = v_sens_pwr_flags;
    uVar9 = PSW;
    uVar8 = v_sens_pwr_flags;
    v_sens_pwr_flags = uVar8 & 0xfdff | ((uVar9 & 2) >> 1) << 9;
  }
  return;
}


/* ---- disassembly ----
0dae54  mov [-r0],r9
0dae56  mov [-r0],r8
0dae58  mov [-r0],r7
0dae5a  mov [-r0],r6
0dae5c  addb 0xe389,0xff1e
0dae60  movb RL4,0xe389
0dae64  cmpb RL4,#0x0
0dae66  jmpa cc_NE,0x0db126
0dae6a  movb RL5,0x1f0e
0dae6e  movb 0xe389,RL5
0dae72  bclr 0xfd88.0x0
0dae74  bclr 0xfd88.0x1
0dae76  mov r4,0xf91a
0dae7a  and r4,#0x3ff
0dae7e  mov 0xd470,r4
0dae82  mov r9,#0x10
0dae86  cmp r4,0x216c
0dae8a  jmpr cc_ULE,0x0dae94
0dae8c  bset 0xfd86.0xa
0dae8e  mov r9,#0x11
0dae92  jmpr cc_UC,0x0daee2
0dae94  LAB_0dae94: mov r4,0xd470
0dae98  cmp r4,0x216e
0dae9c  jmpr cc_NC,0x0daea6
0dae9e  bset 0xfd86.0xa
0daea0  mov r9,#0x12
0daea4  jmpr cc_UC,0x0daee2
0daea6  LAB_0daea6: mov r12,0xd470
0daeaa  mov r13,0xe4ea
0daeae  calls 0x098ffa
0daeb2  mov r8,r4
0daeb4  mov r12,0xe4ee
0daeb8  cmp r8,#0x0
0daeba  jmpr cc_SGE,0x0daec4
0daebc  jmpr cc_UC,0x0daebe
0daebe  LAB_0daebe: mov r13,r8
0daec0  neg r13
0daec2  jmpr cc_UC,0x0daec6
0daec4  LAB_0daec4: mov r13,r8
0daec6  LAB_0daec6: mov r14,0x2176
0daeca  calls 0x098580
0daece  mov 0xe4ee,r4
0daed2  cmp r4,0x216a
0daed6  jmpr cc_ULE,0x0daee0
0daed8  bset 0xfd86.0xa
0daeda  mov r9,#0x14
0daede  jmpr cc_UC,0x0daee2
0daee0  LAB_0daee0: bclr 0xfd86.0xa
0daee2  LAB_0daee2: mov r4,0xd470
0daee6  shr r4,#0x2
0daee8  movb RL6,RL4
0daeea  cmpb RL6,0xe385
0daeee  jmpr cc_ULE,0x0daef4
0daef0  jmpr cc_UC,0x0daef2
0daef2  LAB_0daef2: jmpr cc_UC,0x0daef8
0daef4  LAB_0daef4: movb 0xe385,RL6
0daef8  LAB_0daef8: cmpb RL6,0xe387
0daefc  jmpr cc_NC,0x0daf02
0daefe  jmpr cc_UC,0x0daf00
0daf00  LAB_0daf00: jmpr cc_UC,0x0daf06
0daf02  LAB_0daf02: movb 0xe387,RL6
0daf06  LAB_0daf06: mov r4,0xd470
0daf0a  mov 0xe4ea,r4
0daf0e  mov r5,#0x10
0daf12  and r5,r9
0daf14  shr r5,#0x4
0daf16  mov r2,0x6592
0daf1a  and r5,#0x1
0daf1c  shl r5,#0x4
0daf1e  mov r3,[r2]
0daf20  and r3,#0xffef
0daf24  or r3,r5
0daf26  shr r5,#0x4
0daf28  mov [r2],r3
0daf2a  cmp r5,#0x0
0daf2c  jmpr cc_EQ,0x0daf6c
0daf2e  jmpr cc_UC,0x0daf30
0daf30  LAB_0daf30: mov r4,0x6592
0daf34  mov r5,[r4]
0daf36  jnb r5.0x9,0x0daf4a
0daf3a  jmpr cc_UC,0x0daf3c
0daf3c  LAB_0daf3c: mov r4,#0xf
0daf3e  and r4,r9
0daf40  cmp r4,#0x0
0daf42  jmpr cc_NE,0x0daf4a
0daf44  jmpr cc_UC,0x0daf46
0daf46  LAB_0daf46: movb RL4,#0x0
0daf48  jmpr cc_UC,0x0daf68
0daf4a  LAB_0daf4a: mov r4,#0x1
0daf4c  mov [-r0],r4
0daf4e  mov r12,#0x3f
0daf52  mov r13,r9
0daf54  movbz r14,0x174e
0daf58  movbz r15,0x17a4
0daf5c  calls 0x0ae28c
0daf60  add r0,#0x2
0daf62  movb RL4,#0x0
0daf64  bmov r4.0x0,0xff10.0x6
0daf68  LAB_0daf68: movbs r4,RL4
0daf6a  jmpr cc_UC,0x0daf78
0daf6c  LAB_0daf6c: mov r4,0x6592
0daf70  mov r5,[r4]
0daf72  shr r5,#0x8
0daf74  and r5,#0x1
0daf76  mov r4,r5
0daf78  LAB_0daf78: cmp r4,#0x0
0daf7a  bmovn 0xff10.0x6,0xff10.0x3
0daf7e  bmov 0xfd86.0xc,0xff10.0x6
0daf82  mov r9,#0x0
0daf84  mov r4,0xf91c
0daf88  and r4,#0x3ff
0daf8c  mov 0xd472,r4
0daf90  jb 0xfd88.0x1,0x0db020
0daf94  mov r9,#0x10
0daf98  cmp r4,0x2172
0daf9c  jmpr cc_ULE,0x0dafa6
0daf9e  bset 0xfd86.0xb
0dafa0  mov r9,#0x11
0dafa4  jmpr cc_UC,0x0daff4
0dafa6  LAB_0dafa6: mov r4,0xd472
0dafaa  cmp r4,0x2174
0dafae  jmpr cc_NC,0x0dafb8
0dafb0  bset 0xfd86.0xb
0dafb2  mov r9,#0x12
0dafb6  jmpr cc_UC,0x0daff4
0dafb8  LAB_0dafb8: mov r12,0xd472
0dafbc  mov r13,0xe4ec
0dafc0  calls 0x098ffa
0dafc4  mov r7,r4
0dafc6  mov r12,0xe4f0
0dafca  cmp r7,#0x0
0dafcc  jmpr cc_SGE,0x0dafd6
0dafce  jmpr cc_UC,0x0dafd0
0dafd0  LAB_0dafd0: mov r13,r7
0dafd2  neg r13
0dafd4  jmpr cc_UC,0x0dafd8
0dafd6  LAB_0dafd6: mov r13,r7
0dafd8  LAB_0dafd8: mov r14,0x2176
0dafdc  calls 0x098580
0dafe0  mov 0xe4f0,r4
0dafe4  cmp r4,0x2170
0dafe8  jmpr cc_ULE,0x0daff2
0dafea  bset 0xfd86.0xb
0dafec  mov r9,#0x14
0daff0  jmpr cc_UC,0x0daff4
0daff2  LAB_0daff2: bclr 0xfd86.0xb
0daff4  LAB_0daff4: mov r4,0xd472
0daff8  shr r4,#0x2
0daffa  movb RL6,RL4
0daffc  cmpb RL6,0xe386
0db000  jmpr cc_ULE,0x0db006
0db002  jmpr cc_UC,0x0db004
0db004  LAB_0db004: jmpr cc_UC,0x0db00a
0db006  LAB_0db006: movb 0xe386,RL6
0db00a  LAB_0db00a: cmpb RL6,0xe388
0db00e  jmpr cc_NC,0x0db014
0db010  jmpr cc_UC,0x0db012
0db012  LAB_0db012: jmpr cc_UC,0x0db018
0db014  LAB_0db014: movb 0xe388,RL6
0db018  LAB_0db018: mov r4,0xd472
0db01c  mov 0xe4ec,r4
0db020  LAB_0db020: mov r4,#0x10
0db024  and r4,r9
0db026  shr r4,#0x4
0db028  mov r5,0x659c
0db02c  and r4,#0x1
0db02e  shl r4,#0x4
0db030  mov r2,[r5]
0db032  and r2,#0xffef
0db036  or r2,r4
0db038  shr r4,#0x4
0db03a  mov [r5],r2
0db03c  cmp r4,#0x0
0db03e  jmpr cc_EQ,0x0db07e
0db040  jmpr cc_UC,0x0db042
0db042  LAB_0db042: mov r4,0x659c
0db046  mov r5,[r4]
0db048  jnb r5.0x9,0x0db05c
0db04c  jmpr cc_UC,0x0db04e
0db04e  LAB_0db04e: mov r4,#0xf
0db050  and r4,r9
0db052  cmp r4,#0x0
0db054  jmpr cc_NE,0x0db05c
0db056  jmpr cc_UC,0x0db058
0db058  LAB_0db058: movb RL4,#0x0
0db05a  jmpr cc_UC,0x0db07a
0db05c  LAB_0db05c: mov r4,#0x1
0db05e  mov [-r0],r4
0db060  mov r12,#0x40
0db064  mov r13,r9
0db066  movbz r14,0x174f
0db06a  movbz r15,0x17a5
0db06e  calls 0x0ae28c
0db072  add r0,#0x2
0db074  movb RL4,#0x0
0db076  bmov r4.0x0,0xff10.0x6
0db07a  LAB_0db07a: movbs r4,RL4
0db07c  jmpr cc_UC,0x0db08a
0db07e  LAB_0db07e: mov r4,0x659c
0db082  mov r5,[r4]
0db084  shr r5,#0x8
0db086  and r5,#0x1
0db088  mov r4,r5
0db08a  LAB_0db08a: cmp r4,#0x0
0db08c  bmovn 0xff10.0x6,0xff10.0x3
0db090  bmov 0xfd86.0xd,0xff10.0x6
0db094  bmov 0xfd86.0x4,0xfd86.0xb
0db098  jb 0xfd86.0xf,0x0db0ae
0db09c  jnb 0xfd86.0xd,0x0db0ae
0db0a0  bset 0xfdfe.0xa
0db0a2  movb RL4,#0x2
0db0a4  movb 0xe7c9,RL4
0db0a8  movb RL5,#0x3
0db0aa  movb 0xe7ca,RL5
0db0ae  LAB_0db0ae: bmov 0xfd86.0x5,0xfd86.0xa
0db0b2  jb 0xfd86.0xe,0x0db0c8
0db0b6  jnb 0xfd86.0xc,0x0db0c8
0db0ba  bset 0xfdfe.0xb
0db0bc  movb RL4,#0x2
0db0be  movb 0xe7cb,RL4
0db0c2  movb RL5,#0x3
0db0c4  movb 0xe7cc,RL5
0db0c8  LAB_0db0c8: bmov 0xfd86.0x6,0xfd86.0xb
0db0cc  jb 0xfd86.0xf,0x0db0e2
0db0d0  jnb 0xfd86.0xd,0x0db0e2
0db0d4  bset 0xfdfe.0xc
0db0d6  movb RL4,#0x2
0db0d8  movb 0xe7cd,RL4
0db0dc  movb RL5,#0x3
0db0de  movb 0xe7ce,RL5
0db0e2  LAB_0db0e2: bmov 0xfd86.0x7,0xfd86.0xa
0db0e6  jb 0xfd86.0xe,0x0db0fc
0db0ea  jnb 0xfd86.0xc,0x0db0fc
0db0ee  bset 0xfdfe.0xd
0db0f0  movb RL4,#0x2
0db0f2  movb 0xe7cf,RL4
0db0f6  movb RL5,#0x3
0db0f8  movb 0xe7d0,RL5
0db0fc  LAB_0db0fc: bmov 0xfd86.0x8,0xfd86.0xa
0db100  jb 0xfd86.0xe,0x0db116
0db104  jnb 0xfd86.0xc,0x0db116
0db108  bset 0xfdfe.0xe
0db10a  movb RL4,#0x2
0db10c  movb 0xe7d1,RL4
0db110  movb RL5,#0x3
0db112  movb 0xe7d2,RL5
0db116  LAB_0db116: bmov 0xfd86.0xe,0xfd86.0xc
0db11a  bmov 0xfd86.0xf,0xfd86.0xd
0db11e  bcmp 0xfd86.0xc,0xfd86.0xd
0db122  bmov 0xfd86.0x9,0xff10.0x1
0db126  LAB_0db126: mov r6,[r0+]
0db128  mov r7,[r0+]
0db12a  mov r8,[r0+]
0db12c  mov r9,[r0+]
0db12e  rets
*/
