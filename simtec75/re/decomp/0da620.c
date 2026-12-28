// lam_fullload_open_loop @ 0da620  (104 bytes)

/* sets 0xFD80.9 (full-load open loop) when load byte 0xD6DF > map 0x73297(coolant) (flat 110);
   clears after 0x70314 (128) toggle passes below map - 0x701FE (0) */

void lam_fullload_open_loop(void)

{
  ushort uVar1;
  byte bVar2;
  
  lib_axis_set_a_u8(0xa95,0x1c,v_ect);
  if ((v_eng_fc_flags & 0x200) == 0) {
    bVar2 = lib_split1d_u8((short)&m_lam_fl_load_thr,0x1c);
    if (bVar2 < v_air_charge_pred._1_1_) {
      v_eng_fc_flags = v_eng_fc_flags | 0x200;
      DAT_00cc0b = c_lam_fl_exit_passes;
    }
  }
  else {
    bVar2 = lib_split1d_u8((short)&m_lam_fl_load_thr,0x1c);
    uVar1 = v_eng_fc_flags;
    if ((short)(ushort)v_air_charge_pred._1_1_ < (short)((ushort)bVar2 - (ushort)c_lam_fl_load_hyst)
       ) {
      if ((v_eng_fc_flags & 0x400) == 0) {
        v_eng_fc_flags = v_eng_fc_flags | 0x400;
        return;
      }
      v_eng_fc_flags = v_eng_fc_flags & 0xfbff;
      if (DAT_00cc0b != '\0') {
        DAT_00cc0b = DAT_00cc0b + -1;
        return;
      }
      v_eng_fc_flags = uVar1 & 63999;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0da620  mov r12,#0xa95
0da624  mov r13,#0x1c
0da628  movbz r14,0xcb55
0da62c  calls 0x0a3002
0da630  jnb 0xfd80.0x9,0x0da66a
0da634  mov r12,#0x3297
0da638  mov r13,#0x1c
0da63c  calls 0x0a3168
0da640  movbz r12,RL4
0da642  movbz r13,0x1fe
0da646  sub r12,r13
0da648  movbz r13,0xd6df
0da64c  cmp r12,r13
0da64e  jmpr cc_SLE,0x0da686
0da650  jnb 0xfd80.0xa,0x0da666
0da654  bclr 0xfd80.0xa
0da656  movb RL1,0xcc0b
0da65a  jmpr cc_EQ,0x0da662
0da65c  addb 0xcc0b,0xff1e
0da660  rets
0da662  LAB_0da662: bclr 0xfd80.0x9
0da664  rets
0da666  LAB_0da666: bset 0xfd80.0xa
0da668  rets
0da66a  LAB_0da66a: mov r12,#0x3297
0da66e  mov r13,#0x1c
0da672  calls 0x0a3168
0da676  cmpb RL4,0xd6df
0da67a  jmpr cc_NC,0x0da686
0da67c  bset 0xfd80.0x9
0da67e  movb RL1,0x314
0da682  movb 0xcc0b,RL1
0da686  LAB_0da686: rets
*/
