// obd_drivecycle_start @ 0c8e44  (480 bytes)

/* on engine run: sets 0xFD60.0/.1, increments 0xCAF0, updates readiness for ids 0x48/0x41/0x3E and
   MIL/dc counts across slots */

void obd_drivecycle_start(void)

{
  short sVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  undefined1 uVar7;
  char cVar8;
  ushort uVar9;
  
  uVar9 = v_obd_dc_flags | 2;
  if ((v_obd_dc_flags & 1) == 0) {
    if (c_obd_dc_start_dly == 0) {
      v_obd_dc_flags = v_obd_dc_flags | 0x23;
    }
    else {
      DAT_00f654 = (ushort)c_obd_dc_start_dly;
      v_obd_dc_flags = v_obd_dc_flags | 3;
    }
    v_misf_emiss_win_cnt = 0;
    if (v_obd_dc_count != -1) {
      v_obd_dc_count = v_obd_dc_count + '\x01';
    }
    DAT_00e34a = v_rpm32;
    v_obd_env_misf_cat = v_rpm32;
    DAT_00e34b = v_air_charge_pred._1_1_;
    DAT_00e349 = v_air_charge_pred._1_1_;
    uVar9 = obd_fault_symptom_flags(0x48);
    if ((uVar9 & 1) != 0) {
      DAT_00e2de = DAT_00e2de | 0x20;
      if ((DAT_00fda6 & 0x100) == 0) {
        DAT_00e1d8 = DAT_00e1d8 & 0xfeff;
      }
      else {
        uVar7 = obd_fault_get_symptom(0x48);
        obd_fault_test_status_upd(0x48,uVar7);
      }
    }
    uVar9 = obd_fault_symptom_flags(0x41);
    if ((uVar9 & 1) != 0) {
      DAT_00e2d0 = DAT_00e2d0 | 0x20;
      if ((DAT_00fda6 & 2) == 0) {
        DAT_00e1d8 = DAT_00e1d8 & 0xfffd;
      }
      else {
        uVar7 = obd_fault_get_symptom(0x41);
        obd_fault_test_status_upd(0x41,uVar7);
      }
    }
    uVar9 = obd_fault_symptom_flags(0x3e);
    if ((uVar9 & 1) != 0) {
      DAT_00e2ca = DAT_00e2ca | 0x20;
      if ((DAT_00fda4 & 0x4000) == 0) {
        DAT_00e1d6 = DAT_00e1d6 & 0xbfff;
      }
      else {
        uVar7 = obd_fault_get_symptom(0x3e);
        obd_fault_test_status_upd(0x3e,uVar7);
      }
    }
    uVar6 = 0;
    uVar9 = v_obd_dc_flags;
    if (v_flt_count != 0) {
      do {
        uVar5 = uVar6 * 0x20;
        v_flt_status_tmp = (ushort)*(byte *)((uint3)(uVar5 + 0xd1fe & 0x3fff) + 0x70000);
        uVar9 = uVar5 + 0xd1ff;
        *(byte *)((uint3)(uVar9 & 0x3fff) + 0x70000) =
             *(byte *)((uint3)(uVar9 & 0x3fff) + 0x70000) & 0xfe;
        bVar3 = (&v_flt_tab)[uVar5];
        sVar1 = *(short *)((uint3)bVar3 * 8 + 0x90e90);
        bVar2 = *(byte *)((uint3)(sVar1 + 0xf +
                                  (ushort)*(byte *)((uint3)(uVar5 + 0xd1fc & 0x3fff) + 0x70000) &
                                 0x3fff) + 0x70000);
        if ((v_flt_status_tmp & 2) == 0) {
          if (((&v_flt_id_state)[(uint3)bVar3 * 2] & 0x20) != 0) {
            (&DAT_00d201)[uVar5] = 0;
            *(byte *)((uint3)(uVar9 & 0x3fff) + 0x70000) =
                 *(byte *)((uint3)(uVar9 & 0x3fff) + 0x70000) & 0xfe;
          }
        }
        else {
          if ((bVar2 & 8) != 0) {
            obd_fault_test_status_upd
                      (bVar3,*(undefined1 *)((uint3)(uVar5 + 0xd1fc & 0x3fff) + 0x70000));
          }
          if ((((bVar2 & 0x22) == 0x22) && (((&v_flt_id_state)[(uint3)bVar3 * 2] & 0x20) != 0)) &&
             ((*(byte *)((uint3)(uVar9 & 0x3fff) + 0x70000) & 1) == 0)) {
            uVar4 = uVar5 + 0xd201;
            if (*(byte *)((uint3)(uVar4 & 0x3fff) + 0x70000) <
                *(byte *)((uint3)(sVar1 + 7U & 0x3fff) + 0x70000)) {
              *(char *)((uint3)(uVar4 & 0x3fff) + 0x70000) =
                   *(char *)((uint3)(uVar4 & 0x3fff) + 0x70000) + '\x01';
            }
            *(byte *)((uint3)(uVar9 & 0x3fff) + 0x70000) =
                 *(byte *)((uint3)(uVar9 & 0x3fff) + 0x70000) | 1;
          }
        }
        if ((((v_flt_status_tmp & 2) == 0) || (cVar8 = obd_fault_mil_cond(uVar6), cVar8 == '\0')) &&
           (((&v_flt_id_state)[(uint3)bVar3 * 2] & 8) == 0)) {
          v_flt_status_tmp = v_flt_status_tmp & 0xff7f;
        }
        else {
          v_flt_status_tmp = v_flt_status_tmp | 0x80;
        }
        *(undefined1 *)((uint3)(uVar5 + 0xd1fe & 0x3fff) + 0x70000) = (undefined1)v_flt_status_tmp;
        bVar2 = (char)uVar6 + 1;
        uVar6 = (ushort)bVar2;
        uVar9 = v_obd_dc_flags;
      } while (bVar2 < v_flt_count);
    }
  }
  v_obd_dc_flags = uVar9;
  return;
}


/* ---- disassembly ----
0c8e44  mov [-r0],r8
0c8e46  mov [-r0],r7
0c8e48  mov [-r0],r6
0c8e4a  bset 0xfd60.0x1
0c8e4c  jnb 0xfd60.0x0,0x0c8e54
0c8e50  jmpa cc_UC,0x0c901c
0c8e54  LAB_0c8e54: bset 0xfd60.0x0
0c8e56  movb RL1,0x32d
0c8e5a  jmpr cc_EQ,0x0c8e64
0c8e5c  movbz r12,RL1
0c8e5e  mov 0xf654,r12
0c8e62  jmpr cc_UC,0x0c8e66
0c8e64  LAB_0c8e64: bset 0xfd60.0x5
0c8e66  LAB_0c8e66: movb 0xca9b,0xff1c
0c8e6a  movb RL6,0xcaf0
0c8e6e  cmpb RL6,#0xff
0c8e72  jmpr cc_EQ,0x0c8e78
0c8e74  subb 0xcaf0,0xff1e
0c8e78  LAB_0c8e78: movb RL6,0xcada
0c8e7c  movb 0xe34a,RL6
0c8e80  movb 0xe348,RL6
0c8e84  movb RL7,0xd6df
0c8e88  movb 0xe34b,RL7
0c8e8c  movb 0xe349,RL7
0c8e90  mov r12,#0x48
0c8e94  calls 0x0b74aa
0c8e98  jnb r4.0x0,0x0c8ec4
0c8e9c  movb RL6,#0x20
0c8ea0  orb 0xe2de,RL6
0c8ea4  jb 0xfda6.0x8,0x0c8eb2
0c8ea8  mov r8,#0xfeff
0c8eac  and 0xe1d8,r8
0c8eb0  jmpr cc_UC,0x0c8ec4
0c8eb2  LAB_0c8eb2: mov r12,#0x48
0c8eb6  calls 0x0b7460
0c8eba  movbz r13,RL4
0c8ebc  mov r12,#0x48
0c8ec0  calls 0x0c8c7a
0c8ec4  LAB_0c8ec4: mov r12,#0x41
0c8ec8  calls 0x0b74aa
0c8ecc  jnb r4.0x0,0x0c8ef8
0c8ed0  movb RL6,#0x20
0c8ed4  orb 0xe2d0,RL6
0c8ed8  jb 0xfda6.0x1,0x0c8ee6
0c8edc  mov r8,#0xfffd
0c8ee0  and 0xe1d8,r8
0c8ee4  jmpr cc_UC,0x0c8ef8
0c8ee6  LAB_0c8ee6: mov r12,#0x41
0c8eea  calls 0x0b7460
0c8eee  movbz r13,RL4
0c8ef0  mov r12,#0x41
0c8ef4  calls 0x0c8c7a
0c8ef8  LAB_0c8ef8: mov r12,#0x3e
0c8efc  calls 0x0b74aa
0c8f00  jnb r4.0x0,0x0c8f2c
0c8f04  movb RL6,#0x20
0c8f08  orb 0xe2ca,RL6
0c8f0c  jb 0xfda4.0xe,0x0c8f1a
0c8f10  mov r8,#0xbfff
0c8f14  and 0xe1d6,r8
0c8f18  jmpr cc_UC,0x0c8f2c
0c8f1a  LAB_0c8f1a: mov r12,#0x3e
0c8f1e  calls 0x0b7460
0c8f22  movbz r13,RL4
0c8f24  mov r12,#0x3e
0c8f28  calls 0x0c8c7a
0c8f2c  LAB_0c8f2c: movb RL1,#0x0
0c8f2e  movb RL6,#0x0
0c8f30  cmpb RL6,0xc81a
0c8f34  jmpa cc_NC,0x0c901c
0c8f38  LAB_0c8f38: mov r8,#0xd1fe
0c8f3c  movbz r13,RL1
0c8f3e  shl r13,#0x5
0c8f40  add r8,r13
0c8f42  movb RL6,[r8]
0c8f44  movbz r6,RL6
0c8f46  mov 0xfd9c,r6
0c8f4a  mov r14,#0xd1ff
0c8f4e  add r14,r13
0c8f50  movb RL6,[r14]
0c8f52  bclr r6.0x0
0c8f54  movb [r14],RL6
0c8f56  movb RL6,[r13+#0xd1fa]
0c8f5a  movbz r7,RL6
0c8f5c  shl r7,#0x3
0c8f5e  mov r12,[r7+#0x8e90]
0c8f62  mov r15,#0xd1fc
0c8f66  add r15,r13
0c8f68  movb RL2,[r15]
0c8f6a  movbz r2,RL2
0c8f6c  mov r3,r12
0c8f6e  add r3,#0xf
0c8f72  add r3,r2
0c8f74  movb RL7,[r3]
0c8f76  jnb 0xfd9c.0x1,0x0c8fd2
0c8f7a  jnb r7.0x3,0x0c8f98
0c8f7e  mov [-r0],r1
0c8f80  mov [-r0],r14
0c8f82  mov [-r0],r13
0c8f84  mov [-r0],r12
0c8f86  movbz r12,RL6
0c8f88  movb RL2,[r15]
0c8f8a  movbz r13,RL2
0c8f8c  calls 0x0c8c7a
0c8f90  mov r12,[r0+]
0c8f92  mov r13,[r0+]
0c8f94  mov r14,[r0+]
0c8f96  mov r1,[r0+]
0c8f98  LAB_0c8f98: and r7,#0x22
0c8f9c  cmp r7,#0x22
0c8fa0  jmpr cc_NE,0x0c8fea
0c8fa2  movbz r7,RL6
0c8fa4  shl r7,#0x1
0c8fa6  movb RL2,[r7+#0xe24e]
0c8faa  jnb r2.0x5,0x0c8fea
0c8fae  movb RL7,[r14]
0c8fb0  jb r7.0x0,0x0c8fea
0c8fb4  mov r15,#0xd201
0c8fb8  add r15,r13
0c8fba  movb RL7,[r15]
0c8fbc  movb RL2,[r12+#0x7]
0c8fc0  cmpb RL7,RL2
0c8fc2  jmpr cc_NC,0x0c8fca
0c8fc4  movb RL7,[r15]
0c8fc6  addb RL7,#0x1
0c8fc8  movb [r15],RL7
0c8fca  LAB_0c8fca: movb RL7,[r14]
0c8fcc  bset r7.0x0
0c8fce  movb [r14],RL7
0c8fd0  jmpr cc_UC,0x0c8fea
0c8fd2  LAB_0c8fd2: movbz r7,RL6
0c8fd4  shl r7,#0x1
0c8fd6  movb RL2,[r7+#0xe24e]
0c8fda  jnb r2.0x5,0x0c8fea
0c8fde  movb RL7,#0x0
0c8fe0  movb [r13+#0xd201],RL7
0c8fe4  movb RL2,[r14]
0c8fe6  bclr r2.0x0
0c8fe8  movb [r14],RL2
0c8fea  LAB_0c8fea: jnb 0xfd9c.0x1,0x0c8ffc
0c8fee  mov r7,r1
0c8ff0  movbz r12,RL1
0c8ff2  calls 0x0b7720
0c8ff6  mov r1,r7
0c8ff8  cmpb RL4,#0x0
0c8ffa  jmpr cc_NE,0x0c9008
0c8ffc  LAB_0c8ffc: movbz r6,RL6
0c8ffe  shl r6,#0x1
0c9000  movb RL7,[r6+#0xe24e]
0c9004  jnb r7.0x3,0x0c900c
0c9008  LAB_0c9008: bset 0xfd9c.0x7
0c900a  jmpr cc_UC,0x0c900e
0c900c  LAB_0c900c: bclr 0xfd9c.0x7
0c900e  LAB_0c900e: movb [r8],0xfd9c
0c9012  addb RL1,#0x1
0c9014  cmpb RL1,0xc81a
0c9018  jmpa cc_C,0x0c8f38
0c901c  LAB_0c901c: mov r6,[r0+]
0c901e  mov r7,[r0+]
0c9020  mov r8,[r0+]
0c9022  rets
*/
