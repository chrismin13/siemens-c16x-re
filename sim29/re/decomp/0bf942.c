// obd_pid_mask_query_chk @ 0bf942  (124 bytes)

/* Scans requested PID/MID list: returns bit 0 if any multiple of 0x20 (supported-mask query), bit 1
   if any non-0x20 item */

byte obd_pid_mask_query_chk(char param_1,short param_2,byte param_3)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  
  bVar3 = 0;
  bVar2 = 0;
  while (bVar4 = bVar2, bVar4 < param_3) {
    cVar1 = *(char *)((uint3)(param_2 + (ushort)bVar4 & 0x3fff) + 0xf0000);
    if (cVar1 == '\0') {
      bVar3 = bVar3 | 1;
    }
    else if (cVar1 == ' ') {
      bVar3 = bVar3 | 1;
    }
    else if (cVar1 == '@') {
      bVar3 = bVar3 | 1;
    }
    else if (cVar1 == '`') {
      bVar3 = bVar3 | 1;
    }
    else if (cVar1 == -0x80) {
      bVar3 = bVar3 | 1;
    }
    else if (cVar1 == -0x60) {
      bVar3 = bVar3 | 1;
    }
    else if (cVar1 == -0x40) {
      bVar3 = bVar3 | 1;
    }
    else if (cVar1 == -0x20) {
      bVar3 = bVar3 | 1;
    }
    else {
      bVar3 = bVar3 | 2;
    }
    bVar2 = bVar4 + 1;
    if (param_1 == '\x02') {
      bVar2 = bVar4 + 2;
    }
  }
  return bVar3;
}


/* ---- disassembly ----
0bf942  mov [-r0],r7
0bf944  mov [-r0],r6
0bf946  movb RL7,#0x0
0bf948  movb RL6,#0x0
0bf94a  jmpr cc_UC,0x0bf9b0
0bf94c  LAB_0bf94c: movbz r4,RL7
0bf94e  mov r5,r13
0bf950  add r5,r4
0bf952  movb RL4,[r5]
0bf954  cmpb RL4,#0x0
0bf956  jmpr cc_EQ,0x0bf984
0bf958  cmpb RL4,#0x20
0bf95c  jmpr cc_EQ,0x0bf988
0bf95e  cmpb RL4,#0x40
0bf962  jmpr cc_EQ,0x0bf98c
0bf964  cmpb RL4,#0x60
0bf968  jmpr cc_EQ,0x0bf990
0bf96a  cmpb RL4,#0x80
0bf96e  jmpr cc_EQ,0x0bf994
0bf970  cmpb RL4,#0xa0
0bf974  jmpr cc_EQ,0x0bf998
0bf976  cmpb RL4,#0xc0
0bf97a  jmpr cc_EQ,0x0bf99c
0bf97c  cmpb RL4,#0xe0
0bf980  jmpr cc_EQ,0x0bf9a0
0bf982  jmpr cc_UC,0x0bf9a4
0bf984  LAB_0bf984: orb RL6,#0x1
0bf986  jmpr cc_UC,0x0bf9a6
0bf988  LAB_0bf988: orb RL6,#0x1
0bf98a  jmpr cc_UC,0x0bf9a6
0bf98c  LAB_0bf98c: orb RL6,#0x1
0bf98e  jmpr cc_UC,0x0bf9a6
0bf990  LAB_0bf990: orb RL6,#0x1
0bf992  jmpr cc_UC,0x0bf9a6
0bf994  LAB_0bf994: orb RL6,#0x1
0bf996  jmpr cc_UC,0x0bf9a6
0bf998  LAB_0bf998: orb RL6,#0x1
0bf99a  jmpr cc_UC,0x0bf9a6
0bf99c  LAB_0bf99c: orb RL6,#0x1
0bf99e  jmpr cc_UC,0x0bf9a6
0bf9a0  LAB_0bf9a0: orb RL6,#0x1
0bf9a2  jmpr cc_UC,0x0bf9a6
0bf9a4  LAB_0bf9a4: orb RL6,#0x2
0bf9a6  LAB_0bf9a6: addb RL7,#0x1
0bf9a8  mov r4,r12
0bf9aa  cmpb RL4,#0x2
0bf9ac  jmpr cc_NE,0x0bf9b0
0bf9ae  addb RL7,#0x1
0bf9b0  LAB_0bf9b0: mov r4,r14
0bf9b2  cmpb RL7,RL4
0bf9b4  jmpr cc_C,0x0bf94c
0bf9b6  movb RL4,RL6
0bf9b8  mov r6,[r0+]
0bf9ba  mov r7,[r0+]
0bf9bc  rets
*/
