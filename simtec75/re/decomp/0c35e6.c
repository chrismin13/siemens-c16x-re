// lam_o2_up_fc_diag @ 0c35e6  (108 bytes)

/* CORRECTS lam_o2_up_fc_diag in 08_0be.tsv: comment says sym 4/0, disasm passes sym 5 for id 0x6D
   (P0130 FC lean check, checks 0xD6C8==4) */

void lam_o2_up_fc_diag(void)

{
  undefined1 uVar1;
  
  if ((((v_drv_flags & 1) == 0) && ((v_eng_flags3 & 0x20) == 0)) && ((DAT_00e328 & 0x10) == 0)) {
    if ((((((*(ushort *)((uint3)(v_lam_obj_ptr + 0x68U & 0x3fff) + 0x70000) & 1) == 0) ||
          (*(ushort *)((uint3)(v_lam_obj_ptr + 0x6aU & 0x3fff) + 0x70000) <= c_o2_up_fc_max)) ||
         ((*(ushort *)((uint3)(v_lam_obj_ptr + 0x66U & 0x3fff) + 0x70000) <= c_o2_up_fc_air_min ||
          (((v_eng_flags3 & 0x20) != 0 || ((DAT_00fdaa & 0x200) != 0)))))) ||
        (((DAT_00fdaa & 0x4000) != 0 && (v_exh_temp <= c_o2_up_diag_exhtemp_min)))) ||
       (v_o2h_front_state != 4)) {
      uVar1 = 0;
    }
    else {
      uVar1 = 5;
    }
    if ((v_eng_flags3 & 0x20) == 0) {
      obd_fault_report_deb(0x6d,uVar1);
      DAT_00fdaa = DAT_00fdaa & 0xdfff | ((v_flt_status_tmp & 2) >> 1) << 0xd;
    }
  }
  return;
}


/* ---- disassembly ----
0c35e6  mov r12,0xf5ec
0c35ea  jb 0xfd40.0x0,0x0c3650
0c35ee  jb 0xfd7e.0x5,0x0c3650
0c35f2  movb RL1,0xe328
0c35f6  jb r1.0x4,0x0c3650
0c35fa  mov r13,[r12+#0x68]
0c35fe  jnb r13.0x0,0x0c3638
0c3602  mov r13,[r12+#0x6a]
0c3606  cmp r13,0x886
0c360a  jmpr cc_ULE,0x0c3638
0c360c  mov r13,[r12+#0x66]
0c3610  cmp r13,0x61a
0c3614  jmpr cc_ULE,0x0c3638
0c3616  jb 0xfd7e.0x5,0x0c3638
0c361a  jb 0xfdaa.0x9,0x0c3638
0c361e  jnb 0xfdaa.0xe,0x0c362c
0c3622  mov r13,0xe458
0c3626  cmp r13,0x7b6
0c362a  jmpr cc_ULE,0x0c3638
0c362c  LAB_0c362c: mov r12,0xd6c8
0c3630  cmp r12,#0x4
0c3632  jmpr cc_NE,0x0c3638
0c3634  movb RL1,#0x5
0c3636  jmpr cc_UC,0x0c363a
0c3638  LAB_0c3638: movb RL1,#0x0
0c363a  LAB_0c363a: jb 0xfd7e.0x5,0x0c3650
0c363e  mov [-r0],r1
0c3640  mov r12,#0x6d
0c3644  mov r1,[r0+]
0c3646  movbz r13,RL1
0c3648  calls 0x0b6b68
0c364c  bmov 0xfdaa.0xd,0xfd9c.0x1
0c3650  LAB_0c3650: rets
*/
