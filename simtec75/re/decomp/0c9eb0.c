// lam_trim_mon @ 0c9eb0  (390 bytes)

/* task 0x26: monitors (STFT+LTFT)/2 vs 0x70928 (+9.0%) / 0x7092A (-10.0%) -> P0169 (0c3960,
   disabled by fault record 0x72756=00) */

void lam_trim_mon(void)

{
  ushort uVar1;
  byte bVar2;
  short sVar3;
  short sVar4;
  
  sVar3 = v_lam_obj_ptr;
  if ((v_eng_flags3 & 0x20) != 0) {
    return;
  }
  if ((DAT_00e338 & 0x10) != 0) {
    return;
  }
  if ((v_obd_dc_flags & 0x8000) == 0) {
    return;
  }
  if ((v_obd_dc_flags & 1) == 0) {
    v_mon_flags_1 = v_mon_flags_1 & 0xffe7;
    return;
  }
  if ((((v_evap_state == 4) && (v_evap_can_load <= c_trim_mon_evap_max)) || (v_evap_state == 0)) ||
     (v_evap_state == 1)) {
    v_mon_flags_1 = v_mon_flags_1 | 0x20;
  }
  else {
    v_mon_flags_1 = v_mon_flags_1 & 0xffdf;
  }
  if ((((v_mon_flags_1 & 0x20) == 0) || ((v_lam_cl_flags & 1) == 0)) ||
     ((c_lam_trim_inhibit_max <= v_lam_trim_inhibit_cnt || ((v_obd_mon_inhibit & 4) == 0)))) {
    DAT_00fdbc = DAT_00fdbc & 0xe3ff;
    return;
  }
  DAT_00fdbc = DAT_00fdbc | 0x400;
  sVar4 = lib_add_sat_s16(*(undefined2 *)((uint3)(v_lam_obj_ptr + 4U & 0x3fff) + 0x70000),
                          *(undefined2 *)((uint3)(v_lam_obj_ptr + 0x1cU & 0x3fff) + 0x70000));
  sVar4 = sVar4 >> 1;
  if ((c_lam_trim_mon_rpm32_min < v_rpm32) && (c_lam_trim_mon_load_min < v_air_charge_pred._1_1_)) {
    sVar4 = lib_add_sat_s16(sVar4,*(undefined2 *)((uint3)(sVar3 + 0x20U & 0x3fff) + 0x70000));
  }
  if (sVar4 < c_lam_trim_hi) {
    if (c_lam_trim_lo < sVar4) {
      DAT_00fdbc = DAT_00fdbc & 0xe7ff;
      goto LAB_0c9fb8;
    }
    DAT_00fdbc = DAT_00fdbc & 0xf7ff | 0x1000;
    uVar1 = sVar3 + 0x164;
    *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + 1;
    obd_env_update(0xe340);
    if (*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) <= c_lam_trim_mon_lo_cnt) goto LAB_0c9fb8;
    v_mon_flags_1 = v_mon_flags_1 | 8;
  }
  else {
    DAT_00fdbc = DAT_00fdbc & 0xefff | 0x800;
    uVar1 = sVar3 + 0x162;
    *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
         *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + 1;
    obd_env_update(0xe340);
    if (*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) <= c_lam_trim_mon_hi_cnt) goto LAB_0c9fb8;
    v_mon_flags_1 = v_mon_flags_1 | 0x10;
  }
  lam_trim_plaus_rep();
LAB_0c9fb8:
  bVar2 = (byte)(DAT_00fdbc >> 8);
  if ((bool)((bVar2 & 0x10) >> 4 | (bVar2 & 8) >> 3)) {
    if ((DAT_00fdbc & 0x2000) == 0) {
      DAT_00fdbc = DAT_00fdbc | 0x2000;
      *(undefined2 *)((uint3)(sVar3 + 0x166U & 0x3fff) + 0x70000) = c_lam_trim_mon_decay_tmr;
    }
  }
  else {
    obd_fuel_sys2_mon_done();
  }
  if ((DAT_00fdbc & 0x2000) != 0) {
    uVar1 = sVar3 + 0x168;
    if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\0') {
      *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 0x32;
      uVar1 = sVar3 + 0x166;
      *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + -1;
      if (*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) == 0) {
        *(undefined2 *)((uint3)(sVar3 + 0x164U & 0x3fff) + 0x70000) = 0;
        *(undefined2 *)((uint3)(sVar3 + 0x162U & 0x3fff) + 0x70000) = 0;
        DAT_00fdbc = DAT_00fdbc & 0xdfff;
        DAT_00e342 = v_rpm32;
        DAT_00e340 = v_rpm32;
        DAT_00e343 = v_air_charge_pred._1_1_;
        DAT_00e341 = v_air_charge_pred._1_1_;
      }
    }
    else {
      *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) + -1;
    }
  }
  return;
}


/* ---- disassembly ----
0c9eb0  mov [-r0],r9
0c9eb2  mov [-r0],r8
0c9eb4  mov r8,0xf5ec
0c9eb8  jnb 0xfd7e.0x5,0x0c9ec0
0c9ebc  jmpa cc_UC,0x0ca030
0c9ec0  LAB_0c9ec0: movb RL1,0xe338
0c9ec4  jnb r1.0x4,0x0c9ecc
0c9ec8  jmpa cc_UC,0x0ca030
0c9ecc  LAB_0c9ecc: jb 0xfd60.0xf,0x0c9ed4
0c9ed0  jmpa cc_UC,0x0ca030
0c9ed4  LAB_0c9ed4: jb 0xfd60.0x0,0x0c9edc
0c9ed8  jmpa cc_UC,0x0ca02c
0c9edc  LAB_0c9edc: mov r12,0xd01e
0c9ee0  cmp r12,#0x4
0c9ee2  jmpr cc_NE,0x0c9eee
0c9ee4  mov r13,0xd02a
0c9ee8  cmp r13,0x52c
0c9eec  jmpr cc_ULE,0x0c9ef8
0c9eee  LAB_0c9eee: mov r9,0xd01e
0c9ef2  jmpr cc_EQ,0x0c9ef8
0c9ef4  cmp r9,#0x1
0c9ef6  jmpr cc_NE,0x0c9efc
0c9ef8  LAB_0c9ef8: bset 0xfd62.0x5
0c9efa  jmpr cc_UC,0x0c9efe
0c9efc  LAB_0c9efc: bclr 0xfd62.0x5
0c9efe  LAB_0c9efe: jb 0xfd62.0x5,0x0c9f06
0c9f02  jmpa cc_UC,0x0ca024
0c9f06  LAB_0c9f06: jb 0xfdb6.0x0,0x0c9f0e
0c9f0a  jmpa cc_UC,0x0ca024
0c9f0e  LAB_0c9f0e: movb RL1,0xcaf8
0c9f12  cmpb RL1,0x2ca
0c9f16  jmpa cc_NC,0x0ca024
0c9f1a  jb 0xfd44.0x2,0x0c9f22
0c9f1e  jmpa cc_UC,0x0ca024
0c9f22  LAB_0c9f22: bset 0xfdbc.0xa
0c9f24  mov r12,[r8+#0x4]
0c9f28  mov r13,[r8+#0x1c]
0c9f2c  calls 0x0a4270
0c9f30  mov r9,r4
0c9f32  ashr r9,#0x1
0c9f34  movb RL1,0xcada
0c9f38  cmpb RL1,0x293
0c9f3c  jmpr cc_ULE,0x0c9f54
0c9f3e  movb RL2,0xd6df
0c9f42  cmpb RL2,0x201
0c9f46  jmpr cc_ULE,0x0c9f54
0c9f48  mov r12,r9
0c9f4a  mov r13,[r8+#0x20]
0c9f4e  calls 0x0a4270
0c9f52  mov r9,r4
0c9f54  LAB_0c9f54: cmp r9,0x928
0c9f58  jmpr cc_SLT,0x0c9f82
0c9f5a  bset 0xfdbc.0xb
0c9f5c  bclr 0xfdbc.0xc
0c9f5e  mov r12,r8
0c9f60  add r12,#0x162
0c9f64  mov r9,[r12]
0c9f66  add r9,#0x1
0c9f68  mov [r12],r9
0c9f6a  mov r9,r12
0c9f6c  mov r12,#0xe340
0c9f70  calls 0x0c9210
0c9f74  mov r12,r9
0c9f76  mov r9,[r12]
0c9f78  cmp r9,0x75e
0c9f7c  jmpr cc_ULE,0x0c9fb8
0c9f7e  bset 0xfd62.0x4
0c9f80  jmpr cc_UC,0x0c9fae
0c9f82  LAB_0c9f82: cmp r9,0x92a
0c9f86  jmpr cc_SGT,0x0c9fb4
0c9f88  bclr 0xfdbc.0xb
0c9f8a  bset 0xfdbc.0xc
0c9f8c  mov r12,r8
0c9f8e  add r12,#0x164
0c9f92  mov r9,[r12]
0c9f94  add r9,#0x1
0c9f96  mov [r12],r9
0c9f98  mov r9,r12
0c9f9a  mov r12,#0xe340
0c9f9e  calls 0x0c9210
0c9fa2  mov r12,r9
0c9fa4  mov r9,[r12]
0c9fa6  cmp r9,0x760
0c9faa  jmpr cc_ULE,0x0c9fb8
0c9fac  bset 0xfd62.0x3
0c9fae  LAB_0c9fae: calls 0x0c3960
0c9fb2  jmpr cc_UC,0x0c9fb8
0c9fb4  LAB_0c9fb4: bclr 0xfdbc.0xb
0c9fb6  bclr 0xfdbc.0xc
0c9fb8  LAB_0c9fb8: bcmp 0xfdbc.0xc,0xfdbc.0xb
0c9fbc  jmpr cc_NV,0x0c9fce
0c9fbe  jb 0xfdbc.0xd,0x0c9fd2
0c9fc2  bset 0xfdbc.0xd
0c9fc4  mov r9,0x762
0c9fc8  mov [r8+#0x166],r9
0c9fcc  jmpr cc_UC,0x0c9fd2
0c9fce  LAB_0c9fce: calls 0x0c9388
0c9fd2  LAB_0c9fd2: jnb 0xfdbc.0xd,0x0ca030
0c9fd6  mov r12,r8
0c9fd8  add r12,#0x168
0c9fdc  movb RL1,[r12]
0c9fde  jmpr cc_EQ,0x0c9fe8
0c9fe0  movb RL1,[r12]
0c9fe2  subb RL1,#0x1
0c9fe4  movb [r12],RL1
0c9fe6  jmpr cc_UC,0x0ca030
0c9fe8  LAB_0c9fe8: movb RL1,#0x32
0c9fec  movb [r12],RL1
0c9fee  mov r12,r8
0c9ff0  add r12,#0x166
0c9ff4  mov r9,[r12]
0c9ff6  sub r9,#0x1
0c9ff8  mov [r12],r9
0c9ffa  mov r9,[r12]
0c9ffc  jmpr cc_NE,0x0ca030
0c9ffe  mov r9,#0x0
0ca000  mov [r8+#0x164],r9
0ca004  mov [r8+#0x162],r9
0ca008  bclr 0xfdbc.0xd
0ca00a  movb RL2,0xcada
0ca00e  movb 0xe342,RL2
0ca012  movb 0xe340,RL2
0ca016  movb RL3,0xd6df
0ca01a  movb 0xe343,RL3
0ca01e  movb 0xe341,RL3
0ca022  jmpr cc_UC,0x0ca030
0ca024  LAB_0ca024: bclr 0xfdbc.0xa
0ca026  bclr 0xfdbc.0xb
0ca028  bclr 0xfdbc.0xc
0ca02a  jmpr cc_UC,0x0ca030
0ca02c  LAB_0ca02c: bclr 0xfd62.0x3
0ca02e  bclr 0xfd62.0x4
0ca030  LAB_0ca030: mov r8,[r0+]
0ca032  mov r9,[r0+]
0ca034  rets
*/
