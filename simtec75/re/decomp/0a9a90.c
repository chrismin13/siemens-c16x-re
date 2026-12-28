// ccp_daq_list_index @ 0a9a90  (22 bytes)

/* map a CCP DAQ list number to the internal index 0..5 via table 0x908CC (1,2,3,4,0x1E,0x1F); 6 =
   not found */

ushort ccp_daq_list_index(char param_1)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    if (*(char *)((uint3)uVar1 + 0x908cc) == param_1) {
      return uVar1;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 6);
  return uVar1;
}


/* ---- disassembly ----
0a9a90  mov r13,#0x0
0a9a92  LAB_0a9a92: movb RL1,[r13+#0x88cc]
0a9a96  mov r2,r12
0a9a98  cmpb RL1,RL2
0a9a9a  jmpr cc_EQ,0x0a9aa2
0a9a9c  add r13,#0x1
0a9a9e  cmp r13,#0x6
0a9aa0  jmpr cc_C,0x0a9a92
0a9aa2  LAB_0a9aa2: mov r4,r13
0a9aa4  rets
*/
