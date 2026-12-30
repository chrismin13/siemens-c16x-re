// tq_coord_defaults_init @ 0d9374  (36 bytes)

/* boot init (0dd90c): seeds spare caps 0xE4DA/0xE4DC=0x7FDF, 0xE4E2=0x800, 0xE4E4=0x8000, sets
   0xFD82.7 (S75 0d0c6c) */

void tq_coord_defaults_init(void)

{
  ushort uVar1;
  
  DAT_00e4dc = 0x7fdf;
  DAT_00e4da = 0x7fdf;
  DAT_00e4e2 = 0x800;
  uVar1 = v_tq_flags_b;
  v_tq_flags_b = uVar1 | 0x80;
  DAT_00e4e4 = 0x8000;
  return;
}


/* ---- disassembly ----
0d9374  mov r4,#0x7fdf
0d9378  mov 0xe4dc,r4
0d937c  mov r5,#0x7fdf
0d9380  mov 0xe4da,r5
0d9384  mov r2,#0x800
0d9388  mov 0xe4e2,r2
0d938c  bset 0xfd82.0x7
0d938e  mov r3,#0x8000
0d9392  mov 0xe4e4,r3
0d9396  rets
*/
