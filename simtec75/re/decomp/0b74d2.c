// obd_fault_delay_dec @ 0b74d2  (42 bytes)

/* Task 0x4D, every 100 ms (pointer 9302c): counts down the confirm delay (+0x0A) of all 10 fault
   memory slots */

void obd_fault_delay_dec(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0;
  if (v_flt_count != 0) {
    do {
      uVar1 = uVar2 * 0x20 + 0xd204;
      if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) != '\0') {
        *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) =
             *(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) + -1;
      }
      uVar2 = uVar2 + 1;
    } while (uVar2 < v_flt_count);
  }
  return;
}


/* ---- disassembly ----
0b74d2  mov r12,#0x0
0b74d4  movbz r13,0xc81a
0b74d8  cmp r13,#0x0
0b74da  jmpr cc_ULE,0x0b74fa
0b74dc  LAB_0b74dc: mov r13,#0xd204
0b74e0  mov r14,r12
0b74e2  shl r14,#0x5
0b74e4  add r13,r14
0b74e6  movb RL1,[r13]
0b74e8  jmpr cc_EQ,0x0b74f0
0b74ea  movb RL1,[r13]
0b74ec  subb RL1,#0x1
0b74ee  movb [r13],RL1
0b74f0  LAB_0b74f0: add r12,#0x1
0b74f2  movbz r13,0xc81a
0b74f6  cmp r12,r13
0b74f8  jmpr cc_C,0x0b74dc
0b74fa  LAB_0b74fa: rets
*/
