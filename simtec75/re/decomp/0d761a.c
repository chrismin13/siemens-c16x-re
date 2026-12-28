// lam_adapt_mult_learn @ 0d761a  (216 bytes)

/* task 0x25 (every 10th pass = 100 ms): rear-O2 trim adaptation enable (!0xFD42.15, 0xFDB6.0, cat
   temp high byte 0xE45D > 0x701F1, cat aging 0xF5CC < 0x7011A, rear O2 valid +0x96.0, steady
   0xFDBA.5, STFT+LTFT inside clamp limits); calls 0d78ba or 0d7a74; computes delay-asymmetry trim
   +0x48 = (+0x50 + +0x54) * 0x731E5(rpm, load) >> 8 */

void lam_adapt_mult_learn(void)

{
  ushort uVar1;
  short sVar2;
  undefined1 uVar3;
  short sVar4;
  undefined2 uVar5;
  
  sVar2 = v_lam_obj_ptr;
  uVar1 = v_drv_flags2 >> 0xf ^ 1;
  PSW = PSW & 0xffbf | uVar1 << 6;
  if (((((bool)((byte)uVar1 & (byte)v_lam_cl_flags & 1)) &&
       (c_lam_dly_adapt_cattemp_min < v_cat_temp_scaled._1_1_)) &&
      (*(byte *)((uint3)(v_lam_obj_ptr + 0x16cU & 0x3fff) + 0x70000) < c_lam_dly_adapt_cat_age_max))
     && (((v_cat_purge_flags & 0x20) >> 5 &
         *(ushort *)((uint3)(v_lam_obj_ptr + 0x96U & 0x3fff) + 0x70000) & 1) != 0)) {
    sVar4 = lib_add_sat_s16(*(undefined2 *)((uint3)(v_lam_obj_ptr + 4U & 0x3fff) + 0x70000),
                            *(undefined2 *)((uint3)(v_lam_obj_ptr + 0x10U & 0x3fff) + 0x70000));
    sVar4 = lib_add_sat_s16(sVar4 >> 1,*(undefined2 *)((uint3)(sVar2 + 0x20U & 0x3fff) + 0x70000));
    if ((sVar4 <= *(short *)((uint3)(sVar2 + 0xcU & 0x3fff) + 0x70000) >> 1) ||
       (*(short *)((uint3)(sVar2 + 0xeU & 0x3fff) + 0x70000) >> 1 <= sVar4)) goto LAB_0d769e;
    if ((v_cat_purge_flags & 1) == 0) {
      if ((v_cat_purge_flags & 0x80) == 0) {
        *(undefined2 *)((uint3)(sVar2 + 0x4cU & 0x3fff) + 0x70000) = 0;
        v_cat_purge_flags = v_cat_purge_flags | 0x80;
      }
      else {
        lam_adapt_mult_calc(sVar2);
      }
      goto LAB_0d76a6;
    }
    v_cat_purge_flags = v_cat_purge_flags | 0x40;
  }
  else {
LAB_0d769e:
    v_cat_purge_flags = v_cat_purge_flags & 0xffbf;
  }
  lam_adapt_mult_clear(sVar2);
LAB_0d76a6:
  lib_axis_set_a_u8(0xa7c,0x1c,v_rpm32);
  lib_axis_set_b_u8(0xa85,0x1c,v_air_charge_pred._1_1_);
  uVar3 = lib_split2d_u8((short)&m_lam_dly_adapt_gain,0x1c);
  uVar5 = lib_add_sat_s16(*(undefined2 *)((uint3)(sVar2 + 0x50U & 0x3fff) + 0x70000),
                          *(undefined2 *)((uint3)(sVar2 + 0x54U & 0x3fff) + 0x70000));
  uVar5 = lib_mul_s16_u8_shr8(uVar5,uVar3);
  *(undefined2 *)((uint3)(sVar2 + 0x48U & 0x3fff) + 0x70000) = uVar5;
  return;
}


/* ---- disassembly ----
0d761a  mov [-r0],r9
0d761c  mov [-r0],r8
0d761e  mov r8,0xf5ec
0d7622  bmovn 0xff10.0x6,0xfd42.0xf
0d7626  bcmp 0xff10.0x6,0xfdb6.0x0
0d762a  jmpa cc_NC,0x0d769e
0d762e  movb RL1,0xe45d
0d7632  cmpb RL1,0x1f1
0d7636  jmpr cc_ULE,0x0d769e
0d7638  movb RL2,[r8+#0x16c]
0d763c  cmpb RL2,0x11a
0d7640  jmpr cc_NC,0x0d769e
0d7642  mov r12,[r8+#0x96]
0d7646  and r12,#0x1
0d7648  mov r13,#0x0
0d764a  bmov r13.0x0,0xfdba.0x5
0d764e  and r13,r12
0d7650  jmpr cc_EQ,0x0d769e
0d7652  mov r12,[r8+#0x4]
0d7656  mov r13,[r8+#0x10]
0d765a  calls 0x0a4270
0d765e  mov r12,r4
0d7660  ashr r12,#0x1
0d7662  mov r13,[r8+#0x20]
0d7666  calls 0x0a4270
0d766a  mov r9,r4
0d766c  mov r12,[r8+#0xc]
0d7670  ashr r12,#0x1
0d7672  cmp r12,r9
0d7674  jmpr cc_SGE,0x0d769e
0d7676  mov r12,[r8+#0xe]
0d767a  ashr r12,#0x1
0d767c  cmp r12,r9
0d767e  jmpr cc_SLE,0x0d769e
0d7680  jb 0xfdba.0x0,0x0d769a
0d7684  jb 0xfdba.0x7,0x0d7692
0d7688  mov r9,#0x0
0d768a  mov [r8+#0x4c],r9
0d768e  bset 0xfdba.0x7
0d7690  jmpr cc_UC,0x0d76a6
0d7692  LAB_0d7692: mov r12,r8
0d7694  calla cc_UC,0x0d78ba
0d7698  jmpr cc_UC,0x0d76a6
0d769a  LAB_0d769a: bset 0xfdba.0x6
0d769c  jmpr cc_UC,0x0d76a0
0d769e  LAB_0d769e: bclr 0xfdba.0x6
0d76a0  LAB_0d76a0: mov r12,r8
0d76a2  calla cc_UC,0x0d7a74
0d76a6  LAB_0d76a6: mov r12,#0xa7c
0d76aa  mov r13,#0x1c
0d76ae  movbz r14,0xcada
0d76b2  calls 0x0a3002
0d76b6  mov r12,#0xa85
0d76ba  mov r13,#0x1c
0d76be  movbz r14,0xd6df
0d76c2  calls 0x0a3058
0d76c6  mov r12,#0x31e5
0d76ca  mov r13,#0x1c
0d76ce  calls 0x0a31d8
0d76d2  movbz r9,RL4
0d76d4  mov r12,[r8+#0x50]
0d76d8  mov r13,[r8+#0x54]
0d76dc  calls 0x0a4270
0d76e0  mov r12,r4
0d76e2  mov r13,r9
0d76e4  calls 0x0a4970
0d76e8  mov [r8+#0x48],r4
0d76ec  mov r8,[r0+]
0d76ee  mov r9,[r0+]
0d76f0  rets
*/
