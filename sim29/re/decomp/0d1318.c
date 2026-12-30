// sys_task_18_powerdown @ 0d1318  (248 bytes)

/* Task 0x18 (100 ms ECU after-run / power-down manager): polls 6 after-run busy locks into
   0xF3F8/0xE3BE, runs settle 0xF6D8=0xF1F1A, calls sys_wdm_flash_entry (0e775c),
   sys_rst_fallback_clear (09a3cc), io_kl15_wait_off (0e88e4), disables IRQ, runs
   sys_powerdown_hooks (0d1460 -> NVM save), drops P6.6 main relay, calls 0e832e and SRST */

void sys_task_18_powerdown(void)

{
  short sVar1;
  ushort uVar2;
  char cVar3;
  bool bVar4;
  undefined1 uVar5;
  
  bVar4 = false;
  uVar2 = DAT_00fd9e;
  if (((uVar2 & 4) != 0) || (uVar2 = DAT_00fd92, (uVar2 & 0x80) != 0)) {
    uVar2 = DAT_00fd92;
    if (((uVar2 & 0x80) == 0) &&
       ((uVar2 = v_mon_ped_flags2, (uVar2 & 0x20) == 0 &&
        (uVar2 = v_mon_ped_flags2, (uVar2 & 0x10) == 0)))) {
      uVar2 = v_mon_ped_flags2;
      if ((uVar2 & 8) == 0) {
        uVar2 = v_pwrdn_settle_tmr;
        if (uVar2 < 2) {
          cVar3 = v_nvm_lock_cnt;
          if (cVar3 == '\0') {
            bVar4 = true;
          }
        }
        else {
          v_pwrdn_settle_tmr = uVar2 - 1;
        }
      }
      else {
        uVar5 = v_nvm_lock_cnt;
        uVar5 = lib_sub_sat_u8(uVar5,DAT_00f3f8);
        v_nvm_lock_cnt = uVar5;
        uVar2 = v_fan_flags_fd26;
        DAT_00f3f8 = (uVar2 & 8) == 0;
        uVar2 = v_can_rx_flags_b;
        if ((uVar2 & 0x20) != 0) {
          DAT_00f3f8 = DAT_00f3f8 + '\x01';
        }
        cVar3 = v_alt_pwm1_off_cnt;
        if (cVar3 != '\0') {
          DAT_00f3f8 = DAT_00f3f8 + '\x01';
        }
        uVar2 = DAT_00fd76;
        if ((uVar2 & 0x10) != 0) {
          DAT_00f3f8 = DAT_00f3f8 + '\x01';
        }
        uVar2 = v_cam_flags_b;
        if ((uVar2 & 0x400) != 0) {
          DAT_00f3f8 = DAT_00f3f8 + '\x01';
        }
        uVar2 = v_eng_state_flags;
        if ((uVar2 & 0x100) == 0) {
          DAT_00f3f8 = DAT_00f3f8 + '\x01';
        }
        cVar3 = v_nvm_lock_cnt;
        v_nvm_lock_cnt = cVar3 + DAT_00f3f8;
        cVar3 = v_nvm_lock_cnt;
        if (cVar3 == '\0') {
          v_pwrdn_settle_tmr = c_pwrdn_settle_t;
          uVar2 = v_mon_ped_flags2;
          v_mon_ped_flags2 = uVar2 & 0xfff7;
        }
      }
    }
    else {
      bVar4 = true;
    }
    if (bVar4) {
      sys_wdm_flash_entry();
      sVar1 = v_wdm_flash_st;
      if (sVar1 == 1) {
        uVar2 = DAT_00fd92;
        DAT_00fd92 = uVar2 | 0x80;
        v_tmr_100ms_1_pwrdn = 1;
      }
      else {
        sys_rst_fallback_clear();
        sys_powerdown_hold();
        uVar2 = v_mon_ped_flags2;
        v_mon_ped_flags2 = uVar2 & 0xfffb;
        uVar2 = v_mon_ped_flags2;
        v_mon_ped_flags2 = uVar2 & 0xfffd;
        uVar2 = PSW;
        PSW = uVar2 & 0xf7ff;
        sys_powerdown_hooks();
        uVar2 = DAT_00fd9c;
        DAT_00fd9c = uVar2 & 0xfffd;
        uVar2 = DAT_00fd9c;
        if ((uVar2 & 1) == 0) {
          uVar2 = P6;
          P6 = uVar2 & 0xffbf;
        }
        io_kl15_wait_off();
        __software_reset();
      }
    }
    else {
      v_tmr_100ms_1_pwrdn = 1;
    }
  }
  return;
}


/* ---- disassembly ----
0d1318  mov [-r0],r6
0d131a  movb RL6,#0x0
0d131c  jb 0xfd9e.0x2,0x0d1328
0d1320  jb 0xfd92.0x7,0x0d1328
0d1324  jmpa cc_UC,0x0d140c
0d1328  LAB_0d1328: jb 0xfd92.0x7,0x0d13be
0d132c  jb 0xfd66.0x5,0x0d13be
0d1330  jb 0xfd66.0x4,0x0d13be
0d1334  jnb 0xfd66.0x3,0x0d13a2
0d1338  movbz r12,0xe3be
0d133c  movbz r13,0xf3f8
0d1340  calls 0x099064
0d1344  movb 0xe3be,RL4
0d1348  movb 0xf3f8,0xff1c
0d134c  jb 0xfd26.0x3,0x0d1356
0d1350  movb RL5,#0x1
0d1352  movb 0xf3f8,RL5
0d1356  LAB_0d1356: mov r4,0xc948
0d135a  jnb r4.0x5,0x0d1362
0d135e  subb 0xf3f8,0xff1e
0d1362  LAB_0d1362: movb RL4,0xe025
0d1366  cmpb RL4,#0x0
0d1368  jmpr cc_EQ,0x0d136e
0d136a  subb 0xf3f8,0xff1e
0d136e  LAB_0d136e: jnb 0xfd76.0x4,0x0d1376
0d1372  subb 0xf3f8,0xff1e
0d1376  LAB_0d1376: jnb 0xfd42.0xa,0x0d137e
0d137a  subb 0xf3f8,0xff1e
0d137e  LAB_0d137e: jb 0xfd30.0x8,0x0d1386
0d1382  subb 0xf3f8,0xff1e
0d1386  LAB_0d1386: movb RL4,0xf3f8
0d138a  addb 0xe3be,RL4
0d138e  movb RL5,0xe3be
0d1392  cmpb RL5,#0x0
0d1394  jmpr cc_NE,0x0d13c0
0d1396  mov r4,0x1f1a
0d139a  mov 0xf6d8,r4
0d139e  bclr 0xfd66.0x3
0d13a0  jmpr cc_UC,0x0d13c0
0d13a2  LAB_0d13a2: mov r4,0xf6d8
0d13a6  cmp r4,#0x1
0d13a8  jmpr cc_ULE,0x0d13b2
0d13aa  sub r4,#0x1
0d13ac  mov 0xf6d8,r4
0d13b0  jmpr cc_UC,0x0d13c0
0d13b2  LAB_0d13b2: movb RL4,0xe3be
0d13b6  cmpb RL4,#0x0
0d13b8  jmpr cc_NE,0x0d13c0
0d13ba  movb RL6,#0x1
0d13bc  jmpr cc_UC,0x0d13c0
0d13be  LAB_0d13be: movb RL6,#0x1
0d13c0  LAB_0d13c0: cmpb RL6,#0x0
0d13c2  jmpr cc_EQ,0x0d13dc
0d13c4  calls 0x0e775c
0d13c8  mov r4,0xc0ba
0d13cc  cmp r4,#0x1
0d13ce  jmpr cc_NE,0x0d13e6
0d13d0  bset 0xfd92.0x7
0d13d2  mov r5,#0x1
0d13d4  mov 0xf808,r5
0d13d8  jmpa cc_UC,0x0d140c
0d13dc  LAB_0d13dc: mov r4,#0x1
0d13de  mov 0xf808,r4
0d13e2  jmpa cc_UC,0x0d140c
0d13e6  LAB_0d13e6: calls 0x09a3cc
0d13ea  calls 0x0e88e4
0d13ee  bclr 0xfd66.0x2
0d13f0  bclr 0xfd66.0x1
0d13f2  bclr 0xff10.0xb
0d13f4  nop
0d13f6  nop
0d13f8  calls 0x0d1460
0d13fc  bclr 0xfd9c.0x1
0d13fe  jb 0xfd9c.0x0,0x0d1404
0d1402  bclr 0xffcc.0x6
0d1404  LAB_0d1404: calls 0x0e832e
0d1408  srst
0d140c  LAB_0d140c: mov r6,[r0+]
0d140e  rets
*/
