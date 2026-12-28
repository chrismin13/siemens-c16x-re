// tq_gear_limit @ 0d21bc  (100 bytes)

/* Highest torque allowed per gear, every 100 ms (0ce826): 0xE5EA = map 0x9249C(rpm, gear) - 0x8000
   - loss 0xE646; types 1 and 3 (Easytronic) use 0x924A8. Cal 0x704DE other than 0 = no limit.
   Stock: switch 0, but every cell is 65535, so the result stays at 0x7FFF = no limit */

void tq_gear_limit(void)

{
  short sVar1;
  
  if (c_tq_gear_limit_off != '\0') {
    v_tq_gear_limit = 0x7fff;
    return;
  }
  if ((v_trans_mode != '\x01') && (v_trans_mode != '\x03')) {
    sVar1 = lib_step2d_u16_x8y8(0xa49c,v_rpm32,v_gear);
    v_tq_gear_limit = lib_sub_sat_s16(sVar1 + -0x8000,v_tq_loss);
    return;
  }
  sVar1 = lib_step2d_u16_x8y8(0xa4a8,v_rpm32,v_gear);
  v_tq_gear_limit = lib_sub_sat_s16(sVar1 + -0x8000,v_tq_loss);
  return;
}


/* ---- disassembly ----
0d21bc  movb RL1,0x4de
0d21c0  jmpr cc_NE,0x0d2216
0d21c2  movb RL2,0xcbba
0d21c6  cmpb RL2,#0x1
0d21c8  jmpr cc_EQ,0x0d21ce
0d21ca  cmpb RL2,#0x3
0d21cc  jmpr cc_NE,0x0d21f2
0d21ce  LAB_0d21ce: mov r12,#0xa4a8
0d21d2  movbz r13,0xcada
0d21d6  movbz r14,0xcbc5
0d21da  calls 0x0a415c
0d21de  mov r12,r4
0d21e0  add r12,#0x8000
0d21e4  mov r13,0xe646
0d21e8  calls 0x0a4e2a
0d21ec  mov 0xe5ea,r4
0d21f0  rets
0d21f2  LAB_0d21f2: mov r12,#0xa49c
0d21f6  movbz r13,0xcada
0d21fa  movbz r14,0xcbc5
0d21fe  calls 0x0a415c
0d2202  mov r12,r4
0d2204  add r12,#0x8000
0d2208  mov r13,0xe646
0d220c  calls 0x0a4e2a
0d2210  mov 0xe5ea,r4
0d2214  rets
0d2216  LAB_0d2216: mov r12,#0x7fff
0d221a  mov 0xe5ea,r12
0d221e  rets
*/
