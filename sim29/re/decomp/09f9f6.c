// diag_hist_flags_update @ 09f9f6  (204 bytes)

/* Helper (09f286): snapshots boot/reset/immo/cam/OBD diagnostic status bits from 0xC088, 0xC0B6,
   0xC1FF, 0xFD90, 0xFD2C, 0xFDA6 into history bitmask 0xFDF2.4..14 */

void diag_hist_flags_update(void)

{
  ushort uVar1;
  char cVar2;
  
  uVar1 = v_crc_flags;
  if ((uVar1 & 0x2000) != 0) {
    uVar1 = v_crc_flags;
    if ((uVar1 & 0x400) == 0) {
      uVar1 = v_diag_hist_flags;
      v_diag_hist_flags = uVar1 | 0x10;
    }
    else {
      uVar1 = v_diag_hist_flags;
      v_diag_hist_flags = uVar1 & 0xffef;
    }
  }
  uVar1 = v_crc_flags;
  if ((uVar1 & 0x100) != 0) {
    uVar1 = v_crc_flags;
    if ((uVar1 & 0x20) == 0) {
      uVar1 = v_diag_hist_flags;
      v_diag_hist_flags = uVar1 | 0x20;
    }
    else {
      uVar1 = v_diag_hist_flags;
      v_diag_hist_flags = uVar1 & 0xffdf;
    }
  }
  uVar1 = v_crc_flags;
  if ((uVar1 & 8) != 0) {
    uVar1 = v_crc_flags;
    if ((uVar1 & 1) == 0) {
      uVar1 = v_diag_hist_flags;
      v_diag_hist_flags = uVar1 | 0x40;
    }
    else {
      uVar1 = v_diag_hist_flags;
      v_diag_hist_flags = uVar1 & 0xffbf;
    }
  }
  uVar1 = DAT_00fd90;
  if ((uVar1 & 8) == 0) {
    uVar1 = v_diag_hist_flags;
    v_diag_hist_flags = uVar1 | 0x80;
  }
  else {
    uVar1 = v_diag_hist_flags;
    v_diag_hist_flags = uVar1 & 0xff7f;
  }
  if ((*(ushort *)((uint3)((ushort)PTR_DAT_09245c & 0x3fff) + 0xf0000) & 0xf) == 0) {
    uVar1 = v_diag_hist_flags;
    v_diag_hist_flags = uVar1 & 0xfeff;
  }
  else {
    uVar1 = v_diag_hist_flags;
    v_diag_hist_flags = uVar1 | 0x100;
  }
  cVar2 = DAT_00c1ff;
  if (cVar2 == '\0') {
    uVar1 = v_diag_hist_flags;
    v_diag_hist_flags = uVar1 & 0xfdff;
  }
  else {
    uVar1 = v_diag_hist_flags;
    v_diag_hist_flags = uVar1 | 0x200;
  }
  uVar1 = v_mon_flags_fd2c;
  if ((uVar1 & 0x10) == 0) {
    uVar1 = v_diag_hist_flags;
    v_diag_hist_flags = uVar1 & 0xfbff;
  }
  else {
    uVar1 = v_diag_hist_flags;
    v_diag_hist_flags = uVar1 | 0x400;
  }
  uVar1 = v_cam_crk_flags;
  if ((uVar1 & 2) == 0) {
    uVar1 = v_diag_hist_flags;
    v_diag_hist_flags = uVar1 & 0xf7ff;
  }
  else {
    uVar1 = v_diag_hist_flags;
    v_diag_hist_flags = uVar1 | 0x800;
  }
  uVar1 = DAT_00fd90;
  if ((uVar1 & 0x80) != 0) {
    uVar1 = v_diag_hist_flags;
    v_diag_hist_flags = uVar1 | 0x1000;
  }
  uVar1 = DAT_00fd90;
  if ((uVar1 & 0x400) != 0) {
    uVar1 = v_diag_hist_flags;
    v_diag_hist_flags = uVar1 | 0x2000;
  }
  uVar1 = DAT_00c0b6;
  if ((((uVar1 & 2) == 0) && (uVar1 = DAT_00c0b6, (uVar1 & 4) == 0)) &&
     (uVar1 = DAT_00c0b6, (uVar1 & 0x10) == 0)) {
    uVar1 = v_diag_hist_flags;
    v_diag_hist_flags = uVar1 & 0xbfff;
    return;
  }
  uVar1 = v_diag_hist_flags;
  v_diag_hist_flags = uVar1 | 0x4000;
  return;
}


/* ---- disassembly ----
09f9f6  mov r4,0xc088
09f9fa  and r4,#0x2000
09f9fe  cmp r4,#0x0
09fa00  jmpr cc_EQ,0x09fa14
09fa02  mov r4,0xc088
09fa06  and r4,#0x400
09fa0a  cmp r4,#0x0
09fa0c  jmpr cc_EQ,0x09fa12
09fa0e  bclr 0xfdf2.0x4
09fa10  jmpr cc_UC,0x09fa14
09fa12  LAB_09fa12: bset 0xfdf2.0x4
09fa14  LAB_09fa14: mov r4,0xc088
09fa18  and r4,#0x100
09fa1c  cmp r4,#0x0
09fa1e  jmpr cc_EQ,0x09fa32
09fa20  mov r4,0xc088
09fa24  and r4,#0x20
09fa28  cmp r4,#0x0
09fa2a  jmpr cc_EQ,0x09fa30
09fa2c  bclr 0xfdf2.0x5
09fa2e  jmpr cc_UC,0x09fa32
09fa30  LAB_09fa30: bset 0xfdf2.0x5
09fa32  LAB_09fa32: mov r4,0xc088
09fa36  and r4,#0x8
09fa3a  cmp r4,#0x0
09fa3c  jmpr cc_EQ,0x09fa4e
09fa3e  mov r4,0xc088
09fa42  and r4,#0x1
09fa44  cmp r4,#0x0
09fa46  jmpr cc_EQ,0x09fa4c
09fa48  bclr 0xfdf2.0x6
09fa4a  jmpr cc_UC,0x09fa4e
09fa4c  LAB_09fa4c: bset 0xfdf2.0x6
09fa4e  LAB_09fa4e: jnb 0xfd90.0x3,0x09fa56
09fa52  bclr 0xfdf2.0x7
09fa54  jmpr cc_UC,0x09fa58
09fa56  LAB_09fa56: bset 0xfdf2.0x7
09fa58  LAB_09fa58: mov r4,0x645c
09fa5c  mov r5,[r4]
09fa5e  and r5,#0xf
09fa62  cmp r5,#0x0
09fa64  jmpr cc_EQ,0x09fa6a
09fa66  bset 0xfdf2.0x8
09fa68  jmpr cc_UC,0x09fa6c
09fa6a  LAB_09fa6a: bclr 0xfdf2.0x8
09fa6c  LAB_09fa6c: movb RL4,0xc1ff
09fa70  cmpb RL4,#0x0
09fa72  jmpr cc_EQ,0x09fa78
09fa74  bset 0xfdf2.0x9
09fa76  jmpr cc_UC,0x09fa7a
09fa78  LAB_09fa78: bclr 0xfdf2.0x9
09fa7a  LAB_09fa7a: jnb 0xfd2c.0x4,0x09fa82
09fa7e  bset 0xfdf2.0xa
09fa80  jmpr cc_UC,0x09fa84
09fa82  LAB_09fa82: bclr 0xfdf2.0xa
09fa84  LAB_09fa84: jnb 0xfda6.0x1,0x09fa8c
09fa88  bset 0xfdf2.0xb
09fa8a  jmpr cc_UC,0x09fa8e
09fa8c  LAB_09fa8c: bclr 0xfdf2.0xb
09fa8e  LAB_09fa8e: jnb 0xfd90.0x7,0x09fa94
09fa92  bset 0xfdf2.0xc
09fa94  LAB_09fa94: jnb 0xfd90.0xa,0x09fa9a
09fa98  bset 0xfdf2.0xd
09fa9a  LAB_09fa9a: mov r4,0xc0b6
09fa9e  and r4,#0x2
09faa0  cmp r4,#0x0
09faa2  jmpr cc_NE,0x09faba
09faa4  mov r4,0xc0b6
09faa8  and r4,#0x4
09faaa  cmp r4,#0x0
09faac  jmpr cc_NE,0x09faba
09faae  mov r4,0xc0b6
09fab2  and r4,#0x10
09fab6  cmp r4,#0x0
09fab8  jmpr cc_EQ,0x09fabe
09faba  LAB_09faba: bset 0xfdf2.0xe
09fabc  rets
09fabe  LAB_09fabe: bclr 0xfdf2.0xe
09fac0  rets
*/
