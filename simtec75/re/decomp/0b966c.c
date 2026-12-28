// diag_ae_idle_min_a @ 0b966c  (108 bytes)

/* Tester $AE 31: lowest idle speed for normal use. Value x 16 = rpm, at most 0x5D (1488 rpm) and
   not below the warm end of idle map 0x7D014 (stock 780); goes to E774, control 00 sets it to 0.
   Asks for a save at key-off (FD16.1), so it stays after the test. Used as a lower limit of the
   idle target while FDC4.6 is 0 (0c827a). Outside the range NRC 31 */

void diag_ae_idle_min_a(void)

{
  ushort uVar1;
  
  if (DAT_00c736 == '\a') {
    lib_axis_idx_a_u8(0xef6,0x1c,0xff);
    if ((0x5d < DAT_00c73a) ||
       (uVar1 = lib_split1d_step_u16(0x1014,0x1f), (ushort)DAT_00c73a < uVar1 >> 4)) {
      DAT_00d0cd = 3;
      DAT_00d0ce = 0;
      diag_devctl_abort_e3();
      return;
    }
    v_idle_floor_nv = (ushort)DAT_00c73a << 4;
  }
  else {
    if (DAT_00c736 != '\0') {
      v_diag_nrc = 0x31;
      return;
    }
    v_idle_floor_nv = 0;
  }
  DAT_00fd16 = DAT_00fd16 | 2;
  return;
}


/* ---- disassembly ----
0b966c  movb RL1,0xc736
0b9670  cmpb RL1,#0x7
0b9672  jmpr cc_NE,0x0b96c0
0b9674  mov r12,#0xef6
0b9678  mov r13,#0x1c
0b967c  mov r14,#0xff
0b9680  calls 0x0a33a8
0b9684  movb RL1,0xc73a
0b9688  cmpb RL1,#0x5d
0b968c  jmpr cc_UGT,0x0b96b0
0b968e  mov r12,#0x1014
0b9692  mov r13,#0x1f
0b9696  calls 0x0a3364
0b969a  shr r4,#0x4
0b969c  movbz r12,0xc73a
0b96a0  cmp r4,r12
0b96a2  jmpr cc_UGT,0x0b96b0
0b96a4  movbz r12,0xc73a
0b96a8  shl r12,#0x4
0b96aa  mov 0xe774,r12
0b96ae  jmpr cc_UC,0x0b96ca
0b96b0  LAB_0b96b0: movb RL1,#0x3
0b96b2  movb 0xd0cd,RL1
0b96b6  movb 0xd0ce,0xff1c
0b96ba  calls 0x0ae094
0b96be  rets
0b96c0  LAB_0b96c0: movb RL1,0xc736
0b96c4  jmpr cc_NE,0x0b96ce
0b96c6  mov 0xe774,0xff1c
0b96ca  LAB_0b96ca: bset 0xfd16.0x1
0b96cc  rets
0b96ce  LAB_0b96ce: movb RL1,#0x31
0b96d2  movb 0xf435,RL1
0b96d6  rets
*/
