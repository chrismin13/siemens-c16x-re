// can_diag_275_cruise_alive @ 0a73c2  (428 bytes)

/* WARNING: Removing unreachable block (ram,0x0a7402) */
/* WARNING: Removing unreachable block (ram,0x0a73ec) */
/* Checks 0x275 cruise-switch alive counter 0xE0A8 (mod 8) vs 0xE0C0 and complementary switch bit
   pairs in 0xC948/0xC94A; reports DTC 0x0D (0xF1713/0xF1769) -> 0xFD24.0 */

ushort can_diag_275_cruise_alive(void)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  undefined1 uVar4;
  byte bVar5;
  undefined2 uVar6;
  ushort uVar7;
  char cVar8;
  ushort uVar9;
  byte bVar10;
  
  uVar9 = v_vid_o2_flags;
  if ((uVar9 & 0x20) == 0) {
    uVar9 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
    uVar9 = PSW;
    if ((uVar9 & 0x40) == 0) {
      *(ushort *)((uint3)((ushort)PTR_DAT_09239e & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)((ushort)PTR_DAT_09239e & 0x3fff) + 0xf0000) & 0xffef | 0x10;
      if ((*(ushort *)((uint3)((ushort)PTR_DAT_09239e & 0x3fff) + 0xf0000) & 0x200) == 0) {
        obd_fault_report_deb(0xd,0x10,1,1,1);
        uVar9 = PSW;
        cVar8 = (char)((uVar9 & 0x40) >> 6);
      }
      else {
        cVar8 = '\0';
      }
      uVar6 = PSW;
      uVar9 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
      uVar6 = v_can_cat_flags_fd24;
      uVar3 = PSW;
      uVar9 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar9 & 0xfffe | (uVar3 & 0x40) >> 6;
      return (short)cVar8;
    }
  }
  uVar9 = DAT_00fdaa;
  if (((((uVar9 & 0x1000) == 0) || (uVar9 = v_sys_cfg_flags, (uVar9 & 0x400) != 0)) ||
      (uVar9 = v_sys_cfg_flags, (uVar9 & 0x100) != 0)) ||
     (uVar9 = v_vid_o2_flags, (uVar9 & 0x20) == 0)) {
    bVar10 = 0;
    uVar4 = DAT_00e0a8;
    DAT_00e0c0 = uVar4;
    uVar9 = v_can_cat_flags_fd24;
    v_can_cat_flags_fd24 = uVar9 & 0xfdff;
  }
  else {
    uVar9 = v_can_cat_flags_fd24;
    if ((uVar9 & 0x200) == 0) {
      uVar9 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar9 | 0x200;
      bVar10 = 0;
      uVar4 = DAT_00e0a8;
      DAT_00e0c0 = uVar4;
    }
    else {
      bVar10 = 0x10;
      cVar8 = DAT_00e0c0;
      bVar1 = cVar8 + 1U & 7;
      DAT_00e0c0 = bVar1;
      bVar5 = DAT_00e0a8;
      if (bVar1 == bVar5) {
        uVar9 = v_can_rx_flags_b;
        uVar3 = v_can_rx_flags_b;
        if ((uVar9 & 1) != uVar3 >> 0xf) {
          uVar9 = v_can_rx_flags_b;
          uVar3 = v_can_rx_flags_c;
          if ((uVar9 >> 1 & 1) != (uVar3 & 1)) {
            uVar9 = v_can_rx_flags_b;
            uVar3 = v_can_rx_flags_c;
            if ((uVar9 >> 2 & 1) != (uVar3 >> 1 & 1)) {
              uVar3 = v_can_rx_flags_b;
              uVar9 = v_can_rx_flags_a;
              if ((uVar3 >> 0xe & 1) != (uVar9 >> 7 & 1)) {
                uVar3 = v_can_rx_flags_b;
                uVar9 = v_can_rx_flags_a;
                if ((uVar3 >> 7 & 1) != (uVar9 >> 5 & 1)) goto LAB_0a74f6;
              }
            }
          }
        }
        bVar10 = 0x12;
      }
      else {
        bVar10 = 0x11;
        uVar4 = DAT_00e0a8;
        DAT_00e0c0 = uVar4;
      }
    }
  }
LAB_0a74f6:
  sVar2 = (short)(bVar10 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_09239e & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_09239e & 0x3fff) + 0xf0000) & 0xffef | sVar2 << 4;
  if (sVar2 == 0) {
    uVar9 = *(ushort *)((uint3)((ushort)PTR_DAT_09239e & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_09239e & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       ((bVar10 & 0xf) != 0)) {
      obd_fault_report_deb(0xd,bVar10,DAT_0f1713,DAT_0f1769,1);
      uVar9 = PSW;
      cVar8 = (char)((uVar9 & 0x40) >> 6);
    }
    else {
      cVar8 = '\0';
    }
    uVar9 = (ushort)cVar8;
  }
  uVar6 = PSW;
  uVar3 = PSW;
  uVar7 = PSW;
  PSW = uVar7 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar6 = v_can_cat_flags_fd24;
  uVar7 = PSW;
  uVar3 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar3 & 0xfffe | (uVar7 & 0x40) >> 6;
  return uVar9;
}


/* ---- disassembly ----
0a73c2  mov [-r0],r6
0a73c4  jb 0xfd88.0x5,0x0a743e
0a73c8  mov r4,0x639e
0a73cc  mov r5,[r4]
0a73ce  shr r5,#0x5
0a73d0  and r5,#0x1
0a73d2  cmp r5,#0x0
0a73d4  bmovn 0xff10.0x6,0xff10.0x3
0a73d8  jb 0xff10.0x6,0x0a743e
0a73dc  movb RL6,#0x10
0a73e0  mov r5,[r4]
0a73e2  bfldl r5,#0x10,#0x10
0a73e6  mov [r4],r5
0a73e8  mov r4,#0x1
0a73ea  cmp r4,#0x0
0a73ec  jmpr cc_EQ,0x0a7424
0a73ee  jmpr cc_UC,0x0a73f0
0a73f0  LAB_0a73f0: mov r4,0x639e
0a73f4  mov r5,[r4]
0a73f6  jnb r5.0x9,0x0a7408
0a73fa  jmpr cc_UC,0x0a73fc
0a73fc  LAB_0a73fc: mov r4,#0x1
0a73fe  cmp r4,#0x0
0a7400  jmpr cc_NE,0x0a7404
0a7402  jmpr cc_UC,0x0a7408
0a7404  LAB_0a7404: movb RL4,#0x0
0a7406  jmpr cc_UC,0x0a7420
0a7408  LAB_0a7408: mov r4,#0x1
0a740a  mov [-r0],r4
0a740c  mov r12,#0xd
0a740e  movbz r13,RL6
0a7410  mov r14,r4
0a7412  mov r15,r4
0a7414  calls 0x0ae28c
0a7418  add r0,#0x2
0a741a  movb RL4,#0x0
0a741c  bmov r4.0x0,0xff10.0x6
0a7420  LAB_0a7420: movbs r4,RL4
0a7422  jmpr cc_UC,0x0a7430
0a7424  LAB_0a7424: mov r4,0x639e
0a7428  mov r5,[r4]
0a742a  shr r5,#0x8
0a742c  and r5,#0x1
0a742e  mov r4,r5
0a7430  LAB_0a7430: cmp r4,#0x0
0a7432  bmovn 0xff10.0x6,0xff10.0x3
0a7436  bmov 0xfd24.0x0,0xff10.0x6
0a743a  jmpa cc_UC,0x0a756a
0a743e  LAB_0a743e: jnb 0xfdaa.0xc,0x0a74ea
0a7442  jb 0xfdf4.0xa,0x0a74ea
0a7446  jb 0xfdf4.0x8,0x0a74ea
0a744a  jnb 0xfd88.0x5,0x0a74ea
0a744e  jb 0xfd24.0x9,0x0a7460
0a7452  bset 0xfd24.0x9
0a7454  movb RL6,#0x0
0a7456  movb RL4,0xe0a8
0a745a  movb 0xe0c0,RL4
0a745e  jmpr cc_UC,0x0a74f6
0a7460  LAB_0a7460: movb RL6,#0x10
0a7464  movb RL4,0xe0c0
0a7468  addb RL4,#0x1
0a746a  andb RL4,#0x7
0a746c  movb 0xe0c0,RL4
0a7470  cmpb RL4,0xe0a8
0a7474  jmpr cc_EQ,0x0a7484
0a7476  movb RL6,#0x11
0a747a  movb RL5,0xe0a8
0a747e  movb 0xe0c0,RL5
0a7482  jmpr cc_UC,0x0a74f6
0a7484  LAB_0a7484: mov r4,0xc948
0a7488  and r4,#0x1
0a748a  mov r5,0xc948
0a748e  shr r5,#0xf
0a7490  and r5,#0x1
0a7492  cmp r4,r5
0a7494  jmpr cc_EQ,0x0a74e4
0a7496  mov r4,0xc948
0a749a  shr r4,#0x1
0a749c  and r4,#0x1
0a749e  mov r5,0xc94a
0a74a2  and r5,#0x1
0a74a4  cmp r4,r5
0a74a6  jmpr cc_EQ,0x0a74e4
0a74a8  mov r4,0xc948
0a74ac  shr r4,#0x2
0a74ae  and r4,#0x1
0a74b0  mov r5,0xc94a
0a74b4  shr r5,#0x1
0a74b6  and r5,#0x1
0a74b8  cmp r4,r5
0a74ba  jmpr cc_EQ,0x0a74e4
0a74bc  mov r4,0xc948
0a74c0  shr r4,#0xe
0a74c2  and r4,#0x1
0a74c4  mov r5,0xc946
0a74c8  shr r5,#0x7
0a74ca  and r5,#0x1
0a74cc  cmp r4,r5
0a74ce  jmpr cc_EQ,0x0a74e4
0a74d0  mov r4,0xc948
0a74d4  shr r4,#0x7
0a74d6  and r4,#0x1
0a74d8  mov r5,0xc946
0a74dc  shr r5,#0x5
0a74de  and r5,#0x1
0a74e0  cmp r4,r5
0a74e2  jmpr cc_NE,0x0a74f6
0a74e4  LAB_0a74e4: movb RL6,#0x12
0a74e8  jmpr cc_UC,0x0a74f6
0a74ea  LAB_0a74ea: movb RL6,#0x0
0a74ec  movb RL4,0xe0a8
0a74f0  movb 0xe0c0,RL4
0a74f4  bclr 0xfd24.0x9
0a74f6  LAB_0a74f6: movbz r4,RL6
0a74f8  and r4,#0x10
0a74fc  ashr r4,#0x4
0a74fe  mov r5,0x639e
0a7502  and r4,#0x1
0a7504  shl r4,#0x4
0a7506  mov r2,[r5]
0a7508  and r2,#0xffef
0a750c  or r2,r4
0a750e  shr r4,#0x4
0a7510  mov [r5],r2
0a7512  cmp r4,#0x0
0a7514  jmpr cc_EQ,0x0a7554
0a7516  jmpr cc_UC,0x0a7518
0a7518  LAB_0a7518: mov r4,0x639e
0a751c  mov r5,[r4]
0a751e  jnb r5.0x9,0x0a7534
0a7522  jmpr cc_UC,0x0a7524
0a7524  LAB_0a7524: movbz r4,RL6
0a7526  and r4,#0xf
0a752a  cmp r4,#0x0
0a752c  jmpr cc_NE,0x0a7534
0a752e  jmpr cc_UC,0x0a7530
0a7530  LAB_0a7530: movb RL4,#0x0
0a7532  jmpr cc_UC,0x0a7550
0a7534  LAB_0a7534: mov r4,#0x1
0a7536  mov [-r0],r4
0a7538  mov r12,#0xd
0a753a  movbz r13,RL6
0a753c  movbz r14,0x1713
0a7540  movbz r15,0x1769
0a7544  calls 0x0ae28c
0a7548  add r0,#0x2
0a754a  movb RL4,#0x0
0a754c  bmov r4.0x0,0xff10.0x6
0a7550  LAB_0a7550: movbs r4,RL4
0a7552  jmpr cc_UC,0x0a7560
0a7554  LAB_0a7554: mov r4,0x639e
0a7558  mov r5,[r4]
0a755a  shr r5,#0x8
0a755c  and r5,#0x1
0a755e  mov r4,r5
0a7560  LAB_0a7560: cmp r4,#0x0
0a7562  bmovn 0xff10.0x6,0xff10.0x3
0a7566  bmov 0xfd24.0x0,0xff10.0x6
0a756a  LAB_0a756a: mov r6,[r0+]
0a756c  rets
*/
