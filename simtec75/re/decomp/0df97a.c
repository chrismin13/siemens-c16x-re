// idle_floor_from_cal @ 0df97a  (88 bytes)

/* Default for the lowest allowed idle speed: the last coolant point (axis 0x70EF6 at 255) of the
   idle map 0x7D014 = 780 rpm, or with an automated gearbox (0xFDC4.7) the smaller of 0x7CFFC and
   0x7D008; written to 0xE774 and 0xE772. Called from 0ddd86 when nothing valid is saved (reset mask
   0xE776.8) or a saved value is above 1488 rpm */

void idle_floor_from_cal(void)

{
  ushort uVar1;
  
  lib_axis_idx_a_u8(0xef6,0x1c,0xff);
  if ((v_start_gear_flags & 0x80) == 0) {
    uVar1 = lib_split1d_step_u16(0x1014,0x1f);
  }
  else {
    v_idle_floor_nv = lib_split1d_step_u16(0xffc,0x1f);
    uVar1 = lib_split1d_step_u16(0x1008,0x1f);
    if (v_idle_floor_nv <= uVar1) {
      uVar1 = v_idle_floor_nv;
    }
  }
  v_idle_floor_nv = uVar1;
  v_idle_floor_auto_gear = v_idle_floor_nv;
  return;
}


/* ---- disassembly ----
0df97a  mov r12,#0xef6
0df97e  mov r13,#0x1c
0df982  mov r14,#0xff
0df986  calls 0x0a33a8
0df98a  jnb 0xfdc4.0x7,0x0df9b8
0df98e  mov r12,#0xffc
0df992  mov r13,#0x1f
0df996  calls 0x0a3364
0df99a  mov 0xe774,r4
0df99e  mov r12,#0x1008
0df9a2  mov r13,#0x1f
0df9a6  calls 0x0a3364
0df9aa  mov r12,r4
0df9ac  cmp r12,0xe774
0df9b0  jmpr cc_NC,0x0df9c8
0df9b2  mov 0xe774,r12
0df9b6  jmpr cc_UC,0x0df9c8
0df9b8  LAB_0df9b8: mov r12,#0x1014
0df9bc  mov r13,#0x1f
0df9c0  calls 0x0a3364
0df9c4  mov 0xe774,r4
0df9c8  LAB_0df9c8: mov r12,0xe774
0df9cc  mov 0xe772,r12
0df9d0  rets
*/
