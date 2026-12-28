// diag_svc_1a_3f @ 0b7f98  (18 bytes)

/* $1A 3F: sub-number 02 gives the list of present faults (0b7766), any other gives length 0. Called
   at 0ad91c */

undefined1 diag_svc_1a_3f(char param_1,undefined2 param_2)

{
  undefined1 uVar1;
  
  if (param_1 != '\x02') {
    return 0;
  }
  uVar1 = diag_dtc_status_bitmap(param_2);
  return uVar1;
}


/* ---- disassembly ----
0b7f98  mov r1,r12
0b7f9a  cmpb RL1,#0x2
0b7f9c  jmpr cc_NE,0x0b7fa6
0b7f9e  mov r12,r13
0b7fa0  calls 0x0b7766
0b7fa4  rets
0b7fa6  LAB_0b7fa6: movb RL4,#0x0
0b7fa8  rets
*/
