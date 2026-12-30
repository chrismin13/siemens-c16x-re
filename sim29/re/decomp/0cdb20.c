// nvm_warmram_verify_all @ 0cdb20  (96 bytes)

/* Called by nvm_boot_restore_mgr (0cd912): sequentially runs all 11 warm-RAM/NVRAM complement
   verifiers (0b528a..09b004), returning PSW.USR0=1 on any corruption */

void nvm_warmram_verify_all(void)

{
  ushort uVar1;
  
  imm_sec_integrity_chk();
  uVar1 = PSW;
  if ((uVar1 & 0x40) == 0) {
    ac_pulse_flag_check();
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) {
      sens_vref_nvram_check();
      uVar1 = PSW;
      if ((uVar1 & 0x40) == 0) {
        sens_pedal_latch_verify();
        uVar1 = PSW;
        if ((uVar1 & 0x40) == 0) {
          thr_tps_warmram_verify();
          uVar1 = PSW;
          if ((uVar1 & 0x40) == 0) {
            sens_ect_warmram_verify();
            uVar1 = PSW;
            if ((uVar1 & 0x40) == 0) {
              mon_limp_rpm_cap_verify();
              uVar1 = PSW;
              if ((uVar1 & 0x40) == 0) {
                mon_freeze_nvram_check();
                uVar1 = PSW;
                if ((uVar1 & 0x40) == 0) {
                  alt_lamp_redund_check();
                  uVar1 = PSW;
                  if ((uVar1 & 0x40) == 0) {
                    odo_triple_check();
                    uVar1 = PSW;
                    if ((uVar1 & 0x40) == 0) {
                      sys_adapt_reset_flag_check();
                      uVar1 = PSW;
                      if ((uVar1 & 0x40) == 0) {
                        uVar1 = PSW;
                        PSW = uVar1 & 0xffbf;
                        return;
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
  return;
}


/* ---- disassembly ----
0cdb20  calls 0x0b528a
0cdb24  jb 0xff10.0x6,0x0cdb78
0cdb28  calls 0x09cbcc
0cdb2c  jb 0xff10.0x6,0x0cdb78
0cdb30  calls 0x0db130
0cdb34  jb 0xff10.0x6,0x0cdb78
0cdb38  calls 0x0d0912
0cdb3c  jb 0xff10.0x6,0x0cdb78
0cdb40  calls 0x0d7156
0cdb44  jb 0xff10.0x6,0x0cdb78
0cdb48  calls 0x0d392a
0cdb4c  jb 0xff10.0x6,0x0cdb78
0cdb50  calls 0x0cd8fa
0cdb54  jb 0xff10.0x6,0x0cdb78
0cdb58  calls 0x094b38
0cdb5c  jb 0xff10.0x6,0x0cdb78
0cdb60  calls 0x09e402
0cdb64  jb 0xff10.0x6,0x0cdb78
0cdb68  calls 0x0ab5bc
0cdb6c  jb 0xff10.0x6,0x0cdb78
0cdb70  calls 0x09b004
0cdb74  jnb 0xff10.0x6,0x0cdb7c
0cdb78  LAB_0cdb78: bset 0xff10.0x6
0cdb7a  rets
0cdb7c  LAB_0cdb7c: bclr 0xff10.0x6
0cdb7e  rets
*/
