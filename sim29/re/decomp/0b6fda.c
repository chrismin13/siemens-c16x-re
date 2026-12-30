// idle_adapt_100ms @ 0b6fda  (470 bytes)

/* 100 ms Q2 task 0x27 (0d29d4): idle closed-loop adaptation (ECT window 0xF1F37..36, |err| <
   0xF1C9C) integrating 0xCB24 into 0xC2CC..DC */

void idle_adapt_100ms(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  short sVar5;
  undefined4 uVar6;
  
  sVar5 = v_idle_rpm_err;
  if (sVar5 < 0) {
    sVar5 = v_idle_rpm_err;
    uVar2 = -sVar5;
  }
  else {
    uVar2 = v_idle_rpm_err;
  }
  if (uVar2 < DAT_0f1c9c) {
    bVar1 = DAT_00e180;
    if (bVar1 < DAT_0f1958) {
      DAT_00e180 = bVar1 + 1;
    }
    else {
      uVar2 = v_idle_flags;
      v_idle_flags = uVar2 | 2;
    }
  }
  else {
    uVar2 = v_idle_flags;
    v_idle_flags = uVar2 & 0xfffd;
    DAT_00e180 = 0;
  }
  bVar1 = v_ect;
  if ((bVar1 < c_idle_adapt_ect_min) || (c_idle_adapt_ect_max < bVar1)) {
    uVar2 = v_idle_flags;
    v_idle_flags = uVar2 & 0xfffe;
  }
  else {
    uVar2 = v_idle_flags;
    v_idle_flags = uVar2 | 1;
  }
  uVar2 = v_idle_flags;
  if (((((uVar2 & 0x4000) == 0) || (uVar2 = v_idle_flags, (uVar2 & 1) == 0)) ||
      (uVar2 = v_idle_flags, (uVar2 & 0x8000) != 0)) ||
     ((uVar2 = v_o2_vss_flags, (uVar2 & 0x2000) != 0 || (uVar2 = v_idle_flags, (uVar2 & 2) == 0))))
  {
    uVar2 = v_ign_flags_b;
    v_ign_flags_b = uVar2 & 0x7fff;
  }
  else {
    uVar2 = v_ign_flags_b;
    v_ign_flags_b = uVar2 | 0x8000;
  }
  uVar2 = v_ign_flags_b;
  if ((uVar2 & 0x8000) != 0) {
    uVar2 = v_tq_revlim_ac_flags;
    if ((uVar2 & 0x8000) == 0) {
      uVar2 = v_baro_hist_flags;
      if ((uVar2 & 0x800) == 0) {
        uVar3 = v_idle_i_tq;
        uVar6 = lib_mul_s16_u16_s32(uVar3,DAT_0f19f6);
        uVar3 = v_idle_adapt_acc;
        uVar4 = DAT_00c2d4;
        uVar6 = lib_sub_sat_s32(uVar3,uVar4,(short)uVar6,(short)((uint)uVar6 >> 0x10));
        v_idle_adapt_acc = (short)uVar6;
        DAT_00c2d4 = (short)((uint)uVar6 >> 0x10);
        sVar5 = DAT_00c2d4;
        if (DAT_0f20ae < sVar5) {
          DAT_00c2d4 = DAT_0f20ae;
        }
        else {
          sVar5 = DAT_00c2d4;
          if (sVar5 < DAT_0f20b0) {
            DAT_00c2d4 = DAT_0f20b0;
          }
        }
        uVar3 = DAT_00c2d4;
        v_idle_adapt_base = uVar3;
      }
      else {
        uVar3 = v_idle_i_tq;
        uVar4 = lib_muldiv_s16_u16_u16_trunc_sat(uVar3,DAT_0f19fc,0x20);
        uVar3 = v_idle_adapt_load;
        sVar5 = lib_add_sat_s16(uVar3,uVar4);
        if (DAT_0f19fe < sVar5) {
          v_idle_adapt_load = DAT_0f19fe;
        }
        else if (sVar5 < DAT_0f1a00) {
          v_idle_adapt_load = DAT_0f1a00;
        }
        else {
          v_idle_adapt_load = sVar5;
        }
      }
    }
    else {
      uVar2 = v_baro_hist_flags;
      if ((uVar2 & 0x800) == 0) {
        uVar3 = v_idle_i_tq;
        uVar6 = lib_mul_s16_u16_s32(uVar3,DAT_0f19f8);
        uVar3 = DAT_00c2d6;
        uVar4 = DAT_00c2d8;
        uVar6 = lib_sub_sat_s32(uVar3,uVar4,(short)uVar6,(short)((uint)uVar6 >> 0x10));
        DAT_00c2d6 = (short)uVar6;
        DAT_00c2d8 = (short)((uint)uVar6 >> 0x10);
        sVar5 = DAT_00c2d8;
        if (DAT_0f20aa < sVar5) {
          DAT_00c2d8 = DAT_0f20aa;
        }
        else {
          sVar5 = DAT_00c2d8;
          if (sVar5 < DAT_0f20ac) {
            DAT_00c2d8 = DAT_0f20ac;
          }
        }
        uVar3 = DAT_00c2d8;
        DAT_00cb20 = uVar3;
      }
      else {
        uVar3 = v_idle_i_tq;
        uVar6 = lib_mul_s16_u16_s32(uVar3,DAT_0f19fa);
        uVar3 = DAT_00c2da;
        uVar4 = DAT_00c2dc;
        uVar6 = lib_sub_sat_s32(uVar3,uVar4,(short)uVar6,(short)((uint)uVar6 >> 0x10));
        DAT_00c2da = (short)uVar6;
        DAT_00c2dc = (short)((uint)uVar6 >> 0x10);
        sVar5 = DAT_00c2dc;
        if (DAT_0f20a6 < sVar5) {
          DAT_00c2dc = DAT_0f20a6;
        }
        else {
          sVar5 = DAT_00c2dc;
          if (sVar5 < DAT_0f20a8) {
            DAT_00c2dc = DAT_0f20a8;
          }
        }
        uVar3 = DAT_00c2dc;
        DAT_00cb1e = uVar3;
      }
      uVar4 = DAT_00c2d0;
      uVar3 = lib_lerp_s16(uVar4,uVar3,(ushort)DAT_0f18e3 << 8);
      DAT_00c2d0 = uVar3;
    }
  }
  return;
}


/* ---- disassembly ----
0b6fda  mov [-r0],r9
0b6fdc  mov r4,0xd1b0
0b6fe0  cmp r4,#0x0
0b6fe2  jmpr cc_SGE,0x0b6fee
0b6fe4  jmpr cc_UC,0x0b6fe6
0b6fe6  LAB_0b6fe6: mov r4,0xd1b0
0b6fea  neg r4
0b6fec  jmpr cc_UC,0x0b6ff2
0b6fee  LAB_0b6fee: mov r4,0xd1b0
0b6ff2  LAB_0b6ff2: cmp r4,0x1c9c
0b6ff6  jmpr cc_NC,0x0b700e
0b6ff8  movb RL4,0xe180
0b6ffc  cmpb RL4,0x1958
0b7000  jmpr cc_NC,0x0b700a
0b7002  addb RL4,#0x1
0b7004  movb 0xe180,RL4
0b7008  jmpr cc_UC,0x0b7014
0b700a  LAB_0b700a: bset 0xfd3c.0x1
0b700c  jmpr cc_UC,0x0b7014
0b700e  LAB_0b700e: bclr 0xfd3c.0x1
0b7010  movb 0xe180,0xff1c
0b7014  LAB_0b7014: movb RL4,0xe30e
0b7018  cmpb RL4,0x1f37
0b701c  jmpr cc_C,0x0b7028
0b701e  cmpb RL4,0x1f36
0b7022  jmpr cc_UGT,0x0b7028
0b7024  bset 0xfd3c.0x0
0b7026  jmpr cc_UC,0x0b702a
0b7028  LAB_0b7028: bclr 0xfd3c.0x0
0b702a  LAB_0b702a: jnb 0xfd3c.0xe,0x0b7042
0b702e  jnb 0xfd3c.0x0,0x0b7042
0b7032  jb 0xfd3c.0xf,0x0b7042
0b7036  jb 0xfd8a.0xd,0x0b7042
0b703a  jnb 0xfd3c.0x1,0x0b7042
0b703e  bset 0xfd3a.0xf
0b7040  jmpr cc_UC,0x0b7044
0b7042  LAB_0b7042: bclr 0xfd3a.0xf
0b7044  LAB_0b7044: jb 0xfd3a.0xf,0x0b704c
0b7048  jmpa cc_UC,0x0b71ac
0b704c  LAB_0b704c: jnb 0xfd14.0xf,0x0b7114
0b7050  jnb 0xfd1c.0xb,0x0b70aa
0b7054  mov r12,0xcb24
0b7058  mov r13,0x19fa
0b705c  calls 0x098bfa
0b7060  mov r14,r4
0b7062  mov r15,r5
0b7064  mov r12,0xc2da
0b7068  mov r13,0xc2dc
0b706c  calls 0x0990ec
0b7070  mov 0xc2da,r4
0b7074  mov 0xc2dc,r5
0b7078  mov r2,0xc2dc
0b707c  cmp r2,0x20a6
0b7080  jmpr cc_SLE,0x0b708c
0b7082  mov r3,0x20a6
0b7086  mov 0xc2dc,r3
0b708a  jmpr cc_UC,0x0b709e
0b708c  LAB_0b708c: mov r4,0xc2dc
0b7090  cmp r4,0x20a8
0b7094  jmpr cc_SGE,0x0b709e
0b7096  mov r5,0x20a8
0b709a  mov 0xc2dc,r5
0b709e  LAB_0b709e: mov r4,0xc2dc
0b70a2  mov 0xcb1e,r4
0b70a6  mov r9,r4
0b70a8  jmpr cc_UC,0x0b70fe
0b70aa  LAB_0b70aa: mov r12,0xcb24
0b70ae  mov r13,0x19f8
0b70b2  calls 0x098bfa
0b70b6  mov r14,r4
0b70b8  mov r15,r5
0b70ba  mov r12,0xc2d6
0b70be  mov r13,0xc2d8
0b70c2  calls 0x0990ec
0b70c6  mov 0xc2d6,r4
0b70ca  mov 0xc2d8,r5
0b70ce  mov r2,0xc2d8
0b70d2  cmp r2,0x20aa
0b70d6  jmpr cc_SLE,0x0b70e2
0b70d8  mov r3,0x20aa
0b70dc  mov 0xc2d8,r3
0b70e0  jmpr cc_UC,0x0b70f4
0b70e2  LAB_0b70e2: mov r4,0xc2d8
0b70e6  cmp r4,0x20ac
0b70ea  jmpr cc_SGE,0x0b70f4
0b70ec  mov r5,0x20ac
0b70f0  mov 0xc2d8,r5
0b70f4  LAB_0b70f4: mov r4,0xc2d8
0b70f8  mov 0xcb20,r4
0b70fc  mov r9,r4
0b70fe  LAB_0b70fe: mov r12,0xc2d0
0b7102  mov r13,r9
0b7104  movbz r14,0x18e3
0b7108  shl r14,#0x8
0b710a  calls 0x0985e2
0b710e  mov 0xc2d0,r4
0b7112  jmpr cc_UC,0x0b71ac
0b7114  LAB_0b7114: jnb 0xfd1c.0xb,0x0b715a
0b7118  mov r12,0xcb24
0b711c  mov r13,0x19fc
0b7120  mov r14,#0x20
0b7124  calls 0x098b66
0b7128  mov r13,r4
0b712a  mov r12,0xc2ce
0b712e  calls 0x0984b2
0b7132  mov r9,r4
0b7134  cmp r9,0x19fe
0b7138  jmpr cc_SLE,0x0b7144
0b713a  mov r4,0x19fe
0b713e  mov 0xc2ce,r4
0b7142  jmpr cc_UC,0x0b71ac
0b7144  LAB_0b7144: cmp r9,0x1a00
0b7148  jmpr cc_SGE,0x0b7154
0b714a  mov r4,0x1a00
0b714e  mov 0xc2ce,r4
0b7152  jmpr cc_UC,0x0b71ac
0b7154  LAB_0b7154: mov 0xc2ce,r9
0b7158  jmpr cc_UC,0x0b71ac
0b715a  LAB_0b715a: mov r12,0xcb24
0b715e  mov r13,0x19f6
0b7162  calls 0x098bfa
0b7166  mov r14,r4
0b7168  mov r15,r5
0b716a  mov r12,0xc2d2
0b716e  mov r13,0xc2d4
0b7172  calls 0x0990ec
0b7176  mov 0xc2d2,r4
0b717a  mov 0xc2d4,r5
0b717e  mov r2,0xc2d4
0b7182  cmp r2,0x20ae
0b7186  jmpr cc_SLE,0x0b7192
0b7188  mov r3,0x20ae
0b718c  mov 0xc2d4,r3
0b7190  jmpr cc_UC,0x0b71a4
0b7192  LAB_0b7192: mov r4,0xc2d4
0b7196  cmp r4,0x20b0
0b719a  jmpr cc_SGE,0x0b71a4
0b719c  mov r5,0x20b0
0b71a0  mov 0xc2d4,r5
0b71a4  LAB_0b71a4: mov r4,0xc2d4
0b71a8  mov 0xc2cc,r4
0b71ac  LAB_0b71ac: mov r9,[r0+]
0b71ae  rets
*/
