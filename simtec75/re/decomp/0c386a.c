// lam_o2_dn_fc_diag @ 0c386a  (144 bytes)

/* task 0x25: rear O2 lean check during fuel cut -> id 0x70 (P0136 sym 4/0), checks rear heater
   state 0xF56E==4 */

void lam_o2_dn_fc_diag(void)

{
  undefined1 uVar1;
  ushort uVar2;
  
  if (((((((v_drv_flags & 8) == 0) && ((v_lam_oil_flags & 0x800) == 0)) &&
        ((v_eng_flags & 0x20) != 0)) &&
       (((*(ushort *)((uint3)(v_lam_obj_ptr + 0x96U & 0x3fff) + 0x70000) & 1) != 0 &&
        (c_o2_dn_fc_air_min < *(ushort *)((uint3)(v_lam_obj_ptr + 0x66U & 0x3fff) + 0x70000))))) &&
      ((*(short *)((uint3)(v_lam_obj_ptr + 0x10eU & 0x3fff) + 0x70000) == 4 &&
       (((v_eng_flags3 & 0x20) == 0 && ((DAT_00fdaa & 0x8000) == 0)))))) &&
     (((DAT_00fdac & 2) == 0 || (c_o2_dn_fc_cattemp_min < v_cat_temp_scaled)))) {
    if (c_o2_dn_fc_max < *(ushort *)((uint3)(v_lam_obj_ptr + 0x98U & 0x3fff) + 0x70000)) {
      uVar1 = 4;
    }
    else {
      uVar1 = 0;
    }
    if ((v_eng_flags3 & 0x20) == 0) {
      obd_fault_report_deb(0x70,uVar1);
      DAT_00fdac = DAT_00fdac & 0xfffe | (v_flt_status_tmp & 2) >> 1;
      v_lam_oil_flags = v_lam_oil_flags | 0x40;
      DAT_00d6ba = v_lam_o2_dn_adc;
    }
    if (((DAT_00e32e & 0x20) != 0) &&
       (((DAT_00fdac & 1) != 0 ||
        (uVar2 = obd_fault_get_entry_ptr(0x70), *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) == '\0'
        )))) {
      v_lam_oil_flags = v_lam_oil_flags | 0x800;
    }
  }
  return;
}


/* ---- disassembly ----
0c386a  mov r12,0xf5ec
0c386e  jb 0xfd40.0x3,0x0c38f8
0c3872  jb 0xfd52.0xb,0x0c38f8
0c3876  jnb 0xfdbe.0x5,0x0c38f8
0c387a  mov r13,[r12+#0x96]
0c387e  jnb r13.0x0,0x0c38f8
0c3882  mov r13,[r12+#0x66]
0c3886  cmp r13,0x618
0c388a  jmpa cc_ULE,0x0c38f8
0c388e  mov r13,[r12+#0x10e]
0c3892  cmp r13,#0x4
0c3894  jmpa cc_NE,0x0c38f8
0c3898  jb 0xfd7e.0x5,0x0c38f8
0c389c  jb 0xfdaa.0xf,0x0c38f8
0c38a0  jnb 0xfdac.0x1,0x0c38ae
0c38a4  mov r13,0xe45c
0c38a8  cmp r13,0x7aa
0c38ac  jmpr cc_ULE,0x0c38f8
0c38ae  LAB_0c38ae: mov r13,[r12+#0x98]
0c38b2  cmp r13,0x86a
0c38b6  jmpr cc_ULE,0x0c38bc
0c38b8  movb RL1,#0x4
0c38ba  jmpr cc_UC,0x0c38be
0c38bc  LAB_0c38bc: movb RL1,#0x0
0c38be  LAB_0c38be: jb 0xfd7e.0x5,0x0c38de
0c38c2  mov [-r0],r1
0c38c4  mov r12,#0x70
0c38c8  mov r1,[r0+]
0c38ca  movbz r13,RL1
0c38cc  calls 0x0b6b68
0c38d0  bmov 0xfdac.0x0,0xfd9c.0x1
0c38d4  bset 0xfd52.0x6
0c38d6  mov r12,0xf4f8
0c38da  mov 0xd6ba,r12
0c38de  LAB_0c38de: movb RL1,0xe32e
0c38e2  jnb r1.0x5,0x0c38f8
0c38e6  jb 0xfdac.0x0,0x0c38f6
0c38ea  mov r12,#0x70
0c38ee  calls 0x0b7484
0c38f2  movb RL1,[r4]
0c38f4  jmpr cc_NE,0x0c38f8
0c38f6  LAB_0c38f6: bset 0xfd52.0xb
0c38f8  LAB_0c38f8: rets
*/
