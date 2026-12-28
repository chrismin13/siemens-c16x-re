// lam_cl_ctrl_step @ 0c2a00  (394 bytes)

/* task 0x26: computes asymmetric PI clamp limits (+0x0C/+0x0E) keeping LTFT+STFT within ±25 % warm
   (-10 %/-15 % cold) or [-5 %, +10 %] during initial swing (0xFDB6.7); calls lam_cl_pi_regulator
   (0c30ae) or lam_cl_pi_reset (0c347a); handles evap_trim_stable snapshot at delay==1 */

void lam_cl_ctrl_step(void)

{
  ushort uVar1;
  short sVar2;
  short sVar3;
  undefined2 uVar4;
  
  sVar2 = v_lam_obj_ptr;
  uVar1 = v_lam_obj_ptr + 0x68;
  if (((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 1) == 0) && ((v_lam_cl_flags & 1) != 0)) {
    v_lam_cl_flags = v_lam_cl_flags | 0x80;
  }
  else {
    v_lam_cl_flags = v_lam_cl_flags & 0xff7f;
  }
  if ((((v_lam_cl_flags & 0x80) != 0) && ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 8) != 0)
      ) && ((*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 4) == 0)) {
    v_lam_cl_flags = v_lam_cl_flags & 0xff7f;
  }
  uVar1 = v_lam_obj_ptr + 0x10;
  if (*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) == 0) {
    if ((v_lam_cl_flags & 0x80) != 0) {
      *(undefined2 *)((uint3)(v_lam_obj_ptr + 0xcU & 0x3fff) + 0x70000) = c_lam_pi_init_lo_lim;
LAB_0c2aea:
      *(undefined2 *)((uint3)(sVar2 + 0xeU & 0x3fff) + 0x70000) = c_lam_pi_init_hi_lim;
      goto LAB_0c2b34;
    }
    lib_axis_set_a_u8(0xda4,0x1c,v_ect);
    sVar3 = lib_split1d_u16(0xa2c,0x1f);
    *(short *)((uint3)(sVar2 + 0xcU & 0x3fff) + 0x70000) = sVar3 + -0x8000;
  }
  else {
    if (0 < *(short *)((uint3)(uVar1 & 0x3fff) + 0x70000)) {
      if ((v_lam_cl_flags & 0x80) == 0) {
        lib_axis_set_a_u8(0xda4,0x1c,v_ect);
        sVar3 = lib_split1d_u16(0xa2c,0x1f);
        *(short *)((uint3)(sVar2 + 0xcU & 0x3fff) + 0x70000) = sVar3 + -0x8000;
        sVar3 = lib_split1d_u16(0xa24,0x1f);
        uVar4 = lib_sub_sat_s16(sVar3 + -0x8000,*(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000));
        *(undefined2 *)((uint3)(sVar2 + 0xeU & 0x3fff) + 0x70000) = uVar4;
      }
      else {
        *(undefined2 *)((uint3)(v_lam_obj_ptr + 0xcU & 0x3fff) + 0x70000) = c_lam_pi_init_lo_lim;
        uVar4 = lib_sub_sat_s16(c_lam_pi_init_hi_lim,
                                *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000));
        *(undefined2 *)((uint3)(sVar2 + 0xeU & 0x3fff) + 0x70000) = uVar4;
      }
      goto LAB_0c2b34;
    }
    if ((v_lam_cl_flags & 0x80) != 0) {
      uVar4 = lib_sub_sat_s16(c_lam_pi_init_lo_lim,
                              *(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000));
      *(undefined2 *)((uint3)(sVar2 + 0xcU & 0x3fff) + 0x70000) = uVar4;
      goto LAB_0c2aea;
    }
    lib_axis_set_a_u8(0xda4,0x1c,v_ect);
    sVar3 = lib_split1d_u16(0xa2c,0x1f);
    uVar4 = lib_sub_sat_s16(sVar3 + -0x8000,*(undefined2 *)((uint3)(uVar1 & 0x3fff) + 0x70000));
    *(undefined2 *)((uint3)(sVar2 + 0xcU & 0x3fff) + 0x70000) = uVar4;
  }
  sVar3 = lib_split1d_u16(0xa24,0x1f);
  *(short *)((uint3)(sVar2 + 0xeU & 0x3fff) + 0x70000) = sVar3 + -0x8000;
LAB_0c2b34:
  if ((v_lam_cl_flags & 1) == 0) {
    lam_cl_pi_reset(sVar2);
  }
  else {
    lam_cl_pi_regulator(sVar2);
  }
  uVar1 = sVar2 + 0x30;
  if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\x01') {
    evap_trim_stable();
    if ((v_mon_faults_c & 0x10) == 0) {
      *(undefined2 *)((uint3)(sVar2 + 0x36U & 0x3fff) + 0x70000) =
           *(undefined2 *)((uint3)(sVar2 + 8U & 0x3fff) + 0x70000);
    }
    if ((v_mon_faults_c & 0x20) == 0) {
      *(undefined1 *)((uint3)(sVar2 + 0x38U & 0x3fff) + 0x70000) = v_air_charge_pred._1_1_;
      *(undefined2 *)((uint3)(sVar2 + 0x3aU & 0x3fff) + 0x70000) = v_rpm;
    }
  }
  if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) != '\0') {
    *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) = *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) + -1
    ;
  }
  return;
}


/* ---- disassembly ----
0c2a00  mov [-r0],r9
0c2a02  mov [-r0],r8
0c2a04  mov r8,0xf5ec
0c2a08  mov r12,r8
0c2a0a  add r12,#0x68
0c2a0e  mov r13,[r12]
0c2a10  jb r13.0x0,0x0c2a1c
0c2a14  jnb 0xfdb6.0x0,0x0c2a1c
0c2a18  bset 0xfdb6.0x7
0c2a1a  jmpr cc_UC,0x0c2a1e
0c2a1c  LAB_0c2a1c: bclr 0xfdb6.0x7
0c2a1e  LAB_0c2a1e: jnb 0xfdb6.0x7,0x0c2a30
0c2a22  mov r9,[r12]
0c2a24  jnb r9.0x3,0x0c2a30
0c2a28  mov r9,[r12]
0c2a2a  jb r9.0x2,0x0c2a30
0c2a2e  bclr 0xfdb6.0x7
0c2a30  LAB_0c2a30: mov r9,r8
0c2a32  add r9,#0x10
0c2a36  mov r12,[r9]
0c2a38  jmpr cc_NE,0x0c2a72
0c2a3a  jnb 0xfdb6.0x7,0x0c2a4a
0c2a3e  mov r9,0x926
0c2a42  mov [r8+#0xc],r9
0c2a46  jmpa cc_UC,0x0c2aea
0c2a4a  LAB_0c2a4a: mov r12,#0xda4
0c2a4e  mov r13,#0x1c
0c2a52  movbz r14,0xcb55
0c2a56  calls 0x0a3002
0c2a5a  mov r12,#0xa2c
0c2a5e  mov r13,#0x1f
0c2a62  calls 0x0a31a0
0c2a66  add r4,#0x8000
0c2a6a  mov [r8+#0xc],r4
0c2a6e  jmpa cc_UC,0x0c2b20
0c2a72  LAB_0c2a72: mov r12,[r9]
0c2a74  cmp r12,#0x0
0c2a76  jmpr cc_SLE,0x0c2ad8
0c2a78  jnb 0xfdb6.0x7,0x0c2a96
0c2a7c  mov r12,0x926
0c2a80  mov [r8+#0xc],r12
0c2a84  mov r12,0x924
0c2a88  mov r13,[r9]
0c2a8a  calls 0x0a4e2a
0c2a8e  mov [r8+#0xe],r4
0c2a92  jmpa cc_UC,0x0c2b34
0c2a96  LAB_0c2a96: mov r12,#0xda4
0c2a9a  mov r13,#0x1c
0c2a9e  movbz r14,0xcb55
0c2aa2  calls 0x0a3002
0c2aa6  mov r12,#0xa2c
0c2aaa  mov r13,#0x1f
0c2aae  calls 0x0a31a0
0c2ab2  add r4,#0x8000
0c2ab6  mov [r8+#0xc],r4
0c2aba  mov r12,#0xa24
0c2abe  mov r13,#0x1f
0c2ac2  calls 0x0a31a0
0c2ac6  mov r12,r4
0c2ac8  add r12,#0x8000
0c2acc  mov r13,[r9]
0c2ace  calls 0x0a4e2a
0c2ad2  mov [r8+#0xe],r4
0c2ad6  jmpr cc_UC,0x0c2b34
0c2ad8  LAB_0c2ad8: jnb 0xfdb6.0x7,0x0c2af4
0c2adc  mov r12,0x926
0c2ae0  mov r13,[r9]
0c2ae2  calls 0x0a4e2a
0c2ae6  mov [r8+#0xc],r4
0c2aea  LAB_0c2aea: mov r9,0x924
0c2aee  mov [r8+#0xe],r9
0c2af2  jmpr cc_UC,0x0c2b34
0c2af4  LAB_0c2af4: mov r12,#0xda4
0c2af8  mov r13,#0x1c
0c2afc  movbz r14,0xcb55
0c2b00  calls 0x0a3002
0c2b04  mov r12,#0xa2c
0c2b08  mov r13,#0x1f
0c2b0c  calls 0x0a31a0
0c2b10  mov r12,r4
0c2b12  add r12,#0x8000
0c2b16  mov r13,[r9]
0c2b18  calls 0x0a4e2a
0c2b1c  mov [r8+#0xc],r4
0c2b20  LAB_0c2b20: mov r12,#0xa24
0c2b24  mov r13,#0x1f
0c2b28  calls 0x0a31a0
0c2b2c  add r4,#0x8000
0c2b30  mov [r8+#0xe],r4
0c2b34  LAB_0c2b34: jnb 0xfdb6.0x0,0x0c2b40
0c2b38  mov r12,r8
0c2b3a  calls 0x0c30ae
0c2b3e  jmpr cc_UC,0x0c2b46
0c2b40  LAB_0c2b40: mov r12,r8
0c2b42  calla cc_UC,0x0c347a
0c2b46  LAB_0c2b46: mov r12,r8
0c2b48  add r12,#0x30
0c2b4c  movb RL1,[r12]
0c2b4e  cmpb RL1,#0x1
0c2b50  jmpr cc_NE,0x0c2b7a
0c2b52  mov r9,r12
0c2b54  calls 0x0acb40
0c2b58  mov r12,r9
0c2b5a  jb 0xfd28.0x4,0x0c2b66
0c2b5e  mov r9,[r8+#0x8]
0c2b62  mov [r8+#0x36],r9
0c2b66  LAB_0c2b66: jb 0xfd28.0x5,0x0c2b7a
0c2b6a  movb RL1,0xd6df
0c2b6e  movb [r8+#0x38],RL1
0c2b72  mov r9,0xe15a
0c2b76  mov [r8+#0x3a],r9
0c2b7a  LAB_0c2b7a: movb RL1,[r12]
0c2b7c  jmpr cc_EQ,0x0c2b84
0c2b7e  movb RL1,[r12]
0c2b80  subb RL1,#0x1
0c2b82  movb [r12],RL1
0c2b84  LAB_0c2b84: mov r8,[r0+]
0c2b86  mov r9,[r0+]
0c2b88  rets
*/
