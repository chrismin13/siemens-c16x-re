// tq_coord_init @ 0d0c6c  (56 bytes)

/* Start values of the torque coordinator, called once from tq_init_all (0ce8ba): the fixed mixture
   words 0xE4FA/0xE4FC/0xE4FE = 0x400 (lambda 1.0, never written again), 0xE504/0xE4F6/0xE4F8 =
   0x8000 (1.0), the two spare limits 0xE500/0xE502 = 0x7FFF (no limit; 0d0c8a, 0d0c8e), and sets
   0xFD6C bits 1, 2, 5, 9 and 13 */

void tq_coord_init(void)

{
  DAT_00e4fa = 0x400;
  DAT_00e4fc = 0x400;
  DAT_00e4fe = 0x400;
  DAT_00e504 = 0x8000;
  v_tq_lim_unused_a = 0x7fff;
  v_tq_lim_unused_b = 0x7fff;
  v_tq_ctrl_flags = v_tq_ctrl_flags | 0x2226;
  DAT_00e4f6 = 0x8000;
  DAT_00e4f8 = 0x8000;
  return;
}


/* ---- disassembly ----
0d0c6c  mov r12,#0x400
0d0c70  mov 0xe4fa,r12
0d0c74  mov 0xe4fc,r12
0d0c78  mov 0xe4fe,r12
0d0c7c  mov r13,#0x8000
0d0c80  mov 0xe504,r13
0d0c84  bset 0xfd6c.0x1
0d0c86  mov r14,#0x7fff
0d0c8a  mov 0xe500,r14
0d0c8e  mov 0xe502,r14
0d0c92  bset 0xfd6c.0x2
0d0c94  bset 0xfd6c.0xd
0d0c96  bset 0xfd6c.0x5
0d0c98  bset 0xfd6c.0x9
0d0c9a  mov 0xe4f6,r13
0d0c9e  mov 0xe4f8,r13
0d0ca2  rets
*/
