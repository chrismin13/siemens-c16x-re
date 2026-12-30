// lam_o2_up_period_sm @ 0cfba4  (932 bytes)

/* Called by 0cf564: measures upstream O2 closed-loop switching period & asymmetry vs 2D reference
   map (Caterham 7U1LBA relaxes 0xF19E7..E9/0xF1F10) -> DTC 0x77 */

undefined2 lam_o2_up_period_sm(undefined2 param_1)

{
  undefined1 uVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  undefined2 uVar6;
  short unaff_r8;
  short unaff_r9;
  byte local_12;
  ushort local_10;
  
  uVar6 = 0;
  if ((char)param_1 == '\0') {
    unaff_r8 = -0x31d8;
    unaff_r9 = -0x3ca2;
  }
  if ((*(ushort *)((uint3)(unaff_r8 + 0x82U & 0x3fff) + 0xf0000) & 0x400) != 0) {
    if ((*(ushort *)((uint3)(unaff_r8 + 0x82U & 0x3fff) + 0xf0000) & 0x200) == 0) {
      if ((*(ushort *)((uint3)(unaff_r8 + 0x172U & 0x3fff) + 0xf0000) & 1) == 0) {
        *(ushort *)((uint3)(unaff_r8 + 0x172U & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)(unaff_r8 + 0x172U & 0x3fff) + 0xf0000) | 1;
      }
      else {
        if (((*(short *)((uint3)(unaff_r8 + 0x36U & 0x3fff) + 0xf0000) == 0) &&
            (*(short *)((uint3)(unaff_r8 + 0x3aU & 0x3fff) + 0xf0000) != 0)) &&
           (*(short *)((uint3)(unaff_r8 + 0x196U & 0x3fff) + 0xf0000) < 0)) {
          uVar3 = lib_add_u16_s16_sat_s16
                            (*(undefined2 *)((uint3)(unaff_r8 + 0x38U & 0x3fff) + 0xf0000),
                             *(undefined2 *)((uint3)(unaff_r8 + 0x196U & 0x3fff) + 0xf0000));
          sVar2 = lib_mul_s16_u8_shr8(uVar3,DAT_0f19e7,param_1);
          uVar3 = lib_add_u16_s16_sat_u16
                            (*(undefined1 *)((uint3)(unaff_r8 + 0x87U & 0x3fff) + 0xf0000),
                             sVar2 >> 9);
          *(undefined2 *)((uint3)(unaff_r8 + 0x1a4U & 0x3fff) + 0xf0000) = uVar3;
        }
        else {
          *(ushort *)((uint3)(unaff_r8 + 0x1a4U & 0x3fff) + 0xf0000) =
               (ushort)*(byte *)((uint3)(unaff_r8 + 0x87U & 0x3fff) + 0xf0000);
        }
        uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x18cU & 0x3fff) + 0xf0000),1);
        *(undefined2 *)((uint3)(unaff_r8 + 0x18cU & 0x3fff) + 0xf0000) = uVar3;
        uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x19aU & 0x3fff) + 0xf0000),
                                *(undefined2 *)((uint3)(unaff_r8 + 0x1a2U & 0x3fff) + 0xf0000));
        *(undefined2 *)((uint3)(unaff_r8 + 0x19aU & 0x3fff) + 0xf0000) = uVar3;
        uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x19cU & 0x3fff) + 0xf0000),
                                *(undefined2 *)((uint3)(unaff_r8 + 0x1a4U & 0x3fff) + 0xf0000));
        *(undefined2 *)((uint3)(unaff_r8 + 0x19cU & 0x3fff) + 0xf0000) = uVar3;
        uVar1 = v_rpm_u8;
        uVar3 = v_air_charge;
        uVar3 = lib_map2d_u16_x8y16(0x76d6,uVar1,uVar3);
        uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x19eU & 0x3fff) + 0xf0000),uVar3
                               );
        *(undefined2 *)((uint3)(unaff_r8 + 0x19eU & 0x3fff) + 0xf0000) = uVar3;
        uVar1 = v_rpm_u8;
        uVar3 = v_air_charge;
        uVar3 = lib_map2d_u16_x8y16(0x76ca,uVar1,uVar3);
        uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x1a0U & 0x3fff) + 0xf0000),uVar3
                               );
        *(undefined2 *)((uint3)(unaff_r8 + 0x1a0U & 0x3fff) + 0xf0000) = uVar3;
        if (*(ushort *)((uint3)(unaff_r8 + 0x19cU & 0x3fff) + 0xf0000) <
            *(ushort *)((uint3)(unaff_r8 + 0x19aU & 0x3fff) + 0xf0000)) {
          *(undefined2 *)((uint3)(unaff_r9 + 10U & 0x3fff) + 0xf0000) =
               *(undefined2 *)((uint3)(unaff_r8 + 0x19aU & 0x3fff) + 0xf0000);
          uVar3 = lib_rt_div_u32();
          *(undefined2 *)((uint3)(unaff_r9 + 0xcU & 0x3fff) + 0xf0000) = uVar3;
        }
        else {
          *(undefined2 *)((uint3)(unaff_r9 + 10U & 0x3fff) + 0xf0000) =
               *(undefined2 *)((uint3)(unaff_r8 + 0x19cU & 0x3fff) + 0xf0000);
          uVar3 = lib_rt_div_u32();
          *(undefined2 *)((uint3)(unaff_r9 + 0xcU & 0x3fff) + 0xf0000) = uVar3;
        }
        uVar3 = lib_absdiff_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x19cU & 0x3fff) + 0xf0000),
                                *(undefined2 *)((uint3)(unaff_r8 + 0x19aU & 0x3fff) + 0xf0000));
        *(undefined2 *)((uint3)(unaff_r9 + 0xeU & 0x3fff) + 0xf0000) = uVar3;
      }
      uVar4 = *(ushort *)((uint3)(unaff_r9 + 0xeU & 0x3fff) + 0xf0000);
      if (DAT_0f1dda < *(ushort *)((uint3)(unaff_r8 + 0x18cU & 0x3fff) + 0xf0000)) {
        if ((DAT_0f1f12 < uVar4) && (uVar4 < DAT_0f1f10)) {
          uVar6 = 0xa0;
          *(ushort *)((uint3)(unaff_r8 + 0x172U & 0x3fff) + 0xf0000) =
               *(ushort *)((uint3)(unaff_r8 + 0x172U & 0x3fff) + 0xf0000) & 0xfffb;
        }
        else {
          uVar6 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x18eU & 0x3fff) + 0xf0000),1);
          *(undefined2 *)((uint3)(unaff_r8 + 0x18eU & 0x3fff) + 0xf0000) = uVar6;
          if (*(ushort *)((uint3)(unaff_r8 + 0x18eU & 0x3fff) + 0xf0000) < (ushort)DAT_0f1de0) {
            uVar6 = 4;
            uVar3 = *(undefined2 *)((uint3)(unaff_r8 + 0x18eU & 0x3fff) + 0xf0000);
            local_10 = unaff_r8 + 0x172;
            local_12 = 0;
            do {
              *(undefined1 *)((uint3)(local_10 & 0x3fff) + 0xf0000) = 0;
              local_10 = local_10 + 1;
              local_12 = local_12 + 1;
            } while (local_12 < 0x34);
            *(undefined2 *)((uint3)(unaff_r8 + 0x18eU & 0x3fff) + 0xf0000) = uVar3;
            *(ushort *)((uint3)(unaff_r8 + 0x172U & 0x3fff) + 0xf0000) =
                 *(ushort *)((uint3)(unaff_r8 + 0x172U & 0x3fff) + 0xf0000) | 4;
          }
          else {
            uVar6 = 100;
            *(ushort *)((uint3)(unaff_r8 + 0x172U & 0x3fff) + 0xf0000) =
                 *(ushort *)((uint3)(unaff_r8 + 0x172U & 0x3fff) + 0xf0000) & 0xfffb;
          }
        }
      }
      else {
        uVar4 = lib_rt_div_u32();
        uVar5 = lib_rt_div_u32();
        if (((uVar4 < *(ushort *)((uint3)(unaff_r8 + 0x19aU & 0x3fff) + 0xf0000)) ||
            (uVar5 < *(ushort *)((uint3)(unaff_r8 + 0x19cU & 0x3fff) + 0xf0000))) &&
           (DAT_0f1ddc < *(ushort *)((uint3)(unaff_r8 + 0x18cU & 0x3fff) + 0xf0000))) {
          uVar6 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x18eU & 0x3fff) + 0xf0000),1,
                                  uVar5);
          *(undefined2 *)((uint3)(unaff_r8 + 0x18eU & 0x3fff) + 0xf0000) = uVar6;
          if (*(ushort *)((uint3)(unaff_r8 + 0x18eU & 0x3fff) + 0xf0000) < (ushort)DAT_0f1de0) {
            uVar6 = 8;
            uVar3 = *(undefined2 *)((uint3)(unaff_r8 + 0x18eU & 0x3fff) + 0xf0000);
            local_10 = unaff_r8 + 0x172;
            local_12 = 0;
            do {
              *(undefined1 *)((uint3)(local_10 & 0x3fff) + 0xf0000) = 0;
              local_10 = local_10 + 1;
              local_12 = local_12 + 1;
            } while (local_12 < 0x34);
            *(undefined2 *)((uint3)(unaff_r8 + 0x18eU & 0x3fff) + 0xf0000) = uVar3;
            *(ushort *)((uint3)(unaff_r8 + 0x172U & 0x3fff) + 0xf0000) =
                 *(ushort *)((uint3)(unaff_r8 + 0x172U & 0x3fff) + 0xf0000) | 4;
          }
          else {
            uVar6 = 0x68;
            *(ushort *)((uint3)(unaff_r8 + 0x172U & 0x3fff) + 0xf0000) =
                 *(ushort *)((uint3)(unaff_r8 + 0x172U & 0x3fff) + 0xf0000) & 0xfffb;
          }
        }
      }
    }
    else if ((*(ushort *)((uint3)(unaff_r8 + 0x172U & 0x3fff) + 0xf0000) & 1) != 0) {
      if (*(short *)((uint3)(unaff_r8 + 0x36U & 0x3fff) + 0xf0000) == 0) {
        uVar4 = lib_mul_u16_u8_shr8(*(undefined2 *)((uint3)(unaff_r8 + 0x38U & 0x3fff) + 0xf0000),
                                    DAT_0f19e7);
        uVar3 = lib_add_sat_u16(*(undefined1 *)((uint3)(unaff_r8 + 0x86U & 0x3fff) + 0xf0000),
                                uVar4 >> 9);
        *(undefined2 *)((uint3)(unaff_r8 + 0x1a2U & 0x3fff) + 0xf0000) = uVar3;
      }
      else {
        sVar2 = lib_mul_s16_u8_shr8(*(undefined2 *)((uint3)(unaff_r8 + 0x196U & 0x3fff) + 0xf0000),
                                    DAT_0f19e7,param_1);
        uVar3 = lib_sub_u16_s16_sat_u16
                          (*(undefined1 *)((uint3)(unaff_r8 + 0x86U & 0x3fff) + 0xf0000),sVar2 >> 9)
        ;
        *(undefined2 *)((uint3)(unaff_r8 + 0x1a2U & 0x3fff) + 0xf0000) = uVar3;
      }
    }
  }
  return uVar6;
}


/* ---- disassembly ----
0cfba4  mov [-r0],r12
0cfba6  mov [-r0],r9
0cfba8  mov [-r0],r8
0cfbaa  mov [-r0],r7
0cfbac  mov [-r0],r6
0cfbae  sub r0,#0x8
0cfbb2  mov r6,#0x0
0cfbb4  mov r4,r12
0cfbb6  cmpb RL4,#0x0
0cfbb8  jmpr cc_NE,0x0cfbc2
0cfbba  mov r8,#0xce28
0cfbbe  mov r9,#0xc35e
0cfbc2  LAB_0cfbc2: mov r1,r8
0cfbc4  add r1,#0x82
0cfbc8  mov r4,[r1]
0cfbca  and r4,#0x400
0cfbce  cmp r4,#0x0
0cfbd0  jmpa cc_EQ,0x0cff36
0cfbd4  mov r4,[r1]
0cfbd6  and r4,#0x200
0cfbda  cmp r4,#0x0
0cfbdc  jmpr cc_EQ,0x0cfc42
0cfbde  mov r4,[r8+#0x172]
0cfbe2  and r4,#0x1
0cfbe4  cmp r4,#0x0
0cfbe6  jmpa cc_EQ,0x0cff36
0cfbea  mov r4,[r8+#0x36]
0cfbee  cmp r4,#0x0
0cfbf0  jmpr cc_ULE,0x0cfc1e
0cfbf2  mov r12,[r8+#0x196]
0cfbf6  movbz r13,0x19e7
0cfbfa  calls 0x098e22
0cfbfe  mov [r0+#0x4],r4
0cfc02  ashr r4,#0x9
0cfc04  mov [r0+#0x4],r4
0cfc08  movb RL4,[r8+#0x86]
0cfc0c  movbz r12,RL4
0cfc0e  mov r13,[r0+#0x4]
0cfc12  calls 0x099016
0cfc16  mov [r8+#0x1a2],r4
0cfc1a  jmpa cc_UC,0x0cff36
0cfc1e  LAB_0cfc1e: mov r12,[r8+#0x38]
0cfc22  movbz r13,0x19e7
0cfc26  calls 0x098bee
0cfc2a  mov r7,r4
0cfc2c  shr r7,#0x9
0cfc2e  movb RL4,[r8+#0x86]
0cfc32  movbz r12,RL4
0cfc34  mov r13,r7
0cfc36  calls 0x09854e
0cfc3a  mov [r8+#0x1a2],r4
0cfc3e  jmpa cc_UC,0x0cff36
0cfc42  LAB_0cfc42: mov r4,r8
0cfc44  add r4,#0x172
0cfc48  mov r5,[r4]
0cfc4a  and r5,#0x1
0cfc4c  cmp r5,#0x0
0cfc4e  jmpa cc_EQ,0x0cfdae
0cfc52  mov r4,[r8+#0x36]
0cfc56  cmp r4,#0x0
0cfc58  jmpr cc_NE,0x0cfca2
0cfc5a  mov r4,[r8+#0x3a]
0cfc5e  cmp r4,#0x0
0cfc60  jmpr cc_ULE,0x0cfca2
0cfc62  mov r4,r8
0cfc64  add r4,#0x196
0cfc68  mov r5,[r4]
0cfc6a  cmp r5,#0x0
0cfc6c  jmpr cc_SGE,0x0cfca2
0cfc6e  mov r12,[r8+#0x38]
0cfc72  mov r13,[r8+#0x196]
0cfc76  calls 0x098570
0cfc7a  mov r12,r4
0cfc7c  movbz r13,0x19e7
0cfc80  calls 0x098e22
0cfc84  mov [r0+#0x4],r4
0cfc88  ashr r4,#0x9
0cfc8a  mov [r0+#0x4],r4
0cfc8e  movb RL4,[r8+#0x87]
0cfc92  movbz r12,RL4
0cfc94  mov r13,[r0+#0x4]
0cfc98  calls 0x0984de
0cfc9c  mov [r8+#0x1a4],r4
0cfca0  jmpr cc_UC,0x0cfcac
0cfca2  LAB_0cfca2: movb RL4,[r8+#0x87]
0cfca6  movbz r4,RL4
0cfca8  mov [r8+#0x1a4],r4
0cfcac  LAB_0cfcac: mov r4,r8
0cfcae  add r4,#0x18c
0cfcb2  mov r12,[r4]
0cfcb4  mov r13,#0x1
0cfcb6  calls 0x09854e
0cfcba  mov r5,r8
0cfcbc  add r5,#0x18c
0cfcc0  mov [r5],r4
0cfcc2  mov r4,r8
0cfcc4  add r4,#0x19a
0cfcc8  mov r12,[r4]
0cfcca  mov r13,[r8+#0x1a2]
0cfcce  calls 0x09854e
0cfcd2  mov r5,r8
0cfcd4  add r5,#0x19a
0cfcd8  mov [r5],r4
0cfcda  mov r4,r8
0cfcdc  add r4,#0x19c
0cfce0  mov r12,[r4]
0cfce2  mov r13,[r8+#0x1a4]
0cfce6  calls 0x09854e
0cfcea  mov r5,r8
0cfcec  add r5,#0x19c
0cfcf0  mov [r5],r4
0cfcf2  mov r12,#0x76d6
0cfcf6  movbz r13,0xe2c0
0cfcfa  mov r14,0xd046
0cfcfe  calls 0x097b7c
0cfd02  mov r7,r4
0cfd04  mov r4,r8
0cfd06  add r4,#0x19e
0cfd0a  mov r12,[r4]
0cfd0c  mov r13,r7
0cfd0e  calls 0x09854e
0cfd12  mov r5,r8
0cfd14  add r5,#0x19e
0cfd18  mov [r5],r4
0cfd1a  mov r12,#0x76ca
0cfd1e  movbz r13,0xe2c0
0cfd22  mov r14,0xd046
0cfd26  calls 0x097b7c
0cfd2a  mov r7,r4
0cfd2c  mov r4,r8
0cfd2e  add r4,#0x1a0
0cfd32  mov r12,[r4]
0cfd34  mov r13,r7
0cfd36  calls 0x09854e
0cfd3a  mov r5,r8
0cfd3c  add r5,#0x1a0
0cfd40  mov [r5],r4
0cfd42  mov r4,[r8+#0x19a]
0cfd46  mov r5,[r8+#0x19c]
0cfd4a  cmp r4,r5
0cfd4c  jmpr cc_ULE,0x0cfd76
0cfd4e  mov r4,[r8+#0x19a]
0cfd52  mov [r9+#0xa],r4
0cfd56  mov r4,[r8+#0x19e]
0cfd5a  movbz r2,0x19e9
0cfd5e  mulu r4,r2
0cfd60  mov r5,0xfe0c
0cfd64  mov r4,0xfe0e
0cfd68  mov r10,#0xa
0cfd6a  mov r11,#0x0
0cfd6c  calls 0x0df670
0cfd70  mov [r9+#0xc],r4
0cfd74  jmpr cc_UC,0x0cfd9c
0cfd76  LAB_0cfd76: mov r4,[r8+#0x19c]
0cfd7a  mov [r9+#0xa],r4
0cfd7e  mov r4,[r8+#0x1a0]
0cfd82  movbz r2,0x19e8
0cfd86  mulu r4,r2
0cfd88  mov r5,0xfe0c
0cfd8c  mov r4,0xfe0e
0cfd90  mov r10,#0xa
0cfd92  mov r11,#0x0
0cfd94  calls 0x0df670
0cfd98  mov [r9+#0xc],r4
0cfd9c  LAB_0cfd9c: mov r12,[r8+#0x19c]
0cfda0  mov r13,[r8+#0x19a]
0cfda4  calls 0x099070
0cfda8  mov [r9+#0xe],r4
0cfdac  jmpr cc_UC,0x0cfdba
0cfdae  LAB_0cfdae: mov r4,r8
0cfdb0  add r4,#0x172
0cfdb4  mov r5,[r4]
0cfdb6  or r5,#0x1
0cfdb8  mov [r4],r5
0cfdba  LAB_0cfdba: mov r7,[r9+#0xe]
0cfdbe  mov r4,r8
0cfdc0  add r4,#0x18c
0cfdc4  mov r5,[r4]
0cfdc6  cmp r5,0x1dda
0cfdca  jmpr cc_ULE,0x0cfe6a
0cfdcc  cmp r7,0x1f12
0cfdd0  jmpr cc_ULE,0x0cfdee
0cfdd2  cmp r7,0x1f10
0cfdd6  jmpr cc_NC,0x0cfdee
0cfdd8  mov r6,#0xa0
0cfddc  mov r4,r8
0cfdde  add r4,#0x172
0cfde2  mov r5,[r4]
0cfde4  and r5,#0xfffb
0cfde8  mov [r4],r5
0cfdea  jmpa cc_UC,0x0cff36
0cfdee  LAB_0cfdee: mov r4,r8
0cfdf0  add r4,#0x18e
0cfdf4  mov r12,[r4]
0cfdf6  mov r13,#0x1
0cfdf8  calls 0x09854e
0cfdfc  mov r5,r8
0cfdfe  add r5,#0x18e
0cfe02  mov [r5],r4
0cfe04  mov r4,[r8+#0x18e]
0cfe08  movbz r5,0x1de0
0cfe0c  cmp r4,r5
0cfe0e  jmpr cc_C,0x0cfe26
0cfe10  mov r6,#0x64
0cfe14  mov r4,r8
0cfe16  add r4,#0x172
0cfe1a  mov r5,[r4]
0cfe1c  and r5,#0xfffb
0cfe20  mov [r4],r5
0cfe22  jmpa cc_UC,0x0cff36
0cfe26  LAB_0cfe26: mov r6,#0x4
0cfe28  mov r7,[r8+#0x18e]
0cfe2c  mov r4,r8
0cfe2e  add r4,#0x172
0cfe32  mov [r0+#0x2],r4
0cfe36  movb RL4,#0x0
0cfe38  movb [r0],RL4
0cfe3a  LAB_0cfe3a: movb RL4,#0x0
0cfe3c  mov r5,[r0+#0x2]
0cfe40  movb [r5],RL4
0cfe42  mov r4,[r0+#0x2]
0cfe46  add r4,#0x1
0cfe48  mov [r0+#0x2],r4
0cfe4c  movb RL4,[r0]
0cfe4e  addb RL4,#0x1
0cfe50  movb [r0],RL4
0cfe52  cmpb RL4,#0x34
0cfe56  jmpr cc_C,0x0cfe3a
0cfe58  mov [r8+#0x18e],r7
0cfe5c  mov r4,r8
0cfe5e  add r4,#0x172
0cfe62  mov r5,[r4]
0cfe64  or r5,#0x4
0cfe66  mov [r4],r5
0cfe68  jmpr cc_UC,0x0cff36
0cfe6a  LAB_0cfe6a: mov r4,[r8+#0x19e]
0cfe6e  movbz r2,0x19e9
0cfe72  mulu r4,r2
0cfe74  mov r5,0xfe0c
0cfe78  mov r4,0xfe0e
0cfe7c  mov r10,#0xa
0cfe7e  mov r11,#0x0
0cfe80  calls 0x0df670
0cfe84  mov r7,r4
0cfe86  mov r4,[r8+#0x1a0]
0cfe8a  movbz r2,0x19e8
0cfe8e  mulu r4,r2
0cfe90  mov r5,0xfe0c
0cfe94  mov r4,0xfe0e
0cfe98  mov r10,#0xa
0cfe9a  mov r11,#0x0
0cfe9c  calls 0x0df670
0cfea0  mov [r0+#0x6],r4
0cfea4  mov r5,[r8+#0x19a]
0cfea8  cmp r5,r7
0cfeaa  jmpr cc_UGT,0x0cfeb4
0cfeac  mov r5,[r8+#0x19c]
0cfeb0  cmp r5,r4
0cfeb2  jmpr cc_ULE,0x0cff36
0cfeb4  LAB_0cfeb4: mov r4,[r8+#0x18c]
0cfeb8  cmp r4,0x1ddc
0cfebc  jmpr cc_ULE,0x0cff36
0cfebe  mov r4,r8
0cfec0  add r4,#0x18e
0cfec4  mov r12,[r4]
0cfec6  mov r13,#0x1
0cfec8  calls 0x09854e
0cfecc  mov r5,r8
0cfece  add r5,#0x18e
0cfed2  mov [r5],r4
0cfed4  mov r4,[r8+#0x18e]
0cfed8  movbz r5,0x1de0
0cfedc  cmp r4,r5
0cfede  jmpr cc_C,0x0cfef4
0cfee0  mov r6,#0x68
0cfee4  mov r4,r8
0cfee6  add r4,#0x172
0cfeea  mov r5,[r4]
0cfeec  and r5,#0xfffb
0cfef0  mov [r4],r5
0cfef2  jmpr cc_UC,0x0cff36
0cfef4  LAB_0cfef4: mov r6,#0x8
0cfef6  mov r7,[r8+#0x18e]
0cfefa  mov r4,r8
0cfefc  add r4,#0x172
0cff00  mov [r0+#0x2],r4
0cff04  movb RL4,#0x0
0cff06  movb [r0],RL4
0cff08  LAB_0cff08: movb RL4,#0x0
0cff0a  mov r5,[r0+#0x2]
0cff0e  movb [r5],RL4
0cff10  mov r4,[r0+#0x2]
0cff14  add r4,#0x1
0cff16  mov [r0+#0x2],r4
0cff1a  movb RL4,[r0]
0cff1c  addb RL4,#0x1
0cff1e  movb [r0],RL4
0cff20  cmpb RL4,#0x34
0cff24  jmpr cc_C,0x0cff08
0cff26  mov [r8+#0x18e],r7
0cff2a  mov r4,r8
0cff2c  add r4,#0x172
0cff30  mov r5,[r4]
0cff32  or r5,#0x4
0cff34  mov [r4],r5
0cff36  LAB_0cff36: mov r4,r6
0cff38  add r0,#0x8
0cff3c  mov r6,[r0+]
0cff3e  mov r7,[r0+]
0cff40  mov r8,[r0+]
0cff42  mov r9,[r0+]
0cff44  add r0,#0x2
0cff46  ret
*/
