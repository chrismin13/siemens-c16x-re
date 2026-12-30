// can_tx_201_rpm_vss_ped @ 0a51a2  (332 bytes)

/* CAN1 TX 0x201 (10 ms, 8B, table 0x912D0[1]): packs RPM 0xD198, signed dRPM 0xE2C1, VSS 0xD474,
   pedal 0xE0B3 (cruise synthetic 16x16 map 0x91D12/0xFC19A when 0xFD82.4, else 0xE2D7*25/32), and
   5-sample pedal rate 0xE0B2 */

void can_tx_201_rpm_vss_ped(void)

{
  ushort uVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined1 uVar4;
  char cVar5;
  short sVar6;
  undefined2 uVar7;
  
  uVar7 = v_rpm_u16;
  bVar3 = (byte)((ushort)uVar7 >> 8) & 0x7f;
  DAT_00c938 = bVar3;
  uVar1 = v_mon_flags_fd2c;
  if ((uVar1 & 0x40) != 0) {
    DAT_00c938 = bVar3 | 0x80;
  }
  DAT_00c939 = (char)uVar7;
  cVar5 = v_rpm_accel_s8;
  sVar6 = cVar5 * 0x20 + 0x4000;
  bVar3 = (byte)((ushort)sVar6 >> 8) & 0x7f;
  DAT_00c93a = bVar3;
  uVar1 = v_mon_flags_fd2c;
  if ((uVar1 & 0x40) != 0) {
    DAT_00c93a = bVar3 | 0x80;
  }
  DAT_00c93b = (char)sVar6;
  uVar1 = DAT_00d474;
  if (uVar1 < 0x8000) {
    uVar7 = DAT_00d474;
  }
  else {
    uVar7 = 0x7fff;
  }
  DAT_00c93c = (byte)((ushort)uVar7 >> 8) & 0x7f;
  uVar1 = v_vss_tc_flags;
  if (((uVar1 & 0x10) != 0) ||
     ((uVar1 = v_mon_flags_fd5c, (uVar1 & 2) != 0 && (uVar1 = v_o2_vss_flags, (uVar1 & 0x8000) != 0)
      ))) {
    bVar3 = DAT_00c93c;
    DAT_00c93c = bVar3 | 0x80;
  }
  DAT_00c93d = (char)uVar7;
  uVar1 = v_tq_flags_b;
  if ((uVar1 & 0x10) == 0) {
    bVar3 = v_pedal_u8;
    uVar1 = (ushort)bVar3 * 0x19 >> 5;
    if (uVar1 < 200) {
      v_can_ped_pos = (char)uVar1;
    }
    else {
      v_can_ped_pos = 200;
    }
  }
  else {
    uVar4 = v_rpm_u8;
    uVar7 = v_tq_demand_raw;
    uVar4 = lib_map2d_u8_x8y16(0x5d12,uVar4,uVar7);
    v_can_ped_pos = uVar4;
  }
  uVar2 = DAT_00e0b0;
  DAT_00e0b1 = uVar2;
  uVar4 = DAT_00e0af;
  DAT_00e0b0 = uVar4;
  uVar4 = DAT_00e0ae;
  DAT_00e0af = uVar4;
  uVar4 = DAT_00e0ad;
  DAT_00e0ae = uVar4;
  uVar4 = v_can_ped_pos;
  DAT_00e0ad = uVar4;
  uVar4 = v_can_ped_pos;
  sVar6 = lib_sub_u16_sat_s16(uVar4,uVar2);
  uVar7 = lib_s16_max0(((ushort)((int)sVar6 * 0x19) >> 2 |
                       (short)((uint)((int)sVar6 * 0x19) >> 0x10) << 0xe) + 0x80);
  cVar5 = lib_u16_to_u8_sat(uVar7);
  v_can_ped_rate = cVar5;
  if (cVar5 == -1) {
    v_can_ped_rate = 0xfe;
  }
  uVar4 = v_can_ped_pos;
  DAT_00c93e = uVar4;
  uVar4 = v_can_ped_rate;
  DAT_00c93f = uVar4;
  return;
}


/* ---- disassembly ----
0a51a2  mov [-r0],r9
0a51a4  mov [-r0],r8
0a51a6  mov r8,0xd198
0a51aa  mov r4,r8
0a51ac  shr r4,#0x8
0a51ae  and r4,#0x7f
0a51b2  movb 0xc938,RL4
0a51b6  jnb 0xfd2c.0x6,0x0a51c2
0a51ba  orb RL4,#0x80
0a51be  movb 0xc938,RL4
0a51c2  LAB_0a51c2: mov r4,r8
0a51c4  movb 0xc939,RL4
0a51c8  movbs r8,0xe2c1
0a51cc  shl r8,#0x5
0a51ce  add r8,#0x4000
0a51d2  mov r4,r8
0a51d4  shr r4,#0x8
0a51d6  and r4,#0x7f
0a51da  movb 0xc93a,RL4
0a51de  jnb 0xfd2c.0x6,0x0a51ea
0a51e2  orb RL4,#0x80
0a51e6  movb 0xc93a,RL4
0a51ea  LAB_0a51ea: mov r4,r8
0a51ec  movb 0xc93b,RL4
0a51f0  mov r4,0xd474
0a51f4  cmp r4,#0x7fff
0a51f8  jmpr cc_ULE,0x0a5200
0a51fa  mov r8,#0x7fff
0a51fe  jmpr cc_UC,0x0a5204
0a5200  LAB_0a5200: mov r8,0xd474
0a5204  LAB_0a5204: mov r4,r8
0a5206  shr r4,#0x8
0a5208  and r4,#0x7f
0a520c  movb 0xc93c,RL4
0a5210  jb 0xfd8c.0x4,0x0a521c
0a5214  jnb 0xfd5c.0x1,0x0a5224
0a5218  jnb 0xfd8a.0xf,0x0a5224
0a521c  LAB_0a521c: movb RL4,#0x80
0a5220  orb 0xc93c,RL4
0a5224  LAB_0a5224: mov r4,r8
0a5226  movb 0xc93d,RL4
0a522a  jnb 0xfd82.0x4,0x0a5244
0a522e  mov r12,#0x5d12
0a5232  movbz r13,0xe2c0
0a5236  mov r14,0xd3b6
0a523a  calls 0x097a54
0a523e  movb 0xe0b3,RL4
0a5242  jmpr cc_UC,0x0a526a
0a5244  LAB_0a5244: movbz r8,0xe2d7
0a5248  mov r4,#0x19
0a524c  mulu r8,r4
0a524e  mov r8,0xfe0e
0a5252  shr r8,#0x5
0a5254  cmp r8,#0xc7
0a5258  jmpr cc_ULE,0x0a5264
0a525a  movb RL4,#0xc8
0a525e  movb 0xe0b3,RL4
0a5262  jmpr cc_UC,0x0a526a
0a5264  LAB_0a5264: mov r4,r8
0a5266  movb 0xe0b3,RL4
0a526a  LAB_0a526a: movb RL4,0xe0b0
0a526e  movb 0xe0b1,RL4
0a5272  movb RL5,0xe0af
0a5276  movb 0xe0b0,RL5
0a527a  movb RL3,0xe0ae
0a527e  movb 0xe0af,RL3
0a5282  movb RL2,0xe0ad
0a5286  movb 0xe0ae,RL2
0a528a  movb RL1,0xe0b3
0a528e  movb 0xe0ad,RL1
0a5292  movbz r12,0xe0b3
0a5296  movbz r13,RL4
0a5298  calls 0x098ffa
0a529c  mov r2,#0x19
0a52a0  mul r4,r2
0a52a2  mov r5,0xfe0c
0a52a6  mov r4,0xfe0e
0a52aa  mov r2,r5
0a52ac  shr r4,#0x2
0a52ae  ashr r5,#0x2
0a52b0  shl r2,#0xe
0a52b2  or r4,r2
0a52b4  mov r9,r4
0a52b6  mov r12,#0x80
0a52ba  add r12,r9
0a52bc  calls 0x098e8e
0a52c0  mov r12,r4
0a52c2  calls 0x098fac
0a52c6  movb 0xe0b2,RL4
0a52ca  cmpb RL4,#0xfe
0a52ce  jmpr cc_ULE,0x0a52d8
0a52d0  movb RL5,#0xfe
0a52d4  movb 0xe0b2,RL5
0a52d8  LAB_0a52d8: movb RL4,0xe0b3
0a52dc  movb 0xc93e,RL4
0a52e0  movb RL5,0xe0b2
0a52e4  movb 0xc93f,RL5
0a52e8  mov r8,[r0+]
0a52ea  mov r9,[r0+]
0a52ec  rets
*/
