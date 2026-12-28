// lam_htr_rear_mon @ 0ca8f0  (376 bytes)

/* task 0x44 (1 s): B1S2 rear heater resistance/warmup monitor (state 0xF56E, +0x96.0, +0xC8, +0xE6)
   -> P0036 (id 0x73) */

void lam_htr_rear_mon(short param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  
  sVar3 = v_lam_obj_ptr;
  if (param_1 == 1) {
    param_3 = 0xf56e;
    param_2 = 0xe38a;
    if (DAT_00e394 == 0) {
      DAT_00e394 = 1;
    }
    else if (*(short *)((uint3)(v_lam_obj_ptr + 200U & 0x3fff) + 0x70000) == DAT_00e396) {
      DAT_00e394 = 2;
    }
    else {
      DAT_00e394 = 3;
      DAT_00e390 = 0;
    }
    DAT_00e396 = *(short *)((uint3)(v_lam_obj_ptr + 200U & 0x3fff) + 0x70000);
  }
  if (*(short *)((uint3)(param_2 + 10 & 0x3fff) + 0x70000) == 3) {
    *(undefined2 *)((uint3)(param_2 + 4 & 0x3fff) + 0x70000) =
         *(undefined2 *)((uint3)(v_lam_obj_ptr + 0xe6U & 0x3fff) + 0x70000);
  }
  else {
    *(undefined1 *)((uint3)(param_2 + 6 & 0x3fff) + 0x70000) = 0;
  }
  uVar1 = param_2 + 8;
  if (*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) != 3) {
    if (((((v_pwr_flags & 0x800) == 0) || ((v_eng_flags & 2) != 0)) || ((v_eng_flags & 1) != 0)) ||
       ((v_obd_mon_inhibit & 0x200) != 0)) {
      *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 0;
    }
    else {
      if (((((*(ushort *)((uint3)(sVar3 + 0x96U & 0x3fff) + 0x70000) & 1) == 0) ||
           (*(short *)((uint3)(param_3 & 0x3fff) + 0x70000) != 4)) ||
          ((v_ubatt <= c_htr_rear_mon_ubatt_min ||
           ((c_htr_rear_mon_ubatt_max <= v_ubatt || (v_exh_temp <= c_htr_rear_mon_exh_lo)))))) ||
         ((c_htr_rear_mon_exh_hi <= v_exh_temp ||
          ((((v_air_flow_ref <= c_htr_rear_mon_air_min || (c_htr_rear_mon_air_max <= v_air_flow_ref)
             ) || (*(byte *)((uint3)(param_3 + 2 & 0x3fff) + 0x70000) <= c_htr_rear_mon_tmr_min)) ||
           (c_htr_rear_mon_tmr_max <= *(byte *)((uint3)(param_3 + 2 & 0x3fff) + 0x70000))))))) {
        *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 1;
        return;
      }
      *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 2;
      if (*(short *)((uint3)(param_2 + 10 & 0x3fff) + 0x70000) == 3) {
        if (*(ushort *)((uint3)(param_2 & 0x3fff) + 0x70000) < 0x3ff) {
          *(short *)((uint3)(param_2 & 0x3fff) + 0x70000) =
               *(short *)((uint3)(param_2 & 0x3fff) + 0x70000) + 1;
        }
        if (((*(ushort *)((uint3)(param_2 + 4 & 0x3fff) + 0x70000) < c_htr_rear_mon_r_lo) ||
            (c_htr_rear_mon_r_hi < *(ushort *)(param_2 + 4))) &&
           (uVar2 = param_2 + 2, *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x70000) < 0x3ff)) {
          *(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
               *(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) + 1;
        }
        if (*(ushort *)((uint3)(param_2 & 0x3fff) + 0x70000) < c_htr_rear_mon_samples) {
          if (*(ushort *)((uint3)(param_2 + 2 & 0x3fff) + 0x70000) < c_htr_rear_mon_fail_cnt) {
            obd_fault_report(0x73,0);
          }
          else {
            obd_fault_report(0x73,4);
          }
          DAT_00fdac = DAT_00fdac & 0xfff7 | ((v_flt_status_tmp & 2) >> 1) << 3;
          return;
        }
        *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 3;
        return;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0ca8f0  mov r14,0xf5ec
0ca8f4  cmp r12,#0x1
0ca8f6  jmpr cc_NE,0x0ca900
0ca8f8  mov r15,#0xf56e
0ca8fc  mov r13,#0xe38a
0ca900  LAB_0ca900: cmp r12,#0x1
0ca902  jmpr cc_NE,0x0ca936
0ca904  mov r12,0xe394
0ca908  jmpr cc_EQ,0x0ca928
0ca90a  mov r1,[r14+#0xc8]
0ca90e  cmp r1,0xe396
0ca912  jmpr cc_EQ,0x0ca920
0ca914  mov r1,#0x3
0ca916  mov 0xe394,r1
0ca91a  movb 0xe390,0xff1c
0ca91e  jmpr cc_UC,0x0ca92e
0ca920  LAB_0ca920: mov r12,#0x2
0ca922  mov 0xe394,r12
0ca926  jmpr cc_UC,0x0ca92e
0ca928  LAB_0ca928: mov r12,#0x1
0ca92a  mov 0xe394,r12
0ca92e  LAB_0ca92e: mov r12,[r14+#0xc8]
0ca932  mov 0xe396,r12
0ca936  LAB_0ca936: mov r1,r13
0ca938  add r1,#0xa
0ca93c  mov r12,[r1]
0ca93e  cmp r12,#0x3
0ca940  jmpr cc_NE,0x0ca94c
0ca942  mov r12,[r14+#0xe6]
0ca946  mov [r13+#0x4],r12
0ca94a  jmpr cc_UC,0x0ca952
0ca94c  LAB_0ca94c: movb RL2,#0x0
0ca94e  movb [r13+#0x6],RL2
0ca952  LAB_0ca952: mov r12,r13
0ca954  add r12,#0x8
0ca958  mov r2,[r12]
0ca95a  cmp r2,#0x3
0ca95c  jmpa cc_EQ,0x0caa66
0ca960  jb 0xfd8a.0xb,0x0ca968
0ca964  jmpa cc_UC,0x0caa62
0ca968  LAB_0ca968: jnb 0xfdbe.0x1,0x0ca970
0ca96c  jmpa cc_UC,0x0caa62
0ca970  LAB_0ca970: jnb 0xfdbe.0x0,0x0ca978
0ca974  jmpa cc_UC,0x0caa62
0ca978  LAB_0ca978: jnb 0xfd44.0x9,0x0ca980
0ca97c  jmpa cc_UC,0x0caa62
0ca980  LAB_0ca980: mov r2,[r14+#0x96]
0ca984  jnb r2.0x0,0x0caa5c
0ca988  mov r14,[r15]
0ca98a  cmp r14,#0x4
0ca98c  jmpa cc_NE,0x0caa5c
0ca990  movb RL2,0xcd3a
0ca994  cmpb RL2,0x419
0ca998  jmpa cc_ULE,0x0caa5c
0ca99c  movb RL2,0xcd3a
0ca9a0  cmpb RL2,0x410
0ca9a4  jmpa cc_NC,0x0caa5c
0ca9a8  mov r14,0xe458
0ca9ac  cmp r14,0x792
0ca9b0  jmpa cc_ULE,0x0caa5c
0ca9b4  cmp r14,0x78c
0ca9b8  jmpa cc_NC,0x0caa5c
0ca9bc  mov r2,0xd6e4
0ca9c0  cmp r2,0x62a
0ca9c4  jmpa cc_ULE,0x0caa5c
0ca9c8  cmp r2,0x626
0ca9cc  jmpa cc_NC,0x0caa5c
0ca9d0  mov r14,r15
0ca9d2  add r14,#0x2
0ca9d4  movb RL3,[r14]
0ca9d6  cmpb RL3,0x2c5
0ca9da  jmpa cc_ULE,0x0caa5c
0ca9de  movb RL3,[r14]
0ca9e0  cmpb RL3,0x2c3
0ca9e4  jmpa cc_NC,0x0caa5c
0ca9e8  mov r14,#0x2
0ca9ea  mov [r12],r14
0ca9ec  mov r15,[r1]
0ca9ee  cmp r15,#0x3
0ca9f0  jmpa cc_NE,0x0caa66
0ca9f4  mov r15,[r13]
0ca9f6  cmp r15,#0x3ff
0ca9fa  jmpr cc_NC,0x0caa02
0ca9fc  mov r15,[r13]
0ca9fe  add r15,#0x1
0caa00  mov [r13],r15
0caa02  LAB_0caa02: mov r14,r13
0caa04  add r14,#0x4
0caa06  mov r15,[r14]
0caa08  cmp r15,0x6c2
0caa0c  jmpr cc_C,0x0caa16
0caa0e  mov r14,[r14]
0caa10  cmp r14,0x6c0
0caa14  jmpr cc_ULE,0x0caa28
0caa16  LAB_0caa16: mov r14,r13
0caa18  add r14,#0x2
0caa1a  mov r15,[r14]
0caa1c  cmp r15,#0x3ff
0caa20  jmpr cc_NC,0x0caa28
0caa22  mov r15,[r14]
0caa24  add r15,#0x1
0caa26  mov [r14],r15
0caa28  LAB_0caa28: mov r14,[r13]
0caa2a  cmp r14,0x780
0caa2e  jmpr cc_C,0x0caa36
0caa30  mov r13,#0x3
0caa32  mov [r12],r13
0caa34  rets
0caa36  LAB_0caa36: mov r12,[r13+#0x2]
0caa3a  cmp r12,0x5ca
0caa3e  jmpr cc_C,0x0caa4c
0caa40  mov r12,#0x73
0caa44  mov r13,#0x4
0caa46  calls 0x0b6f98
0caa4a  jmpr cc_UC,0x0caa56
0caa4c  LAB_0caa4c: mov r12,#0x73
0caa50  mov r13,#0x0
0caa52  calls 0x0b6f98
0caa56  LAB_0caa56: bmov 0xfdac.0x3,0xfd9c.0x1
0caa5a  rets
0caa5c  LAB_0caa5c: mov r13,#0x1
0caa5e  mov [r12],r13
0caa60  rets
0caa62  LAB_0caa62: mov r13,#0x0
0caa64  mov [r12],r13
0caa66  LAB_0caa66: rets
*/
