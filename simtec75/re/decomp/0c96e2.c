// obd_freeze_frame_clear @ 0c96e2  (36 bytes)

/* clears freeze-frame status flags 0xFD60.2..4, 0xE6AA, and zeroes 26-byte freeze frame
   0xE1E0..E1F9 */

void obd_freeze_frame_clear(void)

{
  byte bVar1;
  ushort uVar2;
  
  v_obd_dc_flags = v_obd_dc_flags & 0xffe3;
  v_mil_distance_km = 0;
  bVar1 = 0;
  uVar2 = 0xe1e0;
  do {
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
    bVar1 = bVar1 + 1;
    uVar2 = uVar2 + 1;
  } while (bVar1 < 0x1a);
  return;
}


/* ---- disassembly ----
0c96e2  bclr 0xfd60.0x3
0c96e4  bclr 0xfd60.0x2
0c96e6  bclr 0xfd60.0x4
0c96e8  mov 0xe6aa,0xff1c
0c96ec  mov r12,#0xe1e0
0c96f0  movb RL1,#0x0
0c96f2  LAB_0c96f2: movb RL2,#0x0
0c96f4  mov r13,r12
0c96f6  add r12,#0x1
0c96f8  movb [r13],RL2
0c96fa  addb RL1,#0x1
0c96fc  movbz r13,RL1
0c96fe  cmp r13,#0x1a
0c9702  jmpr cc_C,0x0c96f2
0c9704  ret
*/
