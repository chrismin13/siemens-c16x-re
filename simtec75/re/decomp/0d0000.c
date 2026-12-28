// thr_adapt_init @ 0d0000  (214 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* throttle adaptation init: defaults or stored stops; E494=closed TPS1+70401, E496=closed
   TPS2-70401, D0C0 = rest (limp-home) angle above closed */

void thr_adapt_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  v_tps_start_flags = v_tps_start_flags | 0xa0;
  fuel_cyl_disable_mask();
  if ((v_tps_start_flags & 0x10) == 0) {
    v_thr_adapt_state = 0;
    DAT_00cb6a = c_thr_adapt_timeout_b;
    v_tps_start_flags = v_tps_start_flags | 0x40;
    v_thr_zero_tps1 = lib_add_sat_u16(v_thr_closed_tps1,c_thr_adapt_zero_margin);
    v_thr_zero_tps2 = lib_sub_sat_u16(v_thr_closed_tps2,c_thr_adapt_zero_margin);
  }
  else {
    v_thr_closed_tps1 = (ushort)c_thr_stop_default_1 << 2;
    v_thr_closed_tps2 = (ushort)c_thr_stop_default_2 << 2;
    v_thr_adapt_state = 1;
    DAT_00cb6a = c_thr_adapt_timeout_a;
    v_thr_rest_tps1 = (ushort)c_thr_stop_def_c << 2;
    v_thr_rest_tps2 = (ushort)c_thr_rest_def_tps2 << 2;
    v_thr_zero_tps1 = v_thr_closed_tps1;
    v_thr_zero_tps2 = v_thr_closed_tps2;
    v_tps_start_flags = v_tps_start_flags | 0x40;
  }
  DAT_00cb6b = 0;
  _v_thr_adapt_flags = 0;
  obd_fault_heal(0x3e);
  DAT_00fda4 = DAT_00fda4 & 0xbfff | ((v_flt_status_tmp & 2) >> 1) << 0xe;
  uVar1 = lib_sub_sat_u16(v_thr_rest_tps1,v_thr_zero_tps1);
  uVar2 = lib_mul_u16_shrn_sat(uVar1,c_thr_angle_gain,10);
  uVar1 = lib_sub_sat_u16(v_thr_zero_tps2,v_thr_rest_tps2);
  uVar3 = lib_mul_u16_shrn_sat(uVar1,c_thr_angle_gain,10);
  v_thr_rest_angle = (uVar2 >> 1) + (uVar3 >> 1);
  v_thr_adapt_cmd = v_thr_rest_angle;
  v_thr_setpoint = v_thr_rest_angle;
  return;
}


/* ---- disassembly ----
0d0000  bset 0xfd6a.0x7
0d0002  bset 0xfd6a.0x5
0d0004  calls 0x0baece
0d0008  bset 0xfd6a.0x6
0d000a  jnb 0xfd6a.0x4,0x0d004e
0d000e  movbz r12,0x3fc
0d0012  shl r12,#0x2
0d0014  mov 0xe494,r12
0d0018  movbz r13,0x3fd
0d001c  shl r13,#0x2
0d001e  mov 0xe496,r13
0d0022  mov r14,#0x1
0d0024  mov 0xe498,r14
0d0028  movb RL1,0x329
0d002c  movb 0xcb6a,RL1
0d0030  mov 0xe48e,r12
0d0034  mov 0xe490,r13
0d0038  movbz r15,0x406
0d003c  shl r15,#0x2
0d003e  mov 0xe48a,r15
0d0042  movbz r2,0x407
0d0046  shl r2,#0x2
0d0048  mov 0xe48c,r2
0d004c  jmpr cc_UC,0x0d007a
0d004e  LAB_0d004e: mov 0xe498,0xff1c
0d0052  movb RL1,0x32a
0d0056  movb 0xcb6a,RL1
0d005a  mov r12,0xe48e
0d005e  movbz r13,0x401
0d0062  calls 0x0a42e6
0d0066  mov 0xe494,r4
0d006a  mov r12,0xe490
0d006e  movbz r13,0x401
0d0072  calls 0x0a4eb2
0d0076  mov 0xe496,r4
0d007a  LAB_0d007a: movb 0xcb6b,0xff1c
0d007e  mov 0xe49e,0xff1c
0d0082  mov r12,#0x3e
0d0086  calls 0x0b7548
0d008a  bmov 0xfda4.0xe,0xfd9c.0x1
0d008e  mov r12,0xe48a
0d0092  mov r13,0xe494
0d0096  calls 0x0a4eb2
0d009a  mov r12,r4
0d009c  mov r13,0x7ee
0d00a0  mov r14,#0xa
0d00a2  calls 0x0a4b52
0d00a6  shr r4,#0x1
0d00a8  mov [-r0],r4
0d00aa  mov r12,0xe496
0d00ae  mov r13,0xe48c
0d00b2  calls 0x0a4eb2
0d00b6  mov r12,r4
0d00b8  mov r13,0x7ee
0d00bc  mov r14,#0xa
0d00be  calls 0x0a4b52
0d00c2  shr r4,#0x1
0d00c4  mov r12,[r0+]
0d00c6  add r12,r4
0d00c8  mov 0xd0c0,r12
0d00cc  mov 0xe492,r12
0d00d0  mov 0xd0be,r12
0d00d4  rets
*/
