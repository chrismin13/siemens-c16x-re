// fuel_cut_pattern @ 0b7c06  (314 bytes)

/* Write hardware cut mask 0xFDD2 (heavy reaction 0xFD6E.11, sync, overrun, 0xE007|0xE18E) and 4-bit
   skip pattern via 0x92E76 + nibble popcount 0x92E66 (homolog S75 0bb0dc) */

void fuel_cut_pattern(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  undefined1 uVar7;
  ushort uVar8;
  byte bVar9;
  ushort uVar10;
  
  uVar8 = DAT_00fdaa;
  if ((uVar8 & 0x1000) == 0) {
    DAT_00e18a = 0xff;
  }
  else {
    DAT_00e18a = 0;
  }
  uVar8 = v_mon_reaction_flags;
  if ((uVar8 & 0x800) == 0) {
    DAT_00e18c = 0;
  }
  else {
    DAT_00e18c = 0xff;
  }
  uVar8 = v_eng_state_flags;
  if (((uVar8 & 0x2000) == 0) || (uVar8 = v_ign_flags_b, (uVar8 & 0x200) != 0)) {
    DAT_00e18b = 0;
  }
  else {
    DAT_00e18b = 0xff;
  }
  uVar8 = v_mon_reaction_flags;
  if ((((uVar8 & 0x800) == 0) && (uVar8 = DAT_00fdaa, (uVar8 & 0x1000) != 0)) &&
     ((uVar8 = v_eng_state_flags, (uVar8 & 0x2000) == 0 ||
      (uVar8 = v_ign_flags_b, (uVar8 & 0x200) != 0)))) {
    bVar9 = v_misf_cut_cyl_mask;
    bVar3 = v_inj_cyl_disable_mask;
    bVar9 = bVar9 | bVar3;
  }
  else {
    bVar9 = 0xf;
  }
  Ram00fdd2 = (ushort)bVar9;
  bVar3 = v_inj_skip_idx;
  bVar9 = v_fuel_cut_ramp_idx;
  bVar4 = v_tq_cyl_cut_cnt;
  bVar5 = v_tq_cyl_cut_cnt;
  if (bVar9 == bVar5 || bVar9 < bVar4) {
    uVar7 = v_tq_cyl_cut_cnt;
  }
  else {
    uVar7 = v_fuel_cut_ramp_idx;
  }
  v_inj_skip_idx = uVar7;
  uVar8 = lib_step1d_u16_x8(0x6e76,uVar7);
  bVar9 = v_inj_skip_idx;
  if (bVar3 < bVar9) {
    uVar10 = uVar8 | 0x8000;
  }
  else {
    uVar6 = v_inj_skip_pattern;
    uVar10 = v_inj_skip_pattern;
    uVar10 = (uVar6 ^ uVar8) & 0x7fff ^ uVar10;
  }
  v_inj_skip_pattern = uVar10;
  bVar9 = v_inj_cut_mask;
  cVar1 = *(char *)((uint3)(bVar9 & 0xf) + 0x92e66) + *(char *)((uint3)(bVar9 >> 4) + 0x92e66);
  DAT_00e189 = cVar1;
  DAT_00e18d = *(char *)((uint3)(bVar9 & 0xf) + 0x92e66) + *(char *)((uint3)(bVar9 >> 4) + 0x92e66);
  uVar8 = v_inj_skip_pattern;
  cVar2 = *(char *)((uint3)(uVar8 & 0xf) + 0x92e66) + *(char *)((uint3)(uVar8 >> 4) + 0x92e66);
  DAT_00e188 = cVar2;
  if ((cVar1 == '\0') && (cVar2 == '\0')) {
    uVar8 = v_inj_cut_flags;
    v_inj_cut_flags = uVar8 & 0xffbf;
    uVar8 = v_inj_cut_flags;
    v_inj_cut_flags = uVar8 & 0xffdf;
    uVar8 = v_inj_cut_flags;
    v_inj_cut_flags = uVar8 & 0xffef;
  }
  else {
    uVar8 = v_inj_cut_flags;
    v_inj_cut_flags = uVar8 | 0x10;
    cVar1 = DAT_00e189;
    if ((cVar1 == '\x04') || (cVar1 = DAT_00e188, cVar1 == '\x04')) {
      uVar8 = v_inj_cut_flags;
      v_inj_cut_flags = uVar8 | 0x40;
      uVar8 = v_inj_cut_flags;
      v_inj_cut_flags = uVar8 | 0x20;
    }
    else {
      uVar8 = v_inj_cut_flags;
      v_inj_cut_flags = uVar8 & 0xffdf;
      cVar1 = DAT_00e18d;
      if (cVar1 == '\0') {
        uVar8 = v_inj_cut_flags;
        v_inj_cut_flags = uVar8 & 0xffbf;
      }
      else {
        uVar8 = v_inj_cut_flags;
        v_inj_cut_flags = uVar8 | 0x40;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0b7c06  mov [-r0],r9
0b7c08  mov [-r0],r7
0b7c0a  mov [-r0],r6
0b7c0c  jnb 0xfdaa.0xc,0x0b7c16
0b7c10  movb 0xe18a,0xff1c
0b7c14  jmpr cc_UC,0x0b7c1a
0b7c16  LAB_0b7c16: movb 0xe18a,0xff1e
0b7c1a  LAB_0b7c1a: jnb 0xfd34.0xb,0x0b7c24
0b7c1e  movb 0xe18c,0xff1e
0b7c22  jmpr cc_UC,0x0b7c28
0b7c24  LAB_0b7c24: movb 0xe18c,0xff1c
0b7c28  LAB_0b7c28: jnb 0xfd30.0xd,0x0b7c36
0b7c2c  jb 0xfd3a.0x9,0x0b7c36
0b7c30  movb 0xe18b,0xff1e
0b7c34  jmpr cc_UC,0x0b7c3a
0b7c36  LAB_0b7c36: movb 0xe18b,0xff1c
0b7c3a  LAB_0b7c3a: jb 0xfd34.0xb,0x0b7c4a
0b7c3e  jnb 0xfdaa.0xc,0x0b7c4a
0b7c42  jnb 0xfd30.0xd,0x0b7c4e
0b7c46  jb 0xfd3a.0x9,0x0b7c4e
0b7c4a  LAB_0b7c4a: movb RL6,#0xf
0b7c4c  jmpr cc_UC,0x0b7c56
0b7c4e  LAB_0b7c4e: movb RL6,0xe007
0b7c52  orb RL6,0xe18e
0b7c56  LAB_0b7c56: movb RL4,RL6
0b7c58  movbz r4,RL4
0b7c5a  mov 0xfdd2,r4
0b7c5e  movb RL7,0xe187
0b7c62  movb RL4,0xe179
0b7c66  cmpb RL4,0xe34f
0b7c6a  jmpr cc_ULE,0x0b7c74
0b7c6c  jmpr cc_UC,0x0b7c6e
0b7c6e  LAB_0b7c6e: movb RL4,0xe179
0b7c72  jmpr cc_UC,0x0b7c78
0b7c74  LAB_0b7c74: movb RL4,0xe34f
0b7c78  LAB_0b7c78: movb 0xe187,RL4
0b7c7c  mov r12,#0x6e76
0b7c80  movbz r13,RL4
0b7c82  calls 0x098332
0b7c86  mov r9,r4
0b7c88  cmpb RL7,0xe187
0b7c8c  jmpr cc_NC,0x0b7c94
0b7c8e  or r9,#0x8000
0b7c92  jmpr cc_UC,0x0b7ca4
0b7c94  LAB_0b7c94: mov r4,0xf8fa
0b7c98  xor r4,r9
0b7c9a  and r4,#0x7fff
0b7c9e  xor r4,0xf8fa
0b7ca2  mov r9,r4
0b7ca4  LAB_0b7ca4: mov r4,r9
0b7ca6  mov 0xf8fa,r4
0b7caa  movb RL6,0xfdd2
0b7cae  movbz r4,RL6
0b7cb0  and r4,#0xf
0b7cb4  movb RL5,[r4+#0x6e66]
0b7cb8  movbz r4,RL6
0b7cba  shr r4,#0x4
0b7cbc  movb RL3,[r4+#0x6e66]
0b7cc0  addb RL5,RL3
0b7cc2  movb 0xe189,RL5
0b7cc6  andb RL6,#0xff
0b7cca  movbz r4,RL6
0b7ccc  and r4,#0xf
0b7cd0  movb RL3,[r4+#0x6e66]
0b7cd4  movbz r4,RL6
0b7cd6  shr r4,#0x4
0b7cd8  movb RL2,[r4+#0x6e66]
0b7cdc  addb RL3,RL2
0b7cde  movb 0xe18d,RL3
0b7ce2  mov r9,0xf8fa
0b7ce6  mov r4,r9
0b7ce8  movbz r4,RL4
0b7cea  and r4,#0xf
0b7cee  movb RL2,[r4+#0x6e66]
0b7cf2  mov r4,r9
0b7cf4  shr r4,#0x4
0b7cf6  movb RL1,[r4+#0x6e66]
0b7cfa  addb RL2,RL1
0b7cfc  movb 0xe188,RL2
0b7d00  cmpb RL5,#0x0
0b7d02  jmpr cc_NE,0x0b7d08
0b7d04  cmpb RL2,#0x0
0b7d06  jmpr cc_EQ,0x0b7d32
0b7d08  LAB_0b7d08: bset 0xfd3e.0x4
0b7d0a  movb RL4,0xe189
0b7d0e  cmpb RL4,#0x4
0b7d10  jmpr cc_EQ,0x0b7d1a
0b7d12  movb RL5,0xe188
0b7d16  cmpb RL5,#0x4
0b7d18  jmpr cc_NE,0x0b7d20
0b7d1a  LAB_0b7d1a: bset 0xfd3e.0x6
0b7d1c  bset 0xfd3e.0x5
0b7d1e  jmpr cc_UC,0x0b7d38
0b7d20  LAB_0b7d20: bclr 0xfd3e.0x5
0b7d22  movb RL4,0xe18d
0b7d26  cmpb RL4,#0x0
0b7d28  jmpr cc_EQ,0x0b7d2e
0b7d2a  bset 0xfd3e.0x6
0b7d2c  jmpr cc_UC,0x0b7d38
0b7d2e  LAB_0b7d2e: bclr 0xfd3e.0x6
0b7d30  jmpr cc_UC,0x0b7d38
0b7d32  LAB_0b7d32: bclr 0xfd3e.0x6
0b7d34  bclr 0xfd3e.0x5
0b7d36  bclr 0xfd3e.0x4
0b7d38  LAB_0b7d38: mov r6,[r0+]
0b7d3a  mov r7,[r0+]
0b7d3c  mov r9,[r0+]
0b7d3e  rets
*/
