// lam_o2_up_range_diag @ 0c3510  (214 bytes)

/* task 0x26: front O2 range/mid-stuck monitor -> id 0x69 (P0130 sym 1/2/3/0), checks front heater
   state 0xD6C8==4 */

void lam_o2_up_range_diag(void)

{
  ushort *puVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar3 = 0;
  if ((((v_cru_flags2 & 0x2000) != 0) || ((v_eng_flags3 & 0x20) != 0)) || ((DAT_00e320 & 0x10) != 0)
     ) {
    if ((v_eng_flags3 & 0x20) == 0) {
      v_lam_oil_flags = v_lam_oil_flags & 0xfff7;
    }
    goto LAB_0c35e0;
  }
  puVar1 = (ushort *)(v_lam_obj_ptr + 0x6a);
  if (*(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) < c_o2_up_lo_thr) {
    if ((v_cru_flags2 & 0x4000) != 0) {
      return;
    }
    if (((!(bool)((byte)((v_lam_cl_flags & 0x10) >> 4) & (byte)((v_lam_cl_flags & 8) >> 3))) ||
        ((v_lam_cl_flags & 1) == 0)) || ((DAT_00fda4 & 4) != 0)) goto LAB_0c35bc;
    if ((bool)((byte)(v_lam_cl_flags >> 0xf) & (byte)((v_lam_cl_flags & 8) >> 3))) {
      uVar3 = 2;
    }
    if ((v_eng_flags3 & 0x20) == 0) {
      v_lam_oil_flags = v_lam_oil_flags | 8;
    }
  }
  else {
    if (c_o2_up_hi_thr < *(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000)) {
      uVar3 = 1;
    }
    else if (((c_o2_up_mid_lo < *(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000)) &&
             (*puVar1 < c_o2_up_mid_hi)) && ((v_lam_cl_flags & 1) != 0)) {
      uVar2 = v_lam_obj_ptr + 0x118;
      if (*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) < c_o2_up_mid_deb) {
        *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
             *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) + '\x01';
      }
      else if ((((v_eng_flags3 & 0x20) == 0) &&
               (((DAT_00fdaa & 0x4000) == 0 || (c_o2_up_diag_exhtemp_min < v_exh_temp)))) &&
              (v_o2h_front_state == 4)) {
        uVar3 = 3;
      }
    }
    else {
      *(undefined1 *)((uint3)(v_lam_obj_ptr + 0x118U & 0x3fff) + 0x70000) = 0;
    }
LAB_0c35bc:
    if ((v_eng_flags3 & 0x20) == 0) {
      v_lam_oil_flags = v_lam_oil_flags & 0xfff7;
    }
  }
  if ((v_eng_flags3 & 0x20) == 0) {
    obd_fault_report_deb(0x69,uVar3);
    DAT_00fdaa = DAT_00fdaa & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
  }
LAB_0c35e0:
  v_lam_oil_flags = v_lam_oil_flags & 0xfffb | ((v_lam_oil_flags & 8) >> 3) << 2;
  return;
}


/* ---- disassembly ----
0c3510  mov r12,0xf5ec
0c3514  movb RL1,#0x0
0c3516  jnb 0xfd3e.0xd,0x0c351e
0c351a  jmpa cc_UC,0x0c35da
0c351e  LAB_0c351e: jnb 0xfd7e.0x5,0x0c3526
0c3522  jmpa cc_UC,0x0c35da
0c3526  LAB_0c3526: movb RL2,0xe320
0c352a  jb r2.0x4,0x0c35da
0c352e  mov r13,r12
0c3530  add r13,#0x6a
0c3534  mov r14,[r13]
0c3536  cmp r14,0x884
0c353a  jmpr cc_NC,0x0c3562
0c353c  jb 0xfd3e.0xe,0x0c35e4
0c3540  bcmp 0xfdb6.0x4,0xfdb6.0x3
0c3544  jmpa cc_NC,0x0c35bc
0c3548  jnb 0xfdb6.0x0,0x0c35bc
0c354c  jb 0xfda4.0x2,0x0c35bc
0c3550  bcmp 0xfdb6.0xf,0xfdb6.0x3
0c3554  jmpr cc_NC,0x0c3558
0c3556  movb RL1,#0x2
0c3558  LAB_0c3558: jb 0xfd7e.0x5,0x0c35c2
0c355c  bset 0xfd52.0x3
0c355e  jmpa cc_UC,0x0c35c2
0c3562  LAB_0c3562: mov r14,[r13]
0c3564  cmp r14,0x882
0c3568  jmpr cc_ULE,0x0c356e
0c356a  movb RL1,#0x1
0c356c  jmpr cc_UC,0x0c35bc
0c356e  LAB_0c356e: mov r14,[r13]
0c3570  cmp r14,0x87e
0c3574  jmpr cc_ULE,0x0c35b6
0c3576  mov r13,[r13]
0c3578  cmp r13,0x880
0c357c  jmpr cc_NC,0x0c35b6
0c357e  jnb 0xfdb6.0x0,0x0c35b6
0c3582  mov r13,r12
0c3584  add r13,#0x118
0c3588  movb RL2,[r13]
0c358a  cmpb RL2,0x302
0c358e  jmpr cc_C,0x0c35ae
0c3590  jb 0xfd7e.0x5,0x0c35bc
0c3594  jnb 0xfdaa.0xe,0x0c35a2
0c3598  mov r12,0xe458
0c359c  cmp r12,0x7b6
0c35a0  jmpr cc_ULE,0x0c35bc
0c35a2  LAB_0c35a2: mov r12,0xd6c8
0c35a6  cmp r12,#0x4
0c35a8  jmpr cc_NE,0x0c35bc
0c35aa  movb RL1,#0x3
0c35ac  jmpr cc_UC,0x0c35bc
0c35ae  LAB_0c35ae: movb RL2,[r13]
0c35b0  addb RL2,#0x1
0c35b2  movb [r13],RL2
0c35b4  jmpr cc_UC,0x0c35bc
0c35b6  LAB_0c35b6: movb RL2,#0x0
0c35b8  movb [r12+#0x118],RL2
0c35bc  LAB_0c35bc: jb 0xfd7e.0x5,0x0c35c2
0c35c0  bclr 0xfd52.0x3
0c35c2  LAB_0c35c2: jb 0xfd7e.0x5,0x0c35e0
0c35c6  mov [-r0],r1
0c35c8  mov r12,#0x69
0c35cc  mov r1,[r0+]
0c35ce  movbz r13,RL1
0c35d0  calls 0x0b6b68
0c35d4  bmov 0xfdaa.0x9,0xfd9c.0x1
0c35d8  jmpr cc_UC,0x0c35e0
0c35da  LAB_0c35da: jb 0xfd7e.0x5,0x0c35e0
0c35de  bclr 0xfd52.0x3
0c35e0  LAB_0c35e0: bmov 0xfd52.0x2,0xfd52.0x3
0c35e4  LAB_0c35e4: rets
*/
