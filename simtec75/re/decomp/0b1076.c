// imm_task @ 0b1076  (386 bytes)

/* immobiliser: at ignition on. Blocks the engine (imm_block_engine) unless the release from the
   last run is still valid, makes a new challenge, starts the cipher, sends it on CAN 0x480 and
   gives the other side 2 s to answer (0xF60A). Skipped when the immobiliser is not active
   (0xFD34.10) */

void imm_task(void)

{
  if ((DAT_00fd34 & 0x400) != 0) {
    if ((DAT_00cc80 == -1) && ((v_imm_state == '\0' || (DAT_003d00 != -1)))) {
      v_imm_state = '\0';
      DAT_00cc80 = '\0';
    }
    if ((DAT_00cc80 == '\0') &&
       (((DAT_00cca3 == '\0' || (v_imm_start_limit + 1 < (ushort)v_imm_start_cnt)) ||
        ((DAT_00e7e8 == 0x2124 && (sys_pair16_check(0xe7e8,0xe7ea), (PSW & 0x40) == 0)))))) {
      imm_block_engine();
      DAT_00fd34 = DAT_00fd34 & 0xefff;
    }
    if ((DAT_00ccf2 & 3) == 0) {
      if ((v_can_flags & 4) == 0) {
        imm_challenge_gen(0);
        v_can_flags = v_can_flags | 4;
      }
    }
    else {
      DAT_00ccc0 = 0;
      DAT_00ccbf = 0;
      DAT_00ccbe = 0;
      v_imm_challenge = 0;
    }
    if (DAT_00cca3 == -0x5b) {
      DAT_00cc9e = DAT_00cc9e | 4;
    }
    else {
      DAT_00cc9e = DAT_00cc9e & 0xfb;
    }
    if (((((DAT_00cc9e & 0x10) == 0) && (DAT_00e7e8 == 0x1092)) &&
        (sys_pair16_check(0xe7e8,0xe7ea), (PSW & 0x40) == 0)) &&
       ((v_imm_start_cnt < 2 || (v_imm_start_limit + 1 < (ushort)v_imm_start_cnt)))) {
      sys_pair16_write(0xe7e8,0xe7ea,0x2124);
      DAT_00cc9e = DAT_00cc9e & 0xf7;
    }
    if (v_imm_state == '\0') {
      DAT_00cc9e = DAT_00cc9e & 0x7f;
    }
    else {
      DAT_00cc9e = DAT_00cc9e | 0x80;
    }
    v_can_flags = v_can_flags & 0xfffe;
    DAT_00cc9d = DAT_00cc9d & 0xfd;
    DAT_00c794 = 0;
    if ((v_imm_start_cnt_ok == 'U') && (200 < v_imm_start_cnt)) {
      DAT_00fd34 = DAT_00fd34 & 0xf7ff;
      imm_state_clear();
      return;
    }
    DAT_00fd34 = DAT_00fd34 & 0x9fff;
    DAT_00f60a = 200;
    imm_queue_tx_480();
    if (((DAT_00cc9e & 0x10) == 0) && ((v_can_flags & 0x20) == 0)) {
      DAT_00fd34 = DAT_00fd34 | 0x800;
      DAT_00cc9b = 0;
      DAT_00cc9c = 0;
      imm_crypto_start();
      DAT_00cc9e = DAT_00cc9e & 0x8f;
      return;
    }
    DAT_00f60c = 0;
    v_can_flags = v_can_flags | 0x20;
    DAT_00cc9e = DAT_00cc9e & 0xeb;
  }
  return;
}


/* ---- disassembly ----
0b1076  jb 0xfd34.0xa,0x0b107e
0b107a  jmpa cc_UC,0x0b11f6
0b107e  LAB_0b107e: movb RL1,0xcc80
0b1082  cmpb RL1,#0xff
0b1086  jmpr cc_NE,0x0b10a4
0b1088  movb RL2,0xcc9f
0b108c  jmpr cc_EQ,0x0b109c
0b108e  extp 0x0, #0x1
0b1092  movb RL3,0x3d00
0b1096  cmpb RL3,#0xff
0b109a  jmpr cc_EQ,0x0b10a4
0b109c  LAB_0b109c: movb 0xcc9f,0xff1c
0b10a0  movb 0xcc80,0xff1c
0b10a4  LAB_0b10a4: movb RL1,0xcc80
0b10a8  jmpr cc_NE,0x0b10de
0b10aa  movb RL2,0xcca3
0b10ae  jmpr cc_EQ,0x0b10d8
0b10b0  movbz r12,0xc795
0b10b4  add r12,#0x1
0b10b6  movbz r13,0xcc99
0b10ba  cmp r12,r13
0b10bc  jmpr cc_SLT,0x0b10d8
0b10be  mov r12,0xe7e8
0b10c2  cmp r12,#0x2124
0b10c6  jmpr cc_NE,0x0b10de
0b10c8  mov r12,#0xe7e8
0b10cc  mov r13,#0xe7ea
0b10d0  calls 0x099a56
0b10d4  jb 0xff10.0x6,0x0b10de
0b10d8  LAB_0b10d8: calls 0x0b1430
0b10dc  bclr 0xfd34.0xc
0b10de  LAB_0b10de: mov r12,0xccf2
0b10e2  and r12,#0x3
0b10e4  jmpr cc_EQ,0x0b10f8
0b10e6  movb 0xccc0,0xff1c
0b10ea  movb 0xccbf,0xff1c
0b10ee  movb 0xccbe,0xff1c
0b10f2  movb 0xccbd,0xff1c
0b10f6  jmpr cc_UC,0x0b1102
0b10f8  LAB_0b10f8: jb 0xfd36.0x2,0x0b1102
0b10fc  calls 0x0e0c22
0b1100  bset 0xfd36.0x2
0b1102  LAB_0b1102: movb RL1,0xcca3
0b1106  cmpb RL1,#0xa5
0b110a  jmpr cc_NE,0x0b1114
0b110c  movb RL2,#0x4
0b110e  orb 0xcc9e,RL2
0b1112  jmpr cc_UC,0x0b111c
0b1114  LAB_0b1114: movb RL1,#0xfb
0b1118  andb 0xcc9e,RL1
0b111c  LAB_0b111c: movb RL1,0xcc9e
0b1120  jb r1.0x4,0x0b116a
0b1124  mov r12,0xe7e8
0b1128  cmp r12,#0x1092
0b112c  jmpr cc_NE,0x0b116a
0b112e  mov r12,#0xe7e8
0b1132  mov r13,#0xe7ea
0b1136  calls 0x099a56
0b113a  jb 0xff10.0x6,0x0b116a
0b113e  movb RL1,0xcc99
0b1142  cmpb RL1,#0x1
0b1144  jmpr cc_ULE,0x0b1152
0b1146  movbz r12,0xc795
0b114a  add r12,#0x1
0b114c  movbz r13,RL1
0b114e  cmp r12,r13
0b1150  jmpr cc_SGE,0x0b116a
0b1152  LAB_0b1152: mov r12,#0xe7e8
0b1156  mov r13,#0xe7ea
0b115a  mov r14,#0x2124
0b115e  calls 0x099a4c
0b1162  movb RL1,#0xf7
0b1166  andb 0xcc9e,RL1
0b116a  LAB_0b116a: movb RL1,0xcc9f
0b116e  jmpr cc_EQ,0x0b117a
0b1170  movb RL2,#0x80
0b1174  orb 0xcc9e,RL2
0b1178  jmpr cc_UC,0x0b1182
0b117a  LAB_0b117a: movb RL1,#0x7f
0b117e  andb 0xcc9e,RL1
0b1182  LAB_0b1182: bclr 0xfd36.0x0
0b1184  movb RL1,#0xfd
0b1188  andb 0xcc9d,RL1
0b118c  movb 0xc794,0xff1c
0b1190  movb RL2,0xcc9a
0b1194  cmpb RL2,#0x55
0b1198  jmpr cc_NE,0x0b11ac
0b119a  movbz r12,0xcc99
0b119e  cmp r12,#0xc8
0b11a2  jmpr cc_SLE,0x0b11ac
0b11a4  bclr 0xfd34.0xb
0b11a6  calls 0x0b1452
0b11aa  rets
0b11ac  LAB_0b11ac: bclr 0xfd34.0xe
0b11ae  bclr 0xfd34.0xd
0b11b0  mov r12,#0xc8
0b11b4  mov 0xf60a,r12
0b11b8  calls 0x0b1b1a
0b11bc  movb RL1,0xcc9e
0b11c0  jb r1.0x4,0x0b11e0
0b11c4  jb 0xfd36.0x5,0x0b11e0
0b11c8  bset 0xfd34.0xb
0b11ca  movb 0xcc9b,0xff1c
0b11ce  movb 0xcc9c,0xff1c
0b11d2  calls 0x09b138
0b11d6  movb RL1,#0x8f
0b11da  andb 0xcc9e,RL1
0b11de  rets
0b11e0  LAB_0b11e0: mov 0xf60c,0xff1c
0b11e4  bset 0xfd36.0x5
0b11e6  movb RL1,#0xfb
0b11ea  andb 0xcc9e,RL1
0b11ee  movb RL2,#0xef
0b11f2  andb 0xcc9e,RL2
0b11f6  LAB_0b11f6: rets
*/
