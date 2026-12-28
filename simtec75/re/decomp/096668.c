// sys_scheduler @ 096668  (4782 bytes)

/* WARNING: Removing unreachable block (ram,0x096702) */
/* main loop: 3 FIFO run queues (Q1 0xCE13, Q2 0xCE53, Q3 0xCE93, 64 each), 5 ms tick fd96.13 from
   CC26 ISR, /2 10 ms (0xCED4, WDT service, 094174, 0dbaf4), /20 100 ms (0xCED5, CPU load), /200 1 s
   (0xF990); 4 software timer groups; event bits 0xFDF4; idle hook 0dbb10 */

void sys_scheduler(void)

{
  ushort uVar1;
  char cVar2;
  byte bVar3;
  short sVar4;
  
  do {
    if ((v_sys_flags & 0x2000) != 0) {
      v_sys_flags = v_sys_flags & 0xdfff;
      (&v_sched_q1)[v_sched_q1_wr] = 0x42;
      v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
      if (v_sched_q1_wr == v_sched_q1_rd) {
        v_sys_flags = v_sys_flags | 0x400;
        v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
      }
      (&v_sched_q2)[v_sched_q2_wr] = 6;
      v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
      if (v_sched_q2_wr == v_sched_q2_rd) {
        v_sys_flags = v_sys_flags | 0x800;
        v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
      }
      if ((DAT_0735ee != 0) && (DAT_0735ee = DAT_0735ee + -1, DAT_0735ee == 0)) {
        DAT_0735ee = 0;
        sys_call_far_r4r5();
      }
      v_sched_div10ms = v_sched_div10ms + -1;
      if (v_sched_div10ms == '\0') {
        v_sched_div10ms = '\x02';
        WDTCON = 0xea01;
        __service_watchdog();
        io_adc_mux_step();
        obd_p0606_check();
        v_sys_flags = v_sys_flags | 0x80;
        (&v_sched_q1)[v_sched_q1_wr] = 0x22;
        v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
        if (v_sched_q1_wr == v_sched_q1_rd) {
          v_sys_flags = v_sys_flags | 0x400;
          v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
        }
        if (v_startup_cnt == '\0') {
          (&v_sched_q1)[v_sched_q1_wr] = 0x32;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x57;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x58;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
        }
        else {
          if ((v_pwr_flags & 0x800) != 0) {
            v_startup_cnt = v_startup_cnt + -1;
          }
          cVar2 = sys_kl15_on_check();
          if ((cVar2 != '\0') || (v_startup_cnt == '\0')) {
            v_startup_cnt = '\0';
            v_sys_mode = v_sys_mode & 0xf7;
            v_swtmr_10ms_20 = 4;
            sys_l2_mon_arm();
          }
        }
        (&v_sched_q1)[v_sched_q1_wr] = 0x1f;
        v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
        if (v_sched_q1_wr == v_sched_q1_rd) {
          v_sys_flags = v_sys_flags | 0x400;
          v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
        }
        (&v_sched_q1)[v_sched_q1_wr] = 0x3d;
        v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
        if (v_sched_q1_wr == v_sched_q1_rd) {
          v_sys_flags = v_sys_flags | 0x400;
          v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
        }
        (&v_sched_q1)[v_sched_q1_wr] = 0x43;
        v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
        if (v_sched_q1_wr == v_sched_q1_rd) {
          v_sys_flags = v_sys_flags | 0x400;
          v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
        }
        (&v_sched_q1)[v_sched_q1_wr] = 0x3e;
        v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
        if (v_sched_q1_wr == v_sched_q1_rd) {
          v_sys_flags = v_sys_flags | 0x400;
          v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
        }
        if ((v_app_flags & 8) != 0) {
          (&v_sched_q2)[v_sched_q2_wr] = 0x80;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x81;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x82;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x83;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x84;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x85;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x86;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x87;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x88;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0xf;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x31;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x70;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x2b;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x62;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x2a;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x33;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x30;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x4e;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x4f;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x13;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x45;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          if ((v_crk_flags & 0x40) == 0) {
            (&v_sched_q2)[v_sched_q2_wr] = 0x23;
            v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
            if (v_sched_q2_wr == v_sched_q2_rd) {
              v_sys_flags = v_sys_flags | 0x800;
              v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
            }
            v_seg_cyl = (v_seg_cyl + 1U) - (v_seg_cyl + 1U & 0xfc);
            ccp_daq_send_list(v_seg_cyl);
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x24;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 99;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x77;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
        }
        (&v_sched_q1)[v_sched_q1_wr] = 0x5f;
        v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
        if (v_sched_q1_wr == v_sched_q1_rd) {
          v_sys_flags = v_sys_flags | 0x400;
          v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
        }
        (&v_sched_q1)[v_sched_q1_wr] = 0x5e;
        v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
        if (v_sched_q1_wr == v_sched_q1_rd) {
          v_sys_flags = v_sys_flags | 0x400;
          v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
        }
        (&v_sched_q1)[v_sched_q1_wr] = 0x5d;
        v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
        if (v_sched_q1_wr == v_sched_q1_rd) {
          v_sys_flags = v_sys_flags | 0x400;
          v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 0x60;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 0x72;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q2)[v_sched_q2_wr] = 0x73;
        v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
        if (v_sched_q2_wr == v_sched_q2_rd) {
          v_sys_flags = v_sys_flags | 0x800;
          v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x68;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x69;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        bVar3 = 0;
        do {
          uVar1 = (ushort)bVar3 * 2 - 0xa10;
          sVar4 = *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000);
          if (sVar4 != 0) {
            sVar4 = sVar4 + -1;
            if (sVar4 == 0) {
              *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 0;
              sys_call_far_r4r5();
            }
            else {
              *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) = sVar4;
            }
          }
          bVar3 = bVar3 + 1;
        } while (bVar3 < 0x1a);
      }
      v_sched_div100ms = v_sched_div100ms + -1;
      if (v_sched_div100ms == '\0') {
        v_sched_div100ms = '\x14';
        sVar4 = lib_div_shl16_rnd_sat(v_sched_idle_cnt,0x52ef);
        v_cpu_load = -sVar4;
        v_sched_idle_cnt = 0;
        (&v_sched_q3)[v_sched_q3_wr] = 0x8e;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        if ((v_app_flags & 8) != 0) {
          if ((((v_eng_flags & 2) == 0) && ((v_eng_flags & 1) == 0)) && (v_run_time_100ms != -1)) {
            v_run_time_100ms = v_run_time_100ms + 1;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x1a;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x19;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x11;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x12;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x14;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x41;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x2d;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x2e;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 100;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x1c;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0xc;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x20;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x89;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x8a;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x8b;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x4d;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x46;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x51;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x10;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x6b;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x5a;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          if ((DAT_00fd74 & 0x2000) != 0) {
            (&v_sched_q3)[v_sched_q3_wr] = 0x6e;
            v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
            if (v_sched_q3_wr == v_sched_q3_rd) {
              v_sys_flags = v_sys_flags | 0x1000;
              v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
            }
          }
          (&v_sched_q2)[v_sched_q2_wr] = 4;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q1)[v_sched_q1_wr] = 0x28;
          v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
          if (v_sched_q1_wr == v_sched_q1_rd) {
            v_sys_flags = v_sys_flags | 0x400;
            v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x47;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x49;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x50;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x78;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q2)[v_sched_q2_wr] = 0x79;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x76;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x34;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
        }
        bVar3 = 0;
        do {
          uVar1 = (ushort)bVar3 * 2 - 0x9dc;
          sVar4 = *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000);
          if (sVar4 != 0) {
            sVar4 = sVar4 + -1;
            if (sVar4 == 0) {
              *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 0;
              sys_call_far_r4r5();
            }
            else {
              *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) = sVar4;
            }
          }
          bVar3 = bVar3 + 1;
        } while (bVar3 < 0x23);
      }
      v_sched_div1s = v_sched_div1s + -1;
      if (v_sched_div1s == 0) {
        v_sched_div1s = 200;
        (&v_sched_q3)[v_sched_q3_wr] = 0x4c;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        (&v_sched_q1)[v_sched_q1_wr] = 0x44;
        v_sched_q1_wr = v_sched_q1_wr + 1 & 0x3f;
        if (v_sched_q1_wr == v_sched_q1_rd) {
          v_sys_flags = v_sys_flags | 0x400;
          v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
        }
        (&v_sched_q3)[v_sched_q3_wr] = 0x8f;
        v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
        if (v_sched_q3_wr == v_sched_q3_rd) {
          v_sys_flags = v_sys_flags | 0x1000;
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
        }
        if ((v_app_flags & 8) != 0) {
          (&v_sched_q2)[v_sched_q2_wr] = 7;
          v_sched_q2_wr = v_sched_q2_wr + 1 & 0x3f;
          if (v_sched_q2_wr == v_sched_q2_rd) {
            v_sys_flags = v_sys_flags | 0x800;
            v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x21;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x2f;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x6c;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x2c;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          (&v_sched_q3)[v_sched_q3_wr] = 9;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
          if ((DAT_00fd74 & 0x4000) != 0) {
            (&v_sched_q3)[v_sched_q3_wr] = 0x6d;
            v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
            if (v_sched_q3_wr == v_sched_q3_rd) {
              v_sys_flags = v_sys_flags | 0x1000;
              v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
            }
          }
          (&v_sched_q3)[v_sched_q3_wr] = 0x7a;
          v_sched_q3_wr = v_sched_q3_wr + 1 & 0x3f;
          if (v_sched_q3_wr == v_sched_q3_rd) {
            v_sys_flags = v_sys_flags | 0x1000;
            v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          }
        }
        bVar3 = 0;
        do {
          uVar1 = (ushort)bVar3 * 2 - 0x996;
          sVar4 = *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000);
          if (sVar4 != 0) {
            sVar4 = sVar4 + -1;
            if (sVar4 == 0) {
              *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 0;
              sys_call_far_r4r5();
            }
            else {
              *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) = sVar4;
            }
          }
          bVar3 = bVar3 + 1;
        } while (bVar3 < 10);
      }
    }
    while (v_sched_evt_pend != 0) {
      sVar4 = 0;
      if (v_sched_evt_pend != 0) {
        sVar4 = LZCOUNT(v_sched_evt_pend);
      }
      v_sched_evt_pend = v_sched_evt_pend & (0x7fffU >> sVar4 | 0x7fff << 0x10 - sVar4);
      sys_call_far_r4r5();
    }
    if (v_sched_q1_rd == v_sched_q1_wr) {
      if (v_sched_q2_rd == v_sched_q2_wr) {
        if (v_sched_q3_rd == v_sched_q3_wr) {
          v_sched_idle_cnt = v_sched_idle_cnt + 1;
          sys_idle_crc_hook();
        }
        else {
          v_sched_q3_rd = v_sched_q3_rd + 1 & 0x3f;
          sys_call_far_r4r5();
        }
      }
      else {
        v_sched_q2_rd = v_sched_q2_rd + 1 & 0x3f;
        sys_call_far_r4r5();
      }
    }
    else {
      v_sched_q1_rd = v_sched_q1_rd + 1 & 0x3f;
      sys_call_far_r4r5();
    }
  } while( true );
}


/* ---- disassembly ----
096668  mov [-r0],r8
09666a  mov [-r0],r6
09666c  LAB_09666c: jb 0xfd96.0xd,0x096674
096670  jmpa cc_UC,0x09784c
096674  LAB_096674: bclr 0xfd96.0xd
096676  movb RL6,#0x42
09667a  movbz r8,0xce0e
09667e  movb [r8+#0xce13],RL6
096682  movb RL1,0xce0e
096686  addb RL1,#0x1
096688  andb RL1,#0x3f
09668c  movb 0xce0e,RL1
096690  cmpb RL1,0xce0d
096694  jmpr cc_NE,0x0966a6
096696  bset 0xfd96.0xa
096698  movb RL2,0xce0d
09669c  addb RL2,#0x1
09669e  andb RL2,#0x3f
0966a2  movb 0xce0d,RL2
0966a6  LAB_0966a6: movb RL6,#0x6
0966a8  movbz r8,0xce10
0966ac  movb [r8+#0xce53],RL6
0966b0  movb RL1,0xce10
0966b4  addb RL1,#0x1
0966b6  andb RL1,#0x3f
0966ba  movb 0xce10,RL1
0966be  cmpb RL1,0xce0f
0966c2  jmpr cc_NE,0x0966d4
0966c4  bset 0xfd96.0xb
0966c6  movb RL2,0xce0f
0966ca  addb RL2,#0x1
0966cc  andb RL2,#0x3f
0966d0  movb 0xce0f,RL2
0966d4  LAB_0966d4: movb RL6,#0x0
0966d6  LAB_0966d6: mov r12,#0xf5ee
0966da  movbz r13,RL6
0966dc  shl r13,#0x1
0966de  add r12,r13
0966e0  mov r8,[r12]
0966e2  jmpr cc_EQ,0x0966fe
0966e4  sub r8,#0x1
0966e6  jmpr cc_NE,0x0966fc
0966e8  mov [r12],r8
0966ea  movbz r8,RL6
0966ec  shl r8,#0x2
0966ee  mov r4,[r8+#0xadd8]
0966f2  mov r5,[r8+#0xadda]
0966f6  calls 0x0bfff8
0966fa  jmpr cc_UC,0x0966fe
0966fc  LAB_0966fc: mov [r12],r8
0966fe  LAB_0966fe: addb RL6,#0x1
096700  cmpb RL6,#0x1
096702  jmpr cc_C,0x0966d6
096704  addb 0xced4,0xff1e
096708  movb RL6,0xced4
09670c  jmpa cc_NE,0x096f74
096710  movb RL1,#0x2
096712  movb 0xced4,RL1
096716  mov 0xffae,#0xea01
09671a  srvwdt
09671e  calls 0x094174
096722  calls 0x0dbaf4
096726  bset 0xfd96.0x7
096728  movb RL6,#0x22
09672c  movbz r8,0xce0e
096730  movb [r8+#0xce13],RL6
096734  movb RL1,0xce0e
096738  addb RL1,#0x1
09673a  andb RL1,#0x3f
09673e  movb 0xce0e,RL1
096742  cmpb RL1,0xce0d
096746  jmpr cc_NE,0x096758
096748  bset 0xfd96.0xa
09674a  movb RL2,0xce0d
09674e  addb RL2,#0x1
096750  andb RL2,#0x3f
096754  movb 0xce0d,RL2
096758  LAB_096758: movb RL6,0xcc60
09675c  jmpa cc_NE,0x0967f2
096760  movb RL1,#0x32
096764  movbz r8,0xce0e
096768  movb [r8+#0xce13],RL1
09676c  movb RL6,0xce0e
096770  addb RL6,#0x1
096772  andb RL6,#0x3f
096776  movb 0xce0e,RL6
09677a  cmpb RL6,0xce0d
09677e  jmpr cc_NE,0x096790
096780  bset 0xfd96.0xa
096782  movb RL2,0xce0d
096786  addb RL2,#0x1
096788  andb RL2,#0x3f
09678c  movb 0xce0d,RL2
096790  LAB_096790: movb RL6,#0x57
096794  movbz r8,0xce10
096798  movb [r8+#0xce53],RL6
09679c  movb RL1,0xce10
0967a0  addb RL1,#0x1
0967a2  andb RL1,#0x3f
0967a6  movb 0xce10,RL1
0967aa  cmpb RL1,0xce0f
0967ae  jmpr cc_NE,0x0967c0
0967b0  bset 0xfd96.0xb
0967b2  movb RL2,0xce0f
0967b6  addb RL2,#0x1
0967b8  andb RL2,#0x3f
0967bc  movb 0xce0f,RL2
0967c0  LAB_0967c0: movb RL6,#0x58
0967c4  movbz r8,0xce0e
0967c8  movb [r8+#0xce13],RL6
0967cc  movb RL1,0xce0e
0967d0  addb RL1,#0x1
0967d2  andb RL1,#0x3f
0967d6  movb 0xce0e,RL1
0967da  cmpb RL1,0xce0d
0967de  jmpr cc_NE,0x09681e
0967e0  bset 0xfd96.0xa
0967e2  movb RL2,0xce0d
0967e6  addb RL2,#0x1
0967e8  andb RL2,#0x3f
0967ec  movb 0xce0d,RL2
0967f0  jmpr cc_UC,0x09681e
0967f2  LAB_0967f2: jnb 0xfd8a.0xb,0x0967fa
0967f6  addb 0xcc60,0xff1e
0967fa  LAB_0967fa: calls 0x0d53fa
0967fe  cmpb RL4,#0x0
096800  jmpr cc_NE,0x096808
096802  movb RL6,0xcc60
096806  jmpr cc_NE,0x09681e
096808  LAB_096808: movb 0xcc60,0xff1c
09680c  movb RL6,#0xf7
096810  andb 0xce0c,RL6
096814  mov r8,#0x4
096816  mov 0xf618,r8
09681a  calls 0x099a8c
09681e  LAB_09681e: movb RL6,#0x1f
096822  movbz r8,0xce0e
096826  movb [r8+#0xce13],RL6
09682a  movb RL1,0xce0e
09682e  addb RL1,#0x1
096830  andb RL1,#0x3f
096834  movb 0xce0e,RL1
096838  cmpb RL1,0xce0d
09683c  jmpr cc_NE,0x09684e
09683e  bset 0xfd96.0xa
096840  movb RL2,0xce0d
096844  addb RL2,#0x1
096846  andb RL2,#0x3f
09684a  movb 0xce0d,RL2
09684e  LAB_09684e: movb RL6,#0x3d
096852  movbz r8,0xce0e
096856  movb [r8+#0xce13],RL6
09685a  movb RL1,0xce0e
09685e  addb RL1,#0x1
096860  andb RL1,#0x3f
096864  movb 0xce0e,RL1
096868  cmpb RL1,0xce0d
09686c  jmpr cc_NE,0x09687e
09686e  bset 0xfd96.0xa
096870  movb RL2,0xce0d
096874  addb RL2,#0x1
096876  andb RL2,#0x3f
09687a  movb 0xce0d,RL2
09687e  LAB_09687e: movb RL6,#0x43
096882  movbz r8,0xce0e
096886  movb [r8+#0xce13],RL6
09688a  movb RL1,0xce0e
09688e  addb RL1,#0x1
096890  andb RL1,#0x3f
096894  movb 0xce0e,RL1
096898  cmpb RL1,0xce0d
09689c  jmpr cc_NE,0x0968ae
09689e  bset 0xfd96.0xa
0968a0  movb RL2,0xce0d
0968a4  addb RL2,#0x1
0968a6  andb RL2,#0x3f
0968aa  movb 0xce0d,RL2
0968ae  LAB_0968ae: movb RL6,#0x3e
0968b2  movbz r8,0xce0e
0968b6  movb [r8+#0xce13],RL6
0968ba  movb RL1,0xce0e
0968be  addb RL1,#0x1
0968c0  andb RL1,#0x3f
0968c4  movb 0xce0e,RL1
0968c8  cmpb RL1,0xce0d
0968cc  jmpr cc_NE,0x0968de
0968ce  bset 0xfd96.0xa
0968d0  movb RL2,0xce0d
0968d4  addb RL2,#0x1
0968d6  andb RL2,#0x3f
0968da  movb 0xce0d,RL2
0968de  LAB_0968de: jb 0xfdc6.0x3,0x0968e6
0968e2  jmpa cc_UC,0x096dc2
0968e6  LAB_0968e6: movb RL6,#0x80
0968ea  movbz r8,0xce10
0968ee  movb [r8+#0xce53],RL6
0968f2  movb RL1,0xce10
0968f6  addb RL1,#0x1
0968f8  andb RL1,#0x3f
0968fc  movb 0xce10,RL1
096900  cmpb RL1,0xce0f
096904  jmpr cc_NE,0x096916
096906  bset 0xfd96.0xb
096908  movb RL2,0xce0f
09690c  addb RL2,#0x1
09690e  andb RL2,#0x3f
096912  movb 0xce0f,RL2
096916  LAB_096916: movb RL6,#0x81
09691a  movbz r8,0xce10
09691e  movb [r8+#0xce53],RL6
096922  movb RL1,0xce10
096926  addb RL1,#0x1
096928  andb RL1,#0x3f
09692c  movb 0xce10,RL1
096930  cmpb RL1,0xce0f
096934  jmpr cc_NE,0x096946
096936  bset 0xfd96.0xb
096938  movb RL2,0xce0f
09693c  addb RL2,#0x1
09693e  andb RL2,#0x3f
096942  movb 0xce0f,RL2
096946  LAB_096946: movb RL6,#0x82
09694a  movbz r8,0xce10
09694e  movb [r8+#0xce53],RL6
096952  movb RL1,0xce10
096956  addb RL1,#0x1
096958  andb RL1,#0x3f
09695c  movb 0xce10,RL1
096960  cmpb RL1,0xce0f
096964  jmpr cc_NE,0x096976
096966  bset 0xfd96.0xb
096968  movb RL2,0xce0f
09696c  addb RL2,#0x1
09696e  andb RL2,#0x3f
096972  movb 0xce0f,RL2
096976  LAB_096976: movb RL6,#0x83
09697a  movbz r8,0xce10
09697e  movb [r8+#0xce53],RL6
096982  movb RL1,0xce10
096986  addb RL1,#0x1
096988  andb RL1,#0x3f
09698c  movb 0xce10,RL1
096990  cmpb RL1,0xce0f
096994  jmpr cc_NE,0x0969a6
096996  bset 0xfd96.0xb
096998  movb RL2,0xce0f
09699c  addb RL2,#0x1
09699e  andb RL2,#0x3f
0969a2  movb 0xce0f,RL2
0969a6  LAB_0969a6: movb RL6,#0x84
0969aa  movbz r8,0xce10
0969ae  movb [r8+#0xce53],RL6
0969b2  movb RL1,0xce10
0969b6  addb RL1,#0x1
0969b8  andb RL1,#0x3f
0969bc  movb 0xce10,RL1
0969c0  cmpb RL1,0xce0f
0969c4  jmpr cc_NE,0x0969d6
0969c6  bset 0xfd96.0xb
0969c8  movb RL2,0xce0f
0969cc  addb RL2,#0x1
0969ce  andb RL2,#0x3f
0969d2  movb 0xce0f,RL2
0969d6  LAB_0969d6: movb RL6,#0x85
0969da  movbz r8,0xce10
0969de  movb [r8+#0xce53],RL6
0969e2  movb RL1,0xce10
0969e6  addb RL1,#0x1
0969e8  andb RL1,#0x3f
0969ec  movb 0xce10,RL1
0969f0  cmpb RL1,0xce0f
0969f4  jmpr cc_NE,0x096a06
0969f6  bset 0xfd96.0xb
0969f8  movb RL2,0xce0f
0969fc  addb RL2,#0x1
0969fe  andb RL2,#0x3f
096a02  movb 0xce0f,RL2
096a06  LAB_096a06: movb RL6,#0x86
096a0a  movbz r8,0xce10
096a0e  movb [r8+#0xce53],RL6
096a12  movb RL1,0xce10
096a16  addb RL1,#0x1
096a18  andb RL1,#0x3f
096a1c  movb 0xce10,RL1
096a20  cmpb RL1,0xce0f
096a24  jmpr cc_NE,0x096a36
096a26  bset 0xfd96.0xb
096a28  movb RL2,0xce0f
096a2c  addb RL2,#0x1
096a2e  andb RL2,#0x3f
096a32  movb 0xce0f,RL2
096a36  LAB_096a36: movb RL6,#0x87
096a3a  movbz r8,0xce10
096a3e  movb [r8+#0xce53],RL6
096a42  movb RL1,0xce10
096a46  addb RL1,#0x1
096a48  andb RL1,#0x3f
096a4c  movb 0xce10,RL1
096a50  cmpb RL1,0xce0f
096a54  jmpr cc_NE,0x096a66
096a56  bset 0xfd96.0xb
096a58  movb RL2,0xce0f
096a5c  addb RL2,#0x1
096a5e  andb RL2,#0x3f
096a62  movb 0xce0f,RL2
096a66  LAB_096a66: movb RL6,#0x88
096a6a  movbz r8,0xce10
096a6e  movb [r8+#0xce53],RL6
096a72  movb RL1,0xce10
096a76  addb RL1,#0x1
096a78  andb RL1,#0x3f
096a7c  movb 0xce10,RL1
096a80  cmpb RL1,0xce0f
096a84  jmpr cc_NE,0x096a96
096a86  bset 0xfd96.0xb
096a88  movb RL2,0xce0f
096a8c  addb RL2,#0x1
096a8e  andb RL2,#0x3f
096a92  movb 0xce0f,RL2
096a96  LAB_096a96: movb RL6,#0xf
096a98  movbz r8,0xce0e
096a9c  movb [r8+#0xce13],RL6
096aa0  movb RL1,0xce0e
096aa4  addb RL1,#0x1
096aa6  andb RL1,#0x3f
096aaa  movb 0xce0e,RL1
096aae  cmpb RL1,0xce0d
096ab2  jmpr cc_NE,0x096ac4
096ab4  bset 0xfd96.0xa
096ab6  movb RL2,0xce0d
096aba  addb RL2,#0x1
096abc  andb RL2,#0x3f
096ac0  movb 0xce0d,RL2
096ac4  LAB_096ac4: movb RL6,#0x31
096ac8  movbz r8,0xce10
096acc  movb [r8+#0xce53],RL6
096ad0  movb RL1,0xce10
096ad4  addb RL1,#0x1
096ad6  andb RL1,#0x3f
096ada  movb 0xce10,RL1
096ade  cmpb RL1,0xce0f
096ae2  jmpr cc_NE,0x096af4
096ae4  bset 0xfd96.0xb
096ae6  movb RL2,0xce0f
096aea  addb RL2,#0x1
096aec  andb RL2,#0x3f
096af0  movb 0xce0f,RL2
096af4  LAB_096af4: movb RL6,#0x70
096af8  movbz r8,0xce0e
096afc  movb [r8+#0xce13],RL6
096b00  movb RL1,0xce0e
096b04  addb RL1,#0x1
096b06  andb RL1,#0x3f
096b0a  movb 0xce0e,RL1
096b0e  cmpb RL1,0xce0d
096b12  jmpr cc_NE,0x096b24
096b14  bset 0xfd96.0xa
096b16  movb RL2,0xce0d
096b1a  addb RL2,#0x1
096b1c  andb RL2,#0x3f
096b20  movb 0xce0d,RL2
096b24  LAB_096b24: movb RL6,#0x2b
096b28  movbz r8,0xce0e
096b2c  movb [r8+#0xce13],RL6
096b30  movb RL1,0xce0e
096b34  addb RL1,#0x1
096b36  andb RL1,#0x3f
096b3a  movb 0xce0e,RL1
096b3e  cmpb RL1,0xce0d
096b42  jmpr cc_NE,0x096b54
096b44  bset 0xfd96.0xa
096b46  movb RL2,0xce0d
096b4a  addb RL2,#0x1
096b4c  andb RL2,#0x3f
096b50  movb 0xce0d,RL2
096b54  LAB_096b54: movb RL6,#0x62
096b58  movbz r8,0xce0e
096b5c  movb [r8+#0xce13],RL6
096b60  movb RL1,0xce0e
096b64  addb RL1,#0x1
096b66  andb RL1,#0x3f
096b6a  movb 0xce0e,RL1
096b6e  cmpb RL1,0xce0d
096b72  jmpr cc_NE,0x096b84
096b74  bset 0xfd96.0xa
096b76  movb RL2,0xce0d
096b7a  addb RL2,#0x1
096b7c  andb RL2,#0x3f
096b80  movb 0xce0d,RL2
096b84  LAB_096b84: movb RL6,#0x2a
096b88  movbz r8,0xce0e
096b8c  movb [r8+#0xce13],RL6
096b90  movb RL1,0xce0e
096b94  addb RL1,#0x1
096b96  andb RL1,#0x3f
096b9a  movb 0xce0e,RL1
096b9e  cmpb RL1,0xce0d
096ba2  jmpr cc_NE,0x096bb4
096ba4  bset 0xfd96.0xa
096ba6  movb RL2,0xce0d
096baa  addb RL2,#0x1
096bac  andb RL2,#0x3f
096bb0  movb 0xce0d,RL2
096bb4  LAB_096bb4: movb RL6,#0x33
096bb8  movbz r8,0xce0e
096bbc  movb [r8+#0xce13],RL6
096bc0  movb RL1,0xce0e
096bc4  addb RL1,#0x1
096bc6  andb RL1,#0x3f
096bca  movb 0xce0e,RL1
096bce  cmpb RL1,0xce0d
096bd2  jmpr cc_NE,0x096be4
096bd4  bset 0xfd96.0xa
096bd6  movb RL2,0xce0d
096bda  addb RL2,#0x1
096bdc  andb RL2,#0x3f
096be0  movb 0xce0d,RL2
096be4  LAB_096be4: movb RL6,#0x30
096be8  movbz r8,0xce10
096bec  movb [r8+#0xce53],RL6
096bf0  movb RL1,0xce10
096bf4  addb RL1,#0x1
096bf6  andb RL1,#0x3f
096bfa  movb 0xce10,RL1
096bfe  cmpb RL1,0xce0f
096c02  jmpr cc_NE,0x096c14
096c04  bset 0xfd96.0xb
096c06  movb RL2,0xce0f
096c0a  addb RL2,#0x1
096c0c  andb RL2,#0x3f
096c10  movb 0xce0f,RL2
096c14  LAB_096c14: movb RL6,#0x4e
096c18  movbz r8,0xce10
096c1c  movb [r8+#0xce53],RL6
096c20  movb RL1,0xce10
096c24  addb RL1,#0x1
096c26  andb RL1,#0x3f
096c2a  movb 0xce10,RL1
096c2e  cmpb RL1,0xce0f
096c32  jmpr cc_NE,0x096c44
096c34  bset 0xfd96.0xb
096c36  movb RL2,0xce0f
096c3a  addb RL2,#0x1
096c3c  andb RL2,#0x3f
096c40  movb 0xce0f,RL2
096c44  LAB_096c44: movb RL6,#0x4f
096c48  movbz r8,0xce10
096c4c  movb [r8+#0xce53],RL6
096c50  movb RL1,0xce10
096c54  addb RL1,#0x1
096c56  andb RL1,#0x3f
096c5a  movb 0xce10,RL1
096c5e  cmpb RL1,0xce0f
096c62  jmpr cc_NE,0x096c74
096c64  bset 0xfd96.0xb
096c66  movb RL2,0xce0f
096c6a  addb RL2,#0x1
096c6c  andb RL2,#0x3f
096c70  movb 0xce0f,RL2
096c74  LAB_096c74: movb RL6,#0x13
096c78  movbz r8,0xce10
096c7c  movb [r8+#0xce53],RL6
096c80  movb RL1,0xce10
096c84  addb RL1,#0x1
096c86  andb RL1,#0x3f
096c8a  movb 0xce10,RL1
096c8e  cmpb RL1,0xce0f
096c92  jmpr cc_NE,0x096ca4
096c94  bset 0xfd96.0xb
096c96  movb RL2,0xce0f
096c9a  addb RL2,#0x1
096c9c  andb RL2,#0x3f
096ca0  movb 0xce0f,RL2
096ca4  LAB_096ca4: movb RL6,#0x45
096ca8  movbz r8,0xce0e
096cac  movb [r8+#0xce13],RL6
096cb0  movb RL1,0xce0e
096cb4  addb RL1,#0x1
096cb6  andb RL1,#0x3f
096cba  movb 0xce0e,RL1
096cbe  cmpb RL1,0xce0d
096cc2  jmpr cc_NE,0x096cd4
096cc4  bset 0xfd96.0xa
096cc6  movb RL2,0xce0d
096cca  addb RL2,#0x1
096ccc  andb RL2,#0x3f
096cd0  movb 0xce0d,RL2
096cd4  LAB_096cd4: jb 0xfd8c.0x6,0x096d32
096cd8  movb RL6,#0x23
096cdc  movbz r8,0xce10
096ce0  movb [r8+#0xce53],RL6
096ce4  movb RL1,0xce10
096ce8  addb RL1,#0x1
096cea  andb RL1,#0x3f
096cee  movb 0xce10,RL1
096cf2  cmpb RL1,0xce0f
096cf6  jmpr cc_NE,0x096d08
096cf8  bset 0xfd96.0xb
096cfa  movb RL2,0xce0f
096cfe  addb RL2,#0x1
096d00  andb RL2,#0x3f
096d04  movb 0xce0f,RL2
096d08  LAB_096d08: extp 0x3, #0x1
096d0c  movbz r8,0x2000
096d10  add r8,#0x1
096d12  mov r6,r8
096d14  ashr r6,#0x1
096d16  shr r6,#0xe
096d18  add r6,r8
096d1a  and r6,#0xfffc
096d1e  neg r6
096d20  add r6,r8
096d22  extp 0x3, #0x2
096d26  movb 0x2000,RL6
096d2a  movbz r12,0x2000
096d2e  calls 0x0a9850
096d32  LAB_096d32: movb RL6,#0x24
096d36  movbz r8,0xce10
096d3a  movb [r8+#0xce53],RL6
096d3e  movb RL1,0xce10
096d42  addb RL1,#0x1
096d44  andb RL1,#0x3f
096d48  movb 0xce10,RL1
096d4c  cmpb RL1,0xce0f
096d50  jmpr cc_NE,0x096d62
096d52  bset 0xfd96.0xb
096d54  movb RL2,0xce0f
096d58  addb RL2,#0x1
096d5a  andb RL2,#0x3f
096d5e  movb 0xce0f,RL2
096d62  LAB_096d62: movb RL6,#0x63
096d66  movbz r8,0xce10
096d6a  movb [r8+#0xce53],RL6
096d6e  movb RL1,0xce10
096d72  addb RL1,#0x1
096d74  andb RL1,#0x3f
096d78  movb 0xce10,RL1
096d7c  cmpb RL1,0xce0f
096d80  jmpr cc_NE,0x096d92
096d82  bset 0xfd96.0xb
096d84  movb RL2,0xce0f
096d88  addb RL2,#0x1
096d8a  andb RL2,#0x3f
096d8e  movb 0xce0f,RL2
096d92  LAB_096d92: movb RL6,#0x77
096d96  movbz r8,0xce10
096d9a  movb [r8+#0xce53],RL6
096d9e  movb RL1,0xce10
096da2  addb RL1,#0x1
096da4  andb RL1,#0x3f
096da8  movb 0xce10,RL1
096dac  cmpb RL1,0xce0f
096db0  jmpr cc_NE,0x096dc2
096db2  bset 0xfd96.0xb
096db4  movb RL2,0xce0f
096db8  addb RL2,#0x1
096dba  andb RL2,#0x3f
096dbe  movb 0xce0f,RL2
096dc2  LAB_096dc2: movb RL6,#0x5f
096dc6  movbz r8,0xce0e
096dca  movb [r8+#0xce13],RL6
096dce  movb RL1,0xce0e
096dd2  addb RL1,#0x1
096dd4  andb RL1,#0x3f
096dd8  movb 0xce0e,RL1
096ddc  cmpb RL1,0xce0d
096de0  jmpr cc_NE,0x096df2
096de2  bset 0xfd96.0xa
096de4  movb RL2,0xce0d
096de8  addb RL2,#0x1
096dea  andb RL2,#0x3f
096dee  movb 0xce0d,RL2
096df2  LAB_096df2: movb RL6,#0x5e
096df6  movbz r8,0xce0e
096dfa  movb [r8+#0xce13],RL6
096dfe  movb RL1,0xce0e
096e02  addb RL1,#0x1
096e04  andb RL1,#0x3f
096e08  movb 0xce0e,RL1
096e0c  cmpb RL1,0xce0d
096e10  jmpr cc_NE,0x096e22
096e12  bset 0xfd96.0xa
096e14  movb RL2,0xce0d
096e18  addb RL2,#0x1
096e1a  andb RL2,#0x3f
096e1e  movb 0xce0d,RL2
096e22  LAB_096e22: movb RL6,#0x5d
096e26  movbz r8,0xce0e
096e2a  movb [r8+#0xce13],RL6
096e2e  movb RL1,0xce0e
096e32  addb RL1,#0x1
096e34  andb RL1,#0x3f
096e38  movb 0xce0e,RL1
096e3c  cmpb RL1,0xce0d
096e40  jmpr cc_NE,0x096e52
096e42  bset 0xfd96.0xa
096e44  movb RL2,0xce0d
096e48  addb RL2,#0x1
096e4a  andb RL2,#0x3f
096e4e  movb 0xce0d,RL2
096e52  LAB_096e52: movb RL6,#0x60
096e56  movbz r8,0xce10
096e5a  movb [r8+#0xce53],RL6
096e5e  movb RL1,0xce10
096e62  addb RL1,#0x1
096e64  andb RL1,#0x3f
096e68  movb 0xce10,RL1
096e6c  cmpb RL1,0xce0f
096e70  jmpr cc_NE,0x096e82
096e72  bset 0xfd96.0xb
096e74  movb RL2,0xce0f
096e78  addb RL2,#0x1
096e7a  andb RL2,#0x3f
096e7e  movb 0xce0f,RL2
096e82  LAB_096e82: movb RL6,#0x72
096e86  movbz r8,0xce10
096e8a  movb [r8+#0xce53],RL6
096e8e  movb RL1,0xce10
096e92  addb RL1,#0x1
096e94  andb RL1,#0x3f
096e98  movb 0xce10,RL1
096e9c  cmpb RL1,0xce0f
096ea0  jmpr cc_NE,0x096eb2
096ea2  bset 0xfd96.0xb
096ea4  movb RL2,0xce0f
096ea8  addb RL2,#0x1
096eaa  andb RL2,#0x3f
096eae  movb 0xce0f,RL2
096eb2  LAB_096eb2: movb RL6,#0x73
096eb6  movbz r8,0xce10
096eba  movb [r8+#0xce53],RL6
096ebe  movb RL1,0xce10
096ec2  addb RL1,#0x1
096ec4  andb RL1,#0x3f
096ec8  movb 0xce10,RL1
096ecc  cmpb RL1,0xce0f
096ed0  jmpr cc_NE,0x096ee2
096ed2  bset 0xfd96.0xb
096ed4  movb RL2,0xce0f
096ed8  addb RL2,#0x1
096eda  andb RL2,#0x3f
096ede  movb 0xce0f,RL2
096ee2  LAB_096ee2: movb RL6,#0x68
096ee6  movbz r8,0xce12
096eea  movb [r8+#0xce93],RL6
096eee  movb RL1,0xce12
096ef2  addb RL1,#0x1
096ef4  andb RL1,#0x3f
096ef8  movb 0xce12,RL1
096efc  cmpb RL1,0xce11
096f00  jmpr cc_NE,0x096f12
096f02  bset 0xfd96.0xc
096f04  movb RL2,0xce11
096f08  addb RL2,#0x1
096f0a  andb RL2,#0x3f
096f0e  movb 0xce11,RL2
096f12  LAB_096f12: movb RL6,#0x69
096f16  movbz r8,0xce12
096f1a  movb [r8+#0xce93],RL6
096f1e  movb RL1,0xce12
096f22  addb RL1,#0x1
096f24  andb RL1,#0x3f
096f28  movb 0xce12,RL1
096f2c  cmpb RL1,0xce11
096f30  jmpr cc_NE,0x096f42
096f32  bset 0xfd96.0xc
096f34  movb RL2,0xce11
096f38  addb RL2,#0x1
096f3a  andb RL2,#0x3f
096f3e  movb 0xce11,RL2
096f42  LAB_096f42: movb RL6,#0x0
096f44  LAB_096f44: mov r12,#0xf5f0
096f48  movbz r13,RL6
096f4a  shl r13,#0x1
096f4c  add r12,r13
096f4e  mov r8,[r12]
096f50  jmpr cc_EQ,0x096f6c
096f52  sub r8,#0x1
096f54  jmpr cc_NE,0x096f6a
096f56  mov [r12],r8
096f58  movbz r8,RL6
096f5a  shl r8,#0x2
096f5c  mov r4,[r8+#0xaddc]
096f60  mov r5,[r8+#0xadde]
096f64  calls 0x0bfff8
096f68  jmpr cc_UC,0x096f6c
096f6a  LAB_096f6a: mov [r12],r8
096f6c  LAB_096f6c: addb RL6,#0x1
096f6e  cmpb RL6,#0x1a
096f72  jmpr cc_C,0x096f44
096f74  LAB_096f74: addb 0xced5,0xff1e
096f78  movb RL6,0xced5
096f7c  jmpa cc_NE,0x0975ee
096f80  movb RL1,#0x14
096f84  movb 0xced5,RL1
096f88  mov r12,0xf98c
096f8c  mov r13,#0x52ef
096f90  calls 0x0a4504
096f94  neg r4
096f96  mov 0xf98e,r4
096f9a  mov 0xf98c,0xff1c
096f9e  movb RL6,#0x8e
096fa2  movbz r8,0xce12
096fa6  movb [r8+#0xce93],RL6
096faa  movb RL1,0xce12
096fae  addb RL1,#0x1
096fb0  andb RL1,#0x3f
096fb4  movb 0xce12,RL1
096fb8  cmpb RL1,0xce11
096fbc  jmpr cc_NE,0x096fce
096fbe  bset 0xfd96.0xc
096fc0  movb RL2,0xce11
096fc4  addb RL2,#0x1
096fc6  andb RL2,#0x3f
096fca  movb 0xce11,RL2
096fce  LAB_096fce: jb 0xfdc6.0x3,0x096fd6
096fd2  jmpa cc_UC,0x0975bc
096fd6  LAB_096fd6: jb 0xfdbe.0x1,0x096fec
096fda  jb 0xfdbe.0x0,0x096fec
096fde  mov r8,0xe742
096fe2  cmp r8,#0xffff
096fe6  jmpr cc_NC,0x096fec
096fe8  sub 0xe742,0xff1e
096fec  LAB_096fec: movb RL6,#0x1a
096ff0  movbz r8,0xce0e
096ff4  movb [r8+#0xce13],RL6
096ff8  movb RL1,0xce0e
096ffc  addb RL1,#0x1
096ffe  andb RL1,#0x3f
097002  movb 0xce0e,RL1
097006  cmpb RL1,0xce0d
09700a  jmpr cc_NE,0x09701c
09700c  bset 0xfd96.0xa
09700e  movb RL2,0xce0d
097012  addb RL2,#0x1
097014  andb RL2,#0x3f
097018  movb 0xce0d,RL2
09701c  LAB_09701c: movb RL6,#0x19
097020  movbz r8,0xce10
097024  movb [r8+#0xce53],RL6
097028  movb RL1,0xce10
09702c  addb RL1,#0x1
09702e  andb RL1,#0x3f
097032  movb 0xce10,RL1
097036  cmpb RL1,0xce0f
09703a  jmpr cc_NE,0x09704c
09703c  bset 0xfd96.0xb
09703e  movb RL2,0xce0f
097042  addb RL2,#0x1
097044  andb RL2,#0x3f
097048  movb 0xce0f,RL2
09704c  LAB_09704c: movb RL6,#0x11
097050  movbz r8,0xce10
097054  movb [r8+#0xce53],RL6
097058  movb RL1,0xce10
09705c  addb RL1,#0x1
09705e  andb RL1,#0x3f
097062  movb 0xce10,RL1
097066  cmpb RL1,0xce0f
09706a  jmpr cc_NE,0x09707c
09706c  bset 0xfd96.0xb
09706e  movb RL2,0xce0f
097072  addb RL2,#0x1
097074  andb RL2,#0x3f
097078  movb 0xce0f,RL2
09707c  LAB_09707c: movb RL6,#0x12
097080  movbz r8,0xce10
097084  movb [r8+#0xce53],RL6
097088  movb RL1,0xce10
09708c  addb RL1,#0x1
09708e  andb RL1,#0x3f
097092  movb 0xce10,RL1
097096  cmpb RL1,0xce0f
09709a  jmpr cc_NE,0x0970ac
09709c  bset 0xfd96.0xb
09709e  movb RL2,0xce0f
0970a2  addb RL2,#0x1
0970a4  andb RL2,#0x3f
0970a8  movb 0xce0f,RL2
0970ac  LAB_0970ac: movb RL6,#0x14
0970b0  movbz r8,0xce10
0970b4  movb [r8+#0xce53],RL6
0970b8  movb RL1,0xce10
0970bc  addb RL1,#0x1
0970be  andb RL1,#0x3f
0970c2  movb 0xce10,RL1
0970c6  cmpb RL1,0xce0f
0970ca  jmpr cc_NE,0x0970dc
0970cc  bset 0xfd96.0xb
0970ce  movb RL2,0xce0f
0970d2  addb RL2,#0x1
0970d4  andb RL2,#0x3f
0970d8  movb 0xce0f,RL2
0970dc  LAB_0970dc: movb RL6,#0x41
0970e0  movbz r8,0xce10
0970e4  movb [r8+#0xce53],RL6
0970e8  movb RL1,0xce10
0970ec  addb RL1,#0x1
0970ee  andb RL1,#0x3f
0970f2  movb 0xce10,RL1
0970f6  cmpb RL1,0xce0f
0970fa  jmpr cc_NE,0x09710c
0970fc  bset 0xfd96.0xb
0970fe  movb RL2,0xce0f
097102  addb RL2,#0x1
097104  andb RL2,#0x3f
097108  movb 0xce0f,RL2
09710c  LAB_09710c: movb RL6,#0x2d
097110  movbz r8,0xce10
097114  movb [r8+#0xce53],RL6
097118  movb RL1,0xce10
09711c  addb RL1,#0x1
09711e  andb RL1,#0x3f
097122  movb 0xce10,RL1
097126  cmpb RL1,0xce0f
09712a  jmpr cc_NE,0x09713c
09712c  bset 0xfd96.0xb
09712e  movb RL2,0xce0f
097132  addb RL2,#0x1
097134  andb RL2,#0x3f
097138  movb 0xce0f,RL2
09713c  LAB_09713c: movb RL6,#0x2e
097140  movbz r8,0xce10
097144  movb [r8+#0xce53],RL6
097148  movb RL1,0xce10
09714c  addb RL1,#0x1
09714e  andb RL1,#0x3f
097152  movb 0xce10,RL1
097156  cmpb RL1,0xce0f
09715a  jmpr cc_NE,0x09716c
09715c  bset 0xfd96.0xb
09715e  movb RL2,0xce0f
097162  addb RL2,#0x1
097164  andb RL2,#0x3f
097168  movb 0xce0f,RL2
09716c  LAB_09716c: movb RL6,#0x64
097170  movbz r8,0xce12
097174  movb [r8+#0xce93],RL6
097178  movb RL1,0xce12
09717c  addb RL1,#0x1
09717e  andb RL1,#0x3f
097182  movb 0xce12,RL1
097186  cmpb RL1,0xce11
09718a  jmpr cc_NE,0x09719c
09718c  bset 0xfd96.0xc
09718e  movb RL2,0xce11
097192  addb RL2,#0x1
097194  andb RL2,#0x3f
097198  movb 0xce11,RL2
09719c  LAB_09719c: movb RL6,#0x1c
0971a0  movbz r8,0xce12
0971a4  movb [r8+#0xce93],RL6
0971a8  movb RL1,0xce12
0971ac  addb RL1,#0x1
0971ae  andb RL1,#0x3f
0971b2  movb 0xce12,RL1
0971b6  cmpb RL1,0xce11
0971ba  jmpr cc_NE,0x0971cc
0971bc  bset 0xfd96.0xc
0971be  movb RL2,0xce11
0971c2  addb RL2,#0x1
0971c4  andb RL2,#0x3f
0971c8  movb 0xce11,RL2
0971cc  LAB_0971cc: movb RL6,#0xc
0971ce  movbz r8,0xce12
0971d2  movb [r8+#0xce93],RL6
0971d6  movb RL1,0xce12
0971da  addb RL1,#0x1
0971dc  andb RL1,#0x3f
0971e0  movb 0xce12,RL1
0971e4  cmpb RL1,0xce11
0971e8  jmpr cc_NE,0x0971fa
0971ea  bset 0xfd96.0xc
0971ec  movb RL2,0xce11
0971f0  addb RL2,#0x1
0971f2  andb RL2,#0x3f
0971f6  movb 0xce11,RL2
0971fa  LAB_0971fa: movb RL6,#0x20
0971fe  movbz r8,0xce12
097202  movb [r8+#0xce93],RL6
097206  movb RL1,0xce12
09720a  addb RL1,#0x1
09720c  andb RL1,#0x3f
097210  movb 0xce12,RL1
097214  cmpb RL1,0xce11
097218  jmpr cc_NE,0x09722a
09721a  bset 0xfd96.0xc
09721c  movb RL2,0xce11
097220  addb RL2,#0x1
097222  andb RL2,#0x3f
097226  movb 0xce11,RL2
09722a  LAB_09722a: movb RL6,#0x89
09722e  movbz r8,0xce12
097232  movb [r8+#0xce93],RL6
097236  movb RL1,0xce12
09723a  addb RL1,#0x1
09723c  andb RL1,#0x3f
097240  movb 0xce12,RL1
097244  cmpb RL1,0xce11
097248  jmpr cc_NE,0x09725a
09724a  bset 0xfd96.0xc
09724c  movb RL2,0xce11
097250  addb RL2,#0x1
097252  andb RL2,#0x3f
097256  movb 0xce11,RL2
09725a  LAB_09725a: movb RL6,#0x8a
09725e  movbz r8,0xce12
097262  movb [r8+#0xce93],RL6
097266  movb RL1,0xce12
09726a  addb RL1,#0x1
09726c  andb RL1,#0x3f
097270  movb 0xce12,RL1
097274  cmpb RL1,0xce11
097278  jmpr cc_NE,0x09728a
09727a  bset 0xfd96.0xc
09727c  movb RL2,0xce11
097280  addb RL2,#0x1
097282  andb RL2,#0x3f
097286  movb 0xce11,RL2
09728a  LAB_09728a: movb RL6,#0x8b
09728e  movbz r8,0xce12
097292  movb [r8+#0xce93],RL6
097296  movb RL1,0xce12
09729a  addb RL1,#0x1
09729c  andb RL1,#0x3f
0972a0  movb 0xce12,RL1
0972a4  cmpb RL1,0xce11
0972a8  jmpr cc_NE,0x0972ba
0972aa  bset 0xfd96.0xc
0972ac  movb RL2,0xce11
0972b0  addb RL2,#0x1
0972b2  andb RL2,#0x3f
0972b6  movb 0xce11,RL2
0972ba  LAB_0972ba: movb RL6,#0x4d
0972be  movbz r8,0xce12
0972c2  movb [r8+#0xce93],RL6
0972c6  movb RL1,0xce12
0972ca  addb RL1,#0x1
0972cc  andb RL1,#0x3f
0972d0  movb 0xce12,RL1
0972d4  cmpb RL1,0xce11
0972d8  jmpr cc_NE,0x0972ea
0972da  bset 0xfd96.0xc
0972dc  movb RL2,0xce11
0972e0  addb RL2,#0x1
0972e2  andb RL2,#0x3f
0972e6  movb 0xce11,RL2
0972ea  LAB_0972ea: movb RL6,#0x46
0972ee  movbz r8,0xce12
0972f2  movb [r8+#0xce93],RL6
0972f6  movb RL1,0xce12
0972fa  addb RL1,#0x1
0972fc  andb RL1,#0x3f
097300  movb 0xce12,RL1
097304  cmpb RL1,0xce11
097308  jmpr cc_NE,0x09731a
09730a  bset 0xfd96.0xc
09730c  movb RL2,0xce11
097310  addb RL2,#0x1
097312  andb RL2,#0x3f
097316  movb 0xce11,RL2
09731a  LAB_09731a: movb RL6,#0x51
09731e  movbz r8,0xce12
097322  movb [r8+#0xce93],RL6
097326  movb RL1,0xce12
09732a  addb RL1,#0x1
09732c  andb RL1,#0x3f
097330  movb 0xce12,RL1
097334  cmpb RL1,0xce11
097338  jmpr cc_NE,0x09734a
09733a  bset 0xfd96.0xc
09733c  movb RL2,0xce11
097340  addb RL2,#0x1
097342  andb RL2,#0x3f
097346  movb 0xce11,RL2
09734a  LAB_09734a: movb RL6,#0x10
09734e  movbz r8,0xce12
097352  movb [r8+#0xce93],RL6
097356  movb RL1,0xce12
09735a  addb RL1,#0x1
09735c  andb RL1,#0x3f
097360  movb 0xce12,RL1
097364  cmpb RL1,0xce11
097368  jmpr cc_NE,0x09737a
09736a  bset 0xfd96.0xc
09736c  movb RL2,0xce11
097370  addb RL2,#0x1
097372  andb RL2,#0x3f
097376  movb 0xce11,RL2
09737a  LAB_09737a: movb RL6,#0x6b
09737e  movbz r8,0xce12
097382  movb [r8+#0xce93],RL6
097386  movb RL1,0xce12
09738a  addb RL1,#0x1
09738c  andb RL1,#0x3f
097390  movb 0xce12,RL1
097394  cmpb RL1,0xce11
097398  jmpr cc_NE,0x0973aa
09739a  bset 0xfd96.0xc
09739c  movb RL2,0xce11
0973a0  addb RL2,#0x1
0973a2  andb RL2,#0x3f
0973a6  movb 0xce11,RL2
0973aa  LAB_0973aa: movb RL6,#0x5a
0973ae  movbz r8,0xce0e
0973b2  movb [r8+#0xce13],RL6
0973b6  movb RL1,0xce0e
0973ba  addb RL1,#0x1
0973bc  andb RL1,#0x3f
0973c0  movb 0xce0e,RL1
0973c4  cmpb RL1,0xce0d
0973c8  jmpr cc_NE,0x0973da
0973ca  bset 0xfd96.0xa
0973cc  movb RL2,0xce0d
0973d0  addb RL2,#0x1
0973d2  andb RL2,#0x3f
0973d6  movb 0xce0d,RL2
0973da  LAB_0973da: jnb 0xfd74.0xd,0x09740e
0973de  movb RL6,#0x6e
0973e2  movbz r8,0xce12
0973e6  movb [r8+#0xce93],RL6
0973ea  movb RL1,0xce12
0973ee  addb RL1,#0x1
0973f0  andb RL1,#0x3f
0973f4  movb 0xce12,RL1
0973f8  cmpb RL1,0xce11
0973fc  jmpr cc_NE,0x09740e
0973fe  bset 0xfd96.0xc
097400  movb RL2,0xce11
097404  addb RL2,#0x1
097406  andb RL2,#0x3f
09740a  movb 0xce11,RL2
09740e  LAB_09740e: movb RL6,#0x4
097410  movbz r8,0xce10
097414  movb [r8+#0xce53],RL6
097418  movb RL1,0xce10
09741c  addb RL1,#0x1
09741e  andb RL1,#0x3f
097422  movb 0xce10,RL1
097426  cmpb RL1,0xce0f
09742a  jmpr cc_NE,0x09743c
09742c  bset 0xfd96.0xb
09742e  movb RL2,0xce0f
097432  addb RL2,#0x1
097434  andb RL2,#0x3f
097438  movb 0xce0f,RL2
09743c  LAB_09743c: movb RL6,#0x28
097440  movbz r8,0xce0e
097444  movb [r8+#0xce13],RL6
097448  movb RL1,0xce0e
09744c  addb RL1,#0x1
09744e  andb RL1,#0x3f
097452  movb 0xce0e,RL1
097456  cmpb RL1,0xce0d
09745a  jmpr cc_NE,0x09746c
09745c  bset 0xfd96.0xa
09745e  movb RL2,0xce0d
097462  addb RL2,#0x1
097464  andb RL2,#0x3f
097468  movb 0xce0d,RL2
09746c  LAB_09746c: movb RL6,#0x47
097470  movbz r8,0xce12
097474  movb [r8+#0xce93],RL6
097478  movb RL1,0xce12
09747c  addb RL1,#0x1
09747e  andb RL1,#0x3f
097482  movb 0xce12,RL1
097486  cmpb RL1,0xce11
09748a  jmpr cc_NE,0x09749c
09748c  bset 0xfd96.0xc
09748e  movb RL2,0xce11
097492  addb RL2,#0x1
097494  andb RL2,#0x3f
097498  movb 0xce11,RL2
09749c  LAB_09749c: movb RL6,#0x49
0974a0  movbz r8,0xce10
0974a4  movb [r8+#0xce53],RL6
0974a8  movb RL1,0xce10
0974ac  addb RL1,#0x1
0974ae  andb RL1,#0x3f
0974b2  movb 0xce10,RL1
0974b6  cmpb RL1,0xce0f
0974ba  jmpr cc_NE,0x0974cc
0974bc  bset 0xfd96.0xb
0974be  movb RL2,0xce0f
0974c2  addb RL2,#0x1
0974c4  andb RL2,#0x3f
0974c8  movb 0xce0f,RL2
0974cc  LAB_0974cc: movb RL6,#0x50
0974d0  movbz r8,0xce10
0974d4  movb [r8+#0xce53],RL6
0974d8  movb RL1,0xce10
0974dc  addb RL1,#0x1
0974de  andb RL1,#0x3f
0974e2  movb 0xce10,RL1
0974e6  cmpb RL1,0xce0f
0974ea  jmpr cc_NE,0x0974fc
0974ec  bset 0xfd96.0xb
0974ee  movb RL2,0xce0f
0974f2  addb RL2,#0x1
0974f4  andb RL2,#0x3f
0974f8  movb 0xce0f,RL2
0974fc  LAB_0974fc: movb RL6,#0x78
097500  movbz r8,0xce10
097504  movb [r8+#0xce53],RL6
097508  movb RL1,0xce10
09750c  addb RL1,#0x1
09750e  andb RL1,#0x3f
097512  movb 0xce10,RL1
097516  cmpb RL1,0xce0f
09751a  jmpr cc_NE,0x09752c
09751c  bset 0xfd96.0xb
09751e  movb RL2,0xce0f
097522  addb RL2,#0x1
097524  andb RL2,#0x3f
097528  movb 0xce0f,RL2
09752c  LAB_09752c: movb RL6,#0x79
097530  movbz r8,0xce10
097534  movb [r8+#0xce53],RL6
097538  movb RL1,0xce10
09753c  addb RL1,#0x1
09753e  andb RL1,#0x3f
097542  movb 0xce10,RL1
097546  cmpb RL1,0xce0f
09754a  jmpr cc_NE,0x09755c
09754c  bset 0xfd96.0xb
09754e  movb RL2,0xce0f
097552  addb RL2,#0x1
097554  andb RL2,#0x3f
097558  movb 0xce0f,RL2
09755c  LAB_09755c: movb RL6,#0x76
097560  movbz r8,0xce12
097564  movb [r8+#0xce93],RL6
097568  movb RL1,0xce12
09756c  addb RL1,#0x1
09756e  andb RL1,#0x3f
097572  movb 0xce12,RL1
097576  cmpb RL1,0xce11
09757a  jmpr cc_NE,0x09758c
09757c  bset 0xfd96.0xc
09757e  movb RL2,0xce11
097582  addb RL2,#0x1
097584  andb RL2,#0x3f
097588  movb 0xce11,RL2
09758c  LAB_09758c: movb RL6,#0x34
097590  movbz r8,0xce12
097594  movb [r8+#0xce93],RL6
097598  movb RL1,0xce12
09759c  addb RL1,#0x1
09759e  andb RL1,#0x3f
0975a2  movb 0xce12,RL1
0975a6  cmpb RL1,0xce11
0975aa  jmpr cc_NE,0x0975bc
0975ac  bset 0xfd96.0xc
0975ae  movb RL2,0xce11
0975b2  addb RL2,#0x1
0975b4  andb RL2,#0x3f
0975b8  movb 0xce11,RL2
0975bc  LAB_0975bc: movb RL6,#0x0
0975be  LAB_0975be: mov r12,#0xf624
0975c2  movbz r13,RL6
0975c4  shl r13,#0x1
0975c6  add r12,r13
0975c8  mov r8,[r12]
0975ca  jmpr cc_EQ,0x0975e6
0975cc  sub r8,#0x1
0975ce  jmpr cc_NE,0x0975e4
0975d0  mov [r12],r8
0975d2  movbz r8,RL6
0975d4  shl r8,#0x2
0975d6  mov r4,[r8+#0xae44]
0975da  mov r5,[r8+#0xae46]
0975de  calls 0x0bfff8
0975e2  jmpr cc_UC,0x0975e6
0975e4  LAB_0975e4: mov [r12],r8
0975e6  LAB_0975e6: addb RL6,#0x1
0975e8  cmpb RL6,#0x23
0975ec  jmpr cc_C,0x0975be
0975ee  LAB_0975ee: add 0xf990,0xff1e
0975f2  mov r8,0xf990
0975f6  jmpa cc_NE,0x09784c
0975fa  mov r6,#0xc8
0975fe  mov 0xf990,r6
097602  movb RL6,#0x4c
097606  movbz r8,0xce12
09760a  movb [r8+#0xce93],RL6
09760e  movb RL1,0xce12
097612  addb RL1,#0x1
097614  andb RL1,#0x3f
097618  movb 0xce12,RL1
09761c  cmpb RL1,0xce11
097620  jmpr cc_NE,0x097632
097622  bset 0xfd96.0xc
097624  movb RL2,0xce11
097628  addb RL2,#0x1
09762a  andb RL2,#0x3f
09762e  movb 0xce11,RL2
097632  LAB_097632: movb RL6,#0x44
097636  movbz r8,0xce0e
09763a  movb [r8+#0xce13],RL6
09763e  movb RL1,0xce0e
097642  addb RL1,#0x1
097644  andb RL1,#0x3f
097648  movb 0xce0e,RL1
09764c  cmpb RL1,0xce0d
097650  jmpr cc_NE,0x097662
097652  bset 0xfd96.0xa
097654  movb RL2,0xce0d
097658  addb RL2,#0x1
09765a  andb RL2,#0x3f
09765e  movb 0xce0d,RL2
097662  LAB_097662: movb RL6,#0x8f
097666  movbz r8,0xce12
09766a  movb [r8+#0xce93],RL6
09766e  movb RL1,0xce12
097672  addb RL1,#0x1
097674  andb RL1,#0x3f
097678  movb 0xce12,RL1
09767c  cmpb RL1,0xce11
097680  jmpr cc_NE,0x097692
097682  bset 0xfd96.0xc
097684  movb RL2,0xce11
097688  addb RL2,#0x1
09768a  andb RL2,#0x3f
09768e  movb 0xce11,RL2
097692  LAB_097692: jb 0xfdc6.0x3,0x09769a
097696  jmpa cc_UC,0x09781a
09769a  LAB_09769a: movb RL6,#0x7
09769c  movbz r8,0xce10
0976a0  movb [r8+#0xce53],RL6
0976a4  movb RL1,0xce10
0976a8  addb RL1,#0x1
0976aa  andb RL1,#0x3f
0976ae  movb 0xce10,RL1
0976b2  cmpb RL1,0xce0f
0976b6  jmpr cc_NE,0x0976c8
0976b8  bset 0xfd96.0xb
0976ba  movb RL2,0xce0f
0976be  addb RL2,#0x1
0976c0  andb RL2,#0x3f
0976c4  movb 0xce0f,RL2
0976c8  LAB_0976c8: movb RL6,#0x21
0976cc  movbz r8,0xce12
0976d0  movb [r8+#0xce93],RL6
0976d4  movb RL1,0xce12
0976d8  addb RL1,#0x1
0976da  andb RL1,#0x3f
0976de  movb 0xce12,RL1
0976e2  cmpb RL1,0xce11
0976e6  jmpr cc_NE,0x0976f8
0976e8  bset 0xfd96.0xc
0976ea  movb RL2,0xce11
0976ee  addb RL2,#0x1
0976f0  andb RL2,#0x3f
0976f4  movb 0xce11,RL2
0976f8  LAB_0976f8: movb RL6,#0x2f
0976fc  movbz r8,0xce12
097700  movb [r8+#0xce93],RL6
097704  movb RL1,0xce12
097708  addb RL1,#0x1
09770a  andb RL1,#0x3f
09770e  movb 0xce12,RL1
097712  cmpb RL1,0xce11
097716  jmpr cc_NE,0x097728
097718  bset 0xfd96.0xc
09771a  movb RL2,0xce11
09771e  addb RL2,#0x1
097720  andb RL2,#0x3f
097724  movb 0xce11,RL2
097728  LAB_097728: movb RL6,#0x6c
09772c  movbz r8,0xce12
097730  movb [r8+#0xce93],RL6
097734  movb RL1,0xce12
097738  addb RL1,#0x1
09773a  andb RL1,#0x3f
09773e  movb 0xce12,RL1
097742  cmpb RL1,0xce11
097746  jmpr cc_NE,0x097758
097748  bset 0xfd96.0xc
09774a  movb RL2,0xce11
09774e  addb RL2,#0x1
097750  andb RL2,#0x3f
097754  movb 0xce11,RL2
097758  LAB_097758: movb RL6,#0x2c
09775c  movbz r8,0xce12
097760  movb [r8+#0xce93],RL6
097764  movb RL1,0xce12
097768  addb RL1,#0x1
09776a  andb RL1,#0x3f
09776e  movb 0xce12,RL1
097772  cmpb RL1,0xce11
097776  jmpr cc_NE,0x097788
097778  bset 0xfd96.0xc
09777a  movb RL2,0xce11
09777e  addb RL2,#0x1
097780  andb RL2,#0x3f
097784  movb 0xce11,RL2
097788  LAB_097788: movb RL6,#0x9
09778a  movbz r8,0xce12
09778e  movb [r8+#0xce93],RL6
097792  movb RL1,0xce12
097796  addb RL1,#0x1
097798  andb RL1,#0x3f
09779c  movb 0xce12,RL1
0977a0  cmpb RL1,0xce11
0977a4  jmpr cc_NE,0x0977b6
0977a6  bset 0xfd96.0xc
0977a8  movb RL2,0xce11
0977ac  addb RL2,#0x1
0977ae  andb RL2,#0x3f
0977b2  movb 0xce11,RL2
0977b6  LAB_0977b6: jnb 0xfd74.0xe,0x0977ea
0977ba  movb RL6,#0x6d
0977be  movbz r8,0xce12
0977c2  movb [r8+#0xce93],RL6
0977c6  movb RL1,0xce12
0977ca  addb RL1,#0x1
0977cc  andb RL1,#0x3f
0977d0  movb 0xce12,RL1
0977d4  cmpb RL1,0xce11
0977d8  jmpr cc_NE,0x0977ea
0977da  bset 0xfd96.0xc
0977dc  movb RL2,0xce11
0977e0  addb RL2,#0x1
0977e2  andb RL2,#0x3f
0977e6  movb 0xce11,RL2
0977ea  LAB_0977ea: movb RL6,#0x7a
0977ee  movbz r8,0xce12
0977f2  movb [r8+#0xce93],RL6
0977f6  movb RL1,0xce12
0977fa  addb RL1,#0x1
0977fc  andb RL1,#0x3f
097800  movb 0xce12,RL1
097804  cmpb RL1,0xce11
097808  jmpr cc_NE,0x09781a
09780a  bset 0xfd96.0xc
09780c  movb RL2,0xce11
097810  addb RL2,#0x1
097812  andb RL2,#0x3f
097816  movb 0xce11,RL2
09781a  LAB_09781a: movb RL6,#0x0
09781c  LAB_09781c: mov r12,#0xf66a
097820  movbz r13,RL6
097822  shl r13,#0x1
097824  add r12,r13
097826  mov r8,[r12]
097828  jmpr cc_EQ,0x097844
09782a  sub r8,#0x1
09782c  jmpr cc_NE,0x097842
09782e  mov [r12],r8
097830  movbz r8,RL6
097832  shl r8,#0x2
097834  mov r4,[r8+#0xaed0]
097838  mov r5,[r8+#0xaed2]
09783c  calls 0x0bfff8
097840  jmpr cc_UC,0x097844
097842  LAB_097842: mov [r12],r8
097844  LAB_097844: addb RL6,#0x1
097846  cmpb RL6,#0xa
09784a  jmpr cc_C,0x09781c
09784c  LAB_09784c: mov r8,0xfdf4
097850  cmp r8,#0x0
097852  jmpr cc_EQ,0x09787a
097854  LAB_097854: mov r6,0xfdf4
097858  prior r8,r6
09785a  mov r6,#0x7fff
09785e  ror r6,r8
097860  and 0xfdf4,r6
097864  shl r8,#0x2
097866  mov r4,[r8+#0xb138]
09786a  mov r5,[r8+#0xb13a]
09786e  calls 0x0bfff8
097872  mov r8,0xfdf4
097876  cmp r8,#0x0
097878  jmpr cc_NE,0x097854
09787a  LAB_09787a: movb RL6,0xce0d
09787e  cmpb RL6,0xce0e
097882  jmpr cc_EQ,0x0978aa
097884  movb RL1,RL6
097886  addb RL1,#0x1
097888  andb RL1,#0x3f
09788c  movb 0xce0d,RL1
097890  movbz r8,RL6
097892  movb RL6,[r8+#0xce13]
097896  movbz r8,RL6
097898  shl r8,#0x2
09789a  mov r4,[r8+#0xaef8]
09789e  mov r5,[r8+#0xaefa]
0978a2  calls 0x0bfff8
0978a6  jmpa cc_UC,0x09666c
0978aa  LAB_0978aa: movb RL6,0xce0f
0978ae  cmpb RL6,0xce10
0978b2  jmpr cc_EQ,0x0978da
0978b4  movb RL1,RL6
0978b6  addb RL1,#0x1
0978b8  andb RL1,#0x3f
0978bc  movb 0xce0f,RL1
0978c0  movbz r8,RL6
0978c2  movb RL6,[r8+#0xce53]
0978c6  movbz r8,RL6
0978c8  shl r8,#0x2
0978ca  mov r4,[r8+#0xaef8]
0978ce  mov r5,[r8+#0xaefa]
0978d2  calls 0x0bfff8
0978d6  jmpa cc_UC,0x09666c
0978da  LAB_0978da: movb RL6,0xce11
0978de  cmpb RL6,0xce12
0978e2  jmpr cc_EQ,0x09790a
0978e4  movb RL1,RL6
0978e6  addb RL1,#0x1
0978e8  andb RL1,#0x3f
0978ec  movb 0xce11,RL1
0978f0  movbz r8,RL6
0978f2  movb RL6,[r8+#0xce93]
0978f6  movbz r8,RL6
0978f8  shl r8,#0x2
0978fa  mov r4,[r8+#0xaef8]
0978fe  mov r5,[r8+#0xaefa]
097902  calls 0x0bfff8
097906  jmpa cc_UC,0x09666c
09790a  LAB_09790a: sub 0xf98c,0xff1e
09790e  calls 0x0dbb10
097912  jmpa cc_UC,0x09666c
*/
