// fuel_afterstart_decay_seg @ 0d3bba  (128 bytes)

/* Segment (0d3ca2) after-start fuel enrichment decay: decays 0xD29A -> 0xD29C via 6x12 rev-count x
   ECT map (93902 MT / 9390e AT); clears 0xFD74.11 & sets 0xFD74.12 when done */

void fuel_afterstart_decay_seg(void)

{
  short sVar1;
  byte bVar2;
  undefined1 uVar3;
  byte bVar4;
  ushort uVar5;
  undefined2 uVar6;
  ushort uVar7;
  
  uVar5 = DAT_00fd74;
  if ((uVar5 & 0x1000) == 0) {
    uVar5 = v_sys_cfg_flags;
    if ((uVar5 & 8) == 0) {
      uVar6 = v_eng_sync_seg_cnt;
      uVar3 = v_ect;
      uVar5 = lib_map2d_u8_x16y8(0x7902,uVar6,uVar3);
    }
    else {
      uVar6 = v_eng_sync_seg_cnt;
      uVar3 = v_ect;
      uVar5 = lib_map2d_u8_x16y8(0x790e,uVar6,uVar3);
    }
    bVar4 = DAT_00e316;
    uVar7 = v_thr_misf_flags;
    if ((uVar7 & 4) == 0) {
      uVar7 = 0x80;
    }
    else {
      bVar2 = v_fuel_vid_ast_fac;
      uVar7 = (ushort)bVar2;
    }
    uVar6 = lib_mul_u16_shr8_sat((ushort)bVar4 * (uVar5 & 0xff),uVar7 << 2);
    DAT_00d29a = uVar6;
    uVar5 = DAT_00fdf8;
    if ((uVar5 & 0x10) == 0) {
      uVar6 = DAT_00d29a;
      DAT_00d29c = uVar6;
    }
    else {
      uVar6 = DAT_00d2aa;
      DAT_00d29c = uVar6;
    }
    sVar1 = DAT_00d29c;
    if (sVar1 == 0) {
      uVar5 = DAT_00fd74;
      DAT_00fd74 = uVar5 & 0xf7ff;
      uVar5 = DAT_00fd74;
      DAT_00fd74 = uVar5 | 0x1000;
    }
  }
  return;
}


/* ---- disassembly ----
0d3bba  mov [-r0],r9
0d3bbc  mov [-r0],r8
0d3bbe  jb 0xfd74.0xc,0x0d3c34
0d3bc2  jnb 0xfdf4.0x3,0x0d3bda
0d3bc6  mov r12,#0x790e
0d3bca  mov r13,0xc92c
0d3bce  movbz r14,0xe30e
0d3bd2  calls 0x097f66
0d3bd6  movbz r9,RL4
0d3bd8  jmpr cc_UC,0x0d3bec
0d3bda  LAB_0d3bda: mov r12,#0x7902
0d3bde  mov r13,0xc92c
0d3be2  movbz r14,0xe30e
0d3be6  calls 0x097f66
0d3bea  movbz r9,RL4
0d3bec  LAB_0d3bec: movbz r8,0xe316
0d3bf0  mulu r8,r9
0d3bf2  mov r8,0xfe0e
0d3bf6  jnb 0xfd0e.0x2,0x0d3c00
0d3bfa  movbz r9,0xe003
0d3bfe  jmpr cc_UC,0x0d3c04
0d3c00  LAB_0d3c00: mov r9,#0x80
0d3c04  LAB_0d3c04: mov r12,r8
0d3c06  mov r13,r9
0d3c08  shl r13,#0x2
0d3c0a  calls 0x098df0
0d3c0e  mov 0xd29a,r4
0d3c12  jnb 0xfdf8.0x4,0x0d3c20
0d3c16  mov r5,0xd2aa
0d3c1a  mov 0xd29c,r5
0d3c1e  jmpr cc_UC,0x0d3c28
0d3c20  LAB_0d3c20: mov r4,0xd29a
0d3c24  mov 0xd29c,r4
0d3c28  LAB_0d3c28: mov r4,0xd29c
0d3c2c  cmp r4,#0x0
0d3c2e  jmpr cc_NE,0x0d3c34
0d3c30  bclr 0xfd74.0xb
0d3c32  bset 0xfd74.0xc
0d3c34  LAB_0d3c34: mov r8,[r0+]
0d3c36  mov r9,[r0+]
0d3c38  rets
*/
