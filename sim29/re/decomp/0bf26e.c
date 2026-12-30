// obd_nrc_write @ 0bf26e  (74 bytes)

/* Writes 3-byte ISO 14230/15031 negative response (0x7F, SID, NRC) to response buffer if 0xE1C1==1
   and no positive response sent */

void obd_nrc_write(undefined2 param_1)

{
  ushort uVar1;
  short sVar2;
  char cVar3;
  undefined1 uVar4;
  
  cVar3 = DAT_00e1c1;
  if ((cVar3 == '\x01') && (cVar3 = DAT_00e1b5, cVar3 == '\0')) {
    v_obd_resp_ptr = param_1;
    uVar1 = v_obd_resp_ptr;
    sVar2 = v_obd_resp_ptr;
    v_obd_resp_ptr = sVar2 + 1;
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = 0x7f;
    uVar1 = v_obd_resp_ptr;
    sVar2 = v_obd_resp_ptr;
    v_obd_resp_ptr = sVar2 + 1;
    uVar4 = DAT_00e1c4;
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar4;
    uVar1 = v_obd_resp_ptr;
    sVar2 = v_obd_resp_ptr;
    v_obd_resp_ptr = sVar2 + 1;
    uVar4 = DAT_00e1c3;
    *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000) = uVar4;
    v_obd_resp_len = 3;
    DAT_00e1c1 = 0;
    DAT_00e1b7 = 0;
  }
  return;
}


/* ---- disassembly ----
0bf26e  movb RL4,0xe1c1
0bf272  cmpb RL4,#0x1
0bf274  jmpr cc_NE,0x0bf2b6
0bf276  movb RL5,0xe1b5
0bf27a  cmpb RL5,#0x0
0bf27c  jmpr cc_NE,0x0bf2b6
0bf27e  mov 0xcdd8,r12
0bf282  movb RL3,#0x7f
0bf286  mov r4,0xcdd8
0bf28a  sub 0xcdd8,0xff1e
0bf28e  movb [r4],RL3
0bf290  mov r4,0xcdd8
0bf294  sub 0xcdd8,0xff1e
0bf298  movb [r4],0xe1c4
0bf29c  mov r4,0xcdd8
0bf2a0  sub 0xcdd8,0xff1e
0bf2a4  movb [r4],0xe1c3
0bf2a8  movb RL4,#0x3
0bf2aa  movb 0xe1b4,RL4
0bf2ae  movb 0xe1c1,0xff1c
0bf2b2  movb 0xe1b7,0xff1c
0bf2b6  LAB_0bf2b6: rets
*/
