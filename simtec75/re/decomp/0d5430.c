// sys_slot_loop @ 0d5430  (20 bytes)

/* Start-up (from 0dcd76): calls the slot dispatcher 0d544c ten times, so that all of its slow
   calculations have run once */

void sys_slot_loop(void)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    sys_slot_dispatch();
    uVar1 = uVar1 + 1;
  } while (uVar1 < 10);
  return;
}


/* ---- disassembly ----
0d5430  mov r12,#0x0
0d5432  LAB_0d5432: mov [-r0],r12
0d5434  calls 0x0d544c
0d5438  mov r12,[r0+]
0d543a  add r12,#0x1
0d543c  cmp r12,#0xa
0d5440  jmpr cc_C,0x0d5432
0d5442  rets
*/
