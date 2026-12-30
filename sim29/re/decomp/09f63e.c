// diag_hist_low_fuel_100ms @ 09f63e  (260 bytes)

/* 100 ms Q2 (task 0x27 0d29d4): at idle/crank (0xFD30.8/.9), on fuel level 0xD7EF<0xF1963 falling
   edge, increments 0xC206 & shifts distance/48 into 5-slot ring 0xC2A4..0xC2AC */

void diag_hist_low_fuel_100ms(void)

{
  short sVar1;
  undefined2 uVar2;
  byte bVar3;
  ushort uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  
  uVar4 = v_eng_state_flags;
  if (((uVar4 & 0x100) == 0) && (uVar4 = v_eng_state_flags, (uVar4 & 0x200) == 0)) {
    uVar4 = v_baro_hist_flags;
    v_baro_hist_flags = uVar4 & 0xfdff;
  }
  else {
    bVar3 = DAT_00d7ef;
    if (DAT_0f1963 < bVar3) {
      uVar4 = v_baro_hist_flags;
      v_baro_hist_flags = uVar4 | 0x200;
      return;
    }
    bVar3 = DAT_00d7ef;
    if ((bVar3 < DAT_0f1963) && (uVar4 = v_baro_hist_flags, (uVar4 & 0x200) != 0)) {
      uVar5 = v_nvm_low_fuel_cnt;
      uVar5 = lib_add_sat_u8(uVar5,1);
      v_nvm_low_fuel_cnt = uVar5;
      sVar1 = DAT_00c2ac;
      if (sVar1 == 0) {
        sVar1 = DAT_00c2aa;
        if (sVar1 == 0) {
          sVar1 = DAT_00c2a8;
          if (sVar1 == 0) {
            sVar1 = DAT_00c2a6;
            if (sVar1 == 0) {
              sVar1 = v_nvm_low_fuel_ring;
              if (sVar1 == 0) {
                uVar6 = v_odo_total_lo;
                uVar2 = v_odo_total_hi;
                uVar6 = lib_div_u32_u16_rnd_sat(uVar6,uVar2,0x30);
                v_nvm_low_fuel_ring = uVar6;
              }
              else {
                uVar6 = v_odo_total_lo;
                uVar2 = v_odo_total_hi;
                uVar6 = lib_div_u32_u16_rnd_sat(uVar6,uVar2,0x30);
                DAT_00c2a6 = uVar6;
              }
            }
            else {
              uVar6 = v_odo_total_lo;
              uVar2 = v_odo_total_hi;
              uVar6 = lib_div_u32_u16_rnd_sat(uVar6,uVar2,0x30);
              DAT_00c2a8 = uVar6;
            }
          }
          else {
            uVar6 = v_odo_total_lo;
            uVar2 = v_odo_total_hi;
            uVar6 = lib_div_u32_u16_rnd_sat(uVar6,uVar2,0x30);
            DAT_00c2aa = uVar6;
          }
        }
        else {
          uVar6 = v_odo_total_lo;
          uVar2 = v_odo_total_hi;
          uVar6 = lib_div_u32_u16_rnd_sat(uVar6,uVar2,0x30);
          DAT_00c2ac = uVar6;
        }
      }
      else {
        uVar6 = DAT_00c2a6;
        v_nvm_low_fuel_ring = uVar6;
        uVar6 = DAT_00c2a8;
        DAT_00c2a6 = uVar6;
        uVar6 = DAT_00c2aa;
        DAT_00c2a8 = uVar6;
        DAT_00c2aa = sVar1;
        uVar6 = v_odo_total_lo;
        uVar2 = v_odo_total_hi;
        uVar6 = lib_div_u32_u16_rnd_sat(uVar6,uVar2,0x30);
        DAT_00c2ac = uVar6;
      }
      uVar4 = v_baro_hist_flags;
      v_baro_hist_flags = uVar4 & 0xfdff;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
09f63e  jb 0xfd30.0x8,0x09f64a
09f642  jb 0xfd30.0x9,0x09f64a
09f646  jmpa cc_UC,0x09f73e
09f64a  LAB_09f64a: movb RL4,0xd7ef
09f64e  cmpb RL4,0x1963
09f652  jmpr cc_ULE,0x09f658
09f654  bset 0xfd1c.0x9
09f656  rets
09f658  LAB_09f658: movb RL4,0xd7ef
09f65c  cmpb RL4,0x1963
09f660  jmpr cc_NC,0x09f740
09f662  jnb 0xfd1c.0x9,0x09f740
09f666  movbz r12,0xc206
09f66a  mov r13,#0x1
09f66c  calls 0x09853e
09f670  movb 0xc206,RL4
09f674  mov r4,0xc2ac
09f678  cmp r4,#0x0
09f67a  jmpr cc_EQ,0x09f6ae
09f67c  mov r5,0xc2a6
09f680  mov 0xc2a4,r5
09f684  mov r2,0xc2a8
09f688  mov 0xc2a6,r2
09f68c  mov r3,0xc2aa
09f690  mov 0xc2a8,r3
09f694  mov 0xc2aa,r4
09f698  mov r12,0xc2b8
09f69c  mov r13,0xc2ba
09f6a0  mov r14,#0x30
09f6a4  calls 0x09888e
09f6a8  mov 0xc2ac,r4
09f6ac  jmpr cc_UC,0x09f73a
09f6ae  LAB_09f6ae: mov r4,0xc2aa
09f6b2  cmp r4,#0x0
09f6b4  jmpr cc_EQ,0x09f6cc
09f6b6  mov r12,0xc2b8
09f6ba  mov r13,0xc2ba
09f6be  mov r14,#0x30
09f6c2  calls 0x09888e
09f6c6  mov 0xc2ac,r4
09f6ca  jmpr cc_UC,0x09f73a
09f6cc  LAB_09f6cc: mov r4,0xc2a8
09f6d0  cmp r4,#0x0
09f6d2  jmpr cc_EQ,0x09f6ea
09f6d4  mov r12,0xc2b8
09f6d8  mov r13,0xc2ba
09f6dc  mov r14,#0x30
09f6e0  calls 0x09888e
09f6e4  mov 0xc2aa,r4
09f6e8  jmpr cc_UC,0x09f73a
09f6ea  LAB_09f6ea: mov r4,0xc2a6
09f6ee  cmp r4,#0x0
09f6f0  jmpr cc_EQ,0x09f708
09f6f2  mov r12,0xc2b8
09f6f6  mov r13,0xc2ba
09f6fa  mov r14,#0x30
09f6fe  calls 0x09888e
09f702  mov 0xc2a8,r4
09f706  jmpr cc_UC,0x09f73a
09f708  LAB_09f708: mov r4,0xc2a4
09f70c  cmp r4,#0x0
09f70e  jmpr cc_EQ,0x09f726
09f710  mov r12,0xc2b8
09f714  mov r13,0xc2ba
09f718  mov r14,#0x30
09f71c  calls 0x09888e
09f720  mov 0xc2a6,r4
09f724  jmpr cc_UC,0x09f73a
09f726  LAB_09f726: mov r12,0xc2b8
09f72a  mov r13,0xc2ba
09f72e  mov r14,#0x30
09f732  calls 0x09888e
09f736  mov 0xc2a4,r4
09f73a  LAB_09f73a: bclr 0xfd1c.0x9
09f73c  rets
09f73e  LAB_09f73e: bclr 0xfd1c.0x9
09f740  LAB_09f740: rets
*/
