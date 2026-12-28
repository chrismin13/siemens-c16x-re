// can_drv_get_busstate @ 0997ae  (28 bytes)

/* Writes the CAN1 bus state into the request: 3 = bus-off (bit 15 of the control/status register
   0xEF00), 1 = fine (0997ae). Only for code 0x32 of can_drv_process (09907a); none of the seven
   calls of can_drv_process sends that code, so it never runs in this program */

undefined1 can_drv_get_busstate(short param_1)

{
  if ((C1CSR & 0x8000) == 0) {
    *(undefined1 *)((uint3)(param_1 + 2U & 0x3fff) + 0x70000) = 1;
  }
  else {
    *(undefined1 *)((uint3)(param_1 + 2U & 0x3fff) + 0x70000) = 3;
  }
  return 0;
}


/* ---- disassembly ----
0997ae  mov r13,#0xef00
0997b2  mov r13,[r13]
0997b4  jnb r13.0xf,0x0997c0
0997b8  movb RL1,#0x3
0997ba  movb [r12+#0x2],RL1
0997be  jmpr cc_UC,0x0997c6
0997c0  LAB_0997c0: movb RL1,#0x1
0997c2  movb [r12+#0x2],RL1
0997c6  LAB_0997c6: movb RL4,#0x0
0997c8  rets
*/
