// mon_tq_actual @ 0961b0  (384 bytes)

/* slot 3 (40 ms, flow 0xE3C7): ign_opt 0x93F80(rpm,load)+min(0,0xF3F38) minus mean ~0xE2B0..3 ->
   ign_eff 0x93F8C -> 0xE353; cyl_fac 0xE355 = max(popcnt(0xF54A&0xF),
   4-popcnt((0xF8FA|0xFDD2)&0xF))*32; actual tq 0xE350 = 0x93F74(rpm,load) * ign_eff * cyl_fac /
   128^2 (S75 0a755e) */

void mon_tq_actual(void)

{
  undefined1 uVar1;
  byte bVar2;
  ushort uVar3;
  undefined1 uVar4;
  byte bVar5;
  byte bVar6;
  undefined1 uVar7;
  char cVar8;
  ushort uVar9;
  ushort uVar10;
  
  cVar8 = v_mon_flow_slot3;
  v_mon_flow_slot3 = cVar8 + '\x05';
  bVar5 = v_mon_tq_actual;
  bVar6 = v_mon_tq_actual_cpl;
  if (bVar5 != (byte)~bVar6) {
    uVar9 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar9 | 0x80;
    uVar9 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar9 & 0xbfff;
  }
  uVar9 = v_mon_enable_flags;
  if ((uVar9 & 0x8000) != 0) {
    cVar8 = c_mon_ign_opt_ofs;
    if ((ushort)(short)c_mon_ign_opt_ofs < 0x8000) {
      cVar8 = '\0';
    }
    uVar7 = v_mon_rpm;
    uVar4 = v_mon_load_copy;
    uVar4 = lib_map2d_u8_x8y8(0x7f80,uVar7,uVar4);
    bVar5 = lib_add_u8_s8_sat_u8(uVar4,(short)cVar8);
    v_mon_ign_opt = bVar5;
    uVar9 = 0;
    uVar10 = 0;
    do {
      uVar9 = uVar9 + (byte)(&v_mon_ign_cyl_snap)[uVar10];
      uVar10 = uVar10 + 1;
    } while ((short)uVar10 < 4);
    bVar6 = ~(byte)(uVar9 >> 2);
    if (bVar5 < bVar6) {
      cVar8 = '\0';
    }
    else {
      cVar8 = bVar5 - bVar6;
    }
    bVar6 = lib_map1d_u8_x8(0x7f8c,cVar8);
    v_mon_ign_eff = bVar6;
    v_mon_ign_eff_cpl = ~bVar6;
    bVar5 = v_mon_ign_eff;
    if (bVar6 != bVar5) {
      uVar9 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar9 | 0x80;
      uVar9 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar9 & 0xbfff;
    }
    bVar5 = v_mon_rpm;
    if (bVar5 < 2) {
      bVar6 = 0;
      v_mon_cyl_fac = 0;
    }
    else {
      cVar8 = '\0';
      for (uVar9 = DAT_00f54a & 0xf; uVar9 != 0; uVar9 = uVar9 >> 1) {
        if ((uVar9 & 1) != 0) {
          cVar8 = cVar8 + '\x01';
        }
      }
      bVar5 = cVar8 << 5;
      v_mon_cyl_fac_inj = bVar5;
      uVar10 = 4;
      uVar9 = v_inj_skip_pattern;
      uVar3 = Ram00fdd2;
      for (uVar9 = (uVar9 | uVar3) & 0xf; uVar9 != 0; uVar9 = uVar9 >> 1) {
        if (((uVar9 & 1) != 0) && (0 < (short)uVar10)) {
          uVar10 = uVar10 - 1;
        }
      }
      bVar6 = (byte)((uVar10 & 0x1ff) << 5);
      v_mon_cyl_fac_cut = bVar6;
      if (bVar6 <= bVar5) {
        bVar6 = bVar5;
      }
      v_mon_cyl_fac = bVar6;
    }
    uVar4 = v_mon_ign_eff;
    bVar2 = v_mon_ign_eff;
    bVar5 = v_mon_ign_eff_cpl;
    if (bVar2 != (byte)~bVar5) {
      uVar9 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar9 | 0x80;
      uVar9 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar9 & 0xbfff;
    }
    uVar1 = v_mon_rpm;
    uVar7 = v_mon_load_copy;
    uVar7 = lib_map2d_u8_x8y8(0x7f74,uVar1,uVar7);
    v_mon_tq_load_base = uVar7;
    uVar4 = lib_mul_u8_shr7_sat(uVar7,uVar4);
    bVar6 = lib_mul_u8_shr7_sat(uVar4,bVar6);
    v_mon_tq_actual = bVar6;
    v_mon_tq_actual_cpl = ~bVar6;
    bVar5 = v_mon_tq_actual;
    if (bVar6 != bVar5) {
      uVar9 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar9 | 0x80;
      uVar9 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar9 & 0xbfff;
    }
  }
  cVar8 = v_mon_flow_slot3;
  v_mon_flow_slot3 = cVar8 << 1;
  return;
}


/* ---- disassembly ----
0961b0  mov [-r0],r9
0961b2  mov [-r0],r8
0961b4  mov [-r0],r7
0961b6  mov [-r0],r6
0961b8  movb RL4,#0x5
0961ba  addb 0xe3c7,RL4
0961be  movb RL4,0xe350
0961c2  movb RL5,0xe351
0961c6  cplb RL5
0961c8  cmpb RL4,RL5
0961ca  jmpr cc_EQ,0x0961d0
0961cc  bset 0xfd9a.0x7
0961ce  bclr 0xfdf0.0xe
0961d0  LAB_0961d0: jb 0xfd58.0xf,0x0961d8
0961d4  jmpa cc_UC,0x09631c
0961d8  LAB_0961d8: mov r9,#0x0
0961da  movbs r1,0x3f38
0961de  cmp r9,r1
0961e0  jmpr cc_SLE,0x0961e4
0961e2  mov r9,r1
0961e4  LAB_0961e4: mov r12,#0x7f80
0961e8  movbz r13,0xe2ce
0961ec  movbz r14,0xe260
0961f0  calls 0x0978a6
0961f4  movbz r12,RL4
0961f6  mov r4,r9
0961f8  movbs r13,RL4
0961fa  calls 0x098516
0961fe  movb RL6,RL4
096200  movb 0xe358,RL6
096204  mov r8,#0x0
096206  mov r9,#0x0
096208  LAB_096208: movb RL4,[r9+#0xe2b0]
09620c  movbz r4,RL4
09620e  add r8,r4
096210  add r9,#0x1
096212  cmp r9,#0x4
096214  jmpr cc_SLT,0x096208
096216  mov r4,r8
096218  shr r4,#0x2
09621a  cpl r4
09621c  movb RL7,RL4
09621e  cmpb RL7,RL6
096220  jmpr cc_ULE,0x096226
096222  movb RL6,#0x0
096224  jmpr cc_UC,0x096228
096226  LAB_096226: subb RL6,RL7
096228  LAB_096228: mov r12,#0x7f8c
09622c  movbz r13,RL6
09622e  calls 0x0979ca
096232  movb RL6,RL4
096234  movb 0xe353,RL6
096238  movb RL4,RL6
09623a  cplb RL4
09623c  movb 0xe352,RL4
096240  cmpb RL6,0xe353
096244  jmpr cc_EQ,0x09624a
096246  bset 0xfd9a.0x7
096248  bclr 0xfdf0.0xe
09624a  LAB_09624a: movb RL4,0xe2ce
09624e  cmpb RL4,#0x1
096250  jmpr cc_ULE,0x0962bc
096252  movb RL7,#0x0
096254  movbz r8,0xf54a
096258  and r8,#0xf
09625c  jmpr cc_UC,0x09626a
09625e  LAB_09625e: mov r4,#0x1
096260  and r4,r8
096262  cmp r4,#0x0
096264  jmpr cc_EQ,0x096268
096266  addb RL7,#0x1
096268  LAB_096268: shr r8,#0x1
09626a  LAB_09626a: cmp r8,#0x0
09626c  jmpr cc_NE,0x09625e
09626e  movbz r4,RL7
096270  shl r4,#0x7
096272  shr r4,#0x2
096274  movb RL7,RL4
096276  movb 0xe356,RL4
09627a  mov r9,#0x4
09627c  mov r8,0xf8fa
096280  or r8,0xfdd2
096284  and r8,#0xf
096288  jmpr cc_UC,0x09629a
09628a  LAB_09628a: mov r4,#0x1
09628c  and r4,r8
09628e  cmp r4,#0x0
096290  jmpr cc_EQ,0x096298
096292  cmp r9,#0x0
096294  jmpr cc_SLE,0x096298
096296  sub r9,#0x1
096298  LAB_096298: shr r8,#0x1
09629a  LAB_09629a: cmp r8,#0x0
09629c  jmpr cc_NE,0x09628a
09629e  mov r8,r9
0962a0  shl r8,#0x7
0962a2  shr r8,#0x2
0962a4  mov r4,r8
0962a6  movb RL6,RL4
0962a8  movb 0xe357,RL4
0962ac  cmpb RL6,RL7
0962ae  jmpr cc_ULE,0x0962b6
0962b0  jmpr cc_UC,0x0962b2
0962b2  LAB_0962b2: movb RL7,RL6
0962b4  jmpr cc_UC,0x0962b6
0962b6  LAB_0962b6: movb 0xe355,RL7
0962ba  jmpr cc_UC,0x0962c4
0962bc  LAB_0962bc: movb RL4,#0x0
0962be  movb RL7,RL4
0962c0  movb 0xe355,RL4
0962c4  LAB_0962c4: movb RL6,0xe353
0962c8  movb RL4,0xe353
0962cc  movb RL5,0xe352
0962d0  cplb RL5
0962d2  cmpb RL4,RL5
0962d4  jmpr cc_EQ,0x0962da
0962d6  bset 0xfd9a.0x7
0962d8  bclr 0xfdf0.0xe
0962da  LAB_0962da: mov r12,#0x7f74
0962de  movbz r13,0xe2ce
0962e2  movbz r14,0xe260
0962e6  calls 0x0978a6
0962ea  movbz r8,RL4
0962ec  mov r4,r8
0962ee  movb 0xe354,RL4
0962f2  mov r5,r8
0962f4  movbz r12,RL5
0962f6  movbz r13,RL6
0962f8  calls 0x098bdc
0962fc  movbz r12,RL4
0962fe  movbz r13,RL7
096300  calls 0x098bdc
096304  movb RL6,RL4
096306  movb 0xe350,RL6
09630a  movb RL4,RL6
09630c  cplb RL4
09630e  movb 0xe351,RL4
096312  cmpb RL6,0xe350
096316  jmpr cc_EQ,0x09631c
096318  bset 0xfd9a.0x7
09631a  bclr 0xfdf0.0xe
09631c  LAB_09631c: movbz r4,0xe3c7
096320  shl r4,#0x1
096322  movb 0xe3c7,RL4
096326  mov r6,[r0+]
096328  mov r7,[r0+]
09632a  mov r8,[r0+]
09632c  mov r9,[r0+]
09632e  rets
*/
