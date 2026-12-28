// cru_command_apply @ 0b440e  (422 bytes)

/* applies cmd 0xC7BD via table 0x90D3E: 3/4 tap +/- (0xC7DE * 0x708AA, max delta 0x70894 from v), 6
   accel (target=vset_max, FD3E.10), 7 set (target=v + optional 0x90D0E if 0x704E6!=0), 8 decel
   (target=vset_min, FD3E.11, or off if c_cru_config.5) */

void cru_command_apply(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  
  switch(v_cru_cmd) {
  case 3:
  case 4:
    if (((v_cru_tap_count != '\0') && (v_cru_state != '\x06')) && (v_cru_state != '\x04')) {
      if (v_cru_tap_count < '\x01') {
        v_cru_state = '\x03';
        uVar2 = lib_mul_sat_u16(c_cru_tap_step,-v_cru_tap_count);
        uVar3 = lib_sub_sat_u16(v_cru_vtarget,uVar2);
        uVar4 = lib_absdiff_u16(v_veh_speed_f,uVar3);
        if (c_cru_tap_delta_max < uVar4) {
          uVar3 = v_cru_vtarget;
        }
        v_cru_vtarget = uVar3;
        if (v_cru_vtarget < c_cru_vset_min) {
          v_cru_vtarget = c_cru_vset_min;
        }
      }
      else {
        v_cru_state = '\x02';
        uVar2 = lib_mul_sat_u16(c_cru_tap_step,v_cru_tap_count);
        uVar3 = lib_add_sat_u16(v_cru_vtarget,uVar2);
        uVar4 = lib_sub_sat_u16(uVar3,v_veh_speed_f);
        if (c_cru_tap_delta_max < uVar4) {
          uVar3 = v_cru_vtarget;
        }
        v_cru_vtarget = uVar3;
        if (v_cru_vset_max < v_cru_vtarget) {
          v_cru_vtarget = v_cru_vset_max;
        }
      }
    }
    v_cru_tap_count = '\0';
    break;
  case 6:
    v_cru_vtarget = v_cru_vset_max;
    v_cru_flags2 = v_cru_flags2 | 0x400;
    v_cru_state = '\x05';
    break;
  case 7:
    if (v_cru_vset_max < v_veh_speed_f) {
      v_cru_vref = v_cru_vset_max;
    }
    else if (v_veh_speed_f < c_cru_vset_min) {
      v_cru_vref = c_cru_vset_min;
    }
    else {
      v_cru_vref = v_veh_speed_f;
    }
    if (c_cru_set_offset_en == '\0') {
      v_cru_vtarget = v_cru_vref;
    }
    else {
      sVar1 = lib_map1d_u16_x16(0x8d0e,v_veh_accel + -0x8000);
      v_cru_vtarget = lib_add_u16_s16_sat_u16(v_cru_vref,sVar1 + -0x8000);
      if (v_cru_vtarget < c_cru_vset_min) {
        v_cru_vtarget = c_cru_vset_min;
      }
      else if (v_cru_vset_max < v_cru_vtarget) {
        v_cru_vtarget = v_cru_vset_max;
      }
    }
    v_cru_state = '\x04';
    break;
  case 8:
    if (c_cru_vset_min < v_cru_vref) {
      v_cru_vtarget = c_cru_vset_min;
      v_cru_flags2 = v_cru_flags2 | 0x800;
      v_cru_state = '\a';
    }
    else if ((c_cru_config & 0x20) != 0) {
      v_cru_state = '\0';
      v_cru_flags = v_cru_flags & 0xbfff;
      v_cru_tap_count = '\0';
      v_cru_vref = 0;
    }
  }
  return;
}


/* ---- disassembly ----
0b440e  mov [-r0],r8
0b4410  movb RL1,0xc7bd
0b4414  subb RL1,#0x3
0b4416  cmpb RL1,#0x5
0b4418  jmpa cc_UGT,0x0b45b0
0b441c  movbz r12,RL1
0b441e  shl r12,#0x1
0b4420  add r12,#0x8d3e
0b4424  mov r12,[r12]
0b4426  switchD: jmpi cc_UC,[r12]
0b4428  caseD_7: mov r8,0xd1ac
0b442c  cmp r8,0xd1aa
0b4430  jmpr cc_ULE,0x0b443c
0b4432  mov r12,0xd1aa
0b4436  mov 0xd19a,r12
0b443a  jmpr cc_UC,0x0b4458
0b443c  LAB_0b443c: mov r8,0xd1ac
0b4440  cmp r8,0x8b0
0b4444  jmpr cc_NC,0x0b4450
0b4446  mov r12,0x8b0
0b444a  mov 0xd19a,r12
0b444e  jmpr cc_UC,0x0b4458
0b4450  LAB_0b4450: mov r8,0xd1ac
0b4454  mov 0xd19a,r8
0b4458  LAB_0b4458: movb RL1,0x4e6
0b445c  jmpa cc_EQ,0x0b45a2
0b4460  mov r12,#0x8d0e
0b4464  mov r13,0xd180
0b4468  add r13,#0x8000
0b446c  calls 0x0a363a
0b4470  mov r13,r4
0b4472  sub r13,#0x8000
0b4476  mov r12,0xd19a
0b447a  calls 0x0a42f4
0b447e  mov 0xd19c,r4
0b4482  cmp r4,0x8b0
0b4486  jmpr cc_NC,0x0b4494
0b4488  mov r8,0x8b0
0b448c  mov 0xd19c,r8
0b4490  jmpa cc_UC,0x0b45aa
0b4494  LAB_0b4494: mov r8,0xd19c
0b4498  cmp r8,0xd1aa
0b449c  jmpa cc_ULE,0x0b45aa
0b44a0  mov r12,0xd1aa
0b44a4  mov 0xd19c,r12
0b44a8  jmpa cc_UC,0x0b45aa
0b44ac  caseD_3: movb RL1,0xc7de
0b44b0  jmpa cc_EQ,0x0b4556
0b44b4  movb RL2,0xc7d8
0b44b8  cmpb RL2,#0x6
0b44ba  jmpa cc_EQ,0x0b4556
0b44be  cmpb RL2,#0x4
0b44c0  jmpa cc_EQ,0x0b4556
0b44c4  cmpb RL1,#0x0
0b44c6  jmpr cc_SLE,0x0b4504
0b44c8  movb RL3,#0x2
0b44ca  movb 0xc7d8,RL3
0b44ce  mov r12,0x8aa
0b44d2  movbz r13,RL1
0b44d4  calls 0x0a4bfa
0b44d8  mov r13,r4
0b44da  mov r12,0xd19c
0b44de  calls 0x0a42e6
0b44e2  mov r8,r4
0b44e4  mov r12,r8
0b44e6  mov r13,0xd1ac
0b44ea  calls 0x0a4eb2
0b44ee  cmp r4,0x894
0b44f2  jmpr cc_UGT,0x0b44f8
0b44f4  mov 0xd19c,r8
0b44f8  LAB_0b44f8: mov r8,0xd19c
0b44fc  cmp r8,0xd1aa
0b4500  jmpr cc_ULE,0x0b4556
0b4502  jmpr cc_UC,0x0b454e
0b4504  LAB_0b4504: movb RL1,#0x3
0b4506  movb 0xc7d8,RL1
0b450a  mov r12,0x8aa
0b450e  movb RL2,0xc7de
0b4512  negb RL2
0b4514  movbz r13,RL2
0b4516  calls 0x0a4bfa
0b451a  mov r13,r4
0b451c  mov r12,0xd19c
0b4520  calls 0x0a4eb2
0b4524  mov r8,r4
0b4526  mov r12,0xd1ac
0b452a  mov r13,r8
0b452c  calls 0x0a4ea8
0b4530  cmp r4,0x894
0b4534  jmpr cc_UGT,0x0b453a
0b4536  mov 0xd19c,r8
0b453a  LAB_0b453a: mov r8,0xd19c
0b453e  cmp r8,0x8b0
0b4542  jmpr cc_NC,0x0b4556
0b4544  mov r12,0x8b0
0b4548  mov 0xd19c,r12
0b454c  jmpr cc_UC,0x0b4556
0b454e  LAB_0b454e: mov r8,0xd1aa
0b4552  mov 0xd19c,r8
0b4556  LAB_0b4556: movb 0xc7de,0xff1c
0b455a  jmpr cc_UC,0x0b45b0
0b455c  caseD_8: mov r8,0xd19a
0b4560  cmp r8,0x8b0
0b4564  jmpr cc_ULE,0x0b4578
0b4566  mov r12,0x8b0
0b456a  mov 0xd19c,r12
0b456e  bset 0xfd3e.0xb
0b4570  movb RL1,#0x7
0b4572  movb 0xc7d8,RL1
0b4576  jmpr cc_UC,0x0b45b0
0b4578  LAB_0b4578: mov r8,0x530
0b457c  jnb r8.0x5,0x0b45b0
0b4580  movb 0xc7d8,0xff1c
0b4584  bclr 0xfd3c.0xe
0b4586  movb 0xc7de,0xff1c
0b458a  mov 0xd19a,0xff1c
0b458e  jmpr cc_UC,0x0b45b0
0b4590  caseD_6: mov r8,0xd1aa
0b4594  mov 0xd19c,r8
0b4598  bset 0xfd3e.0xa
0b459a  movb RL1,#0x5
0b459c  movb 0xc7d8,RL1
0b45a0  jmpr cc_UC,0x0b45b0
0b45a2  LAB_0b45a2: mov r8,0xd19a
0b45a6  mov 0xd19c,r8
0b45aa  LAB_0b45aa: movb RL1,#0x4
0b45ac  movb 0xc7d8,RL1
0b45b0  caseD_5: mov r8,[r0+]
0b45b2  rets
*/
