// can_tx_110 @ 0b05b0  (190 bytes)

/* builder id 0x110 (10 ms, 7 B): b0 status, b1-2 rpm*4, b3 pedal max(0xCB36,cruise 0xC7C8), b4
   pedal rate, b5 throttle % 0xD0BC*256/cal 0x707F8, b6 0xCB36 */

void can_tx_110(void)

{
  byte bVar1;
  char cVar2;
  undefined2 uVar3;
  
  DAT_00fdb2 = 0;
  if ((v_can_flags & 0x2000) != 0) {
    if (((v_flt_present_bits & 2) == 0) || ((v_cru_flags & 2) == 0)) {
      PSW = PSW & 0xffbf;
    }
    else {
      PSW = PSW | 0x40;
    }
    DAT_00fdb2 = ((PSW & 0x40) >> 6) << 7 | ((v_ped_start_cat_flags & 2) >> 1) << 6 |
                 ((v_ped_start_cat_flags & 2) >> 1) << 5 | ((v_tps_start_flags & 0x100) >> 8) << 4 |
                 ((v_ped_start_cat_flags & 2) >> 1) << 3;
  }
  DAT_00fdb2 = DAT_00fdb2 | 2 | (v_ped_start_cat_flags & 0x20) >> 5;
  v_can_tx_buf = (undefined1)DAT_00fdb2;
  DAT_00d125 = (undefined1)(v_rpm >> 6);
  DAT_00d126 = (undefined1)(v_rpm << 2);
  bVar1 = v_pedal_sel_raw;
  if (v_pedal_sel_raw <= v_cru_pedal_equiv) {
    bVar1 = v_cru_pedal_equiv;
  }
  cVar2 = lib_sub_u8_sat_s8(bVar1,DAT_00c779);
  DAT_00c77a = lib_mul_s8_u16_shr8_sat((short)cVar2,0x500);
  DAT_00c779 = bVar1;
  DAT_00d127 = bVar1;
  DAT_00d128 = DAT_00c77a;
  uVar3 = lib_div_u32_u16_rnd_sat
                    (v_thr_angle * 0x100 + -1,
                     (v_thr_angle >> 8) - (ushort)(v_thr_angle * 0x100 == 0),c_thr_sp_max);
  DAT_00d129 = lib_u16_to_u8_sat(uVar3);
  DAT_00d12a = v_pedal_sel_raw;
  return;
}


/* ---- disassembly ----
0b05b0  mov [-r0],r6
0b05b2  mov 0xfdb2,0xff1c
0b05b6  jnb 0xfd36.0xd,0x0b05dc
0b05ba  jnb 0xfd9e.0x1,0x0b05c6
0b05be  jnb 0xfd3c.0x1,0x0b05c6
0b05c2  bset 0xff10.0x6
0b05c4  jmpr cc_UC,0x0b05c8
0b05c6  LAB_0b05c6: bclr 0xff10.0x6
0b05c8  LAB_0b05c8: bmov 0xfdb2.0x7,0xff10.0x6
0b05cc  bmov 0xfdb2.0x6,0xfd66.0x1
0b05d0  bmov 0xfdb2.0x5,0xfd66.0x1
0b05d4  bmov 0xfdb2.0x4,0xfd6a.0x8
0b05d8  bmov 0xfdb2.0x3,0xfd66.0x1
0b05dc  LAB_0b05dc: bset 0xfdb2.0x1
0b05de  bmov 0xfdb2.0x0,0xfd66.0x5
0b05e2  movb RL6,0xfdb2
0b05e6  movb 0xd124,RL6
0b05ea  mov r12,0xe15a
0b05ee  shr r12,#0x6
0b05f0  mov r1,r12
0b05f2  movb 0xd125,RL1
0b05f6  mov r12,0xe15a
0b05fa  shl r12,#0x2
0b05fc  mov r2,r12
0b05fe  movb 0xd126,RL2
0b0602  movb RL3,0xcb36
0b0606  cmpb RL3,0xc7c8
0b060a  jmpr cc_ULE,0x0b0612
0b060c  movb RL1,0xcb36
0b0610  jmpr cc_UC,0x0b0616
0b0612  LAB_0b0612: movb RL1,0xc7c8
0b0616  LAB_0b0616: movb RL6,RL1
0b0618  movbz r12,RL6
0b061a  movbz r13,0xc779
0b061e  calls 0x0a4e06
0b0622  movbs r12,RL4
0b0624  mov r13,#0x500
0b0628  calls 0x0a4854
0b062c  movb 0xc77a,RL4
0b0630  movb 0xc779,RL6
0b0634  movb 0xd127,RL6
0b0638  movb 0xd128,RL4
0b063c  mov r12,0xd0bc
0b0640  mov r13,#0x0
0b0642  mov r14,r12
0b0644  shl r12,#0x8
0b0646  shl r13,#0x8
0b0648  shr r14,#0x8
0b064a  or r13,r14
0b064c  sub r12,#0x1
0b064e  subc r13,#0x0
0b0650  mov r14,0x7f8
0b0654  calls 0x0a4528
0b0658  mov r12,r4
0b065a  calls 0x0a4c94
0b065e  movb 0xd129,RL4
0b0662  movb RL6,0xcb36
0b0666  movb 0xd12a,RL6
0b066a  mov r6,[r0+]
0b066c  rets
*/
