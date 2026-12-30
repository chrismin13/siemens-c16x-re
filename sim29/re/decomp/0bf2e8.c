// obd_resp_append_be @ 0bf2e8  (126 bytes)

/* Appends PID byte (R15) and big-endian payload (R12, len R13) to OBD-II response buffer, prefixing
   SID+0x40 if first item */

void obd_resp_append_be(ushort param_1,byte param_2,undefined1 param_3,undefined1 param_4)

{
  short sVar1;
  ushort uVar2;
  char cVar3;
  byte bVar4;
  
  cVar3 = DAT_00e1b6;
  if (cVar3 == '\0') {
    obd_pos_sid_write(param_3);
    sVar1 = v_obd_resp_ptr;
    v_obd_resp_ptr = sVar1 + 1;
    v_obd_resp_len = 1;
    DAT_00e1b6 = 1;
    DAT_00e1b5 = 1;
  }
  uVar2 = v_obd_resp_ptr;
  sVar1 = v_obd_resp_ptr;
  v_obd_resp_ptr = sVar1 + 1;
  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = param_4;
  cVar3 = v_obd_resp_len;
  v_obd_resp_len = cVar3 + '\x01';
  sVar1 = v_obd_resp_ptr;
  v_obd_resp_ptr = sVar1 + (param_2 - 1);
  cVar3 = v_obd_resp_len;
  v_obd_resp_len = cVar3 + param_2;
  bVar4 = param_2;
  while (bVar4 != 0) {
    uVar2 = v_obd_resp_ptr;
    sVar1 = v_obd_resp_ptr;
    v_obd_resp_ptr = sVar1 + -1;
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
         *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000);
    param_1 = param_1 + 1;
    bVar4 = bVar4 - 1;
  }
  sVar1 = v_obd_resp_ptr;
  v_obd_resp_ptr = sVar1 + param_2 + 1;
  return;
}


/* ---- disassembly ----
0bf2e8  mov [-r0],r15
0bf2ea  mov [-r0],r14
0bf2ec  mov [-r0],r9
0bf2ee  mov [-r0],r7
0bf2f0  mov [-r0],r6
0bf2f2  mov r7,r13
0bf2f4  mov r9,r12
0bf2f6  movb RL6,RL7
0bf2f8  movb RL4,0xe1b6
0bf2fc  cmpb RL4,#0x0
0bf2fe  jmpr cc_NE,0x0bf320
0bf300  movb RL5,[r0+#0x6]
0bf304  movbz r12,RL5
0bf306  calls 0x0bf2da
0bf30a  sub 0xcdd8,0xff1e
0bf30e  movb RL4,#0x1
0bf310  movb 0xe1b4,RL4
0bf314  movb RL5,#0x1
0bf316  movb 0xe1b6,RL5
0bf31a  movb RL3,#0x1
0bf31c  movb 0xe1b5,RL3
0bf320  LAB_0bf320: movb RL4,[r0+#0x8]
0bf324  mov r5,0xcdd8
0bf328  sub 0xcdd8,0xff1e
0bf32c  movb [r5],RL4
0bf32e  subb 0xe1b4,0xff1e
0bf332  movbz r4,RL7
0bf334  sub r4,#0x1
0bf336  add 0xcdd8,r4
0bf33a  addb 0xe1b4,RL7
0bf33e  jmpr cc_UC,0x0bf34c
0bf340  LAB_0bf340: mov r4,0xcdd8
0bf344  add 0xcdd8,0xff1e
0bf348  movb [r4],[r9]
0bf34a  add r9,#0x1
0bf34c  LAB_0bf34c: movb RL4,RL6
0bf34e  subb RL6,#0x1
0bf350  cmpb RL4,#0x0
0bf352  jmpr cc_NE,0x0bf340
0bf354  movbz r4,RL7
0bf356  add r4,#0x1
0bf358  add 0xcdd8,r4
0bf35c  mov r6,[r0+]
0bf35e  mov r7,[r0+]
0bf360  mov r9,[r0+]
0bf362  add r0,#0x4
0bf364  rets
*/
