// mon_perm_tq @ 0970d2  (694 bytes)

/* WARNING: Removing unreachable block (ram,0x0972f8) */
/* slot 3 (40 ms, flow 0xE3C7): blends L2 standstill 0x93FDC & moving 0x93FE8 pedal maps via 0xE37D
   (vss 0xE2B4 vs 0xF3F5F/60, steps 0xF3F31/30); demand 0xE37E=max(ped, cruise 0xE0F2); perm=max(ext
   0xD188, min+(max-min)*demand/128+idleP 0xD428-loss 0xD440)>>6; rises at once, falls after 0xF3F4A
   (7)+1=8 passes (320 ms) via 2-tap IIR 0xF3F32/34/36 (tau=1.31 s) -> 0xD46A (S75 0a8634) */

void mon_perm_tq(void)

{
  short sVar1;
  ushort uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  byte bVar5;
  char cVar6;
  char cVar7;
  byte bVar8;
  ushort uVar9;
  ushort uVar10;
  short sVar11;
  undefined2 uVar12;
  undefined2 uVar13;
  byte bVar14;
  int iVar15;
  int iVar16;
  ushort local_a;
  
  cVar6 = v_mon_flow_slot3;
  v_mon_flow_slot3 = cVar6 + '\a';
  uVar9 = v_mon_perm_tq;
  uVar10 = v_mon_perm_tq_cpl;
  if (uVar9 != ~uVar10) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  bVar8 = v_mon_perm_tq_prev;
  bVar14 = v_mon_perm_tq_prev_cpl;
  if (bVar8 != (byte)~bVar14) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  bVar8 = v_mon_perm_hold_cnt;
  bVar14 = v_mon_perm_hold_cnt_cpl;
  if (bVar8 != (byte)~bVar14) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  bVar8 = v_mon_ped_blend;
  bVar14 = v_mon_ped_blend_cpl;
  if (bVar8 != (byte)~bVar14) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  uVar9 = v_mon_enable_flags;
  if ((uVar9 & 0x8000) != 0) {
    uVar3 = v_mon_rpm;
    uVar4 = v_mon_pedal;
    uVar9 = lib_map2d_u8_x8y8(0x7fe8,uVar3,uVar4);
    uVar3 = v_mon_rpm;
    uVar4 = v_mon_pedal;
    uVar10 = lib_map2d_u8_x8y8(0x7fdc,uVar3,uVar4);
    bVar8 = v_mon_ped_blend;
    bVar14 = v_mon_ped_blend;
    bVar5 = v_mon_ped_blend_cpl;
    if (bVar14 != (byte)~bVar5) {
      uVar2 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar2 | 0x80;
      uVar2 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar2 & 0xbfff;
    }
    bVar14 = v_mon_vss_copy;
    if (c_mon_ped_blend_vss_hi < bVar14) {
      bVar8 = lib_add_sat_u8(bVar8,c_mon_ped_blend_up_step);
    }
    bVar14 = v_mon_vss_copy;
    if (bVar14 < c_mon_ped_blend_vss_lo) {
      bVar8 = lib_sub_sat_u8(bVar8,c_mon_ped_blend_dn_step);
    }
    sVar11 = lib_mul_s16_u8_shr8((uVar9 & 0xff) - (uVar10 & 0xff),bVar8);
    uVar9 = lib_clamp_s16(sVar11 + (uVar10 & 0xff),0,0xff);
    local_a._0_1_ = (byte)uVar9;
    bVar14 = v_mon_cruise_req;
    if (uVar9 <= bVar14) {
      local_a._0_1_ = v_mon_cruise_req;
    }
    v_mon_demand = (byte)local_a;
    uVar12 = v_mon_tq_max;
    uVar13 = v_mon_tq_min;
    uVar12 = lib_sub_sat_s16(uVar12,uVar13);
    uVar13 = lib_mul_s16_u8_shr7_sat(uVar12,(byte)local_a);
    uVar12 = v_mon_tq_min;
    uVar13 = lib_add_sat_s16(uVar13,uVar12);
    uVar12 = v_mon_idle_p_tq;
    uVar13 = lib_add_sat_s16(uVar13,uVar12);
    uVar12 = v_mon_loss_tq;
    local_a = lib_sub_sat_s16(uVar13,uVar12);
    sVar11 = v_mon_ext_tq_inc;
    sVar1 = v_mon_ext_tq_inc;
    if ((short)(local_a - sVar1) < 0 != SBORROW2(local_a,sVar11)) {
      local_a = v_mon_ext_tq_inc;
    }
    if ((short)local_a < 1) {
      local_a = 0;
    }
    else if ((short)local_a < 0x3fc0) {
      local_a = local_a >> 6;
    }
    else {
      local_a = 0xff;
    }
    uVar9 = v_mon_perm_tq;
    uVar10 = v_mon_perm_tq;
    uVar2 = v_mon_perm_tq_cpl;
    if (uVar10 != ~uVar2) {
      uVar10 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar10 | 0x80;
      uVar10 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar10 & 0xbfff;
    }
    if (local_a * 0x100 < uVar9) {
      cVar6 = v_mon_perm_hold_cnt;
      bVar14 = v_mon_perm_hold_cnt;
      bVar5 = v_mon_perm_hold_cnt_cpl;
      if (bVar14 != (byte)~bVar5) {
        uVar10 = v_mon_wdm_flags;
        v_mon_wdm_flags = uVar10 | 0x80;
        uVar10 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar10 & 0xbfff;
      }
      if (cVar6 == '\0') {
        bVar14 = v_mon_perm_tq_prev;
        bVar5 = v_mon_perm_tq_prev_cpl;
        if (bVar14 != (byte)~bVar5) {
          uVar9 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar9 | 0x80;
          uVar9 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar9 & 0xbfff;
        }
        iVar15 = lib_rt_mul_32x32();
        iVar16 = lib_rt_mul_32x32((short)iVar15,(short)((uint)iVar15 >> 0x10));
        iVar15 = lib_rt_mul_32x32((short)(iVar15 + iVar16),(short)((uint)(iVar15 + iVar16) >> 0x10))
        ;
        iVar15 = lib_sub_sat_s32((short)(iVar15 >> 8),(short)((uint)(iVar15 >> 8) >> 0x10));
        iVar15 = iVar15 >> 6;
        uVar9 = (ushort)iVar15;
        if (iVar15 < 1) {
          uVar9 = 0;
        }
        else if ((-1 < iVar15) && ((0xffff < iVar15 || (uVar9 == 0xffff)))) {
          uVar9 = 0xffff;
        }
        bVar14 = 0;
      }
      else {
        bVar14 = cVar6 - 1;
      }
    }
    else {
      uVar9 = local_a << 8;
      bVar14 = c_mon_perm_hold_cnt;
    }
    v_mon_perm_tq = uVar9;
    v_mon_perm_tq_cpl = ~uVar9;
    uVar10 = v_mon_perm_tq;
    if (uVar9 != uVar10) {
      uVar9 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar9 | 0x80;
      uVar9 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar9 & 0xbfff;
    }
    v_mon_perm_tq_prev = (byte)local_a;
    v_mon_perm_tq_prev_cpl = ~(byte)local_a;
    bVar5 = v_mon_perm_tq_prev;
    if ((byte)local_a != bVar5) {
      uVar9 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar9 | 0x80;
      uVar9 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar9 & 0xbfff;
    }
    v_mon_perm_hold_cnt = bVar14;
    v_mon_perm_hold_cnt_cpl = ~bVar14;
    bVar5 = v_mon_perm_hold_cnt;
    if (bVar14 != bVar5) {
      uVar9 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar9 | 0x80;
      uVar9 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar9 & 0xbfff;
    }
    v_mon_ped_blend = bVar8;
    v_mon_ped_blend_cpl = ~bVar8;
    bVar14 = v_mon_ped_blend;
    if (bVar8 != bVar14) {
      uVar9 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar9 | 0x80;
      uVar9 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar9 & 0xbfff;
    }
  }
  cVar6 = v_mon_flow_slot3;
  cVar7 = v_mon_flow_slot3;
  v_mon_flow_slot3 = cVar7 + cVar6;
  return;
}


/* ---- disassembly ----
0970d2  mov [-r0],r9
0970d4  mov [-r0],r8
0970d6  mov [-r0],r7
0970d8  mov [-r0],r6
0970da  sub r0,#0x2
0970dc  movb RL4,#0x7
0970de  addb 0xe3c7,RL4
0970e2  mov r4,0xd46a
0970e6  mov r5,0xd46c
0970ea  cpl r5
0970ec  cmp r4,r5
0970ee  jmpr cc_EQ,0x0970f4
0970f0  bset 0xfd9a.0x7
0970f2  bclr 0xfdf0.0xe
0970f4  LAB_0970f4: movb RL4,0xe37b
0970f8  movb RL5,0xe380
0970fc  cplb RL5
0970fe  cmpb RL4,RL5
097100  jmpr cc_EQ,0x097106
097102  bset 0xfd9a.0x7
097104  bclr 0xfdf0.0xe
097106  LAB_097106: movb RL4,0xe37c
09710a  movb RL5,0xe37f
09710e  cplb RL5
097110  cmpb RL4,RL5
097112  jmpr cc_EQ,0x097118
097114  bset 0xfd9a.0x7
097116  bclr 0xfdf0.0xe
097118  LAB_097118: movb RL4,0xe37d
09711c  movb RL5,0xe381
097120  cplb RL5
097122  cmpb RL4,RL5
097124  jmpr cc_EQ,0x09712a
097126  bset 0xfd9a.0x7
097128  bclr 0xfdf0.0xe
09712a  LAB_09712a: jb 0xfd58.0xf,0x097132
09712e  jmpa cc_UC,0x097374
097132  LAB_097132: mov r12,#0x7fe8
097136  movbz r13,0xe2ce
09713a  movbz r14,0xe2e1
09713e  calls 0x0978a6
097142  movbz r4,RL4
097144  mov [r0],r4
097146  mov r12,#0x7fdc
09714a  movbz r13,0xe2ce
09714e  movbz r14,0xe2e1
097152  calls 0x0978a6
097156  movbz r7,RL4
097158  movb RL6,0xe37d
09715c  movb RL4,0xe37d
097160  movb RL5,0xe381
097164  cplb RL5
097166  cmpb RL4,RL5
097168  jmpr cc_EQ,0x09716e
09716a  bset 0xfd9a.0x7
09716c  bclr 0xfdf0.0xe
09716e  LAB_09716e: movb RL4,0xe2b4
097172  cmpb RL4,0x3f5f
097176  jmpr cc_ULE,0x097184
097178  movbz r12,RL6
09717a  movbz r13,0x3f31
09717e  calls 0x09853e
097182  movb RL6,RL4
097184  LAB_097184: movb RL4,0xe2b4
097188  cmpb RL4,0x3f60
09718c  jmpr cc_NC,0x09719a
09718e  movbz r12,RL6
097190  movbz r13,0x3f30
097194  calls 0x099064
097198  movb RL6,RL4
09719a  LAB_09719a: mov r12,[r0]
09719c  sub r12,r7
09719e  movbz r13,RL6
0971a0  calls 0x098e22
0971a4  mov r12,r4
0971a6  add r12,r7
0971a8  mov r13,#0x0
0971aa  mov r14,#0xff
0971ae  calls 0x0989e8
0971b2  mov [r0],r4
0971b4  movbz r5,0xe0f2
0971b8  cmp r4,r5
0971ba  jmpr cc_ULE,0x0971c0
0971bc  jmpr cc_UC,0x0971be
0971be  LAB_0971be: jmpr cc_UC,0x0971c6
0971c0  LAB_0971c0: movbz r4,0xe0f2
0971c4  mov [r0],r4
0971c6  LAB_0971c6: movb RL4,[r0]
0971c8  movb 0xe37e,RL4
0971cc  mov r12,0xd444
0971d0  mov r13,0xd44c
0971d4  calls 0x09904a
0971d8  mov r12,r4
0971da  movb RL4,[r0]
0971dc  movbz r13,RL4
0971de  calls 0x098ab8
0971e2  mov r12,r4
0971e4  mov r13,0xd44c
0971e8  calls 0x0984b2
0971ec  mov r7,r4
0971ee  mov r12,r7
0971f0  mov r13,0xd428
0971f4  calls 0x0984b2
0971f8  mov r12,r4
0971fa  mov r13,0xd440
0971fe  calls 0x09904a
097202  mov [r0],r4
097204  cmp r4,0xd188
097208  jmpr cc_SGE,0x097210
09720a  mov r5,0xd188
09720e  mov [r0],r5
097210  LAB_097210: mov r1,[r0]
097212  cmp r1,#0x0
097214  jmpr cc_SLE,0x09722a
097216  cmp r1,#0x3fc0
09721a  jmpr cc_SGE,0x097222
09721c  shr r1,#0x6
09721e  mov [r0],r1
097220  jmpr cc_UC,0x09722e
097222  LAB_097222: mov r4,#0xff
097226  mov [r0],r4
097228  jmpr cc_UC,0x09722e
09722a  LAB_09722a: mov r4,#0x0
09722c  mov [r0],r4
09722e  LAB_09722e: mov r8,0xd46a
097232  mov r9,#0x0
097234  mov r4,0xd46a
097238  mov r5,0xd46c
09723c  cpl r5
09723e  cmp r4,r5
097240  jmpr cc_EQ,0x097246
097242  bset 0xfd9a.0x7
097244  bclr 0xfdf0.0xe
097246  LAB_097246: mov r4,[r0]
097248  shl r4,#0x8
09724a  mov r5,r8
09724c  cmp r4,r5
09724e  jmpr cc_C,0x097264
097250  mov r8,[r0]
097252  mov r9,#0x0
097254  mov r4,r8
097256  shl r8,#0x8
097258  shl r9,#0x8
09725a  shr r4,#0x8
09725c  or r9,r4
09725e  movbz r7,0x3f4a
097262  jmpr cc_UC,0x097316
097264  LAB_097264: movbz r7,0xe37c
097268  movb RL4,0xe37c
09726c  movb RL5,0xe37f
097270  cplb RL5
097272  cmpb RL4,RL5
097274  jmpr cc_EQ,0x09727a
097276  bset 0xfd9a.0x7
097278  bclr 0xfdf0.0xe
09727a  LAB_09727a: mov r4,r7
09727c  cmpb RL4,#0x0
09727e  jmpr cc_ULE,0x097284
097280  sub r7,#0x1
097282  jmpr cc_UC,0x097316
097284  LAB_097284: movbz r7,0xe37b
097288  movb RL4,0xe37b
09728c  movb RL5,0xe380
097290  cplb RL5
097292  cmpb RL4,RL5
097294  jmpr cc_EQ,0x09729a
097296  bset 0xfd9a.0x7
097298  bclr 0xfdf0.0xe
09729a  LAB_09729a: mov r4,0x3f32
09729e  mov r5,r4
0972a0  ashr r5,#0xf
0972a2  mov r10,[r0]
0972a4  mov r11,#0x0
0972a6  calls 0x0df5ea
0972aa  mov r12,r4
0972ac  mov r13,r5
0972ae  mov r4,0x3f34
0972b2  mov r5,r4
0972b4  ashr r5,#0xf
0972b6  mov r10,r7
0972b8  mov r11,#0x0
0972ba  calls 0x0df5ea
0972be  add r12,r4
0972c0  addc r13,r5
0972c2  mov r4,0x3f36
0972c6  mov r5,r4
0972c8  ashr r5,#0xf
0972ca  mov r10,r8
0972cc  mov r11,r9
0972ce  calls 0x0df5ea
0972d2  mov r14,r4
0972d4  mov r15,r5
0972d6  mov r4,r15
0972d8  shr r14,#0x8
0972da  ashr r15,#0x8
0972dc  shl r4,#0x8
0972de  or r14,r4
0972e0  calls 0x0990ec
0972e4  mov r2,r5
0972e6  shr r4,#0x6
0972e8  ashr r5,#0x6
0972ea  shl r2,#0xa
0972ec  or r4,r2
0972ee  mov r8,r4
0972f0  mov r9,r5
0972f2  cmp r9,#0x0
0972f4  jmpr cc_SLT,0x097310
0972f6  jmpr cc_SGT,0x0972fc
0972f8  cmp r8,#0x0
0972fa  jmpr cc_ULE,0x097310
0972fc  LAB_0972fc: cmp r9,#0x0
0972fe  jmpr cc_SLT,0x097314
097300  jmpr cc_SGT,0x097308
097302  cmp r8,#0xffff
097306  jmpr cc_C,0x097314
097308  LAB_097308: mov r8,#0xffff
09730c  mov r9,#0x0
09730e  jmpr cc_UC,0x097314
097310  LAB_097310: mov r8,#0x0
097312  mov r9,#0x0
097314  LAB_097314: mov r7,#0x0
097316  LAB_097316: mov r1,r8
097318  mov 0xd46a,r1
09731c  mov r4,r8
09731e  cpl r4
097320  mov 0xd46c,r4
097324  cmp r1,0xd46a
097328  jmpr cc_EQ,0x09732e
09732a  bset 0xfd9a.0x7
09732c  bclr 0xfdf0.0xe
09732e  LAB_09732e: movb RL1,[r0]
097330  movb 0xe37b,RL1
097334  movb RL4,[r0]
097336  cplb RL4
097338  movb 0xe380,RL4
09733c  cmpb RL1,0xe37b
097340  jmpr cc_EQ,0x097346
097342  bset 0xfd9a.0x7
097344  bclr 0xfdf0.0xe
097346  LAB_097346: mov r1,r7
097348  movb 0xe37c,RL1
09734c  mov r4,r7
09734e  cplb RL4
097350  movb 0xe37f,RL4
097354  cmpb RL1,0xe37c
097358  jmpr cc_EQ,0x09735e
09735a  bset 0xfd9a.0x7
09735c  bclr 0xfdf0.0xe
09735e  LAB_09735e: movb 0xe37d,RL6
097362  movb RL4,RL6
097364  cplb RL4
097366  movb 0xe381,RL4
09736a  cmpb RL6,0xe37d
09736e  jmpr cc_EQ,0x097374
097370  bset 0xfd9a.0x7
097372  bclr 0xfdf0.0xe
097374  LAB_097374: movb RL4,0xe3c7
097378  addb 0xe3c7,RL4
09737c  add r0,#0x2
09737e  mov r6,[r0+]
097380  mov r7,[r0+]
097382  mov r8,[r0+]
097384  mov r9,[r0+]
097386  rets
*/
