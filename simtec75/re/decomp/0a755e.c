// mon_tq_actual @ 0a755e  (532 bytes)

/* WARNING: Removing unreachable block (ram,0x0a771c) */
/* WARNING: Removing unreachable block (ram,0x0a768e) */
/* WARNING: Removing unreachable block (ram,0x0a7706) */
/* WARNING: Removing unreachable block (ram,0x0a775c) */
/* slot 3 (40 ms): actual torque 0xCB6D = m_mon_tq_from_load(0x909DA) * ign_eff 0xCB72
   (m_mon_ign_eff_a/b blended by load 0x90A02 and warmup min(0xE138/10, 0xE73A) vs 0x73A5E=200) *
   cyl_factor 0xCB6E (128 = 4 cyl) */

void mon_tq_actual(void)

{
  bool bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined2 uVar5;
  short sVar6;
  byte bVar7;
  char cVar8;
  ushort uVar9;
  ushort uVar10;
  
  v_mon_flow_cnt3 = v_mon_flow_cnt3 + '\x05';
  if (v_mon_tq_actual != (byte)~DAT_00cb6f) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_cyl_factor != (byte)~DAT_00cb71) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_mon_enable & 0x40) != 0) {
    uVar2 = lib_map2d_u8_x8y8(0x89e6,v_mon_rpm,v_mon_load_main);
    v_mon_ign_opt = lib_add_u8_s8_sat_u8(uVar2,(short)v_mon_ign_corr);
    uVar9 = 0;
    uVar10 = 0;
    do {
      uVar9 = uVar9 + (byte)(&v_mon_ign_cyl)[uVar10];
      bVar1 = (short)uVar10 < 3;
      uVar10 = uVar10 + 1;
    } while (bVar1);
    bVar4 = (byte)(uVar9 >> 2);
    if (v_mon_ign_opt < bVar4) {
      cVar8 = '\0';
    }
    else {
      cVar8 = v_mon_ign_opt - bVar4;
    }
    v_mon_ign_loss = cVar8;
    uVar5 = lib_div_u32_u16_rnd_sat(DAT_00e138,0,10);
    uVar9 = lib_min_u16(v_segs_since_start,uVar5);
    if (c_mon_ign_eff_warm_cnt < uVar9) {
      sVar6 = lib_map1d_u8_x8(0x8a02,v_mon_load_main);
      uVar2 = lib_map1d_u8_x8(0x89fa,cVar8);
      uVar3 = lib_map1d_u8_x8(0x89f2,cVar8);
      uVar5 = lib_lerp_u16(uVar3,uVar2,sVar6 << 8);
      bVar4 = lib_u16_to_u8_sat(uVar5);
    }
    else {
      uVar2 = lib_div_shl8_sat_u8(uVar9,c_mon_ign_eff_warm_cnt);
      sVar6 = lib_map1d_u8_x8(0x8a02,v_mon_load_main);
      uVar5 = lib_mul_u16_u8_shr8(sVar6 << 8,uVar2);
      uVar2 = lib_map1d_u8_x8(0x89fa,cVar8);
      uVar3 = lib_map1d_u8_x8(0x89f2,cVar8);
      uVar5 = lib_lerp_u16(uVar3,uVar2,uVar5);
      bVar4 = lib_u16_to_u8_sat(uVar5);
    }
    DAT_00cb70 = ~bVar4;
    if (v_mon_rpm < 2) {
      bVar7 = 0;
    }
    else {
      cVar8 = '\0';
      for (uVar9 = v_inj_evt_flags & 0xf; uVar9 != 0; uVar9 = uVar9 >> 1) {
        if ((uVar9 & 1) != 0) {
          cVar8 = cVar8 + '\x01';
        }
      }
      DAT_00cb74 = cVar8 << 5;
      uVar10 = 4;
      for (uVar9 = (v_inj_disable_mask | v_inj_skip_req) & 0xf; uVar9 != 0; uVar9 = uVar9 >> 1) {
        if (((uVar9 & 1) != 0) && (0 < (short)uVar10)) {
          uVar10 = uVar10 - 1;
        }
      }
      DAT_00cb75 = (byte)((uVar10 & 0x1ff) << 5);
      bVar7 = DAT_00cb75;
      if (DAT_00cb75 <= DAT_00cb74) {
        bVar7 = DAT_00cb74;
      }
    }
    DAT_00cb71 = ~bVar7;
    v_mon_cyl_factor = bVar7;
    v_mon_ign_eff = bVar4;
    v_mon_tq_from_load = lib_map2d_u8_x8y8(0x89da,v_mon_rpm,v_mon_load_main);
    uVar2 = lib_mul_u8_shr7_sat(v_mon_tq_from_load,bVar4);
    v_mon_tq_actual = lib_mul_u8_shr7_sat(uVar2,bVar7);
    DAT_00cb6f = ~v_mon_tq_actual;
  }
  v_mon_flow_cnt3 = v_mon_flow_cnt3 << 1;
  return;
}


/* ---- disassembly ----
0a755e  mov [-r0],r8
0a7560  mov [-r0],r7
0a7562  mov [-r0],r6
0a7564  movb RL1,#0x5
0a7566  addb 0xcf08,RL1
0a756a  movb RL2,0xcb6d
0a756e  movb RL3,0xcb6f
0a7572  cplb RL3
0a7574  cmpb RL2,RL3
0a7576  jmpr cc_EQ,0x0a757c
0a7578  bset 0xfd94.0x7
0a757a  bclr 0xfdfe.0xb
0a757c  LAB_0a757c: movb RL6,0xcb6e
0a7580  movb RL7,0xcb71
0a7584  cplb RL7
0a7586  cmpb RL6,RL7
0a7588  jmpr cc_EQ,0x0a758e
0a758a  bset 0xfd94.0x7
0a758c  bclr 0xfdfe.0xb
0a758e  LAB_0a758e: jb 0xfd5c.0x6,0x0a7596
0a7592  jmpa cc_UC,0x0a7760
0a7596  LAB_0a7596: mov r12,#0x89e6
0a759a  movbz r13,0xc1e6
0a759e  movbz r14,0xc1c2
0a75a2  calls 0x0a36bc
0a75a6  movbz r12,RL4
0a75a8  movbs r13,0xcac1
0a75ac  calls 0x0a42b0
0a75b0  movb RL7,RL4
0a75b2  movb 0xcb76,RL7
0a75b6  mov r8,#0x0
0a75b8  mov r12,#0x0
0a75ba  LAB_0a75ba: movb RL6,[r12+#0xcabd]
0a75be  movbz r6,RL6
0a75c0  add r8,r6
0a75c2  cmpi1 r12,#0x3
0a75c4  jmpr cc_SLT,0x0a75ba
0a75c6  shr r8,#0x2
0a75c8  mov r6,r8
0a75ca  cmpb RL6,RL7
0a75cc  jmpr cc_ULE,0x0a75d2
0a75ce  movb RL7,#0x0
0a75d0  jmpr cc_UC,0x0a75d4
0a75d2  LAB_0a75d2: subb RL7,RL6
0a75d4  LAB_0a75d4: movb 0xcb77,RL7
0a75d8  mov r12,0xe138
0a75dc  mov r13,#0x0
0a75de  mov r14,#0xa
0a75e0  calls 0x0a4528
0a75e4  mov r13,r4
0a75e6  mov r12,0xe73a
0a75ea  calls 0x0a4824
0a75ee  mov r8,r4
0a75f0  cmp r8,0x3a5e
0a75f4  jmpr cc_UGT,0x0a7644
0a75f6  mov r12,r8
0a75f8  mov r13,0x3a5e
0a75fc  calls 0x0a44e6
0a7600  movbz r8,RL4
0a7602  mov r12,#0x8a02
0a7606  movbz r13,0xc1c2
0a760a  calls 0x0a349a
0a760e  movbz r12,RL4
0a7610  shl r12,#0x8
0a7612  mov r13,r8
0a7614  calls 0x0a4b1a
0a7618  mov r8,r4
0a761a  mov r12,#0x89fa
0a761e  movbz r13,RL7
0a7620  calls 0x0a349a
0a7624  movbz r6,RL4
0a7626  mov r12,#0x89f2
0a762a  movbz r13,RL7
0a762c  calls 0x0a349a
0a7630  movbz r12,RL4
0a7632  mov r13,r6
0a7634  mov r14,r8
0a7636  calls 0x0a438a
0a763a  mov r12,r4
0a763c  calls 0x0a4c94
0a7640  movb RL7,RL4
0a7642  jmpr cc_UC,0x0a767c
0a7644  LAB_0a7644: mov r12,#0x8a02
0a7648  movbz r13,0xc1c2
0a764c  calls 0x0a349a
0a7650  movbz r8,RL4
0a7652  shl r8,#0x8
0a7654  mov r12,#0x89fa
0a7658  movbz r13,RL7
0a765a  calls 0x0a349a
0a765e  movbz r6,RL4
0a7660  mov r12,#0x89f2
0a7664  movbz r13,RL7
0a7666  calls 0x0a349a
0a766a  movbz r12,RL4
0a766c  mov r13,r6
0a766e  mov r14,r8
0a7670  calls 0x0a438a
0a7674  mov r12,r4
0a7676  calls 0x0a4c94
0a767a  movb RL7,RL4
0a767c  LAB_0a767c: movb 0xcb72,RL7
0a7680  movb RL6,RL7
0a7682  cplb RL6
0a7684  movb 0xcb70,RL6
0a7688  cmpb RL7,0xcb72
0a768c  jmpr cc_EQ,0x0a7692
0a768e  bset 0xfd94.0x7
0a7690  bclr 0xfdfe.0xb
0a7692  LAB_0a7692: movb RL6,0xc1e6
0a7696  cmpb RL6,#0x1
0a7698  jmpr cc_ULE,0x0a76f2
0a769a  movb RL6,#0x0
0a769c  mov r8,0xfdde
0a76a0  and r8,#0xf
0a76a4  jmpr cc_EQ,0x0a76b0
0a76a6  LAB_0a76a6: jnb r8.0x0,0x0a76ac
0a76aa  addb RL6,#0x1
0a76ac  LAB_0a76ac: shr r8,#0x1
0a76ae  jmpr cc_NE,0x0a76a6
0a76b0  LAB_0a76b0: movbz r8,RL6
0a76b2  shl r8,#0x7
0a76b4  shr r8,#0x2
0a76b6  mov r7,r8
0a76b8  movb RL6,RL7
0a76ba  movb 0xcb74,RL6
0a76be  mov r12,#0x4
0a76c0  movbz r8,0xcd26
0a76c4  or r8,0xf6c2
0a76c8  and r8,#0xf
0a76cc  jmpr cc_EQ,0x0a76dc
0a76ce  LAB_0a76ce: jnb r8.0x0,0x0a76d8
0a76d2  cmp r12,#0x0
0a76d4  jmpr cc_SLE,0x0a76d8
0a76d6  sub r12,#0x1
0a76d8  LAB_0a76d8: shr r8,#0x1
0a76da  jmpr cc_NE,0x0a76ce
0a76dc  LAB_0a76dc: mov r8,r12
0a76de  shl r8,#0x7
0a76e0  shr r8,#0x2
0a76e2  mov r1,r8
0a76e4  movb RL7,RL1
0a76e6  movb 0xcb75,RL7
0a76ea  cmpb RL7,RL6
0a76ec  jmpr cc_ULE,0x0a76f4
0a76ee  movb RL6,RL7
0a76f0  jmpr cc_UC,0x0a76f4
0a76f2  LAB_0a76f2: movb RL6,#0x0
0a76f4  LAB_0a76f4: movb 0xcb6e,RL6
0a76f8  movb RL7,RL6
0a76fa  cplb RL7
0a76fc  movb 0xcb71,RL7
0a7700  cmpb RL6,0xcb6e
0a7704  jmpr cc_EQ,0x0a770a
0a7706  bset 0xfd94.0x7
0a7708  bclr 0xfdfe.0xb
0a770a  LAB_0a770a: movb RL7,0xcb72
0a770e  movb RL1,0xcb72
0a7712  movb RL2,0xcb70
0a7716  cplb RL2
0a7718  cmpb RL1,RL2
0a771a  jmpr cc_EQ,0x0a7720
0a771c  bset 0xfd94.0x7
0a771e  bclr 0xfdfe.0xb
0a7720  LAB_0a7720: mov r12,#0x89da
0a7724  movbz r13,0xc1e6
0a7728  movbz r14,0xc1c2
0a772c  calls 0x0a36bc
0a7730  movbz r8,RL4
0a7732  mov r1,r8
0a7734  movb 0xcb73,RL1
0a7738  mov r12,r8
0a773a  movbz r13,RL7
0a773c  calls 0x0a4ae0
0a7740  movbz r12,RL4
0a7742  movbz r13,RL6
0a7744  calls 0x0a4ae0
0a7748  movb RL7,RL4
0a774a  movb 0xcb6d,RL7
0a774e  movb RL6,RL7
0a7750  cplb RL6
0a7752  movb 0xcb6f,RL6
0a7756  cmpb RL7,0xcb6d
0a775a  jmpr cc_EQ,0x0a7760
0a775c  bset 0xfd94.0x7
0a775e  bclr 0xfdfe.0xb
0a7760  LAB_0a7760: movbz r6,0xcf08
0a7764  shl r6,#0x1
0a7766  movb 0xcf08,RL6
0a776a  mov r6,[r0+]
0a776c  mov r7,[r0+]
0a776e  mov r8,[r0+]
0a7770  rets
*/
