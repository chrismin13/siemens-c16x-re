// idle_target_rpm @ 0c7eb8  (1240 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* 10 ms (task 0x80 0ce70e): computes v_idle_target 0xE16A from base table 0xE180, max of vbatt
   0xE17C, speed 0x91F6A, cold-amb 0xE178, hot-amb-AC 0xE17A, oil-temp 0x91F62, NV floor
   0xE772/E774, rate-limited by 0x7029B, plus clutch bump 0x91F5A; clamp 2400 rpm; ratio 0xE172 */

void idle_target_rpm(void)

{
  bool bVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  
  if (((((v_eng_flags & 1) == 0) && ((v_eng_flags & 2) == 0)) && ((v_flt_present_bits & 0x40) == 0))
     && ((v_flt_present_bits & 0x80) == 0)) {
    if ((c_idle_cold_amb_en == '\0') || (c_idle_cold_amb_ect_max <= v_ect)) {
      v_idle_floor_cold_amb = 0;
    }
    else if (v_amb_temp < c_idle_cold_amb_temp1) {
      if (v_amb_temp < c_idle_cold_amb_temp2) {
        if (v_amb_temp < c_idle_cold_amb_temp3) {
          if (v_idle_floor_cold_amb < c_idle_cold_amb_t3) {
            v_idle_floor_cold_amb = v_idle_floor_cold_amb + c_idle_amb_ramp_step;
            if (c_idle_cold_amb_t3 < v_idle_floor_cold_amb) goto LAB_0c7f48;
          }
          else if ((c_idle_cold_amb_t3 < v_idle_floor_cold_amb) &&
                  (v_idle_floor_cold_amb = v_idle_floor_cold_amb - c_idle_amb_ramp_step,
                  v_idle_floor_cold_amb < c_idle_cold_amb_t3)) {
LAB_0c7f48:
            v_idle_floor_cold_amb = c_idle_cold_amb_t3;
          }
        }
        else if (v_idle_floor_cold_amb < c_idle_cold_amb_t2) {
          v_idle_floor_cold_amb = v_idle_floor_cold_amb + c_idle_amb_ramp_step;
          if (c_idle_cold_amb_t2 < v_idle_floor_cold_amb) goto LAB_0c7f94;
        }
        else if ((c_idle_cold_amb_t2 < v_idle_floor_cold_amb) &&
                (v_idle_floor_cold_amb = v_idle_floor_cold_amb - c_idle_amb_ramp_step,
                v_idle_floor_cold_amb < c_idle_cold_amb_t2)) {
LAB_0c7f94:
          v_idle_floor_cold_amb = c_idle_cold_amb_t2;
        }
      }
      else if (v_idle_floor_cold_amb < c_idle_cold_amb_t1) {
        v_idle_floor_cold_amb = v_idle_floor_cold_amb + c_idle_amb_ramp_step;
        if (c_idle_cold_amb_t1 < v_idle_floor_cold_amb) goto LAB_0c7fd8;
      }
      else if ((c_idle_cold_amb_t1 < v_idle_floor_cold_amb) &&
              (v_idle_floor_cold_amb = v_idle_floor_cold_amb - c_idle_amb_ramp_step,
              v_idle_floor_cold_amb < c_idle_cold_amb_t1)) {
LAB_0c7fd8:
        v_idle_floor_cold_amb = c_idle_cold_amb_t1;
      }
    }
    else if (v_idle_floor_cold_amb != 0) {
      uVar2 = lib_sub_sat_u8(v_idle_floor_cold_amb,c_idle_amb_ramp_step);
      v_idle_floor_cold_amb = uVar2 & 0xff;
    }
    if ((c_idle_hot_ac_en == '\0') || ((DAT_00fda0 & 0x10) != 0)) goto LAB_0c815c;
    if (((c_idle_hot_ac_ect_off < v_ect) || (c_idle_hot_ac_pac_off < v_ac_pressure)) ||
       ((v_idle_revlim_flags & 4) == 0)) {
      if ((v_ect < c_idle_hot_ac_ect_on) && (v_ac_pressure < c_idle_hot_ac_pac_on)) {
        v_idle_revlim_flags = v_idle_revlim_flags | 4;
      }
      else {
        v_idle_revlim_flags = v_idle_revlim_flags & 0xfffb;
      }
    }
    else if (c_idle_hot_ac_amb_temp1 < v_amb_temp) {
      if (c_idle_hot_ac_amb_temp2 < v_amb_temp) {
        if (c_idle_hot_ac_amb_temp3 < v_amb_temp) {
          if (v_idle_floor_hot_ac < c_idle_hot_ac_t3) {
            v_idle_floor_hot_ac = v_idle_floor_hot_ac + c_idle_amb_ramp_step;
            if (c_idle_hot_ac_t3 < v_idle_floor_hot_ac) goto LAB_0c8088;
          }
          else {
            if (c_idle_hot_ac_t3 < v_idle_floor_hot_ac) {
              v_idle_floor_hot_ac = v_idle_floor_hot_ac - c_idle_amb_ramp_step;
            }
            if (v_idle_floor_hot_ac < c_idle_hot_ac_t3) {
LAB_0c8088:
              v_idle_floor_hot_ac = c_idle_hot_ac_t3;
            }
          }
        }
        else if (v_idle_floor_hot_ac < c_idle_hot_ac_t2) {
          v_idle_floor_hot_ac = v_idle_floor_hot_ac + c_idle_amb_ramp_step;
          if (c_idle_hot_ac_t2 < v_idle_floor_hot_ac) goto LAB_0c80d2;
        }
        else {
          if (c_idle_hot_ac_t2 < v_idle_floor_hot_ac) {
            v_idle_floor_hot_ac = v_idle_floor_hot_ac - c_idle_amb_ramp_step;
          }
          if (v_idle_floor_hot_ac < c_idle_hot_ac_t2) {
LAB_0c80d2:
            v_idle_floor_hot_ac = c_idle_hot_ac_t2;
          }
        }
      }
      else if (v_idle_floor_hot_ac < c_idle_hot_ac_t1) {
        v_idle_floor_hot_ac = v_idle_floor_hot_ac + c_idle_amb_ramp_step;
        if (c_idle_hot_ac_t1 < v_idle_floor_hot_ac) goto LAB_0c8118;
      }
      else {
        if (c_idle_hot_ac_t1 < v_idle_floor_hot_ac) {
          v_idle_floor_hot_ac = v_idle_floor_hot_ac - c_idle_amb_ramp_step;
        }
        if (v_idle_floor_hot_ac < c_idle_hot_ac_t1) {
LAB_0c8118:
          v_idle_floor_hot_ac = c_idle_hot_ac_t1;
        }
      }
    }
    else if (v_idle_floor_hot_ac != 0) {
      uVar2 = lib_sub_sat_u8(v_idle_floor_hot_ac,c_idle_amb_ramp_step);
      v_idle_floor_hot_ac = uVar2 & 0xff;
    }
  }
  else {
    v_idle_floor_cold_amb = 0;
LAB_0c815c:
    v_idle_floor_hot_ac = 0;
  }
  v_idle_target_src = 0;
  if ((v_tq_interv_flags & 0x20) == 0) {
    if ((DAT_00fd30 & 8) == 0) {
      if (v_ac_state == '\x01') {
        v_idle_target_req = DAT_00e18c;
      }
      else {
        v_idle_target_req = DAT_00e190;
      }
    }
    else if (v_ac_state == '\x01') {
      v_idle_target_req = DAT_00e18e;
    }
    else {
      v_idle_target_req = DAT_00e192;
    }
  }
  else if (v_ac_state == '\x01') {
    v_idle_target_req = DAT_00e194;
  }
  else {
    v_idle_target_req = DAT_00e196;
  }
  v_idle_target_base = v_idle_target_req;
  if (v_idle_target_req < v_idle_floor_vbatt) {
    v_idle_target_req = v_idle_floor_vbatt;
    v_idle_target_src = 0x40;
  }
  uVar2 = lib_map1d_u16_x8(0x9f6a,v_vehicle_speed);
  if (((v_idle_target_req < uVar2) && ((v_start_gear_flags & 0x80) == 0)) &&
     ((DAT_00fd76 & 0x400) != 0)) {
    v_idle_target_src = 8;
    v_idle_target_req = uVar2;
  }
  if (v_idle_target_req < v_idle_floor_cold_amb) {
    v_idle_target_req = v_idle_floor_cold_amb;
    v_idle_target_src = 0x10;
  }
  if ((v_idle_target_req < v_idle_floor_hot_ac) && (v_ac_state == '\x01')) {
    v_idle_target_req = v_idle_floor_hot_ac;
    v_idle_target_src = 0x20;
  }
  uVar2 = lib_map1d_u16_x8(0x9f62,v_oil_temp);
  if (v_idle_target_req < uVar2) {
    v_idle_target_src = 0x10;
    v_idle_target_req = uVar2;
  }
  if ((v_start_gear_flags & 0x40) == 0) {
    if (v_idle_target_req < v_idle_floor_nv) {
      v_idle_target_req = v_idle_floor_nv;
LAB_0c8288:
      v_idle_target_src = 0x80;
    }
  }
  else if (v_idle_target_req < v_idle_floor_auto_gear) {
    v_idle_target_req = v_idle_floor_auto_gear;
    goto LAB_0c8288;
  }
  if ((v_diag_ign_flags & 1) != 0) {
    if ((bRam0918e5 & v_eng_flags) == 0) {
      v_diag_ign_flags = v_diag_ign_flags & 0xfffe;
      DAT_00d0cd = 3;
      DAT_00d0ce = 0;
      diag_devctl_abort_e3();
    }
    else {
      v_idle_target_req = v_idle_rpm_devctl << 4;
    }
  }
  if ((v_eng_flags & 4) != 0) {
    v_idle_target_src = v_idle_target_src | 1;
  }
  v_idle_target_req = v_idle_target_req * 4;
  if (v_idle_target_x4 < v_idle_target_req) {
    uVar2 = c_idle_target_rate + v_idle_target_x4;
    if ((uVar2 < v_idle_target_req) &&
       (bVar1 = v_idle_target_x4 < uVar2, v_idle_target_x4 = uVar2, bVar1)) goto LAB_0c830e;
  }
  else {
    uVar2 = v_idle_target_x4 - c_idle_target_rate;
    if ((v_idle_target_req < uVar2) &&
       (bVar1 = uVar2 < v_idle_target_x4, v_idle_target_x4 = uVar2, bVar1)) goto LAB_0c830e;
  }
  v_idle_target_x4 = v_idle_target_req;
LAB_0c830e:
  if (((v_start_gear_flags & 0x800) == 0) && ((v_start_gear_flags & 1) != 0)) {
    uVar3 = lib_map1d_u16_x8(0x9f5a,v_ect);
    sVar4 = lib_add_sat_u16(uVar3,v_idle_target_base);
    if (v_idle_target_x4 < (ushort)(sVar4 * 4)) {
      v_idle_target_src = v_idle_target_src | 2;
      v_idle_target_x4 = sVar4 * 4;
    }
  }
  if (_c_idle_target_override != 0) {
    v_idle_target_x4 = _c_idle_target_override << 2;
    v_idle_target_src = 0;
  }
  if ((v_thr_limp_level & 8) != 0) {
    v_idle_target_x4 = c_idle_thr_limp_rpm << 2;
  }
  v_idle_target = v_idle_target_x4 >> 2;
  if (0x960 < v_idle_target) {
    v_idle_target = 0x960;
  }
  v_rpm_idle_ratio = lib_div_shl16_rnd_sat(v_rpm,v_idle_target << 3);
  return;
}


/* ---- disassembly ----
0c7eb8  mov [-r0],r8
0c7eba  jnb 0xfdbe.0x0,0x0c7ec2
0c7ebe  jmpa cc_UC,0x0c8158
0c7ec2  LAB_0c7ec2: jnb 0xfdbe.0x1,0x0c7eca
0c7ec6  jmpa cc_UC,0x0c8158
0c7eca  LAB_0c7eca: jnb 0xfd9e.0x6,0x0c7ed2
0c7ece  jmpa cc_UC,0x0c8158
0c7ed2  LAB_0c7ed2: jnb 0xfd9e.0x7,0x0c7eda
0c7ed6  jmpa cc_UC,0x0c8158
0c7eda  LAB_0c7eda: movb RL1,0x2d0
0c7ede  jmpa cc_EQ,0x0c7ffc
0c7ee2  movb RL2,0xcb55
0c7ee6  cmpb RL2,0x374
0c7eea  jmpa cc_NC,0x0c7ffc
0c7eee  movb RL3,0xcb44
0c7ef2  cmpb RL3,0x355
0c7ef6  jmpa cc_NC,0x0c7fe2
0c7efa  cmpb RL3,0x354
0c7efe  jmpa cc_NC,0x0c7f9e
0c7f02  cmpb RL3,0x353
0c7f06  jmpr cc_NC,0x0c7f54
0c7f08  mov r12,0xe178
0c7f0c  cmp r12,0x68e
0c7f10  jmpr cc_NC,0x0c7f28
0c7f12  movbz r13,0x29c
0c7f16  add 0xe178,r13
0c7f1a  mov r12,0xe178
0c7f1e  cmp r12,0x68e
0c7f22  jmpa cc_ULE,0x0c8000
0c7f26  jmpr cc_UC,0x0c7f48
0c7f28  LAB_0c7f28: mov r8,0xe178
0c7f2c  cmp r8,0x68e
0c7f30  jmpa cc_ULE,0x0c8000
0c7f34  movbz r12,0x29c
0c7f38  sub 0xe178,r12
0c7f3c  mov r8,0xe178
0c7f40  cmp r8,0x68e
0c7f44  jmpa cc_NC,0x0c8000
0c7f48  LAB_0c7f48: mov r8,0x68e
0c7f4c  mov 0xe178,r8
0c7f50  jmpa cc_UC,0x0c8000
0c7f54  LAB_0c7f54: mov r8,0xe178
0c7f58  cmp r8,0x690
0c7f5c  jmpr cc_NC,0x0c7f74
0c7f5e  movbz r12,0x29c
0c7f62  add 0xe178,r12
0c7f66  mov r8,0xe178
0c7f6a  cmp r8,0x690
0c7f6e  jmpa cc_ULE,0x0c8000
0c7f72  jmpr cc_UC,0x0c7f94
0c7f74  LAB_0c7f74: mov r8,0xe178
0c7f78  cmp r8,0x690
0c7f7c  jmpa cc_ULE,0x0c8000
0c7f80  movbz r12,0x29c
0c7f84  sub 0xe178,r12
0c7f88  mov r8,0xe178
0c7f8c  cmp r8,0x690
0c7f90  jmpa cc_NC,0x0c8000
0c7f94  LAB_0c7f94: mov r8,0x690
0c7f98  mov 0xe178,r8
0c7f9c  jmpr cc_UC,0x0c8000
0c7f9e  LAB_0c7f9e: mov r8,0xe178
0c7fa2  cmp r8,0x692
0c7fa6  jmpr cc_NC,0x0c7fbc
0c7fa8  movbz r12,0x29c
0c7fac  add 0xe178,r12
0c7fb0  mov r8,0xe178
0c7fb4  cmp r8,0x692
0c7fb8  jmpr cc_ULE,0x0c8000
0c7fba  jmpr cc_UC,0x0c7fd8
0c7fbc  LAB_0c7fbc: mov r8,0xe178
0c7fc0  cmp r8,0x692
0c7fc4  jmpr cc_ULE,0x0c8000
0c7fc6  movbz r12,0x29c
0c7fca  sub 0xe178,r12
0c7fce  mov r8,0xe178
0c7fd2  cmp r8,0x692
0c7fd6  jmpr cc_NC,0x0c8000
0c7fd8  LAB_0c7fd8: mov r8,0x692
0c7fdc  mov 0xe178,r8
0c7fe0  jmpr cc_UC,0x0c8000
0c7fe2  LAB_0c7fe2: mov r8,0xe178
0c7fe6  cmp r8,#0x0
0c7fe8  jmpr cc_ULE,0x0c8000
0c7fea  mov r12,r8
0c7fec  movbz r13,0x29c
0c7ff0  calls 0x0a4e94
0c7ff4  movbz r8,RL4
0c7ff6  mov 0xe178,r8
0c7ffa  jmpr cc_UC,0x0c8000
0c7ffc  LAB_0c7ffc: mov 0xe178,0xff1c
0c8000  LAB_0c8000: movb RL1,0x2cf
0c8004  jmpa cc_EQ,0x0c815c
0c8008  jnb 0xfda0.0x4,0x0c8010
0c800c  jmpa cc_UC,0x0c815c
0c8010  LAB_0c8010: movb RL2,0xcb55
0c8014  cmpb RL2,0x388
0c8018  jmpa cc_UGT,0x0c813c
0c801c  movb RL3,0xc74d
0c8020  cmpb RL3,0xde
0c8024  jmpa cc_UGT,0x0c813c
0c8028  jb 0xfd5e.0x2,0x0c8030
0c802c  jmpa cc_UC,0x0c813c
0c8030  LAB_0c8030: movb RL4,0xcb44
0c8034  cmpb RL4,0x350
0c8038  jmpa cc_ULE,0x0c8122
0c803c  cmpb RL4,0x351
0c8040  jmpa cc_ULE,0x0c80de
0c8044  cmpb RL4,0x352
0c8048  jmpr cc_ULE,0x0c8094
0c804a  mov r8,0xe17a
0c804e  cmp r8,0x68c
0c8052  jmpr cc_NC,0x0c806a
0c8054  movbz r12,0x29c
0c8058  add 0xe17a,r12
0c805c  mov r8,0xe17a
0c8060  cmp r8,0x68c
0c8064  jmpa cc_ULE,0x0c8160
0c8068  jmpr cc_UC,0x0c8088
0c806a  LAB_0c806a: mov r8,0xe17a
0c806e  cmp r8,0x68c
0c8072  jmpr cc_ULE,0x0c807c
0c8074  movbz r12,0x29c
0c8078  sub 0xe17a,r12
0c807c  LAB_0c807c: mov r8,0xe17a
0c8080  cmp r8,0x68c
0c8084  jmpa cc_NC,0x0c8160
0c8088  LAB_0c8088: mov r8,0x68c
0c808c  mov 0xe17a,r8
0c8090  jmpa cc_UC,0x0c8160
0c8094  LAB_0c8094: mov r8,0xe17a
0c8098  cmp r8,0x68a
0c809c  jmpr cc_NC,0x0c80b4
0c809e  movbz r12,0x29c
0c80a2  add 0xe17a,r12
0c80a6  mov r8,0xe17a
0c80aa  cmp r8,0x68a
0c80ae  jmpa cc_ULE,0x0c8160
0c80b2  jmpr cc_UC,0x0c80d2
0c80b4  LAB_0c80b4: mov r8,0xe17a
0c80b8  cmp r8,0x68a
0c80bc  jmpr cc_ULE,0x0c80c6
0c80be  movbz r12,0x29c
0c80c2  sub 0xe17a,r12
0c80c6  LAB_0c80c6: mov r8,0xe17a
0c80ca  cmp r8,0x68a
0c80ce  jmpa cc_NC,0x0c8160
0c80d2  LAB_0c80d2: mov r8,0x68a
0c80d6  mov 0xe17a,r8
0c80da  jmpa cc_UC,0x0c8160
0c80de  LAB_0c80de: mov r8,0xe17a
0c80e2  cmp r8,0x688
0c80e6  jmpr cc_NC,0x0c80fc
0c80e8  movbz r12,0x29c
0c80ec  add 0xe17a,r12
0c80f0  mov r8,0xe17a
0c80f4  cmp r8,0x688
0c80f8  jmpr cc_ULE,0x0c8160
0c80fa  jmpr cc_UC,0x0c8118
0c80fc  LAB_0c80fc: mov r8,0xe17a
0c8100  cmp r8,0x688
0c8104  jmpr cc_ULE,0x0c810e
0c8106  movbz r12,0x29c
0c810a  sub 0xe17a,r12
0c810e  LAB_0c810e: mov r8,0xe17a
0c8112  cmp r8,0x688
0c8116  jmpr cc_NC,0x0c8160
0c8118  LAB_0c8118: mov r8,0x688
0c811c  mov 0xe17a,r8
0c8120  jmpr cc_UC,0x0c8160
0c8122  LAB_0c8122: mov r8,0xe17a
0c8126  cmp r8,#0x0
0c8128  jmpr cc_ULE,0x0c8160
0c812a  mov r12,r8
0c812c  movbz r13,0x29c
0c8130  calls 0x0a4e94
0c8134  movbz r8,RL4
0c8136  mov 0xe17a,r8
0c813a  jmpr cc_UC,0x0c8160
0c813c  LAB_0c813c: movb RL1,0xcb55
0c8140  cmpb RL1,0x389
0c8144  jmpr cc_NC,0x0c8154
0c8146  movb RL2,0xc74d
0c814a  cmpb RL2,0xdf
0c814e  jmpr cc_NC,0x0c8154
0c8150  bset 0xfd5e.0x2
0c8152  jmpr cc_UC,0x0c8160
0c8154  LAB_0c8154: bclr 0xfd5e.0x2
0c8156  jmpr cc_UC,0x0c8160
0c8158  LAB_0c8158: mov 0xe178,0xff1c
0c815c  LAB_0c815c: mov 0xe17a,0xff1c
0c8160  LAB_0c8160: movb 0xcae1,0xff1c
0c8164  jnb 0xfd72.0x5,0x0c8184
0c8168  movb RL1,0xc741
0c816c  cmpb RL1,#0x1
0c816e  jmpr cc_NE,0x0c817a
0c8170  mov r8,0xe194
0c8174  mov 0xe184,r8
0c8178  jmpr cc_UC,0x0c81be
0c817a  LAB_0c817a: mov r8,0xe196
0c817e  mov 0xe184,r8
0c8182  jmpr cc_UC,0x0c81be
0c8184  LAB_0c8184: jnb 0xfd30.0x3,0x0c81a4
0c8188  movb RL1,0xc741
0c818c  cmpb RL1,#0x1
0c818e  jmpr cc_NE,0x0c819a
0c8190  mov r8,0xe18e
0c8194  mov 0xe184,r8
0c8198  jmpr cc_UC,0x0c81be
0c819a  LAB_0c819a: mov r8,0xe192
0c819e  mov 0xe184,r8
0c81a2  jmpr cc_UC,0x0c81be
0c81a4  LAB_0c81a4: movb RL1,0xc741
0c81a8  cmpb RL1,#0x1
0c81aa  jmpr cc_NE,0x0c81b6
0c81ac  mov r8,0xe18c
0c81b0  mov 0xe184,r8
0c81b4  jmpr cc_UC,0x0c81be
0c81b6  LAB_0c81b6: mov r8,0xe190
0c81ba  mov 0xe184,r8
0c81be  LAB_0c81be: mov r8,0xe184
0c81c2  mov 0xe180,r8
0c81c6  cmp r8,0xe17c
0c81ca  jmpr cc_NC,0x0c81dc
0c81cc  mov r12,0xe17c
0c81d0  mov 0xe184,r12
0c81d4  movb RL1,#0x40
0c81d8  movb 0xcae1,RL1
0c81dc  LAB_0c81dc: mov r12,#0x9f6a
0c81e0  movbz r13,0xcbc6
0c81e4  calls 0x0a35ae
0c81e8  mov r8,r4
0c81ea  cmp r8,0xe184
0c81ee  jmpr cc_ULE,0x0c8202
0c81f0  jb 0xfdc4.0x7,0x0c8202
0c81f4  jnb 0xfd76.0xa,0x0c8202
0c81f8  mov 0xe184,r8
0c81fc  movb RL1,#0x8
0c81fe  movb 0xcae1,RL1
0c8202  LAB_0c8202: mov r8,0xe184
0c8206  cmp r8,0xe178
0c820a  jmpr cc_NC,0x0c821c
0c820c  mov r12,0xe178
0c8210  mov 0xe184,r12
0c8214  movb RL1,#0x10
0c8218  movb 0xcae1,RL1
0c821c  LAB_0c821c: mov r8,0xe184
0c8220  cmp r8,0xe17a
0c8224  jmpr cc_NC,0x0c823e
0c8226  movb RL1,0xc741
0c822a  cmpb RL1,#0x1
0c822c  jmpr cc_NE,0x0c823e
0c822e  mov r12,0xe17a
0c8232  mov 0xe184,r12
0c8236  movb RL2,#0x20
0c823a  movb 0xcae1,RL2
0c823e  LAB_0c823e: mov r12,#0x9f62
0c8242  movbz r13,0xcb19
0c8246  calls 0x0a35ae
0c824a  mov r8,r4
0c824c  cmp r8,0xe184
0c8250  jmpr cc_ULE,0x0c825e
0c8252  mov 0xe184,r8
0c8256  movb RL1,#0x10
0c825a  movb 0xcae1,RL1
0c825e  LAB_0c825e: jnb 0xfdc4.0x6,0x0c8276
0c8262  mov r8,0xe184
0c8266  cmp r8,0xe772
0c826a  jmpr cc_NC,0x0c8290
0c826c  mov r12,0xe772
0c8270  mov 0xe184,r12
0c8274  jmpr cc_UC,0x0c8288
0c8276  LAB_0c8276: mov r8,0xe184
0c827a  cmp r8,0xe774
0c827e  jmpr cc_NC,0x0c8290
0c8280  mov r12,0xe774
0c8284  mov 0xe184,r12
0c8288  LAB_0c8288: movb RL1,#0x80
0c828c  movb 0xcae1,RL1
0c8290  LAB_0c8290: jnb 0xfd4a.0x0,0x0c82ba
0c8294  movbz r8,0x98e5
0c8298  and r8,0xfdbe
0c829c  jmpr cc_EQ,0x0c82aa
0c829e  mov r8,0xd35a
0c82a2  shl r8,#0x4
0c82a4  mov 0xe184,r8
0c82a8  jmpr cc_UC,0x0c82ba
0c82aa  LAB_0c82aa: bclr 0xfd4a.0x0
0c82ac  movb RL1,#0x3
0c82ae  movb 0xd0cd,RL1
0c82b2  movb 0xd0ce,0xff1c
0c82b6  calls 0x0ae094
0c82ba  LAB_0c82ba: jnb 0xfdbe.0x2,0x0c82c4
0c82be  movb RL1,#0x1
0c82c0  orb 0xcae1,RL1
0c82c4  LAB_0c82c4: mov r8,0xe184
0c82c8  shl r8,#0x2
0c82ca  mov 0xe184,r8
0c82ce  cmp r8,0xe186
0c82d2  jmpr cc_ULE,0x0c82ea
0c82d4  movbz r8,0x29b
0c82d8  add r8,0xe186
0c82dc  cmp r8,0xe184
0c82e0  jmpr cc_NC,0x0c8306
0c82e2  cmp r8,0xe186
0c82e6  jmpr cc_ULE,0x0c8306
0c82e8  jmpr cc_UC,0x0c8300
0c82ea  LAB_0c82ea: mov r8,0xe186
0c82ee  movbz r12,0x29b
0c82f2  sub r8,r12
0c82f4  cmp r8,0xe184
0c82f8  jmpr cc_ULE,0x0c8306
0c82fa  cmp r8,0xe186
0c82fe  jmpr cc_NC,0x0c8306
0c8300  LAB_0c8300: mov 0xe186,r8
0c8304  jmpr cc_UC,0x0c830e
0c8306  LAB_0c8306: mov r8,0xe184
0c830a  mov 0xe186,r8
0c830e  LAB_0c830e: jb 0xfdc4.0xb,0x0c8340
0c8312  jnb 0xfdc4.0x0,0x0c8340
0c8316  mov r12,#0x9f5a
0c831a  movbz r13,0xcb55
0c831e  calls 0x0a35ae
0c8322  mov r12,r4
0c8324  mov r13,0xe180
0c8328  calls 0x0a42e6
0c832c  mov r8,r4
0c832e  shl r8,#0x2
0c8330  cmp r8,0xe186
0c8334  jmpr cc_ULE,0x0c8340
0c8336  mov 0xe186,r8
0c833a  movb RL1,#0x2
0c833c  orb 0xcae1,RL1
0c8340  LAB_0c8340: mov r8,0xa4
0c8344  jmpr cc_EQ,0x0c8350
0c8346  shl r8,#0x2
0c8348  mov 0xe186,r8
0c834c  movb 0xcae1,0xff1c
0c8350  LAB_0c8350: movb RL1,0xc804
0c8354  jnb r1.0x3,0x0c8362
0c8358  mov r8,0x698
0c835c  shl r8,#0x2
0c835e  mov 0xe186,r8
0c8362  LAB_0c8362: mov r8,0xe186
0c8366  shr r8,#0x2
0c8368  mov 0xe16a,r8
0c836c  cmp r8,#0x960
0c8370  jmpr cc_ULE,0x0c837a
0c8372  mov r12,#0x960
0c8376  mov 0xe16a,r12
0c837a  LAB_0c837a: mov r12,0xe15a
0c837e  mov r13,0xe16a
0c8382  shl r13,#0x3
0c8384  calls 0x0a4504
0c8388  mov 0xe172,r4
0c838c  mov r8,[r0+]
0c838e  rets
*/
