// crk_rpm_seg_calc @ 0cd060  (414 bytes)

/* WARNING: Removing unreachable block (ram,0x0cd0ea) */
/* Task 0x08 (segment A): computes 1 rpm/bit 0xD198 = 11250000 / seg_period(0xF95C:0xF95A), 32
   rpm/bit 0xE2C0, 0.125 rpm/bit 0xD19A, updates cylinder ring 0xD1A0[0..3], and computes crank
   acceleration dN/dt 0xE2C1 */

void crk_rpm_seg_calc(void)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  undefined2 uVar7;
  ushort uVar8;
  short sVar9;
  ushort uVar10;
  undefined4 uVar11;
  
  DAT_00e2c3 = v_crk_seg_cyl;
  uVar10 = (ushort)v_crk_seg_cyl;
  DAT_00e2c4 = *(undefined1 *)((uint3)uVar10 + 0x90b18);
  DAT_00e2c5 = *(undefined1 *)((uint3)uVar10 + 0x90b19);
  DAT_00e2c6 = *(undefined1 *)((uint3)uVar10 + 0x90b1a);
  sVar3 = Ram00f95c;
  if (sVar3 == 0) {
    uVar10 = Ram00f95a;
    uVar5 = lib_div_u32_u16_rnd_sat(0xa950,0xab,uVar10);
    v_rpm_u16 = uVar5;
  }
  else {
    sVar9 = 0;
    if (sVar3 != 0) {
      sVar9 = LZCOUNT(sVar3);
    }
    uVar5 = Ram00f95a;
    uVar7 = Ram00f95c;
    uVar5 = lib_shr_u32_to_u16_sat(uVar5,uVar7,0x10 - sVar9);
    uVar11 = lib_shr_u32(0xa950,0xab,0x10 - sVar9);
    uVar5 = lib_div_u32_u16_rnd_sat((short)uVar11,(short)((uint)uVar11 >> 0x10),uVar5);
    v_rpm_u16 = uVar5;
    uVar10 = 0xffff;
  }
  v_crk_seg_period_sc =
       (ushort)((uint)uVar10 * 0x5555) >> 0xf | (short)((uint)uVar10 * 0x5555 >> 0x10) << 1;
  uVar5 = v_crk_seg_period_sc;
  bVar1 = DAT_00e2c3;
  (&v_crk_seg_ring)[bVar1] = uVar5;
  uVar10 = v_rpm_u16;
  if (uVar10 < 0x1fe0) {
    v_rpm_u8 = (char)(uVar10 >> 5);
  }
  else {
    v_rpm_u8 = 0xff;
  }
  uVar10 = v_rpm_u16;
  if (uVar10 < 0x1fff) {
    v_rpm_x8 = uVar10 << 3;
  }
  else {
    v_rpm_x8 = 0xffff;
  }
  uVar5 = v_rpm_u16;
  v_rpm_u16_copy = uVar5;
  uVar4 = v_rpm_accel_s8;
  DAT_00e2c2 = uVar4;
  uVar5 = v_crk_seg_period_sc;
  bVar1 = DAT_00e2c6;
  uVar5 = lib_add_sat_u16(uVar5,(&v_crk_seg_ring)[bVar1]);
  DAT_00d1a8 = uVar5;
  bVar2 = DAT_00e2c5;
  bVar1 = DAT_00e2c4;
  uVar6 = lib_add_sat_u16((&v_crk_seg_ring)[bVar2],(&v_crk_seg_ring)[bVar1]);
  DAT_00d1aa = uVar6;
  uVar10 = DAT_00d1a8;
  uVar7 = DAT_00d1aa;
  uVar5 = DAT_00d1a8;
  uVar7 = lib_sub_u16_sat_s16(uVar7,uVar5);
  uVar5 = DAT_00d1a8;
  uVar8 = lib_div_u32_u16_rnd_sat(0xe00,0x727,uVar5);
  uVar11 = lib_shr_u32((short)((uint)uVar8 * 0x7a12),(short)((uint)uVar8 * 0x7a12 >> 0x10),5);
  uVar5 = DAT_00d1aa;
  uVar5 = lib_div_u32_u16_rnd_sat((short)uVar11,(short)((uint)uVar11 >> 0x10),uVar5);
  uVar5 = lib_muldiv_u16_s16_u16_rnd_sat(uVar5,uVar7,(uVar10 >> 1) + (uVar6 >> 1));
  uVar4 = lib_clamp_s16(uVar5,0xff80,0x7f);
  v_rpm_accel_s8 = uVar4;
  return;
}


/* ---- disassembly ----
0cd060  mov [-r0],r9
0cd062  mov [-r0],r8
0cd064  mov [-r0],r7
0cd066  movb RL4,0xf566
0cd06a  movb 0xe2c3,RL4
0cd06e  movbz r9,RL4
0cd070  movb RL5,[r9+#0x4b18]
0cd074  movb 0xe2c4,RL5
0cd078  movb RL3,[r9+#0x4b19]
0cd07c  movb 0xe2c5,RL3
0cd080  movb RL2,[r9+#0x4b1a]
0cd084  movb 0xe2c6,RL2
0cd088  mov r4,0xf95c
0cd08c  cmp r4,#0x0
0cd08e  jmpr cc_EQ,0x0cd0ca
0cd090  prior r5,r4
0cd092  mov r9,#0x10
0cd096  sub r9,r5
0cd098  mov r12,0xf95a
0cd09c  mov r13,0xf95c
0cd0a0  mov r14,r9
0cd0a2  calls 0x098f72
0cd0a6  mov [-r0],r4
0cd0a8  mov r12,#0xa950
0cd0ac  mov r13,#0xab
0cd0b0  mov r14,r9
0cd0b2  calls 0x098eb8
0cd0b6  mov r12,r4
0cd0b8  mov r13,r5
0cd0ba  mov r14,[r0+]
0cd0bc  calls 0x09888e
0cd0c0  mov 0xd198,r4
0cd0c4  mov r9,0xff1e
0cd0c8  jmpr cc_UC,0x0cd0e0
0cd0ca  LAB_0cd0ca: mov r9,0xf95a
0cd0ce  mov r12,#0xa950
0cd0d2  mov r13,#0xab
0cd0d6  mov r14,r9
0cd0d8  calls 0x09888e
0cd0dc  mov 0xd198,r4
0cd0e0  LAB_0cd0e0: mov r4,r9
0cd0e2  mov r5,#0x0
0cd0e4  sub r4,#0x7ffe
0cd0e8  subc r5,#0x1
0cd0ea  jmpr cc_UGT,0x0cd10c
0cd0ec  mov r4,r9
0cd0ee  mov r2,#0x5555
0cd0f2  mulu r4,r2
0cd0f4  mov r5,0xfe0c
0cd0f8  mov r4,0xfe0e
0cd0fc  mov r2,r5
0cd0fe  shr r4,#0xf
0cd100  shr r5,#0xf
0cd102  shl r2,#0x1
0cd104  or r4,r2
0cd106  mov 0xd19e,r4
0cd10a  jmpr cc_UC,0x0cd110
0cd10c  LAB_0cd10c: mov 0xd19e,0xff1e
0cd110  LAB_0cd110: mov r4,0xd19e
0cd114  movbz r5,0xe2c3
0cd118  shl r5,#0x1
0cd11a  mov [r5+#0xd1a0],r4
0cd11e  mov r4,0xd198
0cd122  cmp r4,#0x1fe0
0cd126  jmpr cc_NC,0x0cd130
0cd128  shr r4,#0x5
0cd12a  movb 0xe2c0,RL4
0cd12e  jmpr cc_UC,0x0cd134
0cd130  LAB_0cd130: movb 0xe2c0,0xff1e
0cd134  LAB_0cd134: mov r4,0xd198
0cd138  cmp r4,#0x1fff
0cd13c  jmpr cc_NC,0x0cd146
0cd13e  shl r4,#0x3
0cd140  mov 0xd19a,r4
0cd144  jmpr cc_UC,0x0cd14a
0cd146  LAB_0cd146: mov 0xd19a,0xff1e
0cd14a  LAB_0cd14a: mov r4,0xd198
0cd14e  mov 0xd19c,r4
0cd152  movb RL4,0xe2c1
0cd156  movb 0xe2c2,RL4
0cd15a  mov r12,0xd19e
0cd15e  movbz r4,0xe2c6
0cd162  shl r4,#0x1
0cd164  mov r13,[r4+#0xd1a0]
0cd168  calls 0x09854e
0cd16c  mov 0xd1a8,r4
0cd170  movbz r5,0xe2c5
0cd174  shl r5,#0x1
0cd176  mov r12,[r5+#0xd1a0]
0cd17a  movbz r5,0xe2c4
0cd17e  shl r5,#0x1
0cd180  mov r13,[r5+#0xd1a0]
0cd184  calls 0x09854e
0cd188  mov 0xd1aa,r4
0cd18c  mov r5,0xd1a8
0cd190  shr r5,#0x1
0cd192  shr r4,#0x1
0cd194  add r5,r4
0cd196  mov r7,r5
0cd198  mov r8,#0x0
0cd19a  mov r12,0xd1aa
0cd19e  mov r13,0xd1a8
0cd1a2  calls 0x098ffa
0cd1a6  mov r9,r4
0cd1a8  mov r12,#0xe00
0cd1ac  mov r13,#0x727
0cd1b0  mov r14,0xd1a8
0cd1b4  calls 0x09888e
0cd1b8  mov r12,r4
0cd1ba  mov r4,#0x7a12
0cd1be  mulu r12,r4
0cd1c0  mov r13,0xfe0c
0cd1c4  mov r12,0xfe0e
0cd1c8  mov r14,#0x5
0cd1ca  calls 0x098eb8
0cd1ce  mov r12,r4
0cd1d0  mov r13,r5
0cd1d2  mov r14,0xd1aa
0cd1d6  calls 0x09888e
0cd1da  mov r12,r4
0cd1dc  mov r13,r9
0cd1de  mov r14,r7
0cd1e0  calls 0x098924
0cd1e4  mov r12,r4
0cd1e6  mov r13,#0xff80
0cd1ea  mov r14,#0x7f
0cd1ee  calls 0x0989e8
0cd1f2  movb 0xe2c1,RL4
0cd1f6  mov r7,[r0+]
0cd1f8  mov r8,[r0+]
0cd1fa  mov r9,[r0+]
0cd1fc  rets
*/
