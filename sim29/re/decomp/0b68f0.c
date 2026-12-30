// fuel_cut_ramp_step_cb @ 0b68f0  (204 bytes)

/* 10 ms soft-timer 18 (0xF7F6) callback: advance phase 0xE17E (1..4), map via 0x92DD2 -> 0x92DAE ->
   0xE179, reload hold from 0x92DBA/DC6 */

void fuel_cut_ramp_step_cb(void)

{
  byte bVar1;
  char cVar2;
  ushort uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  
  cVar2 = v_fuel_cut_ramp_mode;
  if (cVar2 != '\0') {
    DAT_00e17f = 0;
    cVar2 = DAT_00e17a;
    if (cVar2 == '\0') {
      uVar5 = DAT_00e17e;
      uVar4 = lib_add_sat_u8(uVar5,1);
      DAT_00e17e = uVar4;
      uVar5 = v_fuel_cut_ramp_mode;
      uVar4 = lib_step2d_u8_x8y8(0x6dd2,uVar5,uVar4);
      DAT_00e17c = uVar4;
      uVar5 = v_fuel_cut_ramp_mode;
      uVar5 = lib_step2d_u8_x8y8(0x6dae,uVar5,uVar4);
      v_fuel_cut_ramp_idx = uVar5;
      uVar3 = v_ign_flags_b;
      v_ign_flags_b = uVar3 & 0xf7ff;
      cVar2 = DAT_00e17e;
      if (cVar2 != '\x04') {
        uVar3 = v_ign_flags_b;
        v_ign_flags_b = uVar3 | 0x800;
        uVar3 = v_sys_cfg_flags;
        if ((uVar3 & 8) == 0) {
          uVar5 = v_gear_mt;
          uVar4 = v_rpm_u8;
          uVar5 = lib_map2d_u8_x8y8(0x6dba,uVar5,uVar4);
          DAT_00e17b = uVar5;
        }
        else {
          uVar3 = v_sys_cfg_flags;
          if (((uVar3 & 8) == 0) || (DAT_0f22a1 == '\0')) {
            uVar5 = v_gear_at;
            uVar4 = v_rpm_u8;
            uVar5 = lib_map2d_u8_x8y8(0x6dc6,uVar5,uVar4);
            DAT_00e17b = uVar5;
          }
          else {
            DAT_00e17b = 0;
          }
        }
        bVar1 = DAT_00e17b;
        bVar1 = bVar1 >> 2;
        DAT_00e17a = bVar1;
        if (bVar1 != 0) {
          DAT_00e17a = bVar1 - 1;
        }
        DAT_00f7f6 = 1;
        return;
      }
      uVar3 = v_ign_flags_b;
      v_ign_flags_b = uVar3 & 0xfdff;
      DAT_00e17e = 1;
      v_fuel_cut_ramp_mode = 0;
      DAT_00f7f6 = 0;
      return;
    }
    cVar2 = DAT_00e17a;
    DAT_00e17a = cVar2 + -1;
    DAT_00f7f6 = 1;
  }
  return;
}


/* ---- disassembly ----
0b68f0  movb RL4,0xe17d
0b68f4  cmpb RL4,#0x0
0b68f6  jmpr cc_EQ,0x0b69ba
0b68f8  movb 0xe17f,0xff1c
0b68fc  movb RL5,0xe17a
0b6900  cmpb RL5,#0x0
0b6902  jmpr cc_NE,0x0b69b0
0b6904  movbz r12,0xe17e
0b6908  mov r13,#0x1
0b690a  calls 0x09853e
0b690e  movb 0xe17e,RL4
0b6912  mov r12,#0x6dd2
0b6916  movbz r13,0xe17d
0b691a  movbz r14,RL4
0b691c  calls 0x0983a4
0b6920  movb 0xe17c,RL4
0b6924  mov r12,#0x6dae
0b6928  movbz r13,0xe17d
0b692c  movbz r14,RL4
0b692e  calls 0x0983a4
0b6932  movb 0xe179,RL4
0b6936  bclr 0xfd3a.0xb
0b6938  movb RL5,0xe17e
0b693c  cmpb RL5,#0x4
0b693e  jmpr cc_NE,0x0b6952
0b6940  bclr 0xfd3a.0x9
0b6942  movb RL3,#0x1
0b6944  movb 0xe17e,RL3
0b6948  movb 0xe17d,0xff1c
0b694c  mov 0xf7f6,0xff1c
0b6950  rets
0b6952  LAB_0b6952: bset 0xfd3a.0xb
0b6954  jb 0xfdf4.0x3,0x0b696e
0b6958  mov r12,#0x6dba
0b695c  movbz r13,0xe062
0b6960  movbz r14,0xe2c0
0b6964  calls 0x0978a6
0b6968  movb 0xe17b,RL4
0b696c  jmpr cc_UC,0x0b6994
0b696e  LAB_0b696e: jnb 0xfdf4.0x3,0x0b6980
0b6972  movb RL4,0x22a1
0b6976  cmpb RL4,#0x0
0b6978  jmpr cc_EQ,0x0b6980
0b697a  movb 0xe17b,0xff1c
0b697e  jmpr cc_UC,0x0b6994
0b6980  LAB_0b6980: mov r12,#0x6dc6
0b6984  movbz r13,0xe063
0b6988  movbz r14,0xe2c0
0b698c  calls 0x0978a6
0b6990  movb 0xe17b,RL4
0b6994  LAB_0b6994: movbz r4,0xe17b
0b6998  shr r4,#0x2
0b699a  movb 0xe17a,RL4
0b699e  cmpb RL4,#0x0
0b69a0  jmpr cc_ULE,0x0b69a8
0b69a2  subb RL4,#0x1
0b69a4  movb 0xe17a,RL4
0b69a8  LAB_0b69a8: mov r4,#0x1
0b69aa  mov 0xf7f6,r4
0b69ae  rets
0b69b0  LAB_0b69b0: addb 0xe17a,0xff1e
0b69b4  mov r4,#0x1
0b69b6  mov 0xf7f6,r4
0b69ba  LAB_0b69ba: rets
*/
