// mon_loss_tq_check @ 096c1c  (254 bytes)

/* slot 2 (40 ms, flow 0xE3C6): copies main loss tq 0xD376->0xD440; checks 0xD376 <
   ~(0x93FAC(rpm,ECT)<<6) debounced 0xF3F0C/0xF3F1B (1/12) -> 0xFD84.10 sub-code 5 (S75 0a7ed8) */

void mon_loss_tq_check(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  byte bVar5;
  char cVar6;
  byte bVar7;
  byte bVar8;
  undefined2 uVar9;
  
  cVar6 = v_mon_flow_slot2;
  v_mon_flow_slot2 = cVar6 + 'O';
  uVar1 = v_mon_loss_tq;
  uVar2 = v_mon_loss_tq_cpl;
  if (uVar1 != ~uVar2) {
    uVar1 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar1 | 0x80;
    uVar1 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar1 & 0xbfff;
  }
  uVar1 = v_mon_cpl_bits_b;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | ((uVar1 & 0x800) >> 0xb ^ 1) << 6;
  uVar1 = PSW;
  if ((uVar1 & 1) != 0) {
    uVar1 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar1 | 0x80;
    uVar1 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar1 & 0xbfff;
  }
  bVar5 = v_mon_loss_tq_margin;
  bVar7 = v_mon_loss_tq_margin_cpl;
  if (bVar5 != (byte)~bVar7) {
    uVar1 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar1 | 0x80;
    uVar1 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar1 & 0xbfff;
  }
  bVar5 = v_mon_loss_tq_cnt;
  bVar7 = v_mon_loss_tq_cnt_cpl;
  if (bVar5 != (byte)~bVar7) {
    uVar1 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar1 | 0x80;
    uVar1 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar1 & 0xbfff;
  }
  uVar1 = v_mon_enable_flags;
  if ((uVar1 & 0x8000) != 0) {
    uVar1 = v_tq_loss;
    uVar3 = v_mon_rpm;
    uVar4 = v_mon_ect;
    bVar7 = lib_map2d_u8_x8y8(0x7fac,uVar3,uVar4);
    uVar9 = lib_add_u16_s16_sat_s16(bVar7,(short)uVar1 >> 6);
    bVar8 = lib_s16_to_s8_sat(uVar9);
    v_mon_loss_tq_margin = bVar8;
    v_mon_loss_tq_margin_cpl = ~bVar8;
    bVar5 = v_mon_loss_tq_margin;
    if (bVar8 != bVar5) {
      uVar2 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar2 | 0x80;
      uVar2 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar2 & 0xbfff;
    }
    if ((short)uVar1 < (short)~((ushort)bVar7 << 6)) {
      mon_cnt_inc(0xe372,0xe374,c_mon_loss_tq_step,c_mon_loss_tq_lim);
      uVar2 = PSW;
      if ((uVar2 & 0x40) != 0) {
        uVar2 = v_mon_tq_flags;
        v_mon_tq_flags = uVar2 | 0x400;
        uVar2 = v_mon_cpl_bits_b;
        v_mon_cpl_bits_b = uVar2 & 0xf7ff;
        uVar2 = v_mon_tq_flags;
        if ((uVar2 & 0x400) == 0) {
          uVar2 = v_mon_wdm_flags;
          v_mon_wdm_flags = uVar2 | 0x80;
          uVar2 = v_mon_cpl_bits_b;
          v_mon_cpl_bits_b = uVar2 & 0xbfff;
        }
      }
    }
    else {
      mon_cnt_dec(0xe372,0xe374);
    }
    v_mon_loss_tq = uVar1;
    v_mon_loss_tq_cpl = ~uVar1;
    uVar2 = v_mon_loss_tq;
    if (uVar1 != uVar2) {
      uVar1 = v_mon_wdm_flags;
      v_mon_wdm_flags = uVar1 | 0x80;
      uVar1 = v_mon_cpl_bits_b;
      v_mon_cpl_bits_b = uVar1 & 0xbfff;
    }
  }
  cVar6 = v_mon_flow_slot2;
  v_mon_flow_slot2 = cVar6 << 4;
  return;
}


/* ---- disassembly ----
096c1c  mov [-r0],r9
096c1e  mov [-r0],r7
096c20  mov [-r0],r6
096c22  movb RL4,#0x4f
096c26  addb 0xe3c6,RL4
096c2a  mov r4,0xd440
096c2e  mov r4,0xd440
096c32  mov r5,0xd442
096c36  cpl r5
096c38  cmp r4,r5
096c3a  jmpr cc_EQ,0x096c40
096c3c  bset 0xfd9a.0x7
096c3e  bclr 0xfdf0.0xe
096c40  LAB_096c40: bmovn 0xff10.0x6,0xfdf0.0xb
096c44  bcmp 0xfd84.0xa,0xff10.0x6
096c48  jnb 0xff10.0x0,0x096c50
096c4c  bset 0xfd9a.0x7
096c4e  bclr 0xfdf0.0xe
096c50  LAB_096c50: movb RL4,0xe373
096c54  movb RL5,0xe375
096c58  cplb RL5
096c5a  cmpb RL4,RL5
096c5c  jmpr cc_EQ,0x096c62
096c5e  bset 0xfd9a.0x7
096c60  bclr 0xfdf0.0xe
096c62  LAB_096c62: movb RL4,0xe372
096c66  movb RL5,0xe374
096c6a  cplb RL5
096c6c  cmpb RL4,RL5
096c6e  jmpr cc_EQ,0x096c74
096c70  bset 0xfd9a.0x7
096c72  bclr 0xfdf0.0xe
096c74  LAB_096c74: jnb 0xfd58.0xf,0x096d08
096c78  mov r9,0xd376
096c7c  mov r12,#0x7fac
096c80  movbz r13,0xe2ce
096c84  movbz r14,0xe305
096c88  calls 0x0978a6
096c8c  movb RL7,RL4
096c8e  movbz r12,RL7
096c90  mov r13,r9
096c92  ashr r13,#0x6
096c94  calls 0x098570
096c98  mov r12,r4
096c9a  calls 0x098f5c
096c9e  movb RL6,RL4
096ca0  movb 0xe373,RL6
096ca4  movb RL4,RL6
096ca6  cplb RL4
096ca8  movb 0xe375,RL4
096cac  cmpb RL6,0xe373
096cb0  jmpr cc_EQ,0x096cb6
096cb2  bset 0xfd9a.0x7
096cb4  bclr 0xfdf0.0xe
096cb6  LAB_096cb6: movbz r4,RL7
096cb8  shl r4,#0x6
096cba  cpl r4
096cbc  cmp r9,r4
096cbe  jmpr cc_SGE,0x096ce6
096cc0  mov r12,#0xe372
096cc4  mov r13,#0xe374
096cc8  movbz r14,0x3f0c
096ccc  movbz r15,0x3f1b
096cd0  calls 0x094002
096cd4  jnb 0xff10.0x6,0x096cf2
096cd8  bset 0xfd84.0xa
096cda  bclr 0xfdf0.0xb
096cdc  jb 0xfd84.0xa,0x096cf2
096ce0  bset 0xfd9a.0x7
096ce2  bclr 0xfdf0.0xe
096ce4  jmpr cc_UC,0x096cf2
096ce6  LAB_096ce6: mov r12,#0xe372
096cea  mov r13,#0xe374
096cee  calls 0x094046
096cf2  LAB_096cf2: mov 0xd440,r9
096cf6  mov r4,r9
096cf8  cpl r4
096cfa  mov 0xd442,r4
096cfe  cmp r9,0xd440
096d02  jmpr cc_EQ,0x096d08
096d04  bset 0xfd9a.0x7
096d06  bclr 0xfdf0.0xe
096d08  LAB_096d08: movbz r4,0xe3c6
096d0c  shl r4,#0x4
096d0e  movb 0xe3c6,RL4
096d12  mov r6,[r0+]
096d14  mov r7,[r0+]
096d16  mov r9,[r0+]
096d18  rets
*/
