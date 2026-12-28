// io_odrvA_diag_decode @ 094db4  (226 bytes)

/* Decodes the status of driver chip A, two bits per output: 01 short to battery voltage into
   0xF914, 00 short to ground into 0xF918, 10 open circuit into 0xF91C, 11 = in order. Bits are only
   added, never cleared here, and only for outputs whose status may be believed (0xFDEC AND 0xF926;
   CORRECTS "switched on in both frames"). 0xF920 = any fault. Called from io_odrvA_frame 09466c */

void io_odrvA_diag_decode
               (short param_1,ushort param_2,ushort param_3,ushort param_4,byte unaff_00000000)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar3 = 0;
  uVar1 = (param_4 & 0xff | param_2 << 8) & 0x5555 | ((param_3 & 0xff) << 1 | param_1 << 9) & 0xaaaa
  ;
  uVar2 = ((param_4 & 0xff) >> 1 | (param_2 & 0xff) << 7) & 0x5555 |
          (param_3 & 0xff | param_1 << 8) & 0xaaaa;
  if (DAT_00cdcc == '\0') {
    if (((DAT_00f924 & 0x100) != 0) && ((unaff_00000000 & 1) != 0)) {
      uVar3 = 2;
    }
    if (((DAT_00f924 & 0x200) != 0) && ((unaff_00000000 & 2) != 0)) {
      uVar3 = uVar3 | 8;
    }
  }
  DAT_00f916 = ~(uVar1 & uVar2) & uVar2 | uVar3;
  v_odrvA_diag01 = v_odrvA_diag01 | DAT_00f916 & v_odrvA_diag_ok & DAT_00f926;
  v_odrvA_diag00 = v_odrvA_diag00 | ~(uVar1 | uVar2) & v_odrvA_diag_ok & DAT_00f926;
  DAT_00f91a = ~(uVar1 | uVar2);
  DAT_00f91e = ~(uVar1 & uVar2) & uVar1;
  v_odrvA_diag10 = v_odrvA_diag10 | DAT_00f91e & v_odrvA_diag_ok & DAT_00f926;
  v_odrvA_fault = v_odrvA_diag01 | v_odrvA_diag00 | v_odrvA_diag10;
  DAT_00f928 = DAT_00f926;
  DAT_00f926 = v_odrvA_diag_ok;
  return;
}


/* ---- disassembly ----
094db4  mov r1,r12
094db6  mov r2,r14
094db8  mov r3,r15
094dba  mov r12,#0x0
094dbc  mov r4,r13
094dbe  movbz r15,RL4
094dc0  shl r15,#0x8
094dc2  movbz r14,RL3
094dc4  or r14,r15
094dc6  and r14,#0x5555
094dca  movbz r15,RL2
094dcc  shl r15,#0x1
094dce  movbz r4,RL1
094dd0  shl r4,#0x9
094dd2  or r15,r4
094dd4  and r15,#0xaaaa
094dd8  or r14,r15
094dda  movbz r15,RL3
094ddc  shr r15,#0x1
094dde  mov r3,r13
094de0  movbz r3,RL3
094de2  shl r3,#0x7
094de4  or r15,r3
094de6  and r15,#0x5555
094dea  movbz r1,RL1
094dec  shl r1,#0x8
094dee  movbz r2,RL2
094df0  or r2,r1
094df2  and r2,#0xaaaa
094df6  or r15,r2
094df8  mov r13,r15
094dfa  mov r15,r14
094dfc  and r15,r13
094dfe  cpl r15
094e00  movb RL1,0xcdcc
094e04  cmpb RL1,#0x0
094e06  jmpr cc_NE,0x094e28
094e08  mov r1,0xf924
094e0c  jnb r1.0x8,0x094e18
094e10  movb RL1,[r0]
094e12  caseD_4b: jnb r1.0x0,0x094e18
094e16  mov r12,#0x2
094e18  LAB_094e18: mov r1,0xf924
094e1c  jnb r1.0x9,0x094e28
094e20  movb RL1,[r0]
094e22  jnb r1.0x1,0x094e28
094e26  bset r12.0x3
094e28  LAB_094e28: mov r1,r15
094e2a  and r1,r13
094e2c  or r1,r12
094e2e  mov r12,0xfdec
094e32  and r12,0xf926
094e36  mov r2,r1
094e38  and r2,r12
094e3a  or 0xf914,r2
094e3e  mov 0xf916,r1
094e42  mov r12,r14
094e44  or r12,r13
094e46  cpl r12
094e48  mov r13,0xfdec
094e4c  and r13,0xf926
094e50  mov r1,r12
094e52  and r1,r13
094e54  or 0xf918,r1
094e58  mov 0xf91a,r12
094e5c  mov r12,r15
094e5e  and r12,r14
094e60  mov r13,0xfdec
094e64  and r13,0xf926
094e68  mov r14,r12
094e6a  and r14,r13
094e6c  or 0xf91c,r14
094e70  mov 0xf91e,r12
094e74  mov r12,0xf914
094e78  or r12,0xf918
094e7c  or r12,0xf91c
094e80  mov 0xf920,r12
094e84  mov r12,0xf926
094e88  mov 0xf928,r12
094e8c  mov r12,0xfdec
094e90  mov 0xf926,r12
094e94  rets
*/
