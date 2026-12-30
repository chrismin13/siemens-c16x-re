// lam_o2_up_slope_sm @ 0cf7ae  (1014 bytes)

/* Called by 0cf564: measures upstream O2 ([bank+0x84]) lean-rich & rich-lean transition times
   between 0xCF9C/0xCF9E normalized by 0x936BA(MAF) -> DTC 0x78 (P0133) */

undefined2 lam_o2_up_slope_sm(undefined2 param_1)

{
  byte bVar1;
  char cVar2;
  undefined2 uVar3;
  byte extraout_RH4;
  byte extraout_RH4_00;
  short unaff_r8;
  ushort unaff_r9;
  ushort uVar4;
  undefined2 local_e;
  
  local_e = 0;
  if ((char)param_1 == '\0') {
    unaff_r8 = -0x31d8;
    unaff_r9 = 0xc35e;
  }
  if (DAT_0f1dde == 0) {
    local_e = 0xa0;
  }
  else {
    cVar2 = *(char *)((uint3)(unaff_r8 + 0x192U & 0x3fff) + 0xf0000);
    if (cVar2 == '\x02') {
      if (*(ushort *)((uint3)(unaff_r8 + 0x84U & 0x3fff) + 0xf0000) <
          *(ushort *)((uint3)(unaff_r8 + 0x174U & 0x3fff) + 0xf0000)) {
        if (DAT_0f1dde < *(ushort *)((uint3)(unaff_r8 + 0x17aU & 0x3fff) + 0xf0000)) {
          *(undefined2 *)((uint3)(unaff_r8 + 0x178U & 0x3fff) + 0xf0000) = 0;
          *(undefined1 *)((uint3)(unaff_r8 + 0x192U & 0x3fff) + 0xf0000) = 0;
        }
        else {
          uVar4 = lib_sub_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x84U & 0x3fff) + 0xf0000),
                                  DAT_0f21b0);
          if (uVar4 < *(ushort *)((uint3)(unaff_r8 + 0x194U & 0x3fff) + 0xf0000)) {
            if (*(ushort *)((uint3)(unaff_r8 + 0x176U & 0x3fff) + 0xf0000) <
                *(ushort *)((uint3)(unaff_r8 + 0x84U & 0x3fff) + 0xf0000)) {
              *(short *)((uint3)(unaff_r8 + 0x178U & 0x3fff) + 0xf0000) =
                   *(short *)((uint3)(unaff_r8 + 0x178U & 0x3fff) + 0xf0000) + 1;
            }
            else {
              uVar3 = v_air_maf_pi_ref;
              bVar1 = lib_step1d_u8_x16(0x76ba,uVar3);
              uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x17aU & 0x3fff) + 0xf0000)
                                      ,1,param_1);
              *(undefined2 *)((uint3)(unaff_r8 + 0x17aU & 0x3fff) + 0xf0000) = uVar3;
              uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x184U & 0x3fff) + 0xf0000)
                                      ,*(undefined2 *)
                                        ((uint3)(unaff_r8 + 0x178U & 0x3fff) + 0xf0000));
              *(undefined2 *)((uint3)(unaff_r8 + 0x184U & 0x3fff) + 0xf0000) = uVar3;
              uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x186U & 0x3fff) + 0xf0000)
                                      ,bVar1);
              *(undefined2 *)((uint3)(unaff_r8 + 0x186U & 0x3fff) + 0xf0000) = uVar3;
              lib_div_shl16_rnd_sat
                        (*(undefined2 *)((uint3)(unaff_r8 + 0x178U & 0x3fff) + 0xf0000),
                         (ushort)bVar1 << 1);
              *(byte *)((uint3)(unaff_r8 + 0x17eU & 0x3fff) + 0xf0000) = extraout_RH4 >> 1;
              uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x180U & 0x3fff) + 0xf0000)
                                      ,*(undefined1 *)
                                        ((uint3)(unaff_r8 + 0x17eU & 0x3fff) + 0xf0000));
              *(undefined2 *)((uint3)(unaff_r8 + 0x180U & 0x3fff) + 0xf0000) = uVar3;
              *(undefined1 *)((uint3)(unaff_r8 + 0x192U & 0x3fff) + 0xf0000) = 1;
            }
          }
          else {
            *(undefined2 *)((uint3)(unaff_r8 + 0x178U & 0x3fff) + 0xf0000) = 0;
            *(undefined1 *)((uint3)(unaff_r8 + 0x192U & 0x3fff) + 0xf0000) = 0;
          }
        }
      }
      else {
        *(undefined2 *)((uint3)(unaff_r8 + 0x178U & 0x3fff) + 0xf0000) = 0;
      }
    }
    else if (cVar2 == '\x01') {
      if (*(ushort *)((uint3)(unaff_r8 + 0x176U & 0x3fff) + 0xf0000) <
          *(ushort *)((uint3)(unaff_r8 + 0x84U & 0x3fff) + 0xf0000)) {
        if (DAT_0f1dde < *(ushort *)((uint3)(unaff_r8 + 0x17cU & 0x3fff) + 0xf0000)) {
          *(undefined2 *)((uint3)(unaff_r8 + 0x178U & 0x3fff) + 0xf0000) = 0;
          *(undefined1 *)((uint3)(unaff_r8 + 0x192U & 0x3fff) + 0xf0000) = 0;
        }
        else {
          uVar4 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x84U & 0x3fff) + 0xf0000),
                                  DAT_0f21b0,param_1);
          if (*(ushort *)((uint3)(unaff_r8 + 0x194U & 0x3fff) + 0xf0000) < uVar4) {
            if (*(ushort *)((uint3)(unaff_r8 + 0x84U & 0x3fff) + 0xf0000) <
                *(ushort *)((uint3)(unaff_r8 + 0x174U & 0x3fff) + 0xf0000)) {
              *(short *)((uint3)(unaff_r8 + 0x178U & 0x3fff) + 0xf0000) =
                   *(short *)((uint3)(unaff_r8 + 0x178U & 0x3fff) + 0xf0000) + 1;
            }
            else {
              uVar3 = v_air_maf_pi_ref;
              bVar1 = lib_step1d_u8_x16(0x76c2,uVar3);
              uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x17cU & 0x3fff) + 0xf0000)
                                      ,1,param_1);
              *(undefined2 *)((uint3)(unaff_r8 + 0x17cU & 0x3fff) + 0xf0000) = uVar3;
              uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x188U & 0x3fff) + 0xf0000)
                                      ,*(undefined2 *)
                                        ((uint3)(unaff_r8 + 0x178U & 0x3fff) + 0xf0000));
              *(undefined2 *)((uint3)(unaff_r8 + 0x188U & 0x3fff) + 0xf0000) = uVar3;
              uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x18aU & 0x3fff) + 0xf0000)
                                      ,bVar1);
              *(undefined2 *)((uint3)(unaff_r8 + 0x18aU & 0x3fff) + 0xf0000) = uVar3;
              lib_div_shl16_rnd_sat
                        (*(undefined2 *)((uint3)(unaff_r8 + 0x178U & 0x3fff) + 0xf0000),
                         (ushort)bVar1 << 1);
              *(byte *)((uint3)(unaff_r8 + 0x17fU & 0x3fff) + 0xf0000) = extraout_RH4_00 >> 1;
              uVar3 = lib_add_sat_u16(*(undefined2 *)((uint3)(unaff_r8 + 0x182U & 0x3fff) + 0xf0000)
                                      ,*(undefined1 *)
                                        ((uint3)(unaff_r8 + 0x17fU & 0x3fff) + 0xf0000));
              *(undefined2 *)((uint3)(unaff_r8 + 0x182U & 0x3fff) + 0xf0000) = uVar3;
              *(undefined1 *)((uint3)(unaff_r8 + 0x192U & 0x3fff) + 0xf0000) = 2;
            }
          }
          else {
            *(undefined2 *)((uint3)(unaff_r8 + 0x178U & 0x3fff) + 0xf0000) = 0;
            *(undefined1 *)((uint3)(unaff_r8 + 0x192U & 0x3fff) + 0xf0000) = 0;
          }
        }
      }
      else {
        *(undefined2 *)((uint3)(unaff_r8 + 0x178U & 0x3fff) + 0xf0000) = 0;
      }
    }
    else if (*(ushort *)((uint3)(unaff_r8 + 0x84U & 0x3fff) + 0xf0000) <
             *(ushort *)((uint3)(unaff_r8 + 0x176U & 0x3fff) + 0xf0000)) {
      *(undefined1 *)((uint3)(unaff_r8 + 0x192U & 0x3fff) + 0xf0000) = 1;
    }
    else if (*(ushort *)((uint3)(unaff_r8 + 0x174U & 0x3fff) + 0xf0000) <
             *(ushort *)((uint3)(unaff_r8 + 0x84U & 0x3fff) + 0xf0000)) {
      *(undefined1 *)((uint3)(unaff_r8 + 0x192U & 0x3fff) + 0xf0000) = 2;
    }
    *(undefined2 *)((uint3)(unaff_r8 + 0x194U & 0x3fff) + 0xf0000) =
         *(undefined2 *)((uint3)(unaff_r8 + 0x84U & 0x3fff) + 0xf0000);
    if ((DAT_0f1dde < *(ushort *)((uint3)(unaff_r8 + 0x17aU & 0x3fff) + 0xf0000)) &&
       (DAT_0f1dde < *(ushort *)((uint3)(unaff_r8 + 0x17cU & 0x3fff) + 0xf0000))) {
      uVar4 = *(ushort *)((uint3)(unaff_r8 + 0x182U & 0x3fff) + 0xf0000) /
              *(ushort *)((uint3)(unaff_r8 + 0x17cU & 0x3fff) + 0xf0000);
      if (uVar4 < 0x80) {
        *(char *)((uint3)(unaff_r8 + 0x191U & 0x3fff) + 0xf0000) = (char)uVar4;
      }
      else {
        *(undefined1 *)((uint3)(unaff_r8 + 0x191U & 0x3fff) + 0xf0000) = 0x7f;
      }
      uVar4 = *(ushort *)((uint3)(unaff_r8 + 0x180U & 0x3fff) + 0xf0000) /
              *(ushort *)((uint3)(unaff_r8 + 0x17aU & 0x3fff) + 0xf0000);
      if (uVar4 < 0x80) {
        *(char *)((uint3)(unaff_r8 + 400U & 0x3fff) + 0xf0000) = (char)uVar4;
      }
      else {
        *(undefined1 *)((uint3)(unaff_r8 + 400U & 0x3fff) + 0xf0000) = 0x7f;
      }
      cVar2 = lib_sub_u8_sat_s8(*(undefined1 *)((uint3)(unaff_r8 + 400U & 0x3fff) + 0xf0000),
                                *(undefined1 *)((uint3)(unaff_r8 + 0x191U & 0x3fff) + 0xf0000));
      if ((((*(byte *)((uint3)(unaff_r8 + 0x191U & 0x3fff) + 0xf0000) < DAT_0f1dcb) &&
           (*(byte *)((uint3)(unaff_r8 + 400U & 0x3fff) + 0xf0000) < DAT_0f1dca)) &&
          (DAT_0f1dcd < cVar2)) && (cVar2 < DAT_0f1dcc)) {
        local_e = 0xa0;
      }
      else {
        local_e = 0x68;
      }
      *(undefined2 *)((uint3)(unaff_r9 + 2 & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(unaff_r8 + 0x176U & 0x3fff) + 0xf0000);
      *(undefined2 *)((uint3)(unaff_r9 + 4 & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(unaff_r8 + 0x174U & 0x3fff) + 0xf0000);
      uVar4 = *(ushort *)((uint3)(unaff_r8 + 0x184U & 0x3fff) + 0xf0000) /
              *(ushort *)((uint3)(unaff_r8 + 0x17cU & 0x3fff) + 0xf0000);
      if (uVar4 < 0x67) {
        *(char *)((uint3)(unaff_r9 + 6 & 0x3fff) + 0xf0000) = (char)uVar4;
      }
      else {
        *(undefined1 *)((uint3)(unaff_r9 + 6 & 0x3fff) + 0xf0000) = 0x66;
      }
      uVar4 = *(ushort *)((uint3)(unaff_r8 + 0x186U & 0x3fff) + 0xf0000) /
              *(ushort *)((uint3)(unaff_r8 + 0x17cU & 0x3fff) + 0xf0000);
      if (uVar4 < 0x67) {
        *(char *)((uint3)(unaff_r9 + 7 & 0x3fff) + 0xf0000) = (char)uVar4;
      }
      else {
        *(undefined1 *)((uint3)(unaff_r9 + 7 & 0x3fff) + 0xf0000) = 0x66;
      }
      uVar4 = *(ushort *)((uint3)(unaff_r8 + 0x188U & 0x3fff) + 0xf0000) /
              *(ushort *)((uint3)(unaff_r8 + 0x17aU & 0x3fff) + 0xf0000);
      if (uVar4 < 0x67) {
        *(char *)((uint3)(unaff_r9 + 8 & 0x3fff) + 0xf0000) = (char)uVar4;
      }
      else {
        *(undefined1 *)((uint3)(unaff_r9 + 8 & 0x3fff) + 0xf0000) = 0x66;
      }
      uVar4 = *(ushort *)((uint3)(unaff_r8 + 0x18aU & 0x3fff) + 0xf0000) /
              *(ushort *)((uint3)(unaff_r8 + 0x17aU & 0x3fff) + 0xf0000);
      if (uVar4 < 0x67) {
        *(char *)((uint3)(unaff_r9 + 9 & 0x3fff) + 0xf0000) = (char)uVar4;
      }
      else {
        *(undefined1 *)((uint3)(unaff_r9 + 9 & 0x3fff) + 0xf0000) = 0x66;
      }
      *(undefined1 *)((uint3)(unaff_r9 + 1 & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(unaff_r8 + 0x191U & 0x3fff) + 0xf0000);
      *(undefined1 *)((uint3)(unaff_r9 & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(unaff_r8 + 400U & 0x3fff) + 0xf0000);
    }
  }
  return local_e;
}


/* ---- disassembly ----
0cf7ae  mov [-r0],r12
0cf7b0  mov [-r0],r9
0cf7b2  mov [-r0],r8
0cf7b4  mov [-r0],r7
0cf7b6  mov [-r0],r6
0cf7b8  sub r0,#0x4
0cf7ba  mov r4,#0x0
0cf7bc  mov [r0],r4
0cf7be  mov r4,r12
0cf7c0  cmpb RL4,#0x0
0cf7c2  jmpr cc_NE,0x0cf7cc
0cf7c4  mov r8,#0xce28
0cf7c8  mov r9,#0xc35e
0cf7cc  LAB_0cf7cc: mov r4,0x1dde
0cf7d0  cmp r4,#0x0
0cf7d2  jmpa cc_EQ,0x0cfb8e
0cf7d6  mov r5,r8
0cf7d8  add r5,#0x192
0cf7dc  movb RL4,[r5]
0cf7de  cmpb RL4,#0x2
0cf7e0  jmpr cc_EQ,0x0cf7ec
0cf7e2  cmpb RL4,#0x1
0cf7e4  jmpa cc_EQ,0x0cf8ec
0cf7e8  jmpa cc_UC,0x0cf9e4
0cf7ec  LAB_0cf7ec: mov r4,r8
0cf7ee  add r4,#0x84
0cf7f2  mov r5,[r4]
0cf7f4  mov r4,[r8+#0x174]
0cf7f8  cmp r5,r4
0cf7fa  jmpr cc_C,0x0cf806
0cf7fc  mov r4,#0x0
0cf7fe  mov [r8+#0x178],r4
0cf802  jmpa cc_UC,0x0cfa0c
0cf806  LAB_0cf806: mov r4,r8
0cf808  add r4,#0x17a
0cf80c  mov r5,[r4]
0cf80e  cmp r5,0x1dde
0cf812  jmpr cc_UGT,0x0cf8dc
0cf814  mov r12,[r8+#0x84]
0cf818  mov r13,0x21b0
0cf81c  calls 0x09909e
0cf820  mov r5,[r8+#0x194]
0cf824  cmp r5,r4
0cf826  jmpr cc_ULE,0x0cf8cc
0cf828  mov r4,[r8+#0x84]
0cf82c  mov r5,[r8+#0x176]
0cf830  cmp r4,r5
0cf832  jmpr cc_UGT,0x0cf8bc
0cf834  mov r12,#0x76ba
0cf838  mov r13,0xd0da
0cf83c  calls 0x0982fc
0cf840  movb RL6,RL4
0cf842  mov r12,[r8+#0x17a]
0cf846  mov r13,#0x1
0cf848  calls 0x09854e
0cf84c  mov [r8+#0x17a],r4
0cf850  mov r4,r8
0cf852  add r4,#0x184
0cf856  mov r12,[r4]
0cf858  mov r4,r8
0cf85a  add r4,#0x178
0cf85e  mov r13,[r4]
0cf860  calls 0x09854e
0cf864  mov r5,r8
0cf866  add r5,#0x184
0cf86a  mov [r5],r4
0cf86c  mov r4,r8
0cf86e  add r4,#0x186
0cf872  mov r12,[r4]
0cf874  movbz r13,RL6
0cf876  calls 0x09854e
0cf87a  mov r5,r8
0cf87c  add r5,#0x186
0cf880  mov [r5],r4
0cf882  mov r12,[r8+#0x178]
0cf886  movbz r13,RL6
0cf888  shl r13,#0x1
0cf88a  calls 0x098770
0cf88e  shr r4,#0x9
0cf890  mov r5,r8
0cf892  add r5,#0x17e
0cf896  movb [r5],RL4
0cf898  mov r4,r8
0cf89a  add r4,#0x180
0cf89e  mov r12,[r4]
0cf8a0  movb RL4,[r8+#0x17e]
0cf8a4  movbz r13,RL4
0cf8a6  calls 0x09854e
0cf8aa  mov r5,r8
0cf8ac  add r5,#0x180
0cf8b0  mov [r5],r4
0cf8b2  movb RL4,#0x1
0cf8b4  movb [r8+#0x192],RL4
0cf8b8  jmpa cc_UC,0x0cfa0c
0cf8bc  LAB_0cf8bc: mov r4,r8
0cf8be  add r4,#0x178
0cf8c2  mov r5,[r4]
0cf8c4  add r5,#0x1
0cf8c6  mov [r4],r5
0cf8c8  jmpa cc_UC,0x0cfa0c
0cf8cc  LAB_0cf8cc: mov r4,#0x0
0cf8ce  mov [r8+#0x178],r4
0cf8d2  movb RL4,#0x0
0cf8d4  movb [r8+#0x192],RL4
0cf8d8  jmpa cc_UC,0x0cfa0c
0cf8dc  LAB_0cf8dc: mov r4,#0x0
0cf8de  mov [r8+#0x178],r4
0cf8e2  movb RL4,#0x0
0cf8e4  movb [r8+#0x192],RL4
0cf8e8  jmpa cc_UC,0x0cfa0c
0cf8ec  LAB_0cf8ec: mov r4,r8
0cf8ee  add r4,#0x84
0cf8f2  mov r5,[r4]
0cf8f4  mov r4,[r8+#0x176]
0cf8f8  cmp r5,r4
0cf8fa  jmpr cc_UGT,0x0cf906
0cf8fc  mov r4,#0x0
0cf8fe  mov [r8+#0x178],r4
0cf902  jmpa cc_UC,0x0cfa0c
0cf906  LAB_0cf906: mov r4,r8
0cf908  add r4,#0x17c
0cf90c  mov r5,[r4]
0cf90e  cmp r5,0x1dde
0cf912  jmpr cc_UGT,0x0cf9d6
0cf914  mov r12,[r8+#0x84]
0cf918  mov r13,0x21b0
0cf91c  calls 0x09854e
0cf920  mov r5,[r8+#0x194]
0cf924  cmp r5,r4
0cf926  jmpr cc_NC,0x0cf9c8
0cf928  mov r4,[r8+#0x84]
0cf92c  mov r5,[r8+#0x174]
0cf930  cmp r4,r5
0cf932  jmpr cc_C,0x0cf9ba
0cf934  mov r12,#0x76c2
0cf938  mov r13,0xd0da
0cf93c  calls 0x0982fc
0cf940  movb RL6,RL4
0cf942  mov r12,[r8+#0x17c]
0cf946  mov r13,#0x1
0cf948  calls 0x09854e
0cf94c  mov [r8+#0x17c],r4
0cf950  mov r4,r8
0cf952  add r4,#0x188
0cf956  mov r12,[r4]
0cf958  mov r4,r8
0cf95a  add r4,#0x178
0cf95e  mov r13,[r4]
0cf960  calls 0x09854e
0cf964  mov r5,r8
0cf966  add r5,#0x188
0cf96a  mov [r5],r4
0cf96c  mov r4,r8
0cf96e  add r4,#0x18a
0cf972  mov r12,[r4]
0cf974  movbz r13,RL6
0cf976  calls 0x09854e
0cf97a  mov r5,r8
0cf97c  add r5,#0x18a
0cf980  mov [r5],r4
0cf982  mov r12,[r8+#0x178]
0cf986  movbz r13,RL6
0cf988  shl r13,#0x1
0cf98a  calls 0x098770
0cf98e  shr r4,#0x9
0cf990  mov r5,r8
0cf992  add r5,#0x17f
0cf996  movb [r5],RL4
0cf998  mov r4,r8
0cf99a  add r4,#0x182
0cf99e  mov r12,[r4]
0cf9a0  movb RL4,[r8+#0x17f]
0cf9a4  movbz r13,RL4
0cf9a6  calls 0x09854e
0cf9aa  mov r5,r8
0cf9ac  add r5,#0x182
0cf9b0  mov [r5],r4
0cf9b2  movb RL4,#0x2
0cf9b4  movb [r8+#0x192],RL4
0cf9b8  jmpr cc_UC,0x0cfa0c
0cf9ba  LAB_0cf9ba: mov r4,r8
0cf9bc  add r4,#0x178
0cf9c0  mov r5,[r4]
0cf9c2  add r5,#0x1
0cf9c4  mov [r4],r5
0cf9c6  jmpr cc_UC,0x0cfa0c
0cf9c8  LAB_0cf9c8: mov r4,#0x0
0cf9ca  mov [r8+#0x178],r4
0cf9ce  movb RL4,#0x0
0cf9d0  movb [r8+#0x192],RL4
0cf9d4  jmpr cc_UC,0x0cfa0c
0cf9d6  LAB_0cf9d6: mov r4,#0x0
0cf9d8  mov [r8+#0x178],r4
0cf9dc  movb RL4,#0x0
0cf9de  movb [r8+#0x192],RL4
0cf9e2  jmpr cc_UC,0x0cfa0c
0cf9e4  LAB_0cf9e4: mov r1,r8
0cf9e6  add r1,#0x84
0cf9ea  mov r4,[r1]
0cf9ec  mov r5,[r8+#0x176]
0cf9f0  cmp r4,r5
0cf9f2  jmpr cc_NC,0x0cf9fc
0cf9f4  movb RL4,#0x1
0cf9f6  movb [r8+#0x192],RL4
0cf9fa  jmpr cc_UC,0x0cfa0c
0cf9fc  LAB_0cf9fc: mov r4,[r1]
0cf9fe  mov r5,[r8+#0x174]
0cfa02  cmp r4,r5
0cfa04  jmpr cc_ULE,0x0cfa0c
0cfa06  movb RL4,#0x2
0cfa08  movb [r8+#0x192],RL4
0cfa0c  LAB_0cfa0c: mov r4,[r8+#0x84]
0cfa10  mov [r8+#0x194],r4
0cfa14  mov r4,r8
0cfa16  add r4,#0x17a
0cfa1a  mov r5,[r4]
0cfa1c  cmp r5,0x1dde
0cfa20  jmpa cc_ULE,0x0cfb94
0cfa24  mov r4,r8
0cfa26  add r4,#0x17c
0cfa2a  mov r5,[r4]
0cfa2c  cmp r5,0x1dde
0cfa30  jmpa cc_ULE,0x0cfb94
0cfa34  mov r7,[r8+#0x182]
0cfa38  mov r4,[r8+#0x17c]
0cfa3c  mov 0xfe0e,r7
0cfa40  divu r4
0cfa42  mov r7,0xfe0e
0cfa46  cmp r7,#0x7f
0cfa4a  jmpr cc_ULE,0x0cfa56
0cfa4c  movb RL4,#0x7f
0cfa50  movb [r8+#0x191],RL4
0cfa54  jmpr cc_UC,0x0cfa5c
0cfa56  LAB_0cfa56: mov r4,r7
0cfa58  movb [r8+#0x191],RL4
0cfa5c  LAB_0cfa5c: mov r7,[r8+#0x180]
0cfa60  mov r4,[r8+#0x17a]
0cfa64  mov 0xfe0e,r7
0cfa68  divu r4
0cfa6a  mov r7,0xfe0e
0cfa6e  cmp r7,#0x7f
0cfa72  jmpr cc_ULE,0x0cfa7e
0cfa74  movb RL4,#0x7f
0cfa78  movb [r8+#0x190],RL4
0cfa7c  jmpr cc_UC,0x0cfa84
0cfa7e  LAB_0cfa7e: mov r4,r7
0cfa80  movb [r8+#0x190],RL4
0cfa84  LAB_0cfa84: mov r4,r8
0cfa86  add r4,#0x190
0cfa8a  movb RL5,[r4]
0cfa8c  movbz r12,RL5
0cfa8e  mov r4,r8
0cfa90  add r4,#0x191
0cfa94  movb RL5,[r4]
0cfa96  movbz r13,RL5
0cfa98  calls 0x0990aa
0cfa9c  movb [r0+#0x2],RL4
0cfaa0  movb RL5,[r8+#0x191]
0cfaa4  cmpb RL5,0x1dcb
0cfaa8  jmpr cc_NC,0x0cfac8
0cfaaa  movb RL5,[r8+#0x190]
0cfaae  cmpb RL5,0x1dca
0cfab2  jmpr cc_NC,0x0cfac8
0cfab4  cmpb RL4,0x1dcd
0cfab8  jmpr cc_SLE,0x0cfac8
0cfaba  cmpb RL4,0x1dcc
0cfabe  jmpr cc_SGE,0x0cfac8
0cfac0  mov r4,#0xa0
0cfac4  mov [r0],r4
0cfac6  jmpr cc_UC,0x0cface
0cfac8  LAB_0cfac8: mov r4,#0x68
0cfacc  mov [r0],r4
0cface  LAB_0cface: mov r4,[r8+#0x176]
0cfad2  mov [r9+#0x2],r4
0cfad6  mov r4,[r8+#0x174]
0cfada  mov [r9+#0x4],r4
0cfade  mov r7,[r8+#0x184]
0cfae2  mov r4,[r8+#0x17c]
0cfae6  mov 0xfe0e,r7
0cfaea  divu r4
0cfaec  mov r7,0xfe0e
0cfaf0  cmp r7,#0x66
0cfaf4  jmpr cc_ULE,0x0cfb00
0cfaf6  movb RL4,#0x66
0cfafa  movb [r9+#0x6],RL4
0cfafe  jmpr cc_UC,0x0cfb06
0cfb00  LAB_0cfb00: mov r4,r7
0cfb02  movb [r9+#0x6],RL4
0cfb06  LAB_0cfb06: mov r7,[r8+#0x186]
0cfb0a  mov r4,[r8+#0x17c]
0cfb0e  mov 0xfe0e,r7
0cfb12  divu r4
0cfb14  mov r7,0xfe0e
0cfb18  cmp r7,#0x66
0cfb1c  jmpr cc_ULE,0x0cfb28
0cfb1e  movb RL4,#0x66
0cfb22  movb [r9+#0x7],RL4
0cfb26  jmpr cc_UC,0x0cfb2e
0cfb28  LAB_0cfb28: mov r4,r7
0cfb2a  movb [r9+#0x7],RL4
0cfb2e  LAB_0cfb2e: mov r7,[r8+#0x188]
0cfb32  mov r4,[r8+#0x17a]
0cfb36  mov 0xfe0e,r7
0cfb3a  divu r4
0cfb3c  mov r7,0xfe0e
0cfb40  cmp r7,#0x66
0cfb44  jmpr cc_ULE,0x0cfb50
0cfb46  movb RL4,#0x66
0cfb4a  movb [r9+#0x8],RL4
0cfb4e  jmpr cc_UC,0x0cfb56
0cfb50  LAB_0cfb50: mov r4,r7
0cfb52  movb [r9+#0x8],RL4
0cfb56  LAB_0cfb56: mov r7,[r8+#0x18a]
0cfb5a  mov r4,[r8+#0x17a]
0cfb5e  mov 0xfe0e,r7
0cfb62  divu r4
0cfb64  mov r7,0xfe0e
0cfb68  cmp r7,#0x66
0cfb6c  jmpr cc_ULE,0x0cfb78
0cfb6e  movb RL4,#0x66
0cfb72  movb [r9+#0x9],RL4
0cfb76  jmpr cc_UC,0x0cfb7e
0cfb78  LAB_0cfb78: mov r4,r7
0cfb7a  movb [r9+#0x9],RL4
0cfb7e  LAB_0cfb7e: movb RL4,[r8+#0x191]
0cfb82  movb [r9+#0x1],RL4
0cfb86  movb RL4,[r8+#0x190]
0cfb8a  movb [r9],RL4
0cfb8c  jmpr cc_UC,0x0cfb94
0cfb8e  LAB_0cfb8e: mov r4,#0xa0
0cfb92  mov [r0],r4
0cfb94  LAB_0cfb94: mov r4,[r0]
0cfb96  add r0,#0x4
0cfb98  mov r6,[r0+]
0cfb9a  mov r7,[r0+]
0cfb9c  mov r8,[r0+]
0cfb9e  mov r9,[r0+]
0cfba0  add r0,#0x2
0cfba2  ret
*/
