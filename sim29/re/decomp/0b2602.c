// ign_mon_inhibit_eval @ 0b2602  (298 bytes)

/* Evaluate fault/mode flags (cam, misfire, coil, CAN, DTCs 0x92740/754/682/68C) to set
   ignition/knock inhibit 0xFD38.7 and 0xFD38.8 */

void ign_mon_inhibit_eval(void)

{
  ushort uVar1;
  char cVar2;
  ushort uVar3;
  
  uVar1 = v_mon_state_flags;
  if ((((((((uVar1 & 0x100) == 0) && (uVar1 = DAT_00fd72, (uVar1 & 0x100) == 0)) &&
         (uVar1 = DAT_00fd78, (uVar1 & 2) == 0)) &&
        ((uVar1 = DAT_00fd72, (uVar1 & 0x200) == 0 &&
         (uVar1 = v_air_maf_fault_flags, (uVar1 & 0x100) == 0)))) &&
       (uVar1 = v_mon_flags_fd52, (uVar1 & 0x10) == 0)) &&
      (((uVar1 = v_sys_cfg_flags, (uVar1 & 0x80) == 0 &&
        (uVar1 = v_thr_misf_flags, (uVar1 & 0x8000) == 0)) &&
       ((uVar1 = v_misf_flags_b, (uVar1 & 8) == 0 &&
        (((uVar1 = v_misf_flags_b, (uVar1 & 0x20) == 0 &&
          (uVar1 = v_sys_cfg_flags, (uVar1 & 0x2000) == 0)) &&
         (uVar1 = v_mon_flags_fd2c, (uVar1 & 0x40) == 0)))))))) &&
     ((uVar1 = v_can_rx_flags_a, (uVar1 & 0x10) == 0 &&
      (uVar1 = v_ign_flags_b, (uVar1 & 0x100) == 0)))) {
    uVar1 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar1 = PSW;
    if ((uVar1 & 0x40) == 0) {
      uVar1 = PSW;
      uVar3 = PSW;
      PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
      uVar1 = PSW;
      if ((((uVar1 & 0x40) == 0) && (cVar2 = DAT_00cc63, cVar2 == '\0')) &&
         (cVar2 = DAT_00cd79, cVar2 == '\0')) {
        uVar1 = PSW;
        uVar3 = PSW;
        PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
        uVar1 = PSW;
        if ((uVar1 & 0x40) == 0) {
          uVar1 = PSW;
          uVar3 = PSW;
          PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
          uVar1 = PSW;
          if ((((uVar1 & 0x40) == 0) && (uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x800) == 0)) &&
             (uVar1 = v_obd_lam_psp_flags, (uVar1 & 0x1000) == 0)) {
            uVar1 = PSW;
            PSW = uVar1 & 0xffbf;
            goto LAB_0b26fa;
          }
        }
      }
    }
  }
  uVar1 = PSW;
  PSW = uVar1 | 0x40;
LAB_0b26fa:
  uVar1 = PSW;
  if ((DAT_0f2271 == '\0') && ((uVar1 & 0x40) != 0)) {
    uVar1 = v_ign_flags_a;
    v_ign_flags_a = uVar1 | 0x80;
  }
  else {
    uVar1 = v_ign_flags_a;
    v_ign_flags_a = uVar1 & 0xff7f;
  }
  uVar1 = v_evap_flags_fd2a;
  if (((uVar1 & 0x1000) == 0) &&
     ((uVar1 = v_fan_evap_flags_fd28, (uVar1 & 0x2000) == 0 ||
      (uVar1 = v_evap_vapor_conc, DAT_0f1898 < uVar1)))) {
    uVar1 = v_ign_flags_a;
    v_ign_flags_a = uVar1 | 0x100;
  }
  else {
    uVar1 = v_ign_flags_a;
    v_ign_flags_a = uVar1 & 0xfeff;
  }
  return;
}


/* ---- disassembly ----
0b2602  mov [-r0],r9
0b2604  jnb 0xfd5a.0x8,0x0b260c
0b2608  jmpa cc_UC,0x0b26f4
0b260c  LAB_0b260c: jmpr cc_UC,0x0b260e
0b260e  LAB_0b260e: jnb 0xfd72.0x8,0x0b2616
0b2612  jmpa cc_UC,0x0b26f4
0b2616  LAB_0b2616: jmpr cc_UC,0x0b2618
0b2618  LAB_0b2618: jnb 0xfd78.0x1,0x0b2620
0b261c  jmpa cc_UC,0x0b26f4
0b2620  LAB_0b2620: jmpr cc_UC,0x0b2622
0b2622  LAB_0b2622: jnb 0xfd72.0x9,0x0b262a
0b2626  jmpa cc_UC,0x0b26f4
0b262a  LAB_0b262a: jmpr cc_UC,0x0b262c
0b262c  LAB_0b262c: jnb 0xfd50.0x8,0x0b2634
0b2630  jmpa cc_UC,0x0b26f4
0b2634  LAB_0b2634: jmpr cc_UC,0x0b2636
0b2636  LAB_0b2636: jnb 0xfd52.0x4,0x0b263e
0b263a  jmpa cc_UC,0x0b26f4
0b263e  LAB_0b263e: jmpr cc_UC,0x0b2640
0b2640  LAB_0b2640: jnb 0xfdf4.0x7,0x0b2648
0b2644  jmpa cc_UC,0x0b26f4
0b2648  LAB_0b2648: jmpr cc_UC,0x0b264a
0b264a  LAB_0b264a: jnb 0xfd0e.0xf,0x0b2652
0b264e  jmpa cc_UC,0x0b26f4
0b2652  LAB_0b2652: jmpr cc_UC,0x0b2654
0b2654  LAB_0b2654: jb 0xfd56.0x3,0x0b26f4
0b2658  jmpr cc_UC,0x0b265a
0b265a  LAB_0b265a: jb 0xfd56.0x5,0x0b26f4
0b265e  jmpr cc_UC,0x0b2660
0b2660  LAB_0b2660: jb 0xfdf4.0xd,0x0b26f4
0b2664  jmpr cc_UC,0x0b2666
0b2666  LAB_0b2666: jb 0xfd2c.0x6,0x0b26f4
0b266a  jmpr cc_UC,0x0b266c
0b266c  LAB_0b266c: mov r4,0xc946
0b2670  jb r4.0x4,0x0b26f4
0b2674  jmpr cc_UC,0x0b2676
0b2676  LAB_0b2676: jb 0xfd3a.0x8,0x0b26f4
0b267a  jmpr cc_UC,0x0b267c
0b267c  LAB_0b267c: mov r4,0x6740
0b2680  mov r5,[r4]
0b2682  shr r5,#0x8
0b2684  and r5,#0x1
0b2686  cmp r5,#0x0
0b2688  bmovn 0xff10.0x6,0xff10.0x3
0b268c  jb 0xff10.0x6,0x0b26f4
0b2690  jmpr cc_UC,0x0b2692
0b2692  LAB_0b2692: mov r4,0x6754
0b2696  mov r5,[r4]
0b2698  shr r5,#0x8
0b269a  and r5,#0x1
0b269c  cmp r5,#0x0
0b269e  bmovn 0xff10.0x6,0xff10.0x3
0b26a2  jb 0xff10.0x6,0x0b26f4
0b26a6  jmpr cc_UC,0x0b26a8
0b26a8  LAB_0b26a8: movb RL4,0xcc63
0b26ac  cmpb RL4,#0x0
0b26ae  jmpr cc_NE,0x0b26f4
0b26b0  jmpr cc_UC,0x0b26b2
0b26b2  LAB_0b26b2: movb RL4,0xcd79
0b26b6  cmpb RL4,#0x0
0b26b8  jmpr cc_NE,0x0b26f4
0b26ba  jmpr cc_UC,0x0b26bc
0b26bc  LAB_0b26bc: mov r4,0x6682
0b26c0  mov r5,[r4]
0b26c2  shr r5,#0x8
0b26c4  and r5,#0x1
0b26c6  cmp r5,#0x0
0b26c8  bmovn 0xff10.0x6,0xff10.0x3
0b26cc  jb 0xff10.0x6,0x0b26f4
0b26d0  jmpr cc_UC,0x0b26d2
0b26d2  LAB_0b26d2: mov r4,0x668c
0b26d6  mov r5,[r4]
0b26d8  shr r5,#0x8
0b26da  and r5,#0x1
0b26dc  cmp r5,#0x0
0b26de  bmovn 0xff10.0x6,0xff10.0x3
0b26e2  jb 0xff10.0x6,0x0b26f4
0b26e6  jmpr cc_UC,0x0b26e8
0b26e8  LAB_0b26e8: jb 0xfd5e.0xb,0x0b26f4
0b26ec  jmpr cc_UC,0x0b26ee
0b26ee  LAB_0b26ee: jb 0xfd5e.0xc,0x0b26f4
0b26f2  jmpr cc_UC,0x0b26f8
0b26f4  LAB_0b26f4: bset 0xff10.0x6
0b26f6  jmpr cc_UC,0x0b26fa
0b26f8  LAB_0b26f8: bclr 0xff10.0x6
0b26fa  LAB_0b26fa: bmov r9.0x0,0xff10.0x6
0b26fe  movb RL4,0x2271
0b2702  cmpb RL4,#0x0
0b2704  jmpr cc_NE,0x0b270e
0b2706  jnb r9.0x0,0x0b270e
0b270a  bset 0xfd38.0x7
0b270c  jmpr cc_UC,0x0b2710
0b270e  LAB_0b270e: bclr 0xfd38.0x7
0b2710  LAB_0b2710: jb 0xfd2a.0xc,0x0b2722
0b2714  jnb 0xfd28.0xd,0x0b2726
0b2718  mov r4,0xc9f0
0b271c  cmp r4,0x1898
0b2720  jmpr cc_UGT,0x0b2726
0b2722  LAB_0b2722: bclr 0xfd38.0x8
0b2724  jmpr cc_UC,0x0b2728
0b2726  LAB_0b2726: bset 0xfd38.0x8
0b2728  LAB_0b2728: mov r9,[r0+]
0b272a  rets
*/
