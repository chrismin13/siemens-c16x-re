// sys_wdm_qa_act_tq @ 0c76ba  (414 bytes)

/* computes synthetic actual torque (0xCAAB from maps 0x91F2A/91F36/91F42/91F4A/91F52, avg ign
   0xCAA0[4], cyl-cut eff 0xCAB0) for watchdog Q/A self-test */

void sys_wdm_qa_act_tq(void)

{
  bool bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  short sVar5;
  byte bVar6;
  char cVar7;
  ushort uVar8;
  ushort uVar9;
  
  if ((v_misf_map_flags & 0x8000) != 0) {
    uVar2 = lib_map2d_u8_x8y8(0x9f36,v_wdm_qa_rpm,v_wdm_qa_load);
    DAT_00cab1 = lib_add_u8_s8_sat_u8(uVar2,(short)v_wdm_qa_ign_corr);
    uVar8 = 0;
    uVar9 = 0;
    do {
      uVar8 = uVar8 + (byte)(&v_wdm_qa_spark)[uVar9];
      bVar1 = (short)uVar9 < 3;
      uVar9 = uVar9 + 1;
    } while (bVar1);
    bVar6 = (byte)(uVar8 >> 2);
    if (DAT_00cab1 < bVar6) {
      cVar7 = '\0';
    }
    else {
      cVar7 = DAT_00cab1 - bVar6;
    }
    DAT_00cab2 = cVar7;
    uVar4 = lib_div_u32_u16_rnd_sat(v_wdm_qa_segs_b,0,10);
    uVar8 = lib_min_u16(v_wdm_qa_segs_a,uVar4);
    if (c_wdm_qa_warm_segs < uVar8) {
      sVar5 = lib_map1d_u8_x8(0x9f52,v_wdm_qa_load);
      uVar2 = lib_map1d_u8_x8(0x9f4a,cVar7);
      uVar3 = lib_map1d_u8_x8(0x9f42,cVar7);
      uVar4 = lib_lerp_u16(uVar3,uVar2,sVar5 << 8);
      uVar2 = lib_u16_to_u8_sat(uVar4);
    }
    else {
      uVar2 = lib_div_shl8_sat_u8(uVar8,c_wdm_qa_warm_segs);
      sVar5 = lib_map1d_u8_x8(0x9f52,v_wdm_qa_load);
      uVar4 = lib_mul_u16_u8_shr8(sVar5 << 8,uVar2);
      uVar2 = lib_map1d_u8_x8(0x9f4a,cVar7);
      uVar3 = lib_map1d_u8_x8(0x9f42,cVar7);
      uVar4 = lib_lerp_u16(uVar3,uVar2,uVar4);
      uVar2 = lib_u16_to_u8_sat(uVar4);
    }
    if (v_wdm_qa_rpm < 2) {
      DAT_00cab0 = 0;
    }
    else {
      cVar7 = '\0';
      uVar8 = v_wdm_qa_inj_mask & 0xf;
      if ((v_wdm_qa_inj_mask & 0xf) != 0) {
        do {
          if ((uVar8 & 1) != 0) {
            cVar7 = cVar7 + '\x01';
          }
          uVar8 = uVar8 >> 1;
        } while (uVar8 != 0);
      }
      DAT_00caae = cVar7 << 5;
      uVar9 = 4;
      for (uVar8 = (v_wdm_qa_cut_mask_b | v_wdm_qa_cut_mask_a) & 0xf; uVar8 != 0; uVar8 = uVar8 >> 1
          ) {
        if (((uVar8 & 1) != 0) && (0 < (short)uVar9)) {
          uVar9 = uVar9 - 1;
        }
      }
      DAT_00caaf = (byte)((uVar9 & 0x1ff) << 5);
      DAT_00cab0 = DAT_00caaf;
      if (DAT_00caaf <= DAT_00caae) {
        DAT_00cab0 = DAT_00caae;
      }
    }
    bVar6 = DAT_00cab0;
    DAT_00caad = uVar2;
    DAT_00caac = lib_map2d_u8_x8y8(0x9f2a,v_wdm_qa_rpm,v_wdm_qa_load);
    uVar2 = lib_mul_u8_shr7_sat(DAT_00caac,uVar2);
    v_wdm_qa_act_tq = lib_mul_u8_shr7_sat(uVar2,bVar6);
  }
  return;
}


/* ---- disassembly ----
0c76ba  mov [-r0],r8
0c76bc  mov [-r0],r7
0c76be  mov [-r0],r6
0c76c0  jb 0xfd58.0xf,0x0c76c8
0c76c4  jmpa cc_UC,0x0c7850
0c76c8  LAB_0c76c8: mov r12,#0x9f36
0c76cc  movbz r13,0xcaa5
0c76d0  movbz r14,0xe11c
0c76d4  calls 0x0a36bc
0c76d8  movbz r12,RL4
0c76da  movbs r13,0xcaa4
0c76de  calls 0x0a42b0
0c76e2  movb RL7,RL4
0c76e4  movb 0xcab1,RL7
0c76e8  mov r8,#0x0
0c76ea  mov r12,#0x0
0c76ec  LAB_0c76ec: movb RL6,[r12+#0xcaa0]
0c76f0  movbz r6,RL6
0c76f2  add r8,r6
0c76f4  cmpi1 r12,#0x3
0c76f6  jmpr cc_SLT,0x0c76ec
0c76f8  shr r8,#0x2
0c76fa  mov r6,r8
0c76fc  cmpb RL6,RL7
0c76fe  jmpr cc_ULE,0x0c7704
0c7700  movb RL7,#0x0
0c7702  jmpr cc_UC,0x0c7706
0c7704  LAB_0c7704: subb RL7,RL6
0c7706  LAB_0c7706: movb 0xcab2,RL7
0c770a  mov r12,0xe12c
0c770e  mov r13,#0x0
0c7710  mov r14,#0xa
0c7712  calls 0x0a4528
0c7716  mov r13,r4
0c7718  mov r12,0xe12a
0c771c  calls 0x0a4824
0c7720  mov r8,r4
0c7722  cmp r8,0x560
0c7726  jmpr cc_UGT,0x0c7776
0c7728  mov r12,r8
0c772a  mov r13,0x560
0c772e  calls 0x0a44e6
0c7732  movbz r8,RL4
0c7734  mov r12,#0x9f52
0c7738  movbz r13,0xe11c
0c773c  calls 0x0a349a
0c7740  movbz r12,RL4
0c7742  shl r12,#0x8
0c7744  mov r13,r8
0c7746  calls 0x0a4b1a
0c774a  mov r8,r4
0c774c  mov r12,#0x9f4a
0c7750  movbz r13,RL7
0c7752  calls 0x0a349a
0c7756  movbz r6,RL4
0c7758  mov r12,#0x9f42
0c775c  movbz r13,RL7
0c775e  calls 0x0a349a
0c7762  movbz r12,RL4
0c7764  mov r13,r6
0c7766  mov r14,r8
0c7768  calls 0x0a438a
0c776c  mov r12,r4
0c776e  calls 0x0a4c94
0c7772  movb RL7,RL4
0c7774  jmpr cc_UC,0x0c77ae
0c7776  LAB_0c7776: mov r12,#0x9f52
0c777a  movbz r13,0xe11c
0c777e  calls 0x0a349a
0c7782  movbz r8,RL4
0c7784  shl r8,#0x8
0c7786  mov r12,#0x9f4a
0c778a  movbz r13,RL7
0c778c  calls 0x0a349a
0c7790  movbz r6,RL4
0c7792  mov r12,#0x9f42
0c7796  movbz r13,RL7
0c7798  calls 0x0a349a
0c779c  movbz r12,RL4
0c779e  mov r13,r6
0c77a0  mov r14,r8
0c77a2  calls 0x0a438a
0c77a6  mov r12,r4
0c77a8  calls 0x0a4c94
0c77ac  movb RL7,RL4
0c77ae  LAB_0c77ae: movb 0xcaad,RL7
0c77b2  movb RL6,0xcaa5
0c77b6  cmpb RL6,#0x1
0c77b8  jmpr cc_ULE,0x0c7816
0c77ba  movb RL6,#0x0
0c77bc  movbz r8,0xcaa6
0c77c0  and r8,#0xf
0c77c4  jmpr cc_EQ,0x0c77d0
0c77c6  LAB_0c77c6: jnb r8.0x0,0x0c77cc
0c77ca  addb RL6,#0x1
0c77cc  LAB_0c77cc: shr r8,#0x1
0c77ce  jmpr cc_NE,0x0c77c6
0c77d0  LAB_0c77d0: movbz r8,RL6
0c77d2  shl r8,#0x7
0c77d4  shr r8,#0x2
0c77d6  mov r7,r8
0c77d8  movb RL6,RL7
0c77da  movb 0xcaae,RL6
0c77de  mov r12,#0x4
0c77e0  mov r8,0xe11a
0c77e4  or r8,0xe118
0c77e8  and r8,#0xf
0c77ec  jmpr cc_EQ,0x0c77fc
0c77ee  LAB_0c77ee: jnb r8.0x0,0x0c77f8
0c77f2  cmp r12,#0x0
0c77f4  jmpr cc_SLE,0x0c77f8
0c77f6  sub r12,#0x1
0c77f8  LAB_0c77f8: shr r8,#0x1
0c77fa  jmpr cc_NE,0x0c77ee
0c77fc  LAB_0c77fc: mov r8,r12
0c77fe  shl r8,#0x7
0c7800  shr r8,#0x2
0c7802  mov r1,r8
0c7804  movb RL7,RL1
0c7806  movb 0xcaaf,RL7
0c780a  cmpb RL7,RL6
0c780c  jmpr cc_ULE,0x0c7810
0c780e  movb RL6,RL7
0c7810  LAB_0c7810: movb 0xcab0,RL6
0c7814  jmpr cc_UC,0x0c781e
0c7816  LAB_0c7816: movb RL7,#0x0
0c7818  movb RL6,RL7
0c781a  movb 0xcab0,RL6
0c781e  LAB_0c781e: movb RL7,0xcaad
0c7822  mov r12,#0x9f2a
0c7826  movbz r13,0xcaa5
0c782a  movbz r14,0xe11c
0c782e  calls 0x0a36bc
0c7832  movbz r8,RL4
0c7834  mov r1,r8
0c7836  movb 0xcaac,RL1
0c783a  mov r12,r8
0c783c  movbz r13,RL7
0c783e  calls 0x0a4ae0
0c7842  movbz r12,RL4
0c7844  movbz r13,RL6
0c7846  calls 0x0a4ae0
0c784a  movb RL7,RL4
0c784c  movb 0xcaab,RL7
0c7850  LAB_0c7850: mov r6,[r0+]
0c7852  mov r7,[r0+]
0c7854  mov r8,[r0+]
0c7856  rets
*/
