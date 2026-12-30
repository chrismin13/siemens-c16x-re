// io_odrvA_diag_decode @ 0e6ccc  (680 bytes)

/* Decodes 2-bit/ch status bytes 0xF50D..0xF510 of primary smart driver ASIC into short-to-bat
   0xF858, short-to-gnd 0xF85A, open-load 0xF85C/0xF864, any-fault 0xF85E with 51-pass debounce
   timers 0xF502..0xF505 (S75 094db4) */

void io_odrvA_diag_decode(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  
  uVar1 = v_ssc_job_flags;
  if ((((uVar1 & 0x20) == 0) && (uVar1 = v_ssc_job_flags, (uVar1 & 0x2000) == 0)) &&
     (DAT_00f50b == -0x10)) {
    uVar1 = v_mon_wdm_flags;
    if ((uVar1 & 4) == 0) {
      if (((DAT_00f509 == '\0') && (uVar1 = v_mon_wdm_flags, (uVar1 & 1) == 0)) &&
         ((uVar1 = v_mon_wdm_flags, (uVar1 & 2) == 0 && ((DAT_00f512 & 0xf0) != 0xf0)))) {
        uVar1 = DAT_00fd98;
        DAT_00fd98 = uVar1 | 0x40;
      }
    }
    else if ((DAT_00f511 & 0x20) == 0) {
      uVar1 = DAT_00fd98;
      DAT_00fd98 = uVar1 | 0x80;
    }
    uVar1 = DAT_00fd98;
    if ((uVar1 & 0x100) == 0) {
      uVar1 = DAT_00fd98;
      DAT_00fd98 = uVar1 | 0x100;
    }
    else {
      uVar3 = (CONCAT11(DAT_00f50e,DAT_00f50d) & 0xaaaa) >> 1;
      uVar1 = CONCAT11(DAT_00f50e,DAT_00f50d) & 0x5555;
      uVar4 = (CONCAT11(DAT_00f510,DAT_00f50f) & 0xaaaa) >> 1;
      uVar2 = CONCAT11(DAT_00f510,DAT_00f50f) & 0x5555;
      uVar5 = ~uVar3;
      uVar6 = ~uVar1;
      uVar7 = ~uVar4;
      uVar8 = ~uVar2;
      uVar9 = DAT_00f85a;
      uVar10 = DAT_00f868;
      DAT_00f85a = (uVar5 & uVar6 & 0x5555 | uVar9 | (uVar7 & uVar8 & 0x5555) << 1) & uVar10;
      uVar9 = DAT_00f858;
      DAT_00f858 = uVar9 | uVar3 & uVar6 | (uVar4 & uVar8) << 1;
      uVar6 = DAT_00f864;
      uVar8 = DAT_00f868;
      uVar3 = DAT_00f858;
      uVar4 = DAT_00f85a;
      uVar1 = (uVar5 & uVar1 | uVar6 | (uVar7 & uVar2) << 1) & uVar8 & ~(uVar3 | uVar4);
      DAT_00f864 = uVar1;
      uVar2 = DAT_00f866;
      if ((uVar1 & uVar2 & 0x400) == 0) {
        uVar1 = DAT_00f864;
        if ((uVar1 & 0x400) == 0) {
          DAT_00f505 = '\0';
        }
        if (DAT_00f505 == '\0') {
          uVar1 = DAT_00f866;
          DAT_00f866 = uVar1 | 0x400;
        }
        else {
          DAT_00f505 = DAT_00f505 + -1;
        }
      }
      else {
        DAT_00f505 = '3';
        uVar1 = DAT_00f866;
        DAT_00f866 = uVar1 & 0xfbff;
      }
      uVar1 = DAT_00f864;
      uVar2 = DAT_00f866;
      if ((uVar1 & uVar2 & 0x4000) == 0) {
        uVar1 = DAT_00f864;
        if ((uVar1 & 0x4000) == 0) {
          DAT_00f504 = '\0';
        }
        if (DAT_00f504 == '\0') {
          uVar1 = DAT_00f866;
          DAT_00f866 = uVar1 | 0x4000;
        }
        else {
          DAT_00f504 = DAT_00f504 + -1;
        }
      }
      else {
        DAT_00f504 = '3';
        uVar1 = DAT_00f866;
        DAT_00f866 = uVar1 & 0xbfff;
      }
      uVar1 = DAT_00f864;
      uVar2 = DAT_00f866;
      if ((uVar1 & uVar2 & 0x1000) == 0) {
        uVar1 = DAT_00f864;
        if ((uVar1 & 0x1000) == 0) {
          DAT_00f503 = '\0';
        }
        if (DAT_00f503 == '\0') {
          uVar1 = DAT_00f866;
          DAT_00f866 = uVar1 | 0x1000;
        }
        else {
          DAT_00f503 = DAT_00f503 + -1;
        }
      }
      else {
        DAT_00f503 = '3';
        uVar1 = DAT_00f866;
        DAT_00f866 = uVar1 & 0xefff;
      }
      uVar1 = DAT_00f864;
      uVar2 = DAT_00f866;
      if ((uVar1 & uVar2 & 0x100) == 0) {
        uVar1 = DAT_00f864;
        if ((uVar1 & 0x100) == 0) {
          DAT_00f502 = '\0';
        }
        if (DAT_00f502 == '\0') {
          uVar1 = DAT_00f866;
          DAT_00f866 = uVar1 | 0x100;
        }
        else {
          DAT_00f502 = DAT_00f502 + -1;
        }
      }
      else {
        DAT_00f502 = '3';
        uVar1 = DAT_00f866;
        DAT_00f866 = uVar1 & 0xfeff;
      }
      uVar1 = DAT_00f86e;
      uVar1 = (ushort)DAT_00f50c << 8 & uVar1;
      if ((uVar1 & 0x100) != 0) {
        uVar2 = DAT_00f858;
        DAT_00f858 = uVar2 | 2;
      }
      if ((uVar1 & 0x200) != 0) {
        uVar1 = DAT_00f858;
        DAT_00f858 = uVar1 | 8;
      }
      uVar2 = DAT_00f864;
      uVar3 = DAT_00f866;
      uVar1 = DAT_00f85c;
      DAT_00f85c = uVar1 | uVar2 & uVar3;
      uVar2 = DAT_00f866;
      uVar1 = DAT_00f864;
      DAT_00f864 = uVar1 & ~uVar2;
      uVar1 = DAT_00f866;
      DAT_00f866 = uVar1 & 0x57aa;
      uVar1 = DAT_00f858;
      uVar2 = DAT_00f86a;
      DAT_00f86a = uVar2 | uVar1;
      uVar2 = DAT_00f85a;
      uVar3 = DAT_00f85c;
      DAT_00f85e = uVar1 | uVar2 | uVar3;
    }
  }
  else {
    uVar1 = DAT_00fd98;
    DAT_00fd98 = uVar1 & 0xfeff;
    uVar1 = DAT_00fd98;
    DAT_00fd98 = uVar1 | 0x40;
    uVar1 = v_ssc_job_flags;
    v_ssc_job_flags = uVar1 & 0xffdf;
  }
  return;
}


/* ---- disassembly ----
0e6ccc  mov [-r0],r9
0e6cce  mov [-r0],r8
0e6cd0  mov [-r0],r7
0e6cd2  mov [-r0],r6
0e6cd4  sub r0,#0x8
0e6cd8  jb 0xfdbc.0x5,0x0e6cea
0e6cdc  jb 0xfdbc.0xd,0x0e6cea
0e6ce0  movb RL4,0xf50b
0e6ce4  cmpb RL4,#0xf0
0e6ce8  jmpr cc_EQ,0x0e6cf4
0e6cea  LAB_0e6cea: bclr 0xfd98.0x8
0e6cec  bset 0xfd98.0x6
0e6cee  bclr 0xfdbc.0x5
0e6cf0  jmpa cc_UC,0x0e6f66
0e6cf4  LAB_0e6cf4: jnb 0xfd9a.0x2,0x0e6d08
0e6cf8  movb RL4,0xf511
0e6cfc  andb RL4,#0x20
0e6d00  cmpb RL4,#0x0
0e6d02  jmpr cc_NE,0x0e6d28
0e6d04  bset 0xfd98.0x7
0e6d06  jmpr cc_UC,0x0e6d28
0e6d08  LAB_0e6d08: movb RL4,0xf509
0e6d0c  cmpb RL4,#0x0
0e6d0e  jmpr cc_NE,0x0e6d28
0e6d10  jb 0xfd9a.0x0,0x0e6d28
0e6d14  jb 0xfd9a.0x1,0x0e6d28
0e6d18  movbz r4,0xf512
0e6d1c  and r4,#0xf0
0e6d20  cmp r4,#0xf0
0e6d24  jmpr cc_EQ,0x0e6d28
0e6d26  bset 0xfd98.0x6
0e6d28  LAB_0e6d28: jb 0xfd98.0x8,0x0e6d30
0e6d2c  jmpa cc_UC,0x0e6f64
0e6d30  LAB_0e6d30: movbz r8,0xf50e
0e6d34  shl r8,#0x8
0e6d36  movbz r4,0xf50d
0e6d3a  or r8,r4
0e6d3c  movbz r12,0xf510
0e6d40  shl r12,#0x8
0e6d42  movbz r4,0xf50f
0e6d46  or r12,r4
0e6d48  mov r15,#0xaaaa
0e6d4c  and r15,r8
0e6d4e  shr r15,#0x1
0e6d50  mov r13,#0x5555
0e6d54  and r13,r8
0e6d56  mov r9,#0xaaaa
0e6d5a  and r9,r12
0e6d5c  shr r9,#0x1
0e6d5e  mov r14,#0x5555
0e6d62  and r14,r12
0e6d64  mov r1,r15
0e6d66  cpl r1
0e6d68  mov r7,r1
0e6d6a  mov r2,r13
0e6d6c  cpl r2
0e6d6e  and r7,r2
0e6d70  mov r3,r9
0e6d72  cpl r3
0e6d74  mov r6,r3
0e6d76  mov r11,r14
0e6d78  cpl r11
0e6d7a  and r6,r11
0e6d7c  mov r4,#0x5555
0e6d80  and r4,r7
0e6d82  or r4,0xf85a
0e6d86  mov r5,#0x5555
0e6d8a  and r5,r6
0e6d8c  shl r5,#0x1
0e6d8e  or r4,r5
0e6d90  and r4,0xf868
0e6d94  mov 0xf85a,r4
0e6d98  mov r5,r15
0e6d9a  and r5,r2
0e6d9c  mov [r0],r5
0e6d9e  mov r2,r9
0e6da0  and r2,r11
0e6da2  mov [r0+#0x2],r2
0e6da6  and r5,#0x5555
0e6daa  and r2,#0x5555
0e6dae  shl r2,#0x1
0e6db0  or r5,r2
0e6db2  or 0xf858,r5
0e6db6  mov r5,r1
0e6db8  and r5,r13
0e6dba  mov [r0+#0x4],r5
0e6dbe  mov r2,r3
0e6dc0  and r2,r14
0e6dc2  mov [r0+#0x6],r2
0e6dc6  and r5,#0x5555
0e6dca  or r5,0xf864
0e6dce  and r2,#0x5555
0e6dd2  shl r2,#0x1
0e6dd4  or r5,r2
0e6dd6  and r5,0xf868
0e6dda  mov r2,0xf858
0e6dde  or r2,0xf85a
0e6de2  cpl r2
0e6de4  and r5,r2
0e6de6  mov 0xf864,r5
0e6dea  and r5,0xf866
0e6dee  and r5,#0x400
0e6df2  cmp r5,#0x0
0e6df4  jmpr cc_EQ,0x0e6e08
0e6df6  movb RL4,#0x33
0e6dfa  movb 0xf505,RL4
0e6dfe  mov r4,#0xfbff
0e6e02  and 0xf866,r4
0e6e06  jmpr cc_UC,0x0e6e2e
0e6e08  LAB_0e6e08: mov r4,0xf864
0e6e0c  and r4,#0x400
0e6e10  cmp r4,#0x0
0e6e12  jmpr cc_NE,0x0e6e18
0e6e14  movb 0xf505,0xff1c
0e6e18  LAB_0e6e18: movb RL4,0xf505
0e6e1c  cmpb RL4,#0x0
0e6e1e  jmpr cc_NE,0x0e6e2a
0e6e20  mov r4,#0x400
0e6e24  or 0xf866,r4
0e6e28  jmpr cc_UC,0x0e6e2e
0e6e2a  LAB_0e6e2a: addb 0xf505,0xff1e
0e6e2e  LAB_0e6e2e: mov r4,0xf864
0e6e32  and r4,0xf866
0e6e36  and r4,#0x4000
0e6e3a  cmp r4,#0x0
0e6e3c  jmpr cc_EQ,0x0e6e50
0e6e3e  movb RL4,#0x33
0e6e42  movb 0xf504,RL4
0e6e46  mov r4,#0xbfff
0e6e4a  and 0xf866,r4
0e6e4e  jmpr cc_UC,0x0e6e76
0e6e50  LAB_0e6e50: mov r4,0xf864
0e6e54  and r4,#0x4000
0e6e58  cmp r4,#0x0
0e6e5a  jmpr cc_NE,0x0e6e60
0e6e5c  movb 0xf504,0xff1c
0e6e60  LAB_0e6e60: movb RL4,0xf504
0e6e64  cmpb RL4,#0x0
0e6e66  jmpr cc_NE,0x0e6e72
0e6e68  mov r4,#0x4000
0e6e6c  or 0xf866,r4
0e6e70  jmpr cc_UC,0x0e6e76
0e6e72  LAB_0e6e72: addb 0xf504,0xff1e
0e6e76  LAB_0e6e76: mov r4,0xf864
0e6e7a  and r4,0xf866
0e6e7e  and r4,#0x1000
0e6e82  cmp r4,#0x0
0e6e84  jmpr cc_EQ,0x0e6e98
0e6e86  movb RL4,#0x33
0e6e8a  movb 0xf503,RL4
0e6e8e  mov r4,#0xefff
0e6e92  and 0xf866,r4
0e6e96  jmpr cc_UC,0x0e6ebe
0e6e98  LAB_0e6e98: mov r4,0xf864
0e6e9c  and r4,#0x1000
0e6ea0  cmp r4,#0x0
0e6ea2  jmpr cc_NE,0x0e6ea8
0e6ea4  movb 0xf503,0xff1c
0e6ea8  LAB_0e6ea8: movb RL4,0xf503
0e6eac  cmpb RL4,#0x0
0e6eae  jmpr cc_NE,0x0e6eba
0e6eb0  mov r4,#0x1000
0e6eb4  or 0xf866,r4
0e6eb8  jmpr cc_UC,0x0e6ebe
0e6eba  LAB_0e6eba: addb 0xf503,0xff1e
0e6ebe  LAB_0e6ebe: mov r4,0xf864
0e6ec2  and r4,0xf866
0e6ec6  and r4,#0x100
0e6eca  cmp r4,#0x0
0e6ecc  jmpr cc_EQ,0x0e6ee0
0e6ece  movb RL4,#0x33
0e6ed2  movb 0xf502,RL4
0e6ed6  mov r4,#0xfeff
0e6eda  and 0xf866,r4
0e6ede  jmpr cc_UC,0x0e6f06
0e6ee0  LAB_0e6ee0: mov r4,0xf864
0e6ee4  and r4,#0x100
0e6ee8  cmp r4,#0x0
0e6eea  jmpr cc_NE,0x0e6ef0
0e6eec  movb 0xf502,0xff1c
0e6ef0  LAB_0e6ef0: movb RL4,0xf502
0e6ef4  cmpb RL4,#0x0
0e6ef6  jmpr cc_NE,0x0e6f02
0e6ef8  mov r4,#0x100
0e6efc  or 0xf866,r4
0e6f00  jmpr cc_UC,0x0e6f06
0e6f02  LAB_0e6f02: addb 0xf502,0xff1e
0e6f06  LAB_0e6f06: movbz r12,0xf50c
0e6f0a  shl r12,#0x8
0e6f0c  and r12,0xf86e
0e6f10  mov r4,#0x100
0e6f14  and r4,r12
0e6f16  cmp r4,#0x0
0e6f18  jmpr cc_EQ,0x0e6f20
0e6f1a  mov r4,#0x2
0e6f1c  or 0xf858,r4
0e6f20  LAB_0e6f20: mov r4,#0x200
0e6f24  and r4,r12
0e6f26  cmp r4,#0x0
0e6f28  jmpr cc_EQ,0x0e6f30
0e6f2a  mov r4,#0x8
0e6f2c  or 0xf858,r4
0e6f30  LAB_0e6f30: mov r4,0xf864
0e6f34  and r4,0xf866
0e6f38  or 0xf85c,r4
0e6f3c  mov r4,0xf866
0e6f40  cpl r4
0e6f42  and 0xf864,r4
0e6f46  mov r4,#0x57aa
0e6f4a  and 0xf866,r4
0e6f4e  mov r4,0xf858
0e6f52  or 0xf86a,r4
0e6f56  or r4,0xf85a
0e6f5a  or r4,0xf85c
0e6f5e  mov 0xf85e,r4
0e6f62  jmpr cc_UC,0x0e6f66
0e6f64  LAB_0e6f64: bset 0xfd98.0x8
0e6f66  LAB_0e6f66: add r0,#0x8
0e6f6a  mov r6,[r0+]
0e6f6c  mov r7,[r0+]
0e6f6e  mov r8,[r0+]
0e6f70  mov r9,[r0+]
0e6f72  rets
*/
