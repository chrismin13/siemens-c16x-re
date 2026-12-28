// obd_injector_diag @ 0da74a  (522 bytes)

/* Injector output check, P0201 to P0204 (0x1A to 0x1D), from the 200 ms round 0daed8. Reads the
   driver chip bits 8, 10, 12 and 14 for cylinder 1, 2, 3 and 4 (0xF914, 0xF918, 0xF91C = symptom 1,
   2, 3; two at once = no answer yet). Waits while FD4C.1 is set. If 0xCB05 marks a cylinder as not
   fuelled, a fault that is still being counted is confirmed at once instead */

void obd_injector_diag(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  ushort uVar3;
  
  if ((v_misf_cyl_unfuelled & 1) == 0) {
    if ((((v_cyl_cut_flags & 2) == 0) && ((v_odrvA_diag01 & v_odrvA_diag00 & 0x100) == 0)) &&
       ((v_odrvA_diag01 & v_odrvA_diag10 & 0x100) == 0)) {
      if ((v_odrvA_diag01 & 0x100) == 0) {
        if ((v_odrvA_diag00 & 0x100) == 0) {
          if ((v_odrvA_diag10 & 0x100) == 0) {
            uVar1 = 0;
          }
          else {
            uVar1 = 3;
          }
        }
        else {
          uVar1 = 2;
        }
      }
      else {
        uVar1 = 1;
      }
      obd_fault_report_deb(0x1a,uVar1);
LAB_0da7c8:
      DAT_00fda0 = DAT_00fda0 & 0xfbff | ((v_flt_status_tmp & 2) >> 1) << 10;
    }
  }
  else if (((DAT_00fda0 & 0x400) == 0) &&
          (uVar3 = obd_fault_get_entry_ptr(0x1a),
          *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) != '\0')) {
    uVar2 = obd_fault_get_symptom(0x1a);
    obd_fault_report(0x1a,uVar2);
    goto LAB_0da7c8;
  }
  if ((v_misf_cyl_unfuelled & 2) == 0) {
    if ((((v_cyl_cut_flags & 2) == 0) && ((v_odrvA_diag01 & v_odrvA_diag00 & 0x1000) == 0)) &&
       ((v_odrvA_diag01 & v_odrvA_diag10 & 0x1000) == 0)) {
      if ((v_odrvA_diag01 & 0x1000) == 0) {
        if ((v_odrvA_diag00 & 0x1000) == 0) {
          if ((v_odrvA_diag10 & 0x1000) == 0) {
            uVar1 = 0;
          }
          else {
            uVar1 = 3;
          }
        }
        else {
          uVar1 = 2;
        }
      }
      else {
        uVar1 = 1;
      }
      obd_fault_report_deb(0x1c,uVar1);
LAB_0da84a:
      DAT_00fda0 = DAT_00fda0 & 0xefff | ((v_flt_status_tmp & 2) >> 1) << 0xc;
    }
  }
  else if (((DAT_00fda0 & 0x1000) == 0) &&
          (uVar3 = obd_fault_get_entry_ptr(0x1c),
          *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) != '\0')) {
    uVar2 = obd_fault_get_symptom(0x1c);
    obd_fault_report(0x1c,uVar2);
    goto LAB_0da84a;
  }
  if ((v_misf_cyl_unfuelled & 4) == 0) {
    if ((((v_cyl_cut_flags & 2) != 0) || ((v_odrvA_diag01 & v_odrvA_diag00 & 0x4000) != 0)) ||
       ((v_odrvA_diag01 & v_odrvA_diag10 & 0x4000) != 0)) goto LAB_0da8d0;
    if ((v_odrvA_diag01 & 0x4000) == 0) {
      if ((v_odrvA_diag00 & 0x4000) == 0) {
        if ((v_odrvA_diag10 & 0x4000) == 0) {
          uVar1 = 0;
        }
        else {
          uVar1 = 3;
        }
      }
      else {
        uVar1 = 2;
      }
    }
    else {
      uVar1 = 1;
    }
    obd_fault_report_deb(0x1d,uVar1);
  }
  else {
    if (((DAT_00fda0 & 0x2000) != 0) ||
       (uVar3 = obd_fault_get_entry_ptr(0x1d), *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) == '\0')
       ) goto LAB_0da8d0;
    uVar2 = obd_fault_get_symptom(0x1d);
    obd_fault_report(0x1d,uVar2);
  }
  DAT_00fda0 = DAT_00fda0 & 0xdfff | ((v_flt_status_tmp & 2) >> 1) << 0xd;
LAB_0da8d0:
  if ((v_misf_cyl_unfuelled & 8) == 0) {
    if ((v_cyl_cut_flags & 2) != 0) {
      return;
    }
    if ((v_odrvA_diag01 & v_odrvA_diag00 & 0x400) != 0) {
      return;
    }
    if ((v_odrvA_diag01 & v_odrvA_diag10 & 0x400) != 0) {
      return;
    }
    if ((v_odrvA_diag01 & 0x400) == 0) {
      if ((v_odrvA_diag00 & 0x400) == 0) {
        if ((v_odrvA_diag10 & 0x400) == 0) {
          uVar1 = 0;
        }
        else {
          uVar1 = 3;
        }
      }
      else {
        uVar1 = 2;
      }
    }
    else {
      uVar1 = 1;
    }
    obd_fault_report_deb(0x1b,uVar1);
  }
  else {
    if ((DAT_00fda0 & 0x800) != 0) {
      return;
    }
    uVar3 = obd_fault_get_entry_ptr(0x1b);
    if (*(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) == '\0') {
      return;
    }
    uVar2 = obd_fault_get_symptom(0x1b);
    obd_fault_report(0x1b,uVar2);
  }
  DAT_00fda0 = DAT_00fda0 & 0xf7ff | ((v_flt_status_tmp & 2) >> 1) << 0xb;
  return;
}


/* ---- disassembly ----
0da74a  movb RL1,0xcb05
0da74e  jnb r1.0x0,0x0da778
0da752  jb 0xfda0.0xa,0x0da7cc
0da756  mov r12,#0x1a
0da75a  calls 0x0b7484
0da75e  movb RL1,[r4]
0da760  jmpa cc_EQ,0x0da7cc
0da764  mov r12,#0x1a
0da768  calls 0x0b7460
0da76c  movbz r13,RL4
0da76e  mov r12,#0x1a
0da772  calls 0x0b6f98
0da776  jmpr cc_UC,0x0da7c8
0da778  LAB_0da778: jb 0xfd4c.0x1,0x0da7cc
0da77c  mov r12,0xf914
0da780  and r12,0xf918
0da784  jb r12.0x8,0x0da7cc
0da788  mov r12,0xf914
0da78c  and r12,0xf91c
0da790  jb r12.0x8,0x0da7cc
0da794  mov r12,0xf914
0da798  jnb r12.0x8,0x0da7a0
0da79c  movb RL1,#0x1
0da79e  jmpr cc_UC,0x0da7ba
0da7a0  LAB_0da7a0: mov r12,0xf918
0da7a4  jnb r12.0x8,0x0da7ac
0da7a8  movb RL1,#0x2
0da7aa  jmpr cc_UC,0x0da7ba
0da7ac  LAB_0da7ac: mov r12,0xf91c
0da7b0  jnb r12.0x8,0x0da7b8
0da7b4  movb RL1,#0x3
0da7b6  jmpr cc_UC,0x0da7ba
0da7b8  LAB_0da7b8: movb RL1,#0x0
0da7ba  LAB_0da7ba: mov [-r0],r1
0da7bc  mov r12,#0x1a
0da7c0  mov r1,[r0+]
0da7c2  movbz r13,RL1
0da7c4  calls 0x0b6b68
0da7c8  LAB_0da7c8: bmov 0xfda0.0xa,0xfd9c.0x1
0da7cc  LAB_0da7cc: movb RL1,0xcb05
0da7d0  jnb r1.0x1,0x0da7fa
0da7d4  jb 0xfda0.0xc,0x0da84e
0da7d8  mov r12,#0x1c
0da7dc  calls 0x0b7484
0da7e0  movb RL1,[r4]
0da7e2  jmpa cc_EQ,0x0da84e
0da7e6  mov r12,#0x1c
0da7ea  calls 0x0b7460
0da7ee  movbz r13,RL4
0da7f0  mov r12,#0x1c
0da7f4  calls 0x0b6f98
0da7f8  jmpr cc_UC,0x0da84a
0da7fa  LAB_0da7fa: jb 0xfd4c.0x1,0x0da84e
0da7fe  mov r12,0xf914
0da802  and r12,0xf918
0da806  jb r12.0xc,0x0da84e
0da80a  mov r12,0xf914
0da80e  and r12,0xf91c
0da812  jb r12.0xc,0x0da84e
0da816  mov r12,0xf914
0da81a  jnb r12.0xc,0x0da822
0da81e  movb RL1,#0x1
0da820  jmpr cc_UC,0x0da83c
0da822  LAB_0da822: mov r12,0xf918
0da826  jnb r12.0xc,0x0da82e
0da82a  movb RL1,#0x2
0da82c  jmpr cc_UC,0x0da83c
0da82e  LAB_0da82e: mov r12,0xf91c
0da832  jnb r12.0xc,0x0da83a
0da836  movb RL1,#0x3
0da838  jmpr cc_UC,0x0da83c
0da83a  LAB_0da83a: movb RL1,#0x0
0da83c  LAB_0da83c: mov [-r0],r1
0da83e  mov r12,#0x1c
0da842  mov r1,[r0+]
0da844  movbz r13,RL1
0da846  calls 0x0b6b68
0da84a  LAB_0da84a: bmov 0xfda0.0xc,0xfd9c.0x1
0da84e  LAB_0da84e: movb RL1,0xcb05
0da852  jnb r1.0x2,0x0da87c
0da856  jb 0xfda0.0xd,0x0da8d0
0da85a  mov r12,#0x1d
0da85e  calls 0x0b7484
0da862  movb RL1,[r4]
0da864  jmpa cc_EQ,0x0da8d0
0da868  mov r12,#0x1d
0da86c  calls 0x0b7460
0da870  movbz r13,RL4
0da872  mov r12,#0x1d
0da876  calls 0x0b6f98
0da87a  jmpr cc_UC,0x0da8cc
0da87c  LAB_0da87c: jb 0xfd4c.0x1,0x0da8d0
0da880  mov r12,0xf914
0da884  and r12,0xf918
0da888  jb r12.0xe,0x0da8d0
0da88c  mov r12,0xf914
0da890  and r12,0xf91c
0da894  jb r12.0xe,0x0da8d0
0da898  mov r12,0xf914
0da89c  jnb r12.0xe,0x0da8a4
0da8a0  movb RL1,#0x1
0da8a2  jmpr cc_UC,0x0da8be
0da8a4  LAB_0da8a4: mov r12,0xf918
0da8a8  jnb r12.0xe,0x0da8b0
0da8ac  movb RL1,#0x2
0da8ae  jmpr cc_UC,0x0da8be
0da8b0  LAB_0da8b0: mov r12,0xf91c
0da8b4  jnb r12.0xe,0x0da8bc
0da8b8  movb RL1,#0x3
0da8ba  jmpr cc_UC,0x0da8be
0da8bc  LAB_0da8bc: movb RL1,#0x0
0da8be  LAB_0da8be: mov [-r0],r1
0da8c0  mov r12,#0x1d
0da8c4  mov r1,[r0+]
0da8c6  movbz r13,RL1
0da8c8  calls 0x0b6b68
0da8cc  LAB_0da8cc: bmov 0xfda0.0xd,0xfd9c.0x1
0da8d0  LAB_0da8d0: movb RL1,0xcb05
0da8d4  jnb r1.0x3,0x0da8fe
0da8d8  jb 0xfda0.0xb,0x0da952
0da8dc  mov r12,#0x1b
0da8e0  calls 0x0b7484
0da8e4  movb RL1,[r4]
0da8e6  jmpa cc_EQ,0x0da952
0da8ea  mov r12,#0x1b
0da8ee  calls 0x0b7460
0da8f2  movbz r13,RL4
0da8f4  mov r12,#0x1b
0da8f8  calls 0x0b6f98
0da8fc  jmpr cc_UC,0x0da94e
0da8fe  LAB_0da8fe: jb 0xfd4c.0x1,0x0da952
0da902  mov r12,0xf914
0da906  and r12,0xf918
0da90a  jb r12.0xa,0x0da952
0da90e  mov r12,0xf914
0da912  and r12,0xf91c
0da916  jb r12.0xa,0x0da952
0da91a  mov r12,0xf914
0da91e  jnb r12.0xa,0x0da926
0da922  movb RL1,#0x1
0da924  jmpr cc_UC,0x0da940
0da926  LAB_0da926: mov r12,0xf918
0da92a  jnb r12.0xa,0x0da932
0da92e  movb RL1,#0x2
0da930  jmpr cc_UC,0x0da940
0da932  LAB_0da932: mov r12,0xf91c
0da936  jnb r12.0xa,0x0da93e
0da93a  movb RL1,#0x3
0da93c  jmpr cc_UC,0x0da940
0da93e  LAB_0da93e: movb RL1,#0x0
0da940  LAB_0da940: mov [-r0],r1
0da942  mov r12,#0x1b
0da946  mov r1,[r0+]
0da948  movbz r13,RL1
0da94a  calls 0x0b6b68
0da94e  LAB_0da94e: bmov 0xfda0.0xb,0xfd9c.0x1
0da952  LAB_0da952: rets
*/
