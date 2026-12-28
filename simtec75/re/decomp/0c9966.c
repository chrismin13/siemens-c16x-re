// lam_mon_steady_check @ 0c9966  (394 bytes)

/* task 0x26: rpm/load stability (0xE37A/0xE37C) and O2 amplitude vs 0x71B38 -> 0xFDBA.12 cat/O2 mon
   steady enable */

void lam_mon_steady_check(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  byte bVar5;
  
  sVar2 = v_lam_obj_ptr;
  if ((v_obd_dc_flags & 0x8000) == 0) {
    return;
  }
  if ((v_obd_dc_flags & 1) == 0) {
    v_lam_mon_rpm_filt = v_rpm;
    v_lam_mon_load_filt = v_air_charge_pred;
    return;
  }
  if (c_lam_mon_amp_upd_cnt < *(ushort *)((uint3)(v_lam_obj_ptr + 0x122U & 0x3fff) + 0x70000)) {
    lib_axis_set_a_u8(0xb56,0x1c,*(undefined1 *)((uint3)(v_lam_obj_ptr + 300U & 0x3fff) + 0x70000));
    uVar4 = lib_split1d_u16((short)&m_lam_mon_o2_amp_max,0x1c);
    *(undefined2 *)((uint3)(sVar2 + 0x16eU & 0x3fff) + 0x70000) = uVar4;
  }
  uVar3 = lib_sub_sat_s16(*(undefined2 *)((uint3)(sVar2 + 8U & 0x3fff) + 0x70000),
                          *(undefined2 *)((uint3)(sVar2 + 4U & 0x3fff) + 0x70000));
  if ((short)uVar3 < 0) {
    uVar3 = -uVar3;
  }
  uVar1 = *(ushort *)((uint3)(sVar2 + 0x16eU & 0x3fff) + 0x70000);
  if (uVar3 < uVar1) {
    bVar5 = (byte)(uVar1 >> 8) | 0x80;
  }
  else {
    bVar5 = 0;
  }
  if ((v_eng_flags3 & 0x20) == 0) {
    v_lam_mon_rpm_filt = lib_lerp_u16(v_lam_mon_rpm_filt,v_rpm,c_lam_mon_rpm_pt1);
    v_lam_mon_load_filt = lib_lerp_u16(v_lam_mon_load_filt,v_air_charge_pred,c_lam_mon_load_pt1);
    uVar3 = lib_absdiff_u16(v_rpm,v_lam_mon_rpm_filt);
    if (uVar3 < c_lam_mon_rpm_diff_max) {
      v_mon_flags_1 = v_mon_flags_1 | 4;
    }
    else {
      v_lam_mon_rpm_filt = v_rpm;
      v_mon_flags_1 = v_mon_flags_1 & 0xfffb;
    }
    uVar3 = lib_absdiff_u16(v_air_charge_pred,v_lam_mon_load_filt);
    if (c_lam_mon_load_diff_max <= uVar3) {
      v_lam_mon_load_filt = v_air_charge_pred;
      v_mon_flags_1 = v_mon_flags_1 & 0xfffb;
    }
  }
  if ((bool)(bVar5 >> 7 & (byte)((v_mon_flags_1 & 4) >> 2))) {
    uVar3 = sVar2 + 0x170;
    if (*(ushort *)((uint3)(uVar3 & 0x3fff) + 0x70000) <= c_lam_mon_air_sum_min) {
      uVar4 = lib_mul_u16_shr16(v_air_flow_ref,0x199);
      uVar4 = lib_add_sat_u16(*(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0x70000),uVar4);
      *(undefined2 *)((uint3)(uVar3 & 0x3fff) + 0x70000) = uVar4;
      return;
    }
    uVar4 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar2 + 0x174U & 0x3fff) + 0x70000),
                            v_thr_angle_delta);
    *(undefined2 *)((uint3)(sVar2 + 0x174U & 0x3fff) + 0x70000) = uVar4;
    uVar3 = sVar2 + 0x172;
    *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
         *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) + '\x01';
    if (c_lam_mon_thr_jitter_div < *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000)) {
      *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) = 0;
      uVar4 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar2 + 0x174U & 0x3fff) + 0x70000),
                              c_lam_mon_thr_jitter_dec);
      *(undefined2 *)((uint3)(sVar2 + 0x174U & 0x3fff) + 0x70000) = uVar4;
    }
    if (c_lam_mon_jitter_enter < c_lam_mon_jitter_exit) {
      if ((v_cat_purge_flags & 0x1000) != 0) {
        if (*(ushort *)((uint3)(sVar2 + 0x174U & 0x3fff) + 0x70000) <= c_lam_mon_jitter_exit) {
          return;
        }
        goto LAB_0c9ad6;
      }
      if (c_lam_mon_jitter_enter < *(ushort *)((uint3)(sVar2 + 0x174U & 0x3fff) + 0x70000)) {
        return;
      }
    }
    v_cat_purge_flags = v_cat_purge_flags | 0x1000;
  }
  else {
    *(undefined2 *)((uint3)(sVar2 + 0x170U & 0x3fff) + 0x70000) = 0;
    *(undefined2 *)((uint3)(sVar2 + 0x174U & 0x3fff) + 0x70000) = 0;
    *(undefined1 *)((uint3)(sVar2 + 0x172U & 0x3fff) + 0x70000) = 0;
LAB_0c9ad6:
    v_cat_purge_flags = v_cat_purge_flags & 0xefff;
  }
  return;
}


/* ---- disassembly ----
0c9966  mov [-r0],r9
0c9968  mov [-r0],r8
0c996a  mov r9,0xf5ec
0c996e  jb 0xfd60.0xf,0x0c9976
0c9972  jmpa cc_UC,0x0c9aea
0c9976  LAB_0c9976: jb 0xfd60.0x0,0x0c997e
0c997a  jmpa cc_UC,0x0c9ada
0c997e  LAB_0c997e: mov r12,[r9+#0x122]
0c9982  cmp r12,0x6de
0c9986  jmpr cc_ULE,0x0c99aa
0c9988  mov r12,#0xb56
0c998c  mov r13,#0x1c
0c9990  movb RL1,[r9+#0x12c]
0c9994  movbz r14,RL1
0c9996  calls 0x0a3002
0c999a  mov r12,#0x1b38
0c999e  mov r13,#0x1c
0c99a2  calls 0x0a31a0
0c99a6  mov [r9+#0x16e],r4
0c99aa  LAB_0c99aa: mov r12,[r9+#0x8]
0c99ae  mov r13,[r9+#0x4]
0c99b2  calls 0x0a4e2a
0c99b6  mov r12,r4
0c99b8  cmp r12,#0x0
0c99ba  jmpr cc_SGE,0x0c99be
0c99bc  neg r12
0c99be  LAB_0c99be: mov r8,[r9+#0x16e]
0c99c2  cmp r8,r12
0c99c4  jmpr cc_ULE,0x0c99ca
0c99c6  bset r8.0xf
0c99c8  jmpr cc_UC,0x0c99cc
0c99ca  LAB_0c99ca: bclr r8.0xf
0c99cc  LAB_0c99cc: jb 0xfd7e.0x5,0x0c9a34
0c99d0  mov r12,0xe37a
0c99d4  mov r13,0xe15a
0c99d8  mov r14,0x668
0c99dc  calls 0x0a438a
0c99e0  mov 0xe37a,r4
0c99e4  mov r12,0xe37c
0c99e8  mov r13,0xd6de
0c99ec  mov r14,0x5fa
0c99f0  calls 0x0a438a
0c99f4  mov 0xe37c,r4
0c99f8  mov r12,0xe15a
0c99fc  mov r13,0xe37a
0c9a00  calls 0x0a4ea8
0c9a04  cmp r4,0x67a
0c9a08  jmpr cc_NC,0x0c9a0e
0c9a0a  bset 0xfd62.0x2
0c9a0c  jmpr cc_UC,0x0c9a18
0c9a0e  LAB_0c9a0e: mov r12,0xe15a
0c9a12  mov 0xe37a,r12
0c9a16  bclr 0xfd62.0x2
0c9a18  LAB_0c9a18: mov r12,0xd6de
0c9a1c  mov r13,0xe37c
0c9a20  calls 0x0a4ea8
0c9a24  cmp r4,0x608
0c9a28  jmpr cc_C,0x0c9a34
0c9a2a  mov r12,0xd6de
0c9a2e  mov 0xe37c,r12
0c9a32  bclr 0xfd62.0x2
0c9a34  LAB_0c9a34: bcmp r8.0xf,0xfd62.0x2
0c9a38  jmpa cc_NC,0x0c9ac6
0c9a3c  mov r12,r9
0c9a3e  add r12,#0x170
0c9a42  mov r8,[r12]
0c9a44  cmp r8,0x60e
0c9a48  jmpr cc_ULE,0x0c9aac
0c9a4a  mov r12,[r9+#0x174]
0c9a4e  movbz r13,0xc1f5
0c9a52  calls 0x0a42e6
0c9a56  mov [r9+#0x174],r4
0c9a5a  mov r12,r9
0c9a5c  add r12,#0x172
0c9a60  movb RL1,[r12]
0c9a62  addb RL1,#0x1
0c9a64  movb [r12],RL1
0c9a66  movb RL1,[r12]
0c9a68  cmpb RL1,0x3d5
0c9a6c  jmpr cc_ULE,0x0c9a82
0c9a6e  movb RL1,#0x0
0c9a70  movb [r12],RL1
0c9a72  mov r12,[r9+#0x174]
0c9a76  movbz r13,0x3d2
0c9a7a  calls 0x0a4eb2
0c9a7e  mov [r9+#0x174],r4
0c9a82  LAB_0c9a82: mov r8,0x7de
0c9a86  cmp r8,0x7dc
0c9a8a  jmpr cc_NC,0x0c9aa8
0c9a8c  jb 0xfdba.0xc,0x0c9a9c
0c9a90  mov r12,[r9+#0x174]
0c9a94  cmp r12,0x7de
0c9a98  jmpr cc_UGT,0x0c9aea
0c9a9a  jmpr cc_UC,0x0c9aa8
0c9a9c  LAB_0c9a9c: mov r8,[r9+#0x174]
0c9aa0  cmp r8,0x7dc
0c9aa4  jmpr cc_ULE,0x0c9aea
0c9aa6  jmpr cc_UC,0x0c9ad6
0c9aa8  LAB_0c9aa8: bset 0xfdba.0xc
0c9aaa  jmpr cc_UC,0x0c9aea
0c9aac  LAB_0c9aac: mov r8,r12
0c9aae  mov r12,0xd6e4
0c9ab2  mov r13,#0x199
0c9ab6  calls 0x0a4b74
0c9aba  mov r13,r4
0c9abc  mov r12,[r8]
0c9abe  calls 0x0a42e6
0c9ac2  mov [r8],r4
0c9ac4  jmpr cc_UC,0x0c9aea
0c9ac6  LAB_0c9ac6: mov r8,#0x0
0c9ac8  mov [r9+#0x170],r8
0c9acc  mov [r9+#0x174],r8
0c9ad0  movb RL1,#0x0
0c9ad2  movb [r9+#0x172],RL1
0c9ad6  LAB_0c9ad6: bclr 0xfdba.0xc
0c9ad8  jmpr cc_UC,0x0c9aea
0c9ada  LAB_0c9ada: mov r8,0xe15a
0c9ade  mov 0xe37a,r8
0c9ae2  mov r9,0xd6de
0c9ae6  mov 0xe37c,r9
0c9aea  LAB_0c9aea: mov r8,[r0+]
0c9aec  mov r9,[r0+]
0c9aee  rets
*/
