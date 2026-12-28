// imm_startup_check @ 0b0fee  (136 bytes)

/* imm startup: 0xFD34.10 active unless 0xCC9F==0xCC and boot 0x3D22==0xA8A8; sets 0xCC9D/9E (DPID
   02), 0xC795 = min(0x701D7, 0x20) grace start limit (checked in 0b1076) */

void imm_startup_check(void)

{
  if ((v_imm_state == -0x34) && (DAT_003d22 == -0x5758)) {
    DAT_00fd34 = DAT_00fd34 & 0xfbff;
  }
  else {
    DAT_00fd34 = DAT_00fd34 | 0x400;
  }
  if ((DAT_00e7e8 == 0x1092) && (sys_pair16_check(0xe7e8,0xe7ea), (PSW & 0x40) == 0)) {
    DAT_00fd34 = DAT_00fd34 | 0x1000;
  }
  DAT_00cc9d = v_imm_attempts << 4;
  if ((DAT_00ccf2 & 2) == 0) {
    DAT_00cc9d = DAT_00cc9d | 1;
  }
  if ((DAT_00ccf2 & 1) != 0) {
    DAT_00cc9e = DAT_00cc9e | 1;
  }
  if ((DAT_00ccf2 & 2) != 0) {
    DAT_00cc9e = DAT_00cc9e | 2;
  }
  if (c_imm_start_limit < 0x20) {
    v_imm_start_limit = c_imm_start_limit;
    return;
  }
  v_imm_start_limit = 0x20;
  return;
}


/* ---- disassembly ----
0b0fee  movb RL1,0xcc9f
0b0ff2  cmpb RL1,#0xcc
0b0ff6  jmpr cc_NE,0x0b100a
0b0ff8  extp 0x0, #0x1
0b0ffc  mov r12,0x3d22
0b1000  cmp r12,#0xa8a8
0b1004  jmpr cc_NE,0x0b100a
0b1006  bclr 0xfd34.0xa
0b1008  jmpr cc_UC,0x0b100c
0b100a  LAB_0b100a: bset 0xfd34.0xa
0b100c  LAB_0b100c: mov r12,0xe7e8
0b1010  cmp r12,#0x1092
0b1014  jmpr cc_NE,0x0b1028
0b1016  mov r12,#0xe7e8
0b101a  mov r13,#0xe7ea
0b101e  calls 0x099a56
0b1022  jb 0xff10.0x6,0x0b1028
0b1026  bset 0xfd34.0xc
0b1028  LAB_0b1028: movbz r1,0xcca0
0b102c  shl r1,#0x4
0b102e  movb 0xcc9d,RL1
0b1032  mov r12,0xccf2
0b1036  jb r12.0x1,0x0b1040
0b103a  movb RL2,#0x1
0b103c  orb 0xcc9d,RL2
0b1040  LAB_0b1040: mov r12,0xccf2
0b1044  jnb r12.0x0,0x0b104e
0b1048  movb RL1,#0x1
0b104a  orb 0xcc9e,RL1
0b104e  LAB_0b104e: mov r12,0xccf2
0b1052  jnb r12.0x1,0x0b105c
0b1056  movb RL1,#0x2
0b1058  orb 0xcc9e,RL1
0b105c  LAB_0b105c: movb RL1,0x1d7
0b1060  cmpb RL1,#0x20
0b1064  jmpr cc_NC,0x0b106c
0b1066  movb 0xc795,RL1
0b106a  rets
0b106c  LAB_0b106c: movb RL1,#0x20
0b1070  movb 0xc795,RL1
0b1074  rets
*/
