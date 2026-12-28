// drv_speed_scaling @ 0b8628  (68 bytes)

/* Works out the two speed factors from the tyre circumference: 0xD348 = 50000 x 2 x cal 0x701D9 /
   circumference (0b8648) and 0xC8B4 = circumference x 64 / 100 (0b8664). Circumference = stored
   value 0xC8B3 when 0xFD48.7, else cal 0x7011E = 198 cm. Runs at start after the stored value is
   read (0b8622) and after the workshop tool writes a new one (0b85c6) */

void drv_speed_scaling(void)

{
  byte bVar1;
  
  bVar1 = c_tyre_circ_default;
  if ((DAT_00fd48 & 0x80) != 0) {
    bVar1 = v_tyre_circ_cm;
  }
  v_speed_pulse_scale = lib_muldiv_u16_rnd_sat(50000,(ushort)c_speed_pulses << 1,bVar1);
  v_tyre_dist_scale = lib_div_u32_u16_rnd_sat((ushort)bVar1 * 0x40,0,100);
  return;
}


/* ---- disassembly ----
0b8628  mov [-r0],r6
0b862a  jb 0xfd48.0x7,0x0b8634
0b862e  movb RL6,0x11e
0b8632  jmpr cc_UC,0x0b8638
0b8634  LAB_0b8634: movb RL6,0xc8b3
0b8638  LAB_0b8638: mov r12,#0xc350
0b863c  movbz r13,0x1d9
0b8640  shl r13,#0x1
0b8642  movbz r14,RL6
0b8644  calls 0x0a461a
0b8648  mov 0xd348,r4
0b864c  movbz r12,RL6
0b864e  mov r6,#0x40
0b8652  mulu r12,r6
0b8654  mov r13,0xfe0c
0b8658  mov r12,0xfe0e
0b865c  mov r14,#0x64
0b8660  calls 0x0a4528
0b8664  movb 0xc8b4,RL4
0b8668  mov r6,[r0+]
0b866a  rets
*/
