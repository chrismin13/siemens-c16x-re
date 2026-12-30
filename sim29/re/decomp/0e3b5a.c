// can2_nm_sm @ 0e3b5a  (238 bytes)

/* WARNING: Removing unreachable block (ram,0x0e3bae) */
/* CAN2 network manager state machine (state 0xE6D4: 0 off, 0x20 on, 0x30 bus-off): handles 0x2C
   start, 0x2D stop, 0x16 bus status (3->bus-off 0e3e38, 0->recover); bad code counts 0xE401 */

void can2_nm_sm(ushort param_1)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  
  sVar2 = v_can2_nm_state;
  if (sVar2 == 0) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) == ',') {
      DAT_00e6cc = 0x1d;
      can2_il_request(0xe6cc);
      can2_mode_broadcast(0x6f);
      DAT_00e408 = 0;
      DAT_00e406 = 0;
      DAT_00e407 = 0;
      can2_rx_timeout_init();
      uVar3 = DAT_00fdaa;
      DAT_00fdaa = uVar3 & 0xfffd;
      v_can2_nm_state = 0x20;
    }
    else {
      cVar1 = DAT_00e401;
      DAT_00e401 = cVar1 + '\x01';
    }
  }
  else if (sVar2 == 0x20) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000);
    if (cVar1 == '\x16') {
      cVar1 = *(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000);
      if (cVar1 == '\x03') {
        can2_nm_bus_off();
      }
      else if (cVar1 != 'P') {
        cVar1 = DAT_00e401;
        DAT_00e401 = cVar1 + '\x01';
      }
    }
    else if (cVar1 == '-') {
      can2_nm_go_offline();
    }
    else {
      cVar1 = DAT_00e401;
      DAT_00e401 = cVar1 + '\x01';
    }
  }
  else if (sVar2 == 0x30) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000);
    if (cVar1 == '\x16') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) == '\0') {
        can2_mode_broadcast(0x6f);
        v_can2_nm_state = 0x20;
      }
      else {
        cVar1 = DAT_00e401;
        DAT_00e401 = cVar1 + '\x01';
      }
    }
    else if (cVar1 == '-') {
      uVar3 = DAT_00fdaa;
      DAT_00fdaa = uVar3 & 0xfffd;
      can2_nm_go_offline();
    }
    else {
      cVar1 = DAT_00e401;
      DAT_00e401 = cVar1 + '\x01';
    }
  }
  else {
    cVar1 = DAT_00e401;
    DAT_00e401 = cVar1 + '\x01';
  }
  return;
}


/* ---- disassembly ----
0e3b5a  mov [-r0],r9
0e3b5c  mov [-r0],r6
0e3b5e  mov r9,r12
0e3b60  mov r4,0xe6d4
0e3b64  cmp r4,#0x0
0e3b66  jmpr cc_EQ,0x0e3b76
0e3b68  cmp r4,#0x20
0e3b6c  jmpr cc_EQ,0x0e3bc6
0e3b6e  cmp r4,#0x30
0e3b72  jmpr cc_EQ,0x0e3bfe
0e3b74  jmpr cc_UC,0x0e3c3e
0e3b76  LAB_0e3b76: movb RL4,[r9]
0e3b78  cmpb RL4,#0x2c
0e3b7c  jmpr cc_EQ,0x0e3b80
0e3b7e  jmpr cc_UC,0x0e3bc0
0e3b80  LAB_0e3b80: movb RL4,#0x1d
0e3b84  movb 0xe6cc,RL4
0e3b88  mov r12,#0xe6cc
0e3b8c  calls 0x0e3216
0e3b90  mov r12,#0x6f
0e3b94  calls 0x0e3df0
0e3b98  movb 0xe408,0xff1c
0e3b9c  movb 0xe406,0xff1c
0e3ba0  movb RL6,#0x0
0e3ba2  LAB_0e3ba2: movb RL4,#0x0
0e3ba4  movbz r5,RL6
0e3ba6  movb [r5+#0xe407],RL4
0e3baa  addb RL6,#0x1
0e3bac  cmpb RL6,#0x1
0e3bae  jmpr cc_C,0x0e3ba2
0e3bb0  calls 0x0e3e20
0e3bb4  bclr 0xfdaa.0x1
0e3bb6  mov r4,#0x20
0e3bba  mov 0xe6d4,r4
0e3bbe  jmpr cc_UC,0x0e3c42
0e3bc0  LAB_0e3bc0: subb 0xe401,0xff1e
0e3bc4  jmpr cc_UC,0x0e3c42
0e3bc6  LAB_0e3bc6: movb RL4,[r9]
0e3bc8  cmpb RL4,#0x16
0e3bcc  jmpr cc_EQ,0x0e3bd6
0e3bce  cmpb RL4,#0x2d
0e3bd2  jmpr cc_EQ,0x0e3bf2
0e3bd4  jmpr cc_UC,0x0e3bf8
0e3bd6  LAB_0e3bd6: movb RL4,[r9+#0x2]
0e3bda  cmpb RL4,#0x3
0e3bdc  jmpr cc_EQ,0x0e3be6
0e3bde  cmpb RL4,#0x50
0e3be2  jmpr cc_EQ,0x0e3c42
0e3be4  jmpr cc_UC,0x0e3bec
0e3be6  LAB_0e3be6: calls 0x0e3e38
0e3bea  jmpr cc_UC,0x0e3c42
0e3bec  LAB_0e3bec: subb 0xe401,0xff1e
0e3bf0  jmpr cc_UC,0x0e3c42
0e3bf2  LAB_0e3bf2: calls 0x0e3e64
0e3bf6  jmpr cc_UC,0x0e3c42
0e3bf8  LAB_0e3bf8: subb 0xe401,0xff1e
0e3bfc  jmpr cc_UC,0x0e3c42
0e3bfe  LAB_0e3bfe: movb RL4,[r9]
0e3c00  cmpb RL4,#0x16
0e3c04  jmpr cc_EQ,0x0e3c0e
0e3c06  cmpb RL4,#0x2d
0e3c0a  jmpr cc_EQ,0x0e3c30
0e3c0c  jmpr cc_UC,0x0e3c38
0e3c0e  LAB_0e3c0e: movb RL4,[r9+#0x2]
0e3c12  cmpb RL4,#0x0
0e3c14  jmpr cc_EQ,0x0e3c18
0e3c16  jmpr cc_UC,0x0e3c2a
0e3c18  LAB_0e3c18: mov r12,#0x6f
0e3c1c  calls 0x0e3df0
0e3c20  mov r4,#0x20
0e3c24  mov 0xe6d4,r4
0e3c28  jmpr cc_UC,0x0e3c42
0e3c2a  LAB_0e3c2a: subb 0xe401,0xff1e
0e3c2e  jmpr cc_UC,0x0e3c42
0e3c30  LAB_0e3c30: bclr 0xfdaa.0x1
0e3c32  calls 0x0e3e64
0e3c36  jmpr cc_UC,0x0e3c42
0e3c38  LAB_0e3c38: subb 0xe401,0xff1e
0e3c3c  jmpr cc_UC,0x0e3c42
0e3c3e  LAB_0e3c3e: subb 0xe401,0xff1e
0e3c42  LAB_0e3c42: mov r6,[r0+]
0e3c44  mov r9,[r0+]
0e3c46  rets
*/
