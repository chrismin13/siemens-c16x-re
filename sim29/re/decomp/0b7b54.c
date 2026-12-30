// idle_d_term_10ms @ 0b7b54  (158 bytes)

/* 10 ms task 0x11 (0d284a): idle derivative / anti-stall spark torque 0xCB52 from err -
   grad*map(0xFD4D0, rpm_sp) via curve 0xFE6F6 */

void idle_d_term_10ms(void)

{
  short sVar1;
  short sVar2;
  char cVar3;
  ushort uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  short sVar8;
  
  uVar4 = v_idle_flags;
  if ((uVar4 & 0x4000) == 0) {
    DAT_00e186 = 0;
    DAT_00e464 = 0;
    uVar7 = v_idle_rpm_err;
    DAT_00e462 = uVar7;
    sVar8 = 0;
  }
  else {
    uVar7 = v_rpm_u16;
    lib_axis_set_a_u16(0x7f8,0x3d,uVar7);
    uVar5 = lib_split1d_u8(0x14d0,0x3f);
    DAT_00e186 = uVar5;
    cVar3 = v_rpm_accel_s8;
    uVar6 = lib_mul_s16_u16_sat((short)cVar3,uVar5);
    DAT_00e464 = uVar6;
    uVar7 = v_idle_rpm_err;
    sVar8 = lib_sub_sat_s16(uVar7,uVar6);
    DAT_00e462 = sVar8;
    lib_axis_set_a_u16(0x6f8,0x3d,sVar8 + -0x8000);
    sVar8 = lib_split1d_u16(0x26f6,0x3f);
    sVar8 = sVar8 + -0x8000;
  }
  sVar1 = v_idle_d_tq;
  sVar2 = v_idle_d_tq;
  if (sVar8 - sVar2 < 0 == SBORROW2(sVar8,sVar1)) {
    v_idle_d_tq = sVar8;
  }
  else {
    uVar7 = v_idle_d_tq;
    uVar7 = lib_lerp_s16(uVar7,sVar8,(ushort)DAT_0f20b6 << 8);
    v_idle_d_tq = uVar7;
  }
  return;
}


/* ---- disassembly ----
0b7b54  mov [-r0],r9
0b7b56  jnb 0xfd3c.0xe,0x0b7bbc
0b7b5a  mov r12,#0x7f8
0b7b5e  mov r13,#0x3d
0b7b62  mov r14,0xd198
0b7b66  calls 0x09749e
0b7b6a  mov r12,#0x14d0
0b7b6e  mov r13,#0x3f
0b7b72  calls 0x0975ec
0b7b76  movb 0xe186,RL4
0b7b7a  movbs r12,0xe2c1
0b7b7e  movbz r13,RL4
0b7b80  calls 0x098c28
0b7b84  mov 0xe464,r4
0b7b88  mov r12,0xd1b0
0b7b8c  mov r13,r4
0b7b8e  calls 0x09904a
0b7b92  mov 0xe462,r4
0b7b96  mov r12,#0x6f8
0b7b9a  mov r13,#0x3d
0b7b9e  mov r14,r4
0b7ba0  add r14,#0x8000
0b7ba4  calls 0x09749e
0b7ba8  mov r12,#0x26f6
0b7bac  mov r13,#0x3f
0b7bb0  calls 0x0975b4
0b7bb4  mov r9,r4
0b7bb6  add r9,#0x8000
0b7bba  jmpr cc_UC,0x0b7bce
0b7bbc  LAB_0b7bbc: movb 0xe186,0xff1c
0b7bc0  mov 0xe464,0xff1c
0b7bc4  mov r4,0xd1b0
0b7bc8  mov 0xe462,r4
0b7bcc  mov r9,#0x0
0b7bce  LAB_0b7bce: cmp r9,0xcb52
0b7bd2  jmpr cc_SLT,0x0b7bda
0b7bd4  mov 0xcb52,r9
0b7bd8  jmpr cc_UC,0x0b7bee
0b7bda  LAB_0b7bda: mov r12,0xcb52
0b7bde  mov r13,r9
0b7be0  movbz r14,0x20b6
0b7be4  shl r14,#0x8
0b7be6  calls 0x0985e2
0b7bea  mov 0xcb52,r4
0b7bee  LAB_0b7bee: mov r9,[r0+]
0b7bf0  rets
*/
