// obd_fuel_pump_diag @ 0da6cc  (126 bytes)

/* Fuel pump relay output check, P0230 (0x2B), from the 200 ms round 0daed8. Runs only in the first
   4 s after ignition on with the engine stopped, or for the 20 passes (4 s, 0xCC11) after the
   checks restart. The driver reported an error with the pin low (FD90.5) = symptom 4, with the pin
   high (FD90.4) = symptom 5. With the pump off, a stored symptom 5 is not taken back. Above 108
   counts (11.0 V) it also asks for a short pin test (FDE0.0, ended by 0a2620) */

void obd_fuel_pump_diag(void)

{
  char cVar1;
  char cVar2;
  
  if ((DAT_00cc11 != '\0') || ((DAT_00c812 != '\0' && ((v_eng_flags & 1) != 0)))) {
    if (DAT_00cc11 != '\0') {
      DAT_00cc11 = DAT_00cc11 + -1;
    }
    if ((v_crk_flags3 & 0x20) == 0) {
      if ((v_crk_flags3 & 0x10) == 0) {
        cVar2 = '\0';
      }
      else {
        cVar2 = '\x05';
      }
    }
    else {
      cVar2 = '\x04';
    }
    if ((((v_out_cmd_flags & 0x4000) != 0) || (cVar1 = obd_fault_get_symptom(0x2b), cVar1 != '\x05')
        ) || (cVar2 != '\0')) {
      obd_fault_report_deb(0x2b,cVar2);
      DAT_00fda2 = DAT_00fda2 & 0xf7ff | ((v_flt_status_tmp & 2) >> 1) << 0xb;
    }
    if (v_ubatt < 0x6d) {
      v_crk_flags3 = v_crk_flags3 & 0xfff7;
    }
    else {
      v_crk_flags3 = v_crk_flags3 | 8;
    }
    if ((v_crk_flags3 & 8) != 0) {
      DAT_00fde0 = DAT_00fde0 | 1;
      __atomic(2);
      P7 = P7 & 0xffbf;
      CC30 = T8 + 0x70;
      __atomic(1);
      CCM7 = CCM7 & 0xf0ff | 0xe00;
    }
  }
  return;
}


/* ---- disassembly ----
0da6cc  mov [-r0],r6
0da6ce  movb RL1,0xcc11
0da6d2  jmpr cc_NE,0x0da6e0
0da6d4  movb RL2,0xc812
0da6d8  jmpa cc_EQ,0x0da746
0da6dc  jnb 0xfdbe.0x0,0x0da746
0da6e0  LAB_0da6e0: movb RL6,0xcc11
0da6e4  jmpr cc_EQ,0x0da6ea
0da6e6  addb 0xcc11,0xff1e
0da6ea  LAB_0da6ea: jnb 0xfd90.0x5,0x0da6f2
0da6ee  movb RL6,#0x4
0da6f0  jmpr cc_UC,0x0da6fc
0da6f2  LAB_0da6f2: jnb 0xfd90.0x4,0x0da6fa
0da6f6  movb RL6,#0x5
0da6f8  jmpr cc_UC,0x0da6fc
0da6fa  LAB_0da6fa: movb RL6,#0x0
0da6fc  LAB_0da6fc: jb 0xfde8.0xe,0x0da710
0da700  mov r12,#0x2b
0da704  calls 0x0b7460
0da708  cmpb RL4,#0x5
0da70a  jmpr cc_NE,0x0da710
0da70c  cmpb RL6,#0x0
0da70e  jmpr cc_EQ,0x0da71e
0da710  LAB_0da710: mov r12,#0x2b
0da714  movbz r13,RL6
0da716  calls 0x0b6b68
0da71a  bmov 0xfda2.0xb,0xfd9c.0x1
0da71e  LAB_0da71e: movb RL6,0xcd3a
0da722  cmpb RL6,#0x6c
0da726  jmpr cc_ULE,0x0da72c
0da728  bset 0xfd90.0x3
0da72a  jmpr cc_UC,0x0da72e
0da72c  LAB_0da72c: bclr 0xfd90.0x3
0da72e  LAB_0da72e: jnb 0xfd90.0x3,0x0da746
0da732  bset 0xfde0.0x0
0da734  atomic #0x2
0da736  bclr 0xffd0.0x6
0da738  mov 0xfe7c,0xf052
0da73c  add 0xfe7c,#0x70
0da740  atomic #0x1
0da742  bfldh 0xff28,#0xf,#0xe
0da746  LAB_0da746: mov r6,[r0+]
0da748  rets
*/
