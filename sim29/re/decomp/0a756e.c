// can_diag_275_cruise_plaus @ 0a756e  (352 bytes)

/* WARNING: Removing unreachable block (ram,0x0a75ae) */
/* WARNING: Removing unreachable block (ram,0x0a7598) */
/* Checks 0x275 cruise-switch simultaneous-press plausibility on 0xC948 bits 0/1/2/7/14; reports DTC
   0x12 (0xF1718/0xF176E) -> 0xFD24.1 */

ushort can_diag_275_cruise_plaus(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  byte bVar5;
  
  uVar2 = v_vid_o2_flags;
  if ((uVar2 & 0x20) == 0) {
    uVar2 = PSW;
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
    uVar2 = PSW;
    if ((uVar2 & 0x40) == 0) {
      *(ushort *)((uint3)((ushort)PTR_DAT_0923d0 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)((ushort)PTR_DAT_0923d0 & 0x3fff) + 0xf0000) & 0xffef | 0x10;
      if ((*(ushort *)((uint3)((ushort)PTR_DAT_0923d0 & 0x3fff) + 0xf0000) & 0x200) == 0) {
        obd_fault_report_deb(0x12,0x10,1,1,1);
        uVar3 = PSW;
      }
      uVar3 = PSW;
      uVar2 = PSW;
      uVar4 = PSW;
      PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
      uVar3 = v_can_cat_flags_fd24;
      uVar4 = PSW;
      uVar2 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar2 & 0xfffd | ((uVar4 & 0x40) >> 6) << 1;
      goto LAB_0a76b6;
    }
  }
  uVar2 = DAT_00fdaa;
  if (((((uVar2 & 0x1000) == 0) || (uVar2 = v_sys_cfg_flags, (uVar2 & 0x400) != 0)) ||
      (uVar2 = v_sys_cfg_flags, (uVar2 & 0x100) != 0)) ||
     ((uVar2 = v_can_cat_flags_fd24, (uVar2 & 1) != 0 ||
      (uVar2 = v_vid_o2_flags, (uVar2 & 0x20) == 0)))) {
    bVar5 = 0;
    uVar2 = v_can_cat_flags_fd24;
    v_can_cat_flags_fd24 = uVar2 & 0xfbff;
  }
  else {
    uVar2 = v_can_cat_flags_fd24;
    if ((uVar2 & 0x400) == 0) {
      uVar2 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar2 | 0x400;
      bVar5 = 0;
    }
    else {
      bVar5 = 0x10;
      uVar2 = v_can_rx_flags_b;
      if ((((uVar2 & 0x4000) == 0) && (uVar2 = v_can_rx_flags_b, (uVar2 & 0x80) == 0)) &&
         ((uVar2 = v_can_rx_flags_b, (uVar2 & 4) != 0 &&
          ((uVar2 = v_can_rx_flags_b, (uVar2 & 2) != 0 &&
           (uVar2 = v_can_rx_flags_b, (uVar2 & 1) != 0)))))) {
        bVar5 = 0x11;
      }
    }
  }
  sVar1 = (short)(bVar5 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_0923d0 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_0923d0 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if ((sVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_0923d0 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((bVar5 & 0xf) != 0)))) {
    obd_fault_report_deb(0x12,bVar5,DAT_0f1718,DAT_0f176e,1);
    uVar3 = PSW;
  }
  uVar3 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar3 = v_can_cat_flags_fd24;
  uVar4 = PSW;
  uVar2 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar2 & 0xfffd | ((uVar4 & 0x40) >> 6) << 1;
LAB_0a76b6:
  uVar3 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar3 = v_can_cat_flags_fd24;
  uVar4 = PSW;
  uVar2 = v_can_cat_flags_fd24;
  v_can_cat_flags_fd24 = uVar2 & 0xfffb | ((uVar4 & 0x40) >> 6) << 2;
  return *(ushort *)((uint3)((ushort)PTR_DAT_0923d0 & 0x3fff) + 0xf0000) >> 5 & 1;
}


/* ---- disassembly ----
0a756e  mov [-r0],r6
0a7570  jb 0xfd88.0x5,0x0a75ec
0a7574  mov r4,0x63d0
0a7578  mov r5,[r4]
0a757a  shr r5,#0x5
0a757c  and r5,#0x1
0a757e  cmp r5,#0x0
0a7580  bmovn 0xff10.0x6,0xff10.0x3
0a7584  jb 0xff10.0x6,0x0a75ec
0a7588  movb RL6,#0x10
0a758c  mov r5,[r4]
0a758e  bfldl r5,#0x10,#0x10
0a7592  mov [r4],r5
0a7594  mov r4,#0x1
0a7596  cmp r4,#0x0
0a7598  jmpr cc_EQ,0x0a75d2
0a759a  jmpr cc_UC,0x0a759c
0a759c  LAB_0a759c: mov r4,0x63d0
0a75a0  mov r5,[r4]
0a75a2  jnb r5.0x9,0x0a75b4
0a75a6  jmpr cc_UC,0x0a75a8
0a75a8  LAB_0a75a8: mov r4,#0x1
0a75aa  cmp r4,#0x0
0a75ac  jmpr cc_NE,0x0a75b0
0a75ae  jmpr cc_UC,0x0a75b4
0a75b0  LAB_0a75b0: movb RL4,#0x0
0a75b2  jmpr cc_UC,0x0a75ce
0a75b4  LAB_0a75b4: mov r4,#0x1
0a75b6  mov [-r0],r4
0a75b8  mov r12,#0x12
0a75bc  movbz r13,RL6
0a75be  mov r14,r4
0a75c0  mov r15,r4
0a75c2  calls 0x0ae28c
0a75c6  add r0,#0x2
0a75c8  movb RL4,#0x0
0a75ca  bmov r4.0x0,0xff10.0x6
0a75ce  LAB_0a75ce: movbs r4,RL4
0a75d0  jmpr cc_UC,0x0a75de
0a75d2  LAB_0a75d2: mov r4,0x63d0
0a75d6  mov r5,[r4]
0a75d8  shr r5,#0x8
0a75da  and r5,#0x1
0a75dc  mov r4,r5
0a75de  LAB_0a75de: cmp r4,#0x0
0a75e0  bmovn 0xff10.0x6,0xff10.0x3
0a75e4  bmov 0xfd24.0x1,0xff10.0x6
0a75e8  jmpa cc_UC,0x0a76b6
0a75ec  LAB_0a75ec: jnb 0xfdaa.0xc,0x0a763c
0a75f0  jb 0xfdf4.0xa,0x0a763c
0a75f4  jb 0xfdf4.0x8,0x0a763c
0a75f8  jb 0xfd24.0x0,0x0a763c
0a75fc  jnb 0xfd88.0x5,0x0a763c
0a7600  jb 0xfd24.0xa,0x0a760a
0a7604  bset 0xfd24.0xa
0a7606  movb RL6,#0x0
0a7608  jmpr cc_UC,0x0a7640
0a760a  LAB_0a760a: movb RL6,#0x10
0a760e  mov r4,0xc948
0a7612  jb r4.0xe,0x0a7640
0a7616  mov r5,0xc948
0a761a  jb r5.0x7,0x0a7640
0a761e  mov r2,0xc948
0a7622  jnb r2.0x2,0x0a7640
0a7626  mov r3,0xc948
0a762a  jnb r3.0x1,0x0a7640
0a762e  mov r1,0xc948
0a7632  jnb r1.0x0,0x0a7640
0a7636  movb RL6,#0x11
0a763a  jmpr cc_UC,0x0a7640
0a763c  LAB_0a763c: movb RL6,#0x0
0a763e  bclr 0xfd24.0xa
0a7640  LAB_0a7640: movbz r4,RL6
0a7642  and r4,#0x10
0a7646  ashr r4,#0x4
0a7648  mov r5,0x63d0
0a764c  and r4,#0x1
0a764e  shl r4,#0x4
0a7650  mov r2,[r5]
0a7652  and r2,#0xffef
0a7656  or r2,r4
0a7658  shr r4,#0x4
0a765a  mov [r5],r2
0a765c  cmp r4,#0x0
0a765e  jmpr cc_EQ,0x0a76a0
0a7660  jmpr cc_UC,0x0a7662
0a7662  LAB_0a7662: mov r4,0x63d0
0a7666  mov r5,[r4]
0a7668  jnb r5.0x9,0x0a767e
0a766c  jmpr cc_UC,0x0a766e
0a766e  LAB_0a766e: movbz r4,RL6
0a7670  and r4,#0xf
0a7674  cmp r4,#0x0
0a7676  jmpr cc_NE,0x0a767e
0a7678  jmpr cc_UC,0x0a767a
0a767a  LAB_0a767a: movb RL4,#0x0
0a767c  jmpr cc_UC,0x0a769c
0a767e  LAB_0a767e: mov r4,#0x1
0a7680  mov [-r0],r4
0a7682  mov r12,#0x12
0a7686  movbz r13,RL6
0a7688  movbz r14,0x1718
0a768c  movbz r15,0x176e
0a7690  calls 0x0ae28c
0a7694  add r0,#0x2
0a7696  movb RL4,#0x0
0a7698  bmov r4.0x0,0xff10.0x6
0a769c  LAB_0a769c: movbs r4,RL4
0a769e  jmpr cc_UC,0x0a76ac
0a76a0  LAB_0a76a0: mov r4,0x63d0
0a76a4  mov r5,[r4]
0a76a6  shr r5,#0x8
0a76a8  and r5,#0x1
0a76aa  mov r4,r5
0a76ac  LAB_0a76ac: cmp r4,#0x0
0a76ae  bmovn 0xff10.0x6,0xff10.0x3
0a76b2  bmov 0xfd24.0x1,0xff10.0x6
0a76b6  LAB_0a76b6: mov r4,0x63d0
0a76ba  mov r5,[r4]
0a76bc  shr r5,#0x5
0a76be  and r5,#0x1
0a76c0  cmp r5,#0x0
0a76c2  bmovn 0xff10.0x6,0xff10.0x3
0a76c6  bmov 0xfd24.0x2,0xff10.0x6
0a76ca  mov r6,[r0+]
0a76cc  rets
*/
