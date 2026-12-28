// obd_starter_relay_diag @ 0ce1d8  (206 bytes)

/* smart-driver A ch 1 diag -> P0615 (id 0x31), max count cal 0x70340 (0) */

void obd_starter_relay_diag(void)

{
  undefined2 uVar1;
  
  if (((v_pwr_flags & 0x800) != 0) &&
     ((((v_start_gear_flags & 0x80) == 0 ||
       (((((v_start_gear_flags & 0x80) != 0 && ((v_flt_active_50 & 4) == 0)) &&
         ((v_flt_active_50 & 0x10) == 0)) &&
        (((DAT_00fd30 & 0x10) == 0 && ((DAT_00c780 == '\n' || (DAT_00c780 == '\t')))))))) &&
      ((DAT_00fda4 & 2) == 0)))) {
    if ((v_odrvA_diag01 & v_odrvA_diag00 & 2) == 0) {
      if ((v_odrvA_diag01 & 2) == 0) {
        if (((v_odrvA_diag00 & 2) == 0) &&
           (((v_odrvA_diag10 & 2) == 0 || (v_starter_diag_cnt != c_starter_diag_cnt_max)))) {
          uVar1 = 0;
        }
        else {
          uVar1 = 2;
        }
      }
      else {
        uVar1 = 1;
      }
      obd_fault_report_deb(0x31,uVar1);
      DAT_00fda4 = DAT_00fda4 & 0xfffd | v_flt_status_tmp & 2;
    }
    if ((((v_starter_diag_cnt != 0) && (v_starter_diag_cnt < c_starter_diag_cnt_max)) &&
        ((v_ped_start_cat_flags & 8) != 0)) && ((v_odrvA_diag10 & 2) == 0)) {
      v_starter_diag_cnt = 0;
    }
    if (((v_odrvA_diag10 & 2) != 0) && (v_starter_diag_cnt < c_starter_diag_cnt_max)) {
      v_starter_diag_cnt = v_starter_diag_cnt + 1;
    }
    v_ped_start_cat_flags = v_ped_start_cat_flags & 0xfff7 | ((v_odrvA_diag10 & 2) >> 1) << 3;
  }
  v_odrvA_diag01 = v_odrvA_diag01 & 0xfffd;
  v_odrvA_diag00 = v_odrvA_diag00 & 0xfffd;
  v_odrvA_diag10 = v_odrvA_diag10 & 0xfffd;
  return;
}


/* ---- disassembly ----
0ce1d8  jnb 0xfd8a.0xb,0x0ce28c
0ce1dc  jnb 0xfdc4.0x7,0x0ce202
0ce1e0  jnb 0xfdc4.0x7,0x0ce28c
0ce1e4  jb 0xfda8.0x2,0x0ce28c
0ce1e8  jb 0xfda8.0x4,0x0ce28c
0ce1ec  jb 0xfd30.0x4,0x0ce28c
0ce1f0  movb RL1,0xc780
0ce1f4  cmpb RL1,#0xa
0ce1f8  jmpr cc_EQ,0x0ce202
0ce1fa  cmpb RL1,#0x9
0ce1fe  jmpa cc_NE,0x0ce28c
0ce202  LAB_0ce202: jb 0xfda4.0x1,0x0ce28c
0ce206  mov r12,0xf914
0ce20a  and r12,0xf918
0ce20e  jb r12.0x1,0x0ce250
0ce212  mov r12,0xf914
0ce216  jnb r12.0x1,0x0ce21e
0ce21a  movb RL1,#0x1
0ce21c  jmpr cc_UC,0x0ce23e
0ce21e  LAB_0ce21e: mov r12,0xf918
0ce222  jb r12.0x1,0x0ce238
0ce226  mov r12,0xf91c
0ce22a  jnb r12.0x1,0x0ce23c
0ce22e  movb RL1,0xcb3d
0ce232  cmpb RL1,0x340
0ce236  jmpr cc_NE,0x0ce23c
0ce238  LAB_0ce238: movb RL1,#0x2
0ce23a  jmpr cc_UC,0x0ce23e
0ce23c  LAB_0ce23c: movb RL1,#0x0
0ce23e  LAB_0ce23e: mov [-r0],r1
0ce240  mov r12,#0x31
0ce244  mov r1,[r0+]
0ce246  movbz r13,RL1
0ce248  calls 0x0b6b68
0ce24c  bmov 0xfda4.0x1,0xfd9c.0x1
0ce250  LAB_0ce250: movb RL1,0xcb3d
0ce254  cmpb RL1,#0x0
0ce256  jmpr cc_ULE,0x0ce26e
0ce258  cmpb RL1,0x340
0ce25c  jmpr cc_NC,0x0ce26e
0ce25e  jnb 0xfd66.0x3,0x0ce26e
0ce262  mov r12,0xf91c
0ce266  jb r12.0x1,0x0ce26e
0ce26a  movb 0xcb3d,0xff1c
0ce26e  LAB_0ce26e: mov r12,0xf91c
0ce272  jnb r12.0x1,0x0ce284
0ce276  movb RL1,0xcb3d
0ce27a  cmpb RL1,0x340
0ce27e  jmpr cc_NC,0x0ce284
0ce280  subb 0xcb3d,0xff1e
0ce284  LAB_0ce284: mov r12,0xf91c
0ce288  bmov 0xfd66.0x3,r12.0x1
0ce28c  LAB_0ce28c: mov r12,#0xfffd
0ce290  and 0xf914,r12
0ce294  mov r12,#0xfffd
0ce298  and 0xf918,r12
0ce29c  mov r12,#0xfffd
0ce2a0  and 0xf91c,r12
0ce2a4  rets
*/
