// lam_htr_front_mon @ 0ca774  (380 bytes)

/* task 0x44 (1 s): B1S1 front heater resistance/warmup monitor (state 0xD6C8, +0x68.0, +0xEE,
   +0x10C) -> P0030 (id 0x72) */

void lam_htr_front_mon(short param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  
  sVar3 = v_lam_obj_ptr;
  if (param_1 == 1) {
    param_3 = 0xd6c8;
    param_2 = 0xe37e;
    if (DAT_00e388 == 0) {
      DAT_00e388 = 1;
    }
    else if (*(short *)((uint3)(v_lam_obj_ptr + 0xeeU & 0x3fff) + 0x70000) == DAT_00e398) {
      DAT_00e388 = 2;
    }
    else {
      DAT_00e388 = 3;
      DAT_00e384 = 0;
    }
    DAT_00e398 = *(short *)((uint3)(v_lam_obj_ptr + 0xeeU & 0x3fff) + 0x70000);
  }
  if (*(short *)((uint3)(param_2 + 10 & 0x3fff) + 0x70000) == 3) {
    DAT_00f5bc = *(undefined2 *)((uint3)(v_lam_obj_ptr + 0x10cU & 0x3fff) + 0x70000);
    *(undefined2 *)((uint3)(param_2 + 4 & 0x3fff) + 0x70000) = DAT_00f5bc;
  }
  else {
    *(undefined1 *)((uint3)(param_2 + 6 & 0x3fff) + 0x70000) = 0;
  }
  uVar1 = param_2 + 8;
  if (*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) != 3) {
    if (((((v_pwr_flags & 0x800) == 0) || ((v_eng_flags & 2) != 0)) || ((v_eng_flags & 1) != 0)) ||
       ((v_obd_mon_inhibit & 0x100) != 0)) {
      *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 0;
    }
    else {
      if (((((*(ushort *)((uint3)(sVar3 + 0x68U & 0x3fff) + 0x70000) & 1) == 0) ||
           (*(short *)((uint3)(param_3 & 0x3fff) + 0x70000) != 4)) ||
          ((v_ubatt <= c_htr_front_mon_ubatt_min ||
           ((c_htr_front_mon_ubatt_max <= v_ubatt || (v_exh_temp <= c_htr_front_mon_exh_lo)))))) ||
         ((c_htr_front_mon_exh_hi <= v_exh_temp ||
          ((((v_air_flow_ref <= c_htr_front_mon_air_min ||
             (c_htr_front_mon_air_max <= v_air_flow_ref)) ||
            (*(byte *)((uint3)(param_3 + 2 & 0x3fff) + 0x70000) <= c_htr_front_mon_tmr_min)) ||
           (c_htr_front_mon_tmr_max <= *(byte *)((uint3)(param_3 + 2 & 0x3fff) + 0x70000))))))) {
        *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 1;
        return;
      }
      *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = 2;
      if (*(short *)((uint3)(param_2 + 10 & 0x3fff) + 0x70000) == 3) {
        if (*(ushort *)((uint3)(param_2 & 0x3fff) + 0x70000) < 0x3ff) {
          *(short *)((uint3)(param_2 & 0x3fff) + 0x70000) =
               *(short *)((uint3)(param_2 & 0x3fff) + 0x70000) + 1;
        }
        if (((*(ushort *)((uint3)(param_2 + 4 & 0x3fff) + 0x70000) < c_htr_front_mon_r_lo) ||
            (c_htr_front_mon_r_hi < *(ushort *)(param_2 + 4))) &&
           (uVar2 = param_2 + 2, *(ushort *)((uint3)(uVar2 & 0x3fff) + 0x70000) < 0x3ff)) {
          *(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
               *(short *)((uint3)(uVar2 & 0x3fff) + 0x70000) + 1;
        }
        if (*(ushort *)((uint3)(param_2 & 0x3fff) + 0x70000) < c_htr_front_mon_samples) {
          if (*(ushort *)((uint3)(param_2 + 2 & 0x3fff) + 0x70000) < c_htr_front_mon_fail_cnt) {
            obd_fault_report(0x72,0);
          }
          else {
            obd_fault_report(0x72,4);
          }
          DAT_00fdac = DAT_00fdac & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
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
0ca774  mov r14,0xf5ec
0ca778  cmp r12,#0x1
0ca77a  jmpr cc_NE,0x0ca784
0ca77c  mov r15,#0xd6c8
0ca780  mov r13,#0xe37e
0ca784  LAB_0ca784: cmp r12,#0x1
0ca786  jmpr cc_NE,0x0ca7ba
0ca788  mov r12,0xe388
0ca78c  jmpr cc_EQ,0x0ca7ac
0ca78e  mov r1,[r14+#0xee]
0ca792  cmp r1,0xe398
0ca796  jmpr cc_EQ,0x0ca7a4
0ca798  mov r1,#0x3
0ca79a  mov 0xe388,r1
0ca79e  movb 0xe384,0xff1c
0ca7a2  jmpr cc_UC,0x0ca7b2
0ca7a4  LAB_0ca7a4: mov r12,#0x2
0ca7a6  mov 0xe388,r12
0ca7aa  jmpr cc_UC,0x0ca7b2
0ca7ac  LAB_0ca7ac: mov r12,#0x1
0ca7ae  mov 0xe388,r12
0ca7b2  LAB_0ca7b2: mov r12,[r14+#0xee]
0ca7b6  mov 0xe398,r12
0ca7ba  LAB_0ca7ba: mov r1,r13
0ca7bc  add r1,#0xa
0ca7c0  mov r12,[r1]
0ca7c2  cmp r12,#0x3
0ca7c4  jmpr cc_NE,0x0ca7d4
0ca7c6  mov r12,[r14+#0x10c]
0ca7ca  mov [r13+#0x4],r12
0ca7ce  mov 0xf5bc,r12
0ca7d2  jmpr cc_UC,0x0ca7da
0ca7d4  LAB_0ca7d4: movb RL2,#0x0
0ca7d6  movb [r13+#0x6],RL2
0ca7da  LAB_0ca7da: mov r12,r13
0ca7dc  add r12,#0x8
0ca7e0  mov r2,[r12]
0ca7e2  cmp r2,#0x3
0ca7e4  jmpa cc_EQ,0x0ca8ee
0ca7e8  jb 0xfd8a.0xb,0x0ca7f0
0ca7ec  jmpa cc_UC,0x0ca8ea
0ca7f0  LAB_0ca7f0: jnb 0xfdbe.0x1,0x0ca7f8
0ca7f4  jmpa cc_UC,0x0ca8ea
0ca7f8  LAB_0ca7f8: jnb 0xfdbe.0x0,0x0ca800
0ca7fc  jmpa cc_UC,0x0ca8ea
0ca800  LAB_0ca800: jnb 0xfd44.0x8,0x0ca808
0ca804  jmpa cc_UC,0x0ca8ea
0ca808  LAB_0ca808: mov r2,[r14+#0x68]
0ca80c  jnb r2.0x0,0x0ca8e4
0ca810  mov r14,[r15]
0ca812  cmp r14,#0x4
0ca814  jmpa cc_NE,0x0ca8e4
0ca818  movb RL2,0xcd3a
0ca81c  cmpb RL2,0x41a
0ca820  jmpa cc_ULE,0x0ca8e4
0ca824  movb RL2,0xcd3a
0ca828  cmpb RL2,0x411
0ca82c  jmpa cc_NC,0x0ca8e4
0ca830  mov r14,0xe458
0ca834  cmp r14,0x794
0ca838  jmpa cc_ULE,0x0ca8e4
0ca83c  cmp r14,0x78e
0ca840  jmpa cc_NC,0x0ca8e4
0ca844  mov r2,0xd6e4
0ca848  cmp r2,0x62c
0ca84c  jmpa cc_ULE,0x0ca8e4
0ca850  cmp r2,0x628
0ca854  jmpa cc_NC,0x0ca8e4
0ca858  mov r14,r15
0ca85a  add r14,#0x2
0ca85c  movb RL3,[r14]
0ca85e  cmpb RL3,0x2c6
0ca862  jmpa cc_ULE,0x0ca8e4
0ca866  movb RL3,[r14]
0ca868  cmpb RL3,0x2c4
0ca86c  jmpa cc_NC,0x0ca8e4
0ca870  mov r14,#0x2
0ca872  mov [r12],r14
0ca874  mov r15,[r1]
0ca876  cmp r15,#0x3
0ca878  jmpa cc_NE,0x0ca8ee
0ca87c  mov r15,[r13]
0ca87e  cmp r15,#0x3ff
0ca882  jmpr cc_NC,0x0ca88a
0ca884  mov r15,[r13]
0ca886  add r15,#0x1
0ca888  mov [r13],r15
0ca88a  LAB_0ca88a: mov r14,r13
0ca88c  add r14,#0x4
0ca88e  mov r15,[r14]
0ca890  cmp r15,0x6c6
0ca894  jmpr cc_C,0x0ca89e
0ca896  mov r14,[r14]
0ca898  cmp r14,0x6c4
0ca89c  jmpr cc_ULE,0x0ca8b0
0ca89e  LAB_0ca89e: mov r14,r13
0ca8a0  add r14,#0x2
0ca8a2  mov r15,[r14]
0ca8a4  cmp r15,#0x3ff
0ca8a8  jmpr cc_NC,0x0ca8b0
0ca8aa  mov r15,[r14]
0ca8ac  add r15,#0x1
0ca8ae  mov [r14],r15
0ca8b0  LAB_0ca8b0: mov r14,[r13]
0ca8b2  cmp r14,0x782
0ca8b6  jmpr cc_C,0x0ca8be
0ca8b8  mov r13,#0x3
0ca8ba  mov [r12],r13
0ca8bc  rets
0ca8be  LAB_0ca8be: mov r12,[r13+#0x2]
0ca8c2  cmp r12,0x5cc
0ca8c6  jmpr cc_C,0x0ca8d4
0ca8c8  mov r12,#0x72
0ca8cc  mov r13,#0x4
0ca8ce  calls 0x0b6f98
0ca8d2  jmpr cc_UC,0x0ca8de
0ca8d4  LAB_0ca8d4: mov r12,#0x72
0ca8d8  mov r13,#0x0
0ca8da  calls 0x0b6f98
0ca8de  LAB_0ca8de: bmov 0xfdac.0x2,0xfd9c.0x1
0ca8e2  rets
0ca8e4  LAB_0ca8e4: mov r13,#0x1
0ca8e6  mov [r12],r13
0ca8e8  rets
0ca8ea  LAB_0ca8ea: mov r13,#0x0
0ca8ec  mov [r12],r13
0ca8ee  LAB_0ca8ee: rets
*/
