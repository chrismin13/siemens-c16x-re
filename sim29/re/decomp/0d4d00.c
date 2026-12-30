// fuel_wallfilm_reset_all @ 0d4d00  (46 bytes)

/* Helper (0d4bbe/c4/ca): zeroes per-cyl wall-film arrays 0xD2CA[0..3] & 0xD2D2[0..3], updates
   0xF8EA[0..3] via 0d4ad6, syncs 0xE322 = 0xF54A */

void fuel_wallfilm_reset_all(void)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    (&DAT_00d2ca)[bVar1] = 0;
    (&DAT_00d2d2)[bVar1] = 0;
    fuel_cyl_wallfilm_to_ticks(bVar1);
    bVar1 = bVar1 + 1;
  } while (bVar1 < 4);
  DAT_00e322 = DAT_00f54a;
  DAT_00e324 = 0;
  return;
}


/* ---- disassembly ----
0d4d00  mov [-r0],r6
0d4d02  movb RL6,#0x0
0d4d04  LAB_0d4d04: mov r4,#0x0
0d4d06  movbz r1,RL6
0d4d08  shl r1,#0x1
0d4d0a  mov [r1+#0xd2ca],r4
0d4d0e  mov [r1+#0xd2d2],r4
0d4d12  movbz r12,RL6
0d4d14  calls 0x0d4ad6
0d4d18  addb RL6,#0x1
0d4d1a  cmpb RL6,#0x4
0d4d1c  jmpr cc_C,0x0d4d04
0d4d1e  movb RL4,0xf54a
0d4d22  movb 0xe322,RL4
0d4d26  movb 0xe324,0xff1c
0d4d2a  mov r6,[r0+]
0d4d2c  ret
*/
