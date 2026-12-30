// lam_htr1_ctrl_1s @ 0c6918  (592 bytes)

/* WARNING: Removing unreachable block (ram,0x0c698a) */
/* WARNING: Removing unreachable block (ram,0x0c6b56) */
/* 1 s (0d2a58, 592B): upstream O2 heater 1 state machine (0xD03A: 0=off, 1..3=dewpoint/preheat
   ramp, 4=heated), calls 0c6c26 & 0c6bb2 */

void lam_htr1_ctrl_1s(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  byte bVar4;
  byte bVar5;
  
  uVar3 = DAT_00fdaa;
  if ((uVar3 & 0x1000) != 0) {
    lam_htr1_enable_check();
  }
  uVar3 = v_obd_dc_mil_flags;
  if (((uVar3 & 1) != 0) && (uVar3 = v_lam_flags_b, (uVar3 & 2) == 0)) {
    uVar3 = v_lam_flags_b;
    v_lam_flags_b = uVar3 | 2;
    v_lam_htr1_state = 0;
    DAT_00d03d = 0;
    DAT_00d040 = 0;
    DAT_00d03f = 0;
    DAT_00d03e = 0;
    v_lam_htr1_pct = 0;
    bVar4 = v_lam_htr1_pct;
    v_lam_htr1_duty = (short)((uint)bVar4 * 12000000 >> 0x10);
    uVar3 = v_lam_flags_a;
    v_lam_flags_a = uVar3 & 0x7fff;
  }
  uVar3 = DAT_00fdaa;
  if (((uVar3 & 0x1000) != 0) || (uVar3 = v_eng_state_flags, (uVar3 & 0x8000) != 0)) {
    if (DAT_0f103d != 0xff) {
      DAT_0f103d = DAT_0f103d + 1;
    }
    uVar3 = v_lam_flags_a;
    if ((uVar3 & 0x8000) == 0) {
      bVar4 = v_ubatt;
      if (DAT_0f215a < bVar4) {
        DAT_0f103a = 5;
      }
      else {
        switch(DAT_0f103a) {
        case 0:
        case 5:
          DAT_0f103d = 0;
          DAT_0f103e = DAT_00e24f;
          DAT_0f103a = 1;
        case 1:
          if (DAT_0f1e8f < DAT_0f103d) {
            DAT_0f103a = 3;
          }
          else if ((DAT_0f1e90 < DAT_0f103d) && (uVar3 = DAT_00fd72, (uVar3 & 0x1000) == 0)) {
            DAT_0f103a = 2;
          }
          break;
        case 2:
          uVar3 = DAT_00fd72;
          if ((uVar3 & 0x1000) != 0) {
            DAT_0f103a = 1;
            DAT_0f103d = DAT_0f1e90;
            uVar2 = DAT_00e24e;
            DAT_0f103e = lib_map1d_u8_x8(0x73ac,uVar2);
            DAT_0f103e = lib_add_u8_s8_sat_u8(DAT_0f103e,(short)DAT_0f20fd);
          }
          break;
        case 3:
          uVar2 = v_rpm_u8;
          uVar1 = DAT_00d25c;
          bVar4 = lib_map2d_u8_x8y16(0x73b4,uVar2,uVar1);
          if (DAT_0f103e < bVar4) {
            DAT_0f103a = 4;
          }
          break;
        case 4:
          break;
        default:
          DAT_0f103a = 2;
        }
      }
      switch(DAT_0f103a) {
      case 1:
        bVar5 = lib_add_sat_u8(DAT_0f103e,DAT_0f1a90);
        bVar4 = v_ubatt;
        DAT_0f103e = DAT_0f20fb;
        if (bVar4 <= DAT_0f20fb) {
          DAT_0f103e = v_ubatt;
        }
        if (bVar5 <= DAT_0f103e) {
          DAT_0f103e = bVar5;
        }
        break;
      case 2:
        DAT_0f103e = DAT_0f20ff;
        break;
      case 3:
        DAT_0f103e = lib_sub_sat_u8(DAT_0f103e,DAT_0f1937);
        break;
      case 4:
        uVar2 = v_rpm_u8;
        uVar1 = DAT_00d25c;
        DAT_0f103e = lib_map2d_u8_x8y16(0x73b4,uVar2,uVar1);
        DAT_0f103d = 0;
        break;
      case 5:
        DAT_0f103d = 0;
        DAT_0f103e = DAT_0f20fc;
        break;
      default:
        DAT_0f103a = 2;
      }
    }
    else {
      DAT_0f103a = 0;
      DAT_0f103d = 0;
      DAT_0f103e = 0;
      DAT_0f103f = 0;
      DAT_0f1040 = 0;
    }
    if (DAT_0f1040 == 0) {
      if (DAT_0f20fe < DAT_0f103e) {
        if (DAT_0f103f < DAT_0f1e92) {
          DAT_0f103f = DAT_0f103f + 1;
        }
        else {
          DAT_0f1040 = 1;
          DAT_0f103f = 0;
          DAT_0f103e = DAT_0f20fa;
        }
      }
      else {
        DAT_0f103f = 0;
      }
    }
    else if (DAT_0f1040 < DAT_0f1e91) {
      DAT_0f1040 = DAT_0f1040 + 1;
      if (DAT_0f20fa <= DAT_0f103e) {
        DAT_0f103e = DAT_0f20fa;
      }
    }
    else {
      DAT_0f1040 = 0;
    }
    lam_htr1_duty_calc();
  }
  return;
}


/* ---- disassembly ----
0c6918  mov [-r0],r9
0c691a  mov [-r0],r8
0c691c  mov [-r0],r7
0c691e  mov [-r0],r6
0c6920  jnb 0xfdaa.0xc,0x0c6928
0c6924  calla cc_UC,0x0c6c26
0c6928  LAB_0c6928: jnb 0xfd36.0x0,0x0c6964
0c692c  jb 0xfd4c.0x1,0x0c6964
0c6930  bset 0xfd4c.0x1
0c6932  mov 0xd03a,0xff1c
0c6936  movb 0xd03d,0xff1c
0c693a  movb 0xd040,0xff1c
0c693e  movb 0xd03f,0xff1c
0c6942  movb 0xd03e,0xff1c
0c6946  movb 0xd03c,0xff1c
0c694a  movbz r4,0xd03c
0c694e  shl r4,#0x8
0c6950  mov r2,#0xb71b
0c6954  mulu r4,r2
0c6956  mov r5,0xfe0c
0c695a  mov r4,0xfe0e
0c695e  mov 0xf7c0,0xfe0c
0c6962  bclr 0xfd4a.0xf
0c6964  LAB_0c6964: jb 0xfdaa.0xc,0x0c6970
0c6968  jb 0xfd30.0xf,0x0c6970
0c696c  jmpa cc_UC,0x0c6b5e
0c6970  LAB_0c6970: movb RL6,#0x0
0c6972  LAB_0c6972: mov r9,#0xd03a
0c6976  mov r8,r9
0c6978  add r8,#0x3
0c697a  movb RL4,[r8]
0c697c  cmpb RL4,#0xff
0c6980  jmpr cc_NC,0x0c6988
0c6982  movb RL4,[r8]
0c6984  addb RL4,#0x1
0c6986  movb [r8],RL4
0c6988  LAB_0c6988: cmpb RL6,#0x0
0c698a  jmpr cc_NE,0x0c69a8
0c698c  jnb 0xfd4a.0xf,0x0c69a8
0c6990  mov r4,#0x0
0c6992  mov [r9],r4
0c6994  movb RL4,#0x0
0c6996  movb [r8],RL4
0c6998  movb [r9+#0x4],RL4
0c699c  movb [r9+#0x5],RL4
0c69a0  movb [r9+#0x6],RL4
0c69a4  jmpa cc_UC,0x0c6ae4
0c69a8  LAB_0c69a8: movb RL4,0xe382
0c69ac  cmpb RL4,0x215a
0c69b0  jmpr cc_ULE,0x0c69b8
0c69b2  mov r4,#0x5
0c69b4  mov [r9],r4
0c69b6  jmpr cc_UC,0x0c6a52
0c69b8  LAB_0c69b8: mov r4,[r9]
0c69ba  cmp r4,#0x5
0c69bc  default: jmpr cc_UGT,0x0c6a4e
0c69be  shl r4,#0x1
0c69c0  add r4,#0x73c0
0c69c4  mov r4,[r4]
0c69c6  switchD: jmpi cc_UC,[r4]
0c69c8  caseD_0: mov r4,#0x1
0c69ca  mov [r9],r4
0c69cc  caseD_5: movb RL4,#0x0
0c69ce  movb [r8],RL4
0c69d0  movb RL4,0xe24f
0c69d4  movb [r9+#0x4],RL4
0c69d8  mov r4,#0x1
0c69da  mov [r9],r4
0c69dc  caseD_1: movb RL4,[r8]
0c69de  cmpb RL4,0x1e8f
0c69e2  jmpr cc_ULE,0x0c69ea
0c69e4  mov r4,#0x3
0c69e6  mov [r9],r4
0c69e8  jmpr cc_UC,0x0c6a52
0c69ea  LAB_0c69ea: movb RL4,[r8]
0c69ec  cmpb RL4,0x1e90
0c69f0  jmpr cc_ULE,0x0c6a52
0c69f2  jb 0xfd72.0xc,0x0c6a52
0c69f6  mov r4,#0x2
0c69f8  mov [r9],r4
0c69fa  jmpr cc_UC,0x0c6a52
0c69fc  caseD_2: jnb 0xfd72.0xc,0x0c6a52
0c6a00  mov r4,#0x1
0c6a02  mov [r9],r4
0c6a04  movb [r8],0x1e90
0c6a08  mov r12,#0x73ac
0c6a0c  movbz r13,0xe24e
0c6a10  calls 0x0979ca
0c6a14  mov r5,r9
0c6a16  add r5,#0x4
0c6a18  movb [r5],RL4
0c6a1a  movb RL4,[r9+#0x4]
0c6a1e  movbz r12,RL4
0c6a20  movbs r13,0x20fd
0c6a24  calls 0x098516
0c6a28  movb [r9+#0x4],RL4
0c6a2c  jmpr cc_UC,0x0c6a52
0c6a2e  caseD_3: mov r12,#0x73b4
0c6a32  movbz r13,0xe2c0
0c6a36  mov r14,0xd25c
0c6a3a  calls 0x097a54
0c6a3e  movb RL7,RL4
0c6a40  movb RL4,[r9+#0x4]
0c6a44  cmpb RL4,RL7
0c6a46  jmpr cc_NC,0x0c6a52
0c6a48  mov r4,#0x4
0c6a4a  mov [r9],r4
0c6a4c  jmpr cc_UC,0x0c6a52
0c6a4e  LAB_0c6a4e: mov r4,#0x2
0c6a50  mov [r9],r4
0c6a52  caseD_4: mov r4,[r9]
0c6a54  sub r4,#0x1
0c6a56  cmp r4,#0x4
0c6a58  default: jmpr cc_UGT,0x0c6ae0
0c6a5a  shl r4,#0x1
0c6a5c  add r4,#0x73cc
0c6a60  mov r4,[r4]
0c6a62  switchD: jmpi cc_UC,[r4]
0c6a64  caseD_5: movb RL4,#0x0
0c6a66  movb [r8],RL4
0c6a68  movb RL4,0x20fc
0c6a6c  movb [r9+#0x4],RL4
0c6a70  jmpr cc_UC,0x0c6ae4
0c6a72  caseD_1: mov r8,r9
0c6a74  add r8,#0x4
0c6a76  movb RL4,[r8]
0c6a78  movbz r12,RL4
0c6a7a  movbz r13,0x1a90
0c6a7e  calls 0x09853e
0c6a82  movb [r8],RL4
0c6a84  movb RL4,0x20fb
0c6a88  cmpb RL4,0xe382
0c6a8c  jmpr cc_NC,0x0c6a96
0c6a8e  jmpr cc_UC,0x0c6a90
0c6a90  LAB_0c6a90: movb RL7,0x20fb
0c6a94  jmpr cc_UC,0x0c6a9a
0c6a96  LAB_0c6a96: movb RL7,0xe382
0c6a9a  LAB_0c6a9a: movb RL4,[r8]
0c6a9c  cmpb RL4,RL7
0c6a9e  jmpr cc_ULE,0x0c6ae4
0c6aa0  movb [r8],RL7
0c6aa2  jmpr cc_UC,0x0c6ae4
0c6aa4  caseD_2: movb RL4,0x20ff
0c6aa8  movb [r9+#0x4],RL4
0c6aac  jmpr cc_UC,0x0c6ae4
0c6aae  caseD_3: mov r8,r9
0c6ab0  add r8,#0x4
0c6ab2  movb RL4,[r8]
0c6ab4  movbz r12,RL4
0c6ab6  movbz r13,0x1937
0c6aba  calls 0x099064
0c6abe  movb [r8],RL4
0c6ac0  jmpr cc_UC,0x0c6ae4
0c6ac2  caseD_4: mov r12,#0x73b4
0c6ac6  movbz r13,0xe2c0
0c6aca  mov r14,0xd25c
0c6ace  calls 0x097a54
0c6ad2  movb RL7,RL4
0c6ad4  movb [r9+#0x4],RL7
0c6ad8  movb RL4,#0x0
0c6ada  movb [r9+#0x3],RL4
0c6ade  jmpr cc_UC,0x0c6ae4
0c6ae0  LAB_0c6ae0: mov r4,#0x2
0c6ae2  mov [r9],r4
0c6ae4  LAB_0c6ae4: mov r8,r9
0c6ae6  add r8,#0x6
0c6ae8  movb RL4,[r8]
0c6aea  cmpb RL4,#0x0
0c6aec  jmpr cc_EQ,0x0c6b1c
0c6aee  movb RL4,[r8]
0c6af0  cmpb RL4,0x1e91
0c6af4  jmpr cc_NC,0x0c6b16
0c6af6  movb RL4,[r8]
0c6af8  addb RL4,#0x1
0c6afa  movb [r8],RL4
0c6afc  mov r1,r9
0c6afe  add r1,#0x4
0c6b00  movb RL4,[r1]
0c6b02  cmpb RL4,0x20fa
0c6b06  jmpr cc_NC,0x0c6b0e
0c6b08  jmpr cc_UC,0x0c6b0a
0c6b0a  LAB_0c6b0a: movb RL4,[r1]
0c6b0c  jmpr cc_UC,0x0c6b12
0c6b0e  LAB_0c6b0e: movb RL4,0x20fa
0c6b12  LAB_0c6b12: movb [r1],RL4
0c6b14  jmpr cc_UC,0x0c6b52
0c6b16  LAB_0c6b16: movb RL4,#0x0
0c6b18  movb [r8],RL4
0c6b1a  jmpr cc_UC,0x0c6b52
0c6b1c  LAB_0c6b1c: mov r1,r9
0c6b1e  add r1,#0x4
0c6b20  movb RL4,[r1]
0c6b22  cmpb RL4,0x20fe
0c6b26  jmpr cc_ULE,0x0c6b4c
0c6b28  mov r2,r9
0c6b2a  add r2,#0x5
0c6b2c  movb RL4,[r2]
0c6b2e  cmpb RL4,0x1e92
0c6b32  jmpr cc_NC,0x0c6b3c
0c6b34  movb RL4,[r2]
0c6b36  addb RL4,#0x1
0c6b38  movb [r2],RL4
0c6b3a  jmpr cc_UC,0x0c6b52
0c6b3c  LAB_0c6b3c: movb RL4,[r8]
0c6b3e  addb RL4,#0x1
0c6b40  movb [r8],RL4
0c6b42  movb RL4,#0x0
0c6b44  movb [r2],RL4
0c6b46  movb [r1],0x20fa
0c6b4a  jmpr cc_UC,0x0c6b52
0c6b4c  LAB_0c6b4c: movb RL4,#0x0
0c6b4e  movb [r9+#0x5],RL4
0c6b52  LAB_0c6b52: addb RL6,#0x1
0c6b54  cmpb RL6,#0x1
0c6b56  jmpa cc_C,0x0c6972
0c6b5a  calla cc_UC,0x0c6bb2
0c6b5e  LAB_0c6b5e: mov r6,[r0+]
0c6b60  mov r7,[r0+]
0c6b62  mov r8,[r0+]
0c6b64  mov r9,[r0+]
0c6b66  rets
*/
