// lam_tgt_fl_protect_calc @ 0bff26  (204 bytes)

/* 20ms (from 0d3c3a): computes full-load lambda 0xD016 (0xFAA54/6C: 0.85..0.82) & cat-protection
   lambda 0xD018 (0x72E8/0x72F4) -> min 0xD01A (1229 if off) */

void lam_tgt_fl_protect_calc(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  
  uVar3 = v_eng_state_flags;
  if ((uVar3 & 0x8000) != 0) {
    uVar3 = v_eng_state_flags;
    if ((uVar3 & 0x4000) == 0) {
      v_lam_tgt_enrich = c_lam_tgt_enrich_off;
    }
    else {
      uVar5 = v_lam_tgt_fl;
      uVar1 = v_lam_tgt_cat_prot;
      uVar5 = lib_min_u16(uVar5,uVar1);
      v_lam_tgt_enrich = uVar5;
    }
    uVar3 = v_eng_wot_io_flags;
    if ((uVar3 & 0x10) == 0) {
      v_lam_tgt_fl = 0x3ff;
    }
    else {
      uVar3 = v_vid_o2_flags;
      if ((uVar3 & 0x40) == 0) {
        uVar4 = v_rpm_u8;
        lib_axis_set_a_u8(0x5db,0x3d,uVar4);
        uVar5 = lib_split1d_u16(0x2a54,0x3e);
        v_lam_tgt_fl = uVar5;
      }
      else {
        uVar4 = v_rpm_u8;
        lib_axis_set_a_u8(0x5e8,0x3d,uVar4);
        uVar5 = lib_split1d_u16(0x2a6c,0x3e);
        v_lam_tgt_fl = uVar5;
      }
    }
    uVar3 = v_eng_wot_io_flags;
    if ((uVar3 & 0x20) == 0) {
      v_lam_tgt_cat_prot = 0x3ff;
    }
    else {
      uVar5 = v_air_charge;
      uVar4 = v_rpm_u8;
      uVar5 = lib_map2d_u16_x16y8(0x72e8,uVar5,uVar4);
      uVar4 = v_tq_gear_act;
      uVar2 = v_rpm_u8;
      uVar4 = lib_map2d_u8_x8y8(0x72f4,uVar4,uVar2);
      uVar5 = lib_muldiv_u16_rnd_sat(uVar4,uVar5,100);
      uVar5 = lib_sub_sat_u16(0x3ff,uVar5);
      v_lam_tgt_cat_prot = uVar5;
    }
  }
  return;
}


/* ---- disassembly ----
0bff26  mov [-r0],r9
0bff28  mov [-r0],r6
0bff2a  jnb 0xfd30.0xf,0x0bffec
0bff2e  jnb 0xfd30.0xe,0x0bff44
0bff32  mov r12,0xd016
0bff36  mov r13,0xd018
0bff3a  calls 0x0989c6
0bff3e  mov 0xd01a,r4
0bff42  jmpr cc_UC,0x0bff4c
0bff44  LAB_0bff44: mov r4,0x1b32
0bff48  mov 0xd01a,r4
0bff4c  LAB_0bff4c: jnb 0xfd32.0x4,0x0bff98
0bff50  jnb 0xfd88.0x6,0x0bff76
0bff54  mov r12,#0x5e8
0bff58  mov r13,#0x3d
0bff5c  movbz r14,0xe2c0
0bff60  calls 0x0973ea
0bff64  mov r12,#0x2a6c
0bff68  mov r13,#0x3e
0bff6c  calls 0x0975b4
0bff70  mov 0xd016,r4
0bff74  jmpr cc_UC,0x0bffa0
0bff76  LAB_0bff76: mov r12,#0x5db
0bff7a  mov r13,#0x3d
0bff7e  movbz r14,0xe2c0
0bff82  calls 0x0973ea
0bff86  mov r12,#0x2a54
0bff8a  mov r13,#0x3e
0bff8e  calls 0x0975b4
0bff92  mov 0xd016,r4
0bff96  jmpr cc_UC,0x0bffa0
0bff98  LAB_0bff98: mov r4,#0x3ff
0bff9c  mov 0xd016,r4
0bffa0  LAB_0bffa0: jb 0xfd32.0x5,0x0bffae
0bffa4  mov r4,#0x3ff
0bffa8  mov 0xd018,r4
0bffac  jmpr cc_UC,0x0bffec
0bffae  LAB_0bffae: mov r12,#0x72e8
0bffb2  mov r13,0xd046
0bffb6  movbz r14,0xe2c0
0bffba  calls 0x097c9a
0bffbe  mov r9,r4
0bffc0  mov r12,#0x72f4
0bffc4  movbz r13,0xe013
0bffc8  movbz r14,0xe2c0
0bffcc  calls 0x0978a6
0bffd0  movb RL6,RL4
0bffd2  movbz r12,RL6
0bffd4  mov r13,r9
0bffd6  mov r14,#0x64
0bffda  calls 0x098794
0bffde  mov r13,r4
0bffe0  mov r12,#0x3ff
0bffe4  calls 0x09909e
0bffe8  mov 0xd018,r4
0bffec  LAB_0bffec: mov r6,[r0+]
0bffee  mov r9,[r0+]
0bfff0  rets
*/
