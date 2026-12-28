// mon_ext_tq_check @ 0a5a72  (1326 bytes)

/* WARNING: Removing unreachable block (ram,0x0a5ed4) */
/* WARNING: Removing unreachable block (ram,0x0a5e0c) */
/* WARNING: Removing unreachable block (ram,0x0a5d6a) */
/* WARNING: Removing unreachable block (ram,0x0a5c54) */
/* WARNING: Removing unreachable block (ram,0x0a5b90) */
/* WARNING: Removing unreachable block (ram,0x0a5ae2) */
/* WARNING: Removing unreachable block (ram,0x0a5afc) */
/* WARNING: Removing unreachable block (ram,0x0a5b28) */
/* WARNING: Removing unreachable block (ram,0x0a5b32) */
/* WARNING: Removing unreachable block (ram,0x0a5bf6) */
/* WARNING: Removing unreachable block (ram,0x0a5c7a) */
/* WARNING: Removing unreachable block (ram,0x0a5d84) */
/* WARNING: Removing unreachable block (ram,0x0a5db0) */
/* WARNING: Removing unreachable block (ram,0x0a5dba) */
/* WARNING: Removing unreachable block (ram,0x0a5e76) */
/* WARNING: Removing unreachable block (ram,0x0a5efa) */
/* WARNING: Removing unreachable block (ram,0x0a5f16) */
/* WARNING: Removing unreachable block (ram,0x0a5f28) */
/* WARNING: Removing unreachable block (ram,0x0a5cd8) */
/* WARNING: Removing unreachable block (ram,0x0a5c96) */
/* WARNING: Removing unreachable block (ram,0x0a5ca8) */
/* WARNING: Removing unreachable block (ram,0x0a5f58) */
/* every 10 ms: checks CAN torque-increase requests ESP/MSR (0xD15C/E, alive 0xD166, chk 0xD168,
   timeout 0x73A42, err 0x73A21, step/lim 0x73A07/0x73A16 -> 0xFD36.8 sub-code 7) and TCU (0xD13A/C,
   alive 0xD142, chk 0xD144, timeout 0x73A40, err 0x73A02, step/lim 0x73A05/0x73A14 -> 0xFD36.9
   sub-code 15); gated by battery 0xCD3A > 0x73A57 (10.6 V) */

void mon_ext_tq_check(void)

{
  byte bVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  byte bVar5;
  
  bVar1 = v_ubatt;
  DAT_00cf04 = DAT_00cf04 + '\x05';
  if ((v_can_rx_flags & 1) != 0) {
    if (DAT_00c79c != (byte)~DAT_00c7a1) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (DAT_00c79b != (byte)~DAT_00c7a0) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    bVar4 = DAT_00c7b0;
    bVar5 = c_mon_esp_timeout;
    if ((DAT_00c79c == DAT_00c7b0) && (bVar4 = DAT_00c79c, bVar5 = DAT_00c79b, DAT_00c79b != 0)) {
      bVar5 = DAT_00c79b - 1;
    }
    DAT_00c7a1 = ~bVar4;
    DAT_00c7a0 = ~bVar5;
    uVar2 = (v_mon_faults_cpl & 0x4000) >> 0xe ^ 1;
    PSW = PSW & 0xffbf | uVar2 << 6;
    if ((bool)(((byte)(v_can_flags >> 8) & 4) >> 2 ^ (byte)uVar2)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    DAT_00c79b = bVar5;
    DAT_00c79c = bVar4;
    if ((byte)-(char)DAT_00d166 == (byte)(DAT_00c7b0 + (char)DAT_00d168)) {
      v_can_flags = v_can_flags & 0xfbff;
      v_mon_faults_cpl = v_mon_faults_cpl | 0x4000;
    }
    else {
      v_can_flags = v_can_flags | 0x400;
      v_mon_faults_cpl = v_mon_faults_cpl & 0xbfff;
    }
  }
  if ((v_mon_enable & 0x40) == 0) {
    if (v_mon_esp_tq_inc != (byte)~DAT_00c79d) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar2 = (v_mon_faults_cpl & 0x2000) >> 0xd ^ 1;
    PSW = PSW & 0xffbf | uVar2 << 6;
    if ((bool)((byte)(v_can_flags >> 8) & 1 ^ (byte)uVar2)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (DAT_00c797 != (byte)~DAT_00c79e) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
  }
  else {
    if (v_mon_esp_tq_inc != (byte)~DAT_00c79d) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar2 = lib_s16_max0(v_esp_tq_inc_fast);
    uVar3 = lib_s16_max0(v_esp_tq_inc_slow);
    if (uVar3 < uVar2) {
      v_mon_esp_tq_inc = lib_u16_to_u8_sat(uVar2 >> 6);
    }
    else {
      v_mon_esp_tq_inc = lib_u16_to_u8_sat(uVar3 >> 6);
    }
    DAT_00c79d = ~v_mon_esp_tq_inc;
    if (DAT_00c79b != (byte)~DAT_00c7a0) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar3 = (v_mon_faults_cpl & 0x2000) >> 0xd ^ 1;
    uVar2 = PSW & 0xffbf;
    PSW = uVar2 | uVar3 << 6;
    bVar4 = (byte)(v_can_flags >> 8);
    if ((bool)(bVar4 & 1 ^ (byte)uVar3)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (DAT_00c797 != (byte)~DAT_00c79e) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if ((DAT_00fd74 & 1) == 0) {
      if (DAT_00c797 == 0) {
        v_mon_esp_tq_inc = 0;
        DAT_00c79d = 0xff;
      }
      else {
        DAT_00c797 = DAT_00c797 - 1;
        DAT_00c79e = ~DAT_00c797;
      }
      if (DAT_00c79a != (byte)~DAT_00c79f) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      if (DAT_00c79a <= c_mon_esp_err_thr) {
        DAT_00c79a = 0;
        DAT_00c79f = 0xff;
      }
    }
    else if ((v_can_flags & 0x100) == 0) {
      DAT_00c797 = c_mon_esp_alive_max;
      DAT_00c79e = ~c_mon_esp_alive_max;
      uVar3 = (v_mon_faults_cpl & 0x4000) >> 0xe ^ 1;
      PSW = uVar2 | uVar3 << 6;
      if ((bool)((bVar4 & 4) >> 2 ^ (byte)uVar3)) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      if ((((((v_can_rx_flags & 0x100) == 0) && ((v_can_rx_flags & 0x200) == 0)) ||
           ((v_can_flags & 0x400) != 0)) || (((v_drv_misc_flags & 1) != 0 || (DAT_00c79b == 0)))) ||
         ((((v_flt_active_50 & 0x100) != 0 || ((v_flt_active_50 & 0x40) != 0)) ||
          ((c_mon_ext_tq_ubatt_min < bVar1 && ((v_flt_active_50 & 4) != 0)))))) {
        mon_cnt_inc(0xc79a,0xc79f,c_mon_esp_step,c_mon_esp_limit);
        if ((PSW & 0x40) != 0) {
          v_can_flags = v_can_flags | 0x100;
          v_mon_faults_cpl = v_mon_faults_cpl & 0xdfff;
        }
      }
      else {
        mon_cnt_dec(0xc79a,0xc79f);
      }
    }
    else {
      v_mon_esp_tq_inc = 0;
      DAT_00c79d = 0xff;
    }
  }
  if ((v_can_flags & 0x8000) != 0) {
    if (DAT_00c7a6 != (byte)~DAT_00c7a9) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (DAT_00c7a5 != (byte)~DAT_00c7a8) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    bVar4 = DAT_00c782;
    bVar5 = c_mon_tcu_timeout;
    if ((DAT_00c7a6 == DAT_00c782) && (bVar4 = DAT_00c7a6, bVar5 = DAT_00c7a5, DAT_00c7a5 != 0)) {
      bVar5 = DAT_00c7a5 - 1;
    }
    DAT_00c7a9 = ~bVar4;
    DAT_00c7a8 = ~bVar5;
    uVar2 = v_mon_faults_cpl2 & 1 ^ 1;
    PSW = PSW & 0xffbf | uVar2 << 6;
    if ((bool)(((byte)(v_can_flags >> 8) & 8) >> 3 ^ (byte)uVar2)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    DAT_00c7a5 = bVar5;
    DAT_00c7a6 = bVar4;
    if ((byte)-(char)DAT_00d142 == (byte)(DAT_00c782 + (char)DAT_00d144)) {
      v_can_flags = v_can_flags & 0xf7ff;
      v_mon_faults_cpl2 = v_mon_faults_cpl2 | 1;
    }
    else {
      v_can_flags = v_can_flags | 0x800;
      v_mon_faults_cpl2 = v_mon_faults_cpl2 & 0xfffe;
    }
  }
  if ((v_mon_enable & 0x40) == 0) {
    if (v_mon_tcu_tq_inc != (byte)~DAT_00c7a2) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar2 = v_mon_faults_cpl >> 0xf ^ 1;
    PSW = PSW & 0xffbf | uVar2 << 6;
    if ((bool)(((byte)(v_can_flags >> 8) & 2) >> 1 ^ (byte)uVar2)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (DAT_00c799 != (byte)~DAT_00c7a3) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
  }
  else {
    if (v_mon_tcu_tq_inc != (byte)~DAT_00c7a2) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar2 = lib_s16_max0(DAT_00d13c);
    uVar3 = lib_s16_max0(DAT_00d13a);
    if (uVar3 < uVar2) {
      v_mon_tcu_tq_inc = (byte)(uVar2 >> 6);
    }
    else {
      v_mon_tcu_tq_inc = (byte)(uVar3 >> 6);
    }
    DAT_00c7a2 = ~v_mon_tcu_tq_inc;
    if (DAT_00c7a5 != (byte)~DAT_00c7a8) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    uVar3 = v_mon_faults_cpl >> 0xf ^ 1;
    uVar2 = PSW & 0xffbf;
    PSW = uVar2 | uVar3 << 6;
    bVar4 = (byte)(v_can_flags >> 8);
    if ((bool)((bVar4 & 2) >> 1 ^ (byte)uVar3)) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (DAT_00c799 != (byte)~DAT_00c7a3) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (((v_tq_interv_flags & 0x400) == 0) || ((v_tq_interv_flags & 0x200) == 0)) {
      if (DAT_00c799 == 0) {
        v_mon_tcu_tq_inc = 0;
        DAT_00c7a2 = 0xff;
      }
      else {
        DAT_00c799 = DAT_00c799 - 1;
        DAT_00c7a3 = ~DAT_00c799;
      }
      if (DAT_00c7a4 != (byte)~DAT_00c7a7) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      if (DAT_00c7a4 <= c_mon_tcu_err_thr) {
        DAT_00c7a4 = 0;
        DAT_00c7a7 = 0xff;
      }
    }
    else if ((v_can_flags & 0x200) == 0) {
      DAT_00c799 = c_mon_tcu_alive_max;
      DAT_00c7a3 = ~c_mon_tcu_alive_max;
      uVar3 = v_mon_faults_cpl2 & 1 ^ 1;
      PSW = uVar2 | uVar3 << 6;
      if ((bool)((bVar4 & 8) >> 3 ^ (byte)uVar3)) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      if ((((((DAT_00fd30 & 0x1000) == 0) && ((v_can_flags & 0x800) == 0)) && (DAT_00c7a5 != 0)) &&
          ((((DAT_00fd2e & 0x800) != 0 || ((DAT_00fd2e & 0x1000) != 0)) &&
           (((v_flt_active_50 & 0x80) == 0 && ((v_flt_active_50 & 0x10) == 0)))))) &&
         ((bVar1 <= c_mon_ext_tq_ubatt_min || ((v_flt_active_50 & 4) == 0)))) {
        mon_cnt_dec(0xc7a4,0xc7a7);
      }
      else {
        mon_cnt_inc(0xc7a4,0xc7a7,c_mon_tcu_step,c_mon_tcu_limit);
        if ((PSW & 0x40) != 0) {
          v_can_flags = v_can_flags | 0x200;
          v_mon_faults_cpl = v_mon_faults_cpl & 0x7fff;
        }
      }
    }
    else {
      v_mon_tcu_tq_inc = 0;
      DAT_00c7a2 = 0xff;
    }
  }
  DAT_00cf04 = DAT_00cf04 << 1;
  return;
}


/* ---- disassembly ----
0a5a72  mov [-r0],r9
0a5a74  mov [-r0],r8
0a5a76  mov [-r0],r7
0a5a78  mov [-r0],r6
0a5a7a  movb RL1,#0x5
0a5a7c  addb 0xcf04,RL1
0a5a80  movb RL7,0xcd3a
0a5a84  jnb 0xfd38.0x0,0x0a5b36
0a5a88  movbz r8,0xc79c
0a5a8c  movb RL2,0xc79c
0a5a90  movb RL3,0xc7a1
0a5a94  cplb RL3
0a5a96  cmpb RL2,RL3
0a5a98  jmpr cc_EQ,0x0a5a9e
0a5a9a  bset 0xfd94.0x7
0a5a9c  bclr 0xfdfe.0xb
0a5a9e  LAB_0a5a9e: movbz r9,0xc79b
0a5aa2  movb RL6,0xc79b
0a5aa6  movb RL1,0xc7a0
0a5aaa  cplb RL1
0a5aac  cmpb RL6,RL1
0a5aae  jmpr cc_EQ,0x0a5ab4
0a5ab0  bset 0xfd94.0x7
0a5ab2  bclr 0xfdfe.0xb
0a5ab4  LAB_0a5ab4: movb RL6,0xc7b0
0a5ab8  movbz r12,RL6
0a5aba  cmp r8,r12
0a5abc  jmpr cc_EQ,0x0a5ac6
0a5abe  movbz r9,0x3a42
0a5ac2  movbz r8,RL6
0a5ac4  jmpr cc_UC,0x0a5acc
0a5ac6  LAB_0a5ac6: cmp r9,#0x0
0a5ac8  jmpr cc_EQ,0x0a5acc
0a5aca  sub r9,#0x1
0a5acc  LAB_0a5acc: mov r1,r8
0a5ace  movb 0xc79c,RL1
0a5ad2  mov r1,r8
0a5ad4  cplb RL1
0a5ad6  movb 0xc7a1,RL1
0a5ada  mov r2,r8
0a5adc  cmpb RL2,0xc79c
0a5ae0  jmpr cc_EQ,0x0a5ae6
0a5ae2  bset 0xfd94.0x7
0a5ae4  bclr 0xfdfe.0xb
0a5ae6  LAB_0a5ae6: mov r1,r9
0a5ae8  movb 0xc79b,RL1
0a5aec  mov r1,r9
0a5aee  cplb RL1
0a5af0  movb 0xc7a0,RL1
0a5af4  mov r2,r9
0a5af6  cmpb RL2,0xc79b
0a5afa  jmpr cc_EQ,0x0a5b00
0a5afc  bset 0xfd94.0x7
0a5afe  bclr 0xfdfe.0xb
0a5b00  LAB_0a5b00: bmovn 0xff10.0x6,0xfdfa.0xe
0a5b04  bcmp 0xfd36.0xa,0xff10.0x6
0a5b08  jmpr cc_NN,0x0a5b0e
0a5b0a  bset 0xfd94.0x7
0a5b0c  bclr 0xfdfe.0xb
0a5b0e  LAB_0a5b0e: movbz r8,RL6
0a5b10  add r8,0xd168
0a5b14  neg r8
0a5b16  mov r6,r8
0a5b18  movb RL1,0xd166
0a5b1c  cmpb RL6,RL1
0a5b1e  jmpr cc_EQ,0x0a5b2a
0a5b20  bset 0xfd36.0xa
0a5b22  bclr 0xfdfa.0xe
0a5b24  jb 0xfd36.0xa,0x0a5b36
0a5b28  jmpr cc_UC,0x0a5b32
0a5b2a  LAB_0a5b2a: bclr 0xfd36.0xa
0a5b2c  bset 0xfdfa.0xe
0a5b2e  jnb 0xfd36.0xa,0x0a5b36
0a5b32  LAB_0a5b32: bset 0xfd94.0x7
0a5b34  bclr 0xfdfe.0xb
0a5b36  LAB_0a5b36: jb 0xfd5c.0x6,0x0a5b3e
0a5b3a  jmpa cc_UC,0x0a5cda
0a5b3e  LAB_0a5b3e: movb RL6,0xc796
0a5b42  movb RL1,0xc79d
0a5b46  cplb RL1
0a5b48  cmpb RL6,RL1
0a5b4a  jmpr cc_EQ,0x0a5b50
0a5b4c  bset 0xfd94.0x7
0a5b4e  bclr 0xfdfe.0xb
0a5b50  LAB_0a5b50: mov r12,0xd15c
0a5b54  calls 0x0a4ca2
0a5b58  mov r8,r4
0a5b5a  mov r12,0xd15e
0a5b5e  calls 0x0a4ca2
0a5b62  mov r9,r4
0a5b64  cmp r8,r9
0a5b66  jmpr cc_ULE,0x0a5b74
0a5b68  mov r12,r8
0a5b6a  shr r12,#0x6
0a5b6c  calls 0x0a4c94
0a5b70  movb RL6,RL4
0a5b72  jmpr cc_UC,0x0a5b7e
0a5b74  LAB_0a5b74: mov r12,r9
0a5b76  shr r12,#0x6
0a5b78  calls 0x0a4c94
0a5b7c  movb RL6,RL4
0a5b7e  LAB_0a5b7e: movb 0xc796,RL6
0a5b82  movb RL1,RL6
0a5b84  cplb RL1
0a5b86  movb 0xc79d,RL1
0a5b8a  cmpb RL6,0xc796
0a5b8e  jmpr cc_EQ,0x0a5b94
0a5b90  bset 0xfd94.0x7
0a5b92  bclr 0xfdfe.0xb
0a5b94  LAB_0a5b94: movbz r8,0xc79b
0a5b98  movb RL6,0xc79b
0a5b9c  movb RL1,0xc7a0
0a5ba0  cplb RL1
0a5ba2  cmpb RL6,RL1
0a5ba4  jmpr cc_EQ,0x0a5baa
0a5ba6  bset 0xfd94.0x7
0a5ba8  bclr 0xfdfe.0xb
0a5baa  LAB_0a5baa: mov r9,#0x0
0a5bac  bmov r9.0x0,0xfd36.0x8
0a5bb0  bmovn 0xff10.0x6,0xfdfa.0xd
0a5bb4  bcmp 0xfd36.0x8,0xff10.0x6
0a5bb8  jmpr cc_NN,0x0a5bbe
0a5bba  bset 0xfd94.0x7
0a5bbc  bclr 0xfdfe.0xb
0a5bbe  LAB_0a5bbe: movb RL6,0xc797
0a5bc2  movb RL1,0xc797
0a5bc6  movb RL2,0xc79e
0a5bca  cplb RL2
0a5bcc  cmpb RL1,RL2
0a5bce  jmpr cc_EQ,0x0a5bd4
0a5bd0  bset 0xfd94.0x7
0a5bd2  bclr 0xfdfe.0xb
0a5bd4  LAB_0a5bd4: jnb 0xfd74.0x0,0x0a5c7e
0a5bd8  cmp r9,#0x0
0a5bda  jmpa cc_NE,0x0a5c68
0a5bde  movb RL6,0x3a43
0a5be2  movb 0xc797,RL6
0a5be6  cplb RL6
0a5be8  movb 0xc79e,RL6
0a5bec  movb RL1,0xc797
0a5bf0  cmpb RL1,0x3a43
0a5bf4  jmpr cc_EQ,0x0a5bfa
0a5bf6  bset 0xfd94.0x7
0a5bf8  bclr 0xfdfe.0xb
0a5bfa  LAB_0a5bfa: mov r9,#0x0
0a5bfc  bmov r9.0x0,0xfd36.0xa
0a5c00  bmovn 0xff10.0x6,0xfdfa.0xe
0a5c04  bcmp 0xfd36.0xa,0xff10.0x6
0a5c08  jmpr cc_NN,0x0a5c0e
0a5c0a  bset 0xfd94.0x7
0a5c0c  bclr 0xfdfe.0xb
0a5c0e  caseD_15: jb 0xfd38.0x8,0x0a5c16
0a5c12  jnb 0xfd38.0x9,0x0a5c34
0a5c16  LAB_0a5c16: cmp r9,#0x0
0a5c18  jmpr cc_NE,0x0a5c34
0a5c1a  jb 0xfd3a.0x0,0x0a5c34
0a5c1e  cmp r8,#0x0
0a5c20  jmpr cc_EQ,0x0a5c34
0a5c22  jb 0xfda8.0x8,0x0a5c34
0a5c26  jb 0xfda8.0x6,0x0a5c34
0a5c2a  cmpb RL7,0x3a57
0a5c2e  jmpr cc_ULE,0x0a5c58
0a5c30  jnb 0xfda8.0x2,0x0a5c58
0a5c34  LAB_0a5c34: mov r12,#0xc79a
0a5c38  mov r13,#0xc79f
0a5c3c  movbz r14,0x3a07
0a5c40  movbz r15,0x3a16
0a5c44  calls 0x0a4f16
0a5c48  jnb 0xff10.0x6,0x0a5d0c
0a5c4c  bset 0xfd36.0x8
0a5c4e  bclr 0xfdfa.0xd
0a5c50  jb 0xfd36.0x8,0x0a5d0c
0a5c54  jmpa cc_UC,0x0a5d08
0a5c58  LAB_0a5c58: mov r12,#0xc79a
0a5c5c  mov r13,#0xc79f
0a5c60  calls 0x0a4f50
0a5c64  jmpa cc_UC,0x0a5d0c
0a5c68  LAB_0a5c68: movb 0xc796,0xff1c
0a5c6c  movb 0xc79d,0xff1e
0a5c70  movb RL6,0xc796
0a5c74  cmpb RL6,#0x0
0a5c76  jmpa cc_EQ,0x0a5d0c
0a5c7a  jmpa cc_UC,0x0a5d08
0a5c7e  LAB_0a5c7e: cmpb RL6,#0x0
0a5c80  jmpr cc_EQ,0x0a5c98
0a5c82  subb RL6,#0x1
0a5c84  movb 0xc797,RL6
0a5c88  movb RL1,RL6
0a5c8a  cplb RL1
0a5c8c  movb 0xc79e,RL1
0a5c90  cmpb RL6,0xc797
0a5c94  jmpr cc_EQ,0x0a5cac
0a5c96  jmpr cc_UC,0x0a5ca8
0a5c98  LAB_0a5c98: movb 0xc796,0xff1c
0a5c9c  movb 0xc79d,0xff1e
0a5ca0  movb RL6,0xc796
0a5ca4  cmpb RL6,#0x0
0a5ca6  jmpr cc_EQ,0x0a5cac
0a5ca8  LAB_0a5ca8: bset 0xfd94.0x7
0a5caa  bclr 0xfdfe.0xb
0a5cac  LAB_0a5cac: movb RL6,0xc79a
0a5cb0  movb RL1,0xc79a
0a5cb4  movb RL2,0xc79f
0a5cb8  cplb RL2
0a5cba  cmpb RL1,RL2
0a5cbc  jmpr cc_EQ,0x0a5cc2
0a5cbe  bset 0xfd94.0x7
0a5cc0  bclr 0xfdfe.0xb
0a5cc2  LAB_0a5cc2: cmpb RL6,0x3a21
0a5cc6  jmpr cc_UGT,0x0a5d0c
0a5cc8  movb 0xc79a,0xff1c
0a5ccc  movb 0xc79f,0xff1e
0a5cd0  movb RL6,0xc79a
0a5cd4  cmpb RL6,#0x0
0a5cd6  jmpr cc_EQ,0x0a5d0c
0a5cd8  jmpr cc_UC,0x0a5d08
0a5cda  LAB_0a5cda: movb RL6,0xc796
0a5cde  movb RL1,0xc79d
0a5ce2  cplb RL1
0a5ce4  cmpb RL6,RL1
0a5ce6  jmpr cc_EQ,0x0a5cec
0a5ce8  bset 0xfd94.0x7
0a5cea  bclr 0xfdfe.0xb
0a5cec  LAB_0a5cec: bmovn 0xff10.0x6,0xfdfa.0xd
0a5cf0  bcmp 0xfd36.0x8,0xff10.0x6
0a5cf4  jmpr cc_NN,0x0a5cfa
0a5cf6  bset 0xfd94.0x7
0a5cf8  bclr 0xfdfe.0xb
0a5cfa  LAB_0a5cfa: movb RL6,0xc797
0a5cfe  movb RL1,0xc79e
0a5d02  cplb RL1
0a5d04  cmpb RL6,RL1
0a5d06  jmpr cc_EQ,0x0a5d0c
0a5d08  LAB_0a5d08: bset 0xfd94.0x7
0a5d0a  bclr 0xfdfe.0xb
0a5d0c  LAB_0a5d0c: jnb 0xfd36.0xf,0x0a5dbe
0a5d10  movbz r8,0xc7a6
0a5d14  movb RL6,0xc7a6
0a5d18  movb RL1,0xc7a9
0a5d1c  cplb RL1
0a5d1e  cmpb RL6,RL1
0a5d20  jmpr cc_EQ,0x0a5d26
0a5d22  bset 0xfd94.0x7
0a5d24  bclr 0xfdfe.0xb
0a5d26  LAB_0a5d26: movbz r9,0xc7a5
0a5d2a  movb RL6,0xc7a5
0a5d2e  movb RL1,0xc7a8
0a5d32  cplb RL1
0a5d34  cmpb RL6,RL1
0a5d36  jmpr cc_EQ,0x0a5d3c
0a5d38  bset 0xfd94.0x7
0a5d3a  bclr 0xfdfe.0xb
0a5d3c  LAB_0a5d3c: movb RL6,0xc782
0a5d40  movbz r12,RL6
0a5d42  cmp r8,r12
0a5d44  jmpr cc_EQ,0x0a5d4e
0a5d46  movbz r9,0x3a40
0a5d4a  movbz r8,RL6
0a5d4c  jmpr cc_UC,0x0a5d54
0a5d4e  LAB_0a5d4e: cmp r9,#0x0
0a5d50  jmpr cc_EQ,0x0a5d54
0a5d52  sub r9,#0x1
0a5d54  LAB_0a5d54: mov r1,r8
0a5d56  movb 0xc7a6,RL1
0a5d5a  mov r1,r8
0a5d5c  cplb RL1
0a5d5e  movb 0xc7a9,RL1
0a5d62  mov r2,r8
0a5d64  cmpb RL2,0xc7a6
0a5d68  jmpr cc_EQ,0x0a5d6e
0a5d6a  bset 0xfd94.0x7
0a5d6c  bclr 0xfdfe.0xb
0a5d6e  LAB_0a5d6e: mov r1,r9
0a5d70  movb 0xc7a5,RL1
0a5d74  mov r1,r9
0a5d76  cplb RL1
0a5d78  movb 0xc7a8,RL1
0a5d7c  mov r2,r9
0a5d7e  cmpb RL2,0xc7a5
0a5d82  jmpr cc_EQ,0x0a5d88
0a5d84  bset 0xfd94.0x7
0a5d86  bclr 0xfdfe.0xb
0a5d88  LAB_0a5d88: bmovn 0xff10.0x6,0xfdfc.0x0
0a5d8c  bcmp 0xfd36.0xb,0xff10.0x6
0a5d90  jmpr cc_NN,0x0a5d96
0a5d92  bset 0xfd94.0x7
0a5d94  bclr 0xfdfe.0xb
0a5d96  LAB_0a5d96: movbz r8,RL6
0a5d98  add r8,0xd144
0a5d9c  neg r8
0a5d9e  mov r6,r8
0a5da0  movb RL1,0xd142
0a5da4  cmpb RL6,RL1
0a5da6  jmpr cc_EQ,0x0a5db2
0a5da8  bset 0xfd36.0xb
0a5daa  bclr 0xfdfc.0x0
0a5dac  jb 0xfd36.0xb,0x0a5dbe
0a5db0  jmpr cc_UC,0x0a5dba
0a5db2  LAB_0a5db2: bclr 0xfd36.0xb
0a5db4  bset 0xfdfc.0x0
0a5db6  jnb 0xfd36.0xb,0x0a5dbe
0a5dba  LAB_0a5dba: bset 0xfd94.0x7
0a5dbc  bclr 0xfdfe.0xb
0a5dbe  LAB_0a5dbe: jb 0xfd5c.0x6,0x0a5dc6
0a5dc2  jmpa cc_UC,0x0a5f5a
0a5dc6  LAB_0a5dc6: movb RL6,0xc798
0a5dca  movb RL1,0xc7a2
0a5dce  cplb RL1
0a5dd0  cmpb RL6,RL1
0a5dd2  jmpr cc_EQ,0x0a5dd8
0a5dd4  bset 0xfd94.0x7
0a5dd6  bclr 0xfdfe.0xb
0a5dd8  LAB_0a5dd8: mov r12,0xd13c
0a5ddc  calls 0x0a4ca2
0a5de0  mov r8,r4
0a5de2  mov r12,0xd13a
0a5de6  calls 0x0a4ca2
0a5dea  mov r9,r4
0a5dec  cmp r8,r9
0a5dee  jmpr cc_ULE,0x0a5df6
0a5df0  shr r8,#0x6
0a5df2  mov r6,r8
0a5df4  jmpr cc_UC,0x0a5dfa
0a5df6  LAB_0a5df6: shr r9,#0x6
0a5df8  mov r6,r9
0a5dfa  LAB_0a5dfa: movb 0xc798,RL6
0a5dfe  movb RL1,RL6
0a5e00  cplb RL1
0a5e02  movb 0xc7a2,RL1
0a5e06  cmpb RL6,0xc798
0a5e0a  jmpr cc_EQ,0x0a5e10
0a5e0c  bset 0xfd94.0x7
0a5e0e  bclr 0xfdfe.0xb
0a5e10  LAB_0a5e10: movbz r8,0xc7a5
0a5e14  movb RL6,0xc7a5
0a5e18  movb RL1,0xc7a8
0a5e1c  cplb RL1
0a5e1e  cmpb RL6,RL1
0a5e20  jmpr cc_EQ,0x0a5e26
0a5e22  bset 0xfd94.0x7
0a5e24  bclr 0xfdfe.0xb
0a5e26  LAB_0a5e26: mov r9,#0x0
0a5e28  bmov r9.0x0,0xfd36.0x9
0a5e2c  bmovn 0xff10.0x6,0xfdfa.0xf
0a5e30  bcmp 0xfd36.0x9,0xff10.0x6
0a5e34  jmpr cc_NN,0x0a5e3a
0a5e36  bset 0xfd94.0x7
0a5e38  bclr 0xfdfe.0xb
0a5e3a  LAB_0a5e3a: movb RL6,0xc799
0a5e3e  movb RL1,0xc799
0a5e42  movb RL2,0xc7a3
0a5e46  cplb RL2
0a5e48  cmpb RL1,RL2
0a5e4a  jmpr cc_EQ,0x0a5e50
0a5e4c  bset 0xfd94.0x7
0a5e4e  bclr 0xfdfe.0xb
0a5e50  LAB_0a5e50: jnb 0xfd72.0xa,0x0a5efe
0a5e54  jnb 0xfd72.0x9,0x0a5efe
0a5e58  cmp r9,#0x0
0a5e5a  jmpa cc_NE,0x0a5ee8
0a5e5e  movb RL6,0x3a3f
0a5e62  movb 0xc799,RL6
0a5e66  cplb RL6
0a5e68  movb 0xc7a3,RL6
0a5e6c  movb RL1,0xc799
0a5e70  cmpb RL1,0x3a3f
0a5e74  jmpr cc_EQ,0x0a5e7a
0a5e76  bset 0xfd94.0x7
0a5e78  bclr 0xfdfe.0xb
0a5e7a  LAB_0a5e7a: mov r9,#0x0
0a5e7c  bmov r9.0x0,0xfd36.0xb
0a5e80  bmovn 0xff10.0x6,0xfdfc.0x0
0a5e84  bcmp 0xfd36.0xb,0xff10.0x6
0a5e88  jmpr cc_NN,0x0a5e8e
0a5e8a  bset 0xfd94.0x7
0a5e8c  bclr 0xfdfe.0xb
0a5e8e  LAB_0a5e8e: jb 0xfd30.0xc,0x0a5eb4
0a5e92  cmp r9,#0x0
0a5e94  jmpr cc_NE,0x0a5eb4
0a5e96  cmp r8,#0x0
0a5e98  jmpr cc_EQ,0x0a5eb4
0a5e9a  jb 0xfd2e.0xb,0x0a5ea2
0a5e9e  jnb 0xfd2e.0xc,0x0a5eb4
0a5ea2  LAB_0a5ea2: jb 0xfda8.0x7,0x0a5eb4
0a5ea6  jb 0xfda8.0x4,0x0a5eb4
0a5eaa  cmpb RL7,0x3a57
0a5eae  jmpr cc_ULE,0x0a5ed8
0a5eb0  jnb 0xfda8.0x2,0x0a5ed8
0a5eb4  LAB_0a5eb4: mov r12,#0xc7a4
0a5eb8  mov r13,#0xc7a7
0a5ebc  movbz r14,0x3a05
0a5ec0  movbz r15,0x3a14
0a5ec4  calls 0x0a4f16
0a5ec8  jnb 0xff10.0x6,0x0a5f8c
0a5ecc  bset 0xfd36.0x9
0a5ece  bclr 0xfdfa.0xf
0a5ed0  jb 0xfd36.0x9,0x0a5f8c
0a5ed4  jmpa cc_UC,0x0a5f88
0a5ed8  LAB_0a5ed8: mov r12,#0xc7a4
0a5edc  mov r13,#0xc7a7
0a5ee0  calls 0x0a4f50
0a5ee4  jmpa cc_UC,0x0a5f8c
0a5ee8  LAB_0a5ee8: movb 0xc798,0xff1c
0a5eec  movb 0xc7a2,0xff1e
0a5ef0  movb RL6,0xc798
0a5ef4  cmpb RL6,#0x0
0a5ef6  jmpa cc_EQ,0x0a5f8c
0a5efa  jmpa cc_UC,0x0a5f88
0a5efe  LAB_0a5efe: cmpb RL6,#0x0
0a5f00  jmpr cc_EQ,0x0a5f18
0a5f02  subb RL6,#0x1
0a5f04  movb 0xc799,RL6
0a5f08  movb RL7,RL6
0a5f0a  cplb RL7
0a5f0c  movb 0xc7a3,RL7
0a5f10  cmpb RL6,0xc799
0a5f14  jmpr cc_EQ,0x0a5f2c
0a5f16  jmpr cc_UC,0x0a5f28
0a5f18  LAB_0a5f18: movb 0xc798,0xff1c
0a5f1c  movb 0xc7a2,0xff1e
0a5f20  movb RL6,0xc798
0a5f24  cmpb RL6,#0x0
0a5f26  jmpr cc_EQ,0x0a5f2c
0a5f28  LAB_0a5f28: bset 0xfd94.0x7
0a5f2a  bclr 0xfdfe.0xb
0a5f2c  LAB_0a5f2c: movb RL6,0xc7a4
0a5f30  movb RL7,0xc7a4
0a5f34  movb RL1,0xc7a7
0a5f38  cplb RL1
0a5f3a  cmpb RL7,RL1
0a5f3c  jmpr cc_EQ,0x0a5f42
0a5f3e  bset 0xfd94.0x7
0a5f40  bclr 0xfdfe.0xb
0a5f42  LAB_0a5f42: cmpb RL6,0x3a02
0a5f46  jmpr cc_UGT,0x0a5f8c
0a5f48  movb 0xc7a4,0xff1c
0a5f4c  movb 0xc7a7,0xff1e
0a5f50  movb RL6,0xc7a4
0a5f54  cmpb RL6,#0x0
0a5f56  jmpr cc_EQ,0x0a5f8c
0a5f58  jmpr cc_UC,0x0a5f88
0a5f5a  LAB_0a5f5a: movb RL6,0xc798
0a5f5e  movb RL7,0xc7a2
0a5f62  cplb RL7
0a5f64  cmpb RL6,RL7
0a5f66  jmpr cc_EQ,0x0a5f6c
0a5f68  bset 0xfd94.0x7
0a5f6a  bclr 0xfdfe.0xb
0a5f6c  LAB_0a5f6c: bmovn 0xff10.0x6,0xfdfa.0xf
0a5f70  bcmp 0xfd36.0x9,0xff10.0x6
0a5f74  jmpr cc_NN,0x0a5f7a
0a5f76  bset 0xfd94.0x7
0a5f78  bclr 0xfdfe.0xb
0a5f7a  LAB_0a5f7a: movb RL6,0xc799
0a5f7e  movb RL7,0xc7a3
0a5f82  cplb RL7
0a5f84  cmpb RL6,RL7
0a5f86  jmpr cc_EQ,0x0a5f8c
0a5f88  LAB_0a5f88: bset 0xfd94.0x7
0a5f8a  bclr 0xfdfe.0xb
0a5f8c  LAB_0a5f8c: movbz r6,0xcf04
0a5f90  shl r6,#0x1
0a5f92  movb 0xcf04,RL6
0a5f96  mov r6,[r0+]
0a5f98  mov r7,[r0+]
0a5f9a  mov r8,[r0+]
0a5f9c  mov r9,[r0+]
0a5f9e  rets
*/
