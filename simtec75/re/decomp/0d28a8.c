// tq_alt_load @ 0d28a8  (112 bytes)

/* Alternator load, every 10 ms. Battery voltage (0xCD3A x 256) is smoothed into 0xE616 with
   197/65536 per pass both ways (cal 0x7054C/0x7054E, about 3.3 s); 0xE614 = map 0x92508(0xE616) -
   0x8000, X/32 Nm, negative = drag. In the first 3 s after the start (cal 0x706F6 = 30, compared
   with 0xE742) 0xE614 = 0 and 0xE616 is held at cal 0x70836 */

void tq_alt_load(void)

{
  ushort uVar1;
  short sVar2;
  
  uVar1 = (ushort)v_ubatt * 0x100;
  if (c_tq_alt_start_delay <= v_run_time_100ms) {
    if (v_ubat_f_tq < uVar1) {
      v_ubat_f_tq = lib_lerp_u16(v_ubat_f_tq,uVar1,c_tq_alt_filt_up);
    }
    else {
      v_ubat_f_tq = lib_lerp_u16(v_ubat_f_tq,uVar1,c_tq_alt_filt_dn);
    }
    sVar2 = lib_map1d_u16_x16(0xa508,v_ubat_f_tq);
    v_tq_alt_load = sVar2 + -0x8000;
    return;
  }
  if (c_tq_alt_volt_init == 0) {
    v_tq_alt_load = 0;
    v_ubat_f_tq = uVar1;
    return;
  }
  v_tq_alt_load = 0;
  v_ubat_f_tq = c_tq_alt_volt_init;
  return;
}


/* ---- disassembly ----
0d28a8  movbz r12,0xcd3a
0d28ac  shl r12,#0x8
0d28ae  mov r13,0xe742
0d28b2  cmp r13,0x6f6
0d28b6  jmpr cc_C,0x0d28fc
0d28b8  cmp r12,0xe616
0d28bc  jmpr cc_ULE,0x0d28d4
0d28be  mov r14,r12
0d28c0  mov r12,0xe616
0d28c4  mov r13,r14
0d28c6  mov r14,0x54e
0d28ca  calls 0x0a438a
0d28ce  mov 0xe616,r4
0d28d2  jmpr cc_UC,0x0d28e6
0d28d4  LAB_0d28d4: mov r13,r12
0d28d6  mov r12,0xe616
0d28da  mov r14,0x54c
0d28de  calls 0x0a438a
0d28e2  mov 0xe616,r4
0d28e6  LAB_0d28e6: mov r12,#0xa508
0d28ea  mov r13,0xe616
0d28ee  calls 0x0a363a
0d28f2  add r4,#0x8000
0d28f6  mov 0xe614,r4
0d28fa  rets
0d28fc  LAB_0d28fc: mov r13,0x836
0d2900  cmp r13,#0x0
0d2902  jmpr cc_ULE,0x0d290e
0d2904  mov 0xe614,0xff1c
0d2908  mov 0xe616,r13
0d290c  rets
0d290e  LAB_0d290e: mov 0xe614,0xff1c
0d2912  mov 0xe616,r12
0d2916  rets
*/
