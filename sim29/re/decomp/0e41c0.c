// can_rx_timeout_tick @ 0e41c0  (64 bytes)

/* 10 ms CAN1 RX supervision (called from task 0x16 0d28dc): decrements 3 RX timeout counters
   0xF59C..0xF59E (0x190, 0x4B0, 0x220); at 0 sends code 0x31 (lost) to can_api_request 0e4200 (S75
   0981bc) */

void can_rx_timeout_tick(void)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    if (*(char *)((uint3)(bVar1 - 0xa64 & 0x3fff) + 0xf0000) == '\0') {
      DAT_00fb34 = 0x31;
      DAT_00fb36 = bVar1;
      can_api_request(0xfb34);
    }
    else {
      *(char *)((uint3)(bVar1 - 0xa64 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(bVar1 - 0xa64 & 0x3fff) + 0xf0000) + -1;
    }
    bVar1 = bVar1 + 1;
  } while (bVar1 < 3);
  return;
}


/* ---- disassembly ----
0e41c0  mov [-r0],r6
0e41c2  movb RL6,#0x0
0e41c4  LAB_0e41c4: mov r4,#0xf59c
0e41c8  movbz r5,RL6
0e41ca  add r4,r5
0e41cc  movb RL5,[r4]
0e41ce  cmpb RL5,#0x0
0e41d0  jmpr cc_NE,0x0e41e8
0e41d2  movb RL4,#0x31
0e41d6  movb 0xfb34,RL4
0e41da  movb 0xfb36,RL6
0e41de  mov r12,#0xfb34
0e41e2  calls 0x0e4200
0e41e6  jmpr cc_UC,0x0e41f6
0e41e8  LAB_0e41e8: mov r4,#0xf59c
0e41ec  movbz r5,RL6
0e41ee  add r4,r5
0e41f0  movb RL5,[r4]
0e41f2  subb RL5,#0x1
0e41f4  movb [r4],RL5
0e41f6  LAB_0e41f6: addb RL6,#0x1
0e41f8  cmpb RL6,#0x3
0e41fa  jmpr cc_C,0x0e41c4
0e41fc  mov r6,[r0+]
0e41fe  rets
*/
