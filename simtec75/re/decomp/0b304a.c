// crk_fault_heal_check @ 0b304a  (56 bytes)

/* Task 0x38, 2.5 s after the engine stopped: if the crank sensor fault (P0335, id 1) is stored but
   not active and has symptom 2 to 5, it is counted as healed. Also called from 0d97a8 */

void crk_fault_heal_check(void)

{
  char cVar1;
  
  if (((v_flt_present_bits & 2) == 0) &&
     ((((cVar1 = obd_fault_get_symptom(1), cVar1 == '\x03' ||
        (cVar1 = obd_fault_get_symptom(1), cVar1 == '\x04')) ||
       (cVar1 = obd_fault_get_symptom(1), cVar1 == '\x05')) ||
      (cVar1 = obd_fault_get_symptom(1), cVar1 == '\x02')))) {
    obd_fault_heal(1);
    v_flt_present_bits = v_flt_present_bits & 0xfffd | v_flt_status_tmp & 2;
  }
  return;
}


/* ---- disassembly ----
0b304a  jb 0xfd9e.0x1,0x0b3080
0b304e  mov r12,#0x1
0b3050  calls 0x0b7460
0b3054  cmpb RL4,#0x3
0b3056  jmpr cc_EQ,0x0b3076
0b3058  mov r12,#0x1
0b305a  caseD_32: calls 0x0b7460
0b305e  cmpb RL4,#0x4
0b3060  caseD_16: jmpr cc_EQ,0x0b3076
0b3062  mov r12,#0x1
0b3064  calls 0x0b7460
0b3068  cmpb RL4,#0x5
0b306a  jmpr cc_EQ,0x0b3076
0b306c  mov r12,#0x1
0b306e  calls 0x0b7460
0b3072  cmpb RL4,#0x2
0b3074  jmpr cc_NE,0x0b3080
0b3076  LAB_0b3076: mov r12,#0x1
0b3078  calls 0x0b7548
0b307c  bmov 0xfd9e.0x1,0xfd9c.0x1
0b3080  LAB_0b3080: rets
*/
