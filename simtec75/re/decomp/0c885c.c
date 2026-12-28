// tq_revlim_arbiter @ 0c885c  (1054 bytes)

/* task 0x76 (100 ms Q3): computes Vmax rpm cap 0xE1C4, 9 individual limp/standstill/sensor caps
   0xCAE7..CAEF (incl L2 limp 0xCAEB = 1504 rpm), per-gear redline 0xE1C2 (6496 rpm), min ->
   v_rpm_limit 0xE1C0; reports P0219 (0x5C) > 7136 rpm */

void tq_revlim_arbiter(void)

{
  byte bVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  
  if (c_revlim_vmax_override != 0) {
    v_vmax_kmh = c_revlim_vmax_override;
  }
  if (((v_eng_flags & 1) != 0) || ((v_eng_flags & 2) != 0)) {
    DAT_00e1cc = 0;
    DAT_00e1c6 = 0;
    DAT_00e1c8 = 0;
  }
  uVar3 = DAT_00e1cc;
  if ((v_vmax_kmh < 0xfe) &&
     ((((DAT_00cbbd != -1 || (DAT_00cbbe != -1)) || (DAT_00c7aa != -1)) ||
      ((DAT_00c7ab != -1 || ((DAT_00fd32 & 0x800) != 0)))))) {
    if (((DAT_00fda0 & 8) == 0) && ((v_flt_active_50 & 0x40) == 0)) {
      v_idle_revlim_flags = v_idle_revlim_flags & 63999;
      DAT_00e1cc = lib_lerp_u16(DAT_00e1cc,v_speed_x128 << 1,c_revlim_vmax_spd_filt);
      DAT_00e1c6 = lib_lerp_u16(DAT_00e1c6,v_rpm,c_revlim_vmax_rpm_filt);
      uVar2 = lib_sub_sat_u16(DAT_00e1cc,uVar3);
      uVar3 = lib_add_sat_u16(DAT_00e1c8,uVar2);
      DAT_00e1c8 = (short)((uint)uVar3 * (uint)c_revlim_vmax_dspd_gain >> 0x10);
      if (DAT_00e1c8 >> 0xf < 0) {
        DAT_00e1c8 = 0;
      }
      DAT_00e1ca = lib_sub_sat_u16((ushort)v_vmax_kmh << 8,DAT_00e1c8);
      uVar4 = lib_sub_sat_u16(DAT_00e1ca,(ushort)c_revlim_vmax_band << 8);
      uVar3 = DAT_00e1cc;
      if (DAT_00e1cc <= uVar4) {
        uVar3 = uVar4;
      }
      DAT_00e1ce = lib_div_u32_u16_rnd_sat(DAT_00e1ca << 0xf,DAT_00e1ca >> 1,uVar3);
      uVar3 = (ushort)c_revlim_vmax_band;
      uVar4 = lib_sub_sat_u16(DAT_00e1ca,DAT_00e1cc);
      if (uVar4 < uVar3 * 0x100) {
        v_idle_revlim_flags = v_idle_revlim_flags | 0x4000;
        v_rpm_limit_vmax =
             (ushort)((uint)DAT_00e1c6 * (uint)DAT_00e1ce) >> 0xf |
             (short)((uint)DAT_00e1c6 * (uint)DAT_00e1ce >> 0x10) << 1;
        if (0x1fe0 < v_rpm_limit_vmax) {
          v_rpm_limit_vmax = 0x1fe0;
        }
        if (v_rpm_limit_vmax <= c_revlim_vmax_min_rpm) {
          v_rpm_limit_vmax = c_revlim_vmax_min_rpm;
        }
      }
      else {
        v_idle_revlim_flags = v_idle_revlim_flags & 0xbfff;
LAB_0c8a2e:
        v_rpm_limit_vmax = 0x1fe0;
      }
    }
    else {
      v_idle_revlim_flags = v_idle_revlim_flags & 63999 | 0x4000;
      if ((v_start_gear_flags & 0x80) == 0) {
        v_rpm_limit_vmax = (ushort)c_revlim_vmax_vss_man * (ushort)v_vmax_kmh;
      }
      else if ((DAT_00fd30 & 0x20) == 0) {
        uVar3 = lib_step1d_u8_x8(0x9f9a,v_can_tcu_gear);
        v_rpm_limit_vmax = (uVar3 & 0xff) * (ushort)v_vmax_kmh;
      }
      else {
        v_rpm_limit_vmax = (ushort)c_revlim_vmax_vss_ezt_d * (ushort)v_vmax_kmh;
      }
      if (0x1fe0 < v_rpm_limit_vmax) goto LAB_0c8a2e;
    }
  }
  else {
    v_rpm_limit_vmax = 0x1fe0;
    v_idle_revlim_flags = v_idle_revlim_flags & 0xb9ff;
  }
  if (((v_start_gear_flags & 0x80) == 0) && (v_vehicle_speed < c_revlim_standstill_kmh)) {
    v_revlim_standstill = c_revlim_standstill;
    v_idle_revlim_flags = v_idle_revlim_flags | 0x1000;
  }
  else {
    v_revlim_standstill = 0xff;
    v_idle_revlim_flags = v_idle_revlim_flags & 0xefff;
  }
  if (((v_start_gear_flags & 0x80) == 0) &&
     (((DAT_00fda0 & 8) != 0 ||
      (((DAT_00fda0 & 8) == 0 && (c_revlim_vss_flt_gear <= v_gear_copy_a)))))) {
    v_revlim_vss_flt = c_revlim_vss_flt;
    v_idle_revlim_flags = v_idle_revlim_flags | 0x2000;
  }
  else {
    v_revlim_vss_flt = 0xff;
    v_idle_revlim_flags = v_idle_revlim_flags & 0xdfff;
  }
  if (((v_start_gear_flags & 0x80) == 0) ||
     (((DAT_00fda0 & 8) == 0 &&
      (((DAT_00fda0 & 8) != 0 ||
       (((c_revlim_ezt_n_spd_lo <= v_vehicle_speed || (v_gear_copy_b != '\0')) &&
        ((c_revlim_ezt_n_spd_hi <= v_vehicle_speed || (v_gear_copy_b == '\0')))))))))) {
    v_revlim_auto_pn = 0xff;
    v_idle_revlim_flags = v_idle_revlim_flags & 0xf7ff;
  }
  else {
    v_revlim_auto_pn = c_revlim_ezt_n_rpm32;
    v_idle_revlim_flags = v_idle_revlim_flags | 0x800;
  }
  if ((v_thr_limp_level & 0x14) == 0) {
    v_revlim_thr_limp = 0xff;
  }
  else if ((v_thr_limp_level & 4) == 0) {
    v_idle_revlim_flags = v_idle_revlim_flags | 0x600;
    v_revlim_thr_limp = c_revlim_thr_limp;
  }
  else {
    v_idle_revlim_flags = v_idle_revlim_flags | 0x200;
    v_revlim_thr_limp = lib_map1d_u8_x8(0x9f7a,v_pedal_pos);
  }
  if ((v_mon_faults_a & 0x1000) == 0) {
    v_revlim_mon_limp = 0xff;
  }
  else {
    v_idle_revlim_flags = v_idle_revlim_flags | 0x600;
    v_revlim_mon_limp = c_mon_limp_rpm_limit;
  }
  if ((((v_start_gear_flags & 0x80) == 0) || ((DAT_00fd2e & 0x4000) == 0)) ||
     (v_oil_temp <= c_revlim_overheat_oil)) {
    v_revlim_overheat = 0xff;
  }
  else {
    v_idle_revlim_flags = v_idle_revlim_flags | 0x200;
    v_revlim_overheat = c_revlim_overheat_rpm32;
  }
  if ((((v_start_gear_flags & 0x80) == 0) || ((v_start_gear_flags & 0x40) == 0)) ||
     (((DAT_00fda0 & 8) != 0 ||
      ((v_rpm <= c_revlim_ezt_stall_rpm32 || (c_revlim_ezt_stall_spd <= v_vehicle_speed)))))) {
    v_revlim_auto_stall = 0xff;
  }
  else {
    v_revlim_auto_stall = c_revlim_ezt_stall_rpm32;
  }
  if ((v_crk_flags2 & 4) == 0) {
    v_revlim_crk_limp = 0xff;
  }
  else {
    v_revlim_crk_limp = c_revlim_crk_limp;
  }
  if ((v_crk_flags2 & 8) == 0) {
    v_revlim_cam_limp = 0xff;
  }
  else {
    v_revlim_cam_limp = c_revlim_cam_limp;
  }
  if ((v_idle_revlim_flags & 0x20) != 0) {
    if (c_revlim_p0219_rpm32 < v_rpm32) {
      obd_fault_report_deb(0x5c,1);
    }
    else {
      obd_fault_report_deb(0x5c,0);
    }
    v_flt_active_50 = v_flt_active_50 & 0xefff | ((v_flt_status_tmp & 2) >> 1) << 0xc;
  }
  if (v_trans_mode != '\0') {
    if (v_trans_mode == '\x02') {
      bVar1 = lib_step1d_u8_x8(0x9f8a,v_gear);
      goto LAB_0c8bf8;
    }
    if (v_trans_mode == '\x01') {
      bVar1 = lib_step1d_u8_x8(0x9f92,v_gear);
      goto LAB_0c8bf8;
    }
  }
  bVar1 = lib_step1d_u8_x8(0x9f82,v_gear);
LAB_0c8bf8:
  v_rpm_limit_gear = (ushort)bVar1 << 5;
  bVar5 = v_revlim_standstill;
  if (bVar1 < v_revlim_standstill) {
    bVar5 = bVar1;
  }
  bVar1 = v_revlim_vss_flt;
  if (bVar5 < v_revlim_vss_flt) {
    bVar1 = bVar5;
  }
  bVar5 = v_revlim_auto_pn;
  if (bVar1 < v_revlim_auto_pn) {
    bVar5 = bVar1;
  }
  bVar1 = v_revlim_thr_limp;
  if (bVar5 < v_revlim_thr_limp) {
    bVar1 = bVar5;
  }
  bVar5 = v_revlim_mon_limp;
  if (bVar1 < v_revlim_mon_limp) {
    bVar5 = bVar1;
  }
  bVar1 = v_revlim_overheat;
  if (bVar5 < v_revlim_overheat) {
    bVar1 = bVar5;
  }
  bVar5 = v_revlim_auto_stall;
  if (bVar1 < v_revlim_auto_stall) {
    bVar5 = bVar1;
  }
  bVar1 = v_revlim_crk_limp;
  if (bVar5 < v_revlim_crk_limp) {
    bVar1 = bVar5;
  }
  bVar5 = v_revlim_cam_limp;
  if (bVar1 < v_revlim_cam_limp) {
    bVar5 = bVar1;
  }
  v_rpm_limit = v_rpm_limit_vmax;
  if ((ushort)bVar5 * 0x20 < v_rpm_limit_vmax) {
    v_rpm_limit = (ushort)bVar5 << 5;
  }
  return;
}


/* ---- disassembly ----
0c885c  mov [-r0],r9
0c885e  mov [-r0],r8
0c8860  mov [-r0],r6
0c8862  bclr 0xfd5e.0x9
0c8864  bclr 0xfd5e.0xa
0c8866  movb RL1,0x43b
0c886a  cmpb RL1,#0x0
0c886c  jmpr cc_ULE,0x0c8872
0c886e  movb 0xc8b6,RL1
0c8872  LAB_0c8872: jb 0xfdbe.0x0,0x0c887a
0c8876  jnb 0xfdbe.0x1,0x0c8886
0c887a  LAB_0c887a: mov 0xe1cc,0xff1c
0c887e  mov 0xe1c6,0xff1c
0c8882  mov 0xe1c8,0xff1c
0c8886  LAB_0c8886: movbz r8,0xc8b6
0c888a  cmp r8,#0xfd
0c888e  jmpa cc_SGT,0x0c8a3e
0c8892  movb RL6,0xcbbd
0c8896  cmpb RL6,#0xff
0c889a  jmpr cc_C,0x0c88c2
0c889c  movb RL1,0xcbbe
0c88a0  cmpb RL1,#0xff
0c88a4  jmpr cc_C,0x0c88c2
0c88a6  movb RL2,0xc7aa
0c88aa  cmpb RL2,#0xff
0c88ae  jmpr cc_C,0x0c88c2
0c88b0  movb RL3,0xc7ab
0c88b4  cmpb RL3,#0xff
0c88b8  jmpr cc_C,0x0c88c2
0c88ba  jb 0xfd32.0xb,0x0c88c2
0c88be  jmpa cc_UC,0x0c8a3e
0c88c2  LAB_0c88c2: jnb 0xfda0.0x3,0x0c88ca
0c88c6  jmpa cc_UC,0x0c89e6
0c88ca  LAB_0c88ca: jnb 0xfda8.0x6,0x0c88d2
0c88ce  jmpa cc_UC,0x0c89e6
0c88d2  LAB_0c88d2: mov r9,0xe1cc
0c88d6  mov r8,0xe694
0c88da  shl r8,#0x1
0c88dc  mov r12,r9
0c88de  mov r13,r8
0c88e0  mov r14,0x8ac
0c88e4  calls 0x0a438a
0c88e8  mov 0xe1cc,r4
0c88ec  mov r12,0xe1c6
0c88f0  mov r13,0xe15a
0c88f4  mov r14,0x6a0
0c88f8  calls 0x0a438a
0c88fc  mov 0xe1c6,r4
0c8900  mov r12,0xe1cc
0c8904  mov r13,r9
0c8906  calls 0x0a4eb2
0c890a  mov r13,r4
0c890c  mov r12,0xe1c8
0c8910  calls 0x0a42e6
0c8914  mov r9,r4
0c8916  mov r8,0x8a6
0c891a  mulu r9,r8
0c891c  mov r6,0xfe0c
0c8920  mov r9,r6
0c8922  ashr r6,#0xf
0c8924  mov r12,r9
0c8926  mov r13,r6
0c8928  sub r12,#0x0
0c892a  subc r13,#0x0
0c892c  jmpr cc_SGE,0x0c8932
0c892e  mov r8,#0x0
0c8930  jmpr cc_UC,0x0c8934
0c8932  LAB_0c8932: mov r8,r9
0c8934  LAB_0c8934: mov 0xe1c8,r8
0c8938  movbz r8,0xc8b6
0c893c  shl r8,#0x8
0c893e  mov r12,r8
0c8940  mov r13,0xe1c8
0c8944  calls 0x0a4eb2
0c8948  mov 0xe1ca,r4
0c894c  mov r12,r4
0c894e  movbz r13,0x439
0c8952  shl r13,#0x8
0c8954  calls 0x0a4eb2
0c8958  mov r8,r4
0c895a  cmp r8,0xe1cc
0c895e  jmpr cc_NC,0x0c8966
0c8960  mov r12,0xe1cc
0c8964  jmpr cc_UC,0x0c8968
0c8966  LAB_0c8966: mov r12,r8
0c8968  LAB_0c8968: mov r8,#0x0
0c896a  mov r9,r12
0c896c  mov r6,r8
0c896e  mov r12,0xe1ca
0c8972  mov r13,#0x0
0c8974  mov r14,r12
0c8976  shl r12,#0xf
0c8978  shl r13,#0xf
0c897a  shr r14,#0x1
0c897c  or r13,r14
0c897e  mov r14,r9
0c8980  calls 0x0a4528
0c8984  mov 0xe1ce,r4
0c8988  movbz r8,0x439
0c898c  shl r8,#0x8
0c898e  mov r12,0xe1ca
0c8992  mov r13,0xe1cc
0c8996  calls 0x0a4eb2
0c899a  mov r9,r4
0c899c  mov r6,#0x0
0c899e  mov r12,#0x0
0c89a0  sub r9,r8
0c89a2  subc r6,r12
0c89a4  jmpr cc_SGE,0x0c89e2
0c89a6  bset 0xfd5e.0xe
0c89a8  mov r8,0xe1c6
0c89ac  mov r6,0xe1ce
0c89b0  mulu r8,r6
0c89b2  mov r9,0xfe0c
0c89b6  mov r8,0xfe0e
0c89ba  mov r13,r9
0c89bc  shr r8,#0xf
0c89be  shr r9,#0xf
0c89c0  shl r13,#0x1
0c89c2  or r8,r13
0c89c4  mov r12,r8
0c89c6  cmp r12,#0x1fe0
0c89ca  jmpr cc_ULE,0x0c89d0
0c89cc  mov r12,#0x1fe0
0c89d0  LAB_0c89d0: cmp r12,0x69e
0c89d4  jmpr cc_ULE,0x0c89d8
0c89d6  jmpr cc_UC,0x0c89dc
0c89d8  LAB_0c89d8: mov r12,0x69e
0c89dc  LAB_0c89dc: mov 0xe1c4,r12
0c89e0  jmpr cc_UC,0x0c8a48
0c89e2  LAB_0c89e2: bclr 0xfd5e.0xe
0c89e4  jmpr cc_UC,0x0c8a2e
0c89e6  LAB_0c89e6: bset 0xfd5e.0xe
0c89e8  jb 0xfdc4.0x7,0x0c89fc
0c89ec  movbz r8,0x20d
0c89f0  movbz r9,0xc8b6
0c89f4  mul r8,r9
0c89f6  mov r12,0xfe0e
0c89fa  jmpr cc_UC,0x0c8a28
0c89fc  LAB_0c89fc: jnb 0xfd30.0x5,0x0c8a10
0c8a00  movbz r8,0x20c
0c8a04  movbz r9,0xc8b6
0c8a08  mul r8,r9
0c8a0a  mov r12,0xfe0e
0c8a0e  jmpr cc_UC,0x0c8a28
0c8a10  LAB_0c8a10: mov r12,#0x9f9a
0c8a14  movbz r13,0xc77f
0c8a18  calls 0x0a3fdc
0c8a1c  movbz r12,RL4
0c8a1e  movbz r8,0xc8b6
0c8a22  mulu r12,r8
0c8a24  mov r12,0xfe0e
0c8a28  LAB_0c8a28: cmp r12,#0x1fe0
0c8a2c  jmpr cc_ULE,0x0c8a38
0c8a2e  LAB_0c8a2e: mov r8,#0x1fe0
0c8a32  mov 0xe1c4,r8
0c8a36  jmpr cc_UC,0x0c8a48
0c8a38  LAB_0c8a38: mov 0xe1c4,r12
0c8a3c  jmpr cc_UC,0x0c8a48
0c8a3e  LAB_0c8a3e: mov r8,#0x1fe0
0c8a42  mov 0xe1c4,r8
0c8a46  bclr 0xfd5e.0xe
0c8a48  LAB_0c8a48: jb 0xfdc4.0x7,0x0c8a62
0c8a4c  movb RL6,0xcbc6
0c8a50  cmpb RL6,0x451
0c8a54  jmpr cc_NC,0x0c8a62
0c8a56  movb RL1,0x278
0c8a5a  movb 0xcae7,RL1
0c8a5e  bset 0xfd5e.0xc
0c8a60  jmpr cc_UC,0x0c8a68
0c8a62  LAB_0c8a62: movb 0xcae7,0xff1e
0c8a66  bclr 0xfd5e.0xc
0c8a68  LAB_0c8a68: jb 0xfdc4.0x7,0x0c8a8a
0c8a6c  jb 0xfda0.0x3,0x0c8a7e
0c8a70  jb 0xfda0.0x3,0x0c8a8a
0c8a74  movb RL6,0xcbc2
0c8a78  cmpb RL6,0x1bc
0c8a7c  jmpr cc_C,0x0c8a8a
0c8a7e  LAB_0c8a7e: movb RL6,0x274
0c8a82  movb 0xcae9,RL6
0c8a86  bset 0xfd5e.0xd
0c8a88  jmpr cc_UC,0x0c8a90
0c8a8a  LAB_0c8a8a: movb 0xcae9,0xff1e
0c8a8e  bclr 0xfd5e.0xd
0c8a90  LAB_0c8a90: jnb 0xfdc4.0x7,0x0c8aca
0c8a94  jb 0xfda0.0x3,0x0c8abe
0c8a98  jb 0xfda0.0x3,0x0c8aca
0c8a9c  movb RL6,0xcbc6
0c8aa0  cmpb RL6,0x446
0c8aa4  jmpr cc_NC,0x0c8aac
0c8aa6  movb RL1,0xcbc3
0c8aaa  jmpr cc_EQ,0x0c8abe
0c8aac  LAB_0c8aac: movb RL6,0xcbc6
0c8ab0  cmpb RL6,0x447
0c8ab4  jmpr cc_NC,0x0c8aca
0c8ab6  movb RL1,0xcbc3
0c8aba  cmpb RL1,#0x0
0c8abc  jmpr cc_ULE,0x0c8aca
0c8abe  LAB_0c8abe: movb RL6,0x26d
0c8ac2  movb 0xcae8,RL6
0c8ac6  bset 0xfd5e.0xb
0c8ac8  jmpr cc_UC,0x0c8ad0
0c8aca  LAB_0c8aca: movb 0xcae8,0xff1e
0c8ace  bclr 0xfd5e.0xb
0c8ad0  LAB_0c8ad0: movb RL6,0xc804
0c8ad4  and r6,#0x14
0c8ad8  jmpr cc_EQ,0x0c8b02
0c8ada  bset 0xfd5e.0x9
0c8adc  movb RL6,0xc804
0c8ae0  jnb r6.0x2,0x0c8af6
0c8ae4  mov r12,#0x9f7a
0c8ae8  movbz r13,0xcb35
0c8aec  calls 0x0a349a
0c8af0  movb 0xcaea,RL4
0c8af4  jmpr cc_UC,0x0c8b06
0c8af6  LAB_0c8af6: bset 0xfd5e.0xa
0c8af8  movb RL6,0x26f
0c8afc  movb 0xcaea,RL6
0c8b00  jmpr cc_UC,0x0c8b06
0c8b02  LAB_0c8b02: movb 0xcaea,0xff1e
0c8b06  LAB_0c8b06: jnb 0xfd20.0xc,0x0c8b18
0c8b0a  bset 0xfd5e.0x9
0c8b0c  bset 0xfd5e.0xa
0c8b0e  movb RL6,0x3a2e
0c8b12  movb 0xcaeb,RL6
0c8b16  jmpr cc_UC,0x0c8b1c
0c8b18  LAB_0c8b18: movb 0xcaeb,0xff1e
0c8b1c  LAB_0c8b1c: jnb 0xfdc4.0x7,0x0c8b3a
0c8b20  jnb 0xfd2e.0xe,0x0c8b3a
0c8b24  movb RL6,0xcb19
0c8b28  cmpb RL6,0x3c0
0c8b2c  jmpr cc_ULE,0x0c8b3a
0c8b2e  bset 0xfd5e.0x9
0c8b30  movb RL1,0x281
0c8b34  movb 0xcaed,RL1
0c8b38  jmpr cc_UC,0x0c8b3e
0c8b3a  LAB_0c8b3a: movb 0xcaed,0xff1e
0c8b3e  LAB_0c8b3e: jnb 0xfdc4.0x7,0x0c8b68
0c8b42  jnb 0xfdc4.0x6,0x0c8b68
0c8b46  jb 0xfda0.0x3,0x0c8b68
0c8b4a  movbz r8,0x25d
0c8b4e  cmp r8,0xe15a
0c8b52  jmpr cc_NC,0x0c8b68
0c8b54  movb RL6,0xcbc6
0c8b58  cmpb RL6,0x435
0c8b5c  jmpr cc_NC,0x0c8b68
0c8b5e  movb RL1,0x25d
0c8b62  movb 0xcaec,RL1
0c8b66  jmpr cc_UC,0x0c8b6c
0c8b68  LAB_0c8b68: movb 0xcaec,0xff1e
0c8b6c  LAB_0c8b6c: jnb 0xfd8e.0x2,0x0c8b7a
0c8b70  movb RL6,0x273
0c8b74  movb 0xcaee,RL6
0c8b78  jmpr cc_UC,0x0c8b7e
0c8b7a  LAB_0c8b7a: movb 0xcaee,0xff1e
0c8b7e  LAB_0c8b7e: jnb 0xfd8e.0x3,0x0c8b8c
0c8b82  movb RL6,0x272
0c8b86  movb 0xcaef,RL6
0c8b8a  jmpr cc_UC,0x0c8b90
0c8b8c  LAB_0c8b8c: movb 0xcaef,0xff1e
0c8b90  LAB_0c8b90: jnb 0xfd5e.0x5,0x0c8bb8
0c8b94  movb RL6,0xcada
0c8b98  cmpb RL6,0x167
0c8b9c  jmpr cc_ULE,0x0c8baa
0c8b9e  mov r12,#0x5c
0c8ba2  mov r13,#0x1
0c8ba4  calls 0x0b6b68
0c8ba8  jmpr cc_UC,0x0c8bb4
0c8baa  LAB_0c8baa: mov r12,#0x5c
0c8bae  mov r13,#0x0
0c8bb0  calls 0x0b6b68
0c8bb4  LAB_0c8bb4: bmov 0xfda8.0xc,0xfd9c.0x1
0c8bb8  LAB_0c8bb8: movb RL6,0xcbba
0c8bbc  jmpr cc_EQ,0x0c8bea
0c8bbe  cmpb RL6,#0x2
0c8bc0  jmpr cc_NE,0x0c8bd2
0c8bc2  mov r12,#0x9f8a
0c8bc6  movbz r13,0xcbc5
0c8bca  calls 0x0a3fdc
0c8bce  movb RL6,RL4
0c8bd0  jmpr cc_UC,0x0c8bf8
0c8bd2  LAB_0c8bd2: movb RL6,0xcbba
0c8bd6  cmpb RL6,#0x1
0c8bd8  jmpr cc_NE,0x0c8bea
0c8bda  mov r12,#0x9f92
0c8bde  movbz r13,0xcbc5
0c8be2  calls 0x0a3fdc
0c8be6  movb RL6,RL4
0c8be8  jmpr cc_UC,0x0c8bf8
0c8bea  LAB_0c8bea: mov r12,#0x9f82
0c8bee  movbz r13,0xcbc5
0c8bf2  calls 0x0a3fdc
0c8bf6  movb RL6,RL4
0c8bf8  LAB_0c8bf8: movbz r8,RL6
0c8bfa  shl r8,#0x5
0c8bfc  mov 0xe1c2,r8
0c8c00  cmpb RL6,0xcae7
0c8c04  jmpr cc_C,0x0c8c0a
0c8c06  movb RL6,0xcae7
0c8c0a  LAB_0c8c0a: cmpb RL6,0xcae9
0c8c0e  jmpr cc_C,0x0c8c14
0c8c10  movb RL6,0xcae9
0c8c14  LAB_0c8c14: cmpb RL6,0xcae8
0c8c18  jmpr cc_C,0x0c8c1e
0c8c1a  movb RL6,0xcae8
0c8c1e  LAB_0c8c1e: cmpb RL6,0xcaea
0c8c22  jmpr cc_C,0x0c8c28
0c8c24  movb RL6,0xcaea
0c8c28  LAB_0c8c28: cmpb RL6,0xcaeb
0c8c2c  jmpr cc_C,0x0c8c32
0c8c2e  movb RL6,0xcaeb
0c8c32  LAB_0c8c32: cmpb RL6,0xcaed
0c8c36  jmpr cc_C,0x0c8c3c
0c8c38  movb RL6,0xcaed
0c8c3c  LAB_0c8c3c: cmpb RL6,0xcaec
0c8c40  jmpr cc_C,0x0c8c46
0c8c42  movb RL6,0xcaec
0c8c46  LAB_0c8c46: cmpb RL6,0xcaee
0c8c4a  jmpr cc_C,0x0c8c50
0c8c4c  movb RL6,0xcaee
0c8c50  LAB_0c8c50: cmpb RL6,0xcaef
0c8c54  jmpr cc_C,0x0c8c5a
0c8c56  movb RL6,0xcaef
0c8c5a  LAB_0c8c5a: movbz r8,RL6
0c8c5c  shl r8,#0x5
0c8c5e  cmp r8,0xe1c4
0c8c62  jmpr cc_NC,0x0c8c6a
0c8c64  movbz r8,RL6
0c8c66  shl r8,#0x5
0c8c68  jmpr cc_UC,0x0c8c6e
0c8c6a  LAB_0c8c6a: mov r8,0xe1c4
0c8c6e  LAB_0c8c6e: mov 0xe1c0,r8
0c8c72  mov r6,[r0+]
0c8c74  mov r8,[r0+]
0c8c76  mov r9,[r0+]
0c8c78  rets
*/
