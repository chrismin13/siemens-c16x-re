// idle_reserve_adapt @ 0bc156  (92 bytes)

/* Would learn an extra torque reserve for idle every 100 ms (task 0x8A), only while idling: 0xD3E8
   += curve 0x7DBE2 by throttle angle - 0x8000, kept between cal 0x70972 and 0x70970. Both are 0 in
   the stock file, so 0xD3E8 stays 0 (0bc194 to 0bc1aa) */

void idle_reserve_adapt(void)

{
  short sVar1;
  
  if ((v_eng_flags & 4) != 0) {
    lib_axis_set_a_u16(0x9ec,0x1d,v_thr_angle);
    sVar1 = lib_split1d_u16(0x1be2,0x1f);
    v_idle_res_adapt = lib_add_sat_s16(v_idle_res_adapt,sVar1 + -0x8000);
    if (c_idle_res_adapt_max < v_idle_res_adapt) {
      v_idle_res_adapt = c_idle_res_adapt_max;
    }
    else if (v_idle_res_adapt < c_idle_res_adapt_min) {
      v_idle_res_adapt = c_idle_res_adapt_min;
    }
  }
  return;
}


/* ---- disassembly ----
0bc156  mov [-r0],r8
0bc158  jnb 0xfdbe.0x2,0x0bc1ae
0bc15c  mov r12,#0x9ec
0bc160  mov r13,#0x1d
0bc164  mov r14,0xd0bc
0bc168  calls 0x0a30b6
0bc16c  mov r12,#0x1be2
0bc170  mov r13,#0x1f
0bc174  calls 0x0a31a0
0bc178  mov r8,r4
0bc17a  sub r8,#0x8000
0bc17e  mov r12,0xd3e8
0bc182  mov r13,r8
0bc184  calls 0x0a4270
0bc188  mov r8,r4
0bc18a  cmp r8,0x970
0bc18e  jmpr cc_SLE,0x0bc19a
0bc190  mov r8,0x970
0bc194  mov 0xd3e8,r8
0bc198  jmpr cc_UC,0x0bc1ae
0bc19a  LAB_0bc19a: cmp r8,0x972
0bc19e  jmpr cc_SGE,0x0bc1aa
0bc1a0  mov r8,0x972
0bc1a4  mov 0xd3e8,r8
0bc1a8  jmpr cc_UC,0x0bc1ae
0bc1aa  LAB_0bc1aa: mov 0xd3e8,r8
0bc1ae  LAB_0bc1ae: mov r8,[r0+]
0bc1b0  rets
*/
