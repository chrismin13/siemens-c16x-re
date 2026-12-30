// nvm_boot_restore_mgr @ 0cd912  (434 bytes)

/* Called by sys_app_boot_init (0ddf18): verifies warm RAM & runtime checksums
   (0cdb20/0cdb80/09acec/0e99xx), restores flash NVM block via 0debb4 (0x7620 warm / 0x7632 cold),
   increments 0xE799/0xE79A, runs clear/restore hooks */

void nvm_boot_restore_mgr(void)

{
  char cVar1;
  ushort uVar2;
  
  nvm_diag_check_wrap();
  uVar2 = PSW;
  if ((uVar2 & 0x40) == 0) {
    sys_check_stub_b();
    uVar2 = PSW;
    if ((uVar2 & 0x40) == 0) {
      sys_ram_blk_csum_check();
      uVar2 = PSW;
      if ((uVar2 & 0x40) == 0) {
        sys_check_stub_a();
        uVar2 = PSW;
        if ((uVar2 & 0x40) == 0) {
          nvm_warmram_verify_all();
          uVar2 = PSW;
          if ((uVar2 & 0x40) == 0) {
            sys_rstcnt_a_check_wrap();
            uVar2 = PSW;
            if ((uVar2 & 0x40) == 0) {
              sys_wdm_spi_err_check_wrap();
              uVar2 = PSW;
              if ((uVar2 & 0x40) == 0) {
                nvm_flash_blk_restore(0x122,0x24,0x7620);
                uVar2 = v_mon_flags_fd5c;
                v_mon_flags_fd5c = uVar2 | 0x20;
                if (DAT_0f227a == '\0') {
                  uVar2 = DAT_00fdf8;
                  DAT_00fdf8 = uVar2 & 0xfffd;
                }
                uVar2 = DAT_00fd90;
                if ((((uVar2 & 0x200) == 0) || (uVar2 = DAT_00fd90, (uVar2 & 8) == 0)) &&
                   ((DAT_0f227a == '\0' || (uVar2 = DAT_00fdf8, (uVar2 & 2) != 0)))) {
                  cVar1 = v_nvm_warm_restore_cnt;
                  if (cVar1 != -1) {
                    sys_ram_csum_write_u8(0xe799,cVar1 + '\x01');
                  }
                  uVar2 = DAT_00fd90;
                  if ((uVar2 & 8) == 0) {
                    sys_kam_clear();
                    sys_warm_counters_reset();
                    sys_nvm_adapt_clear_hook();
                  }
                  sys_nvm_post_restore_hook();
                  return;
                }
                sys_warm_reset_init();
                sys_nvm_freeze_clear_hook();
                sys_kam_clear();
                sys_ram_blk_clear();
                sys_warm_counters_reset();
                sys_cold_counters_reset();
                sys_nvm_adapt_clear_hook();
                sys_nvm_dtc_clear_hook();
                sys_nvm_hook_stub();
                sys_ram_blk_csum_init();
                if (DAT_0f227a == '\0') {
                  return;
                }
                uVar2 = DAT_00fdf8;
                DAT_00fdf8 = uVar2 | 2;
                return;
              }
            }
          }
        }
      }
    }
  }
  nvm_flash_blk_restore(0x122,0x24,0x7632);
  sys_warm_reset_init();
  sys_nvm_freeze_clear_hook();
  if (DAT_0f227a == '\0') {
    uVar2 = DAT_00fdf8;
    DAT_00fdf8 = uVar2 & 0xfffd;
  }
  uVar2 = DAT_00fd90;
  if ((uVar2 & 8) != 0) {
    uVar2 = DAT_00fd90;
    if (((uVar2 & 0x200) == 0) && ((DAT_0f227a == '\0' || (uVar2 = DAT_00fdf8, (uVar2 & 2) != 0))))
    {
      nvm_diag_check_wrap();
      uVar2 = PSW;
      if ((uVar2 & 0x40) == 0) {
        sys_check_stub_b();
        uVar2 = PSW;
        if ((uVar2 & 0x40) == 0) {
          sys_ram_blk_csum_check();
          uVar2 = PSW;
          if ((uVar2 & 0x40) == 0) {
            sys_check_stub_a();
            uVar2 = PSW;
            if ((uVar2 & 0x40) == 0) {
              uVar2 = DAT_00fd90;
              if ((uVar2 & 0x40) != 0) {
                cVar1 = v_nvm_cold_restore_cnt;
                if (cVar1 != -1) {
                  sys_ram_csum_write_u8(0xe79a,cVar1 + '\x01');
                }
                sys_nvm_hook_stub();
                return;
              }
              uVar2 = DAT_00fd90;
              if ((uVar2 & 0x80) == 0) {
                return;
              }
              cVar1 = v_nvm_cold_restore_cnt;
              if (cVar1 != -1) {
                sys_ram_csum_write_u8(0xe79a,cVar1 + '\x01');
              }
              sys_nvm_hook_stub();
              sys_nvm_post_restore_hook();
              return;
            }
          }
        }
      }
    }
    sys_kam_clear();
    sys_ram_blk_clear();
    sys_warm_counters_reset();
    sys_cold_counters_reset();
    sys_nvm_adapt_clear_hook();
    sys_nvm_dtc_clear_hook();
    sys_nvm_hook_stub();
    sys_ram_blk_csum_init();
    if (DAT_0f227a == '\0') {
      return;
    }
    uVar2 = DAT_00fdf8;
    DAT_00fdf8 = uVar2 | 2;
    return;
  }
  sys_kam_clear();
  sys_ram_blk_clear();
  sys_warm_counters_reset();
  sys_cold_counters_reset();
  sys_nvm_adapt_clear_hook();
  sys_nvm_dtc_clear_wrap();
  sys_nvm_hook_stub();
  sys_ram_blk_csum_init();
  return;
}


/* ---- disassembly ----
0cd912  calls 0x0cdb80
0cd916  jb 0xff10.0x6,0x0cd9dc
0cd91a  calls 0x0e99ca
0cd91e  jb 0xff10.0x6,0x0cd9dc
0cd922  calls 0x09acec
0cd926  jb 0xff10.0x6,0x0cd9dc
0cd92a  calls 0x0e99b6
0cd92e  jb 0xff10.0x6,0x0cd9dc
0cd932  calls 0x0cdb20
0cd936  jb 0xff10.0x6,0x0cd9dc
0cd93a  calls 0x0e99ce
0cd93e  jb 0xff10.0x6,0x0cd9dc
0cd942  calls 0x0e99ba
0cd946  jb 0xff10.0x6,0x0cd9dc
0cd94a  mov r12,#0x122
0cd94e  mov r13,#0x24
0cd952  mov r14,#0x7620
0cd956  calls 0x0debb4
0cd95a  bset 0xfd5c.0x5
0cd95c  movb RL4,0x227a
0cd960  cmpb RL4,#0x0
0cd962  jmpr cc_NE,0x0cd966
0cd964  bclr 0xfdf8.0x1
0cd966  LAB_0cd966: jnb 0xfd90.0x9,0x0cd96e
0cd96a  jb 0xfd90.0x3,0x0cd97a
0cd96e  LAB_0cd96e: movb RL4,0x227a
0cd972  cmpb RL4,#0x0
0cd974  jmpr cc_EQ,0x0cd9b0
0cd976  jb 0xfdf8.0x1,0x0cd9b0
0cd97a  LAB_0cd97a: calls 0x0e99e8
0cd97e  calls 0x0ddee4
0cd982  calls 0x09ad2c
0cd986  calls 0x09ad12
0cd98a  calls 0x0e9a02
0cd98e  calls 0x0e99de
0cd992  calls 0x0dde54
0cd996  calls 0x0ddec8
0cd99a  calls 0x0ddec6
0cd99e  calls 0x09ad02
0cd9a2  movb RL4,0x227a
0cd9a6  cmpb RL4,#0x0
0cd9a8  jmpa cc_EQ,0x0cdac2
0cd9ac  bset 0xfdf8.0x1
0cd9ae  rets
0cd9b0  LAB_0cd9b0: movb RL4,0xe799
0cd9b4  cmpb RL4,#0xff
0cd9b8  jmpr cc_EQ,0x0cd9c6
0cd9ba  mov r12,#0xe799
0cd9be  addb RL4,#0x1
0cd9c0  movbz r13,RL4
0cd9c2  calls 0x09aa26
0cd9c6  LAB_0cd9c6: jb 0xfd90.0x3,0x0cd9d6
0cd9ca  calls 0x09ad2c
0cd9ce  calls 0x0e9a02
0cd9d2  calls 0x0dde54
0cd9d6  LAB_0cd9d6: calls 0x0ddf12
0cd9da  rets
0cd9dc  LAB_0cd9dc: mov r12,#0x122
0cd9e0  mov r13,#0x24
0cd9e4  mov r14,#0x7632
0cd9e8  calls 0x0debb4
0cd9ec  calls 0x0e99e8
0cd9f0  calls 0x0ddee4
0cd9f4  movb RL4,0x227a
0cd9f8  cmpb RL4,#0x0
0cd9fa  jmpr cc_NE,0x0cd9fe
0cd9fc  bclr 0xfdf8.0x1
0cd9fe  LAB_0cd9fe: jb 0xfd90.0x3,0x0cda24
0cda02  calls 0x09ad2c
0cda06  calls 0x09ad12
0cda0a  calls 0x0e9a02
0cda0e  calls 0x0e99de
0cda12  calls 0x0dde54
0cda16  calls 0x0ddede
0cda1a  calls 0x0ddec6
0cda1e  calls 0x09ad02
0cda22  rets
0cda24  LAB_0cda24: jb 0xfd90.0x9,0x0cda54
0cda28  movb RL4,0x227a
0cda2c  cmpb RL4,#0x0
0cda2e  jmpr cc_EQ,0x0cda34
0cda30  jnb 0xfdf8.0x1,0x0cda54
0cda34  LAB_0cda34: calls 0x0cdb80
0cda38  jb 0xff10.0x6,0x0cda54
0cda3c  calls 0x0e99ca
0cda40  jb 0xff10.0x6,0x0cda54
0cda44  calls 0x09acec
0cda48  jb 0xff10.0x6,0x0cda54
0cda4c  calls 0x0e99b6
0cda50  jnb 0xff10.0x6,0x0cda80
0cda54  LAB_0cda54: calls 0x09ad2c
0cda58  calls 0x09ad12
0cda5c  calls 0x0e9a02
0cda60  calls 0x0e99de
0cda64  calls 0x0dde54
0cda68  calls 0x0ddec8
0cda6c  calls 0x0ddec6
0cda70  calls 0x09ad02
0cda74  movb RL4,0x227a
0cda78  cmpb RL4,#0x0
0cda7a  jmpr cc_EQ,0x0cdac2
0cda7c  bset 0xfdf8.0x1
0cda7e  rets
0cda80  LAB_0cda80: jnb 0xfd90.0x6,0x0cdaa0
0cda84  movb RL4,0xe79a
0cda88  cmpb RL4,#0xff
0cda8c  jmpr cc_EQ,0x0cda9a
0cda8e  mov r12,#0xe79a
0cda92  addb RL4,#0x1
0cda94  movbz r13,RL4
0cda96  calls 0x09aa26
0cda9a  LAB_0cda9a: calls 0x0ddec6
0cda9e  rets
0cdaa0  LAB_0cdaa0: jnb 0xfd90.0x7,0x0cdac2
0cdaa4  movb RL4,0xe79a
0cdaa8  cmpb RL4,#0xff
0cdaac  jmpr cc_EQ,0x0cdaba
0cdaae  mov r12,#0xe79a
0cdab2  addb RL4,#0x1
0cdab4  movbz r13,RL4
0cdab6  calls 0x09aa26
0cdaba  LAB_0cdaba: calls 0x0ddec6
0cdabe  calls 0x0ddf12
0cdac2  LAB_0cdac2: rets
*/
