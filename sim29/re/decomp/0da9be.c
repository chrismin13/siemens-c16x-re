// tq_tcu_ext_intervention @ 0da9be  (530 bytes)

/* WARNING: Removing unreachable block (ram,0x0daaec) */
/* WARNING: Removing unreachable block (ram,0x0dab7c) */
/* 10 ms (task 0x14): AT (0xFDF4.3) CAN TCU torque max/min conversion (0xC958/0xC956 -> 0xD460/64 &
   0xD45E/62) plus net torque available/current 0xD468/0xD466 for CAN TX (S75 0d318e) */

void tq_tcu_ext_intervention(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  short sVar6;
  char cVar7;
  undefined2 uVar8;
  short sVar9;
  int iVar10;
  
  uVar1 = DAT_00fdaa;
  if (((uVar1 & 0x1000) != 0) && (uVar1 = v_sys_cfg_flags, (uVar1 & 8) != 0)) {
    uVar1 = v_thr_misf_flags;
    if ((((uVar1 & 0x200) == 0) &&
        ((uVar1 = DAT_00fd78, (uVar1 & 0x800) == 0 &&
         (uVar1 = v_mon_reaction_flags, (uVar1 & 0x200) == 0)))) &&
       ((uVar1 = v_imm_sec_flags, (uVar1 & 0x80) == 0 ||
        (uVar1 = v_imm_sec_flags, (uVar1 & 0x100) == 0)))) {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    uVar2 = PSW;
    uVar1 = v_mon_tq_flags;
    v_mon_tq_flags = uVar1 & 0xdfff | ((uVar2 & 0x40) >> 6 ^ 1) << 0xd;
    cVar7 = DAT_00e09d;
    if (cVar7 == '\x01') {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    uVar2 = PSW;
    uVar1 = v_mon_tq_flags;
    v_mon_tq_flags = uVar1 & 0x7fff | ((uVar2 & 0x40) >> 6) << 0xf;
    uVar1 = v_mon_tq_flags;
    if ((((((((uVar1 & 0x2000) == 0) && (uVar1 = v_eng_state_flags, (uVar1 & 0x100) == 0)) &&
           (uVar1 = v_eng_state_flags, (uVar1 & 0x200) == 0)) &&
          ((uVar1 = v_eng_state_flags, (uVar1 & 0x400) == 0 &&
           (uVar1 = v_baro_hist_flags, (uVar1 & 0x1000) != 0)))) &&
         ((uVar1 = v_sys_cfg_flags, (uVar1 & 0x100) == 0 &&
          ((uVar1 = v_sys_cfg_flags, (uVar1 & 0x800) == 0 &&
           (uVar1 = v_mon_flags_fd22, (uVar1 & 1) == 0)))))) &&
        (uVar1 = v_mon_flags_fd22, (uVar1 & 0x8000) == 0)) &&
       ((*(ushort *)((uint3)((ushort)PTR_DAT_0923c6 & 0x3fff) + 0xf0000) & 0xf) == 0)) {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    uVar2 = PSW;
    uVar1 = v_mon_tq_flags;
    v_mon_tq_flags = uVar1 & 0xbfff | ((uVar2 & 0x40) >> 6) << 0xe;
    uVar1 = v_mon_tq_flags;
    if (((uVar1 & 0x4000) == 0) || (uVar1 = v_mon_tq_flags, (uVar1 & 0x8000) == 0)) {
      v_tq_tcu_max_ign = 0x7fff;
      v_tq_tcu_max_air = 0x7fff;
      v_tq_tcu_min_ign = 0;
      v_tq_tcu_min_air = 0;
    }
    else {
      uVar2 = DAT_00c958;
      uVar3 = (uVar2 - 0x200) * 0x20;
      uVar4 = v_tq_loss;
      uVar1 = uVar3 - uVar4;
      uVar2 = ((ushort)(uVar2 < 0x200) * -0x20 | uVar2 - 0x200 >> 0xb) - ((short)uVar4 >> 0xf);
      uVar3 = (ushort)(uVar3 < uVar4);
      sVar9 = uVar2 - uVar3;
      if ((uVar2 != uVar3 && -1 < sVar9) || (-1 < sVar9)) {
        if ((sVar9 < 0) || ((uVar2 == uVar3 && (uVar1 < 0x8000)))) {
          v_tq_tcu_max_air = uVar1;
          v_tq_tcu_max_ign = uVar1;
        }
        else {
          v_tq_tcu_max_ign = 0x7fff;
          v_tq_tcu_max_air = 0x7fff;
        }
      }
      else {
        v_tq_tcu_max_ign = 0;
        v_tq_tcu_max_air = 0;
      }
      uVar2 = DAT_00c956;
      uVar3 = (uVar2 - 0x200) * 0x20;
      uVar4 = v_tq_loss;
      uVar1 = uVar3 - uVar4;
      uVar2 = ((ushort)(uVar2 < 0x200) * -0x20 | uVar2 - 0x200 >> 0xb) - ((short)uVar4 >> 0xf);
      uVar3 = (ushort)(uVar3 < uVar4);
      sVar9 = uVar2 - uVar3;
      if (sVar9 < 0) {
        v_tq_tcu_min_ign = 0;
        v_tq_tcu_min_air = 0;
      }
      else if ((sVar9 < 0) || ((uVar2 == uVar3 && (uVar1 < 0x8000)))) {
        v_tq_tcu_min_air = uVar1;
        v_tq_tcu_min_ign = uVar1;
      }
      else {
        v_tq_tcu_min_ign = 0x7fff;
        v_tq_tcu_min_air = 0x7fff;
      }
    }
  }
  if (c_tq_max_fac == 0) {
    iVar10 = 0x7fff;
  }
  else {
    uVar2 = v_tq_max_scaled;
    uVar1 = v_ign_eff_base;
    iVar10 = lib_div_u32_u16_rnd_u32
                       ((short)((uint)uVar2 * (uint)uVar1),
                        (short)((uint)uVar2 * (uint)uVar1 >> 0x10),c_tq_max_fac);
    sVar9 = v_tq_loss;
    iVar10 = iVar10 + sVar9;
  }
  sVar9 = (short)iVar10;
  if (iVar10 < 0x7fff) {
    if ((iVar10 < 0x10000) && (iVar10 < 0)) {
      v_tq_can_net_max = 0;
      v_tq_can_net_curr = 0;
    }
    else {
      v_tq_can_net_max = sVar9;
      sVar5 = v_tq_target_net;
      sVar6 = v_tq_target_net;
      if (sVar9 == sVar6 || sVar9 - sVar6 < 0 != SBORROW2(sVar9,sVar5)) {
        v_tq_can_net_curr = sVar9;
      }
      else {
        uVar8 = v_tq_target_net;
        uVar8 = lib_s16_max0(uVar8);
        v_tq_can_net_curr = uVar8;
      }
    }
  }
  else {
    v_tq_can_net_max = 0x7fff;
    uVar8 = v_tq_target_net;
    uVar8 = lib_s16_max0(uVar8);
    v_tq_can_net_curr = uVar8;
  }
  return;
}


/* ---- disassembly ----
0da9be  mov [-r0],r9
0da9c0  mov [-r0],r8
0da9c2  jb 0xfdaa.0xc,0x0da9ca
0da9c6  jmpa cc_UC,0x0dab3a
0da9ca  LAB_0da9ca: jb 0xfdf4.0x3,0x0da9d2
0da9ce  jmpa cc_UC,0x0dab3a
0da9d2  LAB_0da9d2: jnb 0xfd0e.0x9,0x0da9d8
0da9d6  jmpr cc_UC,0x0da9f4
0da9d8  LAB_0da9d8: jb 0xfd78.0xb,0x0da9f4
0da9dc  jmpr cc_UC,0x0da9de
0da9de  LAB_0da9de: jb 0xfd34.0x9,0x0da9f4
0da9e2  jmpr cc_UC,0x0da9e4
0da9e4  LAB_0da9e4: jnb 0xfdfe.0x7,0x0da9f0
0da9e8  jmpr cc_UC,0x0da9ea
0da9ea  LAB_0da9ea: jb 0xfdfe.0x8,0x0da9f4
0da9ee  jmpr cc_UC,0x0da9f0
0da9f0  LAB_0da9f0: bset 0xff10.0x6
0da9f2  jmpr cc_UC,0x0da9f6
0da9f4  LAB_0da9f4: bclr 0xff10.0x6
0da9f6  LAB_0da9f6: bmovn 0xfd84.0xd,0xff10.0x6
0da9fa  movb RL4,0xe09d
0da9fe  cmpb RL4,#0x1
0daa00  jmpr cc_NE,0x0daa06
0daa02  bset 0xff10.0x6
0daa04  jmpr cc_UC,0x0daa08
0daa06  LAB_0daa06: bclr 0xff10.0x6
0daa08  LAB_0daa08: bmov 0xfd84.0xf,0xff10.0x6
0daa0c  jnb 0xfd84.0xd,0x0daa12
0daa10  jmpr cc_UC,0x0daa56
0daa12  LAB_0daa12: jb 0xfd30.0x8,0x0daa56
0daa16  jmpr cc_UC,0x0daa18
0daa18  LAB_0daa18: jb 0xfd30.0x9,0x0daa56
0daa1c  jmpr cc_UC,0x0daa1e
0daa1e  LAB_0daa1e: jb 0xfd30.0xa,0x0daa56
0daa22  jmpr cc_UC,0x0daa24
0daa24  LAB_0daa24: jb 0xfd1c.0xc,0x0daa2a
0daa28  jmpr cc_UC,0x0daa56
0daa2a  LAB_0daa2a: jb 0xfdf4.0x8,0x0daa56
0daa2e  jmpr cc_UC,0x0daa30
0daa30  LAB_0daa30: jb 0xfdf4.0xb,0x0daa56
0daa34  jmpr cc_UC,0x0daa36
0daa36  LAB_0daa36: jb 0xfd22.0x0,0x0daa56
0daa3a  jmpr cc_UC,0x0daa3c
0daa3c  LAB_0daa3c: jb 0xfd22.0xf,0x0daa56
0daa40  jmpr cc_UC,0x0daa42
0daa42  LAB_0daa42: mov r4,0x63c6
0daa46  mov r5,[r4]
0daa48  and r5,#0xf
0daa4c  cmp r5,#0x0
0daa4e  jmpr cc_EQ,0x0daa52
0daa50  jmpr cc_UC,0x0daa56
0daa52  LAB_0daa52: bset 0xff10.0x6
0daa54  jmpr cc_UC,0x0daa58
0daa56  LAB_0daa56: bclr 0xff10.0x6
0daa58  LAB_0daa58: bmov 0xfd84.0xe,0xff10.0x6
0daa5c  jnb 0xfd84.0xe,0x0dab18
0daa60  jnb 0xfd84.0xf,0x0dab18
0daa64  mov r8,0xc958
0daa68  mov r9,#0x0
0daa6a  sub r8,#0x200
0daa6e  subc r9,#0x0
0daa70  mov r4,r8
0daa72  shl r8,#0x5
0daa74  shl r9,#0x5
0daa76  shr r4,#0xb
0daa78  or r9,r4
0daa7a  mov r4,0xd376
0daa7e  mov r5,r4
0daa80  ashr r5,#0xf
0daa82  sub r8,r4
0daa84  subc r9,r5
0daa86  cmp r9,#0x0
0daa88  jmpr cc_SGT,0x0daa9a
0daa8a  jmpr cc_SLT,0x0daa90
0daa8c  cmp r8,#0x0
0daa8e  jmpr cc_NC,0x0daa9a
0daa90  LAB_0daa90: mov 0xd460,0xff1c
0daa94  mov 0xd464,0xff1c
0daa98  jmpr cc_UC,0x0daac2
0daa9a  LAB_0daa9a: cmp r9,#0x0
0daa9c  jmpr cc_SLT,0x0daab8
0daa9e  jmpr cc_SGT,0x0daaa6
0daaa0  cmp r8,#0x7fff
0daaa4  jmpr cc_ULE,0x0daab8
0daaa6  LAB_0daaa6: mov r4,#0x7fff
0daaaa  mov 0xd460,r4
0daaae  mov r5,#0x7fff
0daab2  mov 0xd464,r5
0daab6  jmpr cc_UC,0x0daac2
0daab8  LAB_0daab8: mov r4,r8
0daaba  mov 0xd464,r4
0daabe  mov 0xd460,r4
0daac2  LAB_0daac2: mov r8,0xc956
0daac6  mov r9,#0x0
0daac8  sub r8,#0x200
0daacc  subc r9,#0x0
0daace  mov r4,r8
0daad0  shl r8,#0x5
0daad2  shl r9,#0x5
0daad4  shr r4,#0xb
0daad6  or r9,r4
0daad8  mov r4,0xd376
0daadc  mov r5,r4
0daade  ashr r5,#0xf
0daae0  sub r8,r4
0daae2  subc r9,r5
0daae4  cmp r9,#0x0
0daae6  jmpr cc_SLT,0x0dab32
0daae8  jmpr cc_SGT,0x0daaee
0daaea  cmp r8,#0x0
0daaec  jmpr cc_C,0x0dab32
0daaee  LAB_0daaee: cmp r9,#0x0
0daaf0  jmpr cc_SLT,0x0dab0c
0daaf2  jmpr cc_SGT,0x0daafa
0daaf4  cmp r8,#0x7fff
0daaf8  jmpr cc_ULE,0x0dab0c
0daafa  LAB_0daafa: mov r5,#0x7fff
0daafe  mov 0xd45e,r5
0dab02  mov r2,#0x7fff
0dab06  mov 0xd462,r2
0dab0a  jmpr cc_UC,0x0dab3a
0dab0c  LAB_0dab0c: mov r4,r8
0dab0e  mov 0xd462,r4
0dab12  mov 0xd45e,r4
0dab16  jmpr cc_UC,0x0dab3a
0dab18  LAB_0dab18: mov r4,#0x7fff
0dab1c  mov 0xd460,r4
0dab20  mov r5,#0x7fff
0dab24  mov 0xd464,r5
0dab28  mov 0xd45e,0xff1c
0dab2c  mov 0xd462,0xff1c
0dab30  jmpr cc_UC,0x0dab3a
0dab32  LAB_0dab32: mov 0xd45e,0xff1c
0dab36  mov 0xd462,0xff1c
0dab3a  LAB_0dab3a: mov r4,0x20d4
0dab3e  cmp r4,#0x0
0dab40  jmpr cc_EQ,0x0dab70
0dab42  mov r8,0xd39a
0dab46  mov r5,0xcb0e
0dab4a  mulu r8,r5
0dab4c  mov r9,0xfe0c
0dab50  mov r8,0xfe0e
0dab54  mov r12,r8
0dab56  mov r13,r9
0dab58  mov r14,r4
0dab5a  calls 0x098980
0dab5e  mov r10,0xd376
0dab62  mov r11,r10
0dab64  ashr r11,#0xf
0dab66  add r4,r10
0dab68  addc r5,r11
0dab6a  mov r8,r4
0dab6c  mov r9,r5
0dab6e  jmpr cc_UC,0x0dab76
0dab70  LAB_0dab70: mov r8,#0x7fff
0dab74  mov r9,#0x0
0dab76  LAB_0dab76: cmp r9,#0x0
0dab78  jmpr cc_SLT,0x0dab98
0dab7a  jmpr cc_SGT,0x0dab82
0dab7c  cmp r8,#0x7fff
0dab80  jmpr cc_C,0x0dab98
0dab82  LAB_0dab82: mov r4,#0x7fff
0dab86  mov 0xd468,r4
0dab8a  mov r12,0xd3b2
0dab8e  calls 0x098e8e
0dab92  mov 0xd466,r4
0dab96  jmpr cc_UC,0x0dabca
0dab98  LAB_0dab98: cmp r9,#0x0
0dab9a  jmpr cc_SGT,0x0dabac
0dab9c  jmpr cc_SLT,0x0daba2
0dab9e  cmp r8,#0x0
0daba0  jmpr cc_NC,0x0dabac
0daba2  LAB_0daba2: mov 0xd468,0xff1c
0daba6  mov 0xd466,0xff1c
0dabaa  jmpr cc_UC,0x0dabca
0dabac  LAB_0dabac: mov r4,r8
0dabae  mov 0xd468,r4
0dabb2  cmp r4,0xd3b2
0dabb6  jmpr cc_SGT,0x0dabbe
0dabb8  mov 0xd466,r4
0dabbc  jmpr cc_UC,0x0dabca
0dabbe  LAB_0dabbe: mov r12,0xd3b2
0dabc2  calls 0x098e8e
0dabc6  mov 0xd466,r4
0dabca  LAB_0dabca: mov r8,[r0+]
0dabcc  mov r9,[r0+]
0dabce  rets
*/
