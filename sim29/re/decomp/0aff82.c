// fuel_baro_aux_100ms @ 0aff82  (22 bytes)

/* 100 ms fuel coord hook: computes 0xCB08 = ((0xF1A5C>>1) + (v_air_p_ambient>>1)) >> 4 */

void fuel_baro_aux_100ms(void)

{
  ushort uVar1;
  
  uVar1 = v_air_p_ambient;
  DAT_00cb08 = (DAT_0f1a5c >> 1) + (uVar1 >> 1) >> 4;
  return;
}


/* ---- disassembly ----
0aff82  mov r4,0x1a5c
0aff86  shr r4,#0x1
0aff88  mov r5,0xd0d8
0aff8c  shr r5,#0x1
0aff8e  add r4,r5
0aff90  shr r4,#0x4
0aff92  mov 0xcb08,r4
0aff96  rets
*/
