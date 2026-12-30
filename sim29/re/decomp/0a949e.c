// evap_flow_duty_10ms @ 0a949e  (844 bytes)

/* 10 ms (task 0x31 0d2980): runs 25-sample transport-delay ring buffer (0xC9A6, delay/PT1 maps
   0x91DAE/B6), computes purge flow 0xC992 & cylinder purge charge 0xC98C, looks up valve duty
   0xE0E5 from 12x12 u8 map 0x91D82 (0xF7052) */

void evap_flow_duty_10ms(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  short sVar3;
  byte bVar4;
  char cVar5;
  undefined1 uVar6;
  short sVar7;
  ushort uVar8;
  undefined2 uVar9;
  ushort uVar10;
  short sVar11;
  undefined4 uVar12;
  
  uVar8 = v_fan_evap_flags_fd28;
  if ((uVar8 & 0x80) == 0) {
    uVar8 = v_evap_flags_fd2a;
    if ((uVar8 & 2) == 0) {
      uVar6 = v_rpm_u8;
      sVar7 = lib_map1d_u8_x8(0x5db6,uVar6);
      uVar6 = v_rpm_u8;
      uVar8 = lib_map1d_u8_x8(0x5dae,uVar6);
      sVar11 = v_evap_delay_ptr;
      if ((ushort)((sVar11 + 0x365a) / 2) < (uVar8 & 0xff)) {
        sVar11 = v_evap_delay_ptr;
        sVar11 = sVar11 + 0x32;
      }
      else {
        sVar11 = v_evap_delay_ptr;
      }
      if (DAT_0f2265 == '\0') {
        uVar10 = v_evap_delay_ptr;
        uVar9 = DAT_00c9fa;
        *(undefined2 *)((uint3)(uVar10 & 0x3fff) + 0xf0000) = uVar9;
        sVar3 = v_evap_delay_ptr;
        v_evap_delay_ptr = sVar3 + 2;
        sVar3 = v_evap_delay_ptr;
        if (0x18 < (sVar3 + 0x365a) / 2) {
          v_evap_delay_ptr = 0xc9a6;
        }
      }
      else {
        uVar10 = v_evap_flags_fd2a;
        if ((uVar10 & 4) == 0) {
          sVar3 = v_evap_delay_ptr;
          v_evap_delay_ptr = sVar3 + 2;
          sVar3 = v_evap_delay_ptr;
          if (0x18 < (sVar3 + 0x365a) / 2) {
            v_evap_delay_ptr = 0xc9a6;
          }
        }
        else {
          uVar10 = v_evap_delay_ptr;
          uVar9 = DAT_00c9fa;
          *(undefined2 *)((uint3)(uVar10 & 0x3fff) + 0xf0000) = uVar9;
        }
      }
      uVar9 = v_evap_flow_delayed;
      uVar9 = lib_lerp_u16(uVar9,*(undefined2 *)
                                  ((uint3)(sVar11 + (uVar8 & 0xff) * -2 & 0x3fff) + 0xf0000),
                           sVar7 << 8);
      v_evap_flow_delayed = uVar9;
    }
    else {
      uVar8 = 0;
      do {
        uVar9 = DAT_00c9fa;
        *(undefined2 *)((int3)&v_evap_delay_ring + (uint3)(uVar8 << 1)) = uVar9;
        uVar8 = uVar8 + 1;
      } while (uVar8 < 0x19);
      uVar9 = DAT_00c9fa;
      v_evap_flow_delayed = uVar9;
    }
    uVar1 = v_evap_flow_raw;
    uVar9 = v_evap_flow_delayed;
    uVar9 = lib_sub_sat_u16(uVar1,uVar9);
    DAT_00c990 = uVar9;
    uVar1 = DAT_00c99e;
    uVar2 = DAT_00c9a0;
    uVar9 = v_evap_flow_delayed;
    uVar12 = lib_add_sat_u32(uVar1,uVar2,uVar9,0);
    DAT_00c99e = (short)uVar12;
    DAT_00c9a0 = (short)((uint)uVar12 >> 0x10);
    sVar11 = v_rpm_u16;
    if (sVar11 == 0) {
      DAT_00c98c = 0;
    }
    else {
      uVar8 = v_evap_flow_delayed;
      sVar11 = v_rpm_u16;
      uVar9 = lib_div_u32_u16_rnd_sat
                        ((short)((uint)uVar8 * 0xc0),(short)((uint)uVar8 * 0xc0 >> 0x10),sVar11 << 2
                        );
      DAT_00c98c = uVar9;
    }
    uVar10 = v_evap_max_air_frac;
    uVar8 = v_evap_air_frac;
    if (uVar10 < uVar8) {
      uVar9 = v_evap_max_air_frac;
    }
    else {
      uVar9 = v_evap_air_frac;
    }
    DAT_00c9de = uVar9;
    uVar1 = v_air_cyl_flow;
    uVar9 = lib_mul_u16_shrn_sat(uVar9,uVar1,8);
    DAT_00c99c = uVar9;
    uVar8 = v_obd_lam_psp_flags;
    if ((uVar8 & 2) == 0) {
      if (DAT_0f2264 == '\0') {
        cVar5 = v_evap_sm_state;
        if ((((cVar5 == '\x03') || (cVar5 == '\x04')) ||
            (uVar8 = v_inj_cut_flags, (uVar8 & 0x20) != 0)) ||
           (uVar8 = v_fan_evap_flags_fd28, (uVar8 & 0x40) != 0)) {
          uVar8 = DAT_00c99c;
        }
        else {
          uVar9 = v_air_cyl_flow;
          lib_axis_set_a_u16(0x1084,0x3d,uVar9);
          uVar10 = DAT_00c9da;
          uVar8 = DAT_00c99c;
          if (uVar10 < uVar8) {
            uVar8 = lib_split1d_u16(0x153a,0x3e);
            sVar11 = DAT_00c99c;
            sVar7 = DAT_00c9da;
            if (uVar8 < (ushort)(sVar11 - sVar7)) {
              sVar11 = DAT_00c9da;
              uVar8 = uVar8 + sVar11;
            }
            else {
              uVar8 = DAT_00c99c;
            }
          }
          else {
            uVar8 = lib_split1d_u16(0x152e,0x3e);
            sVar7 = DAT_00c9da;
            sVar11 = DAT_00c99c;
            if (uVar8 < (ushort)(sVar7 - sVar11)) {
              sVar11 = DAT_00c9da;
              uVar8 = sVar11 - uVar8;
            }
            else {
              uVar8 = DAT_00c99c;
            }
          }
        }
        cVar5 = v_evap_sm_state;
        if (((cVar5 != '\x01') && (cVar5 != '\x06')) || (uVar10 = DAT_00c9da, uVar8 < uVar10)) {
          DAT_00c9da = uVar8;
        }
      }
      else {
        DAT_00c9da = DAT_0f1a4a;
      }
    }
    else {
      uVar9 = DAT_00d1ee;
      DAT_00c9da = uVar9;
    }
    uVar9 = DAT_00c9da;
    uVar6 = v_evap_dens_corr;
    uVar9 = lib_mul_u16_u8_shr7_sat(uVar9,uVar6);
    DAT_00c9dc = uVar9;
    sVar11 = v_evap_dp;
    uVar6 = lib_map2d_u8_x16y16(0x5d82,uVar9,sVar11 + -0x8000);
    DAT_00e0e7 = uVar6;
    sVar11 = DAT_00c9dc;
    if (sVar11 == 0) {
      v_evap_duty_req = 0;
    }
    else {
      uVar6 = DAT_00e0e7;
      v_evap_duty_req = uVar6;
    }
    sVar11 = v_evap_dp;
    uVar8 = lib_map1d_u16_x16(0x5da6,sVar11 + -0x8000);
    bVar4 = v_evap_dens_corr;
    uVar10 = lib_div_shl16_rnd_sat(uVar8 >> 1,(ushort)bVar4 << 8);
    uVar8 = DAT_00c9da;
    if (uVar8 <= uVar10) {
      uVar10 = DAT_00c9da;
    }
    v_evap_flow_raw = uVar10;
    uVar9 = DAT_00c9a2;
    uVar1 = DAT_00c9a4;
    uVar12 = lib_add_sat_u32(uVar9,uVar1,uVar10,0);
    DAT_00c9a2 = (short)uVar12;
    DAT_00c9a4 = (short)((uint)uVar12 >> 0x10);
    uVar8 = v_evap_flow_raw;
    uVar9 = v_air_cyl_flow;
    uVar9 = lib_div_u32_u16_rnd_sat(uVar8 << 8,uVar8 >> 8,uVar9);
    DAT_00c994 = uVar9;
  }
  else {
    uVar8 = 0;
    do {
      *(undefined2 *)((int3)&v_evap_delay_ring + (uint3)(uVar8 << 1)) = 0;
      uVar8 = uVar8 + 1;
    } while (uVar8 < 0x19);
    v_evap_flow_delayed = 0;
    DAT_00c99e = 0;
    DAT_00c9a0 = 0;
    DAT_00c98c = 0;
    DAT_00c9de = 0;
    DAT_00c99c = 0;
    DAT_00c9da = 0;
    DAT_00c9dc = 0;
    DAT_00e0e7 = 0;
    v_evap_duty_req = 0;
    v_evap_flow_raw = 0;
    DAT_00c994 = 0;
    DAT_00c9a2 = 0;
    DAT_00c9a4 = 0;
    DAT_00c990 = 0;
  }
  return;
}


/* ---- disassembly ----
0a949e  mov [-r0],r9
0a94a0  mov [-r0],r8
0a94a2  mov [-r0],r7
0a94a4  mov [-r0],r6
0a94a6  jnb 0xfd28.0x7,0x0a94fe
0a94aa  mov r7,#0x0
0a94ac  LAB_0a94ac: mov r4,#0x0
0a94ae  mov r5,r7
0a94b0  shl r5,#0x1
0a94b2  mov [r5+#0xc9a6],r4
0a94b6  add r7,#0x1
0a94b8  cmp r7,#0x19
0a94bc  jmpr cc_C,0x0a94ac
0a94be  mov 0xc98e,0xff1c
0a94c2  mov 0xc99e,0xff1c
0a94c6  mov 0xc9a0,0xff1c
0a94ca  mov 0xc98c,0xff1c
0a94ce  mov 0xc9de,0xff1c
0a94d2  mov 0xc99c,0xff1c
0a94d6  mov 0xc9da,0xff1c
0a94da  mov 0xc9dc,0xff1c
0a94de  movb 0xe0e7,0xff1c
0a94e2  movb 0xe0e5,0xff1c
0a94e6  mov 0xc992,0xff1c
0a94ea  mov 0xc994,0xff1c
0a94ee  mov 0xc9a2,0xff1c
0a94f2  mov 0xc9a4,0xff1c
0a94f6  mov 0xc990,0xff1c
0a94fa  jmpa cc_UC,0x0a97e0
0a94fe  LAB_0a94fe: jnb 0xfd2a.0x1,0x0a9522
0a9502  mov r7,#0x0
0a9504  LAB_0a9504: mov r4,0xc9fa
0a9508  mov r5,r7
0a950a  shl r5,#0x1
0a950c  mov [r5+#0xc9a6],r4
0a9510  add r7,#0x1
0a9512  cmp r7,#0x19
0a9516  jmpr cc_C,0x0a9504
0a9518  mov r4,0xc9fa
0a951c  mov 0xc98e,r4
0a9520  jmpr cc_UC,0x0a95fa
0a9522  LAB_0a9522: mov r12,#0x5db6
0a9526  movbz r13,0xe2c0
0a952a  calls 0x0979ca
0a952e  movbz r4,RL4
0a9530  shl r4,#0x8
0a9532  mov r5,r4
0a9534  ashr r5,#0xf
0a9536  mov r8,r4
0a9538  mov r9,r5
0a953a  mov r12,#0x5dae
0a953e  movbz r13,0xe2c0
0a9542  calls 0x0979ca
0a9546  movbz r7,RL4
0a9548  mov r4,#0xc9a6
0a954c  mov r5,0xc9d8
0a9550  sub r5,r4
0a9552  mov r2,#0x2
0a9554  mov 0xfe0e,r5
0a9558  div r2
0a955a  mov r5,0xfe0e
0a955e  cmp r5,r7
0a9560  jmpr cc_C,0x0a9568
0a9562  mov r6,0xc9d8
0a9566  jmpr cc_UC,0x0a9570
0a9568  LAB_0a9568: mov r6,0xc9d8
0a956c  add r6,#0x32
0a9570  LAB_0a9570: mov r4,r7
0a9572  shl r4,#0x1
0a9574  sub r6,r4
0a9576  movb RL4,0x2265
0a957a  cmpb RL4,#0x0
0a957c  jmpr cc_NE,0x0a95b2
0a957e  mov r4,0xc9d8
0a9582  mov [r4],0xc9fa
0a9586  mov r4,#0x2
0a9588  add 0xc9d8,r4
0a958c  mov r4,0xc9d8
0a9590  mov r5,#0xc9a6
0a9594  sub r4,r5
0a9596  mov r2,#0x2
0a9598  mov 0xfe0e,r4
0a959c  div r2
0a959e  mov r4,0xfe0e
0a95a2  cmp r4,#0x19
0a95a6  jmpr cc_SLT,0x0a95ea
0a95a8  mov r2,#0xc9a6
0a95ac  mov 0xc9d8,r2
0a95b0  jmpr cc_UC,0x0a95ea
0a95b2  LAB_0a95b2: jnb 0xfd2a.0x2,0x0a95c0
0a95b6  mov r4,0xc9d8
0a95ba  mov [r4],0xc9fa
0a95be  jmpr cc_UC,0x0a95ea
0a95c0  LAB_0a95c0: mov r4,#0x2
0a95c2  add 0xc9d8,r4
0a95c6  mov r4,0xc9d8
0a95ca  mov r5,#0xc9a6
0a95ce  sub r4,r5
0a95d0  mov r2,#0x2
0a95d2  mov 0xfe0e,r4
0a95d6  div r2
0a95d8  mov r4,0xfe0e
0a95dc  cmp r4,#0x19
0a95e0  jmpr cc_SLT,0x0a95ea
0a95e2  mov r2,#0xc9a6
0a95e6  mov 0xc9d8,r2
0a95ea  LAB_0a95ea: mov r12,0xc98e
0a95ee  mov r13,[r6]
0a95f0  mov r14,r8
0a95f2  calls 0x098580
0a95f6  mov 0xc98e,r4
0a95fa  LAB_0a95fa: mov r12,0xc992
0a95fe  mov r13,0xc98e
0a9602  calls 0x09909e
0a9606  mov 0xc990,r4
0a960a  mov r12,0xc99e
0a960e  mov r13,0xc9a0
0a9612  mov r14,0xc98e
0a9616  mov r15,#0x0
0a9618  calls 0x09855c
0a961c  mov 0xc99e,r4
0a9620  mov 0xc9a0,r5
0a9624  mov r2,0xd198
0a9628  cmp r2,#0x0
0a962a  jmpr cc_NE,0x0a9632
0a962c  mov 0xc98c,0xff1c
0a9630  jmpr cc_UC,0x0a9656
0a9632  LAB_0a9632: mov r8,0xc98e
0a9636  mov r4,#0xc0
0a963a  mulu r8,r4
0a963c  mov r9,0xfe0c
0a9640  mov r8,0xfe0e
0a9644  mov r12,r8
0a9646  mov r13,r9
0a9648  mov r14,0xd198
0a964c  shl r14,#0x2
0a964e  calls 0x09888e
0a9652  mov 0xc98c,r4
0a9656  LAB_0a9656: mov r4,0xc9fc
0a965a  cmp r4,0xc9f4
0a965e  jmpr cc_NC,0x0a9668
0a9660  jmpr cc_UC,0x0a9662
0a9662  LAB_0a9662: mov r4,0xc9fc
0a9666  jmpr cc_UC,0x0a966c
0a9668  LAB_0a9668: mov r4,0xc9f4
0a966c  LAB_0a966c: mov 0xc9de,r4
0a9670  mov r12,r4
0a9672  mov r13,0xd04a
0a9676  mov r14,#0x8
0a9678  calls 0x098cda
0a967c  mov 0xc99c,r4
0a9680  jb 0xfd5e.0x1,0x0a9730
0a9684  movb RL4,0x2264
0a9688  cmpb RL4,#0x0
0a968a  jmpr cc_NE,0x0a9726
0a968c  movb RL5,0xe0e9
0a9690  cmpb RL5,#0x3
0a9692  jmpr cc_EQ,0x0a970a
0a9694  cmpb RL5,#0x4
0a9696  jmpr cc_EQ,0x0a970a
0a9698  jb 0xfd3e.0x5,0x0a970a
0a969c  jb 0xfd28.0x6,0x0a970a
0a96a0  mov r12,#0x1084
0a96a4  mov r13,#0x3d
0a96a8  mov r14,0xd04a
0a96ac  calls 0x09749e
0a96b0  mov r4,0xc9da
0a96b4  cmp r4,0xc99c
0a96b8  jmpr cc_C,0x0a96e4
0a96ba  mov r12,#0x152e
0a96be  mov r13,#0x3e
0a96c2  calls 0x0975b4
0a96c6  mov r7,r4
0a96c8  mov r4,0xc9da
0a96cc  sub r4,0xc99c
0a96d0  cmp r4,r7
0a96d2  jmpr cc_UGT,0x0a96da
0a96d4  mov r7,0xc99c
0a96d8  jmpr cc_UC,0x0a970e
0a96da  LAB_0a96da: mov r4,0xc9da
0a96de  sub r4,r7
0a96e0  mov r7,r4
0a96e2  jmpr cc_UC,0x0a970e
0a96e4  LAB_0a96e4: mov r12,#0x153a
0a96e8  mov r13,#0x3e
0a96ec  calls 0x0975b4
0a96f0  mov r7,r4
0a96f2  mov r4,0xc99c
0a96f6  sub r4,0xc9da
0a96fa  cmp r4,r7
0a96fc  jmpr cc_UGT,0x0a9704
0a96fe  mov r7,0xc99c
0a9702  jmpr cc_UC,0x0a970e
0a9704  LAB_0a9704: add r7,0xc9da
0a9708  jmpr cc_UC,0x0a970e
0a970a  LAB_0a970a: mov r7,0xc99c
0a970e  LAB_0a970e: movb RL4,0xe0e9
0a9712  cmpb RL4,#0x1
0a9714  jmpr cc_EQ,0x0a971a
0a9716  cmpb RL4,#0x6
0a9718  jmpr cc_NE,0x0a9720
0a971a  LAB_0a971a: cmp r7,0xc9da
0a971e  jmpr cc_NC,0x0a9738
0a9720  LAB_0a9720: mov 0xc9da,r7
0a9724  jmpr cc_UC,0x0a9738
0a9726  LAB_0a9726: mov r4,0x1a4a
0a972a  mov 0xc9da,r4
0a972e  jmpr cc_UC,0x0a9738
0a9730  LAB_0a9730: mov r4,0xd1ee
0a9734  mov 0xc9da,r4
0a9738  LAB_0a9738: mov r12,0xc9da
0a973c  movbz r13,0xe0e6
0a9740  calls 0x098e08
0a9744  mov 0xc9dc,r4
0a9748  mov r12,#0x5d82
0a974c  mov r13,r4
0a974e  mov r14,0xc984
0a9752  add r14,#0x8000
0a9756  calls 0x0981a0
0a975a  movb 0xe0e7,RL4
0a975e  mov r4,0xc9dc
0a9762  cmp r4,#0x0
0a9764  jmpr cc_ULE,0x0a9770
0a9766  movb RL4,0xe0e7
0a976a  movb 0xe0e5,RL4
0a976e  jmpr cc_UC,0x0a9774
0a9770  LAB_0a9770: movb 0xe0e5,0xff1c
0a9774  LAB_0a9774: mov r12,#0x5da6
0a9778  mov r13,0xc984
0a977c  add r13,#0x8000
0a9780  calls 0x097dbc
0a9784  mov r7,r4
0a9786  mov r12,r7
0a9788  shr r12,#0x1
0a978a  movbz r13,0xe0e6
0a978e  shl r13,#0x8
0a9790  calls 0x098770
0a9794  mov r7,r4
0a9796  cmp r7,0xc9da
0a979a  jmpr cc_NC,0x0a97a2
0a979c  jmpr cc_UC,0x0a979e
0a979e  LAB_0a979e: mov r4,r7
0a97a0  jmpr cc_UC,0x0a97a6
0a97a2  LAB_0a97a2: mov r4,0xc9da
0a97a6  LAB_0a97a6: mov 0xc992,r4
0a97aa  mov r12,0xc9a2
0a97ae  mov r13,0xc9a4
0a97b2  mov r5,#0x0
0a97b4  mov r14,r4
0a97b6  mov r15,r5
0a97b8  calls 0x09855c
0a97bc  mov 0xc9a2,r4
0a97c0  mov 0xc9a4,r5
0a97c4  mov r12,0xc992
0a97c8  mov r13,#0x0
0a97ca  mov r2,r12
0a97cc  shl r12,#0x8
0a97ce  shl r13,#0x8
0a97d0  shr r2,#0x8
0a97d2  or r13,r2
0a97d4  mov r14,0xd04a
0a97d8  calls 0x09888e
0a97dc  mov 0xc994,r4
0a97e0  LAB_0a97e0: mov r6,[r0+]
0a97e2  mov r7,[r0+]
0a97e4  mov r8,[r0+]
0a97e6  mov r9,[r0+]
0a97e8  rets
*/
