// misf_rough_road_task @ 0cb38c  (834 bytes)

/* task 0x62 (10 ms): rough-road detector from VSS pulse ring 0xF78E or CAN wheel speed -> sets
   inhibit 0xFD64.4 (timer 0xCB13) */

void misf_rough_road_task(void)

{
  undefined2 uVar1;
  ushort uVar2;
  byte bVar3;
  char cVar4;
  short sVar5;
  short sVar6;
  undefined4 uVar7;
  ushort local_c;
  ushort local_a;
  ushort local_8;
  
  if (((v_misf_ols_ped_flags & 0x10) == 0) || (v_misf_rough_road_tmr == '\0')) {
    v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xffef;
  }
  else {
    v_misf_rough_road_tmr = v_misf_rough_road_tmr + -1;
  }
  if (v_rpm32 <= c_misf_rr_max_rpm32) {
    if ((v_can_flags & 0x80) == 0) {
      if (DAT_00cd4f == DAT_00cd4e) {
        if (((v_misf_ols_ped_flags & 0x40) == 0) && (DAT_00e414 = DAT_00e414 + -1, DAT_00e414 == 0))
        {
          v_rough_road_filt = 0;
          v_rough_road_thr = 0;
          DAT_00cb14 = 0;
          v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xffdf | 0x40;
          bVar3 = 0;
          do {
            (&v_vss_period_ring)[(uint3)bVar3 * 2] = 0xffff;
            (&DAT_00f790)[(uint3)bVar3 * 2] = 0xffff;
            bVar3 = bVar3 + 1;
          } while (bVar3 < 0x10);
        }
      }
      else {
        DAT_00e414 = lib_div_u32_u16_rnd_sat(0xf900,0x15,v_speed_pulse_scale);
        if ((v_misf_ols_ped_flags & 0x40) == 0) {
          local_8 = (&v_vss_period_ring)[(uint3)DAT_00cd4f * 2];
          sVar5 = (&DAT_00f790)[(uint3)DAT_00cd4f * 2];
          if (sVar5 == 0) {
            local_c = 0xbb00;
            local_a = 0xa0ee;
          }
          else {
            sVar6 = 0;
            if (sVar5 != 0) {
              sVar6 = LZCOUNT(sVar5);
            }
            bVar3 = 0x10 - (char)sVar6;
            local_8 = sVar5 << sVar6 | local_8 >> (ushort)bVar3;
            local_a = 0xa0ee >> (ushort)bVar3;
            local_c = 0xbb00;
            uVar2 = (ushort)bVar3;
            if (uVar2 != 0) {
              if (uVar2 < 0x10) {
                local_c = 0xbb00U >> uVar2 | -0x5f12 << 0x10 - uVar2;
              }
              else {
                local_c = 0xa0ee >> uVar2 - 0x10;
              }
            }
            local_c = -0x5f12 << sVar6 | local_c;
          }
          uVar7 = lib_div_u32_u16_rnd_u32(local_c,local_a,local_8,sVar5);
          uVar1 = lib_div_u32_u16_rnd_sat
                            ((short)uVar7,(short)((uint)uVar7 >> 0x10),v_speed_pulse_scale);
          DAT_00cb14 = lib_u16_to_u8_sat(uVar1);
          if ((c_misf_rr_min_spd < DAT_00cb14) && (DAT_00cb14 < c_misf_rr_max_spd)) {
            v_rough_road_thr = lib_map1d_u16_x8(0x9fa8,DAT_00cb14);
            cVar4 = (DAT_00cd4e - DAT_00cd4f) + '\x01';
            do {
              if ((v_misf_ols_ped_flags & 0x20) == 0) {
                v_misf_ols_ped_flags = v_misf_ols_ped_flags | 0x20;
              }
              else {
                uVar2 = (DAT_00cd4f - 1 & 0xf) << 2;
                local_8 = *(ushort *)((int3)&v_vss_period_ring + (uint3)uVar2);
                uVar2 = *(ushort *)((int3)&DAT_00f790 + (uint3)uVar2);
                DAT_00e408 = (&v_vss_period_ring)[(uint3)DAT_00cd4f * 2];
                DAT_00e40a = (&DAT_00f790)[(uint3)DAT_00cd4f * 2];
                DAT_00e40c = local_8;
                DAT_00e40e = uVar2;
                if (uVar2 - DAT_00e40a == (ushort)(local_8 < DAT_00e408) && local_8 == DAT_00e408 ||
                    (uVar2 < DAT_00e40a || uVar2 == DAT_00e40a && local_8 < DAT_00e408)) {
                  uVar7 = lib_sub_sat_u32(DAT_00e408,DAT_00e40a,local_8,uVar2);
                }
                else {
                  uVar7 = lib_sub_sat_u32(local_8,uVar2);
                }
                local_a = (ushort)((uint)uVar7 >> 0x10);
                local_c = (ushort)uVar7;
                if (uVar2 != 0) {
                  sVar5 = 0;
                  if (uVar2 != 0) {
                    sVar5 = LZCOUNT(uVar2);
                  }
                  bVar3 = 0x10 - (char)sVar5;
                  local_8 = uVar2 << sVar5 | local_8 >> (ushort)bVar3;
                  uVar7 = CONCAT22(local_a >> (ushort)bVar3,
                                   local_a << sVar5 | local_c >> (ushort)bVar3);
                }
                local_a = (ushort)((uint)uVar7 >> 0x10);
                local_c = (ushort)uVar7;
                if (local_a != 0) {
                  local_c = 0xffff;
                }
                uVar1 = lib_div_shl16_rnd_sat(local_c,local_8);
                v_rough_road_filt = lib_lerp_u16(v_rough_road_filt,uVar1,c_misf_rr_pt1);
                if (v_rough_road_thr < v_rough_road_filt) {
                  v_misf_rough_road_hits = v_misf_rough_road_hits + '\x01';
                  v_misf_ols_ped_flags = v_misf_ols_ped_flags | 0x10;
                  v_misf_rough_road_tmr = (char)c_misf_rr_hold_10ms;
                  goto LAB_0cb5d6;
                }
              }
              DAT_00cd4f = DAT_00cd4f + 1 & 0xf;
              if ((DAT_00cd4f == DAT_00cd4e) || (cVar4 = cVar4 + -1, cVar4 == '\0'))
              goto LAB_0cb5d6;
            } while( true );
          }
          v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xffdf;
        }
        else {
          v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xffbf;
        }
LAB_0cb5d6:
        DAT_00cd4f = DAT_00cd4e;
      }
    }
    else if ((v_can_rx_flags & 0x800) != 0) {
      v_can_rx_flags = v_can_rx_flags & 0xf7ff;
      if (v_wheel_speed_raw == 0) {
        if ((v_misf_ols_ped_flags & 0x40) == 0) {
          v_misf_ols_ped_flags = v_misf_ols_ped_flags | 0x40;
          v_rough_road_filt = 0;
          v_rough_road_thr = 0;
          DAT_00cb14 = 0;
          DAT_00e416 = 0;
        }
      }
      else {
        v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xffbf;
        uVar1 = lib_muldiv_u16_rnd_sat(v_wheel_speed_raw,v_tyre_dist_scale,0x42b);
        DAT_00cb14 = lib_u16_to_u8_sat(uVar1);
        if ((c_misf_rr_min_spd < DAT_00cb14) && (DAT_00cb14 < c_misf_rr_max_spd)) {
          v_rough_road_thr = lib_map1d_u16_x8(0x9fa8,DAT_00cb14);
          uVar2 = lib_absdiff_u16(v_wheel_speed_raw,DAT_00e416);
          uVar1 = lib_div_shl16_rnd_sat(uVar2 >> 1,v_wheel_speed_raw);
          v_rough_road_filt = lib_lerp_u16(v_rough_road_filt,uVar1,c_misf_rr_pt1);
          if (v_rough_road_thr < v_rough_road_filt) {
            v_misf_rough_road_hits = v_misf_rough_road_hits + '\x01';
            v_misf_ols_ped_flags = v_misf_ols_ped_flags | 0x10;
            v_misf_rough_road_tmr = (char)c_misf_rr_hold_10ms;
          }
        }
        DAT_00e416 = v_wheel_speed_raw;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0cb38c  mov [-r0],r7
0cb38e  mov [-r0],r6
0cb390  sub r0,#0x8
0cb394  jnb 0xfd64.0x4,0x0cb3a4
0cb398  movb RL1,0xcb13
0cb39c  jmpr cc_EQ,0x0cb3a4
0cb39e  addb 0xcb13,0xff1e
0cb3a2  jmpr cc_UC,0x0cb3a6
0cb3a4  LAB_0cb3a4: bclr 0xfd64.0x4
0cb3a6  LAB_0cb3a6: movb RL6,0xcada
0cb3aa  cmpb RL6,0x27d
0cb3ae  jmpa cc_UGT,0x0cb6c4
0cb3b2  jnb 0xfd36.0x7,0x0cb3ba
0cb3b6  jmpa cc_UC,0x0cb624
0cb3ba  LAB_0cb3ba: movb RL7,0xcd4f
0cb3be  cmpb RL7,0xcd4e
0cb3c2  jmpa cc_EQ,0x0cb5e2
0cb3c6  mov r12,#0xf900
0cb3ca  mov r13,#0x15
0cb3ce  mov r14,0xd348
0cb3d2  calls 0x0a4528
0cb3d6  mov 0xe414,r4
0cb3da  jnb 0xfd64.0x6,0x0cb3e4
0cb3de  bclr 0xfd64.0x6
0cb3e0  jmpa cc_UC,0x0cb5d6
0cb3e4  LAB_0cb3e4: movbz r6,0xcd4f
0cb3e8  shl r6,#0x2
0cb3ea  mov r7,[r6+#0xf78e]
0cb3ee  mov r12,[r6+#0xf790]
0cb3f2  mov [r0+#0x4],r7
0cb3f6  mov [r0+#0x6],r12
0cb3fa  cmp r12,#0x0
0cb3fc  jmpr cc_EQ,0x0cb462
0cb3fe  prior r13,r12
0cb400  mov r6,r13
0cb402  movbz r13,RL6
0cb404  shl r12,r13
0cb406  movb RL1,#0x10
0cb40a  subb RL1,RL6
0cb40c  movbz r13,RL1
0cb40e  shr r7,r13
0cb410  or r12,r7
0cb412  mov [r0+#0x4],r12
0cb416  movbz r7,RL1
0cb418  mov r13,#0xa0ee
0cb41c  shr r13,r7
0cb41e  mov [r0+#0x2],r13
0cb422  movbz r6,RL6
0cb424  mov r7,#0xa0ee
0cb428  shl r7,r6
0cb42a  movbz r6,RL1
0cb42c  mov r14,#0xbb00
0cb430  mov r15,#0xa0ee
0cb434  or r6,r6
0cb436  jmpr cc_EQ,0x0cb45c
0cb438  cmp r6,#0x10
0cb43c  jmpr cc_C,0x0cb44c
0cb43e  sub r6,#0x10
0cb442  mov r14,r15
0cb444  shr r14,r6
0cb446  mov r15,0xff1c
0cb44a  jmpr cc_UC,0x0cb45c
0cb44c  LAB_0cb44c: mov r1,r15
0cb44e  shr r14,r6
0cb450  shr r15,r6
0cb452  neg r6
0cb454  add r6,#0x10
0cb458  shl r1,r6
0cb45a  or r14,r1
0cb45c  LAB_0cb45c: or r7,r14
0cb45e  mov [r0],r7
0cb460  jmpr cc_UC,0x0cb470
0cb462  LAB_0cb462: mov r6,#0xbb00
0cb466  mov r7,#0xa0ee
0cb46a  mov [r0],r6
0cb46c  mov [r0+#0x2],r7
0cb470  LAB_0cb470: mov r12,[r0]
0cb472  mov r13,[r0+#0x2]
0cb476  mov r14,[r0+#0x4]
0cb47a  calls 0x0a46ce
0cb47e  mov r12,r4
0cb480  mov r13,r5
0cb482  mov r14,0xd348
0cb486  calls 0x0a4528
0cb48a  mov r12,r4
0cb48c  calls 0x0a4c94
0cb490  movb 0xcb14,RL4
0cb494  cmpb RL4,0x456
0cb498  jmpa cc_ULE,0x0cb5d4
0cb49c  cmpb RL4,0x444
0cb4a0  jmpa cc_NC,0x0cb5d4
0cb4a4  mov r12,#0x9fa8
0cb4a8  movbz r13,RL4
0cb4aa  calls 0x0a35ae
0cb4ae  mov 0xe412,r4
0cb4b2  movb RL7,0xcd4e
0cb4b6  subb RL7,0xcd4f
0cb4ba  addb RL7,#0x1
0cb4bc  LAB_0cb4bc: jb 0xfd64.0x5,0x0cb4c4
0cb4c0  jmpa cc_UC,0x0cb5b6
0cb4c4  LAB_0cb4c4: movbz r6,0xcd4f
0cb4c8  sub r6,#0x1
0cb4ca  and r6,#0xf
0cb4ce  shl r6,#0x2
0cb4d0  mov r12,[r6+#0xf78e]
0cb4d4  mov r13,[r6+#0xf790]
0cb4d8  mov 0xe40c,r12
0cb4dc  mov 0xe40e,r13
0cb4e0  mov [r0+#0x4],r12
0cb4e4  mov [r0+#0x6],r13
0cb4e8  movbz r6,0xcd4f
0cb4ec  shl r6,#0x2
0cb4ee  mov r14,[r6+#0xf78e]
0cb4f2  mov r15,[r6+#0xf790]
0cb4f6  mov 0xe408,r14
0cb4fa  mov 0xe40a,r15
0cb4fe  sub r12,0xe408
0cb502  subc r13,0xe40a
0cb506  jmpr cc_ULE,0x0cb51c
0cb508  mov r12,0xe40c
0cb50c  mov r13,0xe40e
0cb510  calls 0x0a4ec8
0cb514  mov [r0],r4
0cb516  mov [r0+#0x2],r5
0cb51a  jmpr cc_UC,0x0cb536
0cb51c  LAB_0cb51c: mov r12,0xe408
0cb520  mov r13,0xe40a
0cb524  mov r14,0xe40c
0cb528  mov r15,0xe40e
0cb52c  calls 0x0a4ec8
0cb530  mov [r0],r4
0cb532  mov [r0+#0x2],r5
0cb536  LAB_0cb536: mov r6,[r0+#0x6]
0cb53a  jmpr cc_EQ,0x0cb57a
0cb53c  prior r12,r6
0cb53e  mov r6,r12
0cb540  mov r12,[r0+#0x6]
0cb544  movbz r13,RL6
0cb546  shl r12,r13
0cb548  mov r13,[r0+#0x4]
0cb54c  movb RL1,#0x10
0cb550  subb RL1,RL6
0cb552  movbz r14,RL1
0cb554  shr r13,r14
0cb556  or r12,r13
0cb558  mov [r0+#0x4],r12
0cb55c  mov r13,[r0+#0x2]
0cb560  movbz r6,RL6
0cb562  shl r13,r6
0cb564  mov r6,[r0]
0cb566  movbz r14,RL1
0cb568  shr r6,r14
0cb56a  or r13,r6
0cb56c  mov [r0],r13
0cb56e  mov r6,[r0+#0x2]
0cb572  movbz r14,RL1
0cb574  shr r6,r14
0cb576  mov [r0+#0x2],r6
0cb57a  LAB_0cb57a: mov r6,[r0+#0x2]
0cb57e  jmpr cc_EQ,0x0cb584
0cb580  mov [r0],0xff1e
0cb584  LAB_0cb584: mov r12,[r0]
0cb586  mov r13,[r0+#0x4]
0cb58a  calls 0x0a4504
0cb58e  mov r13,r4
0cb590  mov r12,0xe410
0cb594  mov r14,0x8b2
0cb598  calls 0x0a438a
0cb59c  mov 0xe410,r4
0cb5a0  cmp r4,0xe412
0cb5a4  jmpr cc_ULE,0x0cb5b8
0cb5a6  subb 0xcb12,0xff1e
0cb5aa  bset 0xfd64.0x4
0cb5ac  movb RL6,0x159
0cb5b0  movb 0xcb13,RL6
0cb5b4  jmpr cc_UC,0x0cb5d6
0cb5b6  LAB_0cb5b6: bset 0xfd64.0x5
0cb5b8  LAB_0cb5b8: movb RL6,0xcd4f
0cb5bc  addb RL6,#0x1
0cb5be  andb RL6,#0xf
0cb5c2  movb 0xcd4f,RL6
0cb5c6  cmpb RL6,0xcd4e
0cb5ca  jmpr cc_EQ,0x0cb5d6
0cb5cc  subb RL7,#0x1
0cb5ce  jmpa cc_NE,0x0cb4bc
0cb5d2  jmpr cc_UC,0x0cb5d6
0cb5d4  LAB_0cb5d4: bclr 0xfd64.0x5
0cb5d6  LAB_0cb5d6: movb RL6,0xcd4e
0cb5da  movb 0xcd4f,RL6
0cb5de  jmpa cc_UC,0x0cb6c4
0cb5e2  LAB_0cb5e2: jb 0xfd64.0x6,0x0cb6c4
0cb5e6  add 0xe414,0xff1e
0cb5ea  mov r6,0xe414
0cb5ee  jmpa cc_NE,0x0cb6c4
0cb5f2  bset 0xfd64.0x6
0cb5f4  mov 0xe410,0xff1c
0cb5f8  mov 0xe412,0xff1c
0cb5fc  movb 0xcb14,0xff1c
0cb600  bclr 0xfd64.0x5
0cb602  movb RL6,#0x0
0cb604  LAB_0cb604: mov r7,#0xffff
0cb608  mov r12,#0xffff
0cb60c  movbz r13,RL6
0cb60e  shl r13,#0x2
0cb610  mov [r13+#0xf78e],r7
0cb614  mov [r13+#0xf790],r12
0cb618  addb RL6,#0x1
0cb61a  cmpb RL6,#0x10
0cb61e  jmpr cc_C,0x0cb604
0cb620  jmpa cc_UC,0x0cb6c4
0cb624  LAB_0cb624: jnb 0xfd38.0xb,0x0cb6c4
0cb628  bclr 0xfd38.0xb
0cb62a  mov r6,0xd160
0cb62e  jmpa cc_EQ,0x0cb6ae
0cb632  bclr 0xfd64.0x6
0cb634  mov r12,r6
0cb636  movbz r13,0xc8b4
0cb63a  mov r14,#0x42b
0cb63e  calls 0x0a461a
0cb642  mov r12,r4
0cb644  calls 0x0a4c94
0cb648  movb 0xcb14,RL4
0cb64c  cmpb RL4,0x456
0cb650  jmpr cc_ULE,0x0cb6a4
0cb652  cmpb RL4,0x444
0cb656  jmpr cc_NC,0x0cb6a4
0cb658  mov r12,#0x9fa8
0cb65c  movbz r13,RL4
0cb65e  calls 0x0a35ae
0cb662  mov 0xe412,r4
0cb666  mov r12,0xd160
0cb66a  mov r13,0xe416
0cb66e  calls 0x0a4ea8
0cb672  mov r12,r4
0cb674  shr r12,#0x1
0cb676  mov r13,0xd160
0cb67a  calls 0x0a4504
0cb67e  mov r13,r4
0cb680  mov r12,0xe410
0cb684  mov r14,0x8b2
0cb688  calls 0x0a438a
0cb68c  mov 0xe410,r4
0cb690  cmp r4,0xe412
0cb694  jmpr cc_ULE,0x0cb6a4
0cb696  subb 0xcb12,0xff1e
0cb69a  bset 0xfd64.0x4
0cb69c  movb RL6,0x159
0cb6a0  movb 0xcb13,RL6
0cb6a4  LAB_0cb6a4: mov r6,0xd160
0cb6a8  mov 0xe416,r6
0cb6ac  jmpr cc_UC,0x0cb6c4
0cb6ae  LAB_0cb6ae: jb 0xfd64.0x6,0x0cb6c4
0cb6b2  bset 0xfd64.0x6
0cb6b4  mov 0xe410,0xff1c
0cb6b8  mov 0xe412,0xff1c
0cb6bc  movb 0xcb14,0xff1c
0cb6c0  mov 0xe416,0xff1c
0cb6c4  LAB_0cb6c4: add r0,#0x8
0cb6c8  mov r6,[r0+]
0cb6ca  mov r7,[r0+]
0cb6cc  rets
*/
