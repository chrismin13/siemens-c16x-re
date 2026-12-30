// cru_tq_limit_10ms @ 0d230c  (158 bytes)

/* 10 ms (task 0x15 0d28aa) cruise torque ceiling & inhibit interface: scales torque headroom
   (0xD3FA-0xD3FC)/(0xD398-0xD3A2) -> 0xD24E, computes 0xD250 = 0xA00/0xE44A, evaluates 10
   fault/mode inhibits -> 0xFD70.5 after 1 s */

void cru_tq_limit_10ms(void)

{
  undefined2 uVar1;
  byte bVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  
  uVar4 = v_eng_state_flags;
  if ((uVar4 & 0x100) == 0) {
    uVar7 = v_tq_max;
    uVar1 = v_tq_min;
    uVar6 = lib_sub_sat_s16(uVar7,uVar1);
    uVar7 = v_tq_stat_lim_min;
    uVar1 = v_tq_res_max;
    uVar7 = lib_sub_sat_s16(uVar7,uVar1);
    uVar7 = lib_muldiv_s16_u16_s16_sat_u16(uVar7,0x8000,uVar6);
    v_cru_tq_ceiling = uVar7;
  }
  uVar7 = v_gear_ratio_raw;
  uVar7 = lib_div_shl16_rnd_sat(0xa00,uVar7);
  DAT_00d250 = uVar7;
  bVar2 = DAT_00e2fa;
  if (bVar2 < 100) {
    cVar3 = DAT_00e2fa;
    DAT_00e2fa = cVar3 + '\x01';
  }
  else {
    uVar4 = v_vss_tc_flags;
    if (((((((uVar4 & 0x10) == 0) && (uVar4 = v_mon_flags_fd2c, (uVar4 & 0x800) == 0)) &&
          (uVar4 = v_obd_byp_clutch_flags, (uVar4 & 0x800) == 0)) &&
         ((uVar4 = v_mon_state_flags, (uVar4 & 0x100) == 0 &&
          (uVar4 = v_sys_cfg_flags, (uVar4 & 0x20) == 0)))) &&
        ((uVar4 = v_sys_cfg_flags, (uVar4 & 0x100) == 0 &&
         ((uVar4 = v_sys_cfg_flags, (uVar4 & 0x200) == 0 &&
          (uVar4 = v_can_cat_flags_fd24, (uVar4 & 1) == 0)))))) &&
       ((uVar4 = v_sys_cfg_flags, (uVar4 & 0x400) == 0 &&
        ((uVar4 = v_vid_o2_flags, (uVar4 & 0x20) != 0 &&
         (uVar4 = v_can_cat_flags_fd24, (uVar4 & 2) == 0)))))) {
      uVar4 = PSW;
      PSW = uVar4 & 0xffbf;
    }
    else {
      uVar4 = PSW;
      PSW = uVar4 | 0x40;
    }
    uVar7 = DAT_00fd70;
    uVar5 = PSW;
    uVar4 = DAT_00fd70;
    DAT_00fd70 = uVar4 & 0xffdf | ((uVar5 & 0x40) >> 6) << 5;
  }
  uVar4 = DAT_00fd70;
  DAT_00fd70 = uVar4 & 0xffbf;
  return;
}


/* ---- disassembly ----
0d230c  jb 0xfd30.0x8,0x0d233a
0d2310  mov r12,0xd398
0d2314  mov r13,0xd3a2
0d2318  calls 0x09904a
0d231c  mov [-r0],r4
0d231e  mov r12,0xd3fa
0d2322  mov r13,0xd3fc
0d2326  calls 0x09904a
0d232a  mov r12,r4
0d232c  mov r13,#0x8000
0d2330  mov r14,[r0+]
0d2332  calls 0x0987ba
0d2336  mov 0xd24e,r4
0d233a  LAB_0d233a: mov r12,#0xa00
0d233e  mov r13,0xe44a
0d2342  calls 0x098770
0d2346  mov 0xd250,r4
0d234a  movb RL4,0xe2fa
0d234e  cmpb RL4,#0x64
0d2352  jmpr cc_C,0x0d23a2
0d2354  jb 0xfd8c.0x4,0x0d2396
0d2358  jmpr cc_UC,0x0d235a
0d235a  LAB_0d235a: jb 0xfd2c.0xb,0x0d2396
0d235e  jmpr cc_UC,0x0d2360
0d2360  LAB_0d2360: jb 0xfd12.0xb,0x0d2396
0d2364  jmpr cc_UC,0x0d2366
0d2366  LAB_0d2366: jb 0xfd5a.0x8,0x0d2396
0d236a  jmpr cc_UC,0x0d236c
0d236c  LAB_0d236c: jb 0xfdf4.0x5,0x0d2396
0d2370  jmpr cc_UC,0x0d2372
0d2372  LAB_0d2372: jb 0xfdf4.0x8,0x0d2396
0d2376  jmpr cc_UC,0x0d2378
0d2378  LAB_0d2378: jb 0xfdf4.0x9,0x0d2396
0d237c  jmpr cc_UC,0x0d237e
0d237e  LAB_0d237e: jb 0xfd24.0x0,0x0d2396
0d2382  jmpr cc_UC,0x0d2384
0d2384  LAB_0d2384: jb 0xfdf4.0xa,0x0d2396
0d2388  jmpr cc_UC,0x0d238a
0d238a  LAB_0d238a: jb 0xfd88.0x5,0x0d2390
0d238e  jmpr cc_UC,0x0d2396
0d2390  LAB_0d2390: jb 0xfd24.0x1,0x0d2396
0d2394  jmpr cc_UC,0x0d239a
0d2396  LAB_0d2396: bset 0xff10.0x6
0d2398  jmpr cc_UC,0x0d239c
0d239a  LAB_0d239a: bclr 0xff10.0x6
0d239c  LAB_0d239c: bmov 0xfd70.0x5,0xff10.0x6
0d23a0  jmpr cc_UC,0x0d23a6
0d23a2  LAB_0d23a2: subb 0xe2fa,0xff1e
0d23a6  LAB_0d23a6: bclr 0xfd70.0x6
0d23a8  rets
*/
