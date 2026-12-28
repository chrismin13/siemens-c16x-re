// cat_fc_o2_purge_enrich @ 0c39ac  (452 bytes)

/* task 0x25: integrate fuel-cut air mass (+0x66) and post-FC cat O2 purge enrich (+0x62, all 0 in
   SA58300A) */

void cat_fc_o2_purge_enrich(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined2 uVar5;
  ushort uVar6;
  
  sVar2 = v_lam_obj_ptr;
  if ((v_obd_dc_flags & 0x8000) != 0) {
    if ((((((v_obd_mon_inhibit & 8) == 0) && (c_cat_purge_cattemp_min < v_cat_temp_scaled)) &&
         (*(short *)((uint3)(v_lam_obj_ptr + 0x10eU & 0x3fff) + 0x70000) == 4)) &&
        ((*(ushort *)((uint3)(v_lam_obj_ptr + 0x98U & 0x3fff) + 0x70000) <= c_cat_purge_o2dn_max ||
         ((v_cat_purge_flags & 1) == 0)))) &&
       ((c_cat_purge_fc_air_min < *(ushort *)((uint3)(v_lam_obj_ptr + 0x66U & 0x3fff) + 0x70000) ||
        ((*(short *)((uint3)(v_lam_obj_ptr + 100U & 0x3fff) + 0x70000) != 0 ||
         (*(char *)((uint3)(v_lam_obj_ptr + 0x62U & 0x3fff) + 0x70000) != '\0')))))) {
      v_cat_purge_flags = v_cat_purge_flags | 2;
    }
    else {
      v_cat_purge_flags = v_cat_purge_flags & 0xfffd;
      *(undefined2 *)((uint3)(v_lam_obj_ptr + 100U & 0x3fff) + 0x70000) = 0;
    }
    if ((v_eng_flags & 0x20) == 0) {
      if ((v_cat_purge_flags & 4) != 0) {
        uVar1 = v_cat_purge_flags & 0xfffb;
        uVar6 = v_cat_purge_flags & 2;
        v_cat_purge_flags = uVar1;
        if (uVar6 != 0) {
          lib_axis_set_a_u16((short)&ax_cat_fc_o2_purge_enrich_7103e,0x1c,
                             *(undefined2 *)((uint3)(sVar2 + 0x66U & 0x3fff) + 0x70000));
          uVar5 = lib_split1d_u16((short)&m_cat_purge_enrich_air,0x1c);
          lib_axis_set_a_u8(0xa8e,0x1c,*(undefined1 *)((uint3)(sVar2 + 0x16cU & 0x3fff) + 0x70000));
          uVar4 = lib_split1d_u8((short)&m_cat_purge_cat_age_fac,0x1c);
          uVar5 = lib_mul_u16_u8_shr8(uVar5,uVar4);
          uVar5 = lib_add_sat_u16(uVar5,*(undefined2 *)((uint3)(sVar2 + 100U & 0x3fff) + 0x70000));
          uVar5 = lib_clamp_u16(uVar5,1,c_cat_purge_air_max);
          *(undefined2 *)((uint3)(sVar2 + 100U & 0x3fff) + 0x70000) = uVar5;
        }
        *(undefined2 *)((uint3)(sVar2 + 0x66U & 0x3fff) + 0x70000) = 0;
      }
      if ((((v_eng_fc_flags & 0x100) == 0) || ((v_cat_purge_flags & 2) == 0)) ||
         ((v_trans_mode == '\x02' &&
          (((v_tq_interv_flags & 0x100) != 0 && (c_cat_purge_auto_dis != '\0')))))) {
        v_cat_purge_flags = v_cat_purge_flags & 0xfffe;
        *(undefined1 *)((uint3)(sVar2 + 0x62U & 0x3fff) + 0x70000) = 0;
      }
      else {
        v_cat_purge_flags = v_cat_purge_flags | 1;
        uVar1 = sVar2 + 100;
        if (*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) == 0) {
          bVar3 = 0;
        }
        else {
          uVar5 = lib_mul_u16_shr16(v_air_flow_ref,0x198);
          uVar6 = lib_mul_u16_shrn_sat
                            (uVar5,*(byte *)((uint3)(sVar2 + 0x62U & 0x3fff) + 0x70000) + 0x800,0xc)
          ;
          if (uVar6 < 2) {
            uVar6 = 1;
          }
          uVar5 = lib_sub_sat_u16(*(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000),uVar6);
          *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = uVar5;
          lib_axis_set_a_u16((short)&ax_cat_fc_o2_purge_enrich_7102a,0x1c,v_air_flow_ref);
          bVar3 = lib_split1d_u8((short)&m_cat_purge_tgt_air,0x1c);
        }
        uVar1 = sVar2 + 0x62;
        if (bVar3 < *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000)) {
          uVar4 = lib_sub_sat_u8(*(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000),
                                 c_cat_purge_step_dn);
          *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = uVar4;
          if (bVar3 <= *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000)) {
            return;
          }
        }
        else {
          uVar4 = lib_add_sat_u8(*(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000),
                                 c_cat_purge_step_up);
          *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0x70000) = uVar4;
          if (*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) <= bVar3) {
            return;
          }
        }
        *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) = bVar3;
      }
    }
    else {
      if ((v_cat_purge_flags & 4) == 0) {
        v_cat_purge_flags = v_cat_purge_flags & 0xfffe | 4;
        *(undefined1 *)((uint3)(sVar2 + 0x62U & 0x3fff) + 0x70000) = 0;
      }
      uVar5 = lib_mul_u16_shr16(v_air_flow_ref,0x198);
      uVar5 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar2 + 0x66U & 0x3fff) + 0x70000),uVar5);
      *(undefined2 *)((uint3)(sVar2 + 0x66U & 0x3fff) + 0x70000) = uVar5;
    }
  }
  return;
}


/* ---- disassembly ----
0c39ac  mov [-r0],r9
0c39ae  mov [-r0],r8
0c39b0  mov [-r0],r6
0c39b2  mov r8,0xf5ec
0c39b6  jb 0xfd60.0xf,0x0c39be
0c39ba  jmpa cc_UC,0x0c3b68
0c39be  LAB_0c39be: jb 0xfd44.0x3,0x0c3a00
0c39c2  mov r12,0xe45c
0c39c6  cmp r12,0x7a6
0c39ca  jmpr cc_ULE,0x0c3a00
0c39cc  mov r13,[r8+#0x10e]
0c39d0  cmp r13,#0x4
0c39d2  jmpr cc_NE,0x0c3a00
0c39d4  mov r13,[r8+#0x98]
0c39d8  cmp r13,0x87c
0c39dc  jmpr cc_ULE,0x0c39e2
0c39de  jb 0xfdba.0x0,0x0c3a00
0c39e2  LAB_0c39e2: mov r9,[r8+#0x66]
0c39e6  cmp r9,0x61c
0c39ea  jmpr cc_UGT,0x0c39fc
0c39ec  mov r9,[r8+#0x64]
0c39f0  cmp r9,#0x0
0c39f2  jmpr cc_UGT,0x0c39fc
0c39f4  movb RL6,[r8+#0x62]
0c39f8  cmpb RL6,#0x0
0c39fa  jmpr cc_ULE,0x0c3a00
0c39fc  LAB_0c39fc: bset 0xfdba.0x1
0c39fe  jmpr cc_UC,0x0c3a08
0c3a00  LAB_0c3a00: bclr 0xfdba.0x1
0c3a02  mov r9,#0x0
0c3a04  mov [r8+#0x64],r9
0c3a08  LAB_0c3a08: jnb 0xfdbe.0x5,0x0c3a38
0c3a0c  jb 0xfdba.0x2,0x0c3a1a
0c3a10  bset 0xfdba.0x2
0c3a12  bclr 0xfdba.0x0
0c3a14  movb RL6,#0x0
0c3a16  movb [r8+#0x62],RL6
0c3a1a  LAB_0c3a1a: mov r12,0xd6e4
0c3a1e  mov r13,#0x198
0c3a22  calls 0x0a4b74
0c3a26  mov r13,r4
0c3a28  mov r12,[r8+#0x66]
0c3a2c  calls 0x0a42e6
0c3a30  mov [r8+#0x66],r4
0c3a34  jmpa cc_UC,0x0c3b68
0c3a38  LAB_0c3a38: jnb 0xfdba.0x2,0x0c3aa8
0c3a3c  bclr 0xfdba.0x2
0c3a3e  jnb 0xfdba.0x1,0x0c3aa2
0c3a42  mov r12,#0x103e
0c3a46  mov r13,#0x1c
0c3a4a  mov r14,[r8+#0x66]
0c3a4e  calls 0x0a30b6
0c3a52  mov r12,#0x1b5c
0c3a56  mov r13,#0x1c
0c3a5a  calls 0x0a31a0
0c3a5e  mov r9,r4
0c3a60  mov r12,#0xa8e
0c3a64  mov r13,#0x1c
0c3a68  movb RL6,[r8+#0x16c]
0c3a6c  movbz r14,RL6
0c3a6e  calls 0x0a3002
0c3a72  mov r12,#0x316f
0c3a76  mov r13,#0x1c
0c3a7a  calls 0x0a3168
0c3a7e  movbz r13,RL4
0c3a80  mov r12,r9
0c3a82  calls 0x0a4b1a
0c3a86  mov r12,r4
0c3a88  mov r13,[r8+#0x64]
0c3a8c  calls 0x0a42e6
0c3a90  mov r9,r4
0c3a92  mov r12,r9
0c3a94  mov r13,#0x1
0c3a96  mov r14,0x60c
0c3a9a  calls 0x0a478a
0c3a9e  mov [r8+#0x64],r4
0c3aa2  LAB_0c3aa2: mov r9,#0x0
0c3aa4  mov [r8+#0x66],r9
0c3aa8  LAB_0c3aa8: jnb 0xfd80.0x8,0x0c3b60
0c3aac  jnb 0xfdba.0x1,0x0c3b60
0c3ab0  movb RL6,0xcbba
0c3ab4  cmpb RL6,#0x2
0c3ab6  jmpr cc_NE,0x0c3ac4
0c3ab8  jnb 0xfd72.0x8,0x0c3ac4
0c3abc  movb RL1,0x48e
0c3ac0  jmpa cc_NE,0x0c3b60
0c3ac4  LAB_0c3ac4: bset 0xfdba.0x0
0c3ac6  mov r6,r8
0c3ac8  add r6,#0x64
0c3acc  mov r9,[r6]
0c3ace  cmp r9,#0x0
0c3ad0  jmpr cc_ULE,0x0c3b24
0c3ad2  mov r12,0xd6e4
0c3ad6  mov r13,#0x198
0c3ada  calls 0x0a4b74
0c3ade  mov r12,r4
0c3ae0  movb RL1,[r8+#0x62]
0c3ae4  movbz r13,RL1
0c3ae6  add r13,#0x800
0c3aea  mov r14,#0xc
0c3aec  calls 0x0a4b52
0c3af0  mov r9,r4
0c3af2  mov r12,[r6]
0c3af4  cmp r9,#0x1
0c3af6  jmpr cc_ULE,0x0c3afc
0c3af8  mov r13,r9
0c3afa  jmpr cc_UC,0x0c3afe
0c3afc  LAB_0c3afc: mov r13,#0x1
0c3afe  LAB_0c3afe: calls 0x0a4eb2
0c3b02  mov [r6],r4
0c3b04  mov r12,#0x102a
0c3b08  mov r13,#0x1c
0c3b0c  mov r14,0xd6e4
0c3b10  calls 0x0a30b6
0c3b14  mov r12,#0x35ce
0c3b18  mov r13,#0x1c
0c3b1c  calls 0x0a3168
0c3b20  movb RL6,RL4
0c3b22  jmpr cc_UC,0x0c3b26
0c3b24  LAB_0c3b24: movb RL6,#0x0
0c3b26  LAB_0c3b26: mov r9,r8
0c3b28  add r9,#0x62
0c3b2c  movb RL1,[r9]
0c3b2e  cmpb RL1,RL6
0c3b30  jmpr cc_ULE,0x0c3b48
0c3b32  movb RL1,[r9]
0c3b34  movbz r12,RL1
0c3b36  movbz r13,0x3a8
0c3b3a  calls 0x0a4e94
0c3b3e  movb [r9],RL4
0c3b40  movb RL1,[r9]
0c3b42  cmpb RL1,RL6
0c3b44  jmpr cc_NC,0x0c3b68
0c3b46  jmpr cc_UC,0x0c3b5c
0c3b48  LAB_0c3b48: movb RL1,[r9]
0c3b4a  movbz r12,RL1
0c3b4c  movbz r13,0x3a9
0c3b50  calls 0x0a42ce
0c3b54  movb [r9],RL4
0c3b56  movb RL1,[r9]
0c3b58  cmpb RL1,RL6
0c3b5a  jmpr cc_ULE,0x0c3b68
0c3b5c  LAB_0c3b5c: movb [r9],RL6
0c3b5e  jmpr cc_UC,0x0c3b68
0c3b60  LAB_0c3b60: bclr 0xfdba.0x0
0c3b62  movb RL6,#0x0
0c3b64  movb [r8+#0x62],RL6
0c3b68  LAB_0c3b68: mov r6,[r0+]
0c3b6a  mov r8,[r0+]
0c3b6c  mov r9,[r0+]
0c3b6e  rets
*/
