// crk_rpm_seg_calc @ 0c7c20  (406 bytes)

/* segment task (via sens_cadb_filter 0d4dec): computes v_rpm 0xE15A = 5625000/T1, v_rpm32, segment
   dt 0xE15C, next-cyl indices 0xCADD..CAE0 (table 0x93552), and rpm gradient v_rpm_grad 0xCADB (~32
   rpm/s/LSB) */

void crk_rpm_seg_calc(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  undefined2 uVar5;
  short sVar6;
  uint uVar7;
  undefined4 uVar8;
  
  v_seg_cyl_cur = v_seg_cyl_isr;
  uVar2 = (ushort)v_seg_cyl_isr;
  v_seg_cyl_next1 = *(undefined1 *)((uint3)uVar2 + 0x93552);
  v_seg_cyl_next2 = *(byte *)((uint3)uVar2 + 0x93553);
  v_seg_cyl_prev = *(byte *)((uint3)uVar2 + 0x93554);
  if (DAT_00f732 - 1U == (ushort)(v_seg_time_t1 != -1) && v_seg_time_t1 == -1 ||
      (DAT_00f732 == 0 || DAT_00f732 == 1 && v_seg_time_t1 != -1)) {
    uVar7 = lib_mul_u32_u16_sat(v_seg_time_t1,DAT_00f732,0x5555);
    v_seg_dt_4us = (undefined2)(uVar7 >> 0xe);
    if ((short)((uVar7 >> 0xe) >> 0x10) == 0) goto LAB_0c7c8c;
  }
  v_seg_dt_4us = 0xffff;
LAB_0c7c8c:
  sVar6 = v_seg_time_t1;
  if (DAT_00f732 == 0) {
    v_rpm = lib_div_u32_u16_rnd_sat(0xd4a8,0x55,v_seg_time_t1);
  }
  else {
    sVar6 = 0;
    if (DAT_00f732 != 0) {
      sVar6 = LZCOUNT(DAT_00f732);
    }
    uVar3 = lib_shr_u32_to_u16_sat(v_seg_time_t1,DAT_00f732,0x10 - sVar6);
    uVar8 = lib_shr_u32(0xd4a8,0x55,0x10 - sVar6);
    v_rpm = lib_div_u32_u16_rnd_sat((short)uVar8,(short)((uint)uVar8 >> 0x10),uVar3);
    sVar6 = -1;
  }
  (&v_seg_time_ring)[v_seg_cyl_cur] = sVar6;
  if (v_rpm < 0x1fe0) {
    v_rpm32 = (undefined1)(v_rpm >> 5);
  }
  else {
    v_rpm32 = 0xff;
  }
  v_rpm_grad_prev = v_rpm_grad;
  DAT_00e166 = lib_add_sat_u16(sVar6,(&v_seg_time_ring)[v_seg_cyl_prev]);
  DAT_00e168 = lib_add_sat_u16((&v_seg_time_ring)[v_seg_cyl_prev],
                               (&v_seg_time_ring)[v_seg_cyl_next2]);
  uVar2 = DAT_00e166 >> 1;
  uVar1 = DAT_00e168 >> 1;
  uVar3 = lib_sub_u16_sat_s16(DAT_00e168,DAT_00e166);
  uVar4 = lib_div_u32_u16_rnd_sat(0x4a80,0x55d,DAT_00e166);
  uVar8 = lib_shr_u32((short)((uint)uVar4 * 0x5b8d),(short)((uint)uVar4 * 0x5b8d >> 0x10),4);
  uVar5 = lib_div_u32_u16_rnd_sat((short)uVar8,(short)((uint)uVar8 >> 0x10),DAT_00e168);
  uVar3 = lib_muldiv_u16_s16_u16_rnd_sat(uVar5,uVar3,uVar2 + uVar1);
  v_rpm_grad = lib_clamp_s16(uVar3,0xff80,0x7f);
  return;
}


/* ---- disassembly ----
0c7c20  mov [-r0],r9
0c7c22  mov [-r0],r8
0c7c24  mov [-r0],r6
0c7c26  movb RL1,0xcd43
0c7c2a  movb 0xcae0,RL1
0c7c2e  movbz r8,RL1
0c7c30  movb RL2,[r8+#0xb552]
0c7c34  movb 0xcadd,RL2
0c7c38  movb RL3,[r8+#0xb553]
0c7c3c  movb 0xcade,RL3
0c7c40  movb RL4,[r8+#0xb554]
0c7c44  movb 0xcadf,RL4
0c7c48  mov r8,0xf730
0c7c4c  mov r12,0xf732
0c7c50  sub r8,#0xffff
0c7c54  subc r12,#0x1
0c7c56  jmpr cc_UGT,0x0c7c82
0c7c58  mov r12,0xf730
0c7c5c  mov r13,0xf732
0c7c60  mov r14,#0x5555
0c7c64  calls 0x0a4b96
0c7c68  mov r9,r4
0c7c6a  mov r6,r5
0c7c6c  mov r8,r6
0c7c6e  shr r9,#0xe
0c7c70  shr r6,#0xe
0c7c72  shl r8,#0x2
0c7c74  or r9,r8
0c7c76  mov r12,r9
0c7c78  mov r12,r6
0c7c7a  mov r13,0xff1c
0c7c7e  mov r8,r12
0c7c80  jmpr cc_EQ,0x0c7c88
0c7c82  LAB_0c7c82: mov 0xe15c,0xff1e
0c7c86  jmpr cc_UC,0x0c7c8c
0c7c88  LAB_0c7c88: mov 0xe15c,r9
0c7c8c  LAB_0c7c8c: mov r8,0xf732
0c7c90  cmp r8,#0x0
0c7c92  jmpr cc_EQ,0x0c7cd2
0c7c94  mov r6,0xf732
0c7c98  prior r9,r6
0c7c9a  mov r8,#0x10
0c7c9e  sub r8,r9
0c7ca0  mov r12,0xf730
0c7ca4  mov r13,0xf732
0c7ca8  mov r14,r8
0c7caa  calls 0x0a4cd2
0c7cae  mov r9,r4
0c7cb0  mov r12,#0xd4a8
0c7cb4  mov r13,#0x55
0c7cb8  mov r14,r8
0c7cba  calls 0x0a4cf8
0c7cbe  mov r12,r4
0c7cc0  mov r13,r5
0c7cc2  mov r14,r9
0c7cc4  calls 0x0a4528
0c7cc8  mov 0xe15a,r4
0c7ccc  mov r8,0xff1e
0c7cd0  jmpr cc_UC,0x0c7ce8
0c7cd2  LAB_0c7cd2: mov r8,0xf730
0c7cd6  mov r12,#0xd4a8
0c7cda  mov r13,#0x55
0c7cde  mov r14,r8
0c7ce0  calls 0x0a4528
0c7ce4  mov 0xe15a,r4
0c7ce8  LAB_0c7ce8: movbz r9,0xcae0
0c7cec  shl r9,#0x1
0c7cee  mov [r9+#0xe15e],r8
0c7cf2  mov r9,0xe15a
0c7cf6  cmp r9,#0x1fe0
0c7cfa  jmpr cc_NC,0x0c7d06
0c7cfc  shr r9,#0x5
0c7cfe  mov r6,r9
0c7d00  movb 0xcada,RL6
0c7d04  jmpr cc_UC,0x0c7d0a
0c7d06  LAB_0c7d06: movb 0xcada,0xff1e
0c7d0a  LAB_0c7d0a: movb RL6,0xcadb
0c7d0e  movb 0xcadc,RL6
0c7d12  mov r12,r8
0c7d14  movbz r8,0xcadf
0c7d18  shl r8,#0x1
0c7d1a  mov r13,[r8+#0xe15e]
0c7d1e  calls 0x0a42e6
0c7d22  mov 0xe166,r4
0c7d26  movbz r8,0xcadf
0c7d2a  shl r8,#0x1
0c7d2c  mov r12,[r8+#0xe15e]
0c7d30  movbz r8,0xcade
0c7d34  shl r8,#0x1
0c7d36  mov r13,[r8+#0xe15e]
0c7d3a  calls 0x0a42e6
0c7d3e  mov 0xe168,r4
0c7d42  mov r8,0xe166
0c7d46  shr r8,#0x1
0c7d48  shr r4,#0x1
0c7d4a  add r8,r4
0c7d4c  mov r9,r8
0c7d4e  mov r6,#0x0
0c7d50  mov r12,0xe168
0c7d54  mov r13,0xe166
0c7d58  calls 0x0a4e66
0c7d5c  mov r12,r4
0c7d5e  mov r8,r12
0c7d60  mov r12,#0x4a80
0c7d64  mov r13,#0x55d
0c7d68  mov r14,0xe166
0c7d6c  calls 0x0a4528
0c7d70  mov r12,r4
0c7d72  mov r14,#0x5b8d
0c7d76  mulu r12,r14
0c7d78  mov r13,0xfe0c
0c7d7c  mov r12,0xfe0e
0c7d80  mov r14,#0x4
0c7d82  calls 0x0a4cf8
0c7d86  mov r12,r4
0c7d88  mov r13,r5
0c7d8a  mov r14,0xe168
0c7d8e  calls 0x0a4528
0c7d92  mov r12,r4
0c7d94  mov r13,r8
0c7d96  mov r14,r9
0c7d98  calls 0x0a45be
0c7d9c  mov r12,r4
0c7d9e  mov r13,#0xff80
0c7da2  mov r14,#0x7f
0c7da6  calls 0x0a4756
0c7daa  movb 0xcadb,RL4
0c7dae  mov r6,[r0+]
0c7db0  mov r8,[r0+]
0c7db2  mov r9,[r0+]
0c7db4  rets
*/
