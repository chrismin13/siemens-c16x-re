// can_rx_timeout_tick @ 0981bc  (54 bytes)

/* Every 10 ms (task 0x5D, queued at 096e22): receive time limit of the two supervised CAN messages.
   Counts 0xCD74 (0x382 from the gearbox) and 0xCD75 (0x380 from the body) down; when one reaches 0
   it sends code 0x31 to can_api_request, which marks the message as lost (0981bc, 0981f2). Limit 25
   passes = 250 ms, from program 0x933F7. Has nothing to do with ISO-TP, CORRECTS the old name
   can_isotp_tick */

void can_rx_timeout_tick(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = 0;
  do {
    uVar1 = bVar2 + 0xcd74;
    if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\0') {
      DAT_00f900 = 0x31;
      DAT_00f902 = bVar2;
      can_api_request(0xf900);
    }
    else {
      *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
           *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) + -1;
    }
    bVar2 = bVar2 + 1;
  } while (bVar2 < 2);
  return;
}


/* ---- disassembly ----
0981bc  mov [-r0],r6
0981be  movb RL6,#0x0
0981c0  caseD_cb: mov r12,#0xcd74
0981c4  movbz r13,RL6
0981c6  add r12,r13
0981c8  movb RL1,[r12]
0981ca  caseD_fb: jmpr cc_NE,0x0981e2
0981cc  movb RL1,#0x31
0981d0  movb 0xf900,RL1
0981d4  movb 0xf902,RL6
0981d8  mov r12,#0xf900
0981dc  calls 0x0981f2
0981e0  jmpr cc_UC,0x0981e8
0981e2  LAB_0981e2: movb RL1,[r12]
0981e4  subb RL1,#0x1
0981e6  movb [r12],RL1
0981e8  LAB_0981e8: addb RL6,#0x1
0981ea  cmpb RL6,#0x2
0981ec  jmpr cc_C,0x0981c0
0981ee  mov r6,[r0+]
0981f0  rets
*/
