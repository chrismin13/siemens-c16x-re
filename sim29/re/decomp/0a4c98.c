// ccp_daq_list_find @ 0a4c98  (22 bytes)

/* Looks up CCP event channel R12 in 6-byte ROM table 0x91CB6 ([1,2,3,4,30,31]), returning DAQ list
   index 0..5 or 6 if not found (S75 ccp_daq_list_index) */

ushort ccp_daq_list_find(char param_1)

{
  ushort uVar1;
  
  uVar1 = 0;
  do {
    if (*(char *)((uint3)uVar1 + 0x91cb6) == param_1) {
      return uVar1;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 6);
  return uVar1;
}


/* ---- disassembly ----
0a4c98  mov r13,#0x0
0a4c9a  LAB_0a4c9a: movb RL4,[r13+#0x5cb6]
0a4c9e  mov r5,r12
0a4ca0  cmpb RL4,RL5
0a4ca2  jmpr cc_EQ,0x0a4caa
0a4ca4  add r13,#0x1
0a4ca6  cmp r13,#0x6
0a4ca8  jmpr cc_C,0x0a4c9a
0a4caa  LAB_0a4caa: mov r4,r13
0a4cac  rets
*/
