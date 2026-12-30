// crk_diag_evt05_teeth @ 0ab12c  (480 bytes)

/* Event bit 5 (sys_evt05_crk_cam_err 0de1ec): diagnoses crank tooth error bytes 0xF962 (DTC 0x16
   tooth count -> 0xFD2C.3; DTC 0x15 >2 misses -> 0xFD2C.4) and sync loss (DTC 0x14 -> 0xFD2C.2);
   updates 0xFD2C.6 & limp flag */

void crk_diag_evt05_teeth(void)

{
  char cVar1;
  short sVar2;
  byte bVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  
  crk_diag_inhibit_evt_sync();
  uVar6 = DAT_00fdaa;
  if (((((uVar6 & 0x1000) == 0) || (uVar6 = v_cam_crk_flags, (uVar6 & 0x200) != 0)) ||
      (uVar6 = v_crk_sync_flags, (uVar6 & 0x200) == 0)) ||
     (uVar6 = v_mon_flags_fd2c, (uVar6 & 0x100) != 0)) {
    uVar6 = 0;
  }
  else {
    uVar6 = 0x10;
    sVar2 = DAT_00f962;
    if (sVar2 != 0) {
      cVar1 = DAT_00f962._0_1_;
      if (cVar1 == '\0') {
        cVar1 = DAT_00f962._1_1_;
        if (cVar1 != '\0') {
          uVar6 = 0x12;
        }
      }
      else {
        uVar6 = 0x11;
      }
    }
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_0923f8 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_0923f8 & 0x3fff) + 0xf0000) & 0xffef | (uVar6 >> 4) << 4;
  if ((uVar6 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_0923f8 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar6 & 0xf) != 0)))) {
    obd_fault_report_deb(0x16,uVar6,DAT_0f171d,DAT_0f1773,1);
  }
  uVar6 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
  uVar5 = PSW;
  uVar6 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar6 & 0xfff7 | ((uVar5 & 0x40) >> 6) << 3;
  uVar6 = DAT_00fdaa;
  if ((((uVar6 & 0x1000) == 0) || (uVar6 = v_cam_crk_flags, (uVar6 & 0x200) != 0)) ||
     (uVar6 = v_mon_flags_fd2c, (uVar6 & 0x80) != 0)) {
    uVar6 = 0;
  }
  else {
    uVar6 = 0x10;
    sVar2 = DAT_00f962;
    if ((sVar2 != 0) && (bVar3 = DAT_00f962._1_1_, 2 < bVar3)) {
      uVar6 = 0x11;
    }
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_0923ee & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_0923ee & 0x3fff) + 0xf0000) & 0xffef | (uVar6 >> 4) << 4;
  if ((uVar6 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_0923ee & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar6 & 0xf) != 0)))) {
    obd_fault_report_deb(0x15,uVar6,DAT_0f171c,DAT_0f1772,1);
  }
  uVar4 = PSW;
  uVar6 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
  uVar4 = v_mon_flags_fd2c;
  uVar5 = PSW;
  uVar6 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar6 & 0xffef | ((uVar5 & 0x40) >> 6) << 4;
  uVar6 = DAT_00fdaa;
  if ((((uVar6 & 0x1000) == 0) || (uVar6 = v_cam_crk_flags, (uVar6 & 0x200) != 0)) ||
     (uVar6 = v_mon_flags_fd2c, (uVar6 & 0x200) != 0)) {
    uVar6 = 0;
  }
  else {
    uVar6 = 0x10;
    uVar5 = v_cam_crk_flags;
    if ((uVar5 & 0x800) != 0) {
      uVar6 = v_cam_crk_flags;
      if ((uVar6 & 0x2000) == 0) {
        uVar6 = 0x12;
      }
      else {
        uVar6 = 0x11;
      }
      uVar6 = uVar6 | 0x60;
    }
    uVar5 = v_crk_sync_flags;
    if ((uVar5 & 0x200) != 0) {
      uVar6 = 0x30;
    }
  }
  obd_fault_report_imm(0x14,uVar6,1);
  uVar5 = PSW;
  uVar6 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar6 & 0xfffb | ((uVar5 & 0x40) >> 6) << 2;
  uVar6 = v_mon_flags_fd2c;
  if ((((uVar6 & 0x10) == 0) && (uVar6 = v_mon_flags_fd2c, (uVar6 & 8) == 0)) &&
     ((uVar6 = v_mon_flags_fd2c, (uVar6 & 4) == 0 &&
      (uVar6 = v_sys_cfg_flags, (uVar6 & 0x4000) == 0)))) {
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf;
  }
  else {
    uVar6 = PSW;
    PSW = uVar6 | 0x40;
  }
  uVar5 = PSW;
  uVar6 = v_mon_flags_fd2c;
  v_mon_flags_fd2c = uVar6 & 0xffbf | uVar5 & 0x40;
  uVar6 = v_mon_flags_fd2c;
  if ((((uVar6 & 0x10) == 0) && (uVar6 = v_mon_flags_fd2c, (uVar6 & 4) == 0)) ||
     (c_ckp_limp_bypass != '\0')) {
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf;
  }
  else {
    uVar6 = PSW;
    PSW = uVar6 | 0x40;
  }
  uVar4 = v_cam_crk_flags;
  uVar5 = PSW;
  uVar6 = v_cam_crk_flags;
  v_cam_crk_flags = uVar6 & 0xfbff | ((uVar5 & 0x40) >> 6) << 10;
  return;
}


/* ---- disassembly ----
0ab12c  mov [-r0],r9
0ab12e  mov [-r0],r8
0ab130  mov [-r0],r7
0ab132  calls 0x0ab46a
0ab136  jnb 0xfdaa.0xc,0x0ab16e
0ab13a  jb 0xfda6.0x9,0x0ab16e
0ab13e  jnb 0xfdd4.0x9,0x0ab16e
0ab142  jb 0xfd2c.0x8,0x0ab16e
0ab146  mov r9,#0x10
0ab14a  mov r4,0xf962
0ab14e  cmp r4,#0x0
0ab150  jmpr cc_EQ,0x0ab170
0ab152  movb RL4,0xf962
0ab156  cmpb RL4,#0x0
0ab158  jmpr cc_ULE,0x0ab160
0ab15a  mov r9,#0x11
0ab15e  jmpr cc_UC,0x0ab170
0ab160  LAB_0ab160: movb RL4,0xf963
0ab164  cmpb RL4,#0x0
0ab166  jmpr cc_ULE,0x0ab170
0ab168  mov r9,#0x12
0ab16c  jmpr cc_UC,0x0ab170
0ab16e  LAB_0ab16e: mov r9,#0x0
0ab170  LAB_0ab170: mov r4,#0x10
0ab174  and r4,r9
0ab176  shr r4,#0x4
0ab178  mov r5,0x63f8
0ab17c  and r4,#0x1
0ab17e  shl r4,#0x4
0ab180  mov r2,[r5]
0ab182  and r2,#0xffef
0ab186  or r2,r4
0ab188  shr r4,#0x4
0ab18a  mov [r5],r2
0ab18c  cmp r4,#0x0
0ab18e  jmpr cc_EQ,0x0ab1ce
0ab190  jmpr cc_UC,0x0ab192
0ab192  LAB_0ab192: mov r4,0x63f8
0ab196  mov r5,[r4]
0ab198  jnb r5.0x9,0x0ab1ac
0ab19c  jmpr cc_UC,0x0ab19e
0ab19e  LAB_0ab19e: mov r4,#0xf
0ab1a0  and r4,r9
0ab1a2  cmp r4,#0x0
0ab1a4  jmpr cc_NE,0x0ab1ac
0ab1a6  jmpr cc_UC,0x0ab1a8
0ab1a8  LAB_0ab1a8: movb RL4,#0x0
0ab1aa  jmpr cc_UC,0x0ab1ca
0ab1ac  LAB_0ab1ac: mov r4,#0x1
0ab1ae  mov [-r0],r4
0ab1b0  mov r12,#0x16
0ab1b4  mov r13,r9
0ab1b6  movbz r14,0x171d
0ab1ba  movbz r15,0x1773
0ab1be  calls 0x0ae28c
0ab1c2  add r0,#0x2
0ab1c4  movb RL4,#0x0
0ab1c6  bmov r4.0x0,0xff10.0x6
0ab1ca  LAB_0ab1ca: movbs r4,RL4
0ab1cc  jmpr cc_UC,0x0ab1da
0ab1ce  LAB_0ab1ce: mov r4,0x63f8
0ab1d2  mov r5,[r4]
0ab1d4  shr r5,#0x8
0ab1d6  and r5,#0x1
0ab1d8  mov r4,r5
0ab1da  LAB_0ab1da: cmp r4,#0x0
0ab1dc  bmovn 0xff10.0x6,0xff10.0x3
0ab1e0  bmov 0xfd2c.0x3,0xff10.0x6
0ab1e4  jnb 0xfdaa.0xc,0x0ab20a
0ab1e8  jb 0xfda6.0x9,0x0ab20a
0ab1ec  jb 0xfd2c.0x7,0x0ab20a
0ab1f0  mov r7,#0x10
0ab1f4  mov r4,0xf962
0ab1f8  cmp r4,#0x0
0ab1fa  jmpr cc_EQ,0x0ab20c
0ab1fc  movb RL4,0xf963
0ab200  cmpb RL4,#0x2
0ab202  jmpr cc_ULE,0x0ab20c
0ab204  mov r7,#0x11
0ab208  jmpr cc_UC,0x0ab20c
0ab20a  LAB_0ab20a: mov r7,#0x0
0ab20c  LAB_0ab20c: mov r4,#0x10
0ab210  and r4,r7
0ab212  shr r4,#0x4
0ab214  mov r5,0x63ee
0ab218  and r4,#0x1
0ab21a  shl r4,#0x4
0ab21c  mov r2,[r5]
0ab21e  and r2,#0xffef
0ab222  or r2,r4
0ab224  shr r4,#0x4
0ab226  mov [r5],r2
0ab228  cmp r4,#0x0
0ab22a  jmpr cc_EQ,0x0ab26a
0ab22c  jmpr cc_UC,0x0ab22e
0ab22e  LAB_0ab22e: mov r4,0x63ee
0ab232  mov r5,[r4]
0ab234  jnb r5.0x9,0x0ab248
0ab238  jmpr cc_UC,0x0ab23a
0ab23a  LAB_0ab23a: mov r4,#0xf
0ab23c  and r4,r7
0ab23e  cmp r4,#0x0
0ab240  jmpr cc_NE,0x0ab248
0ab242  jmpr cc_UC,0x0ab244
0ab244  LAB_0ab244: movb RL4,#0x0
0ab246  jmpr cc_UC,0x0ab266
0ab248  LAB_0ab248: mov r4,#0x1
0ab24a  mov [-r0],r4
0ab24c  mov r12,#0x15
0ab250  mov r13,r7
0ab252  movbz r14,0x171c
0ab256  movbz r15,0x1772
0ab25a  calls 0x0ae28c
0ab25e  add r0,#0x2
0ab260  movb RL4,#0x0
0ab262  bmov r4.0x0,0xff10.0x6
0ab266  LAB_0ab266: movbs r4,RL4
0ab268  jmpr cc_UC,0x0ab276
0ab26a  LAB_0ab26a: mov r4,0x63ee
0ab26e  mov r5,[r4]
0ab270  shr r5,#0x8
0ab272  and r5,#0x1
0ab274  mov r4,r5
0ab276  LAB_0ab276: cmp r4,#0x0
0ab278  bmovn 0xff10.0x6,0xff10.0x3
0ab27c  bmov 0xfd2c.0x4,0xff10.0x6
0ab280  jnb 0xfdaa.0xc,0x0ab2b0
0ab284  jb 0xfda6.0x9,0x0ab2b0
0ab288  jb 0xfd2c.0x9,0x0ab2b0
0ab28c  mov r8,#0x10
0ab290  jnb 0xfda6.0xb,0x0ab2a6
0ab294  jnb 0xfda6.0xd,0x0ab29e
0ab298  mov r8,#0x11
0ab29c  jmpr cc_UC,0x0ab2a2
0ab29e  LAB_0ab29e: mov r8,#0x12
0ab2a2  LAB_0ab2a2: or r8,#0x60
0ab2a6  LAB_0ab2a6: jnb 0xfdd4.0x9,0x0ab2b2
0ab2aa  mov r8,#0x30
0ab2ae  jmpr cc_UC,0x0ab2b2
0ab2b0  LAB_0ab2b0: mov r8,#0x0
0ab2b2  LAB_0ab2b2: mov r12,#0x14
0ab2b6  mov r13,r8
0ab2b8  mov r14,#0x1
0ab2ba  calls 0x0ae4fc
0ab2be  bmov 0xfd2c.0x2,0xff10.0x6
0ab2c2  jb 0xfd2c.0x4,0x0ab2da
0ab2c6  jmpr cc_UC,0x0ab2c8
0ab2c8  LAB_0ab2c8: jb 0xfd2c.0x3,0x0ab2da
0ab2cc  jmpr cc_UC,0x0ab2ce
0ab2ce  LAB_0ab2ce: jb 0xfd2c.0x2,0x0ab2da
0ab2d2  jmpr cc_UC,0x0ab2d4
0ab2d4  LAB_0ab2d4: jb 0xfdf4.0xe,0x0ab2da
0ab2d8  jmpr cc_UC,0x0ab2de
0ab2da  LAB_0ab2da: bset 0xff10.0x6
0ab2dc  jmpr cc_UC,0x0ab2e0
0ab2de  LAB_0ab2de: bclr 0xff10.0x6
0ab2e0  LAB_0ab2e0: bmov 0xfd2c.0x6,0xff10.0x6
0ab2e4  jb 0xfd2c.0x4,0x0ab2f0
0ab2e8  jmpr cc_UC,0x0ab2ea
0ab2ea  LAB_0ab2ea: jb 0xfd2c.0x2,0x0ab2f0
0ab2ee  jmpr cc_UC,0x0ab2fe
0ab2f0  LAB_0ab2f0: movb RL4,0x225e
0ab2f4  cmpb RL4,#0x0
0ab2f6  jmpr cc_EQ,0x0ab2fa
0ab2f8  jmpr cc_UC,0x0ab2fe
0ab2fa  LAB_0ab2fa: bset 0xff10.0x6
0ab2fc  jmpr cc_UC,0x0ab300
0ab2fe  LAB_0ab2fe: bclr 0xff10.0x6
0ab300  LAB_0ab300: bmov 0xfda6.0xa,0xff10.0x6
0ab304  mov r7,[r0+]
0ab306  mov r8,[r0+]
0ab308  mov r9,[r0+]
0ab30a  rets
*/
