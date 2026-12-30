// lam_htr2_ctrl_1s @ 0c7110  (842 bytes)

/* WARNING: Removing unreachable block (ram,0x0c7140) */
/* WARNING: Removing unreachable block (ram,0x0c72b6) */
/* WARNING: Removing unreachable block (ram,0x0c744c) */
/* 1 s (0c6fe4, 842B): downstream O2 heater 2 state machine (0xCF52=[0xCE28+0x12A]: 0=off,
   1..3=dewpoint/ramp, 4=heated, 5=overvolt cut) using map 0x933F2 */

void lam_htr2_ctrl_1s(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  char cVar4;
  ushort uVar5;
  byte bVar6;
  undefined1 uVar7;
  byte bVar8;
  
  v_lam_bank_ptr = 0xce28;
  uVar3 = v_cat_temp_model;
  uVar1 = DAT_00fd74;
  uVar1 = (uVar1 & 2) >> 1;
  if (DAT_0f0f55 != -1) {
    DAT_0f0f55 = DAT_0f0f55 + '\x01';
  }
  uVar5 = v_lam_flags_b;
  if ((uVar5 & 0x20) == 0) {
    bVar6 = v_ubatt;
    if (DAT_0f2159 < bVar6) {
      sVar2 = v_lam_bank_ptr;
      *(undefined2 *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000) = 5;
    }
    else {
      sVar2 = v_lam_bank_ptr;
      switch(*(undefined2 *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000)) {
      case 0:
        break;
      case 1:
        sVar2 = v_lam_bank_ptr;
        bVar6 = lib_add_sat_u8(DAT_0f1e8d,
                               *(undefined1 *)((uint3)(sVar2 + 0x137U & 0x3fff) + 0xf0000));
        sVar2 = v_lam_bank_ptr;
        if (bVar6 < *(byte *)((uint3)(sVar2 + 0x12dU & 0x3fff) + 0xf0000)) {
          *(undefined2 *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000) = 3;
        }
        else {
          sVar2 = v_lam_bank_ptr;
          if ((*(byte *)((uint3)(sVar2 + 0x137U & 0x3fff) + 0xf0000) <
               *(byte *)((uint3)(sVar2 + 0x12dU & 0x3fff) + 0xf0000)) && (uVar1 == 0)) {
            *(undefined2 *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000) = 2;
          }
        }
        break;
      case 2:
        if (uVar1 != 0) {
          sVar2 = v_lam_bank_ptr;
          *(undefined2 *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000) = 1;
          sVar2 = v_lam_bank_ptr;
          uVar7 = lib_add_u8_s8_sat_u8
                            (*(undefined1 *)((uint3)(sVar2 + 0x136U & 0x3fff) + 0xf0000),
                             (short)DAT_0f20f7);
          sVar2 = v_lam_bank_ptr;
          *(undefined1 *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000) = uVar7;
          sVar2 = v_lam_bank_ptr;
          *(undefined1 *)((uint3)(sVar2 + 0x12dU & 0x3fff) + 0xf0000) =
               *(undefined1 *)((uint3)(sVar2 + 0x137U & 0x3fff) + 0xf0000);
        }
        break;
      case 3:
        uVar7 = v_rpm_u8;
        bVar6 = lib_map2d_u8_x8y16(0x73f2,uVar7,uVar3);
        if (uVar1 == 0) {
          sVar2 = v_lam_bank_ptr;
          *(undefined2 *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000) = 2;
          sVar2 = v_lam_bank_ptr;
          *(undefined1 *)((uint3)(sVar2 + 0x12fU & 0x3fff) + 0xf0000) = 0;
          sVar2 = v_lam_bank_ptr;
          *(undefined1 *)((uint3)(sVar2 + 0x130U & 0x3fff) + 0xf0000) = 0;
        }
        else {
          sVar2 = v_lam_bank_ptr;
          if (*(byte *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000) <= bVar6) {
            *(undefined2 *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000) = 4;
          }
        }
        break;
      case 4:
        if (uVar1 == 0) {
          sVar2 = v_lam_bank_ptr;
          *(undefined2 *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000) = 2;
          sVar2 = v_lam_bank_ptr;
          *(undefined1 *)((uint3)(sVar2 + 0x12fU & 0x3fff) + 0xf0000) = 0;
          sVar2 = v_lam_bank_ptr;
          *(undefined1 *)((uint3)(sVar2 + 0x130U & 0x3fff) + 0xf0000) = 0;
        }
        break;
      case 5:
        sVar2 = v_lam_bank_ptr;
        *(undefined1 *)((uint3)(sVar2 + 0x12dU & 0x3fff) + 0xf0000) = 0;
        sVar2 = v_lam_bank_ptr;
        *(undefined1 *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(sVar2 + 0x136U & 0x3fff) + 0xf0000);
        sVar2 = v_lam_bank_ptr;
        *(undefined2 *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000) = 1;
        break;
      default:
        sVar2 = v_lam_bank_ptr;
        *(undefined2 *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000) = 2;
      }
    }
  }
  else {
    sVar2 = v_lam_bank_ptr;
    *(undefined2 *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000) = 0;
  }
  sVar2 = v_lam_bank_ptr;
  switch(*(undefined2 *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000)) {
  case 0:
    sVar2 = v_lam_bank_ptr;
    *(undefined1 *)((uint3)(sVar2 + 0x12dU & 0x3fff) + 0xf0000) = 0;
    uVar1 = v_lam_flags_b;
    if ((uVar1 & 0x20) == 0) {
      sVar2 = v_lam_bank_ptr;
      *(undefined1 *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000) =
           *(undefined1 *)((uint3)(sVar2 + 0x136U & 0x3fff) + 0xf0000);
      sVar2 = v_lam_bank_ptr;
      *(undefined2 *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000) = 1;
    }
    else {
      sVar2 = v_lam_bank_ptr;
      *(undefined1 *)((uint3)(sVar2 + 0x130U & 0x3fff) + 0xf0000) = 0;
      sVar2 = v_lam_bank_ptr;
      *(undefined1 *)((uint3)(sVar2 + 0x12fU & 0x3fff) + 0xf0000) = 0;
      sVar2 = v_lam_bank_ptr;
      *(undefined1 *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000) = 0;
    }
    break;
  case 1:
    sVar2 = v_lam_bank_ptr;
    uVar7 = lib_add_sat_u8(*(undefined1 *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000),DAT_0f1a91);
    sVar2 = v_lam_bank_ptr;
    *(undefined1 *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000) = uVar7;
    bVar6 = v_ubatt;
    bVar8 = DAT_0f20f5;
    if (bVar6 <= DAT_0f20f5) {
      bVar8 = v_ubatt;
    }
    sVar2 = v_lam_bank_ptr;
    if (bVar8 < *(byte *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000)) {
      *(byte *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000) = bVar8;
    }
    break;
  case 2:
    sVar2 = v_lam_bank_ptr;
    *(undefined1 *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000) = DAT_0f20f2;
    break;
  case 3:
    sVar2 = v_lam_bank_ptr;
    uVar7 = lib_sub_sat_u8(*(undefined1 *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000),
                           PTR_BUSCON1_0f1938._0_1_);
    sVar2 = v_lam_bank_ptr;
    *(undefined1 *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000) = uVar7;
    break;
  case 4:
    uVar7 = v_rpm_u8;
    uVar7 = lib_map2d_u8_x8y16(0x73f2,uVar7,uVar3);
    sVar2 = v_lam_bank_ptr;
    *(undefined1 *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000) = uVar7;
    break;
  case 5:
    sVar2 = v_lam_bank_ptr;
    *(undefined1 *)((uint3)(sVar2 + 0x12dU & 0x3fff) + 0xf0000) = 0;
    sVar2 = v_lam_bank_ptr;
    *(undefined1 *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000) = DAT_0f20f6;
    break;
  default:
    sVar2 = v_lam_bank_ptr;
    *(undefined2 *)((uint3)(sVar2 + 0x12aU & 0x3fff) + 0xf0000) = 2;
  }
  sVar2 = v_lam_bank_ptr;
  uVar1 = sVar2 + 0x130;
  if (*(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) == '\0') {
    sVar2 = v_lam_bank_ptr;
    if (DAT_0f20f8 < *(byte *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000)) {
      uVar1 = sVar2 + 0x12f;
      if (*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) < DAT_0f1e8e) {
        cVar4 = DAT_00e251;
        if (cVar4 == '\0') {
          *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
               *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + '\x01';
        }
      }
      else {
        cVar4 = DAT_00e251;
        if (cVar4 == '\0') {
          sVar2 = v_lam_bank_ptr;
          *(char *)((uint3)(sVar2 + 0x130U & 0x3fff) + 0xf0000) =
               *(char *)((uint3)(sVar2 + 0x130U & 0x3fff) + 0xf0000) + '\x01';
        }
        sVar2 = v_lam_bank_ptr;
        *(undefined1 *)((uint3)(sVar2 + 0x12fU & 0x3fff) + 0xf0000) = 0;
        sVar2 = v_lam_bank_ptr;
        *(byte *)((uint3)(sVar2 + 0x12eU & 0x3fff) + 0xf0000) = DAT_0f20f4;
      }
    }
    else {
      sVar2 = v_lam_bank_ptr;
      *(undefined1 *)((uint3)(sVar2 + 0x12fU & 0x3fff) + 0xf0000) = 0;
    }
  }
  else if (*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) < DAT_0f1e8c) {
    cVar4 = DAT_00e251;
    if (cVar4 == '\0') {
      *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) + '\x01';
    }
    sVar2 = v_lam_bank_ptr;
    uVar1 = sVar2 + 0x12e;
    bVar6 = DAT_0f20f4;
    if (*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) < DAT_0f20f4) {
      bVar6 = *(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000);
    }
    *(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = bVar6;
  }
  else {
    sVar2 = v_lam_bank_ptr;
    *(undefined1 *)((uint3)(sVar2 + 0x130U & 0x3fff) + 0xf0000) = 0;
  }
  return;
}


/* ---- disassembly ----
0c7110  mov [-r0],r9
0c7112  mov [-r0],r8
0c7114  mov [-r0],r7
0c7116  mov [-r0],r6
0c7118  movb RL7,#0x0
0c711a  LAB_0c711a: mov r4,#0xce28
0c711e  mov 0xd008,r4
0c7122  mov r8,0xd260
0c7126  bmov r9.0x0,0xfd74.0x1
0c712a  mov r1,r4
0c712c  add r1,#0x12d
0c7130  movb RL4,[r1]
0c7132  cmpb RL4,#0xff
0c7136  jmpr cc_NC,0x0c713e
0c7138  movb RL4,[r1]
0c713a  addb RL4,#0x1
0c713c  movb [r1],RL4
0c713e  LAB_0c713e: cmpb RL7,#0x0
0c7140  jmpr cc_NE,0x0c7154
0c7142  jnb 0xfd4c.0x5,0x0c7154
0c7146  mov r4,#0x0
0c7148  mov r5,0xd008
0c714c  mov [r5+#0x12a],r4
0c7150  jmpa cc_UC,0x0c7292
0c7154  LAB_0c7154: movb RL4,0xe382
0c7158  cmpb RL4,0x2159
0c715c  jmpr cc_ULE,0x0c716c
0c715e  mov r4,#0x5
0c7160  mov r5,0xd008
0c7164  mov [r5+#0x12a],r4
0c7168  jmpa cc_UC,0x0c7292
0c716c  LAB_0c716c: mov r4,0xd008
0c7170  mov r5,[r4+#0x12a]
0c7174  cmp r5,#0x5
0c7176  default: jmpa cc_UGT,0x0c7288
0c717a  shl r5,#0x1
0c717c  add r5,#0x7406
0c7180  mov r5,[r5]
0c7182  switchD: jmpi cc_UC,[r5]
0c7184  caseD_1: movbz r12,0x1e8d
0c7188  mov r4,0xd008
0c718c  movb RL5,[r4+#0x137]
0c7190  movbz r13,RL5
0c7192  calls 0x09853e
0c7196  mov r5,0xd008
0c719a  movb RL3,[r5+#0x12d]
0c719e  cmpb RL3,RL4
0c71a0  jmpr cc_ULE,0x0c71ac
0c71a2  mov r4,#0x3
0c71a4  mov [r5+#0x12a],r4
0c71a8  jmpa cc_UC,0x0c7292
0c71ac  LAB_0c71ac: mov r4,0xd008
0c71b0  movb RL5,[r4+#0x12d]
0c71b4  movb RL3,[r4+#0x137]
0c71b8  cmpb RL5,RL3
0c71ba  jmpr cc_ULE,0x0c7292
0c71bc  jb r9.0x0,0x0c7292
0c71c0  mov r5,#0x2
0c71c2  mov [r4+#0x12a],r5
0c71c6  jmpr cc_UC,0x0c7292
0c71c8  caseD_2: jnb r9.0x0,0x0c7292
0c71cc  mov r4,#0x1
0c71ce  mov r5,0xd008
0c71d2  mov [r5+#0x12a],r4
0c71d6  mov r4,0xd008
0c71da  movb RL5,[r4+#0x136]
0c71de  movbz r12,RL5
0c71e0  movbs r13,0x20f7
0c71e4  calls 0x098516
0c71e8  mov r5,0xd008
0c71ec  movb [r5+#0x12e],RL4
0c71f0  mov r4,0xd008
0c71f4  movb RL5,[r4+#0x137]
0c71f8  movb [r4+#0x12d],RL5
0c71fc  jmpr cc_UC,0x0c7292
0c71fe  caseD_3: mov r12,#0x73f2
0c7202  movbz r13,0xe2c0
0c7206  mov r14,r8
0c7208  calls 0x097a54
0c720c  movb RL6,RL4
0c720e  jb r9.0x0,0x0c7230
0c7212  mov r4,#0x2
0c7214  mov r5,0xd008
0c7218  mov [r5+#0x12a],r4
0c721c  movb RL4,#0x0
0c721e  mov r5,0xd008
0c7222  movb [r5+#0x12f],RL4
0c7226  mov r5,0xd008
0c722a  movb [r5+#0x130],RL4
0c722e  jmpr cc_UC,0x0c7292
0c7230  LAB_0c7230: mov r4,0xd008
0c7234  movb RL5,[r4+#0x12e]
0c7238  cmpb RL5,RL6
0c723a  jmpr cc_UGT,0x0c7292
0c723c  mov r5,#0x4
0c723e  mov [r4+#0x12a],r5
0c7242  jmpr cc_UC,0x0c7292
0c7244  caseD_4: jb r9.0x0,0x0c7292
0c7248  mov r4,#0x2
0c724a  mov r5,0xd008
0c724e  mov [r5+#0x12a],r4
0c7252  movb RL4,#0x0
0c7254  mov r5,0xd008
0c7258  movb [r5+#0x12f],RL4
0c725c  mov r5,0xd008
0c7260  movb [r5+#0x130],RL4
0c7264  jmpr cc_UC,0x0c7292
0c7266  caseD_5: movb RL4,#0x0
0c7268  mov r5,0xd008
0c726c  movb [r5+#0x12d],RL4
0c7270  mov r4,0xd008
0c7274  movb RL5,[r4+#0x136]
0c7278  movb [r4+#0x12e],RL5
0c727c  mov r4,#0x1
0c727e  mov r5,0xd008
0c7282  mov [r5+#0x12a],r4
0c7286  jmpr cc_UC,0x0c7292
0c7288  LAB_0c7288: mov r4,#0x2
0c728a  mov r5,0xd008
0c728e  mov [r5+#0x12a],r4
0c7292  caseD_0: mov r4,0xd008
0c7296  mov r5,[r4+#0x12a]
0c729a  cmp r5,#0x5
0c729c  default: jmpa cc_UGT,0x0c738c
0c72a0  shl r5,#0x1
0c72a2  add r5,#0x7412
0c72a6  mov r5,[r5]
0c72a8  switchD: jmpi cc_UC,[r5]
0c72aa  caseD_0: movb RL4,#0x0
0c72ac  mov r5,0xd008
0c72b0  movb [r5+#0x12d],RL4
0c72b4  cmpb RL7,#0x0
0c72b6  jmpr cc_NE,0x0c72d6
0c72b8  jnb 0xfd4c.0x5,0x0c72d6
0c72bc  mov r5,0xd008
0c72c0  movb [r5+#0x130],RL4
0c72c4  mov r5,0xd008
0c72c8  movb [r5+#0x12f],RL4
0c72cc  mov r5,0xd008
0c72d0  movb [r5+#0x12e],RL4
0c72d4  jmpr cc_UC,0x0c7396
0c72d6  LAB_0c72d6: mov r4,0xd008
0c72da  movb RL5,[r4+#0x136]
0c72de  movb [r4+#0x12e],RL5
0c72e2  mov r4,#0x1
0c72e4  mov r5,0xd008
0c72e8  mov [r5+#0x12a],r4
0c72ec  jmpr cc_UC,0x0c7396
0c72ee  caseD_1: mov r4,0xd008
0c72f2  movb RL5,[r4+#0x12e]
0c72f6  movbz r12,RL5
0c72f8  movbz r13,0x1a91
0c72fc  calls 0x09853e
0c7300  mov r5,0xd008
0c7304  movb [r5+#0x12e],RL4
0c7308  movb RL4,0x20f5
0c730c  cmpb RL4,0xe382
0c7310  jmpr cc_NC,0x0c731a
0c7312  jmpr cc_UC,0x0c7314
0c7314  LAB_0c7314: movb RL6,0x20f5
0c7318  jmpr cc_UC,0x0c731e
0c731a  LAB_0c731a: movb RL6,0xe382
0c731e  LAB_0c731e: mov r1,0xd008
0c7322  add r1,#0x12e
0c7326  movb RL4,[r1]
0c7328  cmpb RL4,RL6
0c732a  jmpr cc_ULE,0x0c7396
0c732c  movb [r1],RL6
0c732e  jmpr cc_UC,0x0c7396
0c7330  caseD_2: movb RL4,0x20f2
0c7334  mov r5,0xd008
0c7338  movb [r5+#0x12e],RL4
0c733c  jmpr cc_UC,0x0c7396
0c733e  caseD_3: mov r4,0xd008
0c7342  movb RL5,[r4+#0x12e]
0c7346  movbz r12,RL5
0c7348  movbz r13,0x1938
0c734c  calls 0x099064
0c7350  mov r5,0xd008
0c7354  movb [r5+#0x12e],RL4
0c7358  jmpr cc_UC,0x0c7396
0c735a  caseD_4: mov r12,#0x73f2
0c735e  movbz r13,0xe2c0
0c7362  mov r14,r8
0c7364  calls 0x097a54
0c7368  movb RL6,RL4
0c736a  mov r4,0xd008
0c736e  movb [r4+#0x12e],RL6
0c7372  jmpr cc_UC,0x0c7396
0c7374  caseD_5: movb RL4,#0x0
0c7376  mov r5,0xd008
0c737a  movb [r5+#0x12d],RL4
0c737e  movb RL4,0x20f6
0c7382  mov r5,0xd008
0c7386  movb [r5+#0x12e],RL4
0c738a  jmpr cc_UC,0x0c7396
0c738c  LAB_0c738c: mov r4,#0x2
0c738e  mov r5,0xd008
0c7392  mov [r5+#0x12a],r4
0c7396  LAB_0c7396: mov r1,0xd008
0c739a  add r1,#0x130
0c739e  movb RL4,[r1]
0c73a0  cmpb RL4,#0x0
0c73a2  jmpr cc_EQ,0x0c73e4
0c73a4  movb RL4,[r1]
0c73a6  cmpb RL4,0x1e8c
0c73aa  jmpr cc_NC,0x0c73d8
0c73ac  movb RL4,0xe251
0c73b0  cmpb RL4,#0x0
0c73b2  jmpr cc_NE,0x0c73ba
0c73b4  movb RL5,[r1]
0c73b6  addb RL5,#0x1
0c73b8  movb [r1],RL5
0c73ba  LAB_0c73ba: mov r1,0xd008
0c73be  add r1,#0x12e
0c73c2  movb RL4,[r1]
0c73c4  cmpb RL4,0x20f4
0c73c8  jmpr cc_NC,0x0c73d0
0c73ca  jmpr cc_UC,0x0c73cc
0c73cc  LAB_0c73cc: movb RL4,[r1]
0c73ce  jmpr cc_UC,0x0c73d4
0c73d0  LAB_0c73d0: movb RL4,0x20f4
0c73d4  LAB_0c73d4: movb [r1],RL4
0c73d6  jmpr cc_UC,0x0c7448
0c73d8  LAB_0c73d8: movb RL4,#0x0
0c73da  mov r5,0xd008
0c73de  movb [r5+#0x130],RL4
0c73e2  jmpr cc_UC,0x0c7448
0c73e4  LAB_0c73e4: mov r4,0xd008
0c73e8  movb RL5,[r4+#0x12e]
0c73ec  cmpb RL5,0x20f8
0c73f0  jmpr cc_ULE,0x0c743e
0c73f2  mov r1,r4
0c73f4  add r1,#0x12f
0c73f8  movb RL4,[r1]
0c73fa  cmpb RL4,0x1e8e
0c73fe  jmpr cc_NC,0x0c7410
0c7400  movb RL4,0xe251
0c7404  cmpb RL4,#0x0
0c7406  jmpr cc_NE,0x0c7448
0c7408  movb RL5,[r1]
0c740a  addb RL5,#0x1
0c740c  movb [r1],RL5
0c740e  jmpr cc_UC,0x0c7448
0c7410  LAB_0c7410: movb RL4,0xe251
0c7414  cmpb RL4,#0x0
0c7416  jmpr cc_NE,0x0c7426
0c7418  mov r4,0xd008
0c741c  add r4,#0x130
0c7420  movb RL5,[r4]
0c7422  addb RL5,#0x1
0c7424  movb [r4],RL5
0c7426  LAB_0c7426: movb RL4,#0x0
0c7428  mov r5,0xd008
0c742c  movb [r5+#0x12f],RL4
0c7430  movb RL4,0x20f4
0c7434  mov r5,0xd008
0c7438  movb [r5+#0x12e],RL4
0c743c  jmpr cc_UC,0x0c7448
0c743e  LAB_0c743e: movb RL4,#0x0
0c7440  mov r5,0xd008
0c7444  movb [r5+#0x12f],RL4
0c7448  LAB_0c7448: addb RL7,#0x1
0c744a  cmpb RL7,#0x1
0c744c  jmpa cc_C,0x0c711a
0c7450  mov r6,[r0+]
0c7452  mov r7,[r0+]
0c7454  mov r8,[r0+]
0c7456  mov r9,[r0+]
0c7458  rets
*/
