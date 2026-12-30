// tq_esp_gear_debounce_clr @ 0d8168  (62 bytes)

/* Helper (0d7978): clears manual gear ratio debounce counters 0xE342..0xE346 except active
   candidate gear param_1 (1..5; 0 clears all) */

void tq_esp_gear_debounce_clr(short param_1)

{
  if ((param_1 == 0) || (param_1 != 1)) {
    DAT_00e342 = 0;
  }
  if ((param_1 == 0) || (param_1 != 2)) {
    DAT_00e343 = 0;
  }
  if ((param_1 == 0) || (param_1 != 3)) {
    DAT_00e344 = 0;
  }
  if ((param_1 == 0) || (param_1 != 4)) {
    DAT_00e345 = 0;
  }
  if ((param_1 == 0) || (param_1 != 5)) {
    DAT_00e346 = 0;
  }
  return;
}


/* ---- disassembly ----
0d8168  cmp r12,#0x0
0d816a  jmpr cc_EQ,0x0d8170
0d816c  cmp r12,#0x1
0d816e  jmpr cc_EQ,0x0d8174
0d8170  LAB_0d8170: movb 0xe342,0xff1c
0d8174  LAB_0d8174: cmp r12,#0x0
0d8176  jmpr cc_EQ,0x0d817c
0d8178  cmp r12,#0x2
0d817a  jmpr cc_EQ,0x0d8180
0d817c  LAB_0d817c: movb 0xe343,0xff1c
0d8180  LAB_0d8180: cmp r12,#0x0
0d8182  jmpr cc_EQ,0x0d8188
0d8184  cmp r12,#0x3
0d8186  jmpr cc_EQ,0x0d818c
0d8188  LAB_0d8188: movb 0xe344,0xff1c
0d818c  LAB_0d818c: cmp r12,#0x0
0d818e  jmpr cc_EQ,0x0d8194
0d8190  cmp r12,#0x4
0d8192  jmpr cc_EQ,0x0d8198
0d8194  LAB_0d8194: movb 0xe345,0xff1c
0d8198  LAB_0d8198: cmp r12,#0x0
0d819a  jmpr cc_EQ,0x0d81a0
0d819c  cmp r12,#0x5
0d819e  jmpr cc_EQ,0x0d81a4
0d81a0  LAB_0d81a0: movb 0xe346,0xff1c
0d81a4  LAB_0d81a4: rets
*/
