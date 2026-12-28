// sys_tick_isr @ 0a1ac8  (470 bytes)

/* WARNING: Control flow encountered bad instruction data */
/* WARNING: Switch with 1 destination removed at 0x0a1c84 : 256 cases all go to same destination */
/* WARNING: Switch with 1 destination removed at 0x0a1d2a : 256 cases all go to same destination */
/* ISR CC26 1 ms tick (see notes 02); state handlers at 0xA1C86-0xA1D9A via table 0x936E2 */

void sys_tick_isr(void)

{
  bool bVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  
  v_tick_isr_cnt = v_tick_isr_cnt + 1;
  if ((v_tick_isr_cnt & 3) == 0) {
    CC26 = CC26 + 0xbc;
  }
  else {
    CC26 = CC26 + 0xbb;
  }
  if ((DAT_00f9b2 & 0x3fc) == 0x3fc) {
    sVar5 = 0;
  }
  else if ((DAT_00f9b2 & 3) == 0) {
    sVar5 = 0;
  }
  else {
    sVar5 = 2;
  }
  sVar2 = ((DAT_00f9b2 & 0x3fc) >> 1) + DAT_00f69a;
  uVar3 = (*(ushort *)sVar2 >> 1) + (*(ushort *)(sVar5 + sVar2) >> 1);
  uVar4 = uVar3;
  if (uVar3 <= v_maf_seg_max) {
    uVar4 = v_maf_seg_max;
  }
  v_maf_seg_max = uVar4;
  uVar4 = uVar3;
  if (v_maf_seg_min <= uVar3) {
    uVar4 = v_maf_seg_min;
  }
  v_maf_seg_min = uVar4;
  if ((DAT_00fd18 & 2) == 0) {
    bVar1 = CARRY2(DAT_00f69e,uVar3);
    DAT_00f69e = DAT_00f69e + uVar3;
    DAT_00f6a0 = DAT_00f6a0 + (ushort)bVar1;
    DAT_00f6a6 = DAT_00f6a6 + 1;
  }
  else {
    bVar1 = CARRY2(DAT_00f6a2,uVar3);
    DAT_00f6a2 = DAT_00f6a2 + uVar3;
    DAT_00f6a4 = DAT_00f6a4 + (ushort)bVar1;
    DAT_00f6a8 = DAT_00f6a8 + 1;
  }
  uVar3 = DAT_00f9b0 & 0x3ff;
  if ((DAT_00fd18 & 1) == 0) {
    __atomic(3);
    bVar1 = CARRY2(DAT_00fcb2,uVar3);
    DAT_00fcb2 = DAT_00fcb2 + uVar3;
    DAT_00fcb4 = DAT_00fcb4 + (ushort)bVar1;
    DAT_00fcb6 = DAT_00fcb6 + 1;
  }
  else {
    __atomic(3);
    bVar1 = CARRY2(DAT_00fcb8,uVar3);
    DAT_00fcb8 = DAT_00fcb8 + uVar3;
    DAT_00fcba = DAT_00fcba + (ushort)bVar1;
    DAT_00fcbc = DAT_00fcbc + 1;
  }
  v_tick_div5 = v_tick_div5 + -1;
  if (v_tick_div5 == '\0') {
    v_sys_flags = v_sys_flags | 0x2000;
    v_tick_div5 = '\x05';
  }
  uVar3 = v_adc_kl15 & 0x3ff;
  if ((v_crk_flags & 1) == 0) {
    if (uVar3 < 0xa5) {
      v_pwr_flags = v_pwr_flags | 0x8000;
      DAT_00cd3c = DAT_00cd3c + -1;
      if (DAT_00cd3c == '\0') {
        v_crk_flags = v_crk_flags | 1;
        DAT_00cd3c = '\n';
      }
    }
    else {
      DAT_00cd3c = '\n';
    }
  }
  else if (uVar3 < 0xf9) {
    v_pwr_flags = v_pwr_flags | 0x8000;
    DAT_00cd3c = '\n';
  }
  else {
    DAT_00cd3c = DAT_00cd3c + -1;
    if (DAT_00cd3c == '\0') {
      v_crk_flags = v_crk_flags & 0xfffe;
      DAT_00cd3c = '\n';
    }
  }
  if (DAT_00cd3d == '\0') {
    if ((v_sys_flags & 0x2000) != 0) {
      DAT_00cd3d = '\b';
      DAT_00f71c = 0;
    }
  }
  else {
    DAT_00f71c = DAT_00f71c + uVar3;
    DAT_00cd3d = DAT_00cd3d + -1;
    if (DAT_00cd3d == '\0') {
      v_kl15_adc_avg = DAT_00f71c >> 3;
    }
  }
  if ((v_adc_kl15 & 0xf000) == 0xe000) {
    v_adc_dead_cnt = '\0';
    v_adc_kl15 = v_adc_kl15 ^ 0xf000;
  }
  else {
    v_adc_dead_cnt = v_adc_dead_cnt + '\x01';
    if (v_adc_dead_cnt == -0x38) {
      __service_watchdog();
      do {
                    /* WARNING: Do nothing block with infinite loop */
      } while( true );
    }
  }
  DAT_00fcea = 0xf9ac;
  __atomic(2);
  if ((v_sys_flags2 & 1) == 0) {
    ADCON = 0x2af;
  }
  else {
    v_sys_flags = v_sys_flags | 0x8000;
  }
  v_sys_flags = v_sys_flags | 0x40;
  if ((v_mon_status & 0x200) != 0) {
    DAT_00cf15 = DAT_00cf15 + '\x01';
  }
  if ((DAT_00fde0 & 1) == 0) {
    if ((!(bool)(((byte)(v_crk_flags3 >> 8) & 2) >> 1 ^ (byte)((P7 & 0x40) >> 6))) &&
       ((P4 & 0x10) == 0)) {
      if ((P7 & 0x40) == 0) {
        v_crk_flags3 = v_crk_flags3 | 0x80;
      }
      else {
        v_crk_flags3 = v_crk_flags3 | 0x40;
      }
    }
    v_crk_flags3 = v_crk_flags3 & 0xfdff | ((P7 & 0x40) >> 6) << 9;
  }
  if (((v_nvm_flags & 0x2000) == 0) && ((v_nvm_flags & 0x4000) == 0)) {
    DAT_00f414 = DAT_00f414 + 1;
    return;
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


/* ---- disassembly ----
0a1ac8  scxt 0xfe10,#0xf32a
0a1acc  nop
0a1ace  sub 0xf984,0xff1e
0a1ad2  mov r0,0xf984
0a1ad6  and r0,#0x3
0a1ad8  jmpr cc_EQ,0x0a1ae0
0a1ada  add 0xfe74,#0xbb
0a1ade  jmpr cc_UC,0x0a1ae4
0a1ae0  LAB_0a1ae0: add 0xfe74,#0xbc
0a1ae4  LAB_0a1ae4: mov r0,0xf9b2
0a1ae8  mov r2,r0
0a1aea  and r0,#0x3fc
0a1aee  cmp r0,#0x3fc
0a1af2  jmpr cc_NE,0x0a1af8
0a1af4  mov r2,#0x0
0a1af6  jmpr cc_UC,0x0a1b00
0a1af8  LAB_0a1af8: and r2,#0x3
0a1afa  cmp r2,#0x0
0a1afc  jmpr cc_EQ,0x0a1b00
0a1afe  mov r2,#0x2
0a1b00  caseD_e4: shr r0,#0x1
0a1b02  add r0,0xf69a
0a1b06  add r2,r0
0a1b08  mov r1,0xf69c
0a1b0c  extp r1, #0x1
0a1b0e  mov r0,[r0]
0a1b10  extp r1, #0x1
0a1b12  mov r2,[r2]
0a1b14  shr r0,#0x1
0a1b16  shr r2,#0x1
0a1b18  add r0,r2
0a1b1a  cmp r0,0xf6aa
0a1b1e  jmpr cc_ULE,0x0a1b24
0a1b20  mov 0xf6aa,r0
0a1b24  LAB_0a1b24: cmp r0,0xf6ac
0a1b28  jmpr cc_NC,0x0a1b2e
0a1b2a  mov 0xf6ac,r0
0a1b2e  LAB_0a1b2e: jb 0xfd18.0x1,0x0a1b40
0a1b32  add 0xf69e,r0
0a1b36  addc 0xf6a0,0xff1c
0a1b3a  sub 0xf6a6,0xff1e
0a1b3e  jmpr cc_UC,0x0a1b4c
0a1b40  LAB_0a1b40: add 0xf6a2,r0
0a1b44  addc 0xf6a4,0xff1c
0a1b48  sub 0xf6a8,0xff1e
0a1b4c  LAB_0a1b4c: mov r0,0xf9b0
0a1b50  and r0,#0x3ff
0a1b54  jb 0xfd18.0x0,0x0a1b68
0a1b58  atomic #0x3
0a1b5a  add 0xfcb2,r0
0a1b5e  addc 0xfcb4,0xff1c
0a1b62  sub 0xfcb6,0xff1e
0a1b66  jmpr cc_UC,0x0a1b76
0a1b68  LAB_0a1b68: atomic #0x3
0a1b6a  add 0xfcb8,r0
0a1b6e  addc 0xfcba,0xff1c
0a1b72  sub 0xfcbc,0xff1e
0a1b76  LAB_0a1b76: addb 0xced3,0xff1e
0a1b7a  jmpr cc_NE,0x0a1b84
0a1b7c  bset 0xfd96.0xd
0a1b7e  movb RL0,#0x5
0a1b80  movb 0xced3,RL0
0a1b84  LAB_0a1b84: mov r0,0xf9ae
0a1b88  and r0,#0x3ff
0a1b8c  jnb 0xfd8c.0x0,0x0a1bb0
0a1b90  cmp r0,#0xf8
0a1b94  jmpr cc_ULE,0x0a1ba6
0a1b96  addb 0xcd3c,0xff1e
0a1b9a  jmpr cc_NE,0x0a1bce
0a1b9c  bclr 0xfd8c.0x0
0a1b9e  movb RL1,#0xa
0a1ba0  movb 0xcd3c,RL1
0a1ba4  jmpr cc_UC,0x0a1bce
0a1ba6  LAB_0a1ba6: bset 0xfd8a.0xf
0a1ba8  movb RL1,#0xa
0a1baa  movb 0xcd3c,RL1
0a1bae  jmpr cc_UC,0x0a1bce
0a1bb0  LAB_0a1bb0: cmp r0,#0xa5
0a1bb4  jmpr cc_NC,0x0a1bc8
0a1bb6  bset 0xfd8a.0xf
0a1bb8  addb 0xcd3c,0xff1e
0a1bbc  jmpr cc_NE,0x0a1bce
0a1bbe  bset 0xfd8c.0x0
0a1bc0  movb RL1,#0xa
0a1bc2  movb 0xcd3c,RL1
0a1bc6  jmpr cc_UC,0x0a1bce
0a1bc8  LAB_0a1bc8: movb RL1,#0xa
0a1bca  movb 0xcd3c,RL1
0a1bce  LAB_0a1bce: cmpb 0xff1c,0xcd3d
0a1bd2  jmpr cc_NE,0x0a1be4
0a1bd4  jnb 0xfd96.0xd,0x0a1bf8
0a1bd8  movb RL1,#0x8
0a1bda  movb 0xcd3d,RL1
0a1bde  mov 0xf71c,0xff1c
0a1be2  jmpr cc_UC,0x0a1bf8
0a1be4  LAB_0a1be4: add 0xf71c,r0
0a1be8  addb 0xcd3d,0xff1e
0a1bec  jmpr cc_NE,0x0a1bf8
0a1bee  mov r0,0xf71c
0a1bf2  shr r0,#0x3
0a1bf4  mov 0xf71a,r0
0a1bf8  LAB_0a1bf8: mov r0,0xf9ae
0a1bfc  and r0,#0xf000
0a1c00  cmp r0,#0xe000
0a1c04  jmpr cc_EQ,0x0a1c2e
0a1c06  subb 0xcedb,0xff1e
0a1c0a  movb RL0,0xcedb
0a1c0e  cmpb RL0,#0xc8
0a1c12  jmpr cc_NE,0x0a1c3a
0a1c14  mov r0,#0x10
0a1c18  mov 0xe7fc,r0
0a1c1c  xor r0,0xff1e
0a1c20  mov 0xe7fe,r0
0a1c24  mov 0xffae,#0xff00
0a1c28  srvwdt
0a1c2c  LAB_0a1c2c: jmpr cc_UC,0x0a1c2c
0a1c2e  LAB_0a1c2e: movb 0xcedb,0xff1c
0a1c32  mov r0,#0xf000
0a1c36  xor 0xf9ae,r0
0a1c3a  LAB_0a1c3a: mov r0,#0xf9ac
0a1c3e  mov 0xfcea,r0
0a1c42  atomic #0x2
0a1c44  jnb 0xfd98.0x0,0x0a1c4c
0a1c48  bset 0xfd96.0xf
0a1c4a  jmpr cc_UC,0x0a1c50
0a1c4c  LAB_0a1c4c: mov 0xffa0,#0x2af
0a1c50  LAB_0a1c50: bset 0xfd96.0x6
0a1c52  jnb 0xfd94.0x9,0x0a1c5a
0a1c56  subb 0xcf15,0xff1e
0a1c5a  LAB_0a1c5a: jb 0xfde0.0x0,0x0a1c76
0a1c5e  bcmp 0xfd90.0x9,0xffd0.0x6
0a1c62  jmpr cc_N,0x0a1c72
0a1c64  jb 0xffc8.0x4,0x0a1c72
0a1c68  jnb 0xffd0.0x6,0x0a1c70
0a1c6c  bset 0xfd90.0x6
0a1c6e  jmpr cc_UC,0x0a1c72
0a1c70  LAB_0a1c70: bset 0xfd90.0x7
0a1c72  LAB_0a1c72: bmov 0xfd90.0x9,0xffd0.0x6
0a1c76  LAB_0a1c76: jb 0xfd84.0xd,0x0a1c7c
0a1c7a  jmpr cc_UC,0x0a1d1c
0a1c7c  LAB_0a1c7c: movbz r0,0xcd18
0a1c80  caseD_f8: mov r0,[r0+#0xb6e2]
0a1c84  jmpi cc_UC,[r0]
0a1d1c  LAB_0a1d1c: jb 0xfd84.0xe,0x0a1d22
0a1d20  jmpr cc_UC,0x0a1dc2
0a1d22  LAB_0a1d22: movbz r0,0xcd1c
0a1d26  mov r0,[r0+#0xb6ee]
0a1d2a  jmpi cc_UC,[r0]
0a1dc2  LAB_0a1dc2: sub 0xf414,0xff1e
0a1dc6  pop 0xfe10
0a1dc8  reti
*/
