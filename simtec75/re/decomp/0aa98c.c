// cam_target_calc @ 0aa98c  (382 bytes)

/* computes alt-runner (FD7C.3=1) targets 0xD538/0xD66C from 8 maps (7586D/754E5/7579D/75415 in,
   757AD/75425/7578D/75405 ex) blended by D50F/D643 + offsets D51E/D652; calls 0aa950 when disabled
    */

void cam_target_calc(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  if (((((DAT_00fd7c & 8) == 0) || ((v_cam_flags & 0x10) != 0)) || (v_cam_mode_sel != '\0')) ||
     (((v_cam_ctrl_state != 4 || ((v_idle_cl_flags & 0x80) == 0)) && (v_cam_ctrl_state != 2)))) {
    cam_tgt_default();
  }
  else {
    lib_axis_set_a_u16(0x66c,0x1d,v_rpm);
    lib_axis_set_b_u16(0x68e,0x1d,v_cam_load);
    if (v_cam_in_struct == '\0') {
      if (DAT_00d529 == '\0') {
        v_cam_in_tgt_alt = DAT_00d528;
      }
      else {
        if ((v_cam_flags & 0x1000) == 0) {
          uVar1 = lib_split2d_u8(0x186d,0x1d);
          uVar2 = lib_split2d_u8(0x14e5,0x1d);
          uVar1 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_in_blend_pl);
        }
        else {
          uVar1 = lib_split1d_u8(0x179d,0x1d);
          uVar2 = lib_split1d_u8(0x1415,0x1d);
          uVar1 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_in_blend_pl);
        }
        uVar3 = lib_add_u16_s16_sat_u16(uVar1,v_cam_in_tgt_ofs);
        if (uVar3 < 0x100) {
          v_cam_in_tgt_alt = (undefined1)uVar3;
        }
        else {
          v_cam_in_tgt_alt = 0xff;
        }
      }
    }
    if (v_cam_ex_struct == '\0') {
      if (DAT_00d65d == '\0') {
        v_cam_ex_tgt_alt = DAT_00d65c;
      }
      else {
        if ((v_cam_flags & 0x1000) == 0) {
          uVar1 = lib_split2d_u8(0x17ad,0x1d);
          uVar2 = lib_split2d_u8(0x1425,0x1d);
          uVar1 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_ex_blend_pl);
        }
        else {
          uVar1 = lib_split1d_u8(0x178d,0x1d);
          uVar2 = lib_split1d_u8(0x1405,0x1d);
          uVar1 = lib_blend_u8_q5(uVar2,uVar1,(short)v_cam_ex_blend_pl);
        }
        uVar3 = lib_sub_u16_s16_sat_u16(uVar1,v_cam_ex_tgt_ofs);
        if (uVar3 < 0x100) {
          v_cam_ex_tgt_alt = (undefined1)uVar3;
        }
        else {
          v_cam_ex_tgt_alt = 0xff;
        }
      }
    }
  }
  return;
}


/* ---- disassembly ----
0aa98c  mov [-r0],r8
0aa98e  jb 0xfd7c.0x3,0x0aa996
0aa992  jmpa cc_UC,0x0aab02
0aa996  LAB_0aa996: jnb 0xfd50.0x4,0x0aa99e
0aa99a  jmpa cc_UC,0x0aab02
0aa99e  LAB_0aa99e: movb RL1,0xc969
0aa9a2  jmpa cc_NE,0x0aab02
0aa9a6  mov r12,0xd3ea
0aa9aa  cmp r12,#0x4
0aa9ac  jmpr cc_NE,0x0aa9b2
0aa9ae  jb 0xfd4e.0x7,0x0aa9bc
0aa9b2  LAB_0aa9b2: mov r8,0xd3ea
0aa9b6  cmp r8,#0x2
0aa9b8  jmpa cc_NE,0x0aab02
0aa9bc  LAB_0aa9bc: mov r12,#0x66c
0aa9c0  mov r13,#0x1d
0aa9c4  mov r14,0xe15a
0aa9c8  calls 0x0a30b6
0aa9cc  mov r12,#0x68e
0aa9d0  mov r13,#0x1d
0aa9d4  mov r14,0xd402
0aa9d8  calls 0x0a310a
0aa9dc  movb RL1,0xd40c
0aa9e0  jmpa cc_NE,0x0aaa6e
0aa9e4  movb RL2,0xd529
0aa9e8  jmpr cc_NE,0x0aa9f6
0aa9ea  movb RL3,0xd528
0aa9ee  movb 0xd538,RL3
0aa9f2  jmpa cc_UC,0x0aaa6e
0aa9f6  LAB_0aa9f6: jb 0xfd50.0xc,0x0aaa26
0aa9fa  mov r12,#0x186d
0aa9fe  mov r13,#0x1d
0aaa02  calls 0x0a31d8
0aaa06  movbz r12,RL4
0aaa08  mov [-r0],r12
0aaa0a  mov r12,#0x14e5
0aaa0e  mov r13,#0x1d
0aaa12  calls 0x0a31d8
0aaa16  movbz r12,RL4
0aaa18  movbs r14,0xd50f
0aaa1c  mov r13,[r0+]
0aaa1e  calls 0x0a4bba
0aaa22  movbz r8,RL4
0aaa24  jmpr cc_UC,0x0aaa50
0aaa26  LAB_0aaa26: mov r12,#0x179d
0aaa2a  mov r13,#0x1d
0aaa2e  calls 0x0a3168
0aaa32  movbz r12,RL4
0aaa34  mov [-r0],r12
0aaa36  mov r12,#0x1415
0aaa3a  mov r13,#0x1d
0aaa3e  calls 0x0a3168
0aaa42  movbz r12,RL4
0aaa44  movbs r14,0xd50f
0aaa48  mov r13,[r0+]
0aaa4a  calls 0x0a4bba
0aaa4e  movbz r8,RL4
0aaa50  LAB_0aaa50: mov r12,r8
0aaa52  mov r13,0xd51e
0aaa56  calls 0x0a42f4
0aaa5a  mov r8,r4
0aaa5c  cmp r8,#0xff
0aaa60  jmpr cc_ULE,0x0aaa68
0aaa62  movb 0xd538,0xff1e
0aaa66  jmpr cc_UC,0x0aaa6e
0aaa68  LAB_0aaa68: mov r1,r8
0aaa6a  movb 0xd538,RL1
0aaa6e  LAB_0aaa6e: movb RL1,0xd540
0aaa72  jmpa cc_NE,0x0aab06
0aaa76  movb RL2,0xd65d
0aaa7a  jmpr cc_NE,0x0aaa88
0aaa7c  movb RL3,0xd65c
0aaa80  movb 0xd66c,RL3
0aaa84  jmpa cc_UC,0x0aab06
0aaa88  LAB_0aaa88: jb 0xfd50.0xc,0x0aaab8
0aaa8c  mov r12,#0x17ad
0aaa90  mov r13,#0x1d
0aaa94  calls 0x0a31d8
0aaa98  movbz r12,RL4
0aaa9a  mov [-r0],r12
0aaa9c  mov r12,#0x1425
0aaaa0  mov r13,#0x1d
0aaaa4  calls 0x0a31d8
0aaaa8  movbz r12,RL4
0aaaaa  movbs r14,0xd643
0aaaae  mov r13,[r0+]
0aaab0  calls 0x0a4bba
0aaab4  movbz r8,RL4
0aaab6  jmpr cc_UC,0x0aaae2
0aaab8  LAB_0aaab8: mov r12,#0x178d
0aaabc  mov r13,#0x1d
0aaac0  calls 0x0a3168
0aaac4  movbz r12,RL4
0aaac6  mov [-r0],r12
0aaac8  mov r12,#0x1405
0aaacc  mov r13,#0x1d
0aaad0  calls 0x0a3168
0aaad4  movbz r12,RL4
0aaad6  movbs r14,0xd643
0aaada  mov r13,[r0+]
0aaadc  calls 0x0a4bba
0aaae0  movbz r8,RL4
0aaae2  LAB_0aaae2: mov r12,r8
0aaae4  mov r13,0xd652
0aaae8  calls 0x0a4eda
0aaaec  mov r8,r4
0aaaee  cmp r8,#0xff
0aaaf2  jmpr cc_ULE,0x0aaafa
0aaaf4  movb 0xd66c,0xff1e
0aaaf8  jmpr cc_UC,0x0aab06
0aaafa  LAB_0aaafa: mov r1,r8
0aaafc  movb 0xd66c,RL1
0aab00  jmpr cc_UC,0x0aab06
0aab02  LAB_0aab02: calls 0x0aa950
0aab06  LAB_0aab06: mov r8,[r0+]
0aab08  rets
*/
