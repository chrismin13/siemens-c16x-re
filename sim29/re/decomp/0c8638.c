// air_area_adapt_100ms @ 0c8638  (396 bytes)

/* 100 ms (0c7d44): transfers filtered area PI integral 0xD082 into NVM additive trim 0xC33A
   (idle/low-ratio window) and multiplicative trim 0xC33E (part-load window) */

void air_area_adapt_100ms(void)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  byte bVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  short sVar7;
  undefined2 uVar8;
  undefined1 uVar9;
  
  uVar3 = v_mon_flags_fd2c;
  if (((((uVar3 & 0x2000) == 0) && (DAT_0f2227 == '\0')) ||
      (uVar3 = v_air_flags, (uVar3 & 0x1000) == 0)) || (uVar3 = v_air_flags, (uVar3 & 4) != 0)) {
    uVar3 = v_air_flags;
    v_air_flags = uVar3 & 0xfffd;
  }
  else {
    bVar4 = v_rpm_u8;
    if (((DAT_0f1c91 < bVar4) && (bVar4 < DAT_0f1c90)) &&
       ((uVar3 = v_air_pratio, uVar3 <= DAT_0f1d44 && (DAT_0f1d46 < uVar3)))) {
      uVar3 = v_air_flags;
      v_air_flags = uVar3 | 2;
      uVar3 = v_air_flags;
      if ((uVar3 & 0x100) == 0) {
        uVar3 = v_lam_flags_b;
        if ((uVar3 & 0x8000) != 0) {
          uVar3 = DAT_00fd78;
          if ((uVar3 & 0x1000) == 0) {
            uVar3 = v_air_flags;
            if ((((uVar3 & 8) != 0) && (uVar3 = v_air_flags, (uVar3 & 0x80) == 0)) &&
               (cVar1 = DAT_00c280, cVar1 != '\0')) {
              DAT_00c280 = cVar1 + -1;
            }
          }
          else {
            uVar3 = v_air_flags;
            v_air_flags = uVar3 & 0xffdf;
            DAT_00c280 = DAT_0f18fc;
          }
          uVar3 = v_air_flags;
          if ((uVar3 & 0x80) == 0) {
            cVar1 = DAT_00c280;
            uVar9 = DAT_0f181d;
            if (cVar1 == '\0') {
              uVar3 = v_air_flags;
              v_air_flags = uVar3 | 0x20;
              uVar9 = DAT_0f181c;
            }
            uVar8 = v_air_pi_int_filt;
            uVar6 = lib_mul_s16_u8_shr8(uVar8,uVar9);
            uVar8 = v_air_thr_flow_map;
            uVar5 = lib_mul_s16_u16_shr16(uVar6,uVar8);
            uVar8 = v_air_area_add_nvm;
            uVar8 = lib_add_sat_s16(uVar5,uVar8);
            sVar7 = lib_clamp_s16(uVar8,DAT_0f181a,DAT_0f1818);
            sVar2 = v_air_area_add_nvm;
            if (sVar7 != sVar2) {
              v_air_area_add_nvm = sVar7;
              uVar8 = v_air_pi_int;
              uVar8 = lib_sub_sat_s16(uVar8,uVar6);
              v_air_pi_int = uVar8;
            }
            uVar3 = v_air_flags;
            v_air_flags = uVar3 | 8;
          }
        }
      }
      else {
        v_air_area_add_nvm = 0;
      }
    }
    else {
      uVar3 = v_air_flags;
      v_air_flags = uVar3 & 0xfffd;
    }
  }
  uVar3 = v_mon_flags_fd2c;
  if ((((uVar3 & 0x2000) == 0) || (DAT_0f2227 != '\0')) && (uVar3 = v_air_flags, (uVar3 & 2) == 0))
  {
    bVar4 = v_rpm_u8;
    if (((DAT_0f1c93 < bVar4) && (bVar4 < DAT_0f1c92)) &&
       ((uVar3 = v_air_pratio, DAT_0f1d4a < uVar3 &&
        ((uVar3 <= DAT_0f1d48 && (uVar3 = v_air_flags, (uVar3 & 0x20) != 0)))))) {
      uVar3 = v_air_flags;
      v_air_flags = uVar3 | 4;
      uVar3 = v_air_flags;
      if ((uVar3 & 0x100) == 0) {
        uVar3 = v_air_flags;
        if ((uVar3 & 0x80) == 0) {
          uVar8 = v_air_pi_int_filt;
          uVar6 = lib_mul_s16_u8_shr8(uVar8,DAT_0f18c8);
          uVar8 = v_air_area_mult_nvm;
          uVar8 = lib_add_sat_s16(uVar6,uVar8);
          sVar7 = lib_clamp_s16(uVar8,DAT_0f1820,DAT_0f181e);
          sVar2 = v_air_area_mult_nvm;
          if (sVar7 != sVar2) {
            v_air_area_mult_nvm = sVar7;
            uVar8 = v_air_pi_int;
            uVar8 = lib_sub_sat_s16(uVar8,uVar6);
            v_air_pi_int = uVar8;
          }
        }
      }
      else {
        v_air_area_mult_nvm = 0;
      }
    }
    else {
      uVar3 = v_air_flags;
      v_air_flags = uVar3 & 0xfffb;
    }
  }
  else {
    uVar3 = v_air_flags;
    v_air_flags = uVar3 & 0xfffb;
  }
  uVar3 = v_air_flags;
  if ((uVar3 & 2) == 0) {
    uVar8 = v_air_area_add_nvm;
    uVar8 = lib_clamp_s16(uVar8,DAT_0f181a,DAT_0f1818);
    v_air_area_add_nvm = uVar8;
  }
  return;
}


/* ---- disassembly ----
0c8638  mov [-r0],r9
0c863a  mov [-r0],r8
0c863c  mov [-r0],r6
0c863e  jb 0xfd2c.0xd,0x0c864c
0c8642  movb RL4,0x2227
0c8646  cmpb RL4,#0x0
0c8648  jmpa cc_EQ,0x0c8716
0c864c  LAB_0c864c: jb 0xfd4e.0xc,0x0c8654
0c8650  jmpa cc_UC,0x0c8716
0c8654  LAB_0c8654: jb 0xfd4e.0x2,0x0c8716
0c8658  movb RL4,0xe2c0
0c865c  cmpb RL4,0x1c91
0c8660  jmpr cc_ULE,0x0c8712
0c8662  cmpb RL4,0x1c90
0c8666  jmpr cc_NC,0x0c8712
0c8668  mov r4,0xd058
0c866c  cmp r4,0x1d44
0c8670  jmpr cc_UGT,0x0c8712
0c8672  cmp r4,0x1d46
0c8676  jmpr cc_ULE,0x0c8712
0c8678  bset 0xfd4e.0x1
0c867a  jb 0xfd4e.0x8,0x0c870c
0c867e  jnb 0xfd4c.0xf,0x0c8718
0c8682  jnb 0xfd78.0xc,0x0c8692
0c8686  bclr 0xfd4e.0x5
0c8688  movb RL4,0x18fc
0c868c  movb 0xc280,RL4
0c8690  jmpr cc_UC,0x0c86a8
0c8692  LAB_0c8692: jnb 0xfd4e.0x3,0x0c86a8
0c8696  jb 0xfd4e.0x7,0x0c86a8
0c869a  movb RL4,0xc280
0c869e  cmpb RL4,#0x0
0c86a0  jmpr cc_ULE,0x0c86a8
0c86a2  subb RL4,#0x1
0c86a4  movb 0xc280,RL4
0c86a8  LAB_0c86a8: jb 0xfd4e.0x7,0x0c8718
0c86ac  movb RL4,0xc280
0c86b0  cmpb RL4,#0x0
0c86b2  jmpr cc_ULE,0x0c86ba
0c86b4  movb RL6,0x181d
0c86b8  jmpr cc_UC,0x0c86c0
0c86ba  LAB_0c86ba: bset 0xfd4e.0x5
0c86bc  movb RL6,0x181c
0c86c0  LAB_0c86c0: mov r12,0xd082
0c86c4  movbz r13,RL6
0c86c6  calls 0x098e22
0c86ca  mov r8,r4
0c86cc  mov r12,r8
0c86ce  mov r13,0xd24a
0c86d2  calls 0x098cfc
0c86d6  mov r12,r4
0c86d8  mov r13,0xc33a
0c86dc  calls 0x0984b2
0c86e0  mov r12,r4
0c86e2  mov r13,0x181a
0c86e6  mov r14,0x1818
0c86ea  calls 0x0989e8
0c86ee  mov r9,r4
0c86f0  cmp r9,0xc33a
0c86f4  jmpr cc_EQ,0x0c8708
0c86f6  mov 0xc33a,r9
0c86fa  mov r12,0xd080
0c86fe  mov r13,r8
0c8700  calls 0x09904a
0c8704  mov 0xd080,r4
0c8708  LAB_0c8708: bset 0xfd4e.0x3
0c870a  jmpr cc_UC,0x0c8718
0c870c  LAB_0c870c: mov 0xc33a,0xff1c
0c8710  jmpr cc_UC,0x0c8718
0c8712  LAB_0c8712: bclr 0xfd4e.0x1
0c8714  jmpr cc_UC,0x0c8718
0c8716  LAB_0c8716: bclr 0xfd4e.0x1
0c8718  LAB_0c8718: jnb 0xfd2c.0xd,0x0c8724
0c871c  movb RL4,0x2227
0c8720  cmpb RL4,#0x0
0c8722  jmpr cc_EQ,0x0c87a2
0c8724  LAB_0c8724: jb 0xfd4e.0x1,0x0c87a2
0c8728  movb RL4,0xe2c0
0c872c  cmpb RL4,0x1c93
0c8730  jmpr cc_ULE,0x0c879e
0c8732  cmpb RL4,0x1c92
0c8736  jmpr cc_NC,0x0c879e
0c8738  mov r4,0xd058
0c873c  cmp r4,0x1d4a
0c8740  jmpr cc_ULE,0x0c879e
0c8742  cmp r4,0x1d48
0c8746  jmpr cc_UGT,0x0c879e
0c8748  jnb 0xfd4e.0x5,0x0c879e
0c874c  bset 0xfd4e.0x2
0c874e  jb 0xfd4e.0x8,0x0c8798
0c8752  jb 0xfd4e.0x7,0x0c87a4
0c8756  mov r12,0xd082
0c875a  movbz r13,0x18c8
0c875e  calls 0x098e22
0c8762  mov r8,r4
0c8764  mov r12,r8
0c8766  mov r13,0xc33e
0c876a  calls 0x0984b2
0c876e  mov r12,r4
0c8770  mov r13,0x1820
0c8774  mov r14,0x181e
0c8778  calls 0x0989e8
0c877c  mov r9,r4
0c877e  cmp r9,0xc33e
0c8782  jmpr cc_EQ,0x0c87a4
0c8784  mov 0xc33e,r9
0c8788  mov r12,0xd080
0c878c  mov r13,r8
0c878e  calls 0x09904a
0c8792  mov 0xd080,r4
0c8796  jmpr cc_UC,0x0c87a4
0c8798  LAB_0c8798: mov 0xc33e,0xff1c
0c879c  jmpr cc_UC,0x0c87a4
0c879e  LAB_0c879e: bclr 0xfd4e.0x2
0c87a0  jmpr cc_UC,0x0c87a4
0c87a2  LAB_0c87a2: bclr 0xfd4e.0x2
0c87a4  LAB_0c87a4: jb 0xfd4e.0x1,0x0c87bc
0c87a8  mov r12,0xc33a
0c87ac  mov r13,0x181a
0c87b0  mov r14,0x1818
0c87b4  calls 0x0989e8
0c87b8  mov 0xc33a,r4
0c87bc  LAB_0c87bc: mov r6,[r0+]
0c87be  mov r8,[r0+]
0c87c0  mov r9,[r0+]
0c87c2  rets
*/
