// air_pi_int_step_scale @ 0c885a  (90 bytes)

/* Helper for 0c8432: scales integral step err*(ki*dt_seg>>16)>>shift with +/-1 minimum nonzero step
    */

short air_pi_int_step_scale(short param_1,short param_2,undefined2 param_3)

{
  undefined2 uVar1;
  short sVar2;
  
  if (param_1 == 0) {
    sVar2 = 0;
  }
  else {
    uVar1 = DAT_00d0c6;
    uVar1 = lib_mul_u16_shr16(param_1,uVar1);
    sVar2 = lib_mul_s16_u16_shrn_sat(param_2,uVar1,param_3);
    if (sVar2 == 0) {
      if (param_2 < 1) {
        if (param_2 < 0) {
          sVar2 = -1;
        }
      }
      else {
        sVar2 = 1;
      }
    }
  }
  return sVar2;
}


/* ---- disassembly ----
0c885a  mov [-r0],r14
0c885c  mov [-r0],r9
0c885e  mov [-r0],r8
0c8860  mov [-r0],r7
0c8862  mov [-r0],r6
0c8864  mov r6,r12
0c8866  mov r7,r13
0c8868  cmp r6,#0x0
0c886a  jmpr cc_EQ,0x0c88a2
0c886c  mov r12,r6
0c886e  mov r13,0xd0c6
0c8872  calls 0x098c20
0c8876  mov r13,r4
0c8878  mov r12,r7
0c887a  mov r14,[r0+#0x8]
0c887e  calls 0x098ece
0c8882  mov r5,r4
0c8884  ashr r5,#0xf
0c8886  mov r8,r4
0c8888  mov r9,r5
0c888a  mov r4,r8
0c888c  or r4,r9
0c888e  jmpr cc_NE,0x0c88a6
0c8890  cmp r7,#0x0
0c8892  jmpr cc_SLE,0x0c8898
0c8894  mov r4,#0x1
0c8896  jmpr cc_UC,0x0c88a8
0c8898  LAB_0c8898: cmp r7,#0x0
0c889a  jmpr cc_SGE,0x0c88a6
0c889c  sub r8,#0x1
0c889e  subc r9,#0x0
0c88a0  jmpr cc_UC,0x0c88a6
0c88a2  LAB_0c88a2: mov r8,#0x0
0c88a4  mov r9,#0x0
0c88a6  LAB_0c88a6: mov r4,r8
0c88a8  LAB_0c88a8: mov r6,[r0+]
0c88aa  mov r7,[r0+]
0c88ac  mov r8,[r0+]
0c88ae  mov r9,[r0+]
0c88b0  add r0,#0x2
0c88b2  ret
*/
