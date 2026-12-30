// can2_mode_sm_b @ 0e3cb4  (316 bytes)

/* CAN2 upper layer B / CCP layer state machine (state 0xE6D2: 0 off, 0x20 on, 0x30 passive):
   handles mode 0x22 ('o'/'n'/'p', sets 0xFDAA.0), rx/tx callbacks 0x14/0x15, and CCP DTO send
   0x30/0x8C (S75 09c0c0) */

void can2_mode_sm_b(ushort param_1)

{
  char cVar1;
  short sVar2;
  ushort uVar3;
  
  sVar2 = DAT_00e6d2;
  if (sVar2 == 0) {
    if ((*(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) == '\"') &&
       (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) == 'o')) {
      uVar3 = DAT_00fdaa;
      DAT_00fdaa = uVar3 | 1;
      DAT_00e6d2 = 0x20;
    }
    else {
      cVar1 = DAT_00e403;
      DAT_00e403 = cVar1 + '\x01';
    }
  }
  else if (sVar2 == 0x20) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0xf0000);
    if (cVar1 == '\"') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) == 'n') {
        uVar3 = DAT_00fdaa;
        DAT_00fdaa = uVar3 & 0xfffe;
        DAT_00e6d2 = 0;
      }
      else if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) == 'p') {
        uVar3 = DAT_00fdaa;
        DAT_00fdaa = uVar3 & 0xfffe;
        DAT_00e6d2 = 0x30;
      }
      else {
        cVar1 = DAT_00e403;
        DAT_00e403 = cVar1 + '\x01';
      }
    }
    else if (cVar1 == '\x15') {
      sys_call_far_r4r5();
    }
    else if (cVar1 == '\x14') {
      sys_call_far_r4r5();
    }
    else if (cVar1 == '0') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) == -0x74) {
        can2_ccp_dto_build();
        can2_drv_api(0xe6c0);
      }
      else {
        cVar1 = DAT_00e403;
        DAT_00e403 = cVar1 + '\x01';
      }
    }
    else {
      cVar1 = DAT_00e403;
      DAT_00e403 = cVar1 + '\x01';
    }
  }
  else if (sVar2 == 0x30) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0xf0000) == '\"') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) == 'n') {
        DAT_00e6d2 = 0;
      }
      else if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) == 'o') {
        uVar3 = DAT_00fdaa;
        DAT_00fdaa = uVar3 | 1;
        can2_buf_reset();
        DAT_00e6d2 = 0x20;
      }
      else {
        cVar1 = DAT_00e403;
        DAT_00e403 = cVar1 + '\x01';
      }
    }
    else {
      cVar1 = DAT_00e403;
      DAT_00e403 = cVar1 + '\x01';
    }
  }
  else {
    cVar1 = DAT_00e403;
    DAT_00e403 = cVar1 + '\x01';
  }
  return;
}


/* ---- disassembly ----
0e3cb4  mov [-r0],r9
0e3cb6  mov [-r0],r6
0e3cb8  mov r9,r12
0e3cba  mov r4,0xe6d2
0e3cbe  cmp r4,#0x0
0e3cc0  jmpr cc_EQ,0x0e3cd4
0e3cc2  cmp r4,#0x20
0e3cc6  jmpr cc_EQ,0x0e3cfc
0e3cc8  cmp r4,#0x30
0e3ccc  jmpa cc_EQ,0x0e3da8
0e3cd0  jmpa cc_UC,0x0e3de6
0e3cd4  LAB_0e3cd4: movb RL4,[r9]
0e3cd6  cmpb RL4,#0x22
0e3cda  jmpr cc_NE,0x0e3cf4
0e3cdc  movb RL4,[r9+#0x2]
0e3ce0  cmpb RL4,#0x6f
0e3ce4  jmpr cc_NE,0x0e3cf4
0e3ce6  bset 0xfdaa.0x0
0e3ce8  mov r4,#0x20
0e3cec  mov 0xe6d2,r4
0e3cf0  jmpa cc_UC,0x0e3dea
0e3cf4  LAB_0e3cf4: subb 0xe403,0xff1e
0e3cf8  jmpa cc_UC,0x0e3dea
0e3cfc  LAB_0e3cfc: movb RL4,[r9]
0e3cfe  cmpb RL4,#0x22
0e3d02  jmpr cc_EQ,0x0e3d18
0e3d04  cmpb RL4,#0x15
0e3d08  jmpr cc_EQ,0x0e3d46
0e3d0a  cmpb RL4,#0x14
0e3d0e  jmpr cc_EQ,0x0e3d64
0e3d10  cmpb RL4,#0x30
0e3d14  jmpr cc_EQ,0x0e3d82
0e3d16  jmpr cc_UC,0x0e3da2
0e3d18  LAB_0e3d18: mov r6,r9
0e3d1a  add r6,#0x2
0e3d1c  movb RL4,[r6]
0e3d1e  cmpb RL4,#0x6e
0e3d22  jmpr cc_NE,0x0e3d2c
0e3d24  bclr 0xfdaa.0x0
0e3d26  mov 0xe6d2,0xff1c
0e3d2a  jmpr cc_UC,0x0e3dea
0e3d2c  LAB_0e3d2c: movb RL4,[r6]
0e3d2e  cmpb RL4,#0x70
0e3d32  jmpr cc_NE,0x0e3d40
0e3d34  bclr 0xfdaa.0x0
0e3d36  mov r4,#0x30
0e3d3a  mov 0xe6d2,r4
0e3d3e  jmpr cc_UC,0x0e3dea
0e3d40  LAB_0e3d40: subb 0xe403,0xff1e
0e3d44  jmpr cc_UC,0x0e3dea
0e3d46  LAB_0e3d46: movb RL4,[r9+#0x2]
0e3d4a  movbz r4,RL4
0e3d4c  mov r5,r4
0e3d4e  shl r5,#0x2
0e3d50  sub r5,r4
0e3d52  shl r5,#0x2
0e3d54  mov r10,r5
0e3d56  mov r4,[r10+#0x4320]
0e3d5a  mov r5,[r10+#0x4322]
0e3d5e  calls 0x0df536
0e3d62  jmpr cc_UC,0x0e3dea
0e3d64  LAB_0e3d64: movb RL4,[r9+#0x2]
0e3d68  movbz r4,RL4
0e3d6a  mov r5,r4
0e3d6c  shl r5,#0x2
0e3d6e  sub r5,r4
0e3d70  shl r5,#0x2
0e3d72  mov r10,r5
0e3d74  mov r4,[r10+#0x4320]
0e3d78  mov r5,[r10+#0x4322]
0e3d7c  calls 0x0df536
0e3d80  jmpr cc_UC,0x0e3dea
0e3d82  LAB_0e3d82: movb RL4,[r9+#0x2]
0e3d86  cmpb RL4,#0x8c
0e3d8a  jmpr cc_EQ,0x0e3d8e
0e3d8c  jmpr cc_UC,0x0e3d9c
0e3d8e  LAB_0e3d8e: calls 0x0e413e
0e3d92  mov r12,#0xe6c0
0e3d96  calls 0x0e32ee
0e3d9a  jmpr cc_UC,0x0e3dea
0e3d9c  LAB_0e3d9c: subb 0xe403,0xff1e
0e3da0  jmpr cc_UC,0x0e3dea
0e3da2  LAB_0e3da2: subb 0xe403,0xff1e
0e3da6  jmpr cc_UC,0x0e3dea
0e3da8  LAB_0e3da8: movb RL4,[r9]
0e3daa  cmpb RL4,#0x22
0e3dae  jmpr cc_NE,0x0e3de0
0e3db0  mov r6,r9
0e3db2  add r6,#0x2
0e3db4  movb RL4,[r6]
0e3db6  cmpb RL4,#0x6e
0e3dba  jmpr cc_NE,0x0e3dc2
0e3dbc  mov 0xe6d2,0xff1c
0e3dc0  jmpr cc_UC,0x0e3dea
0e3dc2  LAB_0e3dc2: movb RL4,[r6]
0e3dc4  cmpb RL4,#0x6f
0e3dc8  jmpr cc_NE,0x0e3dda
0e3dca  bset 0xfdaa.0x0
0e3dcc  calls 0x0e40f4
0e3dd0  mov r4,#0x20
0e3dd4  mov 0xe6d2,r4
0e3dd8  jmpr cc_UC,0x0e3dea
0e3dda  LAB_0e3dda: subb 0xe403,0xff1e
0e3dde  jmpr cc_UC,0x0e3dea
0e3de0  LAB_0e3de0: subb 0xe403,0xff1e
0e3de4  jmpr cc_UC,0x0e3dea
0e3de6  LAB_0e3de6: subb 0xe403,0xff1e
0e3dea  LAB_0e3dea: mov r6,[r0+]
0e3dec  mov r9,[r0+]
0e3dee  rets
*/
