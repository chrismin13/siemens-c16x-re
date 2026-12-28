// ac_vacuum_reaction @ 0aef42  (74 bytes)

/* Would end the warm-up of the catalyst for this drive when the brakes lack vacuum: clears
   0xFDC4.0, .11, .12, .13, the timers 0xF630 and 0xF632 and 0xE6EC, and sets 0xFD2A.7, which blocks
   a new catalyst warm-up (0da09c). Called every 100 ms from 0aeefe. Never happens with the stock
   calibration: the manifold pressure would have to exceed the limit map 0x90BAC + cal 0x708E4 =
   32767 counts (272 kPa on top) */

void ac_vacuum_reaction(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = lib_add_sat_u16(v_booster_p,c_ac_vac_d10e_ofs);
  if (v_air_p_man < uVar1) {
    uVar2 = lib_map2d_u16_x8y16(0x8bac,v_rpm32,v_air_p_amb);
    uVar1 = lib_add_u16_s16_sat_u16(uVar2,c_ac_vac_ofs);
    if (uVar1 < v_air_p_man) {
      v_start_gear_flags = v_start_gear_flags & 0xc7fe;
      v_tmr_catstart_window = 0;
      v_tmr_catstart_lean = 0;
      v_catstart_lean_ofs = 0;
      DAT_00fd2a = DAT_00fd2a | 0x80;
    }
  }
  return;
}


/* ---- disassembly ----
0aef42  mov r12,0xd10e
0aef46  mov r13,0x566
0aef4a  calls 0x0a42e6
0aef4e  cmp r4,0xd702
0aef52  jmpr cc_ULE,0x0aef8a
0aef54  mov r12,#0x8bac
0aef58  movbz r13,0xcada
0aef5c  mov r14,0xd706
0aef60  calls 0x0a3c84
0aef64  mov r12,r4
0aef66  mov r13,0x8e4
0aef6a  calls 0x0a42f4
0aef6e  cmp r4,0xd702
0aef72  jmpr cc_NC,0x0aef8a
0aef74  bclr 0xfdc4.0xd
0aef76  bclr 0xfdc4.0xc
0aef78  bclr 0xfdc4.0x0
0aef7a  bclr 0xfdc4.0xb
0aef7c  mov 0xf632,0xff1c
0aef80  mov 0xf630,0xff1c
0aef84  mov 0xe6ec,0xff1c
0aef88  bset 0xfd2a.0x7
0aef8a  LAB_0aef8a: rets
*/
