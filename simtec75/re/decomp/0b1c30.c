// imm_tx_490 @ 0b1c30  (462 bytes)

/* task 0x56: secret export on CAN 0x490 (object 18) after a 0x488 $3B 6C with the right code: 10 30
   3B 6C <code: 0xCCF0 hi/lo, 0xCCEE hi/lo>, 21..26 = counter, 0xCC81[12], 0xCC8D[12] +
   0xCCBC/0xCCBB, 0xCCAD[16] (same layout as a 0x488 $3B 61/63 request) */

void imm_tx_490(void)

{
  ushort uVar1;
  
  switch(DAT_00c791 & 0xf) {
  case 0:
    DAT_00c791 = '\x10';
    v_can_tx_buf = 0x10;
    DAT_00d125 = 0x30;
    DAT_00d126 = 0x3b;
    DAT_00d127 = 0x6c;
    DAT_00d128 = DAT_00ccf0._1_1_;
    DAT_00d129 = (undefined1)DAT_00ccf0;
    DAT_00d12a = DAT_00ccee._1_1_;
    DAT_00d12b = (undefined1)DAT_00ccee;
    DAT_00d120 = 0x18;
    DAT_00d123 = DAT_093397;
    DAT_00d122 = 0x12;
    can_api_request(0xd120);
    DAT_00c791 = DAT_00c791 + '\x11';
    DAT_00f610 = 10;
    return;
  case 1:
    v_can_tx_buf = DAT_00c791;
    DAT_00d125 = DAT_00ccec._1_1_;
    DAT_00d126 = (undefined1)DAT_00ccec;
    DAT_00d127 = DAT_00cc8c;
    DAT_00d128 = DAT_00cc8b;
    DAT_00d129 = DAT_00cc8a;
    DAT_00d12a = DAT_00cc89;
    DAT_00d12b = DAT_00cc88;
    break;
  case 2:
    v_can_tx_buf = DAT_00c791;
    uVar1 = 1;
    do {
      (&v_can_tx_buf)[uVar1] = (&DAT_00cc81)[7 - uVar1];
      uVar1 = uVar1 + 1;
    } while (uVar1 < 8);
    break;
  case 3:
    v_can_tx_buf = DAT_00c791;
    uVar1 = 1;
    do {
      (&v_can_tx_buf)[uVar1] = (&DAT_00cc8d)[0xc - uVar1];
      uVar1 = uVar1 + 1;
    } while (uVar1 < 8);
    break;
  case 4:
    v_can_tx_buf = DAT_00c791;
    uVar1 = 1;
    do {
      (&v_can_tx_buf)[uVar1] = (&DAT_00cc8d)[5 - uVar1];
      uVar1 = uVar1 + 1;
    } while (uVar1 < 6);
    DAT_00d12a = DAT_00ccbc;
    DAT_00d12b = DAT_00ccbb;
    break;
  case 5:
    v_can_tx_buf = DAT_00c791;
    uVar1 = 1;
    do {
      (&v_can_tx_buf)[uVar1] = (&DAT_00ccad)[0xe - uVar1];
      uVar1 = uVar1 + 1;
    } while (uVar1 < 8);
    break;
  case 6:
    v_can_tx_buf = DAT_00c791;
    uVar1 = 1;
    do {
      (&v_can_tx_buf)[uVar1] = (&DAT_00ccad)[7 - uVar1];
      uVar1 = uVar1 + 1;
    } while (uVar1 < 8);
    DAT_00d120 = 0x18;
    DAT_00d123 = DAT_093397;
    DAT_00d122 = 0x12;
    can_api_request(0xd120);
    DAT_00c791 = 0;
    imm_queue_tx_480();
  default:
    return;
  }
  DAT_00d120 = 0x18;
  DAT_00d123 = DAT_093397;
  DAT_00d122 = 0x12;
  can_api_request(0xd120);
  DAT_00c791 = DAT_00c791 + 1;
  DAT_00f610 = 10;
  return;
}


/* ---- disassembly ----
0b1c30  movb RL1,0xc791
0b1c34  andb RL1,#0xf
0b1c38  cmpb RL1,#0x6
0b1c3a  jmpa cc_UGT,0x0b1dfc
0b1c3e  movbz r12,RL1
0b1c40  shl r12,#0x1
0b1c42  add r12,#0x8c50
0b1c46  mov r12,[r12]
0b1c48  switchD: jmpi cc_UC,[r12]
0b1c4a  caseD_0: movb RL1,#0x10
0b1c4e  movb 0xc791,RL1
0b1c52  movb 0xd124,RL1
0b1c56  movb RL2,#0x30
0b1c5a  movb 0xd125,RL2
0b1c5e  movb RL3,#0x3b
0b1c62  movb 0xd126,RL3
0b1c66  movb RL4,#0x6c
0b1c6a  movb 0xd127,RL4
0b1c6e  movb RL5,0xccf1
0b1c72  movb 0xd128,RL5
0b1c76  movb RL1,0xccf0
0b1c7a  movb 0xd129,RL1
0b1c7e  movb RL1,0xccef
0b1c82  movb 0xd12a,RL1
0b1c86  movb RL1,0xccee
0b1c8a  movb 0xd12b,RL1
0b1c8e  movb RL1,#0x18
0b1c92  movb 0xd120,RL1
0b1c96  movb RL1,0xb397
0b1c9a  movb 0xd123,RL1
0b1c9e  movb RL1,#0x12
0b1ca2  movb 0xd122,RL1
0b1ca6  mov r12,#0xd120
0b1caa  calls 0x0981f2
0b1cae  movb RL1,#0x11
0b1cb2  addb 0xc791,RL1
0b1cb6  jmpa cc_UC,0x0b1dae
0b1cba  caseD_1: movb RL1,0xc791
0b1cbe  movb 0xd124,RL1
0b1cc2  movb RL2,0xcced
0b1cc6  movb 0xd125,RL2
0b1cca  movb RL3,0xccec
0b1cce  movb 0xd126,RL3
0b1cd2  movb RL4,0xcc8c
0b1cd6  movb 0xd127,RL4
0b1cda  movb RL5,0xcc8b
0b1cde  movb 0xd128,RL5
0b1ce2  movb RL1,0xcc8a
0b1ce6  movb 0xd129,RL1
0b1cea  movb RL1,0xcc89
0b1cee  movb 0xd12a,RL1
0b1cf2  movb RL1,0xcc88
0b1cf6  movb 0xd12b,RL1
0b1cfa  jmpa cc_UC,0x0b1d8a
0b1cfe  caseD_2: movb RL1,0xc791
0b1d02  movb 0xd124,RL1
0b1d06  mov r12,#0x1
0b1d08  LAB_0b1d08: mov r13,#0x7
0b1d0a  sub r13,r12
0b1d0c  movb RL1,[r13+#0xcc81]
0b1d10  movb [r12+#0xd124],RL1
0b1d14  add r12,#0x1
0b1d16  cmp r12,#0x8
0b1d1a  jmpr cc_C,0x0b1d08
0b1d1c  jmpr cc_UC,0x0b1d8a
0b1d1e  caseD_3: movb RL1,0xc791
0b1d22  movb 0xd124,RL1
0b1d26  mov r12,#0x1
0b1d28  LAB_0b1d28: mov r13,#0xc
0b1d2a  sub r13,r12
0b1d2c  movb RL1,[r13+#0xcc8d]
0b1d30  movb [r12+#0xd124],RL1
0b1d34  add r12,#0x1
0b1d36  cmp r12,#0x8
0b1d3a  jmpr cc_C,0x0b1d28
0b1d3c  jmpr cc_UC,0x0b1d8a
0b1d3e  caseD_4: movb RL1,0xc791
0b1d42  movb 0xd124,RL1
0b1d46  mov r12,#0x1
0b1d48  LAB_0b1d48: mov r13,#0x5
0b1d4a  sub r13,r12
0b1d4c  movb RL1,[r13+#0xcc8d]
0b1d50  movb [r12+#0xd124],RL1
0b1d54  add r12,#0x1
0b1d56  cmp r12,#0x6
0b1d58  jmpr cc_C,0x0b1d48
0b1d5a  movb RL1,0xccbc
0b1d5e  movb 0xd12a,RL1
0b1d62  movb RL2,0xccbb
0b1d66  movb 0xd12b,RL2
0b1d6a  jmpr cc_UC,0x0b1d8a
0b1d6c  caseD_5: movb RL1,0xc791
0b1d70  movb 0xd124,RL1
0b1d74  mov r12,#0x1
0b1d76  LAB_0b1d76: mov r13,#0xe
0b1d78  sub r13,r12
0b1d7a  movb RL1,[r13+#0xccad]
0b1d7e  movb [r12+#0xd124],RL1
0b1d82  add r12,#0x1
0b1d84  cmp r12,#0x8
0b1d88  jmpr cc_C,0x0b1d76
0b1d8a  LAB_0b1d8a: movb RL1,#0x18
0b1d8e  movb 0xd120,RL1
0b1d92  movb RL2,0xb397
0b1d96  movb 0xd123,RL2
0b1d9a  movb RL3,#0x12
0b1d9e  movb 0xd122,RL3
0b1da2  mov r12,#0xd120
0b1da6  calls 0x0981f2
0b1daa  subb 0xc791,0xff1e
0b1dae  LAB_0b1dae: mov r12,#0xa
0b1db0  mov 0xf610,r12
0b1db4  rets
0b1db6  caseD_6: movb RL1,0xc791
0b1dba  movb 0xd124,RL1
0b1dbe  mov r12,#0x1
0b1dc0  LAB_0b1dc0: mov r13,#0x7
0b1dc2  sub r13,r12
0b1dc4  movb RL1,[r13+#0xccad]
0b1dc8  movb [r12+#0xd124],RL1
0b1dcc  add r12,#0x1
0b1dce  cmp r12,#0x8
0b1dd2  jmpr cc_C,0x0b1dc0
0b1dd4  movb RL1,#0x18
0b1dd8  movb 0xd120,RL1
0b1ddc  movb RL2,0xb397
0b1de0  movb 0xd123,RL2
0b1de4  movb RL3,#0x12
0b1de8  movb 0xd122,RL3
0b1dec  mov r12,#0xd120
0b1df0  calls 0x0981f2
0b1df4  movb 0xc791,0xff1c
0b1df8  calls 0x0b1b1a
0b1dfc  default: rets
*/
