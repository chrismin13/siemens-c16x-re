// amb_temp_u16_to_u8 @ 09eeae  (62 bytes)

/* Helper (called by 09e91a/09e92a): converts u16 ambient temp 0xC294 (257 LSB/C -50 C) to u8
   v_amb_temp 0xE02F (0.75 C -48 C; clamps 0..254) */

void amb_temp_u16_to_u8(void)

{
  ushort uVar1;
  
  uVar1 = v_nvm_amb_temp_u16;
  if (uVar1 < 0x203) {
    v_amb_temp = 0;
    return;
  }
  uVar1 = v_nvm_amb_temp_u16;
  if (uVar1 < 0xc140) {
    uVar1 = v_nvm_amb_temp_u16;
    v_amb_temp = (char)(uVar1 / 0xc1) + -2;
    return;
  }
  v_amb_temp = 0xfe;
  return;
}


/* ---- disassembly ----
09eeae  mov r4,0xc294
09eeb2  cmp r4,#0x202
09eeb6  jmpr cc_UGT,0x09eebe
09eeb8  movb 0xe02f,0xff1c
09eebc  rets
09eebe  LAB_09eebe: mov r4,0xc294
09eec2  cmp r4,#0xc140
09eec6  jmpr cc_C,0x09eed2
09eec8  movb RL4,#0xfe
09eecc  movb 0xe02f,RL4
09eed0  rets
09eed2  LAB_09eed2: mov r4,0xc294
09eed6  mov r5,#0xc1
09eeda  mov 0xfe0e,r4
09eede  divu r5
09eee0  mov r4,0xfe0e
09eee4  sub r4,#0x2
09eee6  movb 0xe02f,RL4
09eeea  rets
*/
