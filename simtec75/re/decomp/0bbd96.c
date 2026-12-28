// idle_load_timers @ 0bbd96  (304 bytes)

/* Every 10 ms (task 0x80). FD4C.10 = a sensor fault is present: idle learning stops (0bb568), the
   only part that matters here. FD4C.11 = automatic in some gears, also stops learning (dormant
   here). FD4C.12 = 8 s after dropping to idle, a status bit for CAN 0x301 only (via 0b015c,
   FD2E.0). FD4C.14 is set and read by nothing */

void idle_load_timers(void)

{
  ushort uVar1;
  ushort uVar2;
  
  if (((((((((DAT_00fda0 & 0x400) == 0) && ((DAT_00fda0 & 0x800) == 0)) &&
          ((DAT_00fda0 & 0x1000) == 0)) &&
         ((((DAT_00fda0 & 0x2000) == 0 && ((DAT_00fda0 & 0x4000) == 0)) &&
          (((DAT_00fda0 & 0x8000) == 0 && (((DAT_00fda2 & 1) == 0 && ((DAT_00fda2 & 2) == 0))))))))
        && ((DAT_00fda4 & 4) == 0)) &&
       ((((v_flt_present_bits & 0x80) == 0 && ((v_air_flags & 0x10) == 0)) &&
        ((v_air_sens_flags & 0x400) == 0)))) &&
      ((((v_flt_present_bits & 0x40) == 0 && ((DAT_00fda0 & 8) == 0)) &&
       (((DAT_00fda4 & 0x200) == 0 &&
        (((DAT_00fda4 & 0x800) == 0 && ((v_misf_map_flags & 0x20) == 0)))))))) &&
     ((DAT_00fdac & 0x10) == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  uVar2 = ((PSW & 0x40) >> 6) << 10;
  uVar1 = v_cyl_cut_flags & 0xfbff | uVar2;
  if ((v_eng_flags & 4) == 0) {
    v_idle_load_tmr_b = 0;
    v_idle_load_tmr_a = 0;
    v_idle_load_tmr_c = 0;
    v_cyl_cut_flags = uVar1;
  }
  else {
    if ((v_cyl_cut_flags & 0x8000) == 0) {
      uVar1 = v_cyl_cut_flags & 0xdbff | uVar2 | ((v_cyl_cut_flags & 0x2000) >> 0xd ^ 1) << 0xd;
      if ((bool)((byte)((v_cyl_cut_flags & 0x2000) >> 0xd) ^ 1)) {
        v_idle_load_tmr_c = c_idle_load_tmr_c;
      }
      else {
        v_idle_load_tmr_a = c_idle_load_tmr_a;
      }
    }
    v_cyl_cut_flags = uVar1;
    if (v_idle_load_tmr_c == 0) {
      if (((((DAT_00fd30 & 4) == 0) && ((v_idle_cl_flags & 2) != 0)) && ((DAT_00fd30 & 0x100) == 0))
         || ((((DAT_00fd30 & 0x100) == 0 && ((v_idle_cl_flags & 1) != 0)) && ((DAT_00fd30 & 4) == 0)
             ))) {
        v_idle_load_tmr_a = c_idle_load_tmr_a;
      }
      if (v_idle_load_tmr_a == 0) {
        if (v_idle_load_tmr_b != 0) {
          v_idle_load_tmr_b = v_idle_load_tmr_b + -1;
        }
      }
      else {
        v_idle_load_tmr_a = v_idle_load_tmr_a + -1;
        if (v_idle_load_tmr_a == 0) {
          v_idle_load_tmr_b = c_idle_load_tmr_b;
        }
      }
    }
    else {
      v_idle_load_tmr_c = v_idle_load_tmr_c + -1;
    }
  }
  uVar1 = ((v_eng_flags & 4) >> 2) << 0xf;
  if (v_idle_load_tmr_c == 0) {
    uVar1 = v_cyl_cut_flags & 0x3fff | uVar1;
    if ((v_idle_load_tmr_b == 0) && (v_idle_load_tmr_a == 0)) {
      v_cyl_cut_flags = uVar1 | 0x1000;
      goto LAB_0bbe90;
    }
  }
  else {
    uVar1 = v_cyl_cut_flags & 0x7fff | uVar1 | 0x4000;
  }
  v_cyl_cut_flags = uVar1 & 0xefff;
LAB_0bbe90:
  if (((v_trans_mode == '\x02') && (v_can_tcu_gear != '\t')) &&
     ((v_can_tcu_gear == '\t' ||
      ((((DAT_00fd30 & 4) != 0 || (v_idle_load_tmr_a != 0)) || ((DAT_00fd30 & 0x100) != 0)))))) {
    v_cyl_cut_flags = v_cyl_cut_flags | 0x800;
  }
  else {
    v_cyl_cut_flags = v_cyl_cut_flags & 0xf7ff;
  }
  v_idle_cl_flags =
       v_idle_cl_flags & 0xfffc | (DAT_00fd30 & 0x100) >> 8 | ((DAT_00fd30 & 4) >> 2) << 1;
  return;
}


/* ---- disassembly ----
0bbd96  jb 0xfda0.0xa,0x0bbde0
0bbd9a  jb 0xfda0.0xb,0x0bbde0
0bbd9e  jb 0xfda0.0xc,0x0bbde0
0bbda2  jb 0xfda0.0xd,0x0bbde0
0bbda6  jb 0xfda0.0xe,0x0bbde0
0bbdaa  jb 0xfda0.0xf,0x0bbde0
0bbdae  jb 0xfda2.0x0,0x0bbde0
0bbdb2  jb 0xfda2.0x1,0x0bbde0
0bbdb6  jb 0xfda4.0x2,0x0bbde0
0bbdba  jb 0xfd9e.0x7,0x0bbde0
0bbdbe  jb 0xfd54.0x4,0x0bbde0
0bbdc2  jb 0xfd56.0xa,0x0bbde0
0bbdc6  jb 0xfd9e.0x6,0x0bbde0
0bbdca  jb 0xfda0.0x3,0x0bbde0
0bbdce  jb 0xfda4.0x9,0x0bbde0
0bbdd2  jb 0xfda4.0xb,0x0bbde0
0bbdd6  jb 0xfd58.0x5,0x0bbde0
0bbdda  jb 0xfdac.0x4,0x0bbde0
0bbdde  jmpr cc_UC,0x0bbde4
0bbde0  LAB_0bbde0: bset 0xff10.0x6
0bbde2  jmpr cc_UC,0x0bbde6
0bbde4  LAB_0bbde4: bclr 0xff10.0x6
0bbde6  LAB_0bbde6: bmov 0xfd4c.0xa,0xff10.0x6
0bbdea  jnb 0xfdbe.0x2,0x0bbe5c
0bbdee  jb 0xfd4c.0xf,0x0bbe0a
0bbdf2  bxor 0xfd4c.0xd,0xfd1e.0x0
0bbdf6  jmpr cc_NN,0x0bbe02
0bbdf8  mov r12,0x72a
0bbdfc  mov 0xd3da,r12
0bbe00  jmpr cc_UC,0x0bbe0a
0bbe02  LAB_0bbe02: mov r12,0x710
0bbe06  mov 0xd3d6,r12
0bbe0a  LAB_0bbe0a: mov r12,0xd3da
0bbe0e  jmpr cc_EQ,0x0bbe16
0bbe10  add 0xd3da,0xff1e
0bbe14  jmpr cc_UC,0x0bbe68
0bbe16  LAB_0bbe16: jb 0xfd30.0x2,0x0bbe22
0bbe1a  jnb 0xfd4e.0x1,0x0bbe22
0bbe1e  jnb 0xfd30.0x8,0x0bbe2e
0bbe22  LAB_0bbe22: jb 0xfd30.0x8,0x0bbe36
0bbe26  jnb 0xfd4e.0x0,0x0bbe36
0bbe2a  jb 0xfd30.0x2,0x0bbe36
0bbe2e  LAB_0bbe2e: mov r12,0x710
0bbe32  mov 0xd3d6,r12
0bbe36  LAB_0bbe36: mov r12,0xd3d6
0bbe3a  jmpr cc_EQ,0x0bbe50
0bbe3c  add 0xd3d6,0xff1e
0bbe40  mov r12,0xd3d6
0bbe44  jmpr cc_NE,0x0bbe68
0bbe46  mov r13,0x728
0bbe4a  mov 0xd3d8,r13
0bbe4e  jmpr cc_UC,0x0bbe68
0bbe50  LAB_0bbe50: mov r12,0xd3d8
0bbe54  jmpr cc_EQ,0x0bbe68
0bbe56  add 0xd3d8,0xff1e
0bbe5a  jmpr cc_UC,0x0bbe68
0bbe5c  LAB_0bbe5c: mov 0xd3d8,0xff1c
0bbe60  mov 0xd3d6,0xff1c
0bbe64  mov 0xd3da,0xff1c
0bbe68  LAB_0bbe68: bmov 0xfd4c.0xf,0xfdbe.0x2
0bbe6c  mov r12,0xd3da
0bbe70  jmpr cc_EQ,0x0bbe76
0bbe72  bset 0xfd4c.0xe
0bbe74  jmpr cc_UC,0x0bbe78
0bbe76  LAB_0bbe76: bclr 0xfd4c.0xe
0bbe78  LAB_0bbe78: mov r12,0xd3da
0bbe7c  jmpr cc_NE,0x0bbe8a
0bbe7e  mov r13,0xd3d8
0bbe82  jmpr cc_NE,0x0bbe8a
0bbe84  mov r14,0xd3d6
0bbe88  jmpr cc_EQ,0x0bbe8e
0bbe8a  LAB_0bbe8a: bclr 0xfd4c.0xc
0bbe8c  jmpr cc_UC,0x0bbe90
0bbe8e  LAB_0bbe8e: bset 0xfd4c.0xc
0bbe90  LAB_0bbe90: movb RL1,0xcbba
0bbe94  cmpb RL1,#0x2
0bbe96  jmpr cc_NE,0x0bbeba
0bbe98  movb RL2,0xc77f
0bbe9c  cmpb RL2,#0x9
0bbea0  jmpr cc_EQ,0x0bbeba
0bbea2  cmpb RL2,#0x9
0bbea6  jmpr cc_EQ,0x0bbeb6
0bbea8  jb 0xfd30.0x2,0x0bbeb6
0bbeac  mov r12,0xd3d6
0bbeb0  jmpr cc_NE,0x0bbeb6
0bbeb2  jnb 0xfd30.0x8,0x0bbeba
0bbeb6  LAB_0bbeb6: bset 0xfd4c.0xb
0bbeb8  jmpr cc_UC,0x0bbebc
0bbeba  LAB_0bbeba: bclr 0xfd4c.0xb
0bbebc  LAB_0bbebc: bmov 0xfd4e.0x0,0xfd30.0x8
0bbec0  bmov 0xfd4e.0x1,0xfd30.0x2
0bbec4  rets
*/
