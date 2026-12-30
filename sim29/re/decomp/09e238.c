// alt_diag_100ms @ 09e238  (458 bytes)

/* 100 ms Q3 (task 0x51 0d2a86) Smart Charge OBD diagnostics: checks Ubatt (0xE382 vs
   0xF2144/0xF213A -> DTC 0x03 P2502/3/4, 0xFD1A.8), ALT_MON duty/status (0xF563/0xE026 -> DTC 0x02
   P0620, 0xFD1A.9), and updates charge lamp 0xFDFE.2 + redundant pair 0xE7A4/0xE7A5 */

void alt_diag_100ms(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar5 = 0;
  uVar6 = 0;
  alt_kam_flag_mirror();
  uVar3 = DAT_00fdaa;
  if (((uVar3 & 0x1000) == 0) || (bVar1 = v_rpm_u8, bVar1 <= DAT_0f19ba)) {
    v_alt_diag_delay_cnt = DAT_0f1df4;
  }
  else {
    cVar2 = v_alt_diag_delay_cnt;
    if (cVar2 == '\0') {
      uVar5 = 0x10;
      bVar1 = v_ubatt;
      if (c_alt_ubatt_lo_thr < bVar1) {
        bVar1 = v_ubatt;
        if (c_alt_ubatt_hi_thr <= bVar1) {
          uVar5 = 0x12;
        }
      }
      else {
        uVar5 = 0x11;
      }
      uVar3 = v_alt_ctrl_flags;
      if (((uVar3 & 0x400) == 0) && (uVar3 = v_alt_ctrl_flags, (uVar3 & 4) == 0)) {
        uVar6 = 0x10;
        if (v_alt_mon_cap_st == '\x04') {
          uVar6 = 0x11;
        }
        else {
          bVar1 = v_alt_mon_duty_raw;
          if ((DAT_0f17e3 < bVar1) && (v_alt_mon_cap_st != '\x02')) {
            bVar1 = v_alt_mon_duty_raw;
            if ((DAT_0f17e2 <= bVar1) || (v_alt_mon_cap_st == '\x01')) {
              uVar6 = 0x14;
            }
          }
          else {
            uVar6 = 0x12;
          }
        }
      }
    }
    else {
      v_alt_diag_delay_cnt = cVar2 + -1;
    }
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_09233a & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_09233a & 0x3fff) + 0xf0000) & 0xffef | (uVar5 >> 4) << 4;
  if ((uVar5 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_09233a & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar5 & 0xf) != 0)))) {
    obd_fault_report_deb(3,uVar5,DAT_0f1709,DAT_0f175f,1);
  }
  uVar3 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar5 = PSW;
  uVar3 = v_alt_ctrl_flags;
  v_alt_ctrl_flags = uVar3 & 0xfeff | ((uVar5 & 0x40) >> 6) << 8;
  *(ushort *)((uint3)((ushort)PTR_DAT_092330 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092330 & 0x3fff) + 0xf0000) & 0xffef | (uVar6 >> 4) << 4;
  if ((uVar6 >> 4 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092330 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((uVar6 & 0xf) != 0)))) {
    obd_fault_report_deb(2,uVar6,DAT_0f1708,DAT_0f175e,1);
  }
  uVar4 = PSW;
  uVar3 = PSW;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar4 = v_alt_ctrl_flags;
  uVar5 = PSW;
  uVar3 = v_alt_ctrl_flags;
  v_alt_ctrl_flags = uVar3 & 0xfdff | ((uVar5 & 0x40) >> 6) << 9;
  uVar3 = DAT_00fdaa;
  if ((uVar3 & 0x1000) == 0) {
    uVar3 = v_imm_sec_flags;
    v_imm_sec_flags = uVar3 & 0xfffb;
    v_alt_lamp_chk1 = 1;
    v_alt_lamp_chk2 = 2;
  }
  else {
    uVar3 = v_alt_ctrl_flags;
    if (((((uVar3 & 0x200) == 0) && (uVar3 = v_eng_state_flags, (uVar3 & 0x100) == 0)) &&
        (uVar3 = v_eng_state_flags, (uVar3 & 0x200) == 0)) &&
       (uVar3 = v_alt_ctrl_flags, (uVar3 & 0x100) == 0)) {
      uVar3 = v_imm_sec_flags;
      v_imm_sec_flags = uVar3 & 0xfffb;
      v_alt_lamp_chk1 = 1;
      v_alt_lamp_chk2 = 2;
    }
    else {
      uVar3 = v_imm_sec_flags;
      v_imm_sec_flags = uVar3 | 4;
      v_alt_lamp_chk1 = 2;
      v_alt_lamp_chk2 = 3;
    }
  }
  return;
}


/* ---- disassembly ----
09e238  mov [-r0],r9
09e23a  mov [-r0],r8
09e23c  mov r8,#0x0
09e23e  mov r9,#0x0
09e240  calls 0x09dc02
09e244  jnb 0xfdaa.0xc,0x09e2ce
09e248  movb RL4,0xe2c0
09e24c  cmpb RL4,0x19ba
09e250  jmpr cc_ULE,0x09e2ce
09e252  movb RL5,0xe02a
09e256  cmpb RL5,#0x0
09e258  jmpr cc_ULE,0x09e262
09e25a  subb RL5,#0x1
09e25c  movb 0xe02a,RL5
09e260  jmpr cc_UC,0x09e2d6
09e262  LAB_09e262: mov r8,#0x10
09e266  movb RL4,0xe382
09e26a  cmpb RL4,0x2144
09e26e  jmpr cc_UGT,0x09e276
09e270  mov r8,#0x11
09e274  jmpr cc_UC,0x09e284
09e276  LAB_09e276: movb RL4,0xe382
09e27a  cmpb RL4,0x213a
09e27e  jmpr cc_C,0x09e284
09e280  mov r8,#0x12
09e284  LAB_09e284: jb 0xfd1a.0xa,0x09e2d6
09e288  jb 0xfd1a.0x2,0x09e2d6
09e28c  mov r9,#0x10
09e290  movb RL4,0xf563
09e294  cmpb RL4,#0x4
09e296  jmpr cc_NE,0x09e29e
09e298  mov r9,#0x11
09e29c  jmpr cc_UC,0x09e2d6
09e29e  LAB_09e29e: movb RL4,0xe026
09e2a2  cmpb RL4,0x17e3
09e2a6  jmpr cc_ULE,0x09e2b0
09e2a8  movb RL5,0xf563
09e2ac  cmpb RL5,#0x2
09e2ae  jmpr cc_NE,0x09e2b6
09e2b0  LAB_09e2b0: mov r9,#0x12
09e2b4  jmpr cc_UC,0x09e2d6
09e2b6  LAB_09e2b6: movb RL4,0xe026
09e2ba  cmpb RL4,0x17e2
09e2be  jmpr cc_NC,0x09e2c8
09e2c0  movb RL5,0xf563
09e2c4  cmpb RL5,#0x1
09e2c6  jmpr cc_NE,0x09e2d6
09e2c8  LAB_09e2c8: mov r9,#0x14
09e2cc  jmpr cc_UC,0x09e2d6
09e2ce  LAB_09e2ce: movb RL4,0x1df4
09e2d2  movb 0xe02a,RL4
09e2d6  LAB_09e2d6: mov r4,#0x10
09e2da  and r4,r8
09e2dc  shr r4,#0x4
09e2de  mov r5,0x633a
09e2e2  and r4,#0x1
09e2e4  shl r4,#0x4
09e2e6  mov r2,[r5]
09e2e8  and r2,#0xffef
09e2ec  or r2,r4
09e2ee  shr r4,#0x4
09e2f0  mov [r5],r2
09e2f2  cmp r4,#0x0
09e2f4  jmpr cc_EQ,0x09e332
09e2f6  jmpr cc_UC,0x09e2f8
09e2f8  LAB_09e2f8: mov r4,0x633a
09e2fc  mov r5,[r4]
09e2fe  jnb r5.0x9,0x09e312
09e302  jmpr cc_UC,0x09e304
09e304  LAB_09e304: mov r4,#0xf
09e306  and r4,r8
09e308  cmp r4,#0x0
09e30a  jmpr cc_NE,0x09e312
09e30c  jmpr cc_UC,0x09e30e
09e30e  LAB_09e30e: movb RL4,#0x0
09e310  jmpr cc_UC,0x09e32e
09e312  LAB_09e312: mov r4,#0x1
09e314  mov [-r0],r4
09e316  mov r12,#0x3
09e318  mov r13,r8
09e31a  movbz r14,0x1709
09e31e  movbz r15,0x175f
09e322  calls 0x0ae28c
09e326  add r0,#0x2
09e328  movb RL4,#0x0
09e32a  bmov r4.0x0,0xff10.0x6
09e32e  LAB_09e32e: movbs r4,RL4
09e330  jmpr cc_UC,0x09e33e
09e332  LAB_09e332: mov r4,0x633a
09e336  mov r5,[r4]
09e338  shr r5,#0x8
09e33a  and r5,#0x1
09e33c  mov r4,r5
09e33e  LAB_09e33e: cmp r4,#0x0
09e340  bmovn 0xff10.0x6,0xff10.0x3
09e344  bmov 0xfd1a.0x8,0xff10.0x6
09e348  mov r4,#0x10
09e34c  and r4,r9
09e34e  shr r4,#0x4
09e350  mov r5,0x6330
09e354  and r4,#0x1
09e356  shl r4,#0x4
09e358  mov r2,[r5]
09e35a  and r2,#0xffef
09e35e  or r2,r4
09e360  shr r4,#0x4
09e362  mov [r5],r2
09e364  cmp r4,#0x0
09e366  jmpr cc_EQ,0x09e3a4
09e368  jmpr cc_UC,0x09e36a
09e36a  LAB_09e36a: mov r4,0x6330
09e36e  mov r5,[r4]
09e370  jnb r5.0x9,0x09e384
09e374  jmpr cc_UC,0x09e376
09e376  LAB_09e376: mov r4,#0xf
09e378  and r4,r9
09e37a  cmp r4,#0x0
09e37c  jmpr cc_NE,0x09e384
09e37e  jmpr cc_UC,0x09e380
09e380  LAB_09e380: movb RL4,#0x0
09e382  jmpr cc_UC,0x09e3a0
09e384  LAB_09e384: mov r4,#0x1
09e386  mov [-r0],r4
09e388  mov r12,#0x2
09e38a  mov r13,r9
09e38c  movbz r14,0x1708
09e390  movbz r15,0x175e
09e394  calls 0x0ae28c
09e398  add r0,#0x2
09e39a  movb RL4,#0x0
09e39c  bmov r4.0x0,0xff10.0x6
09e3a0  LAB_09e3a0: movbs r4,RL4
09e3a2  jmpr cc_UC,0x09e3b0
09e3a4  LAB_09e3a4: mov r4,0x6330
09e3a8  mov r5,[r4]
09e3aa  shr r5,#0x8
09e3ac  and r5,#0x1
09e3ae  mov r4,r5
09e3b0  LAB_09e3b0: cmp r4,#0x0
09e3b2  bmovn 0xff10.0x6,0xff10.0x3
09e3b6  bmov 0xfd1a.0x9,0xff10.0x6
09e3ba  jnb 0xfdaa.0xc,0x09e3ee
09e3be  jb 0xfd1a.0x9,0x09e3ce
09e3c2  jb 0xfd30.0x8,0x09e3ce
09e3c6  jb 0xfd30.0x9,0x09e3ce
09e3ca  jnb 0xfd1a.0x8,0x09e3de
09e3ce  LAB_09e3ce: bset 0xfdfe.0x2
09e3d0  movb RL4,#0x2
09e3d2  movb 0xe7a4,RL4
09e3d6  movb RL5,#0x3
09e3d8  movb 0xe7a5,RL5
09e3dc  jmpr cc_UC,0x09e3fc
09e3de  LAB_09e3de: bclr 0xfdfe.0x2
09e3e0  movb RL4,#0x1
09e3e2  movb 0xe7a4,RL4
09e3e6  movb RL5,#0x2
09e3e8  movb 0xe7a5,RL5
09e3ec  jmpr cc_UC,0x09e3fc
09e3ee  LAB_09e3ee: bclr 0xfdfe.0x2
09e3f0  movb RL4,#0x1
09e3f2  movb 0xe7a4,RL4
09e3f6  movb RL5,#0x2
09e3f8  movb 0xe7a5,RL5
09e3fc  LAB_09e3fc: mov r8,[r0+]
09e3fe  mov r9,[r0+]
09e400  rets
*/
