// obd_pos_sid_write @ 0bf2da  (14 bytes)

/* Writes positive response SID (R12 + 0x40) at response start pointer 0xCDDA */

void obd_pos_sid_write(char param_1)

{
  ushort uVar1;
  
  uVar1 = v_obd_resp_start;
  *(char *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = param_1 + '@';
  return;
}


/* ---- disassembly ----
0bf2da  mov r4,r12
0bf2dc  addb RL4,#0x40
0bf2e0  mov r5,0xcdda
0bf2e4  movb [r5],RL4
0bf2e6  rets
*/
