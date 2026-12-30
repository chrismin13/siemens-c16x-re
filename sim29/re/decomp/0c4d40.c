// lam_target_coord @ 0c4d40  (278 bytes)

/* 10 ms (0d3c3a): coordinates final target lambda 0xD022/0xD02C from base 0xD00C, cat prot 0xD012,
   full-load 0xD00E, DFCO 0xD020, post-cat offset 0xCEA8, with ramp & stoich flags 0xD02A.0/.1 */

void lam_target_coord(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  
  uVar4 = v_eng_state_flags;
  if ((uVar4 & 0x8000) != 0) {
    uVar4 = PSW;
    if ((uVar4 & 4) == 0) {
      uVar2 = DAT_00d00c;
      uVar1 = DAT_00cea8;
      uVar4 = lib_sub_sat_u16(uVar2,uVar1);
      uVar5 = v_lam_cat_prot_tgt;
      uVar3 = v_lam_cat_prot_tgt;
      if (uVar4 != uVar3 && uVar5 <= uVar4) {
        uVar4 = v_lam_cat_prot_tgt;
      }
    }
    else {
      uVar4 = v_lam_tgt_sp;
    }
    if (0x7fff < uVar4) {
      uVar4 = 0x7fff;
    }
    if (0x7fff < uVar4) {
      uVar4 = 0x7fff;
    }
    uVar5 = v_lam_dfco_enrich;
    if (uVar4 < uVar5) {
      uVar4 = v_lam_dfco_enrich;
    }
    DAT_00d024 = uVar4;
    uVar2 = DAT_00d024;
    DAT_00d02e = uVar2;
    uVar2 = DAT_00d024;
    DAT_00d028 = uVar2;
    uVar4 = DAT_0f1b38;
    if (DAT_0f2282 == '\0') {
      uVar5 = v_lam_tgt_enrich;
      uVar4 = DAT_00d028;
      uVar3 = DAT_00d028;
      if (uVar5 != uVar3 && uVar4 <= uVar5) {
        uVar5 = DAT_00d028;
      }
      uVar4 = v_lam_dfco_enrich;
      if (uVar5 < uVar4) {
        uVar5 = v_lam_dfco_enrich;
      }
      uVar4 = DAT_00e4e2;
      uVar3 = DAT_00e4e2;
      if (uVar5 != uVar3 && uVar4 <= uVar5) {
        uVar5 = DAT_00e4e2;
      }
      uVar4 = DAT_0f1b2a;
      if (DAT_0f1b2a <= uVar5) {
        uVar4 = uVar5;
      }
    }
    DAT_00d026 = uVar4;
    uVar2 = DAT_00d026;
    uVar4 = lib_add_u16_s16_sat_u16(uVar2,DAT_0f1b3a + -0x4000);
    if (uVar4 < 0x8000) {
      v_lam_target = uVar4;
    }
    else {
      v_lam_target = 0x7fff;
    }
    uVar2 = v_lam_target;
    DAT_00d02c = uVar2;
    uVar2 = DAT_00d026;
    uVar4 = lib_absdiff_u16(0x400,uVar2);
    if (DAT_0f1b34 < uVar4) {
      uVar4 = DAT_00d02a;
      DAT_00d02a = uVar4 & 0xfffd;
    }
    else {
      uVar4 = DAT_00d02a;
      DAT_00d02a = uVar4 | 2;
    }
    uVar2 = DAT_00d026;
    uVar4 = lib_absdiff_u16(uVar2,0x400);
    if (DAT_0f1b36 < uVar4) {
      uVar4 = DAT_00d02a;
      DAT_00d02a = uVar4 & 0xfffe;
    }
    else {
      uVar4 = DAT_00d02a;
      DAT_00d02a = uVar4 | 1;
    }
  }
  return;
}


/* ---- disassembly ----
0c4d40  mov [-r0],r9
0c4d42  jb 0xfd30.0xf,0x0c4d4a
0c4d46  jmpa cc_UC,0x0c4e52
0c4d4a  LAB_0c4d4a: bcmp 0xfd24.0xb,0xfd70.0x8
0c4d4e  jnb 0xff10.0x2,0x0c4d58
0c4d52  mov r9,0xd00e
0c4d56  jmpr cc_UC,0x0c4d70
0c4d58  LAB_0c4d58: mov r12,0xd00c
0c4d5c  movbz r13,0xcea8
0c4d60  calls 0x09909e
0c4d64  mov r9,r4
0c4d66  cmp r9,0xd012
0c4d6a  jmpr cc_ULE,0x0c4d70
0c4d6c  mov r9,0xd012
0c4d70  LAB_0c4d70: cmp r9,#0x7fff
0c4d74  jmpr cc_ULE,0x0c4d7a
0c4d76  mov r9,#0x7fff
0c4d7a  LAB_0c4d7a: cmp r9,#0x7fff
0c4d7e  jmpr cc_ULE,0x0c4d84
0c4d80  mov r9,#0x7fff
0c4d84  LAB_0c4d84: cmp r9,0xd020
0c4d88  jmpr cc_NC,0x0c4d8e
0c4d8a  mov r9,0xd020
0c4d8e  LAB_0c4d8e: mov 0xd024,r9
0c4d92  mov r4,0xd024
0c4d96  mov 0xd02e,r4
0c4d9a  mov r5,0xd024
0c4d9e  mov 0xd028,r5
0c4da2  movb RL4,0x2282
0c4da6  cmpb RL4,#0x0
0c4da8  jmpr cc_EQ,0x0c4db0
0c4daa  mov r9,0x1b38
0c4dae  jmpr cc_UC,0x0c4ddc
0c4db0  LAB_0c4db0: mov r9,0xd01a
0c4db4  cmp r9,0xd028
0c4db8  jmpr cc_ULE,0x0c4dbe
0c4dba  mov r9,0xd028
0c4dbe  LAB_0c4dbe: cmp r9,0xd020
0c4dc2  jmpr cc_NC,0x0c4dc8
0c4dc4  mov r9,0xd020
0c4dc8  LAB_0c4dc8: cmp r9,0xe4e2
0c4dcc  jmpr cc_ULE,0x0c4dd2
0c4dce  mov r9,0xe4e2
0c4dd2  LAB_0c4dd2: cmp r9,0x1b2a
0c4dd6  jmpr cc_NC,0x0c4ddc
0c4dd8  mov r9,0x1b2a
0c4ddc  LAB_0c4ddc: mov 0xd026,r9
0c4de0  mov r12,0xd026
0c4de4  mov r13,0x1b3a
0c4de8  sub r13,#0x4000
0c4dec  calls 0x0984de
0c4df0  mov r9,r4
0c4df2  cmp r9,#0x7fff
0c4df6  jmpr cc_ULE,0x0c4e02
0c4df8  mov r4,#0x7fff
0c4dfc  mov 0xd022,r4
0c4e00  jmpr cc_UC,0x0c4e06
0c4e02  LAB_0c4e02: mov 0xd022,r9
0c4e06  LAB_0c4e06: mov r4,0xd022
0c4e0a  mov 0xd02c,r4
0c4e0e  mov r12,#0x400
0c4e12  mov r13,0xd026
0c4e16  calls 0x099070
0c4e1a  cmp r4,0x1b34
0c4e1e  jmpr cc_UGT,0x0c4e28
0c4e20  mov r4,#0x2
0c4e22  or 0xd02a,r4
0c4e26  jmpr cc_UC,0x0c4e30
0c4e28  LAB_0c4e28: mov r4,#0xfffd
0c4e2c  and 0xd02a,r4
0c4e30  LAB_0c4e30: mov r12,0xd026
0c4e34  mov r13,#0x400
0c4e38  calls 0x099070
0c4e3c  cmp r4,0x1b36
0c4e40  jmpr cc_UGT,0x0c4e4a
0c4e42  mov r4,#0x1
0c4e44  or 0xd02a,r4
0c4e48  jmpr cc_UC,0x0c4e52
0c4e4a  LAB_0c4e4a: mov r4,#0xfffe
0c4e4e  and 0xd02a,r4
0c4e52  LAB_0c4e52: mov r9,[r0+]
0c4e54  rets
*/
