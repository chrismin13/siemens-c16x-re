// lam_o2_dn_range_diag @ 0c378c  (222 bytes)

/* task 0x25: rear O2 range/mid-stuck monitor -> id 0x6F (P0136 sym 1/2/3/0), checks rear heater
   state 0xF56E==4 */

void lam_o2_dn_range_diag(void)

{
  ushort *puVar1;
  ushort uVar2;
  short sVar3;
  undefined1 uVar4;
  
  sVar3 = v_lam_obj_ptr;
  uVar4 = 0;
  if ((v_drv_flags & 2) != 0) {
    return;
  }
  if ((v_eng_flags3 & 0x20) != 0) {
    return;
  }
  if ((DAT_00e32c & 0x10) != 0) {
    return;
  }
  puVar1 = (ushort *)(v_lam_obj_ptr + 0x98);
  if (*(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000) < c_o2_dn_lo_thr) {
    if ((v_cat_purge_flags & 0x10) != 0) {
      uVar2 = v_lam_obj_ptr + 0x11a;
      if (*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) < c_o2_dn_lo_deb) {
        *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
             *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) + '\x01';
      }
      else {
        uVar4 = 2;
      }
      goto LAB_0c3852;
    }
  }
  else {
    if (c_o2_dn_hi_thr < *(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000)) {
      uVar4 = 1;
      goto LAB_0c3852;
    }
    if ((c_o2_dn_mid_lo < *(ushort *)((uint3)((ushort)puVar1 & 0x3fff) + 0x70000)) &&
       (*puVar1 < c_o2_dn_mid_hi)) {
      if ((*(ushort *)((uint3)(v_lam_obj_ptr + 0x96U & 0x3fff) + 0x70000) & 1) == 0) {
        *(undefined1 *)((uint3)(v_lam_obj_ptr + 0x119U & 0x3fff) + 0x70000) = 0;
      }
      else {
        uVar2 = v_lam_obj_ptr + 0x119;
        if (*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) < c_o2_dn_mid_deb) {
          *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
               *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) + '\x01';
        }
        else if (((c_o2_dn_mid_ri_min <
                   *(ushort *)((uint3)(v_lam_obj_ptr + 0xcaU & 0x3fff) + 0x70000)) &&
                 (*(short *)((uint3)(v_lam_obj_ptr + 0x10eU & 0x3fff) + 0x70000) == 4)) &&
                ((c_o2_dn_mid_cattemp_min < v_cat_temp_scaled ||
                 (((v_eng_flags3 & 0x20) == 0 && ((DAT_00fdac & 2) == 0)))))) {
          uVar4 = 3;
        }
      }
      goto LAB_0c3852;
    }
    *(undefined1 *)((uint3)(v_lam_obj_ptr + 0x119U & 0x3fff) + 0x70000) = 0;
  }
  *(undefined1 *)((uint3)(sVar3 + 0x11aU & 0x3fff) + 0x70000) = 0;
LAB_0c3852:
  if ((v_eng_flags3 & 0x20) == 0) {
    obd_fault_report_deb(0x6f,uVar4);
    DAT_00fdaa = DAT_00fdaa & 0x7fff | ((v_flt_status_tmp & 2) >> 1) << 0xf;
  }
  return;
}


/* ---- disassembly ----
0c378c  mov r12,0xf5ec
0c3790  movb RL1,#0x0
0c3792  jnb 0xfd40.0x1,0x0c379a
0c3796  jmpa cc_UC,0x0c3868
0c379a  LAB_0c379a: jnb 0xfd7e.0x5,0x0c37a2
0c379e  jmpa cc_UC,0x0c3868
0c37a2  LAB_0c37a2: movb RL2,0xe32c
0c37a6  jb r2.0x4,0x0c3868
0c37aa  mov r13,r12
0c37ac  add r13,#0x98
0c37b0  mov r14,[r13]
0c37b2  cmp r14,0x868
0c37b6  jmpr cc_NC,0x0c37da
0c37b8  jnb 0xfdba.0x4,0x0c384c
0c37bc  mov r13,r12
0c37be  add r13,#0x11a
0c37c2  movb RL3,[r13]
0c37c4  cmpb RL3,0x300
0c37c8  jmpr cc_C,0x0c37d0
0c37ca  movb RL1,#0x2
0c37cc  jmpa cc_UC,0x0c3852
0c37d0  LAB_0c37d0: movb RL2,[r13]
0c37d2  addb RL2,#0x1
0c37d4  movb [r13],RL2
0c37d6  jmpa cc_UC,0x0c3852
0c37da  LAB_0c37da: mov r14,[r13]
0c37dc  cmp r14,0x866
0c37e0  jmpr cc_ULE,0x0c37e8
0c37e2  movb RL1,#0x1
0c37e4  jmpa cc_UC,0x0c3852
0c37e8  LAB_0c37e8: mov r14,[r13]
0c37ea  cmp r14,0x854
0c37ee  jmpr cc_ULE,0x0c3846
0c37f0  mov r13,[r13]
0c37f2  cmp r13,0x858
0c37f6  jmpr cc_NC,0x0c3846
0c37f8  mov r13,[r12+#0x96]
0c37fc  jnb r13.0x0,0x0c383e
0c3800  mov r13,r12
0c3802  add r13,#0x119
0c3806  movb RL2,[r13]
0c3808  cmpb RL2,0x301
0c380c  jmpr cc_C,0x0c3836
0c380e  mov r13,[r12+#0xca]
0c3812  cmp r13,0x6ba
0c3816  jmpr cc_ULE,0x0c3852
0c3818  mov r13,[r12+#0x10e]
0c381c  cmp r13,#0x4
0c381e  jmpr cc_NE,0x0c3852
0c3820  mov r12,0xe45c
0c3824  cmp r12,0x7a8
0c3828  jmpr cc_UGT,0x0c3832
0c382a  jb 0xfd7e.0x5,0x0c3852
0c382e  jb 0xfdac.0x1,0x0c3852
0c3832  LAB_0c3832: movb RL1,#0x3
0c3834  jmpr cc_UC,0x0c3852
0c3836  LAB_0c3836: movb RL2,[r13]
0c3838  addb RL2,#0x1
0c383a  movb [r13],RL2
0c383c  jmpr cc_UC,0x0c3852
0c383e  LAB_0c383e: movb RL2,#0x0
0c3840  movb [r12+#0x119],RL2
0c3844  jmpr cc_UC,0x0c3852
0c3846  LAB_0c3846: movb RL2,#0x0
0c3848  movb [r12+#0x119],RL2
0c384c  LAB_0c384c: movb RL2,#0x0
0c384e  movb [r12+#0x11a],RL2
0c3852  LAB_0c3852: jb 0xfd7e.0x5,0x0c3868
0c3856  mov [-r0],r1
0c3858  mov r12,#0x6f
0c385c  mov r1,[r0+]
0c385e  movbz r13,RL1
0c3860  calls 0x0b6b68
0c3864  bmov 0xfdaa.0xf,0xfd9c.0x1
0c3868  LAB_0c3868: rets
*/
