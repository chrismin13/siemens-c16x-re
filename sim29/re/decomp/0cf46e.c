// lam_o2_up_resp_inhibit_10ms @ 0cf46e  (178 bytes)

/* Task 0x0F (10 ms): sets/clears upstream O2 slow-response diag inhibit bit 0xCF9A.4 from
   engine/sensor/misfire/O2 fault flags */

void lam_o2_up_resp_inhibit_10ms(void)

{
  ushort uVar1;
  
  uVar1 = v_eng_state_flags;
  if (((uVar1 & 0x8000) == 0) || (uVar1 = DAT_00fdaa, (uVar1 & 0x1000) == 0)) {
    uVar1 = DAT_00cf9a;
    DAT_00cf9a = uVar1 | 0x10;
  }
  else {
    uVar1 = v_mon_state_flags;
    if ((((((uVar1 & 0x100) == 0) &&
          ((((uVar1 = DAT_00fd72, (uVar1 & 0x100) == 0 && (uVar1 = DAT_00fd72, (uVar1 & 0x200) == 0)
             ) && (uVar1 = v_mon_flags_fd52, (uVar1 & 0x10) == 0)) &&
           ((uVar1 = v_air_maf_fault_flags, (uVar1 & 0x100) == 0 &&
            (uVar1 = v_mon_flags_fd2c, (uVar1 & 0x40) == 0)))))) &&
         (uVar1 = v_sys_cfg_flags, (uVar1 & 0x80) == 0)) &&
        (((uVar1 = v_cam_flags_a, (uVar1 & 0x4000) == 0 &&
          (uVar1 = v_misf_flags_b, (uVar1 & 0x10) == 0)) &&
         ((uVar1 = v_misf_flags_b, (uVar1 & 8) == 0 &&
          (((uVar1 = v_misf_flags_b, (uVar1 & 0x20) == 0 &&
            (uVar1 = v_sys_cfg_flags, (uVar1 & 0x2000) == 0)) &&
           (uVar1 = v_can_rx_flags_a, (uVar1 & 0x10) == 0)))))))) &&
       (uVar1 = v_eng_state_flags, (uVar1 & 0x400) == 0)) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    uVar1 = PSW;
    if (((((uVar1 & 0x40) == 0) && (uVar1 = DAT_00fdf8, (uVar1 & 0x40) == 0)) &&
        ((uVar1 = DAT_00fdf8, (uVar1 & 0x80) == 0 &&
         ((uVar1 = v_mon_flags_fd5c, (uVar1 & 0x200) == 0 && (uVar1 = DAT_00fdf8, (uVar1 & 8) == 0))
         )))) && (uVar1 = v_lam_bank1_struct, (uVar1 & 1) != 0)) {
      uVar1 = DAT_00cf9a;
      DAT_00cf9a = uVar1 & 0xffef;
    }
    else {
      uVar1 = DAT_00cf9a;
      DAT_00cf9a = uVar1 | 0x10;
    }
  }
  return;
}


/* ---- disassembly ----
0cf46e  mov [-r0],r9
0cf470  jb 0xfd30.0xf,0x0cf478
0cf474  jmpa cc_UC,0x0cf514
0cf478  LAB_0cf478: jb 0xfdaa.0xc,0x0cf480
0cf47c  jmpa cc_UC,0x0cf514
0cf480  LAB_0cf480: jb 0xfd5a.0x8,0x0cf4d8
0cf484  jmpr cc_UC,0x0cf486
0cf486  LAB_0cf486: jb 0xfd72.0x8,0x0cf4d8
0cf48a  jmpr cc_UC,0x0cf48c
0cf48c  LAB_0cf48c: jb 0xfd72.0x9,0x0cf4d8
0cf490  jmpr cc_UC,0x0cf492
0cf492  LAB_0cf492: jb 0xfd52.0x4,0x0cf4d8
0cf496  jmpr cc_UC,0x0cf498
0cf498  LAB_0cf498: jb 0xfd50.0x8,0x0cf4d8
0cf49c  jmpr cc_UC,0x0cf49e
0cf49e  LAB_0cf49e: jb 0xfd2c.0x6,0x0cf4d8
0cf4a2  jmpr cc_UC,0x0cf4a4
0cf4a4  LAB_0cf4a4: jb 0xfdf4.0x7,0x0cf4d8
0cf4a8  jmpr cc_UC,0x0cf4aa
0cf4aa  LAB_0cf4aa: jb 0xfd40.0xe,0x0cf4d8
0cf4ae  jmpr cc_UC,0x0cf4b0
0cf4b0  LAB_0cf4b0: jb 0xfd56.0x4,0x0cf4d8
0cf4b4  jmpr cc_UC,0x0cf4b6
0cf4b6  LAB_0cf4b6: jb 0xfd56.0x3,0x0cf4d8
0cf4ba  jmpr cc_UC,0x0cf4bc
0cf4bc  LAB_0cf4bc: jb 0xfd56.0x5,0x0cf4d8
0cf4c0  jmpr cc_UC,0x0cf4c2
0cf4c2  LAB_0cf4c2: jb 0xfdf4.0xd,0x0cf4d8
0cf4c6  jmpr cc_UC,0x0cf4c8
0cf4c8  LAB_0cf4c8: mov r4,0xc946
0cf4cc  jb r4.0x4,0x0cf4d8
0cf4d0  jmpr cc_UC,0x0cf4d2
0cf4d2  LAB_0cf4d2: jb 0xfd30.0xa,0x0cf4d8
0cf4d6  jmpr cc_UC,0x0cf4dc
0cf4d8  LAB_0cf4d8: bset 0xff10.0x6
0cf4da  jmpr cc_UC,0x0cf4de
0cf4dc  LAB_0cf4dc: bclr 0xff10.0x6
0cf4de  LAB_0cf4de: bmov r9.0x0,0xff10.0x6
0cf4e2  jb r9.0x0,0x0cf500
0cf4e6  jb 0xfdf8.0x6,0x0cf500
0cf4ea  jb 0xfdf8.0x7,0x0cf500
0cf4ee  jb 0xfd5c.0x9,0x0cf500
0cf4f2  jb 0xfdf8.0x3,0x0cf500
0cf4f6  mov r4,0xce28
0cf4fa  and r4,#0x1
0cf4fc  cmp r4,#0x0
0cf4fe  jmpr cc_NE,0x0cf50a
0cf500  LAB_0cf500: mov r4,#0x10
0cf504  or 0xcf9a,r4
0cf508  jmpr cc_UC,0x0cf51c
0cf50a  LAB_0cf50a: mov r4,#0xffef
0cf50e  and 0xcf9a,r4
0cf512  jmpr cc_UC,0x0cf51c
0cf514  LAB_0cf514: mov r4,#0x10
0cf518  or 0xcf9a,r4
0cf51c  LAB_0cf51c: mov r9,[r0+]
0cf51e  rets
*/
