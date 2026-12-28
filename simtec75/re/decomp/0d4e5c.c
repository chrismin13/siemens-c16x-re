// fuel_pump_prime_end_cb @ 0d4e5c  (112 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* 1 s soft timer 5 (0xF674) callback = end of the key-on prime: pump off when the engine is
   stopped. Extends the prime 1 s at a time (0xCBD3 left, 0xCBD5 lifetime count < cal 0x70344) only
   with fuel level >= cal 0x705D4 and (0xFD6C.15 or blank boot byte 0x3D00) */

void fuel_pump_prime_end_cb(void)

{
  DAT_00fd78 = DAT_00fd78 & 0xfffd;
  if (((((v_tq_ctrl_flags & 0x8000) != 0) || (DAT_003d00 == -1)) &&
      (c_pump_prime_fuel_min <= _v_fuel_level_f)) &&
     ((v_pump_prime_left != '\0' && (v_pump_prime_cnt < c_pump_prime_cnt_max)))) {
    DAT_00fd78 = DAT_00fd78 | 2;
  }
  if ((DAT_00fd78 & 2) == 0) {
    if ((v_eng_flags & 1) != 0) {
      v_pump_off_req = v_pump_off_req | 1;
      fuel_pump_changed(v_pump_off_req);
      if (v_pump_off_req == 0) {
        v_out_cmd_flags = v_out_cmd_flags | 0x4000;
        if ((DAT_00fde0 & 1) == 0) {
          P7 = P7 | 0x40;
          return;
        }
      }
      else {
        v_out_cmd_flags = v_out_cmd_flags & 0xbfff;
        if ((DAT_00fde0 & 1) == 0) {
          P7 = P7 & 0xffbf;
        }
      }
    }
    return;
  }
  v_pump_prime_tmr = 1;
  v_pump_prime_left = v_pump_prime_left + -1;
  v_pump_prime_cnt = v_pump_prime_cnt + 1;
  return;
}


/* ---- disassembly ----
0d4e5c  bclr 0xfd78.0x1
0d4e5e  jb 0xfd6c.0xf,0x0d4e70
0d4e62  extp 0x0, #0x1
0d4e66  movb RL1,0x3d00
0d4e6a  cmpb RL1,#0xff
0d4e6e  jmpr cc_NE,0x0d4e8c
0d4e70  LAB_0d4e70: mov r12,0xd340
0d4e74  cmp r12,0x5d4
0d4e78  jmpr cc_C,0x0d4e8c
0d4e7a  movb RL1,0xcbd3
0d4e7e  jmpr cc_EQ,0x0d4e8c
0d4e80  movb RL2,0xcbd5
0d4e84  cmpb RL2,0x344
0d4e88  jmpr cc_NC,0x0d4e8c
0d4e8a  bset 0xfd78.0x1
0d4e8c  LAB_0d4e8c: jnb 0xfd78.0x1,0x0d4ea0
0d4e90  mov r12,#0x1
0d4e92  mov 0xf674,r12
0d4e96  addb 0xcbd3,0xff1e
0d4e9a  subb 0xcbd5,0xff1e
0d4e9e  rets
0d4ea0  LAB_0d4ea0: jnb 0xfdbe.0x0,0x0d4eca
0d4ea4  movb RL1,#0x1
0d4ea6  orb 0xcbd2,RL1
0d4eaa  movbz r12,0xcbd2
0d4eae  calls 0x0d5380
0d4eb2  movb RL1,0xcbd2
0d4eb6  jmpr cc_NE,0x0d4ec2
0d4eb8  bset 0xfde8.0xe
0d4eba  jb 0xfde0.0x0,0x0d4eca
0d4ebe  bset 0xffd0.0x6
0d4ec0  rets
0d4ec2  LAB_0d4ec2: bclr 0xfde8.0xe
0d4ec4  jb 0xfde0.0x0,0x0d4eca
0d4ec8  bclr 0xffd0.0x6
0d4eca  LAB_0d4eca: rets
*/
